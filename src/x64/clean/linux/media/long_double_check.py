# long_double_check.py - fault class found in P3 (linux_p, 21.12): `long double` in code built for both Windows and Linux.
# MSVC's long double is a 64-bit double; gcc's on x86-64 is the 80-bit x87 type, so the same line can round differently (verblib sized an allpass
# 441 * 48000 / 44100 = 479.99999999999994 on Windows and 480 on Linux: the Linux reverb differed from the Windows mix). Comments are skipped.
#   python -B long_double_check.py [DIR_OR_FILE ...]   (default: the code the Linux media tests build, from src/x64)
#   python -B long_double_check.py --plant              (a made-up source with one long double: must be found -> LONGDOUBLE PLANT CAUGHT)
# Last line: LONGDOUBLE PASS (N files) | LONGDOUBLE FAIL n uses. Exit 0 / 1.
import os, re, sys
X = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
DEFAULT = ['imports/audio', 'imports/fsb.h', 'imports/films', 'clean/linux/media', 'clean/linux/native_player']
EXT = ('.c', '.cpp', '.h', '.inl', '.inc')
CMT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
PAT = re.compile(r'\blong\s+double\b')
def uses(text):
    code = CMT.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text)   # keep line numbers
    return [code.count('\n', 0, m.start()) + 1 for m in PAT.finditer(code)]
def files(paths):
    for p in paths:
        p = p if os.path.isabs(p) else os.path.join(X, p)
        if os.path.isfile(p): yield p
        for r, _, fs in os.walk(p):
            for f in sorted(fs):
                if f.endswith(EXT): yield os.path.join(r, f)
if '--plant' in sys.argv:
    n = uses('/* long double in a comment is fine */\nstatic int size(unsigned long r) { long double x = r / 44100.0; return (int)x; }\n')
    print('LONGDOUBLE PLANT', 'CAUGHT' if n == [2] else 'MISSED (%s)' % n); sys.exit(0 if n == [2] else 1)
bad, n = [], 0
for f in files([a for a in sys.argv[1:] if not a.startswith('--')] or DEFAULT):
    n += 1
    for line in uses(open(f, encoding='latin1').read()): bad.append('%s:%d' % (os.path.relpath(f, X), line))
for b in bad: print('long double (80 bits on gcc, 64 on MSVC):', b)
print('LONGDOUBLE %s' % ('PASS (%d files)' % n if not bad else 'FAIL %d uses' % len(bad))); sys.exit(1 if bad else 0)
