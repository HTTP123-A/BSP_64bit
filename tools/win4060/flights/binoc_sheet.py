# binoc_sheet.py - before / after sheet of two BINOC flights (tools/win4060/flights/BINOC.sh), one row per ship class.
#   python -B tools/win4060/flights/binoc_sheet.py BEFORE_DIR AFTER_DIR OUT.png [--pick 8x_bow,8x_left] [--contact DIR]
#     BEFORE_DIR / AFTER_DIR = out/w4060/BINOC_<run> (engine.log + shots/frame_<n>_clock<10 x s>.png)
#     --pick: which moments of each class's minute (BINOC.sh timeline, s = 15 + 60 (k - 1) = its spawn clock):
#             2x_bow s+18, 4x_bow s+21, 8x_bow s+24, 2x_left s+30, 4x_left s+33, 8x_left s+36  (the steps press mouse button 3 at
#             about s+16, +19, +22, +25 (down) and again after the left turn at +28, +31, +34, +37; the picture about 2 s after a press)
#     --contact DIR: also every picture of each class's minute, small, one sheet per class and flight (to check the picks by eye)
#   python -B tools/win4060/flights/binoc_sheet.py --up RUN_DIR   (24.12, BINOC.sh): were the binoculars up? A binocular picture has the black
#     surround: the left edge strip (x 0.5..4 %, y 35..65 %) or the notch between the lenses at the bottom centre (x 44..56 %, y 94..99.5 %) is dark
#     (mean < 30 of 255); without binoculars both are sea, sky or the own bow. Per selected class: pictures up in its bow window (s+17..s+27) and its left window (s+32..s+42). Exit 1 when a class has none.
import glob, os, re, sys
from PIL import Image, ImageDraw, ImageStat

MOMENTS = {'2x_bow': 18, '4x_bow': 21, '8x_bow': 24, '2x_left': 33, '4x_left': 36, '8x_left': 39}   # 24.12: the tail presses at +16/19/22/25 and +31/34/37/40 (binoc_tail.lua BINOC.zoom)


def flight(d):
    shots = {}
    for f in glob.glob(os.path.join(d, 'shots', 'frame_*_clock*.png')):
        m = re.search(r'clock(\d+)\.png$', f)
        if m: shots[int(m.group(1)) / 10.0] = f
    log = open(os.path.join(d, 'engine.log'), encoding='latin-1').read() if os.path.exists(os.path.join(d, 'engine.log')) else ''
    sel = {int(k): (int(c), float(t)) for k, c, t in re.findall(r'BINOC (\d+) class (\d+) selected at ([\d.]+)', log)}
    return shots, sel


def nearest(shots, t, tol=1.6):
    if not shots: return None
    c = min(shots, key=lambda x: abs(x - t))
    return shots[c] if abs(c - t) <= tol else None


def label(img, text):
    d = ImageDraw.Draw(img); d.rectangle([0, 0, img.width, 22], fill=(0, 0, 0)); d.text((6, 4), text, fill=(255, 255, 255)); return img


def is_up(f):
    im = Image.open(f).convert('L'); w, h = im.size
    left = im.crop((int(w * 0.005), int(h * 0.35), int(w * 0.04), int(h * 0.65)))   # 4x / 8x: the surround left of the lenses
    notch = im.crop((int(w * 0.44), int(h * 0.94), int(w * 0.56), int(h * 0.995)))  # 2x too: the dark notch between the lenses at the bottom
    return ImageStat.Stat(left).mean[0] < 30 or ImageStat.Stat(notch).mean[0] < 30


def up(d):
    shots, sel = flight(d); bad = 0
    if not sel: print('BINOC up: no class selected in', d); return 1
    for k in sorted(sel):
        s = 15 + 60 * (k - 1); n = {}
        for tag, a, b in (('bow', 17, 27), ('left', 32, 42)):
            ts = [t for t in shots if s + a <= t <= s + b]; n[tag] = (sum(is_up(shots[t]) for t in ts), len(ts))
        ok = n['bow'][0] > 0 and n['left'][0] > 0; bad += not ok
        print('BINOC up %d class %d: bow %d of %d pictures, left %d of %d %s' % (k, sel[k][0], n['bow'][0], n['bow'][1], n['left'][0], n['left'][1], 'ok' if ok else 'NOT UP'))
    return 1 if bad else 0


def main():
    a = sys.argv[1:]
    if a and a[0] == '--up': sys.exit(up(a[1]))
    before, after, out = a[0], a[1], a[2]
    picks = (a[a.index('--pick') + 1] if '--pick' in a else '8x_bow,8x_left').split(',')
    names = dict(re.findall(r'(\d+)=([^,]+)', a[a.index('--names') + 1])) if '--names' in a else {}
    B, A = flight(before), flight(after)
    ks = sorted(set(B[1]) | set(A[1]))
    W, H = 640, 360
    sheet = Image.new('RGB', (W * 2 * len(picks), H * len(ks) + 30), (20, 20, 20))
    ImageDraw.Draw(sheet).text((8, 8), 'BINOC before (left: %s) / after (right: %s), binoculars up over the bow and turned left' % (os.path.basename(before), os.path.basename(after)), fill=(255, 255, 0))
    for r, k in enumerate(ks):
        s = 15 + 60 * (k - 1)
        for c, p in enumerate(picks):
            for side, (shots, sel) in enumerate((B, A)):
                f = nearest(shots, s + MOMENTS[p])
                cls = (sel.get(k) or (0, 0))[0]
                img = Image.open(f).convert('RGB').resize((W, H)) if f else Image.new('RGB', (W, H), (60, 0, 0))
                label(img, '%s class %s %s %s %s' % ('BEFORE' if side == 0 else 'AFTER', cls, names.get(str(cls), ''), p, os.path.basename(f) if f else 'no picture'))
                sheet.paste(img, ((c * 2 + side) * W, 30 + r * H))
    sheet.save(out)
    print('sheet', out, len(ks), 'classes')
    if '--contact' in a:
        cd = a[a.index('--contact') + 1]; os.makedirs(cd, exist_ok=True)
        for tag, (shots, sel) in (('before', B), ('after', A)):
            for k in ks:
                s = 15 + 60 * (k - 1); ts = sorted(t for t in shots if s + 10 <= t < s + 50)
                if not ts: continue
                w, h = 320, 180; cols = 6; img = Image.new('RGB', (w * cols, h * ((len(ts) + cols - 1) // cols)))
                for i, t in enumerate(ts):
                    img.paste(label(Image.open(shots[t]).convert('RGB').resize((w, h)), '%.1f' % t), ((i % cols) * w, (i // cols) * h))
                img.save(os.path.join(cd, '%s_k%d.png' % (tag, k)))


if __name__ == '__main__':
    main()
