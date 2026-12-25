r"""sweep_table.py RUNS_DIR CLASSES.TXT OUT_DIR AFTER_PREFIX BEFORE_PREFIX [--top 10] [--notes FILE] - all judged flights of the shimmer sweep in one table.
Reads RUNS_DIR/<prefix>*/shim.json (sweep_judge.py) and the class list (id|type|name|length|model, sweep_classes.py); writes OUT_DIR/classes.tsv (class, name,
model, distance, before t2 / spark, after t2 / spark, verdict), OUT_DIR/top.txt (the worst before and after, how many classes are over the limit, classes with no
result and why) and OUT_DIR/worst.png (for the worst after: picture | flicker map of BEFORE, picture | flicker map of AFTER, at the worse distance).
--notes: lines 'id reason' for classes that cannot be measured (looked at by hand).
A class is over the limit when one of its distances is. Score for the ranking: the worse of t2 / limit and spark / limit."""
import argparse, glob, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sweep_judge import LIMIT
from PIL import Image, ImageDraw
ap = argparse.ArgumentParser()
for k in ('runs', 'classes', 'out', 'after', 'before'): ap.add_argument(k)
ap.add_argument('--top', type=int, default=10); ap.add_argument('--notes'); a = ap.parse_args()
C = [l.rstrip('\n').split('|') for l in open(a.classes, encoding='utf-8') if l.count('|') >= 4]; name = {c[0]: c for c in C}
def read(pre):
    R, gone = {}, {}
    for f in sorted(glob.glob(os.path.join(a.runs, pre + '*', 'shim.json')), key=os.path.getmtime):
        j = json.load(open(f)); d = os.path.dirname(f)
        for k, v in j['shots'].items():
            if v and v['px'] > 0: R[k] = dict(v, dir=d)
            else: gone.setdefault(k.split(':')[0], 'no ship pixels')
        for g in j['gone']: gone[g] = 'did not spawn'
    return R, gone
A, ga = read(a.after); B, gb = read(a.before)
if a.notes:
    for l in open(a.notes, encoding='utf-8'):
        k, _, t = l.strip().partition(' ')
        if k: ga[k] = gb[k] = t
D = sorted(LIMIT); ids = [c[0] for c in C]
def score(r, f): return max(r['t2'] / LIMIT[f][0], r['spark'] / LIMIT[f][1])
def worst(R, i): return max(((score(R['%s:%g' % (i, f)], f), f) for f in D if '%s:%g' % (i, f) in R), default=None)
os.makedirs(a.out, exist_ok=True); out = ['class\tname\tmodel\tdistance\tpixels\tbefore t2\tbefore spark\tafter t2\tafter spark\tverdict']
for i in ids:
    for f in D:
        k = '%s:%g' % (i, f); x, y = A.get(k), B.get(k); s = lambda r: ('%.2f\t%.2f' % (r['t2'], r['spark'])) if r else '-\t-'
        v = 'INCONCLUSIVE ' + ga.get(i, gb.get(i, 'not flown')) if not x else ('OVER' if score(x, f) > 1 else 'ok') + (' (before OVER)' if y and score(y, f) > 1 else ' (before ok)' if y else '')
        out.append('\t'.join([i, name[i][2], name[i][4], '%g' % f, str((x or y or {}).get('px', '-')), s(y), s(x), v]))
open(os.path.join(a.out, 'classes.tsv'), 'w', encoding='utf-8').write('\n'.join(out) + '\n'); T = []
for title, R, g in (('BEFORE', B, gb), ('AFTER', A, ga)):
    W = sorted(((worst(R, i), i) for i in ids if worst(R, i)), reverse=True); n = sum(w[0] > 1 for w, _ in W)
    T.append('%s: %d classes measured, %d over the limit (%s), %d without a result' % (title, len(W), n, ', '.join('%g lengths: t2 %.2f spark %.1f %%' % ((f,) + LIMIT[f]) for f in D), len(ids) - len(W)))
    for f in D: T.append('   over at %g lengths: %d' % (f, sum('%s:%g' % (i, f) in R and score(R['%s:%g' % (i, f)], f) > 1 for i in ids)))
    for (w, f), i in W[:a.top]: r = R['%s:%g' % (i, f)]; o = (A if R is B else B).get('%s:%g' % (i, f)); T.append('   %5s %-34s %g lengths  t2 %5.2f spark %5.2f  (%.2f x limit)   %s: %s' % (i, name[i][2][:34], f, r['t2'], r['spark'], w, 'after' if R is B else 'before', '%.2f / %.2f' % (o['t2'], o['spark']) if o else '-'))
    if R is A: top = W[:a.top]
    T.append('   without a result: ' + (', '.join('%s (%s)' % (i, g.get(i, 'not flown')) for i in ids if not worst(R, i)) or 'none')); T.append('')
both = [i for i in ids if worst(A, i) and worst(B, i)]; T.append('classes measured both times: %d | over before %d, over after %d | mean over them of the worse distance x limit: %.2f -> %.2f' % (len(both), sum(worst(B, i)[0] > 1 for i in both), sum(worst(A, i)[0] > 1 for i in both), sum(worst(B, i)[0] for i in both) / max(1, len(both)), sum(worst(A, i)[0] for i in both) / max(1, len(both))))
open(os.path.join(a.out, 'top.txt'), 'w', encoding='utf-8').write('\n'.join(T) + '\n'); print('\n'.join(T)); rows = []
for (w, f), i in top:
    k = '%s:%g' % (i, f); P = [Image.open(p) for r in (B.get(k), A.get(k)) if r for p in [os.path.join(r['dir'], 'pic', k.replace(':', '_') + '.png')] if os.path.exists(p)]
    if P: rows.append((i, f, P))
if rows:
    s = Image.new('RGB', (max(sum(p.width + 6 for p in P) for _, _, P in rows), sum(max(p.height for p in P) + 18 for _, _, P in rows)), (40, 0, 0)); d = ImageDraw.Draw(s); y = 0
    for i, f, P in rows:
        x = 0; d.text((4, y + 3), '%s %s, %g lengths: %s' % (i, name[i][2], f, 'before | after' if len(P) > 1 else 'after'), fill=(255, 255, 0))
        for p in P: s.paste(p, (x, y + 18)); x += p.width + 6
        y += max(p.height for p in P) + 18
    s.save(os.path.join(a.out, 'worst.png'))
