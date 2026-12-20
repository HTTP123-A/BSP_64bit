# lua64_natives_check.py : every C function of lmathlib.c in src/x64/clean/own/lua64 is a native library function of the exe (natives.inc: address -> body)
# or the one named by hand in lua64.cpp (math_pow_exe), and natives.inc is sane (no address twice, 16-byte aligned, inside 0xA60870..0xA67230).
# 19/12 (linuxlogic): natives.inc came from a libs.tsv that lacked most of the math library, so math.sin/abs/... ran as translated exe code in the Linux frame. Exit 1 on a gap.
import os, re, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
D = (sys.argv[1] if len(sys.argv) > 1 else R + '/src/x64/clean/own/lua64')
inc = open(D + '/natives.inc', encoding='latin1').read()
rows = re.findall(r'\{0x([0-9A-Fa-f]+),\s*&(\w+)\}', inc)
lib = re.sub(r'#if 0.*?#endif', '', open(D + '/lmathlib.c', encoding='latin1').read(), flags=re.S)
funcs = set(re.findall(r'^static int (math_\w+)\s*\(', lib, re.M))
by_hand = {'math_pow'}            # lua64.cpp: math_pow_exe (the CRT's x87 pow, as the VM's ^)
have = {n for _, n in rows}; bad = 0
for n in sorted(funcs - have - by_hand): bad += 1; print('lua64 NATIVE MISSING: %s is in lmathlib.c but not in natives.inc (it would run as translated exe code)' % n)
seen = {}
for a, n in rows:
    v = int(a, 16)
    if v in seen: bad += 1; print('lua64 NATIVE TWICE: %X %s and %s' % (v, seen[v], n))
    seen[v] = n
    if v & 15 or not 0xA60870 <= v < 0xA67230: bad += 1; print('lua64 NATIVE ADDRESS: %X %s is not a 16-byte aligned library function address' % (v, n))
print('lua64_natives_check: %d natives, %d math functions, %d problems' % (len(rows), len(funcs), bad)); sys.exit(1 if bad else 0)
