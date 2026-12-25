"""test_river_plate.py - every offline check of the two River Plate missions (Royal Navy WW2RPLT, Admiral Graf Spee WW2RPLS), with their plants.

  python -B tests/test_river_plate.py STAGE WORKDIR [--seeds 10]      STAGE = a data stage with layer newmis that has WW2RPLS (r3_rpls.py)
Per mission: validate; compile + C1-C7 + plants; mock: win, loss, loss_fleet, idle and the own scenarios on all three difficulties, random runs, mock
plants; the flight tail (win, loss, soak) in the mock judged by flights/MISSIONKIT.sh, and the judge's own plants (a lost log is no win, a Lua error,
a missing stage, a short soak). Then the duel estimate and its plant. Logs in WORKDIR. No game runs here."""
import json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE)
if len(sys.argv) < 3: raise SystemExit(__doc__)
STAGE, WORK = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
SEEDS = sys.argv[sys.argv.index('--seeds') + 1] if '--seeds' in sys.argv else '10'
BASH = os.environ.get('BASH_EXE') or ('C:/Program Files/Git/bin/bash.exe' if os.name == 'nt' else 'bash')
fails = []


def run(name, cmd, want=0, has=None, env=None):
    r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=KIT, env=dict(os.environ, **(env or {})))
    t = r.stdout + r.stderr; ok = (r.returncode == 0) == (want == 0) and (has is None or has in t or re.search(has, t) is not None)
    open(os.path.join(WORK, re.sub(r'\W+', '_', name) + '.txt'), 'w', encoding='utf-8').write(t)
    last = [l for l in t.splitlines() if l.strip()]
    print('%-46s %s%s' % (name, 'PASS' if ok else 'FAIL', '' if ok and want == 0 else '  | ' + (last[-1].strip()[:150] if last else 'no output')), flush=True)
    if not ok: fails.append(name)
    return t


def main():
    os.makedirs(WORK, exist_ok=True); py = [sys.executable, '-B']; mk = py + [os.path.join(KIT, 'mk.py'), '--from', STAGE]
    for f, tid in (('ww2_river_plate', 'WW2RPLT'), ('ww2_river_plate_spee', 'WW2RPLS')):
        js = 'missions/%s.json' % f; out = os.path.join(WORK, 'c_' + tid); tail = os.path.join(WORK, 'tail_' + tid)
        run(tid + ' validate', mk + ['validate', js])
        run(tid + ' compile, C1-C7, plants', mk + ['compile', js, '--src', STAGE, '--check'], has='plants: 12 of 12' if tid == 'WW2RPLT' else 'plants: 11 of 11')
        run(tid + ' compile', mk + ['compile', js, '--src', STAGE, '--out', out])
        t = run(tid + ' mock, all scenarios, plants', mk + ['mock', js, '--stage', out, '--seeds', SEEDS, '--log', os.path.join(WORK, 'mock_' + tid), '--plants'], has=r'mock plants: (\d+) of \1 caught')
        print('    %d runs PASS, %d FAIL; ends of the random runs: %s' % (len(re.findall(r'(?m)^\w+ +diff \d seed \d+ +PASS', t)), len(re.findall(r'(?m)^\w+ +diff \d seed \d+ +FAIL', t)),
              ' '.join(re.findall(r'(?m)^random .* end (\w+)', t))))
        run(tid + ' flight tail in the mock', mk + ['mock', js, '--stage', out, '--flight', tail])
        J = lambda log, md: [BASH, 'flights/MISSIONKIT.sh', '-', '-', tid, md]
        env = lambda p: {'JUDGE': p.replace('\\', '/'), 'PY': sys.executable.replace('\\', '/')}
        for md in ('win', 'loss', 'soak'):
            p = os.path.join(tail, md + '.log'); run('%s judge %s' % (tid, md), J(p, md), env=env(p))
        rd = lambda md: open(os.path.join(tail, md + '.log'), encoding='latin-1').read()
        for name, md, text in (('a lost log as win', 'win', rd('loss')), ('Lua error', 'win', rd('win') + '\nLUA ERR x.lua:1: attempt to index a nil value\n'),
                               ('stage 2 missing', 'win', re.sub(r'(?m)^.*stage 2 start.*\n', '', rd('win'))), ('won in the loss flight', 'loss', rd('win')),
                               ('soak stopped at 300 s', 'soak', '\n'.join(l for l in rd('soak').splitlines() if not re.search(r'MKT t (3[3-9]|[4-9]\d)\d', l)))):
            p = os.path.join(tail, 'plant.log'); open(p, 'w', encoding='latin-1').write(text)
            run('%s judge plant: %s' % (tid, name), J(p, md), want=1, has='FAIL', env=env(p))
    run('duel estimate', py + ['tests/duel_river_plate.py', STAGE])
    run('duel plant: Exeter stands off as first planned', py + ['tests/duel_river_plate.py', STAGE, '--runs', '10', '--plant'], want=1, has='FAIL ww2_river_plate_spee')
    print('test_river_plate: %s' % ('PASS' if not fails else 'FAIL ' + ', '.join(fails)))
    return bool(fails)


if __name__ == '__main__': sys.exit(main())
