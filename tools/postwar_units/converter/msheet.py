"""python msheet.py out.png title row1prefix:label row2prefix:label ..."""
import sys
from PIL import Image, ImageDraw
out, title = sys.argv[1:3]; rows = [r.rsplit('|', 1) for r in sys.argv[3:]]; V = ['front', 'q34', 'side', 'top']
w, h = 600, 467
S = Image.new('RGB', (w * 4, 40 + len(rows) * (h + 24)), (30, 30, 30)); d = ImageDraw.Draw(S); d.text((10, 12), title, fill=(255, 255, 255))
for r, (p, lab) in enumerate(rows):
    y = 40 + r * (h + 24); d.text((10, y + 4), lab, fill=(255, 220, 120))
    for c, v in enumerate(V):
        try: im = Image.open('%s_%s.png' % (p, v)).convert('RGB').resize((w, h))
        except FileNotFoundError: continue
        S.paste(im, (c * w, y + 24))
S.save(out); print(out)
