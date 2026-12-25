"""test_okinawa.py - every offline check of WW2OKIN "Okinawa: Operation Iceberg" (big map, five stages), with their plants.

  python -B tests/test_okinawa.py STAGE WORKDIR [--seeds 4] [--quick]      STAGE = a data stage with layer newmis that has WW2OKIN (r4_okin.py)
newmis N1-N8 with plants on the stage; validate; compile + C1-C7 + plants; mock: win, loss, idle, random and the own scenarios (all effects, no airfield,
carriers lost, stage 3 ended by its time) on three difficulties, a fresh start from every checkpoint, mock plants; the numbers behind the design (effects_check,
peak_check, limit_check = stage 3 lasts 12 minutes and what is left standing makes the end stronger) and the texts (texts_check = the briefing calls the Yamato duel
an assumption in five languages, no text has an airfield captured), with plants each; the map picture. A stage with layer missionkit is looked at as it was before that layer (mk_stage.earlier). Logs in WORKDIR. --quick: only
validate, compile, and the scenarios the checks of the design read. No game runs here: guns, damage, AI and balance are not tested."""
import glob, json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); NEWMIS = os.path.join(os.path.dirname(KIT), 'newmis')
if len(sys.argv) < 3: raise SystemExit(__doc__)
STAGE, WORK = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
SEEDS = sys.argv[sys.argv.index('--seeds') + 1] if '--seeds' in sys.argv else '4'
QUICK = '--quick' in sys.argv
JS = 'missions/ww2_okinawa.json'
STOCK_UNITS = 1046                                                               # ground units of the template battle (usn_14): 1038 forts, 8 bases; all there at once
fails = []


def note(name, ok, text=''):
    print('%-46s %s%s' % (name, 'PASS' if ok else 'FAIL', '  | ' + text[:230] if text else ''), flush=True)
    if not ok: fails.append(name)


def run(name, cmd, has=None):
    r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=KIT, env=dict(os.environ, NEWMIS_ONLY3='WW2OKIN', OPENBLAS_NUM_THREADS='1', PYTHONIOENCODING='utf-8'))
    t = r.stdout + r.stderr
    with open(os.path.join(WORK, re.sub(r'\W+', '_', name) + '.txt'), 'w', encoding='utf-8') as f: f.write(t)
    ok = r.returncode == 0 and (has is None or re.search(has, t) is not None)
    last = [l for l in t.splitlines() if l.strip()]
    note(name, ok, (re.search(has, t).group(0) if ok and has else '' if ok else (last[-1].strip() if last else 'no output')))
    return t


def effects_check(logs):
    """what was destroyed is missing later: {log name: text} -> list of faults. win_effects: depots and airfields gone; win_few: two depots, no airfield"""
    bad = []
    num = lambda rx, t: [int(x) for x in re.findall(rx, t)]
    full, few = logs['win_effects_1_1'], logs['win_few_1_1']
    ships = [num(r'OKIN yamato force (\d+) ships', t) for t in (full, few)]
    raids = [len(re.findall(r'OKIN raid \d+ planes', t)) for t in (full, few)]
    planes = [sum(num(r'OKIN raid \d+ planes (\d+)', t)) for t in (full, few)]
    if ships != [[4], [6]]: bad.append('Yamato force %s ships, want 4 (all depots gone) and 6 (two gone)' % ships)
    if not raids[0] < raids[1] or not planes[0] < planes[1]: bad.append('raids %s, planes %s: not fewer without the airfields' % (raids, planes))
    for n, t in logs.items():
        for e in ('aa', 'fuel', 'air'):
            if n.startswith('win_effects') and not re.search(r'effect %s \d+/\d+ .*\d+ -> \d+' % e, t): bad.append('%s: effect %s has no before -> after numbers' % (n, e))
    return bad, 'Yamato force %s ships, raids %s, kamikazes %s (all depots and airfields gone / two depots gone)' % (ships, raids, planes)


S3_LIMIT = 720                                                                   # design 25.12.: stage 3 ends after 12 minutes at the latest


def limit_check(d, logs):
    """stage 3 ends by its time limit with targets left: mission JSON, {log name: text} -> list of faults, text. win_late: one depot of the eight targets dies in stage 3; idle: none"""
    bad, seen = [], []
    got = [x['t'] for x in d['stages'][2]['end']['any'] if 't' in x]
    if got != [S3_LIMIT]: bad.append('JSON: time limit of stage 3 %s, want %d' % (got, S3_LIMIT))
    row = next((r for r in d['timeline'] if r['event'].startswith('stage 4 (quiet)')), {'trigger': ''})['trigger']
    if ' or %d s' % S3_LIMIT not in row: bad.append('JSON: the timeline says "%s"' % row)
    for n, ships, planes in (('win_late_0_1', 6, 3), ('win_late_1_1', 7, 4), ('win_late_2_1', 7, 4), ('idle_1_1', 8, 4)):
        t = logs.get(n)
        if t is None: bad.append('no log %s' % n); continue
        a, b = [re.search(r'([\d.]+) MK ww2_okinawa stage 3 %s' % w, t) for w in ('start', 'done')]
        if not a or not b: bad.append('%s: stage 3 never ran to its end' % n); continue
        took = float(b.group(1)) - float(a.group(1)); force = re.findall(r'OKIN yamato force (\d+) ships', t); raids = re.findall(r'OKIN raid \d+ planes (\d+) of (\d+)', t)
        if abs(took - S3_LIMIT) > 5: bad.append('%s: stage 3 lasted %.0f s, want %d' % (n, took, S3_LIMIT))
        if force != [str(ships)]: bad.append('%s: Yamato force %s, want %d ships' % (n, force, ships))
        if not raids or len(raids) != int(raids[0][1]) or {int(p) for p, _ in raids} != {planes}: bad.append('%s: raids %s, want all of them with %d planes' % (n, raids, planes))
        end = re.search(r'OKIN end (won|lost)', t); done = re.search(r'OBJ completed OkinInstall', t)
        if done and (not end or done.start() < end.start()): bad.append('%s: "four of eight installations" was called completed with less than four out' % n)
        if re.search(r'MOCK ERROR|MK ww2_okinawa ERROR|attempt to', t): bad.append('%s: script error' % n)
        seen.append('%s %.0f s, force %s, raids %d x %d' % (n, took, force[0] if force else '-', len(raids), planes))
    return bad, '; '.join(seen)


LANGS = ('en', 'ja', 'zh-TW', 'th', 'vi')
DUEL = {'en': r'Yamato is an assumption.* aircraft sank her on 7 April 1945', 'ja': r'大和との砲戦は仮定.*1945年4月7日.*航空機に撃沈', 'zh-TW': r'大和號的砲戰是假設.*1945年4月7日.*飛機擊沉',
        'th': r'ยามาโตะเป็นเรื่องสมมติ.*เครื่องบินโจมตีจนจมเมื่อวันที่ 7 เมษายน 1945', 'vi': r'Yamato là giả định.*máy bay đã đánh chìm nó ngày 7/4/1945'}
FIELD = {'en': r'airfield|depot|fuel tank|installation', 'ja': '飛行場|燃料タンク|施設', 'zh-TW': '機場|油槽|設施', 'th': 'สนามบิน|ถังน้ำมัน|เป้าหมาย', 'vi': 'sân bay|bồn nhiên liệu|công trình'}
TAKE = {'en': r'\b(captur|seiz|occup|tak(e|ing)\b|took\b)', 'ja': '占領|奪取|制圧|確保', 'zh-TW': '佔領|攻佔|奪取|拿下', 'th': 'ยึด', 'vi': r'\b(chiếm|đánh chiếm)\b'}


def texts():
    """{language: [texts]} of the mission: tools/newmis/loc_okin.tsv; English also the background of r4_okin.py"""
    rows = [l.split('\t') for l in open(os.path.join(NEWMIS, 'loc_okin.tsv'), encoding='utf-8').read().split('\n') if l.strip()]
    out = {k: [r[i].replace('|', '') for r in rows[1:]] for i, k in enumerate(rows[0])}
    out['r4'] = re.findall(r'background="([^"]*)"', open(os.path.join(NEWMIS, 'r4_okin.py'), encoding='utf-8').read())
    return out


def texts_check(T):
    bad = []
    if [k for k in LANGS if k not in T]: return ['languages %s' % sorted(T)]
    for k in LANGS:
        brief = [x for x in T[k] if x.count('##') == 2 and '1945' in x and re.search(DUEL[k], x)]
        if len(brief) != 1: bad.append('%s: %d briefings say that the duel with Yamato is an assumption' % (k, len(brief)))
        for x in T[k]:
            for s in re.split(r'##| ' if k == 'th' else r'##|(?<=[.!?;])\s|[。！；]', x):    # one sentence names an airfield and a capture; Thai parts its clauses by a space
                if re.search(FIELD[k], s, re.I) and re.search(TAKE[k], s, re.I): bad.append('%s: "%s"' % (k, s[:80]))
    if len(T['r4']) != 1 or T['r4'][0] not in T['en']: bad.append('r4_okin.py: its background is not the English text of loc_okin.tsv')
    return bad


def texts_plants(T):
    """each fault goes into a copy: -> [(name, caught)]"""
    out = []
    for k in LANGS:
        out.append(('%s: no word of the assumption' % k, dict(T, **{k: [re.sub(DUEL[k], '', x) for x in T[k]]})))
        out.append(('%s: wrong day' % k, dict(T, **{k: [re.sub(DUEL[k], lambda m: m.group(0).replace('7', '8'), x) for x in T[k]]})))
    for k, s in (('en', 'Capture both airfields'), ('ja', '両方の飛行場を占領せよ'), ('zh-TW', '佔領兩座機場'), ('th', 'ยึดสนามบินทั้งสองแห่ง'), ('vi', 'Chiếm cả hai sân bay')): out.append(('%s: an airfield to capture' % k, dict(T, **{k: T[k] + [s]})))
    out.append(('r4_okin.py kept the old background', dict(T, r4=['x'])))
    return [(n, any(n.split(':')[0].split(' ')[0] in b for b in texts_check(t))) for n, t in out]


def peaks(logs):
    """{stage: (own ships, own planes, foe ships, foe planes, guns, all of them)} at the largest sum over all runs, from the MK status lines"""
    out = {}
    for t in logs.values():
        for s, a, b, c, d, g in re.findall(r'status t \d+ stage (\d) .* units own (\d+)\+(\d+) foe (\d+)\+(\d+) guns (\d+)', t):
            v = tuple(int(x) for x in (a, b, c, d, g)); v += (sum(v),)
            if v[5] > out.get(int(s), (0,) * 6)[5]: out[int(s)] = v
    return out


def peak_check(p): return [] if sorted(p) == [1, 2, 3, 4, 5] and max(v[5] for v in p.values()) < 150 else ['stages %s, largest sum %s (want five stages, below 150)' % (sorted(p), max([v[5] for v in p.values()] or [0]))]


def main():
    os.makedirs(WORK, exist_ok=True); py = [sys.executable, '-B']; mk = py + [os.path.join(KIT, 'mk.py'), '--from', STAGE]
    out, log = os.path.join(WORK, 'c'), os.path.join(WORK, 'mock')
    if not QUICK:
        t = run('newmis N1-N8, plants', py + [os.path.join(NEWMIS, 'layer.py'), '--out', STAGE, '--check', '--no-remote', '--no-loc', '--plant'], has=r'newmis plants: (\d+) of \1 caught')
        for l in re.findall(r'(?m)^newmis checks.*$', t): print('    ' + l)
    run('validate', mk + ['validate', JS])
    if not QUICK:
        run('validate, plants', mk + ['validate', JS, '--plants'], has=r'\d+ plants, 0 NOT caught')
        run('compile C1-C7, plants', py + [os.path.join(KIT, 'mk_compile.py'), JS, '--src', STAGE, '--check'], has=r'plants: (\d+) of \1')
    run('compile', mk + ['compile', JS, '--src', STAGE, '--out', out], has='C7 PASS')
    for f in glob.glob(os.path.join(log, '*.log')): os.remove(f)                 # an old log is no result
    mock = mk + ['mock', JS, '--stage', out, '--log', log, '--tmax', '7600']
    t = run('mock' + (', own scenarios' if QUICK else ', all scenarios, plants'), mock + (['--scenario', 'win_effects,win_few,win_late,idle'] if QUICK else ['--seeds', SEEDS, '--plants']),
            has=None if QUICK else r'mock plants: (\d+) of \1 caught')
    print('    %d runs PASS, %d FAIL' % (len(re.findall(r'(?m)^\w+ .*\bPASS\b', t)), len(re.findall(r'(?m)^\w+ .*\bFAIL\b', t))))
    logs = {os.path.basename(p)[:-4]: open(p, encoding='latin-1').read() for p in glob.glob(os.path.join(log, '*.log'))}
    if not {'win_effects_1_1', 'win_few_1_1'} <= set(logs): note('effects', False, 'no logs of the two scenarios')
    else:
        bad, text = effects_check(logs); note('effects change the later stages', not bad, '; '.join(bad) or text)
        swapped = dict(logs, win_effects_1_1=logs['win_few_1_1']); note('  plant: airfields gone, raids as before', bool(effects_check(swapped)[0]))
    d = json.load(open(os.path.join(KIT, JS), encoding='utf-8')); bad, text = limit_check(d, logs); note('stage 3 ends after 12 minutes at the latest', not bad, '; '.join(bad) or text)
    if not bad:                                                                  # every fault alone in a copy; the check must name it
        L = 'win_late_1_1'; ed = lambda f: dict(logs, **{L: f(logs[L])}); old = json.loads(json.dumps(d)); old['stages'][2]['end']['any'][-1]['t'] = 1500
        line = re.search(r'.*stage 3 done.*\n', logs[L]).group(0); at = line.split()[0]; late = line.replace(at, '%.1f' % (float(at) + 780), 1)
        for n, dd, ll, w in (('the old limit in the JSON', old, logs, 'JSON: time limit'), ('stage 3 lasts 25 minutes', d, ed(lambda t: t.replace(line, late)), 'lasted 1500 s'), ('one ship too few', d, ed(lambda t: t.replace('yamato force 7', 'yamato force 6')), 'want 7 ships'),
                             ('a raid never flown', d, ed(lambda t: re.sub(r'.*OKIN raid 6 .*\n', '', t)), 'raids'), ('objective completed by the clock', d, ed(lambda t: t.replace(line, line + at + ' OBJ completed OkinInstall\n')), 'called completed'),
                             ('script error', d, ed(lambda t: t + 'MK ww2_okinawa ERROR tick: x\n'), 'script error')):
            b = limit_check(dd, ll)[0]; note('  plant: ' + n, len(b) == 1 and w in b[0], '; '.join(b))
    T = texts(); bad = texts_check(T); note('texts: duel = assumption, no airfield captured', not bad, '; '.join(bad) or 'languages ' + ' '.join(LANGS))
    P = texts_plants(T); note('  plants of the texts', all(c for _, c in P), '%d of %d caught%s' % (sum(c for _, c in P), len(P), ''.join(', NOT: ' + n for n, c in P if not c)))
    p = peaks(logs); bad = peak_check(p); note('units alive at the peak', not bad, '; '.join(bad))
    for s, v in sorted(p.items()): print('    stage %d: own %d ships %d planes, enemy %d ships %d planes, %d guns and lookouts = %d (the template battle has %d ground units)' % ((s,) + v + (STOCK_UNITS,)))
    note('  plant: a stage never seen', bool(peak_check({k: v for k, v in p.items() if k != 4})))
    if not QUICK: run('map picture', mk + ['view', JS, '--out', os.path.join(WORK, 'ww2_okinawa.html'), '--png', os.path.join(WORK, 'ww2_okinawa.png')])
    print('test_okinawa: %s' % ('PASS' if not fails else 'FAIL ' + ', '.join(fails)))
    return bool(fails)


if __name__ == '__main__':
    sys.path.insert(0, KIT)
    import mk_stage
    with mk_stage.earlier(STAGE): rc = main()
    sys.exit(rc)
