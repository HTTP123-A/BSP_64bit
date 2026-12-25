r"""Per-unit texture tone (pw_polish 23.12, helper C).
The ship/plane shaders linearise the colour map with pow(c, 2.2) before lighting (ship0F3.pso: log2 * 2.2 -> exp2), so what the
player sees scales with the LINEAR luminance of the texels the mesh really uses. A pack albedo that is a few sRGB steps lighter than the
stock textures ends up much brighter in game (black_swan_v2: near white next to the stock RN ships).

cfg\tone.json  {unit: {"gain": a, "gamma": g, "tint": [r, g, b] | null, "tint_mix": t, "target": {...}, "measured": {...}, "reason": "..."}}
  applied per texel in linear space (2.2):  Y = luminance(lin);  Y' = a * Y ** g;  lin' = lin * Y'/Y  (chroma kept),
  then optional tint: lin' = (1 - t) * lin' + t * Y' * tint / lum(tint)   (moves the hue toward the target paint, luminance kept).
  a/g are fitted so that the used texels (UV-rasterised from the mesh) reach the target linear mean + std: the texture's detail
  contrast is kept, only the overall level/spread moves (no flat recolour).
conv.to_dds(png, out) calls apply_unit(img, unit); the unit comes from the out path (mmod/<unit>/models/textures/...).

CLI:
  python -B tone.py stats <mmod> <dds|png> [texname]        used-texel stats of one texture on one model
  python -B tone.py fit <unit> <mmod> <png> --ref rn_ships [--tint r,g,b --tint-mix t] --reason "..."   fit a/g, write cfg\tone.json
"""
import os, sys, json, re
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
CFG = os.path.join(HERE, 'cfg', 'tone.json')
GAMMA = 2.2                     # the shaders' sRGB -> linear (pow 2.2)
LUM = np.array([0.2126, 0.7152, 0.0722])
RES = 1024                      # stats resolution (all textures are measured at this size, so std is comparable)


# ------------------------------------------------------------------ texture io
def load_rgb(path, res=RES):
    """texture (dds/png/tga) -> float RGB 0..1 at res x res (box filter)."""
    from PIL import Image
    im = Image.open(path).convert('RGB')
    if res and im.size != (res, res): im = im.resize((res, res), Image.BOX)
    return np.asarray(im, np.float32) / 255.0


def lin(srgb): return np.power(np.clip(srgb, 0, 1), GAMMA)
def unlin(l): return np.power(np.clip(l, 0, 1), 1 / GAMMA)


# ------------------------------------------------------------------ used texels
def uv_tris(mmod, texname=None, lod=0):
    """UV triangles (k,3,2) of every LOD-`lod` subset whose colour map (slot 0) is texname (case-insensitive; None = all)."""
    sys.path.insert(0, HERE)
    import mmodio
    m = mmodio.Model(mmod); out = []; tn = texname.lower() if texname else None
    for it in m.items:
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh', 'skinedmesh'): continue
            try: st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            except Exception: continue
            for k, s in enumerate(subs):
                if lods and not (lods[min(lod, len(lods) - 1)][2] <= k <= lods[min(lod, len(lods) - 1)][3]): continue
                if not s['tex'] or (tn and s['tex'][0][1].lower() != tn): continue
                T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int)
                if not len(T): continue
                try: _, a, _, _ = mmodio.decode_stream(*st[s['stream']])
                except Exception: continue
                if 'u0' not in a: continue
                out.append(a['u0'][:, :2][T].reshape(-1, 3, 2))
    return np.concatenate(out) if out else np.zeros((0, 3, 2))


def used_mask(UV, res=RES):
    """texels covered by the UV triangles (wrapped into 0..1 per triangle), plus a 1-texel dilation for thin islands."""
    from PIL import Image, ImageDraw
    im = Image.new('L', (res, res), 0); d = ImageDraw.Draw(im)
    if len(UV):
        U = UV - np.floor(UV.min(1, keepdims=True))          # tiling UVs: move each triangle into the 0..1 tile it starts in
        P = U * res
        for t in P: d.polygon([(t[0, 0], t[0, 1]), (t[1, 0], t[1, 1]), (t[2, 0], t[2, 1])], fill=255, outline=255)
    return np.asarray(im) > 0


def stats(rgb, mask=None):
    """luminance stats of the used texels: sRGB luma + linear (2.2) luminance + chroma."""
    px = rgb[mask] if mask is not None and mask.any() else rgb.reshape(-1, 3)
    L = lin(px); Y = L @ LUM; ys = px @ LUM
    mx, mn = px.max(1), px.min(1); sat = np.where(mx > 1e-4, (mx - mn) / np.maximum(mx, 1e-4), 0)
    ml = L.mean(0); chroma = (ml / max(ml @ LUM, 1e-6)).tolist()
    p = lambda a, q: float(np.percentile(a, q))
    return dict(n=int(len(px)), frac=float(len(px) / (rgb.shape[0] * rgb.shape[1])),
                srgb_mean=float(ys.mean()), srgb_std=float(ys.std()), srgb_p5=p(ys, 5), srgb_p50=p(ys, 50), srgb_p95=p(ys, 95),
                lin_mean=float(Y.mean()), lin_std=float(Y.std()), lin_p5=p(Y, 5), lin_p50=p(Y, 50), lin_p95=p(Y, 95),
                sat_mean=float(sat.mean()), chroma=[round(c, 4) for c in chroma], rgb_mean=[round(float(c), 4) for c in px.mean(0)])


def tex_stats(mmod, tex_path, texname=None, res=RES):
    UV = uv_tris(mmod, texname or os.path.basename(tex_path)); rgb = load_rgb(tex_path, res); M = used_mask(UV, res)
    return stats(rgb, M), M, rgb


# ------------------------------------------------------------------ tone transform
def transform(rgb, gain=1.0, gamma=1.0, tint=None, tint_mix=0.0):
    """rgb float 0..1 (sRGB) -> toned sRGB float. Linear-space luminance a*Y**g, chroma kept, optional tint toward a paint hue."""
    L = lin(rgb); Y = L @ LUM; Y2 = gain * np.power(np.maximum(Y, 1e-6), gamma)
    L2 = L * (Y2 / np.maximum(Y, 1e-6))[..., None]
    if tint is not None and tint_mix:
        t = np.asarray(tint, np.float32); t = t / max(float(t @ LUM), 1e-6)
        L2 = (1 - tint_mix) * L2 + tint_mix * Y2[..., None] * t
    return unlin(L2)


GMAX = 2.0   # contrast cap: a texture with less linear contrast than the stock (bimodal paint, no painted-in shadows) is not pushed further
             # than gamma 2 - beyond that its own mid-tones are crushed (black_swan_v2: g 3-4 would turn the 507A-like deck patches near black)


def fit(Y, mean_t, std_t, gmax=GMAX):
    """gain a, gamma g with mean(a*Y^g) = mean_t (exact) and std(a*Y^g) = std_t (as far as 0.5 <= g <= gmax allows); Y = used-texel linear luminance."""
    Y = np.maximum(Y, 1e-4); lo, hi = 0.5, gmax
    cv = lambda g: (lambda z: z.std() / z.mean())(np.power(Y, g))
    want = std_t / mean_t
    for _ in range(60):                      # coefficient of variation rises monotonically with g
        g = (lo + hi) / 2
        if cv(g) < want: lo = g
        else: hi = g
    g = (lo + hi) / 2; a = mean_t / np.power(Y, g).mean()
    return float(a), float(g)


def load_cfg():
    try: return json.load(open(CFG))
    except FileNotFoundError: return {}


def unit_from_out(out):
    m = re.search(r'mmod[\\/]+([^\\/]+)[\\/]+models[\\/]+textures', out.replace('\\', '/'))
    if m: return m.group(1)
    m = re.match(r'pw_(.+)_c\.dds$', os.path.basename(out), re.I)
    return m.group(1) if m else None


def apply_unit(im, unit):
    """PIL RGB image -> toned PIL image (unchanged if the unit has no tone entry). Returns (image, entry or None)."""
    e = load_cfg().get(unit) if unit else None
    if not e or e.get('off'): return im, None
    from PIL import Image
    a = np.asarray(im.convert('RGB'), np.float32) / 255.0
    o = transform(a, e.get('gain', 1.0), e.get('gamma', 1.0), e.get('tint'), e.get('tint_mix', 0.0))
    return Image.fromarray(np.clip(np.round(o * 255), 0, 255).astype(np.uint8), 'RGB'), e


# ------------------------------------------------------------------ CLI
def main(a):
    if a[0] == 'stats':
        s, M, _ = tex_stats(a[1], a[2], a[3] if len(a) > 3 else None); print(json.dumps(s, indent=1))
    elif a[0] == 'fit':
        import argparse
        p = argparse.ArgumentParser(); p.add_argument('unit'); p.add_argument('mmod'); p.add_argument('png'); p.add_argument('--texname')
        p.add_argument('--ref', required=True, help='stock reference group in tone_check (e.g. rn_ships): target = mean of its per-model lin_mean / lin_std')
        p.add_argument('--tint'); p.add_argument('--tint-mix', type=float, default=0.0); p.add_argument('--reason', default='')
        p.add_argument('--gmax', type=float, default=GMAX)
        o = p.parse_args(a[1:])
        import tone_check
        ref = tone_check.group_stats(o.ref)
        mean_t = float(np.mean([r['lin_mean'] for r in ref])); std_t = float(np.mean([r['lin_std'] for r in ref]))
        tn = o.texname or 'pw_%s_c.dds' % o.unit
        UV = uv_tris(o.mmod, tn); rgb = load_rgb(o.png); M = used_mask(UV); s0 = stats(rgb, M)
        Y = lin(rgb[M]) @ LUM; ga, gg = fit(Y, mean_t, std_t, o.gmax)
        tint = [float(x) for x in o.tint.split(',')] if o.tint else None
        s1 = stats(transform(rgb, ga, gg, tint, o.tint_mix), M)
        cfg = load_cfg()
        cfg[o.unit] = dict(gain=round(ga, 5), gamma=round(gg, 5), tint=tint, tint_mix=o.tint_mix,
                           target=dict(ref=o.ref, n_ref=len(ref), lin_mean=round(mean_t, 4), lin_std=round(std_t, 4), gmax=o.gmax),
                           measured=dict(source=dict((k, round(v, 4)) for k, v in s0.items() if k in ('lin_mean', 'lin_std', 'srgb_mean', 'srgb_std')),
                                         toned=dict((k, round(v, 4)) for k, v in s1.items() if k in ('lin_mean', 'lin_std', 'srgb_mean', 'srgb_std'))),
                           reason=o.reason)
        json.dump(cfg, open(CFG, 'w'), indent=1); print(json.dumps(cfg[o.unit], indent=1))


if __name__ == '__main__':
    main(sys.argv[1:])
