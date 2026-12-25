"""sheet.py OUT.jpg COLS WIDTH FILE.. - contact sheet, file names as captions ('A|caption' = own caption)"""
import os, sys
from PIL import Image, ImageDraw
out, cols, w = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); L = []
for a in sys.argv[4:]:
    f, _, c = a.partition('|'); im = Image.open(f).convert('RGB'); im = im.resize((w, w * im.size[1] // im.size[0]), Image.LANCZOS); ImageDraw.Draw(im).text((6, 4), c or os.path.splitext(os.path.basename(f))[0], fill=(255, 235, 60)); L.append(im)
rows = [L[i:i + cols] for i in range(0, len(L), cols)]; H = [max(i.size[1] for i in r) for r in rows]; S = Image.new('RGB', (cols * w, sum(H))); y = 0
for r, h in zip(rows, H):
    for k, i in enumerate(r): S.paste(i, (k * w, y))
    y += h
S.save(out, quality=88)
