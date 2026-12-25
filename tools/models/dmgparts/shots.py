r"""Pictures of ship damage states with the game's own shaders (bsp_view_bg, DX11 port of the game shaders).
python -B shots.py <model> <out.png> [--sections 03,04|all|none] [--views yaw:pitch[:x:y:z:half] ...] [--size 1600x900]
  --sections: which sections are shown destroyed (their ep node hidden, roncs node shown); none = intact ship.
  a view with x:y:z:half is a crop around that world point (half height in metres) out of one big frame.
Env BSP_VIEWER, BSP_GAME, BSP_ANALYSIS override the viewer, game folder and shader folder.
"""
import os
import re
import subprocess
import sys

import numpy as np

VIEWER = os.environ.get("BSP_VIEWER", r"C:\BSP\Battlestation Pacifics\MOD\hybrid\mod_src\model_fix\viewer_bg\bsp_view_bg.exe")
GAME = os.environ.get("BSP_GAME", r"C:\BSP\BSP_Source\out\game")
ANALYSIS = os.environ.get("BSP_ANALYSIS", os.path.join(GAME, r"bin\renderer\analysis"))
FOV = 40.0


def hide_for(sections):
    base = r"_\d\d-fizika|kettetores|letorik|allocsavar|romboltcsavar"
    if sections == "all":
        return base + "|ep_fizika"
    if not sections or sections == "none":
        return base + "|roncs"
    nums = "|".join("%02d" % int(s) for s in sections.split(","))
    return base + r"|roncs_fizika_(?!(%s)\b)\d\d|ep_fizika_(%s)\b" % (nums, nums)


def render(model, out, yaw, pitch, zoom, size, hide, texdir=None):
    c = [VIEWER, model, "--game", GAME, "--analysis", ANALYSIS, "--out", out, "--size", size, "--yaw", str(yaw), "--pitch", str(pitch),
         "--zoom", str(zoom), "--msaa", "4", "--hide", hide]
    if texdir:
        c += ["--texdir", texdir]
    r = subprocess.run(c, capture_output=True, text=True, creationflags=0x4000 if os.name == "nt" else 0, timeout=300)
    if r.returncode:
        print("viewer failed", r.stdout[-400:], r.stderr[-400:])
    return r.stdout


def crop_view(model, out, yaw, pitch, pt, half, hide, size=(1600, 900), texdir=None):
    from PIL import Image
    Image.MAX_IMAGE_PIXELS = None
    W, H, ZO = 6400, 3600, 1.3
    tmp = out + ".big.png"
    s = render(model, tmp, yaw, pitch, ZO, "%dx%d" % (W, H), hide, texdir)
    m = re.search(r"bounds \(([-\d. ]+)\) - \(([-\d. ]+)\)", s)
    lo, hi = np.array(m[1].split(), float), np.array(m[2].split(), float)
    c = (lo + hi) / 2
    D = .5 * np.linalg.norm(hi - lo) / np.sin(np.radians(FOV) / 2) * 1.05 / ZO
    ya, pa = np.radians(yaw), np.radians(pitch)
    eye = c + np.array([np.cos(pa) * np.sin(ya), np.sin(pa), -np.cos(pa) * np.cos(ya)]) * D
    zx = (c - eye) / np.linalg.norm(c - eye)
    xx = np.cross([0, 1., 0], zx)
    xx /= np.linalg.norm(xx)
    yx = np.cross(zx, xx)
    d = np.asarray(pt, float) - eye
    zv = d @ zx
    t = np.tan(np.radians(FOV) / 2)
    X = (d @ xx / (zv * t * W / H) + 1) / 2 * W
    Y = (1 - d @ yx / (zv * t)) / 2 * H
    sc = half / (zv * t) * H / 2
    asp = size[0] / size[1]
    im = Image.open(tmp).convert("RGB")
    im.crop((int(X - sc * asp), int(Y - sc), int(X + sc * asp), int(Y + sc))).resize(size, Image.LANCZOS).save(out)
    os.remove(tmp)


def main(a):
    if len(a) < 2:
        print(__doc__)
        return 2
    model, out = os.path.abspath(a[0]), a[1]
    opt = lambda k, d=None: a[a.index(k) + 1] if k in a else d
    sec = opt("--sections", "all")
    hide = hide_for(sec)
    size = tuple(int(x) for x in opt("--size", "1600x900").split("x"))
    views = a[a.index("--views") + 1:] if "--views" in a else ["75:8"]
    views = [v for v in views if not v.startswith("--")]
    tex = opt("--tex")
    outs = []
    for i, v in enumerate(views):
        f = [float(x) for x in v.split(":")]
        o = out if len(views) == 1 else out.replace(".png", "_%d.png" % i)
        if len(f) >= 6:
            crop_view(model, o, f[0], f[1], f[2:5], f[5], hide, size, tex)
        else:
            render(model, o, f[0], f[1], f[2] if len(f) > 2 else 2.2, "%dx%d" % size, hide, tex)
        outs.append(o)
    print("\n".join(outs))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
