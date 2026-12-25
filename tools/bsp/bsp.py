"""bsp.py - ONE entry for the BSP scripts. It only dispatches: no script is changed, each keeps its own checks, locks and logs.

  python -B tools/bsp/bsp.py list [AREA]               areas and commands
  python -B tools/bsp/bsp.py AREA COMMAND [args ...]   run the existing script with the arguments as they are
  python -B tools/bsp/bsp.py which AREA COMMAND        print the resolved path, run nothing
  python -B tools/bsp/bsp.py selftest [--strict]       every dispatched path exists + a missing target is caught (plant)

Areas: release web fly lock build check data models saves linux agents ops (tools/bsp/registry.json).
The jobs of one release (docs/WORKFLOW.md): data stage -> release build N --data DIR -> lock machines -> release fly N -> release install N --note T -> web row/news/push.
Roots: g2d = this tree, mod = BSP_MOD or C:/BSP/Battlestation Pacifics/MOD, sub = <mod>/agents/sub (BSP_OPS_ROOT/agents/sub when set),
relkit = <tree>/tools/release, else BSP_RELKIT or E:/BSP_wt/relkit_wt/tools/release (until the relkit branch is merged).
kit = BSP_KIT or D:/BSP_work/kit: the flight kit; the machine locks and flights run only from there (lockfix 24.12).
selftest: a root that does not exist on this machine is SKIP (ok on Linux hosts); --strict makes it a failure."""
import json, os, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, '..', '..'))
for _s in (sys.stdout, sys.stderr): _s.reconfigure(encoding='utf-8', errors='replace')   # 23.12: Vietnamese help text on a cp1252 console
RUNNER = {'py': [sys.executable, '-B'], 'sh': ['bash'], 'ps1': ['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File']}


def roots():
    mod = os.environ.get('BSP_MOD') or 'C:/BSP/Battlestation Pacifics/MOD'
    ops = os.environ.get('BSP_OPS_ROOT')
    sub = (ops if ops else mod) + '/agents/sub'
    rel = TREE + '/tools/release'
    if not os.path.isdir(rel): rel = os.environ.get('BSP_RELKIT') or 'E:/BSP_wt/relkit_wt/tools/release'
    return {'g2d': TREE, 'mod': mod, 'sub': sub, 'relkit': rel, 'kit': os.environ.get('BSP_KIT') or 'D:/BSP_work/kit'}   # lockfix 24.12: the ONE flight kit (TRAIN.md rule 15)


def load(path=None):
    d = json.load(open(path or os.path.join(HERE, 'registry.json'), encoding='utf-8'))
    return {k: v for k, v in d.items() if not k.startswith('_')}


def resolve(reg, area, cmd):
    e = reg[area][cmd]; return e, os.path.normpath(os.path.join(roots()[e['root']], e['path']))


def selftest(reg, strict=False):
    """returns (checked, skipped, missing list)"""
    r = roots(); ok = skip = 0; bad = []
    for a, cmds in reg.items():
        for c, e in cmds.items():
            if e['run'] not in RUNNER and e['run'] != 'cs': bad.append('%s %s: unknown run kind %r' % (a, c, e['run'])); continue
            if not os.path.isdir(r[e['root']]):
                if strict: bad.append('%s %s: root %s missing: %s' % (a, c, e['root'], r[e['root']]))
                else: skip += 1
                continue
            p = os.path.join(r[e['root']], e['path'])
            if os.path.exists(p): ok += 1
            else: bad.append('%s %s: %s' % (a, c, p))
    return ok, skip, bad


def main(argv):
    reg = load()
    if not argv or argv[0] in ('-h', '--help', 'help'): print(__doc__); argv = ['list']   # 23.12: --help lists every command too
    if argv[0] == 'list':
        for a in sorted(reg):
            if len(argv) > 1 and argv[1] != a: continue
            print(a)
            for c, e in sorted(reg[a].items()): print('  %-14s %s' % (c, e['help']))
        return 0
    if argv[0] == 'selftest':
        ok, skip, bad = selftest(reg, '--strict' in argv)
        print('selftest: %d paths exist, %d skipped (root absent), %d missing' % (ok, skip, len(bad)))
        for b in bad: print('  MISSING ' + b)
        # plant: a registry that names a file that does not exist must be caught
        plant = {'plant': {'gone': {'root': 'g2d', 'path': 'tools/bsp/__no_such_script__.py', 'run': 'py', 'help': 'planted'}}}
        _, _, pb = selftest(plant)
        print('plant: %s' % ('caught' if pb else 'NOT CAUGHT'))
        return 1 if bad or not pb else 0
    if argv[0] == 'which' and len(argv) == 3:
        if argv[1] not in reg or argv[2] not in reg[argv[1]]: print('unknown: %s %s' % (argv[1], argv[2])); return 2
        print(resolve(reg, argv[1], argv[2])[1]); return 0
    if len(argv) < 2 or argv[0] not in reg or argv[1] not in reg[argv[0]]:
        print('unknown command; try: bsp.py list'); return 2
    e, p = resolve(reg, argv[0], argv[1])
    if e['run'] == 'cs' or not os.path.exists(p): print(('not runnable here: ' if e['run'] == 'cs' else 'MISSING: ') + p); return 2
    return subprocess.call(RUNNER[e['run']] + [p] + e.get('args', []) + argv[2:])


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
