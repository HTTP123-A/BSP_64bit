# sheet.py RUNDIR OUT.png T0 T1 [LABELFILE] - picture sheet of the shots whose mission clock (s) lies in T0..T1; label = clock + the last tail line before it
import sys, glob, re
from PIL import Image, ImageDraw
d, out, t0, t1 = sys.argv[1], sys.argv[2], float(sys.argv[3]), float(sys.argv[4])
marks = []
for l in open(d + '/engine.log', errors='replace'):
    m = re.search(r'\[lua\] (\w+) t (\d+) (.*)', l)
    if m: marks.append((float(m.group(2)), m.group(1) + ' ' + m.group(3)[:40]))
fs = []
for f in glob.glob(d + '/shots/*.png'):
    c = int(re.search(r'clock(\d+)', f).group(1)) / 10.0
    if t0 <= c <= t1: fs.append((c, f))
fs.sort()
if len(fs) > 24: fs = fs[::max(1, len(fs) // 24)][:24]
w, h, cols = 400, 300, 4; rows = (len(fs) + cols - 1) // cols
S = Image.new('RGB', (cols * w, max(1, rows) * h))
for i, (c, f) in enumerate(fs):
    im = Image.open(f).convert('RGB').resize((w, h)); dr = ImageDraw.Draw(im)
    lab = [t for (tt, t) in marks if tt <= c][-1:] or ['']
    dr.rectangle((0, 0, w, 16), fill=(0, 0, 0)); dr.text((4, 2), '%.0f s  %s' % (c, lab[0]), fill=(255, 255, 0))
    S.paste(im, ((i % cols) * w, (i // cols) * h))
S.save(out); print(out, len(fs), 'pictures')
