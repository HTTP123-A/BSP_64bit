"""bundle.py - a model or data bundle: test flight, then installation of exactly what flew.

  bundle.py fly NAME OVERLAY [OVERLAY..] [--mission IJN12] [--play 60] [--with DIR] [--steps "..."] [--extra k=v] [--d3d9 k=v] [--testini k=v] [--on win4060|lg] [--limit 900]
      OVERLAY = folder laid out as the game folder (models/.., scripts/..). --with = files for the test only (a mission script that calls the ships), never installed.
      Package = the INSTALLED build + overlay. Fly again with another mission: the files seen in use add up. Verdict and list of the files nobody read are printed.
  bundle.py status NAME
  bundle.py install NAME OVERLAY [OVERLAY..] --note "text for the log" [--unseen "FILE=reason"]
      only when a flight passed, the overlay on disk is the one that flew, every file was read in a flight (or has --unseen with a reason) and no file of the game
      that it replaces was changed since the flight (it would undo another bundle).
Both take --dry: all checks that only read, nothing copied, flown or installed."""
import argparse, os, re, sys, time
import flights, kit
from kit import cfg, refuse
DOC = re.compile(r'(^|/)(_ultra_tools/|readme|credits)', re.I)                 # papers, not game data
JUNK = re.compile(r'\.(bak|pre_\w+|new|old|tmp|psd|blend|orig|rej|py|ps1)$|~$', re.I)
EMPTY_OK = re.compile(r'^lockit/[^/]+\.lan\d*x$', re.I)     # 23.12: lockit/<lang>.lanx companions are 0 bytes in the game too; a missing one crashes the boot
CANARY = 'models/_relkit_not_for_the_game.txt'


def overlay(dirs):
    """{small relative path: (path as written, file, md5)}"""
    F = {}; g = {d.lower() for d in os.listdir(cfg('game'))}
    for o in dirs:
        if ';' in o: refuse('";" in the overlay path: ' + o)
        if not os.path.isdir(o): refuse('no overlay folder: %s (a path with spaces needs quotes; in Git Bash write / instead of \\)' % o)
        for rel, p in kit.files(o).items():
            k = rel.lower(); h = kit.digest(p, 'md5')
            if k in F and F[k][2] != h: refuse('two overlays hold different versions of ' + rel)
            if rel.split('/')[0].lower() not in g: refuse('%s: the game has no folder or file "%s". OVERLAY must be laid out as the game folder' % (rel, rel.split('/')[0]))
            if JUNK.search(rel): refuse('%s is a working copy, not for the game' % rel)
            if os.path.getsize(p) == 0 and not EMPTY_OK.search(rel): refuse('%s is empty' % rel)   # 23.12: the game itself ships empty lockit companions (englishauthentic.lanx)
            F[k] = (rel, p, h)
    if not F: refuse('the overlay has no file')
    return F


def target(rel):
    q = cfg('game') + '/' + rel; return kit.digest(q, 'md5') if os.path.exists(q) else None


def base():
    """folder of the package whose exe is the installed one"""
    n, exe = kit.installed(); p = '%s/out/package/%s' % (cfg('tree'), n)
    if not os.path.exists(p + '/SHA256.txt'): refuse('no package %s of the installed build' % p)
    flights.verify_package(p)
    if kit.digest(p + '/BSP64/' + kit.EXE) != exe: refuse('package %s is not the installed exe (%s)' % (n, exe[:12]))
    return n, p


def coverage(F, recs, reasons):
    """(files of the overlay that no passed flight read, files that count through a twin): a file with the same bytes as one that was read counts (the _enemy copies of a plane)"""
    used = {k for r in recs if r['verdict'] == 'PASS' for k in r['used'] if k in F and r['seen'].get(k) == F[k][2]}; same = {F[k][2] for k in used}
    return [F[k][0] for k in sorted(F) if k not in used and F[k][2] not in same and not DOC.search(k) and k not in reasons], [F[k][0] for k in sorted(F) if k not in used and F[k][2] in same]


def fly(a):
    S = kit.State('bundle_' + a.name, a.dry); F = overlay(a.overlay); W = overlay(a.test) if a.test else {}
    flights.check_steps(a.steps); ini = {k: flights.settings(getattr(a, k), '--' + k) for k in ('extra', 'd3d9', 'testini')}
    both = sorted(set(F) & set(W))
    if both: refuse('--with replaces files of the bundle itself, so the bundle would not be what flies: ' + ', '.join(both))
    n, b = base(); data = flights.main_manifest(a.dry); there = sum(target(v[0]) == v[2] for v in F.values())
    print('bundle %s: %d files over build %s, data %s%s' % (a.name, len(F), n, data[:8], '; %d are in the game already' % there if there else ''))
    run = re.sub(r'\W', '_', 'BUN_%s_%s_%s' % (a.name, a.mission, time.strftime('%d%H%M')))
    if a.dry:
        print('DRY: would make out/package_test/%s_<content>, sync if needed and fly %s play %s as %s%s' % (a.name, a.mission, a.play, run, ''.join('; %s %s' % x for x in ini.items() if x[1])))
        for m in [a.on] if a.on else flights.machines():
            mc = flights.Machine(m); h = mc.manifest(); print('  [%s] data %s %s, lock %s' % (m, h[:8] or 'none', 'equal' if h == data else 'will be synced', mc.busy()[:90]))
        return 0
    can = cfg('tree') + '/out/release/canary'; kit.write(can + '/' + CANARY, 'nobody reads this file: a flight that shows it as read proves nothing about the other files\n')
    pk = flights.make_package(b, a.overlay + a.test + [can], a.name); before = {v[0]: target(v[0]) for v in F.values()}; R = []
    f = dict(ini, name=run, pkg=pk, mission=a.mission, play=a.play, steps=a.steps, limit=a.limit, overlay={v[0]: v[2] for v in list(F.values()) + list(W.values())})

    def done(_, r):
        if CANARY in r['used']: r['verdict'] = 'INCONCLUSIVE'; r['line'] = 'INCONCLUSIVE (the control file counts as read, the access times mean nothing) ' + r['line']; print(r['line'])
        r.update(replaces=before, pkg=pk, mission=a.mission); S.setdefault('flights', []).append(r); S.save(); R.append(r)
    flights.fly_all([f], data, 'bundle:' + a.name, done, a.on)
    report(F, S['flights'], {}); return 0 if R[-1]['verdict'] == 'PASS' else 1


def report(F, recs, reasons):
    cur = [r for r in recs if all(r['seen'].get(k) == v[2] for k, v in F.items())]; miss, twin = coverage(F, cur, reasons)
    for r in recs[-6:]: print('  ' + r['line'] + ('' if r in cur else ' | OLD: the overlay was changed after it'))
    print('%d files, %d not seen in use%s' % (len(F), len(miss), ', %d count by a twin with the same bytes' % len(twin) if twin else ''))
    for m in miss: print('  nobody read: ' + m)
    return cur, miss


def install(a):
    S = kit.State('bundle_' + a.name, a.dry); F = overlay(a.overlay); why = {}
    if not S.get('flights'): refuse('%s never flew: bundle.py fly %s ...' % (a.name, a.name))
    for u in a.unseen or []:
        k, _, t = u.partition('=')
        if k.lower() not in F or len(t.strip()) < 8: refuse('--unseen needs "FILE=reason" with a file of the bundle and a real reason: ' + u)
        why[k.lower()] = t.strip()
    cur, miss = report(F, S['flights'], why); ok = [r for r in cur if r['verdict'] == 'PASS']
    if not cur: refuse('the overlay on disk is not the one that flew (md5 differs): fly it again')
    if not ok: refuse('no flight of this overlay passed')
    if cur[-1]['verdict'] == 'FAIL': refuse('the last flight of this overlay FAILED: ' + cur[-1]['line'])
    if miss: refuse('%d files were never read in a flight: fly a mission that needs them or give --unseen "FILE=reason"' % len(miss))
    old = [rel for rel, h in ok[-1]['replaces'].items() if rel.lower() in F and target(rel) not in (h, F[rel.lower()][2])]
    if old: refuse('the game has a newer version since the flight, this bundle would undo it; merge and fly again: ' + ', '.join(old[:6]))
    if not a.note or len(a.note) < 10: refuse('--note "what the player gets" is missing')
    now = kit.installed()[0]
    if now != ok[-1]['build']: print('note: flown on %s, installed is %s now' % (ok[-1]['build'], now))
    new = [v for v in F.values() if target(v[0]) != v[2]]; print('%d files to copy: %d replaced, %d new' % (len(new), sum(target(v[0]) is not None for v in new), sum(target(v[0]) is None for v in new)))
    if not new: refuse('every file is in the game already')
    name = a.name if re.search(r'_\d{8}$', a.name) else a.name + time.strftime('_%Y%m%d')
    if a.dry:
        away = kit.owner_away()[0]
        print('DRY: nothing copied. Would run save_guard, install_bundle.py %s (backup pre_%s) and compare every file. Owner %s' % (name, name, 'is away' if away else 'PLAYS: an installation would be refused now')); return 0
    kit.need_owner_away(); save_guard(); kit.need_owner_away()
    r = kit.py(cfg('install_bundle'), name, a.note + ''.join(' Not seen in flight: %s (%s).' % x for x in why.items()), *[os.path.abspath(o) for o in a.overlay]); print(r.stdout.strip()[-900:])
    bad = [v[0] for v in F.values() if target(v[0]) != v[2]]
    if r.returncode or bad: refuse('INSTALLATION NOT COMPLETE, look at backup pre_%s: %s' % (name, ', '.join(bad[:6]) or r.stdout[-200:]))
    S['installed'] = {'time': kit.stamp(), 'name': name}; S.save(); kit.status('INSTALLED bundle %s: %d files' % (name, len(new))); print('installed and compared: %d files' % len(F))
    if any(k.startswith('scripts/missions') for k in F): print('mission scripts: ' + kit.py(cfg('tree') + '/tools/checks/mission_counts.py', '--selftest', cwd=cfg('tree')).stdout.strip()[-300:])
    return 0


def save_guard():
    r = kit.py(cfg('mod') + '/tools/bsptool/save_guard.py', 'take'); t = r.stdout.strip(); print('saves: ' + t[:200])
    if r.returncode or not t or 'COPY DIFFERS' in t or 'saving right now' in t: refuse('save_guard.py did not make a good copy of the saves: ' + t[-200:])


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, allow_abbrev=False)
    p.add_argument('cmd', choices=('fly', 'install', 'status')); p.add_argument('name'); p.add_argument('overlay', nargs='*'); p.add_argument('--dry', action='store_true')
    p.add_argument('--mission', default='IJN12'); p.add_argument('--play', type=int, default=60); p.add_argument('--limit', type=int, default=900); p.add_argument('--with', dest='test', action='append', default=[])
    p.add_argument('--steps', default=''); p.add_argument('--on', choices=('win4060', 'lg')); p.add_argument('--note')
    for n in ('extra', 'd3d9', 'testini', 'unseen'): p.add_argument('--' + n, action='append')
    a = p.parse_intermixed_args(argv)
    try:
        if not re.fullmatch(r'\w+', a.name): refuse('NAME: letters, digits and _ only')
        if a.cmd == 'status':
            S = kit.State('bundle_' + a.name)
            for r in S.get('flights', []): print(r['line'])
            print(S.get('installed', 'not installed')); return 0
        if not a.overlay: refuse('OVERLAY is missing')
        return (fly if a.cmd == 'fly' else install)(a)
    except kit.Refused as e: print('REFUSED: %s' % e); return 1


if __name__ == '__main__': sys.exit(main())
