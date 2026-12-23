# arrest_check.py - check of the carrier arresting wires (own/planes/arrest_core.h), built and run without the game.
#   python -B tools/checks/arrest_check.py              src/x64/clean/tests/arrest/arrest_test.cpp against arrest_core.h; exit 1 = a fault
#   python -B tools/checks/arrest_check.py --selftest   the test, then each plant (one change in a copy of arrest_core.h): every plant must FAIL with its own text
# MSVC on Windows (tools/build/toolchain.py), g++ elsewhere.
import os, shutil, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
CLEAN = R + '/src/x64/clean'; CORE = CLEAN + '/own/planes/arrest_core.h'; TEST = CLEAN + '/tests/arrest/arrest_test.cpp'; WORK = R + '/out/arrest_check'

# name: (old text, new text, text the failing test must print)
PLANTS = {
    'any height is caught': ('if (h > l.height + s.catchAbove) continue;', '(void)h;', 'FAIL catch high hook'),
    'any place across the deck is caught': ('if (std::fabs(x) > l.halfSpan) continue;', '(void)x;', 'FAIL catch outside the deck'),
    'a taxiing plane is caught': ('|| speed < s.catchSpeed ', '', 'FAIL catch taxi'),
    'no wire force': ('r.decel = std::fmin(speed * speed / (2.0f * rem), cap) * ramp;', 'r.decel = 0.0f * rem * cap * ramp;', 'FAIL engine'),
    'no cap on the force': ('std::fmin(speed * speed / (2.0f * rem), cap)', '(speed * speed / (2.0f * rem) + 0.0f * cap)', 'FAIL landings g'),
    'the pendant stays out': ('r.retract = std::fmin(r.retract + dt, st.retractSeconds);', ';', 'FAIL payout returns'),
}

def tool():
    if os.name == 'nt':
        sys.path.insert(0, R + '/tools/build'); import toolchain
        env = dict(os.environ); env.update(toolchain.env()); return 'cl', env, toolchain.tool('cl.exe')
    return 'g++', dict(os.environ), shutil.which('g++')

def build_run(tag, plant=None):
    kind, env, cc = tool()
    if not cc: return 2, 'no compiler (cl or g++) here'
    d = WORK + '/' + tag; inc = d + '/inc'
    shutil.rmtree(d, ignore_errors=True); os.makedirs(inc + '/own/planes')
    text = open(CORE, encoding='utf-8').read()
    if plant:
        old, new = plant
        if old not in text: return 3, 'plant text not found: ' + old
        text = text.replace(old, new, 1)
    open(inc + '/own/planes/arrest_core.h', 'w', encoding='utf-8').write(text)
    exe = d + ('/arrest_test.exe' if os.name == 'nt' else '/arrest_test')
    cmd = [cc, '/nologo', '/std:c++17', '/O2', '/EHsc', '/fp:precise', '/I' + inc, TEST, '/Fe' + exe, '/Fo' + d + '/'] if kind == 'cl' else [cc, '-std=c++17', '-O2', '-ffp-contract=off', '-I' + inc, TEST, '-o', exe]
    r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
    if r.returncode: return 2, 'build failed:\n' + (r.stdout + r.stderr)[-3000:]
    r = subprocess.run([exe], cwd=d, capture_output=True, text=True, errors='replace', timeout=120)
    return r.returncode, r.stdout + r.stderr

def main():
    code, out = build_run('clean')
    print(out.rstrip())
    if code: print('arrest_check: FAULT'); return 1
    if '--selftest' not in sys.argv[1:]: return 0
    bad = 0
    for name, (old, new, want) in PLANTS.items():
        c, o = build_run('plant_' + str(abs(hash(name)) % 100000), (old, new))
        caught = c == 1 and want in o
        print('plant %-38s %s' % (name, 'caught' if caught else 'NOT CAUGHT (exit %d)\n%s' % (c, o[-800:])))
        bad += not caught
    print('arrest_check selftest: ' + ('ok (%d plants caught)' % len(PLANTS) if not bad else '%d plants not caught' % bad))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
