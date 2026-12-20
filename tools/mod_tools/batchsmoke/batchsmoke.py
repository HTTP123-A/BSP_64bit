# batchsmoke.py (auto-test 11/12, coordinator; KE_HOACH_100_HYBRID_1211 section C): rapid game test of BATCHES of ported
# functions on 3 machines, with automatic bisect.
#
#   python -I tools\batchsmoke\batchsmoke.py map                      -> analysis\risk\sitemap.json (section -> VA -> site)
#   python -I tools\batchsmoke\batchsmoke.py make  --section app_core --vas 0xBE2FA0,0x737870 [--sites 3,4]
#                                                  --tier lg|lap|main [--name X] [--base hybrid/out/game] [--mission IJN01]
#   python -I tools\batchsmoke\batchsmoke.py fromrisk --cls Xanh --tier lg [--size 30] [--max 10] [--section S]
#   python -I tools\batchsmoke\batchsmoke.py step                     -> grade finished batches, bisect FAILs, clean up
#   python -I tools\batchsmoke\batchsmoke.py watch [--every 300]      -> step in a loop
#   python -I tools\batchsmoke\batchsmoke.py status
#
# A batch = one module (ini section) + a set of site numbers (the installers' "fn" = bit of enable_mask/_hi/_hi2/_hi3).
# The test copy (hybrid\tools\make_test_copy.py, hard links) gets [section] replace=1 and the masks = base mask | batch
# (base = the copy's current mask when the module is already on, else 0). Tiers:
#   lg   lggram, 90 s mission smoke  (analysis\automation\runs\batch_smoke.ps1 -Tier lg)
#   lap  laptop, big battle 4 min + Alt+Tab                        (-Tier lap)
#   main main machine, A/B 150 s, fps + screenshots (hybrid\tools\beh_ab.ps1 -Shots: A = base mask, B = with the batch;
#        only for a batch inside ONE mask word)
# Verdict: lg/lap from the line "BATCHSMOKE verdict=PASS|FAIL|INFRA"; main from the report header (DAT/TRUOT) + "BEHAB done".
# FAIL -> two halves are queued (same tier) until one site is left -> analysis\risk\culprits.tsv. INFRA -> requeued once.
# State: analysis\risk\batches\<name>.json. Spec: pipeline\inbox\bs_<name>.json, package BS_<NAME>.
import argparse, glob, json, os, re, subprocess, sys, time

MOD = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HYB = os.path.join(MOD, 'hybrid')
RISK = os.path.join(MOD, 'analysis', 'risk')
BATCHES = os.path.join(RISK, 'batches')
PIPE = os.path.join(MOD, 'pipeline')
SITEMAP = os.path.join(RISK, 'sitemap.json')
CULPRITS = os.path.join(RISK, 'culprits.tsv')
MASKBASE = {}   # section -> 'enable_mask' (most) or 'replace_mask' (weapon)


def mask_keys(sec):
    if not MASKBASE and os.path.exists(SITEMAP):
        MASKBASE.update(json.load(open(SITEMAP)).get('maskbase', {}))
    b = MASKBASE.get(sec, 'enable_mask')
    return [b, b + '_hi', b + '_hi2', b + '_hi3']
TIERS = {
    'lg':   {'machines': ['lggram'], 'gpu': 'intel', 'prio': 15, 'timeout': 25},
    'lap':  {'machines': ['laptop'], 'gpu': 'amd', 'prio': 14, 'timeout': 35},
    'main': {'machines': ['main'], 'gpu': None, 'prio': 13, 'timeout': 45},
}


def rd(p, enc='utf-8'):
    with open(p, encoding=enc, errors='replace') as f:
        return f.read()


# ------------------------------------------------------------------ site map from the sources
def build_map():
    feats = os.path.join(HYB, 'src', 'ultra', 'features')
    srcs = glob.glob(os.path.join(HYB, 'modules', '*', 'src', '*.cpp')) + glob.glob(os.path.join(HYB, 'src', '**', '*.cpp'), recursive=True)
    out, skipped = {}, []
    for f in sorted(glob.glob(os.path.join(feats, '*_install.cpp'))):
        t = rd(f)
        mk = re.search(r'"(enable_mask|replace_mask)"', t)
        if not mk:
            continue
        secs = re.findall(r'Ini(?:Int|String)\("([a-z0-9_]+)",\s*"(?:replace|enable_mask|replace_mask)', t)
        arr = re.search(r'\b([a-z0-9]+)_sites\[', t)
        if not secs or not arr:
            skipped.append(f'{os.path.basename(f)}: no section/sites array')
            continue
        sec, name = secs[0], arr.group(1)
        table = None
        for s in srcs:
            st = rd(s)
            m = re.search(r'\b' + re.escape(name) + r'_sites\[\]\s*=\s*\{(.*?)\n\};', st, re.S)
            if m:
                table = m.group(1)
                for inc in re.findall(r'#include\s+"([^"]+)"', table):   # aup32_sites[] = { #include "aup_sites.inc" }
                    ip = os.path.join(os.path.dirname(s), inc)
                    if os.path.exists(ip):
                        table += chr(10) + rd(ip)
                break
        if table is None:
            skipped.append(f'{sec}: {name}_sites[] not found')
            continue
        sites = {}
        for m in re.finditer(r'(?:S_\(|\{)\s*(\d+)\s*,\s*0x([0-9A-Fa-f]{6,8})\b[^\n]*?"([^"]*)"', table):
            fn, va, nm = int(m.group(1)), int(m.group(2), 16), m.group(3)
            sites[f'0x{va:X}'] = {'site': fn, 'name': nm}
        if not sites:
            for m in re.finditer(r'(?:S_\(|\{)\s*(\d+)\s*,\s*0x([0-9A-Fa-f]{6,8})\b', table):
                sites[f'0x{int(m.group(2), 16):X}'] = {'site': int(m.group(1)), 'name': ''}
        if not sites:
            skipped.append(f'{sec}: {name}_sites[] has no "site, 0xVA" entries (mask by site number not possible)')
            continue
        MASKBASE[sec] = mk.group(1)
        out.setdefault(sec, {}).update(sites)
    os.makedirs(RISK, exist_ok=True)
    json.dump({'sections': out, 'maskbase': MASKBASE, 'skipped': skipped, 'made': time.strftime('%Y-%m-%dT%H:%M:%S')}, open(SITEMAP, 'w'), indent=1)
    return out, skipped


def load_map():
    if not os.path.exists(SITEMAP):
        build_map()
    return json.load(open(SITEMAP))['sections']


# ------------------------------------------------------------------ ini of the base copy
def ini_get(path, sec, key):
    cur = None
    for l in rd(path, 'latin-1').splitlines():
        s = l.strip()
        if s.startswith('['):
            cur = s.strip('[]').lower()
            continue
        if cur == sec.lower() and '=' in s and not s.startswith(';'):
            k, v = s.split('=', 1)
            if k.strip().lower() == key.lower():
                return v.strip()
    return None


def base_masks(base, sec):
    ini = os.path.join(MOD, base, 'bsp_ultra.ini')
    on = (ini_get(ini, sec, 'replace') or '0').strip() not in ('0', '')
    ms = []
    for k in mask_keys(sec):
        v = ini_get(ini, sec, k)
        ms.append((int(v, 0) if v else (1 << 64) - 1) if on else 0)
    return on, ms


def masks_with(base_ms, sites):
    ms = list(base_ms)
    for s in sites:
        ms[s >> 6] |= 1 << (s & 63)
    return ms


# ------------------------------------------------------------------ make one batch
def sanitize(n):
    return re.sub(r'[^A-Za-z0-9_]', '_', n)[:40]


sys.path.insert(0, os.path.join(MOD, 'tools', 'testplan'))
import testplan as TP   # 11/12 coordinator: risk-sized groups, equal-risk-mass split, failure signature buckets


def make_batch(sec, sites, tier, name, base='hybrid/out/game', mission='IJN01', parent=None, retry=0, dry=False, probs=None):
    sites = sorted(set(sites))
    if not sites:
        raise SystemExit('no sites in the batch')
    on, bms = base_masks(base, sec)
    if any(bms[s >> 6] >> (s & 63) & 1 for s in sites):
        raise SystemExit(f'[{sec}] sites {[s for s in sites if bms[s >> 6] >> (s & 63) & 1]} are already on in {base}: nothing to test')
    fms = masks_with(bms, sites)
    words = sorted({s >> 6 for s in sites})
    if tier == 'main' and len(words) != 1:
        raise SystemExit('main tier: the batch must stay in one mask word (sites 0-63, 64-127, ...): split it')
    name = sanitize(name)
    copy = f'game_bs_{name.lower()}'
    pkg = f'BS_{name.upper()}'
    T = TIERS[tier]
    MK = mask_keys(sec)
    ini_args = [f'{sec}:replace=1'] + [f'{sec}:{MK[i]}=0x{fms[i]:016X}' for i in range(4)]
    if tier == 'main':   # arm A = base mask (the batch off), set by beh_ab; the copy starts with the base mask
        w = words[0]
        ini_args = [f'{sec}:replace=1'] + [f'{sec}:{MK[i]}=0x{bms[i]:016X}' for i in range(4)]
        gd_script = 'hybrid/tools/beh_ab.ps1'
        gd_args = (f'-Mission {mission} -Seconds 150 -Section {sec} -Key {MK[w]} -Off 0x{bms[w]:016X} -On 0x{fms[w]:016X} '
                   f"-Seeds 11 -Metrics fps_avg,ms_p99,hit_events,ships_hit,planes_lost -Grep 'CRASH|COMP .*bad=[1-9]' -Shots")
        checks = ['beh_crashes==0', 'beh_runs_a>=1', 'beh_runs_b>=1', 'shot_white_bad==0', 'shot_missing==0', 'shot_ssim_min>=0.4']   # coordinator 11/12: battle SSIM is info (A/A noise ~0.71), FAIL only < 0.40
        must = ['BEHAB done', 'SHOTAB done']
    else:
        gd_script = 'analysis/automation/runs/batch_smoke.ps1'
        gd_args = f'-Tier {tier} -Mission {mission} -Module {sec}'
        checks = ['bs_gone==0', 'bs_crash==0', 'bs_compbad==0', 'bs_white==0']
        must = ['BATCHSMOKE done', 'BATCHSMOKE verdict=PASS']
    spec = {'package': pkg, 'owner': 'auto-test', 'machines': T['machines'], 'main': tier == 'main', 'priority': T['prio'],
            'game_dir': {'src': f'hybrid/out/{copy}', 'dest': 'hybrid_game', 'exe': 'bsp_hybrid.exe',
                         'exclude': ['profiles', 'unlocked.json', 'killcount.json', '_auto'],
                         'script': gd_script, 'args': gd_args, 'timeout_min': T['timeout'], 'sync_timeout_min': 240},
            'pass': {'must': must, 'must_not': ['DLL mismatch'], 'checks': checks},
            '_note': f'batchsmoke {tier}: [{sec}] +{len(sites)} sites {sites[:12]}{"..." if len(sites) > 12 else ""} on {base}'
                     f'{f" (bisect of {parent})" if parent else ""}. Test copy hybrid/out/{copy}: batchsmoke step deletes it.'}
    if T['gpu']:
        spec['needs_gpu_vendor'] = T['gpu']
    if tier != 'lg':
        spec['host_log'] = True
    st = {'name': name, 'package': pkg, 'section': sec, 'sites': sites, 'tier': tier, 'base': base, 'mission': mission,
          'copy': copy, 'parent': parent, 'retry': retry, 'status': 'queued', 'queued': time.strftime('%Y-%m-%dT%H:%M:%S'),
          'probs': {str(k): v for k, v in (probs or {}).items() if k in sites}}
    if dry:
        print(json.dumps(spec, indent=1))
        return st
    cmd = [sys.executable, '-I', os.path.join(HYB, 'tools', 'make_test_copy.py'), copy, '--from', os.path.join(MOD, base)]
    for a in ini_args:
        cmd += ['--ini', a]
    r = subprocess.run(cmd, cwd=HYB, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit(f'make_test_copy failed: {r.stdout[-400:]} {r.stderr[-400:]}')
    os.makedirs(BATCHES, exist_ok=True)
    json.dump(st, open(os.path.join(BATCHES, f'{name}.json'), 'w'), indent=1)
    json.dump(spec, open(os.path.join(PIPE, 'inbox', f'bs_{name.lower()}.json'), 'w'), indent=1)
    print(f'queued {pkg}: [{sec}] {len(sites)} sites, tier {tier}, copy hybrid/out/{copy}')
    return st


def sites_from(sec, vas, sites):
    m = load_map().get(sec)
    out = list(sites or [])
    for v in vas or []:
        k = f'0x{int(v, 16):X}'
        if not m or k not in m:
            raise SystemExit(f'[{sec}] VA {k} is not a site of this module (sitemap.json; run "map" after a rebuild)')
        out.append(m[k]['site'])
    return out


# ------------------------------------------------------------------ grade + bisect
def report_of(pkg, since):
    best = None
    for p in glob.glob(os.path.join(PIPE, 'reports', f'{pkg}_*.md')):
        if os.path.getmtime(p) >= since and (best is None or os.path.getmtime(p) > os.path.getmtime(best)):
            best = p
    return best


def verdict(st, rep):
    t = rd(rep)
    if st['tier'] == 'main':
        if 'BEHAB done' not in t:
            return 'INFRA', 'no BEHAB done'
        return ('PASS', 'pipeline PASS') if '(PASS)' in t.splitlines()[0] else ('FAIL', 'pipeline FAIL')
    m = re.findall(r'BATCHSMOKE verdict=(PASS|FAIL|INFRA) reason=(\S+)', t)
    if not m:
        return 'INFRA', 'no verdict line'
    return m[-1]


def delete_copy(st):
    # 11/12: keep the crash dumps (main runs write them into the copy's _ultra_tools/dumps) before the copy goes
    import glob, shutil
    # L 11/12: dumps + bsp_ultra.log to _attic/20261211_dumps/<copy>/ BEFORE the copy goes (only if it logged / dumped a crash)
    src = os.path.join(HYB, 'out', st['copy'])
    dumps = glob.glob(os.path.join(src, '_ultra_tools', 'dumps', '*.dmp'))
    log = os.path.join(src, 'bsp_ultra.log')
    crashed = bool(dumps)
    if not crashed and os.path.exists(log):
        import re
        crashed = bool(re.search(r'\bCRASH\b', open(log, encoding='latin1').read()))
    if crashed:
        dst = os.path.join(MOD, '_attic', '20261211_dumps', st['copy'])
        os.makedirs(dst, exist_ok=True)
        for d in dumps + ([log] if os.path.exists(log) else []):
            shutil.copy2(d, dst)
    subprocess.run([sys.executable, '-I', os.path.join(HYB, 'tools', 'make_test_copy.py'), st['copy'], '--delete'], cwd=HYB,
                   capture_output=True, text=True)


def step():
    if not os.path.isdir(BATCHES):
        return
    for p in sorted(glob.glob(os.path.join(BATCHES, '*.json'))):
        st = json.load(open(p))
        if st['status'] != 'queued':
            continue
        since = time.mktime(time.strptime(st['queued'], '%Y-%m-%dT%H:%M:%S'))
        rep = report_of(st['package'], since)
        if not rep:
            continue
        v, why = verdict(st, rep)
        st.update(status=v, reason=why, report=os.path.relpath(rep, MOD), graded=time.strftime('%Y-%m-%dT%H:%M:%S'))
        json.dump(st, open(p, 'w'), indent=1)
        delete_copy(st)
        print(f'{st["package"]}: {v} ({why}) {len(st["sites"])} sites')
        if v == 'FAIL':
            txt = rd(rep)
            sigs = TP.signature(txt)
            bks = TP.bucket(sigs, os.path.relpath(rep, MOD), txt)
            st['signatures'] = sigs
            st['buckets'] = [b for b, _, _ in bks]
            if bks and not any(bis for _, _, bis in bks):
                # a KNOWN bug (heap A9ECB8 / ntdll heap / HEAPCHECK ...): not this batch's fault, not bisected again
                st['status'], st['reason'] = 'KNOWN', f'known bucket {st["buckets"]}'
                json.dump(st, open(p, 'w'), indent=1)
                print(f'  KNOWN {st["buckets"]}: not bisected')
                continue
            json.dump(st, open(p, 'w'), indent=1)
        if st.get('parent'):   # decode rule: parent FAILed, both halves clean -> interaction or flaky: retest the parent once
            sib = [json.load(open(q)) for q in glob.glob(os.path.join(BATCHES, '*.json'))]
            sib = [x for x in sib if x.get('parent') == st['parent'] and x['name'] != st['name']]
            if sib and sib[0]['status'] in ('PASS', 'FAIL', 'KNOWN') and v in ('PASS', 'FAIL'):
                act, note = TP.after_split(None, v, sib[0]['status'])
                par = os.path.join(BATCHES, f"{st['parent']}.json")
                if act == 'retest_parent' and os.path.exists(par):
                    pj = json.load(open(par))
                    if not pj.get('retested'):
                        pj['retested'] = True; json.dump(pj, open(par, 'w'), indent=1)
                        make_batch(pj['section'], pj['sites'], pj['tier'] if pj['tier'] != 'main' else 'lap', pj['name'] + 'R', pj['base'], pj['mission'], pj.get('parent'), 1, probs={int(k): x for k, x in pj.get('probs', {}).items()})
                        print(f'  {note}: {pj["name"]} retested')
        if v == 'INFRA' and st['retry'] < 1:
            make_batch(st['section'], st['sites'], st['tier'], st['name'] + 'r', st['base'], st['mission'], st['parent'], st['retry'] + 1)
        elif v == 'FAIL' and len(st['sites']) > 1:
            pr = {int(k): x for k, x in st.get('probs', {}).items()}
            a_, b_ = TP.split(st['sites'], lambda x: pr.get(x, 0.08))   # equal risk mass, both halves tested: several culprits at once
            for suf, part in (('a', sorted(a_)), ('b', sorted(b_))):
                # main is lent until 17:50 (user from 18:00): a main FAIL is bisected on the laptop
                make_batch(st['section'], part, 'lap' if st['tier'] == 'main' else st['tier'], st['name'] + suf, st['base'], st['mission'], st['name'], probs={x: pr.get(x, 0.08) for x in part})
        elif v == 'FAIL':
            new = not os.path.exists(CULPRITS)
            with open(CULPRITS, 'a', encoding='utf-8') as f:
                if new:
                    f.write('time\tsection\tsite\tva\tname\ttier\treason\treport\n')
                m = load_map().get(st['section'], {})
                va = next((k for k, x in m.items() if x['site'] == st['sites'][0]), '?')
                f.write(f"{st['graded']}\t{st['section']}\t{st['sites'][0]}\t{va}\t{m.get(va, {}).get('name', '')}\t{st['tier']}\t{why}\t{st['report']}\n")
            print(f'CULPRIT [{st["section"]}] site {st["sites"][0]} {va}')


def status():
    for p in sorted(glob.glob(os.path.join(BATCHES, '*.json'))):
        st = json.load(open(p))
        print(f"{st['package']:<28} {st['tier']:<4} [{st['section']}] {len(st['sites']):>3} sites  {st['status']:<6} {st.get('reason', '')}")


# ------------------------------------------------------------------ batches from Codex risk.tsv
def fromrisk(cls, tier, size, mx, only_sec, mission, dry):
    p = os.path.join(RISK, 'risk.tsv')
    if not os.path.exists(p):
        raise SystemExit(f'{p} not there yet (Codex risk_score_1211)')
    rows = [l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8') if l.strip()]
    hdr = [h.strip().lower() for h in rows[0]]
    col = lambda *names: next((hdr.index(n) for n in names if n in hdr), None)
    cs, cv, cc = col('section', 'module', 'ini'), col('va', 'addr', 'address'), col('class', 'cls', 'tier', 'risk')
    if None in (cs, cv, cc):
        raise SystemExit(f'risk.tsv header needs section/module, va and class columns: {hdr}')
    smap = load_map()
    by = {}
    for r in rows[1:]:
        if len(r) <= max(cs, cv, cc) or r[cc].strip().lower() not in (cls.lower(), {'xanh': 'xanh', 'vàng': 'vang', 'đỏ': 'do'}.get(cls.lower(), cls.lower())):
            continue
        k = f'0x{int(r[cv], 16):X}'
        for sec in smap:   # the module column can list several modules: the VA decides (sitemap of the installers)
            if (only_sec and sec != only_sec) or k not in smap[sec]:
                continue
            by.setdefault(sec, []).append(smap[sec][k]['site'])
    n = 0
    for sec, ss in sorted(by.items()):
        on, bms = base_masks('hybrid/out/game', sec)
        ss = [s for s in sorted(set(ss)) if not (bms[s >> 6] >> (s & 63) & 1)]
        cal = TP.calibrate(BATCHES)   # per-class p from graded batches once >= 20 (else the priors)
        pr = {x: TP.p_of(cls) for x in ss}
        # testplan.pack: expected bugs per group ~ ln 2 (Xanh ~35 sites, Vang ~8, Do ~2), --size caps it
        groups = [sorted(g) for g in TP.pack(ss, pr.get, cap=size)]
        if tier == 'main':
            groups = [g2 for g in groups for g2 in ([x for x in g if x >> 6 == w] for w in sorted({x >> 6 for x in g})) if g2]
        for i, g in enumerate(groups):
            if n >= mx:
                return
            make_batch(sec, g, tier, f'{sec}_{cls}_{tier}_{i}', mission=mission, dry=dry, probs={x: pr[x] for x in g})
            n += 1


def main():
    ap = argparse.ArgumentParser()
    sp = ap.add_subparsers(dest='cmd', required=True)
    sp.add_parser('map')
    m = sp.add_parser('make')
    m.add_argument('--section', required=True); m.add_argument('--vas', default=''); m.add_argument('--sites', default='')
    m.add_argument('--tier', choices=list(TIERS), required=True); m.add_argument('--name', default='')
    m.add_argument('--base', default='hybrid/out/game'); m.add_argument('--mission', default='IJN01'); m.add_argument('--dry', action='store_true')
    r = sp.add_parser('fromrisk')
    r.add_argument('--cls', required=True); r.add_argument('--tier', choices=list(TIERS), required=True)
    r.add_argument('--size', type=int, default=30); r.add_argument('--max', type=int, default=10); r.add_argument('--section', default='')
    r.add_argument('--mission', default='IJN01'); r.add_argument('--dry', action='store_true')
    sp.add_parser('step'); sp.add_parser('status')
    w = sp.add_parser('watch'); w.add_argument('--every', type=int, default=300)
    a = ap.parse_args()
    if a.cmd == 'map':
        out, sk = build_map()
        for s, v in sorted(out.items()):
            print(f'[{s}] {len(v)} sites')
        for x in sk:
            print('skipped:', x)
    elif a.cmd == 'make':
        ss = sites_from(a.section, [v for v in a.vas.split(',') if v], [int(x) for x in a.sites.split(',') if x])
        make_batch(a.section, ss, a.tier, a.name or f'{a.section}_{a.tier}_{time.strftime("%H%M%S")}', a.base, a.mission, dry=a.dry)
    elif a.cmd == 'fromrisk':
        fromrisk(a.cls, a.tier, a.size, a.max, a.section, a.mission, a.dry)
    elif a.cmd == 'step':
        step()
    elif a.cmd == 'status':
        status()
    elif a.cmd == 'watch':
        while True:
            step()
            time.sleep(a.every)


if __name__ == '__main__':
    main()
