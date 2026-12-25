# run.py - Linux: the country the game is told (imports/linux/k32_posix.cpp GetUserGeoID / GetGeoInfoA), read as the exe's 439100 reads it: "USA", "JAP" or "EU".
#   python -B src/x64/clean/tests/lx_country/run.py [--plant]     exit 0 = holds. Until 24.12 every Linux player lived in the United States (the US start-up films).
import os, subprocess, sys, tempfile
X = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))); SRC = X + '/imports/linux/k32_posix.cpp'
if os.name == 'nt': print('LX_COUNTRY OK (Windows: the system answers)'); sys.exit(0)
MAIN = r'''#include "imports/linux/k32_posix.h"
#include <cstdio>
#include <strings.h>
x32::Imp::Imp(const char*, const char*, void (*)(x32::Cpu&)) {}
int main() { char b[0x64] = ""; const GEOID id = GetUserGeoID((GEOCLASS)16); const char* r = "EU";
    if (id != (GEOID)-1 && GetGeoInfoA(id, 8, b, sizeof b, 0)) r = !strcasecmp(b, "United States") || !strcasecmp(b, "Canada") ? "USA" : !strcasecmp(b, "Japan") ? "JAP" : "EU";
    std::puts(r); std::fflush(stdout); _exit(0); }
'''
WANT = [({'LANG': 'en_US.UTF-8'}, 'USA'), ({'LANG': 'vi_VN'}, 'EU'), ({'LANG': 'de_DE.UTF-8@euro'}, 'EU'), ({'LANG': 'ja_JP.eucJP'}, 'JAP'), ({'LANG': 'fr_CA.UTF-8'}, 'USA'), ({'LANG': 'en_GB.UTF-8', 'LC_ALL': 'en_US.UTF-8'}, 'USA'),
        ({'LANG': 'en_US.UTF-8', 'LC_ALL': ''}, 'USA'), ({}, 'USA'), ({'LANG': 'C.UTF-8'}, 'USA'), ({'LC_ALL': 'C', 'LANG': 'de_DE'}, 'USA'), ({'LANG': 'ber_DZ'}, 'EU')]
def check(src):
    with tempfile.TemporaryDirectory(prefix='lx_country_') as t:
        open(t + '/main.cpp', 'w').write(MAIN); open(t + '/k32.cpp', 'w').write(src.replace('#include "', '#include "%s/imports/linux/' % X))
        r = subprocess.run(['g++', '-std=c++20', '-O1', '-w', '-pthread', '-fnon-call-exceptions', '-no-pie', '-include', X + '/clean/linux/native/compat_gcc.h'] + ['-I' + X + p for p in ('/clean/linux/boot/inc', '', '/runtime', '/imports', '/clean/linux/boot', '/clean/linux/native_player')] +
                           ['-o', t + '/a', t + '/main.cpp', t + '/k32.cpp', '-Wl,--unresolved-symbols=ignore-all'], capture_output=True, text=True)
        if r.returncode: sys.exit('LX_COUNTRY FAIL: does not compile\n' + r.stderr[-2500:])
        bad = []
        for env, want in WANT:
            got = subprocess.run([t + '/a'], env=env, capture_output=True, text=True); s = got.stdout.strip()
            if s != want: bad.append('%s: %s, not %s (exit %d)' % (env, s, want, got.returncode))
        return bad
text = open(SRC, newline='').read(); bad = check(text)
for b in bad: print('FAIL', b)
if '--plant' in sys.argv and not bad:
    a = 'const std::string here = country();'; assert text.count(a) == 1; w = check(text.replace(a, 'const std::string here = "US";')); print('plant (everybody lives in the United States): %s' % ('CAUGHT ' + w[0] if w else 'MISSED')); bad += [] if w else ['plant']
print('LX_COUNTRY', 'FAIL' if bad else 'PASS'); sys.exit(bool(bad))
