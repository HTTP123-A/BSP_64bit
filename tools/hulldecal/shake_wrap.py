# shake_wrap.py [FILE...] | --plant - no wrap_fn of the hull decals (default: own/fx/hull_decals.cpp) stands on a function that our C++ calls directly.
# wrap_fn puts code round what the DISPATCHER runs at an address of the game. Our C++ calls 10,481 functions directly (K3: own/shared/k3_direct.h, k3_<address>), past the
# dispatcher, so a wrap there never runs, and nothing said so: K3_BYPASS is logged before the installs (flight SK_AFTER_REAL, 25.12: the marks' record hung on 0xB72190, none was sent).
# Exit 0 = ok, 1 = a wrap that direct calls go past (or an address it cannot read). --plant: the file with the wrap on 0xB72190 again must fail.
import os, re, sys
OWN = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'src', 'x64', 'clean', 'own')
def check(name, text, names, direct):
    bad = []; const = dict(re.findall(r'\b(k\w+)\s*=\s*((?:::)?game::exe::fn::[\w:]+|0x[0-9A-Fa-f]+)', text)); n = 0
    for a in re.findall(r'(?<![\w.])wrap_fn\(\s*([\w:]+)\s*,\s*&', text):
        n += 1; w = const.get(a, a); va = [int(w, 16)] if w.startswith('0x') else names.get(w.split('::')[-1], [])
        if not va: bad.append('%s: wrap_fn(%s): address not found' % (name, a))
        elif all(v in direct for v in va): bad.append('%s: wrap_fn(%s) on %08X, which our C++ calls directly (k3_%08X): the wrap is passed by' % (name, a, va[0], va[0]))
        elif any(v in direct for v in va): bad.append('%s: wrap_fn(%s): the name stands for %s, one of them called directly' % (name, a, ' '.join('%08X' % v for v in va)))
    if not n: bad.append('%s: no wrap_fn found' % name)
    return n, bad
def main(argv):
    names = {}
    for m in re.finditer(r'constexpr uint32_t (\w+) = 0x([0-9A-Fa-f]+);', open(os.path.join(OWN, 'exe', 'addresses.h'), encoding='latin1').read()): names.setdefault(m[1], []).append(int(m[2], 16))
    direct = {int(a, 16) for a in re.findall(r'\bk3_([0-9A-F]{8})\(', open(os.path.join(OWN, 'shared', 'k3_direct.h'), encoding='latin1').read())}
    if len(direct) < 1000 or len(names) < 1000: print('SHAKE WRAP FAIL: the lists were not read (%d direct calls, %d names)' % (len(direct), len(names))); return 1
    files = [a for a in argv if not a.startswith('--')] or [os.path.join(OWN, 'fx', 'hull_decals.cpp')]; n = 0; bad = []
    for f in files:
        t = open(f, encoding='utf-8', errors='replace').read()
        if '--plant' in argv: t = re.sub(r'kRender = [\w:]+', 'kRender = 0xB72190', t)
        k, b = check(os.path.basename(f), t, names, direct); n += k; bad += b
    if '--plant' in argv: ok = any('00B72190' in b for b in bad); print('SHAKE WRAP PLANT %s' % ('CAUGHT' if ok else 'MISSED')); return 0 if ok else 1
    print('\n'.join(bad)) if bad else None; print('SHAKE WRAP %s: %d wraps, %d functions called directly' % ('FAIL' if bad else 'OK', n, len(direct))); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
