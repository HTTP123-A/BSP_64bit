# l4_check.py IN_R4NULL.txt OUT_R4NULL.txt REPLAY.txt [--expected HASH] [--expect-fail]   (linux_p L4, 22.12.2026)
# The d3d9 facade on Linux against the Windows game: r4null's verdict on the Windows records (IN) and on the records the Linux facade made from the
# same calls (OUT, d3d9_replay). PASS when OUT is CLEAN, its draw-list hash equals IN's (and --expected, the recorded Windows hash), the frame and draw
# counts are equal, the replay mapped every id back, and every kind of record but OP_SURFACE is byte-equal to the Windows records (padding aside). --expect-fail (a plant run): the verdict must be FAIL -> "L4 PLANT CAUGHT", else "L4 PLANT MISSED".
import re, sys
args = [a for a in sys.argv[1:] if not a.startswith('--')]; expect_fail = '--expect-fail' in sys.argv
expected = sys.argv[sys.argv.index('--expected') + 1] if '--expected' in sys.argv else None
if expected in args: args.remove(expected)
def r4null(path):
    t = open(path, errors='replace').read(); m = re.search(r'draw list ([0-9a-f]{16}), (CLEAN|\w+)', t); s = re.search(r'(\d+) records, (\d+) frames .*?, (\d+) draws, (\d+) primitives', t)
    return (m.group(1), m.group(2), tuple(int(x) for x in s.groups()[1:])) if m and s else (None, None, None)
bad = []
ih, iv, ic = r4null(args[0]); oh, ov, oc = r4null(args[1]); rep = open(args[2], errors='replace').read()
if not ih or not oh: print('L4 INFRA: no r4null verdict (%s, %s)' % (ih, oh)); sys.exit(2)
if iv != 'CLEAN': bad.append('the Windows records are not CLEAN (%s)' % iv)
if expected and ih != expected: bad.append('the Windows records give %s, recorded %s (other trace?)' % (ih, expected))
if ov != 'CLEAN': bad.append('the facade records are %s' % ov)
if oh != ih: bad.append('draw list %s != Windows %s' % (oh, ih))
if oc[0] != ic[0] or oc[1] != ic[1]: bad.append('frames/draws %s != Windows %s' % (oc[:2], ic[:2]))
m = re.search(r'(\d+) ids not mapped back', rep)
if not m: bad.append('no d3d9_replay summary (did it stop? see d3d9_replay.log)')
elif int(m.group(1)): bad.append('%s ids not mapped back' % m.group(1))
for op, a, b in re.findall(r'op (\w+)\s+in\s+(\d+) out\s+(\d+)\s+bytes DIFFER', rep):   # every record byte-equal to Windows (padding aside); level surfaces are named when first used, not when made
    if op != 'surface': bad.append('records %s: %s in, %s out, bytes differ' % (op, a, b))
verdict = 'FAIL' if bad else 'PASS'
print('L4 %s: facade draw list %s, Windows %s, %d frames, %d draws%s' % (verdict, oh, ih, oc[0], oc[1], ''.join('\n  - ' + b for b in bad)))
if expect_fail:
    print('L4 PLANT %s' % ('CAUGHT' if bad else 'MISSED')); sys.exit(0 if bad else 1)
sys.exit(1 if bad else 0)
