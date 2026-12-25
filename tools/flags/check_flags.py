# check_flags.py - offline check of the GPU flags (vflag 22/12) with plants: builds tools/flags/check_flags.cpp against
# src/x64/renderer/src/host_dx11/flag_wave.h (must pass), then against planted copies of the header; every plant must be caught by its check.
#   python -B tools/flags/check_flags.py            exit 0 = clean build passes and all plants caught
# MSVC environment: out/prebuilt/env64.txt (as tools/build/player.py).
import os, re, shutil, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HDR = os.path.join(ROOT, 'src', 'x64', 'renderer', 'src', 'host_dx11')
SRC = os.path.join(ROOT, 'tools', 'flags', 'check_flags.cpp')

# plant name -> (check that must report it, text in flag_wave.h, planted text)
PLANTS = {
    'blind coverage':   ('coverage', 'double(shown) < kCoverageRatio * double(inView) ? Coverage::fail : Coverage::ok', 'false ? Coverage::fail : Coverage::ok'),
    'always on screen': ('coverage', 'return w > 0.0f && std::fabs(clip(0)) <= w + reach(0) && std::fabs(clip(1)) <= w + reach(1);', 'return w == w;'),
    'anchor free':      ('anchor', 'return in.amp * std::pow(s, 1.3f) *', 'return in.amp * std::pow(s * 0.8f + 0.2f, 1.3f) *'),
    'shader anchor':    ('shader', 'pow(max(s, 0.0), 1.3)', 'pow(max(s * 0.8 + 0.2, 0.0), 1.3)'),
    'calm wave':        ('calm', 'w.amp = 0.11f * L * smooth(0.0f, 10.0f, rel) * (rel > 0.0f ? 1.0f : 0.0f);', 'w.amp = 0.11f * L * (0.2f + smooth(0.0f, 10.0f, rel));'),
    'per-flag draws':   ('budget', '    if (nearCount) out[n++] = {0, nearCount, false};\n    if (farCount) out[n++] = {nearCount, farCount, true};\n',
                         '    for (uint32_t i = 0; i < nearCount + farCount && n < 2; ++i) out[n++] = {i, 1, i >= nearCount};\n'),
    'static transform': ('attached', 'const V3 hoist = point(world, rest.origin), down = vec(world, rest.down), fly0 = vec(world, rest.fly);',
                         'static const M4 first = world; const V3 hoist = point(first, rest.origin), down = vec(first, rest.down), fly0 = vec(first, rest.fly);'),
}

def env():
    e = dict(os.environ)
    p = os.path.join(ROOT, 'out', 'prebuilt', 'env64.txt')
    if os.path.exists(p):
        for l in open(p, encoding='utf-8', errors='replace'):
            if '=' in l: k, v = l.rstrip('\r\n').split('=', 1); e[k] = v
    return e

def build_run(inc, tag, work):
    exe = os.path.join(work, 'check_%s.exe' % tag)
    e = env(); cl = shutil.which('cl', path=e.get('PATH') or e.get('Path')) or 'cl'
    r = subprocess.run([cl, '/nologo', '/std:c++20', '/EHsc', '/O1', '/I', inc, SRC, '/Fe' + exe, '/Fo' + os.path.join(work, tag + '.obj')],
                       capture_output=True, text=True, env=e, cwd=work)
    if r.returncode: return None, r.stdout + r.stderr
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout

def main():
    work = tempfile.mkdtemp(prefix='check_flags_')
    try:
        rc, out = build_run(HDR, 'clean', work)
        print(out.strip())
        if rc != 0: print('check_flags: the clean build does not pass'); return 1
        text = open(os.path.join(HDR, 'flag_wave.h'), encoding='utf-8').read()
        bad = 0
        for name, (check, a, b) in PLANTS.items():
            if text.count(a) != 1: print('PLANT %s: the text to plant is not in flag_wave.h once (header changed?)' % name); bad += 1; continue
            d = os.path.join(work, re.sub(r'\W', '_', name)); os.makedirs(d)
            open(os.path.join(d, 'flag_wave.h'), 'w', encoding='utf-8', newline='\n').write(text.replace(a, b))
            shutil.copy(os.path.join(HDR, 'flag_packet.h'), d)
            rc, out = build_run(d, re.sub(r'\W', '_', name), work)
            caught = rc not in (0, None) and ('FAIL %s' % check) in out
            print('plant %-17s -> %s%s' % (name, 'caught by ' + check if caught else 'NOT CAUGHT', '' if caught else ' | ' + out.strip().replace('\n', ' | ')[:300]))
            bad += not caught
        print('check_flags: %s' % ('all plants caught' if not bad else '%d plants not caught' % bad))
        return 1 if bad else 0
    finally:
        shutil.rmtree(work, ignore_errors=True)

if __name__ == '__main__':
    sys.exit(main())
