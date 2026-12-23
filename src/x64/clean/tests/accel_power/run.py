# run.py - builds and runs the offline test of [realism] accel_power (own/ships/accel_power.h, J3): speed curves of all classes of
# ships_power.tsv against history bands, the AI's stop plan, astern, coasting, the released ramp. No game, no install.
#   python -B src/x64/clean/tests/accel_power/run.py                   the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/accel_power/run.py --plant           the test, then every plant must fail (player.py runs this form)
#   python -B src/x64/clean/tests/accel_power/run.py --table out.tsv   also writes the per-class numbers
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['swap_tonnes', 'power_x10', 'no_giveback', 'astern_weak', 'no_ease', 'no_floor']   # Yamato/Fletcher tonnes swapped, shp x10, drag not given back,
                                                                                            # astern 0.3, player does not coast, AI without the braking floor
OWN = 'src/x64/clean/own/'
SITES = [(OWN + 'ships/hydro.cpp', ['if (accelSetup().isOn && drivePower(controller, ship, aim, now, seconds, power)) return setSpeed(body, along * power + aside);',
                                     't.isOn = ultra::IniInt("realism", "accel_power", 0) != 0;',
                                     'const float floor = isPlayer ? 0.0f : accelerationOf(ship);',
                                     'accel_power::baseSpeed(now, state.lastSet, most)'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    r = subprocess.run([sys.executable, '-B', os.path.join(HERE, 'make_table.py'), '--check'], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: return 1
    out = os.path.join(C, 'obj', 't', 'accel_power'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'accel_power_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'accel_power_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL accel_power sites:\n  ' + '\n  '.join(wrong)); return 1
    extra = ['--table', os.path.abspath(sys.argv[sys.argv.index('--table') + 1])] if '--table' in sys.argv else []
    r = subprocess.run([exe] + extra, capture_output=True, text=True, cwd=HERE); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True, cwd=HERE)
        if q.returncode != 1: missed.append(p)
        print('plant %-12s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('accel_power: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
