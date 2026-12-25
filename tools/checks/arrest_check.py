# arrest_check.py - check of the carrier arresting wires (own/planes/arrest_core.h), built and run without the game.
#   python -B tools/checks/arrest_check.py              src/x64/clean/tests/arrest/arrest_test.cpp against arrest_core.h; exit 1 = a fault
#   python -B tools/checks/arrest_check.py --selftest   the test, then each plant (one change in a copy of arrest_core.h / plane_kernel.h): every plant must FAIL with its own text
# MSVC on Windows (tools/build/toolchain.py), g++ elsewhere.
import os, re, shutil, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
CLEAN = R + '/src/x64/clean'; CORE = CLEAN + '/own/planes/arrest_core.h'; TEST = CLEAN + '/tests/arrest/arrest_test.cpp'; WORK = R + '/out/arrest_check'
LAW = R + '/src/shared/entry/plane_kernel.h'; HEAD = [R + '/src/shared/entry/motion_kernel.h', CLEAN + '/own/exe/addresses.h']

# name: (old text, new text, text the failing test must print)
PLANTS = {
    'any height is caught': ('if (h > l.height + s.catchAbove) continue;', '(void)h;', 'FAIL catch high hook'),
    'any place across the deck is caught': ('if (std::fabs(x) > l.halfSpan) continue;', '(void)x;', 'FAIL catch outside the deck'),
    'a taxiing plane is caught': ('|| speed < s.catchSpeed ', '', 'FAIL catch taxi'),
    'no wire force': ('r.decel = std::fmin(std::fmax(speed * speed / (2.0f * rem), least), cap) * ramp;', 'r.decel = 0.0f * rem * cap * ramp * least;', 'FAIL engine'),
    'no cap on the force': ('std::fmin(std::fmax(speed * speed / (2.0f * rem), least), cap)', '(speed * speed / (2.0f * rem) + 0.0f * cap * least)', 'FAIL landings g'),
    # 24.12, flight CP_ARR_6: 78..99 m instead of the planned run-out; the first is the fault itself (a change of plane_kernel.h)
    "the engine pulls against the wire": ('ac = p.tun518 > 0.0f ? F(V(p.tun518) + MaxOf(0.0f, D(0x24))) : 0.0f;', 'ac = p.tun518;', 'FAIL law run-out'),
    'run-out of 12 m': ('float runMin = 35.0f', 'float runMin = 12.0f', 'FAIL engine runout'),
    'a held plane creeps': ('r.decel = 3.0f; ', 'r.decel = 0.0f; ', 'FAIL law held'),
    # 24.12, flights CP_ARR_C4..C6: the wires could hardly be seen
    'wires drawn at the runwaycenter height': ('y = (static_cast<float>(a) + static_cast<float>(b - a) * t) * 0.01f;', 'y = 0.0f * t;', 'FAIL deck height'),
    'wires in the air behind the stern': ('if (closer == kNoDeck) return false;', '', 'FAIL deck stern'),
    'a gap at the end of a wire': ('if (l.halfSpan - x > 0.05f && n < kMostStrips) out[n++] = {l.halfSpan, y, z, -1.0f};', '', 'FAIL strips cover'),
    'a strip sticks out over the side': ('out[n++] = {l.halfSpan, y, z, -1.0f};', 'out[n++] = {x, y, z, 1.0f};', 'FAIL strips inside'),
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
    shutil.rmtree(d, ignore_errors=True); os.makedirs(inc + '/own/planes'); os.makedirs(inc + '/own/exe'); os.makedirs(inc + '/shared/entry')
    text = open(CORE, encoding='utf-8').read(); law = open(LAW, encoding='utf-8').read()
    shutil.copy(HEAD[0], inc + '/shared/entry/'); shutil.copy(HEAD[1], inc + '/own/exe/'); shutil.copy(CLEAN + '/own/planes/arrest_decks.h', inc + '/own/planes/')
    if plant:
        old, new = plant
        if old not in text and old not in law: return 3, 'plant text not found: ' + old
        text = text.replace(old, new, 1); law = law.replace(old, new, 1)
    open(inc + '/own/planes/arrest_core.h', 'w', encoding='utf-8').write(text)
    open(inc + '/shared/entry/plane_kernel.h', 'w', encoding='utf-8').write(law)
    exe = d + ('/arrest_test.exe' if os.name == 'nt' else '/arrest_test')
    cmd = [cc, '/nologo', '/std:c++20', '/O2', '/EHsc', '/fp:precise', '/I' + inc, TEST, '/Fe' + exe, '/Fo' + d + '/'] if kind == 'cl' else [cc, '-std=c++20', '-O2', '-ffp-contract=off', '-fwrapv', '-fno-strict-aliasing', '-w', '-I' + CLEAN + '/linux/native/inc', '-include', CLEAN + '/linux/native/compat_gcc.h', '-I' + inc, TEST, '-o', exe]
    r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
    if r.returncode: return 2, 'build failed:\n' + (r.stdout + r.stderr)[:3000]
    r = subprocess.run([exe], cwd=d, capture_output=True, text=True, errors='replace', timeout=120)
    return r.returncode, r.stdout + r.stderr

LINES = ('debug_lines', 'kDrawLine', 'renderer<')
def line_queue(text):
    """24.12: the wires were given to the renderer's debug line queue (virtual 45, B290D0), which the game neither draws nor empties: never seen, and
    the queue grew every frame until the game ended. The words that lead there must not come back into the picture code (comments left out)."""
    code = re.sub(r'//[^\n]*', '', text)
    return [w for w in LINES if w in code] + (['callVirtual(renderer, 45)'] if re.search(r'callVirtual\([^;]*,\s*45\s*,', code) else [])

def main():
    code, out = build_run('clean')
    print(out.rstrip())
    queued = [f + ': ' + w for f in ('arrest.h', 'arrest_wires.h') for w in line_queue(open(CLEAN + '/own/planes/' + f, encoding='utf-8').read())]
    if queued: print('FAIL line queue: ' + ', '.join(queued)); code = 1
    if code: print('arrest_check: FAULT'); return 1
    if '--selftest' not in sys.argv[1:]: return 0
    bad = 0
    for name, (old, new, want) in PLANTS.items():
        c, o = build_run('plant_' + str(abs(hash(name)) % 100000), (old, new))
        caught = c == 1 and want in o
        print('plant %-38s %s' % (name, 'caught' if caught else 'NOT CAUGHT (exit %d)\n%s' % (c, o[-800:])))
        bad += not caught
    old = 'constexpr int kDrawLine = 45; void* renderer = owners::renderer<Ref<void>>().get(); if (renderer) callVirtual(renderer, kDrawLine, {&a, &b});'
    c = bool(line_queue(old)); bad += not c
    print('plant %-38s %s' % ('wires into the debug line queue', 'caught' if c else 'NOT CAUGHT'))
    print('arrest_check selftest: ' + ('ok (%d plants caught)' % (len(PLANTS) + 1) if not bad else '%d plants not caught' % bad))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
