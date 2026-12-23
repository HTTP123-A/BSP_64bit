"""python sheet.py out.png title before_prefix after_prefix"""
import sys
from PIL import Image, ImageDraw
out, title, b, a = sys.argv[1:5]; V = ['side', 'q34', 'rear', 'top']
im = [[Image.open('%s_%s.png' % (p, v)) for v in V] for p in (b, a)]; w, h = im[0][0].size
S = Image.new('RGB', (w * 4, h * 2 + 40), (30, 30, 30)); d = ImageDraw.Draw(S); d.text((10, 12), title + '   top row: BEFORE (installed)   bottom row: AFTER', fill=(255, 255, 255))
for r in range(2):
    for c in range(4): S.paste(im[r][c], (c * w, 40 + r * h))
S.save(out)
