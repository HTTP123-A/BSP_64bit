# flaps_sheet.py DIR OUT T0 T1 [N [COLS]] - sheet of up to N pictures (default 12, 3 columns) whose mission clock (s) lies in T0..T1, each labelled
# with its clock and the flight's last line before it ("FLAPS t <clock> phase <p> unit <name> class <id> y .. dy ..").  DIR: shots/ or jpg/ + guest64.log
import glob, os, re, sys
from PIL import Image, ImageDraw
d, out, t0, t1 = sys.argv[1], sys.argv[2], float(sys.argv[3]), float(sys.argv[4])
n = int(sys.argv[5]) if len(sys.argv) > 5 else 12; cols = int(sys.argv[6]) if len(sys.argv) > 6 else 3
log = next((os.path.join(d, p) for p in ('guest64.log', 'run/guest64.log') if os.path.exists(os.path.join(d, p))), None)
engine = os.path.join(d, 'engine.log')
marks = []
for path in (log, engine):
    if not path or not os.path.exists(path): continue
    for l in open(path, encoding='utf-8', errors='replace'):
        m = re.search(r'FLAPS t ([\d.]+) phase (.*)', l)
        if m: marks.append((float(m.group(1)), m.group(2).strip()))
    if marks: break
fs = sorted((int(re.search(r'clock(\d+)', f).group(1)) / 10.0, f) for s in ('jpg', 'shots') for f in glob.glob(os.path.join(d, s, '*clock*')))
fs = [x for x in fs if t0 <= x[0] <= t1]
if len(fs) > n: fs = [fs[i * len(fs) // n] for i in range(n)]
w, h = 1500 // cols, 1500 // cols * 9 // 16
S = Image.new('RGB', (cols * w, max(1, (len(fs) + cols - 1) // cols) * h))
for i, (c, f) in enumerate(fs):
    im = Image.open(f).convert('RGB').resize((w, h)); dr = ImageDraw.Draw(im)
    lab = ([t for (tt, t) in marks if tt <= c + 0.05] or [''])[-1]
    dr.rectangle((0, 0, w, 13), fill=(0, 0, 0)); dr.text((3, 1), '%.0f s  %s' % (c, lab), fill=(255, 255, 0)); S.paste(im, ((i % cols) * w, (i // cols) * h))
S.save(out); print(out, len(fs), 'pictures')
