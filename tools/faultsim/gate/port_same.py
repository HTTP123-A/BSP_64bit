"""port_same.py - the src/game sources of the judge are those of the game build: md5 per unit after port.py (21.12; before, the judge compiled src/game without the SUBST rules).
gate.py writes the list of the judge (unit<TAB>md5) and compares it with clean/gen_src of the game build of the same tree (out/player/tree*/clean/gen_src) when there is one.
  python -B port_same.py selftest"""
import glob, hashlib, os, sys
SRC = ('.h', '.hpp', '.hh', '.cpp', '.cc', '.cxx', '.c', '.inc', '.inl', '.def', '.asm')   # what a build compiles or includes
def md5(b): return hashlib.md5(b.replace(b'\r\n', b'\n')).hexdigest()
def game_gen_src(tree):
    c = sorted(glob.glob(os.path.join(tree, 'out', 'player', 'tree*', 'clean', 'gen_src')), key=os.path.getmtime)
    return c[-1] if c else None
def differences(judge, gen):
    """judge = {unit: md5} (unit = path below gs/src with /), gen = folder of the game build: the units that are not equal or missing there"""
    bad = []
    for u, m in sorted(judge.items()):
        if not u.lower().endswith(SRC): continue                      # 21.12: only units a compiler reads; the game build copies no .tsv/.md/.py/CMakeLists (B10.107 U1p failed on 4 of them)
        p = os.path.join(gen, *u.split('/'))
        if not os.path.exists(p): bad.append(u + ' is not in the game build')
        elif md5(open(p, 'rb').read()) != m: bad.append(u + ' differs from the game build')
    return bad
def selftest():
    import tempfile
    d = tempfile.mkdtemp(); os.makedirs(os.path.join(d, 'modules', 'ai')); open(os.path.join(d, 'modules', 'ai', 'p.h'), 'wb').write(b'fire.firedAt = t;\r\n')
    good = {'modules/ai/p.h': md5(b'fire.firedAt = t;\n')}
    assert differences(good, d) == [], 'equal units must pass'
    assert differences({'modules/ai/p.h': md5(b'm.w32(u + 0x700, t);\n')}, d) == ['modules/ai/p.h differs from the game build'], 'planted: a unit without its rule must FAIL'
    assert differences({'modules/ai/q.h': good['modules/ai/p.h']}, d), 'planted: a unit the game build does not have must FAIL'
    assert differences({'modules/ai/notes.tsv': 'x', 'modules/ai/CMakeLists.txt': 'y'}, d) == [], 'planted: files no compiler reads (.tsv, CMakeLists) are not units: missing in the game build must PASS'
    assert differences({'modules/ai/q.INC': 'z'}, d), 'planted: a missing include unit (any case) must still FAIL'
    print('port_same ok: 4 plants caught'); return 0
if __name__ == '__main__': sys.exit(selftest() if sys.argv[1:] == ['selftest'] else (print(__doc__), 2)[1])
