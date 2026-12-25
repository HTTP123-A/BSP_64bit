"""skyband 23.12: finds the fog skirt's underwater colour in a flight's pictures.

The sky dome model (skybox.mmod) carries a fog skirt (shaderfx/common/fogsurface.shfx) that hangs under the camera and fills
what lies past the sea's far edge (the sea grid stops at the camera's far plane). Above water its pixel shader paints every
part more than ~200-1000 m below the eye with the scene's UNDERWATER fog colour (UWFogColor, IJN20: 0.11 0.17 0.20). Below the
horizon, past the sea, that part shows: a flat dark teal sheet under the horizon at altitude (7 km: half the screen) and a
thin darker band along the horizon at 0.5-1.5 km (owner, B20.11, J7W1 at 1282 m). The renderer now paints the skirt with the
fog colour above water ([v] fog_skirt=1, bsp_r4host.cpp compileCached); fog_skirt=0 is the old look (the plant).

A picture fails when one connected patch of that dark teal (r 12..50, g 32..70, b 38..76, g > r + 12, b >= g, on a quarter-size
copy) is at least WIDE % of the picture wide and 0.5 % of its area: the sheet spans the view; HUD boxes and dark planes do not.
Usage: skirt_check.py SHOTS_DIR [MIN_CLOCK_TENTHS=0] [WIDE=50]  -> "skirt_check: N pictures, worst X% (file), FAIL/PASS"
"""
import os, re, sys
from PIL import Image

def share(path, wide):
    im = Image.open(path).convert('RGB'); w, h = im.width // 4, im.height // 4
    im = im.resize((w, h)); px = im.load()
    teal = bytearray(w * h)
    for y in range(h):
        for x in range(w):
            r, g, b = px[x, y]
            if 12 <= r <= 50 and 32 <= g <= 70 and 38 <= b <= 76 and g > r + 12 and b >= g: teal[y * w + x] = 1
    best = 0.0
    for s in range(w * h):
        if teal[s] != 1: continue
        teal[s] = 2; stack = [s]; n = 0; x0 = x1 = s % w
        while stack:
            q = stack.pop(); n += 1; qx, qy = q % w, q // w; x0 = min(x0, qx); x1 = max(x1, qx)
            for nx, ny in ((qx + 1, qy), (qx - 1, qy), (qx, qy + 1), (qx, qy - 1)):
                if 0 <= nx < w and 0 <= ny < h and teal[ny * w + nx] == 1: teal[ny * w + nx] = 2; stack.append(ny * w + nx)
        if 100.0 * (x1 - x0 + 1) / w >= wide and n >= 0.005 * w * h: best = max(best, 100.0 * n / (w * h))
    return best

def main():
    d = sys.argv[1]; lo = int(sys.argv[2]) if len(sys.argv) > 2 else 0; wide = float(sys.argv[3]) if len(sys.argv) > 3 else 50.0
    rows = []
    for f in sorted(os.listdir(d)):
        m = re.search(r'clock(\d+)\.png$', f)
        if m and int(m.group(1)) >= lo: rows.append((share(os.path.join(d, f), wide), f))
    if not rows: print('skirt_check: no pictures in', d); return 2
    rows.sort(reverse=True); bad = [r for r in rows if r[0] > 0]
    print('skirt_check: %d pictures, %d with a teal sheet %.0f%%+ wide (worst %.2f%% of the picture, %s): %s' % (len(rows), len(bad), wide, rows[0][0], rows[0][1], 'FAIL' if bad else 'PASS'))
    for s, f in bad[:5]: print('  %.2f%% %s' % (s, f))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
