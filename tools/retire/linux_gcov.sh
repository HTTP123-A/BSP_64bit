#!/bin/bash
# linux_gcov.sh LANE TREE COV PKG NEWPKG : the package PKG once more with a program whose translated core counts its lines (g++ --coverage), for linux_coverage.py gcov.
#   COV: a work folder; COV/gcore = copy of LANE/core (gen/ and core.mk), compiled here with --coverage when core.a is not there. Fly with GCDA=1 (linux_fly.sh). Last line: GCOV PACKAGE.
set -o pipefail; L=$(readlink -f "$1"); T=$(readlink -f "$2"); C=$(readlink -f "$3"); P=$(readlink -f "$4"); N=$(readlink -m "$5"); [ -e "$N" ] && { echo "$N exists"; exit 1; }
if [ ! -s "$C/gcore/core.a" ]; then
    mkdir -p "$C/gcore" && cp -r "$(readlink -f "$L/core")"/{gen,core.mk} "$C/gcore/" && ln -sfn "$T/src/x64" "$C/x64"
    (cd "$C/gcore" && sed -i 's/^\(\t.*g++ \)/\1--coverage -fprofile-update=atomic /' core.mk && nice make -j56 -f core.mk core.a > make.log 2>&1); [ -s "$C/gcore/core.a" ] || { tail -5 "$C/gcore/make.log"; exit 1; }
fi
cd "$L/x64" && g++ -std=c++17 -O1 -c "$T/tools/retire/gcov_dump.cpp" -o "$C/gcov_dump.o" && gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c clean/linux/boot/glibc235_shim.c -o "$C/glibc235_shim.o" || exit 1
grep -E '^g\+\+.*-o bsp_boot_rows' m2_make.log | head -1 | sed "s/ 2> rows_link.log.*//; s#-o bsp_boot_rows#-o $C/bsp_gcov $C/gcov_dump.o $C/glibc235_shim.o -Wl,--wrap=fmod -Wl,--wrap=fmodf -static-libstdc++ -static-libgcc#; s#../core/core.a#$C/gcore/core.a#; s/-Wl,-rpath,[^ ]*//; s/ -ldl -lpthread/ -lgcov -ldl -lpthread/" > "$C/gcov_link_line.sh"
rm -f "$C/bsp_gcov"; nice bash "$C/gcov_link_line.sh" > "$C/gcov_link.log" 2>&1; [ -s "$C/bsp_gcov" ] || { grep -v warning "$C/gcov_link.log" | head -5; echo "GCOV LINK FAILED"; exit 1; }
cp -a "$P" "$N" && strip -g -o "$N/bin/bsp_native" "$C/bsp_gcov" && cd "$N" && python3 -I -B - <<'P'
import hashlib, re                                                         # the program's sum stands in MANIFEST.tsv and shader_cache/need.tsv: the package checks itself at the first start
read = lambda p: open(p, 'rb').read(); NEED = 'shader_cache/need.tsv'
text, n = re.subn(rb'(?m)^# native [0-9a-f]{64}', b'# native ' + hashlib.sha256(read('bin/bsp_native')).hexdigest().encode(), read(NEED)); assert n == 1; open(NEED, 'wb').write(text)
lines = []
for l in open('MANIFEST.tsv', encoding='utf-8', newline=''):
    p = l.split('\t')[0]
    lines.append('%s\t%d\t%s\n' % (p, len(read(p)), hashlib.sha256(read(p)).hexdigest()) if p in ('bin/bsp_native', NEED) else l)
open('MANIFEST.tsv', 'w', encoding='utf-8', newline='').write(''.join(lines))
P
[ $? = 0 ] && echo "GCOV PACKAGE $N"
