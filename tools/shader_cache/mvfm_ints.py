"""mvfm_ints.py GAME_FOLDER|EXE... [--selftest] - the vertex formats of the game's files and exe that have an integer type.
A vertex format is a name of parts: meaning + type ("pssn4nubn4ussn2.mvfm" = position ssn4, normal ubn4, texture place ssn2; decoder B2DBD0). The
integer types ub4, ss2, ss4, ud3 need a vertex shader of their own (bsp_r4host.cpp vsVariant), and Linux finds that only in the shader cache.
shader_sweep.inl makes the one integer input the game has, NORMAL0 as SHORT2 / SHORT4. Any other here = the sweep needs it too -> FAIL.
Last line: MVFM INTS PASS | FAIL."""
import os, re, sys

NAME = re.compile(rb'[A-Za-z0-9_]{2,60}\.mvfm', re.I)
MEAN = {'p': 'POSITION', 'w': 'BLENDWEIGHT', 'i': 'BLENDINDICES', 'n': 'NORMAL', 'u': 'TEXCOORD', 't': 'TANGENT', 'b': 'BINORMAL', 'c': 'COLOR'}
TYPES = ('f41', 'f42', 'f43', 'f44', 'c', 'ub4', 'ss2', 'ss4', 'ubn4', 'ssn2', 'ssn4', 'usn2', 'usn4', 'ud3', 'sdn3', 'f22', 'f24')
INTS = {'ub4', 'ss2', 'ss4', 'ud3'}
SWEPT = {('NORMAL', 'ss2'), ('NORMAL', 'ss4')}


def parts(name):
    """[(meaning, type)], or None: a short name (ship.mvfm) or a cut-off text"""
    s, out = name[:-5].lower(), []
    while s:
        t = next((t for t in sorted(TYPES, key=len, reverse=True) if s[1:].startswith(t)), None)
        if s[0] not in MEAN or not t:
            return None
        out.append((MEAN[s[0]], t)); s = s[1 + len(t):]
    return out


def judge(names):
    bad, ints, read = [], [], 0
    for n in sorted(names):
        p = parts(n)
        if p is None:
            continue
        read += 1; i = [x for x in p if x[1] in INTS]
        if i:
            ints.append(n)
        if any(x not in SWEPT for x in i):
            bad.append('%s: %s' % (n, ' '.join('%s=%s' % x for x in i)))
    return bad, ints, read


def main(a):
    if '--selftest' in a:
        ok = not judge({'pf44nss2uf42uf44cc.mvfm', 'pssn4nubn4ussn2.mvfm', 'ship.mvfm'})[0] and bool(judge({'pf43nf43uf42iub4.mvfm'})[0]) and bool(judge({'pss4nf43.mvfm'})[0])
        print('MVFM INTS SELFTEST %s (2 plants)' % ('PASS' if ok else 'FAIL')); return 0 if ok else 1
    names = set()
    for r in a:
        files = [r] if os.path.isfile(r) else [os.path.join(d, f) for d, _s, fs in os.walk(r) for f in fs]
        for f in files:
            try:
                with open(f, 'rb') as h:
                    names |= {m[0].decode() .lower() for m in NAME.finditer(h.read())}
            except OSError as e:
                print('cannot read %s: %s' % (f, e))
    bad, ints, read = judge(names)
    print('%d format names, %d written as parts, with an integer type: %s' % (len(names), read, ' '.join(ints) or 'none'))
    for b in bad:
        print('  not in the sweep: ' + b)
    ok = read and not bad
    print('MVFM INTS %s' % ('PASS' if ok else 'FAIL')); return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
