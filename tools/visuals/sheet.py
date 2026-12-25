"""sheet.py OUT.jpg DIR_OR_PNG... [--cols 4] [--w 480] [--from N] [--to N] - contact sheet of a run's shots, in time order, file names under each."""
import glob, os, sys
from PIL import Image, ImageDraw
a = sys.argv[1:]; opt = {'--cols': 4, '--w': 480, '--from': 0, '--to': 999}
for k in list(opt):
    if k in a: i = a.index(k); opt[k] = int(a[i + 1]); del a[i:i + 2]
f = []
for p in a[1:]: f += sorted(glob.glob(p + '/*.png')) if os.path.isdir(p) else [p]
f = f[opt['--from']:opt['--to']]; w = opt['--w']; c = opt['--cols']; ims = [Image.open(p).convert('RGB') for p in f]; h = w * ims[0].height // ims[0].width
s = Image.new('RGB', (c * w, -(-len(f) // c) * (h + 12))); d = ImageDraw.Draw(s)
for i, (p, m) in enumerate(zip(f, ims)): x, y = i % c * w, i // c * (h + 12); s.paste(m.resize((w, h)), (x, y)); d.text((x + 2, y + h), os.path.basename(p), fill=(255, 255, 255))
s.save(a[0], quality=85); print(a[0], len(f), 'pictures')
