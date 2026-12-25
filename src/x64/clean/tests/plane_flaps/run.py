# run.py - builds and runs the offline test of flaps and dive brakes (own/planes/flap_rules.h, [realism] plane_flaps / flap_flight). No game.
#   python -B src/x64/clean/tests/plane_flaps/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/plane_flaps/run.py --plant    the test, then every plant must fail (player.py runs this form)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
# flaps in cruise, dive brakes with the gear down, no travel time, angles past 60 degrees, upper dive flap turning down, drag without flaps
PLANTS = ['cruise_flaps', 'dive_on_landing', 'instant', 'too_far', 'upper_down', 'combat_drag',
          'fixed_gear_minute', 'level_brakes', 'lever_only_dive', 'player_auto', 'folded_hinge']
OWN = 'src/x64/clean/own/planes/'
# the places in the game code that run the rules: each must still call them
SITES = [(OWN + 'plane_body.cpp', ['flaps::step(p, seconds);']),
         (OWN + 'flight_controller.cpp', ['flaps::share(f->plane.address)', 'plane_flaps::slowedSpeed(', 'plane_flaps::stallScale(flapShare)']),
         (OWN + 'plane_unit_instance_destruct.cpp', ['planes::flaps::forget(self);']),
         (OWN + 'flaps.h', ['rules::wanted(inputsOf(p, f), f.flap)', 'f.secondsSpread >= rules::kSpreadSeconds) scan(f, p, root);', 'rules::hingeAxis(alongX, alongY, alongZ)', 'in.gearLever = landingOf(p).gearIsOut != 0;', 'in.nose = noseOf(p);', 'in.diveWanted = f.diveWanted;', 'in.playerSteers = owners::playerObject<u32>() == keyOf(p);', 'rules::angleOf(f.panels[i].role, f.flap, f.dive)', 'callVirtual(panel.node, kSetPlace, {&m});'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'plane_flaps'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'plane_flaps_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'plane_flaps_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL plane_flaps sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv and not sites(lambda f: (read(f) or '').replace('flaps::step(p, seconds);', '') if f.endswith('plane_body.cpp') else read(f)):
        print('FAIL: site plant not caught'); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-16s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('plane_flaps: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
