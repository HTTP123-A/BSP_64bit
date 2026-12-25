# make_exe_cases.py - writes exe_cases.tsv: 200 cases of Recon_EvaluateSensors (random and edge) with the answer of the original machine code, run in
# Unicorn by the harness of MOD\migrate\sensor\verify (exe_sensor.py). Needed only to make the file again; the test (run.py) reads the file.
#   python -B make_exe_cases.py "<MOD>\migrate\sensor\verify" "<BSP_Source>\assets\ref\bsp_hybrid.exe"
import math, os, random, struct, sys
sys.path.insert(0, sys.argv[1]); import exe_sensor
from exe_sensor import f32, make_case
bits = lambda x: '%08X' % struct.unpack('<I', struct.pack('<f', x))[0]
FLOATS = ['tgtSig', 'env', 'w74', 'w78', 'tx', 'tz', 'ox', 'oz', 'obsHeading', 'tgtSlot', 'scale']; INTS = ['hasTable', 'tgtKind5', 'envOn', 'tgtKind8', 'flag922', 'mask', 'catT']
def edge(rng):
    base = lambda **k: dict({'hasTable': True, 'tgtKind5': 1, 'tgtKind8': 0, 'flag922': 0, 'envOn': 0, 'tgtSig': 1.0, 'env': 1.0, 'w74': 1.0, 'w78': 1.0, 'ox': 0.0, 'oz': 0.0, 'tx': 0.0,
                             'tz': 1000.0, 'obsHeading': 0.0, 'obs54': 1, 'tgtSlot': 0.0, 'catO': 1, 'catT': 1, 'mask': 0xFF, 'scale': 1.0, 'entries': [(1000.0, 1e6, 1.0, 3.0, 0, 0.0, 0)]}, **k)
    e = lambda sq, raw=0, arc=0.0, has=0, gain=1.0, cap=3.0: (f32(math.sqrt(sq)), f32(sq), gain, cap, raw, f32(arc), has)
    yield base(hasTable=False)                                              # a class without a table
    yield base(entries=[])
    yield base()                                                            # exactly on the range
    yield base(entries=[e(struct.unpack('<f', struct.pack('<I', struct.unpack('<I', struct.pack('<f', 1e6))[0] - 1))[0])])   # one step under it
    for m in (0, 1, 2, 4, 6): yield base(mask=m, entries=[e(4e6, 0, gain=1.0), e(4e6, 1, gain=2.0), e(4e6, 2, gain=3.0)])
    yield base(tx=0.0, tz=0.0)                                              # one on top of the other
    yield base(tx=0.0, tz=0.0, entries=[e(4e6, 2, 0.5, 1)], obsHeading=1.0)
    for a in (0.785, 0.78539816, 0.7853982, 0.786, 0.0): yield base(tx=1000.0, tz=1000.0, entries=[e(4e6, 2, a, 1)])   # on the edge of the arc
    for h in (3.1, -3.1, 6.2, -6.2, 3.14159265): yield base(tx=-1.0, tz=-1000.0, obsHeading=f32(h), entries=[e(4e6, 2, 0.1, 1)])   # over the +-180 line
    for slot, cap in ((2.0, 3.0), (2.5, 3.0), (3.0, 3.0), (5.0, 3.0), (-1.0, 0.5)): yield base(tgtSlot=slot, entries=[e(4e6, 0, cap=cap)])   # the level cap
    for k8, fl, w in ((1, 0, 0.5), (1, 1, 0.5), (0, 0, 0.5), (1, 0, 1.5)): yield base(tgtKind8=k8, flag922=fl, w78=w, catT=4)
    for w in (0.5, 0.75, 1.5): yield base(w74=w)
    for s in (0.396, 1.165): yield base(tgtSig=f32(s))
    for on, k5 in ((1, 1), (1, 0), (0, 0)): yield base(envOn=on, env=1.2, tgtKind5=k5, tgtSig=0.4)
    yield base(entries=[e(4e6, 0, gain=2.0), e(1.0, 1, gain=9.0), e(4e6, 2, 0.1, 1, gain=5.0)])
def main():
    x = exe_sensor.ExeSensor(exe=sys.argv[2]); rng = random.Random(24122026); cases = list(edge(rng)); n = 200 - len(cases)
    cases += [make_case(rng) for _ in range(n)]
    rows = ['# Recon_EvaluateSensors of the original machine code (Unicorn, x87 PC24): make_exe_cases.py. ' + ' '.join(INTS) + ' | ' + ' '.join(FLOATS) + ' (float bits) | found best | entries: dist distSq gain most raw arc hasArc']
    for c in cases:
        found, best = x.run(c)
        rows.append('\t'.join([str(int(c[k])) for k in INTS] + [bits(c[k]) for k in FLOATS] + [str(found), bits(best), str(len(c['entries']))] +
                              [' '.join([bits(v) for v in e[:4]] + [str(e[4]), bits(e[5]), str(e[6])]) for e in c['entries']]))
    open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'exe_cases.tsv'), 'w', newline='\n').write('\n'.join(rows) + '\n')
    print('%d cases (%d edge), found in %d' % (len(cases), 200 - n, sum(r.split('\t')[18] == '1' for r in rows[1:])))
main()
