"""Offline picture of [fire_fx] (no game): the scene of fire_fx_test.exe --dump drawn with the sizes, lives and alphas of fire_fx.h kLooks.

  python -B tools/fx/fire/preview.py OUT.png      (builds the test first: python -B src/x64/clean/tests/fx/fire_fx.py)

A pinhole camera at the dump's eye (600, 120, -2600) looking north (+z), 60 degrees vertical, 1280 x 720. Soft discs stand for the sprites
(the game draws animated smoke textures), so this shows the layout, the lean down the wind, the sizes and the LOD rows - not the final look.
Three burning ships (1, 2, 3 fires; the 3-fire one steams west at 8 m/s, its column trails), one ship that sank burning (patch on the left),
wind from the west (+x) 8 m/s; the heavy-fire ship has leaked burning oil twice behind it.
"""
import os
import subprocess
import sys

from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, HERE)
import fire_layer

EXE = os.path.join(REPO, 'src', 'x64', 'clean', 'obj', 't', 'fire_fx', 'fire_fx_test.exe')
W, H = 1280, 720
EYE = (600.0, 120.0, -2600.0)
F = (H / 2) / 0.57735
COLOUR = {1120: (26, 23, 20), 1121: (44, 41, 38), 1122: (76, 72, 66), 1123: (61, 59, 56), 1124: (18, 14, 10), 1125: (18, 14, 10), 1126: (18, 14, 10),
          1127: (255, 158, 76), 1128: (255, 158, 76), 1129: (255, 158, 76), 1130: (31, 28, 26)}


def project(x, y, z):
    d = z - EYE[2]
    if d < 1.0: return None
    return W / 2 + (x - EYE[0]) / d * F, H / 2 - (y - EYE[1]) / d * F, d


def alpha_at(share):                                                       # Linear 4: 0 -> 1 at 20 % -> 0.8 at 70 % -> 0
    if share < 0.2: return share / 0.2
    if share < 0.7: return 1.0 - 0.2 * (share - 0.2) / 0.5
    return max(0.0, 0.8 * (1.0 - share) / 0.3)


def blob(size, rgb, alpha, flat=False):
    r = max(2, int(size))
    im = Image.new('RGBA', (2 * r, 2 * r), rgb + (0,))
    d = ImageDraw.Draw(im)
    d.ellipse((r * 0.25, r * 0.25, r * 1.75, r * 1.75), fill=rgb + (int(255 * alpha),))
    im = im.filter(ImageFilter.GaussianBlur(r * 0.22))
    return im.resize((2 * r, max(2, int(2 * r * 0.18)))) if flat else im


def main(out):
    looks = {l['row']: l for l in fire_layer.header()['looks']}
    text = subprocess.run([EXE, '--dump'], capture_output=True, text=True, check=True).stdout
    items = []
    for line in text.splitlines():
        f = line.split()
        if f[0] == 'puff':
            row, x, y, z, age = int(f[1]), float(f[2]), float(f[3]), float(f[4]), float(f[5])
            l = looks[row]; share = min(1.0, age / l['life'])
            items.append((z, 'puff', row, x, y, z, l['size0'] + (l['size1'] - l['size0']) * share, l['alpha'] * alpha_at(share), l['flat']))
        elif f[0] == 'patch':
            items.append((float(f[2]), 'patch', 0, float(f[1]), 0.0, float(f[2]), float(f[3]), float(f[4]), True))
    sky = Image.new('RGBA', (W, H))
    d = ImageDraw.Draw(sky)
    for yy in range(H // 2):
        t = yy / (H / 2); d.line([(0, yy), (W, yy)], fill=(int(120 + 70 * t), int(150 + 60 * t), int(190 + 45 * t), 255))
    for yy in range(H // 2, H):
        t = (yy - H / 2) / (H / 2); d.line([(0, yy), (W, yy)], fill=(int(40 - 20 * t), int(70 - 30 * t), int(95 - 35 * t), 255))
    for z, kind, row, x, y, zz, size, a, flat in sorted(items, key=lambda i: -i[0]):
        p = project(x, y, zz)
        if not p: continue
        sx, sy, dist = p
        if kind == 'patch':                                                  # the slick as the sea sees it: a flat dark ellipse, orange rim if burning
            r = size / dist * F
            el = blob(r, (20, 16, 12), 0.75, True); sky.alpha_composite(el, (int(sx - el.width / 2), int(sy - el.height / 2)))
            continue
        r = size / 2 / dist * F
        rgb = COLOUR[row]
        im = blob(r, rgb, min(1.0, a), flat)
        if row >= 1127 and row <= 1129:                                      # flames: a few small additive sprites over the patch + low smoke
            glow = blob(max(2.0, r * 0.5), (255, 150, 60), 0.9)
            for k in range(-2, 3):
                sky.alpha_composite(glow, (int(sx + k * r * 0.5 - glow.width / 2), int(sy - glow.height / 2 - r * 0.1)))
            im = blob(r, (24, 22, 20), 0.55)
            sy -= r * 0.6
        sky.alpha_composite(im, (int(sx - im.width / 2), int(sy - im.height / 2)))
    d = ImageDraw.Draw(sky)
    d.text((12, 10), 'fire_fx offline preview (fire_fx.h numbers, soft discs for sprites): wind -> +x 8 m/s; columns 1 / 2 / 3 fires; '
                     'sunk ship patch (left); heavy-fire leaks', fill=(255, 255, 255, 255))
    d.line([(W - 140, 30), (W - 40, 30)], fill=(255, 255, 255, 255), width=3); d.polygon([(W - 40, 24), (W - 28, 30), (W - 40, 36)], fill=(255, 255, 255, 255))
    d.text((W - 150, 38), 'wind', fill=(255, 255, 255, 255))
    sky.convert('RGB').save(out)
    print('preview: %d puffs / patches drawn into %s' % (len(items), out))


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else 'fire_fx_preview.png')
