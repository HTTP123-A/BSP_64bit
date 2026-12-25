"""release.py - a release from the branch to the player's folder, one command for each part. N = B10.105 or B10.105b.

  release.py build N [--jobs 6] [--from STEP] [--checks] [--data DIR]   steps: tree player freeze pack imports gate. Takes long: run it in the background.
                                                   source checks are skipped (owner 22.12); --checks runs them
                                                   --data DIR: the release's data overlay (one folder laid out as the game folder, B20.5): recorded with the md5
                                                   of every file; flights fly it in the package's user\\, install copies it after the exe with backups
  release.py fly N [--again]                       smoke IJN12, USN10 torpedoes, TRN9 missiles, then MENU_MOUSE (4x), MENU_SIDE (side campaign pages), CHECKPOINT, SIEGE_REL; hidden; flies only what is missing
  release.py status N
  release.py install N --note "what is new"        only when the game is closed, the three flights passed on the present game data and the judge gate says PASS
  release.py undo-data N                           puts back the game files the data overlay of N replaced (its install backup) and deletes the files it added
  release.py build|fly|install|status|rollback L20.x --linux   the Linux lane (linux.py: package on big, flights through bsp.sh, ~/bsp_release)
All take --dry: the checks run, nothing is built, flown, installed or written. A stopped command goes on at the step where it stopped
(<tree>/out/release/N.json). An old freeze or package is never written over. Nothing is ever pushed."""
import argparse, glob, hashlib, os, re, shutil, struct, sys, tempfile, time
import bundle, flights, grades, kit, linux
from kit import cfg, git, refuse
STEPS = ('tree', 'player', 'freeze', 'pack', 'imports', 'gate')
PICK = 'until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180'
# 25.12: SAMs first (they take an aircraft by themselves), then T = the target under the crosshair (X until 22.12) and the anti-ship shots: without a target they are refused now
MSL = PICK + ';until:MISSION played 10.0 s:240;w:3;key:54;w:2;click:1500;w:4;click:1500;w:3;key:53;w:1;key:71;w:2;key:84;w:2;click:1500;w:4;click:1500;w:2;key:9;w:2;key:9;until:MISSION RESULT:240'
FLIGHTS = {'smoke': ('IJN12', 60, '', None), 'usn10': ('USN10', 170, '', grades.usn10), 'msl3': ('TRN9', 75, MSL, grades.msl3)}
# the fixed flights of every release that are scripts of their own (tools/win4060/flights/NAME.sh: own package, own judge, one summary line "NAME PASS|FAIL ...")
# kind: (script, its arguments after the package, W4060_SPEED unless the caller set one). W4060_BURST passes through as it is. 21.12: battles on win4060 at 4x (same verdict and sinks as 1x).
SCRIPTED = {'menu_mouse': ('MENU_MOUSE', ['win4060'], '4'), 'menu_side': ('MENU_SIDE', ['win4060'], '4'), 'checkpoint': ('CHECKPOINT', ['win4060', 'REL'], '1'), 'siege': ('SIEGE_REL', [], '1')}
ALL = list(FLIGHTS) + list(SCRIPTED)


def same_game(a, b):
    """21.12: a judge fix committed during the gate (tools/ only) must not force a rebuild: the gate's commit may follow the package's
    when b descends from a and every change between them is under tools/"""
    if git('merge-base', '--is-ancestor', a, b, ok=True).returncode: return False
    files = [f for f in git('diff', '--name-only', a, b, ok=True).stdout.split('\n') if f.strip()]
    return all(f.startswith('tools/') for f in files)


def tag(n): return n.lower().replace('.', '')
def package(n): return '%s/out/package/%s' % (cfg('tree'), n)


def mod_changes(tree):
    """MOD_CHANGES.tsv is what port.py changes would write"""
    c = tree + '/src/x64/clean'
    rows = {l.rstrip('\r\n') for f in os.listdir(c + '/changes') if f.endswith('.tsv') for l in open(c + '/changes/' + f, encoding='utf-8') if l.strip()}
    have = open(c + '/MOD_CHANGES.tsv', encoding='utf-8').read().rstrip('\n').split('\n')
    return have[1:] == sorted(rows)


def check_tree():
    t = cfg('tree'); bad = []
    d = git('status', '--porcelain', '--untracked-files=no')
    if d: bad.append('changes that are not committed:\n    ' + '\n    '.join(d.split('\n')[:6]))
    if git('diff', '--name-only', '--diff-filter=U'): bad.append('unmerged files')
    m = git('grep', '-lIE', r'^(<<<<<<<|>>>>>>>) ', '--', '.', ':!*.md', ok=True).stdout.strip()
    if m: bad.append('conflict markers in ' + m.replace('\n', ' ')[:200])
    if not mod_changes(t): bad.append('MOD_CHANGES.tsv is not up to date: python -B src/x64/clean/port.py changes')
    r = kit.py(t + '/tools/build/exe_names.py', 'check', cwd=t)
    if r.returncode: print('WARNING (not a stop, owner 22.12 "chỉ kiểm phần cần kiểm"): exe_names.py check FAILED:\n' + r.stdout.strip()[-3000:] + '\n*** the names limits only go down: put this right before the next merge ***')   # number spelling is bookkeeping
    if git('merge-base', '--is-ancestor', 'main', 'HEAD', ok=True).returncode: bad.append('HEAD does not contain main, the installed release: work of it would be lost')
    s = stray(git('status', '--ignored', '--porcelain', '--', 'src', ok=True).stdout)
    if s: bad.append('ignored sources the checks would read (21.12: an old clean/gen_src made fixed_limits fail), move them to out/: ' + ' '.join(s[:6]))
    return git('rev-parse', 'HEAD'), git('branch', '--show-current'), bad


def stray(porcelain):
    """ignored folders or source files under src/ that are not build output: the checks walk src/ and read them"""
    out = []
    for l in porcelain.splitlines():
        if not l.startswith('!! '): continue
        p = l[3:].strip().strip('"')
        if p.rstrip('/').split('/')[-1] in ('obj', '__pycache__') or not (p.endswith('/') or p.endswith(('.cpp', '.h', '.hpp', '.inc', '.c', '.inl'))): continue
        out.append(p)
    return out


def imports(p):
    """{(dll, function)} of a 64-bit exe"""
    b = open(p, 'rb').read(); pe = struct.unpack_from('<I', b, 60)[0]; n, o = struct.unpack_from('<H', b, pe + 6)[0], struct.unpack_from('<H', b, pe + 20)[0]; opt = pe + 24
    S = [struct.unpack_from('<IIII', b, opt + o + 40 * i + 8) for i in range(n)]
    at = lambda r: next(r - va + ro for vs, va, rs, ro in S if va <= r < va + max(vs, rs)); z = lambda a: b[a:b.index(b'\0', a)].decode()
    out = set(); d = at(struct.unpack_from('<I', b, opt + 120)[0])
    while True:
        olt, _, _, nm, ft = struct.unpack_from('<IIIII', b, d); d += 20
        if not nm: return out
        t, dll = at(olt or ft), z(at(nm)).lower()
        while (v := struct.unpack_from('<Q', b, t)[0]): t += 8; out.add((dll, '#%d' % (v & 0xffff) if v >> 63 else z(at(v & 0x7fffffff) + 2)))


def gate(n):
    """(PASS | FAIL | INFRA | SKIPPED | RUNNING | MISSING, commit the gate judged, text)"""
    f = package(n) + '/FAULTSIM_GATE.txt'
    if not os.path.exists(f): return ('RUNNING' if os.path.exists(package(n) + '/faultsim_gate.log') else 'MISSING'), '', 'no verdict yet'
    t = open(f, encoding='utf-8', errors='replace').read()
    if t.startswith('PENDING'): return 'RUNNING', '', t.split('\n')[0][:200]   # 21.12: the gate writes PENDING when it starts; it was read as MISSING
    m = re.match(r'(PASS|FAIL|INFRA|SKIPPED)\b', t); c = re.search(r'\bg_([0-9a-f]{7,40})\b', t)
    return m[1] if m else 'MISSING', c[1] if c else '', '; '.join(l[:150] for l in t.split('\n') if re.match(r'\w+ +FAIL', l))[:900] or t.split('\n')[0][:200]


def player_console(S, n, a):
    """player.py with its whole output and a last line "exit N" in out/player_<tag>.console"""
    t = cfg('tree'); con = '%s/out/player_%s.console' % (t, tag(n))
    if os.path.exists(con): os.replace(con, con[:-8] + time.strftime('_%H%M%S') + '.console')
    # 22.12 owner ("Bo bai kiem"): a release build skips the source checks (player.py --no-checks keeps the build guards); --checks runs them all
    skip = not a.checks and '--no-checks' in open(t + '/tools/build/player.py', encoding='utf-8', errors='replace').read()
    S['checks'] = 'skipped by the owner\'s decision 22.12 (player.py --no-checks)' if skip else 'run'; S.save()
    with open(con, 'w', encoding='utf-8') as f: r = kit.py('tools/build/player.py', *(['--jobs', str(a.jobs)] if a.jobs else []), *(['--no-checks'] if skip else []), cwd=t, env=kit.build_env(), stdout=f, stderr=-2)
    open(con, 'a', encoding='utf-8').write('\nexit %d\n' % r.returncode)
    if r.returncode: refuse('player.py ended with %d, see %s:\n%s' % (r.returncode, con, '\n'.join(open(con, encoding='utf-8', errors='replace').read().strip().split('\n')[-8:])[-900:]))
    return con


def build(a):
    n, t = a.n, cfg('tree'); S = kit.State(n, a.dry); D = S.setdefault('steps', {}); fz = '%s/out/freeze_%s' % (t, tag(n)); exe = package(n) + '/BSP64/' + kit.EXE
    commit, branch, bad = check_tree(); print('tree %s at %s (%s)' % (t, commit[:9], branch or 'no branch'))
    p = kit.dlss_problem(kit.build_env())
    if p: bad.append(p + ' (dlss_sdk in local.json.release or BSP_DLSS_SDK)')
    elif 'BSP_DLSS_SDK' not in kit.build_env(): print('NOTE: no DLSS SDK configured (dlss_sdk in local.json.release): the renderer is built without DLSS')
    hits = published_hits(publish_tree(commit))[0]                          # 23.12: the privacy check of install, at build time: fail before hours of building
    if hits: bad.append('private words in %d lines of the tree that install would publish: %s' % (len(hits), ' | '.join(hits[:4])))
    if bad:
        if a.dry: print('REFUSED, a real build would stop here:\n  ' + '\n  '.join(bad))
        else: refuse('\n  '.join(bad))
    if a.start:
        if a.start not in STEPS: refuse('--from takes one of ' + ' '.join(STEPS))
        for s in STEPS[STEPS.index(a.start):]: D.pop(s, None)
    if D.get('tree') and D['tree'] != commit and not D.get('freeze') and not os.path.exists(package(n)) and not os.path.exists(fz):
        # 22.12 (owner): no freeze or package was made from the old commit, so nothing would be written over: start again from tree by itself
        print('the branch moved from %s to %s since this build began; no freeze or package was made yet: going on as --from tree' % (D['tree'][:9], commit[:9]))
        for s in STEPS: D.pop(s, None)
    if D.get('tree') and D['tree'] != commit: refuse('the branch moved from %s to %s since this build began: build again with --from tree, under a new name if the package is made' % (D['tree'][:9], commit[:9]))
    left = [s for s in STEPS if not D.get(s)]; print('done: %s\nto do: %s' % (' '.join(s for s in STEPS if D.get(s)) or '-', ' '.join(left) or 'nothing'))
    if 'pack' in left and S.get('packing') and os.path.exists(package(n)) and not a.dry:
        print('a pack of this command stopped at %s: its half package goes to %s' % (S['packing'], set_aside(package(n))))
    for s, p in (('freeze', fz), ('pack', package(n))):
        if s in left and os.path.exists(p):
            e = '%s exists and is not from this command: choose a new name, nothing is written over' % p
            if not a.dry: refuse(e)
            print('REFUSED, a real build would stop here: ' + e)
    if a.data: record_data(S, a.data)
    elif S.get('data'): data_now(S); print('data overlay %s (%d files) as recorded' % (S['data']['id'], S['data']['files']))
    if a.dry: print('DRY: nothing built'); return 0
    for s in left:
        print('%s %s' % (time.strftime('%H:%M:%S'), s), flush=True)
        if s == 'tree': v = commit
        elif s == 'player': v = {'console': player_console(S, n, a), 'boot': kit.digest(t + '/out/player/freeze/boot.exe')}
        elif s == 'freeze':
            if git('rev-parse', 'HEAD') != commit or git('status', '--porcelain', '--untracked-files=no'): refuse('the tree was changed during the build')
            if kit.digest(t + '/out/player/freeze/boot.exe') != D['player']['boot']: refuse('out/player/freeze is another build by now: --from player')
            set_aside(fz + '.part'); shutil.copytree(t + '/out/player/freeze', fz + '.part'); os.replace(fz + '.part', fz); v = kit.digest(fz + '/boot.exe')   # 23.12: a stopped copy no longer blocks
            if v != D['player']['boot']: refuse('the freeze copy differs')
        elif s == 'pack':
            S['packing'] = kit.stamp(); S.save()                           # 23.12: a pack that dies leaves a half package; this mark says it is ours to set aside
            try:
                r = kit.py('tools/build/pack_player.py', n, '--freeze', fz, cwd=t, env=kit.build_env()); open('%s/out/pack_%s.log' % (t, tag(n)), 'w', encoding='utf-8').write(r.stdout)
                if r.returncode: refuse('pack_player.py: ' + r.stdout[-500:])
                flights.verify_package(package(n)); v = kit.digest(exe)
                if v != D['freeze']: refuse('the exe of the package is not the frozen one')
            except kit.Refused as e:
                g = set_aside(package(n)); raise kit.Refused('%s%s' % (e, '\n  the half package was moved to %s: run the same command again' % g if g else ''))
            S.pop('packing', None)
        elif s == 'imports':
            x, y = imports(cfg('game') + '/' + kit.EXE), imports(exe); v = {'new': sorted(map(list, y - x)), 'gone': sorted(map(list, x - y)), 'count': len(y)}
            print('  imports %d -> %d, new %s, gone %s' % (len(x), len(y), v['new'], v['gone']))
            if v['new']: print('  LOOK: a new import can stop the game on an older Windows')
        else:
            for _ in range(30):
                if gate(n)[0] != 'MISSING': break
                time.sleep(1)
            v = gate(n)[0]
            if v in ('MISSING', 'SKIPPED'): refuse('the judge gate did not start: %s/faultsim_gate.log' % package(n))
        D[s] = v; S.save()
    print('package %s ready, exe %s. Next: release.py fly %s' % (n, D['pack'][:12], n)); kit.status('release.py: package %s built from %s, gate %s' % (n, commit[:9], gate(n)[0])); return 0


def set_aside(p):
    """a half folder this command made goes to <its folder>/_failed/<name>_<time> (kept, not deleted); returns where, '' when there was none"""
    if not os.path.exists(p): return ''
    g = '%s/_failed/%s_%s' % (os.path.dirname(p), os.path.basename(p), time.strftime('%d%H%M%S')); i = 1
    while os.path.exists(g + ('_%d' % i if i > 1 else '')): i += 1
    g += '_%d' % i if i > 1 else ''; os.makedirs(os.path.dirname(g), exist_ok=True)
    for k in range(10):                                                        # a scanner may still hold a file of the dead pack for a moment
        try: os.replace(p, g); return g
        except PermissionError:
            if k == 9: raise
            time.sleep(1)


def data_files(d):
    """{path as written: md5} of a data overlay folder, after bundle.py's layout checks (game folders only, no working copies, no empty file)"""
    return {v[0]: v[2] for v in bundle.overlay([d]).values()}


def data_id(md5): return hashlib.sha256(''.join('%s %s\n' % (h, r) for r, h in sorted(md5.items())).encode()).hexdigest()[:16] if md5 else ''


def record_data(S, d):
    """build --data DIR: the data overlay of the release (B20.5), its md5 per file; a new or changed overlay makes every flight fly again (data_overlay id)"""
    d = os.path.abspath(d).replace('\\', '/'); md5 = data_files(d); old = S.get('data')
    sg = cfg('tree') + '/tools/checks/scene_grid.py'                       # 22.12 (B20.51: IJN12, USN13, JM05 STOP in RegisterNodeCells): every unit inside its scene's spatial grid
    if os.path.exists(sg):
        r = kit.py(sg, cfg('game'), d)
        if r.returncode: refuse('the data overlay puts units outside the spatial grid (tools/checks/scene_grid.py): ' + r.stdout.strip()[-400:])
    mb = cfg('tree') + '/tools/checks/mode_boxes.py'                       # 24.12 (siege11 Lua error): every skirmish mode makes the units the sold game's scene makes
    if os.path.exists(mb):
        r = kit.py(mb, 'auto', d)
        if r.returncode: refuse('the data overlay loses units of a skirmish mode (tools/checks/mode_boxes.py; layer modebox missing?): ' + r.stdout.strip()[-400:])
    if old and old['id'] != data_id(md5): print('data overlay changed (%s -> %s): the flights fly again' % (old['id'], data_id(md5)))
    S['data'] = {'dir': d, 'id': data_id(md5), 'files': len(md5)}; S['data_md5'] = md5; S.save(); print('data overlay %s: %d files, id %s' % (d, len(md5), S['data']['id']))


def data_now(S):
    """(folder, id) of the recorded data overlay, ('', '') without one; refused when the folder changed since it was recorded"""
    D = S.get('data')
    if not D: return '', ''
    if not os.path.isdir(D['dir']): refuse('the data overlay %s is gone' % D['dir'])
    md5 = data_files(D['dir'])
    if md5 != S.get('data_md5'):
        x = sorted(set(md5) ^ set(S.get('data_md5', {}))) or sorted(k for k in md5 if md5[k] != S['data_md5'][k])
        refuse('the data overlay %s changed since it was recorded (%s): release.py build %s --data <dir> again, then fly' % (D['dir'], ', '.join(x[:4]), S.get('name', 'N')))
    return D['dir'], D['id']


def backups(): return cfg('bundle_backups') if 'bundle_backups' in cfg() else os.path.dirname(cfg('mod')) + '/_backup_KK_original'


def undo_data(a):
    """the backup install_bundle.py made (pre_NAME/game/.., pre_NAME/assets/.., added.txt) goes back; every copy is compared"""
    S = kit.State(a.n, a.dry); D = S.get('install', {}).get('data')
    if not D: refuse('no data overlay of %s was installed by release.py' % a.n)
    if S['install'].get('data_undone'): refuse('the data of %s was undone already (%s)' % (a.n, S['install']['data_undone']))
    b = '%s/pre_%s' % (backups(), D['name'])
    if not os.path.exists(b + '/added.txt'): refuse('no backup %s (added.txt missing)' % b)
    back = [(p, cfg('game') + '/' + r[5:]) for r, p in kit.files(b).items() if r.startswith('game/')] + [(p, cfg('main') + '/assets/' + r[7:]) for r, p in kit.files(b).items() if r.startswith('assets/')]
    gone = [l.strip() for l in open(b + '/added.txt', encoding='utf-8').read().split('\n') if l.strip()]
    print('%s: %d files back from %s, %d added files deleted' % (a.n, len(back), b, len(gone)))
    if a.dry: print('DRY: nothing done'); return 0
    kit.need_owner_away()
    for p, q in back:
        shutil.copyfile(p, q + '.new'); os.replace(q + '.new', q)
        if kit.digest(p) != kit.digest(q): refuse('UNDO NOT COMPLETE: %s differs from its backup' % q)
    for q in gone:
        if os.path.exists(q): os.remove(q)
    S['install']['data_undone'] = kit.stamp(); S.save(); kit.status('release.py: data overlay of %s undone (%d back, %d deleted)' % (a.n, len(back), len(gone))); print('undone'); return 0


def meant(n):
    """exe sha of package N, after the check that the folder really holds N"""
    p = package(n)
    if not os.path.exists(p + '/SHA256.txt'): refuse('no package %s' % p)
    flights.verify_package(p); b = open(p + '/BSP64/bin/build.txt').read().strip()
    if b != n: refuse('the package folder %s holds build %s' % (n, b))
    exe = kit.digest(p + '/BSP64/' + kit.EXE); w = kit.State(n, True).get('steps', {}).get('pack')
    if w and w != exe: refuse('package %s is not the one release.py built' % n)
    return exe


def missing(S, exe, data, did=''):
    """flights that have no PASS with this exe on this game data (and this data overlay of the release); the last result of a flight counts"""
    last = {}
    for r in S.get('flights', []):
        if r['exe'] == exe and r['data'] == data and r.get('data_overlay', '') == did: last[r['kind']] = r['verdict']
    return [k for k in ALL if last.get(k) != 'PASS']


def fly(a):
    n = a.n; S = kit.State(n, a.dry); exe = meant(n); data = flights.main_manifest(a.dry); dd, did = data_now(S); todo = list(ALL) if a.again else missing(S, exe, data, did)
    print('%s exe %s, main PC data %s%s, to fly: %s' % (n, exe[:12], data[:8], ', data overlay %s (%d files)' % (did, S['data']['files']) if dd else '', ' '.join(todo) or 'nothing, all passed'))
    for k in todo:
        if k in SCRIPTED: continue
        if k in cfg('overlays') and not os.path.isdir(cfg('overlays')[k]): refuse('no test scripts for ' + k)
    if a.dry:
        for m in flights.machines(): mc = flights.Machine(m); h = mc.manifest(); print('  [%s] data %s %s, lock %s' % (m, h[:8] or 'none', 'equal' if h == data else 'will be synced', mc.busy()[:90]))
        print('DRY: nothing flown'); return 0
    if not todo: return 0
    F = []
    for k in todo:
        if k in SCRIPTED: continue
        mi, play, steps, grade = FLIGHTS[k]; ov = cfg('overlays').get(k); flights.check_steps(steps); over = [x for x in (dd, ov) if x]
        F.append(dict(kind=k, name='%s_%s_%s' % (n.replace('.', ''), k, time.strftime('%d%H%M')), mission=mi, play=play, steps=steps, grade=grade,
                      pkg=flights.make_package(package(n), over, '%s_%s' % (n, k)) if over else package(n), overlay={r: kit.digest(p, 'md5') for r, p in kit.files(ov).items()} if ov else {}))

    def done(f, r): r.pop('seen'); r.pop('used'); r['kind'] = f['kind']; r['data_overlay'] = did; S.setdefault('flights', []).append(r); S.save()
    if F: flights.fly_all(F, data, 'release:' + n, done)
    for k in todo:
        if k not in SCRIPTED: continue
        r = scripted(k, flights.make_package(package(n), [dd], '%s_data' % n) if dd else package(n)); r.update(kind=k, exe=exe, data=data, data_overlay=did)
        S.setdefault('flights', []).append(r); S.save(); print('  %s: %s' % (k, r['line']))
    left = missing(S, exe, data, did)
    print('%s: %s' % (n, 'all %d flights PASS' % len(ALL) if not left else 'NOT passed: ' + ' '.join(left))); return 1 if left else 0


def scripted(k, pkg):
    """one of SCRIPTED: refused when win4060 does not hold the main PC's game data (the scripts do not sync); verdict = the script's own summary line"""
    name, args, speed = SCRIPTED[k]; t = flights.tools(); sh = '%s/flights/%s.sh' % (t, name)
    if not os.path.exists(sh): refuse('no flight script ' + sh)
    data = flights.main_manifest(); h = flights.Machine('win4060').manifest()
    if h != data: refuse('%s: win4060 holds game data %s, the main PC %s: bash %s/w4060_sync.sh first (under the lock)' % (k, h[:8] or 'none', data[:8], t))
    env = {'W4060_SPEED': os.environ.get('W4060_SPEED') or speed, 'W4060_HR_ARGS': ''}
    if os.environ.get('W4060_BURST'): env['W4060_BURST'] = os.environ['W4060_BURST']
    out = kit.run([kit.bash(), sh, pkg, *args], env=env).stdout or ''
    line = ([l for l in out.splitlines() if l.startswith(name + ' ')] or ['%s FAIL no summary line: %s' % (name, out.strip()[-200:])])[-1].strip()
    return {'verdict': 'PASS' if line.startswith(name + ' PASS') else 'FAIL', 'line': line, 'speed': env['W4060_SPEED']}


def publish_tree(commit):
    """tree of the release without docs/git_scan.md, checked for private words; needs no working copy"""
    ix = tempfile.mktemp(prefix='bsp_pub_'); e = {'GIT_INDEX_FILE': ix}
    try:
        git('read-tree', commit, env=e); git('rm', '-q', '--cached', '--ignore-unmatch', 'docs/git_scan.md', env=e); tr = git('write-tree', env=e)
    finally:
        if os.path.exists(ix): os.remove(ix)
    return tr


def published_hits(tree):
    """(new, public): lines of the tree with a private word; public = origin/main holds the same line already"""
    sys.path.insert(0, kit.REPO + '/tools/checks'); import privacy_check as P

    X = (cfg().get('private_tree') or cfg('private')) + P.patterns() + [P.HOME, r'BEGIN [A-Z ]*PRIVATE KEY', r'\b(hf_|sk-|ghp_)[A-Za-z0-9]{20}', r'\btcli_\w{6}', r'[A-Za-z]:[\\/]+Users[\\/]+[a-z]']
    rx = '|'.join('(?i:%s)' % x[4:] if x.startswith('(?i)') else '(?:%s)' % x for x in X)            # one search: each one reads the whole tree

    def look(t):
        r = git('grep', '-nIP', '-e', rx, t, '--', ok=True)
        if r.returncode > 1: refuse('the privacy search itself failed: ' + r.stderr[-200:])
        L = [l[len(t) + 1:].split(':', 2) for l in r.stdout.split('\n') if l and re.search(rx, P.HOME_OK.sub('', l))]
        return {(f, w.strip()[:150]) for f, _, w in L}
    new = look(tree); old = look('origin/main') if new else set()
    return ['%s: %s' % x for x in sorted(new - old)], ['%s: %s' % x for x in sorted(new & old)]


MENU_FLIGHTS = ('menu_mouse', 'menu_side')   # B20.11b dlcmap (23.12): not waivable when the release changes the menu
MENU_PATHS = ('src/x64/clean/own/generated_menu/', 'src/game/ui/', 'src/game/ui_menu/', 'src/game/features/last3', 'tools/newmis/', 'tools/checks/menu_maps.py')
def menu_changed(commit, dd):
    """what of the menu this release changes: menu code against main, or a mission tree in its data overlay ([] = nothing)"""
    r = git('diff', '--name-only', 'main', commit, ok=True) if commit else None
    hit = [f for f in (r.stdout.split() if r and not r.returncode else []) if f.startswith(MENU_PATHS)]
    if dd and os.path.isfile(os.path.join(dd, 'scripts', 'datatables', 'missiontree.lua')): hit.append('data overlay: scripts/datatables/missiontree.lua')
    return hit

def install(a):
    n = a.n; S = kit.State(n, a.dry); exe = meant(n); data = flights.main_manifest(a.dry); D = S.setdefault('install', {}); bad = []
    for k in ('install_pkg', 'install_bundle', 'playing'):   # 23.12 (B20.8b: tidy moved tools/mod -> tools/mod_tools; install_pkg.sh was missing AFTER the backups): every tool before any step
        if not os.path.isfile(cfg(k)): bad.append('config %s: no file %s' % (k, cfg(k)))
    try: dd, did = data_now(S)
    except kit.Refused as e: dd, did = '', ''; bad.append(str(e))
    v, g, text = gate(n)
    gw = 'gate' in (a.waive or '').split(',') and a.why and len(a.why) >= 10   # 21.12: the owner may waive the gate ("Lỗi máy chấm thì bỏ qua, cài luôn")
    if v != 'PASS' and not (gw and v in ('FAIL', 'INFRA', 'RUNNING', 'PENDING')): bad.append('judge gate: %s. %s' % (v, text))   # 22.12 owner: "Nhanh test, cài" - a gate still running may be waived too
    r = git('rev-parse', '--verify', '-q', g + '^{commit}', ok=True) if g else None; commit = r.stdout.strip() if r and not r.returncode else ''
    b = S.get('steps', {}).get('tree')
    if gw and v != 'PASS' and b: commit = b                                  # waived: the gate's commit does not bind; the package's own tree is what is installed
    if not commit: bad.append('the gate names no commit of this repository')
    elif b and b != commit and not same_game(b, commit): bad.append('the gate judged %s, the package was built from %s, and they differ outside tools/' % (commit[:9], b[:9]))
    elif git('merge-base', '--is-ancestor', 'main', commit, ok=True).returncode: bad.append('%s does not contain main' % commit[:9])
    if 'game' not in D:
        m = missing(S, exe, data, did); w = [x for x in (a.waive or '').split(',') if x]
        if w and (not a.why or len(a.why) < 10): bad.append('--waive needs --why "the owner\'s words"')
        elif [x for x in w if x not in ALL + ['gate']]: bad.append('--waive takes gate or flights of: ' + ' '.join(ALL))
        elif [x for x in w if x in MENU_FLIGHTS] and menu_changed(commit, dd): bad.append('--waive %s refused: the release changes the menu (%s); B20.11 went out with MENU_MOUSE waived and crashed on opening a side campaign page' % (','.join(x for x in w if x in MENU_FLIGHTS), menu_changed(commit, dd)[0]))
        elif w: m = [x for x in m if x not in w]; D['waived'] = {'flights': w, 'why': a.why}   # 21.12: the owner waives a flight (it is flown with the next big build)
        if m: bad.append('no PASS with this exe on the present game data (%s): %s -> release.py fly %s' % (data[:8], ' '.join(m), n))
    if not a.note or len(a.note) < 10: bad.append('--note "what is new" is missing')
    elif kit.private_hits(a.note): bad.append('the note holds ' + kit.private_hits(a.note)[0][0])
    if commit:
        tr = publish_tree(commit); hits, public = published_hits(tr)
        if public: print('published already, look at them: %d lines, %s' % (len(public), ' | '.join(sorted({x.split(':')[0] for x in public}))))
        if hits: bad.append('private words in %d lines of the published tree: %s' % (len(hits), ' | '.join(hits[:4])))
    away = kit.owner_away()[0]
    if not away and 'game' not in D: bad.append('the game runs on the main PC, or it cannot be told')
    print('%s exe %s, gate %s (%s), data %s, installed now %s' % (n, exe[:12], v, commit[:9] or '?', data[:8], kit.installed()[0]))
    if bad:
        if not a.dry: refuse('nothing installed:\n  ' + '\n  '.join(bad))
        print('REFUSED, a real installation would stop here:\n  ' + '\n  '.join(bad))
    if dd and 'data' not in D: print('data overlay %s: %d files, installed after the exe by install_bundle.py (backup, undo: release.py undo-data %s)' % (did, S['data']['files'], n))
    if a.dry: print('DRY: nothing done. To do: ' + ', '.join(x for x in ('game', 'data', 'main', 'publish', 'handoff') if x not in D and (x != 'data' or dd))); return 1 if bad else 0

    if 'game' not in D:
        kit.need_owner_away(); bundle.save_guard()
        r = kit.py(cfg('mod') + '/tools/bsptool/snapshot.py', 'take', 'pre_' + n.replace('.', ''), '--game', cfg('game').replace('/', '\\'))
        if r.returncode: refuse('snapshot.py: ' + r.stdout[-300:])
        print('snapshot ' + r.stdout.strip().replace('\n', ', ')); kit.need_owner_away()
        r = kit.run([kit.bash(), cfg('install_pkg'), package(n) + '/BSP64', n, a.note]); print(r.stdout.strip()[-700:])
        if r.returncode: refuse('install_pkg.sh ended with %d' % r.returncode)
        wrong = [f for f, p in kit.files(package(n) + '/BSP64').items() if not re.match(r'(user|setup)/|boot\.ini$|bin/build\.txt$', f) and (not os.path.exists(cfg('game') + '/' + f) or kit.digest(cfg('game') + '/' + f) != kit.digest(p))]
        if wrong or kit.installed() != (n, exe): refuse('INSTALLED FILES DIFFER FROM THE PACKAGE, undo with the backup above: ' + ', '.join(wrong[:6]))
        D['game'] = kit.stamp(); S.save(); r = kit.py(cfg('tree') + '/tools/checks/mission_counts.py', '--selftest', cwd=cfg('tree')); print('mission scripts: %s %s' % ('ok' if not r.returncode else 'FAIL', r.stdout.strip()[-200:]))
    if dd and 'data' not in D:
        kit.need_owner_away(); name = '%s_DATA_%s' % (tag(n).upper(), time.strftime('%Y%m%d_%H%M'))
        r = kit.py(cfg('install_bundle'), name, 'data of %s: %s' % (n, a.note), dd); print(r.stdout.strip()[-500:])
        wrong = [rel for rel, h in S['data_md5'].items() if not os.path.exists(cfg('game') + '/' + rel) or kit.digest(cfg('game') + '/' + rel, 'md5') != h]
        if r.returncode or wrong: refuse('DATA NOT INSTALLED COMPLETELY (exe is), undo: release.py undo-data %s after the backup pre_%s exists: %s' % (n, name, ', '.join(wrong[:6]) or r.stdout[-200:]))
        D['data'] = {'name': name, 'id': did, 'files': len(S['data_md5']), 'time': kit.stamp()}; S.save(); print('data overlay installed and compared: %d files (backup pre_%s)' % (len(S['data_md5']), name))
    if 'main' not in D: git('branch', '-f', 'main', commit); D['main'] = commit; S.save(); print('main = ' + commit[:9])
    if 'publish' not in D:
        who = {'GIT_%s_%s' % (x, y): z for x in ('AUTHOR', 'COMMITTER') for y, z in (('NAME', 'BSP'), ('EMAIL', 'bsp@localhost'))}
        c = git('commit-tree', tr, '-p', 'origin/main', '-m', '%s: %s' % (n, a.note), '-m', 'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>', env=who)
        git('update-ref', 'refs/heads/publish', c); D['publish'] = c; S.save(); print('publish = %s (not pushed: the owner does that)' % c[:9])
    if 'handoff' not in D:
        f = max(glob.glob(cfg('handoff')), key=os.path.getmtime)
        open(f, 'a', encoding='utf-8').write('\n- %s INSTALLED %s (exe %s), main = %s, publish = %s, not pushed. %s\n' % (kit.stamp(), n, exe[:12], commit[:9], D['publish'][:9], a.note))
        D['handoff'] = f; S.save(); kit.status('INSTALLED %s (exe %s), main %s' % (n, exe[:12], commit[:9]))
    print('done. The page: web.py news "CÀI %s: ..." and web.py push' % n); return 0


def show(a):
    S = kit.State(a.n, True); print('build: ' + (' '.join(s for s in STEPS if S.get('steps', {}).get(s)) or 'not by this command')); print('gate: %s %s %s' % gate(a.n))
    for r in S.get('flights', []): print(r['line'])
    print('data overlay: %s' % ('%s, %d files, id %s' % (S['data']['dir'], S['data']['files'], S['data']['id']) if S.get('data') else '-'))
    print('checks: %s' % (S.get('checks') or '-')); print('install: %s' % (S.get('install') or 'no')); return 0


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, allow_abbrev=False); p.add_argument('cmd', choices=('build', 'fly', 'install', 'status', 'undo-data', 'rollback')); p.add_argument('n')
    p.add_argument('--dry', action='store_true'); p.add_argument('--jobs', type=int); p.add_argument('--from', dest='start'); p.add_argument('--again', action='store_true'); p.add_argument('--note'); p.add_argument('--checks', action='store_true'); p.add_argument('--waive'); p.add_argument('--why'); p.add_argument('--data'); p.add_argument('--linux', action='store_true'); a = p.parse_args(argv)
    try:
        if a.linux or linux.NAME.fullmatch(a.n):
            if not a.linux: refuse('%s is a Linux name: add --linux' % a.n)
            if a.cmd == 'undo-data': refuse('undo-data is not in the Linux lane')
            return linux.main(a)
        if a.cmd == 'rollback': refuse('rollback is for the Linux lane (--linux)')
        if not re.fullmatch(r'B\d+\.\d+[a-z]?\w*', a.n): refuse('N is a name as B10.105 or B10.105b')
        if a.data and a.cmd != 'build': refuse('--data belongs to build (it is recorded with the release)')
        return {'build': build, 'fly': fly, 'install': install, 'status': show, 'undo-data': undo_data}[a.cmd](a)
    except kit.Refused as e: print('REFUSED: %s' % e); return 1


if __name__ == '__main__': sys.exit(main())
