#!/usr/bin/env python3
"""sheet.py TAG OUT.jpg [SCENE ...] - contact sheet: the picture of every pose of the scenes, with its name and clock."""
import glob, os, re, sys
from PIL import Image, ImageDraw
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H); import scenes
def pick(tag, s):
    f = {int(re.search(r'clock(\d+)', p).group(1)) / 10: p for p in glob.glob('%s/runs/%s/%s/shots/*.png' % (H, tag, s))}
    return [(n, c, min(f, key=lambda k: abs(k - c)), f[min(f, key=lambda k: abs(k - c))]) for n, c in scenes.shots(s)] if f else []
if __name__ == '__main__':
    tag, out = sys.argv[1:3]; L = [(s,) + x for s in (sys.argv[3:] or scenes.SCENES) for x in pick(tag, s)]
    W, K, C = 800, 450, 2; o = Image.new('RGB', (W * C, (K + 4) * ((len(L) + C - 1) // C)))
    for i, (s, n, c, k, p) in enumerate(L):
        im = Image.open(p).convert('RGB').resize((W, K), Image.LANCZOS); ImageDraw.Draw(im).text((250, 6), '%s %s  clock %.1f' % (s, n, k), fill=(255, 255, 0)); o.paste(im, (W * (i % C), (K + 4) * (i // C)))
    o.save(out, quality=85); print(out, len(L))
