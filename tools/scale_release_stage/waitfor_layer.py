r"""waitfor_layer.py - layer "waitfor" of scale_release_stage (25.12): missions that wait for one certain event which the player can make impossible.
USN01: the main attack came only when a bomb, torpedo or rocket hit the convoy leader; with the bombs gone the game stood still for ever.
A second layer of the kind of mislogic_layer.py (the format of the edits stands there): waitfor_edits.txt, cases in tools/checks/mission_run/cases_waitfor.
STAGED only: no install. Run straight after mislogic (the edits look for its text), before mapedge, ijnwin and loc:
  python -B waitfor_layer.py stage OUT OVERLAY .. GAME
  python -B waitfor_layer.py check OVERLAY .. GAME [--plant] [--only ID,..]    the overlays without this layer
     L1 every edit applies, once; L2 every case plays PASS with the layer and (--plant) FAIL without it; L3 every edited mission has a case; L4 script_slips.py finds
     nothing new; L5 each edited mission can still be won and lost, also with a save and a load; L6 the cases mislogic has still pass (--only: of these missions);
     L7 mission_waits.py: no edited mission stands still after bad luck in any step (--plant: without the layer the missions of W_PLANT do)
  python -B waitfor_layer.py --selftest     no game data: the edits can be read, every mission has a case and is known by its plant; planted: a mission without a case, a plant without an edit
  BSP_STAGE_OUT=<dir> BSP_GAME=<game> python -B waitfor_layer.py [--check] [--plant]"""
import concurrent.futures, os, subprocess, sys, tempfile, types

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mislogic_layer

M = types.ModuleType('mislogic_layer_of_waitfor'); M.__file__ = mislogic_layer.__file__; exec(compile(mislogic_layer.rd(mislogic_layer.__file__), mislogic_layer.__file__, 'exec'), M.__dict__)      # a copy of its own: the settings below must not reach mislogic

M.LAYER = 'waitfor'
M.EDITS = os.environ.get('BSP_WAITFOR_EDITS') or os.path.join(M.HERE, 'waitfor_edits.txt')
OLD_CASES = os.path.join(M.RUN, 'cases')
M.CASES = os.environ.get('BSP_WAITFOR_CASES') or os.path.join(M.RUN, 'cases_waitfor')
# the mission as the owner met it: mislogic already let the main attack come when the scouts were empty. Cut that out and the old fault is back
OWNER = ('USN01', 'scripts/missions/usn/usn_1_marshall.lua', '\t\t\t-- the scouts dropped everything and no bomb hit the leader', '\t\t\tif Mission.MainAttackHere then')
JOBS = int(os.environ.get('BSP_JOBS') or 3)


def tool(name, *args): return subprocess.run([sys.executable, '-B', os.path.join(M.RUN, name), *args], capture_output=True, text=True, encoding='utf-8', errors='replace')


EVERY = 'EVERY'                                                             # the block of a script all missions use; its cases: '-- EVERY USN06: ..', played in the missions they name


def heads(folder): return [(os.path.join(folder, n), M.heads(os.path.join(folder, n))) for n in sorted(os.listdir(folder)) if n.endswith('.lua')]
def cases(folder, ids=None): return [(p, i) for p, names in heads(folder) for i in names if i != EVERY and (ids is None or i in ids)]
def covered(): return {i for _, names in heads(M.CASES) for i in names}
def missions(only=None): return sorted(i for i in {b[0] for b in M.blocks(M.rd(M.EDITS))} | covered() if i != EVERY and (not only or i in only))


def w_plant():
    """the missions that stand still without this layer: '# W_PLANT: ID ..' in the edits"""
    return [l.split(':')[1].split() for l in M.rd(M.EDITS).splitlines() if l.startswith('# W_PLANT:')][0]


def check(dirs, plant, only=None):
    bad = []
    try: made = M.build(dirs)
    except ValueError as e: print('FAIL L1 %s' % e); return 1
    blocks = M.blocks(M.rd(M.EDITS)); ids = missions(only); single = [i for i in ids if not i.startswith('MP')]; multi = [i for i in ids if i.startswith('MP')]
    for rel, (_, old, new) in made.items():
        try: M.edited(new, [b for b in blocks if b[1] == rel], rel); bad.append('L1 %s: the edits fit a second time' % rel)
        except ValueError: pass
    own = cases(M.CASES, ids); bad += ['L3 ' + g for g in gaps({b[0] for b in blocks}, covered(), w_plant())]
    with tempfile.TemporaryDirectory() as tmp:
        layer = os.path.join(tmp, 'layer'); M.stage(layer, dirs); jobs = [('L2', c, i, w) for c, i in own for w in (('with', 'without') if plant else ('with',))] + [('L6', c, i, 'with') for c, i in cases(OLD_CASES, ids if only else None)]
        def one(j):
            if j[0] == 'tool': return j, tool(*j[1])
            return j, M.play(j[1], j[2], ([layer] if j[3] == 'with' else []) + dirs, os.path.join(tmp, '.'.join((j[0], os.path.basename(j[1]), j[2], j[3]))))
        if not only: jobs.append(('tool', ('script_slips.py', layer, *dirs), 'L4', False))
        for part in range(JOBS):
            for name, flag in (('mission_run.py', ['--ends']), ('mission_waits.py', [])):
                for few, more in ((single[part::JOBS], []), (multi[part::JOBS], ['--multi'])):
                    if few and not (more and flag): jobs.append(('tool', (name, layer, *dirs, *flag, *more, '--jobs', '1', '--only', ','.join(few)), 'L5' if flag else 'L7', False))
        if plant:
            old = os.path.join(tmp, 'owner'); at, text, _ = made[OWNER[1]]; text = text.replace('\r\n', '\n'); a, z = (text.find(w) for w in OWNER[2:])
            if 0 < a < z: os.makedirs(os.path.join(old, os.path.dirname(at))); open(os.path.join(old, at), 'w', encoding='latin-1', newline='').write(text[:a] + text[z:])
            else: bad.append('L7 the plant does not fit ' + OWNER[1])
            for i, over in [(OWNER[0], [old])] + [(i, []) for i in w_plant()]:
                if i in ids: jobs.append(('tool', ('mission_waits.py', *over, *dirs, '--all', '--jobs', '1', '--only', i, *(['--multi'] if i.startswith('MP') else [])), 'L7 without the layer', True))
        with concurrent.futures.ThreadPoolExecutor(JOBS) as pool: got = list(pool.map(one, jobs))
    for j, g in got:
        if j[0] == 'tool':
            if (' step ' in g.stdout if j[3] else bool(g.returncode)) != j[3] or 'Traceback' in g.stderr: bad.append('%s %s: exit %s %s' % (j[2], ' '.join(j[1][-1:]), g.returncode, g.stdout[-1500:] + g.stderr[-300:]))
        elif g != ('PASS' if j[3] == 'with' else 'FAIL'): bad.append('%s %s %s %s the layer: %s' % (j[0], os.path.basename(j[1]), j[2], j[3], g))
    for b in bad: print('FAIL ' + b)
    print('waitfor layer: %s (%d files, %d missions, %d cases, %d runs)' % ('FAIL' if bad else 'PASS', len(made), len(ids), len(own), len(jobs))); return 1 if bad else 0


def gaps(ids, told, plants):
    """what check() needs and the files do not give"""
    return ['%s: no case plays it' % i for i in ids if i not in told] + ['W_PLANT %s: no edit' % i for i in plants if i not in ids]


def selftest():
    ids = sorted({b[0] for b in M.blocks(M.rd(M.EDITS))}); told = covered(); plants = w_plant(); bad = gaps(ids, told, plants)
    if len(gaps(ids + ['USN99'], told, plants)) != len(bad) + 1: bad.append('PLANT MISSED: a mission without a case')
    if len(gaps(ids, told, plants + ['USN99'])) != len(bad) + 1: bad.append('PLANT MISSED: a plant without an edit')
    for b in bad: print('FAIL ' + b)
    print('waitfor_layer selftest: %s (%d missions, 2 plants)' % ('FAIL' if bad else 'PASS', len(ids))); return 1 if bad else 0


def apply(): M.apply()
def run_checks(plant, only=None): M.check = check; return M.run_checks(plant, only)


if __name__ == '__main__':
    if sys.argv[1:] == ['--selftest']: sys.exit(selftest())
    a = [x for x in sys.argv[2:] if not x.startswith('--')]; only = None
    if '--only' in sys.argv: only = sys.argv[sys.argv.index('--only') + 1].split(','); a.remove(','.join(only))
    if sys.argv[1:2] == ['stage'] and len(a) > 1: print('waitfor: %d files -> %s' % (len(M.stage(a[0], a[1:])), a[0])); sys.exit(0)
    if sys.argv[1:2] == ['check'] and a: sys.exit(check(a, '--plant' in sys.argv, only))
    if os.environ.get('BSP_STAGE_OUT') and not a:
        if '--check' not in sys.argv: apply()
        sys.exit(run_checks('--plant' in sys.argv, only))
    sys.exit(__doc__)
