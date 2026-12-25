r"""flicker.py - temporal aliasing ("shimmer") of a texture as the game's sampler shows it on a surface seen at a distance, before / after a fix.
  python -B flicker.py A.dds [B.dds ...] --uv u0 v0 u1 v1 --size 100 12 --out DIR [--frames 48] [--aniso 0 8]
A plane of size (length, width) metres carries the uv rectangle (a deck strip of a ship texture). A camera 35 m up and 90 m off to the side looks
at it (as the game's chase camera at the I-boat) and drifts slowly (0.12 m and 0.05 degrees a frame: the ship's rocking / camera smoothing).
Every pixel samples the texture as a D3D11 sampler would: trilinear between the two levels of its footprint (LOD = log2 of the footprint in
texels, clamped to the levels the file HAS: a file without mips is read at level 0 whatever the distance), with anisotropy N: N trilinear probes
along the long axis of the footprint at the LOD of (long axis / N).
Ground truth: the same frame from a 6x6 supersampled level 0 (box), what an ideal filter shows.
Numbers (8-bit luma, mean over pixels on the plane and frames):
  flicker = mean |E_t - E_t-1|, E = frame - ground truth: the error that changes from frame to frame = what the eye sees as shimmer
  error   = mean |E_t| (static aliasing / blur)
Writes DIR\<name>_a<N>.gif (the clip), DIR\strip_a<N>.png (frames 0, 1, 2 of every file side by side + the truth) and DIR\flicker.json."""
import argparse, json, math, os, sys
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import dds

W, H, HFOV = 480, 270, 50.0


def levels_of(path):
    d = dds.Dds(open(path, 'rb').read()); return [d.decode(l)[..., :3].astype(np.float32) for l in range(len(d.levels))]


def bilinear(img, u, v):
    """img (h, w, 3), u, v in texels of this level (wrap)"""
    h, w = img.shape[:2]; x, y = u - 0.5, v - 0.5; x0, y0 = np.floor(x), np.floor(y); fx, fy = (x - x0)[..., None], (y - y0)[..., None]
    x0 = x0.astype(np.int64) % w; y0 = y0.astype(np.int64) % h; x1, y1 = (x0 + 1) % w, (y0 + 1) % h
    return (img[y0, x0] * (1 - fx) + img[y0, x1] * fx) * (1 - fy) + (img[y1, x0] * (1 - fx) + img[y1, x1] * fx) * fy


def trilinear(lv, uv, lod):
    """uv in 0..1, lod float array (clamped to the file's levels)"""
    lod = np.clip(lod, 0, len(lv) - 1); l0 = np.floor(lod).astype(int); f = (lod - l0)[..., None]; l1 = np.minimum(l0 + 1, len(lv) - 1)
    out = np.zeros(uv.shape[:-1] + (3,), np.float32)
    for l in np.unique(np.concatenate([l0.ravel(), l1.ravel()])):
        img = lv[l]; h, w = img.shape[:2]
        m0, m1 = l0 == l, l1 == l
        if m0.any(): out[m0] += bilinear(img, uv[m0][:, 0] * w, uv[m0][:, 1] * h) * (1 - f[m0])
        if m1.any(): out[m1] += bilinear(img, uv[m1][:, 0] * w, uv[m1][:, 1] * h) * f[m1]
    return out


def camera(t):
    """frame t -> (origin, forward, right, up)"""
    ang = math.radians(-24.0 + 0.05 * t); yaw = math.radians(12.0 + 0.03 * t)
    o = np.array([0.12 * t - 8.0, -90.0, 35.0])
    fwd = np.array([math.sin(yaw) * math.cos(ang), math.cos(yaw) * math.cos(ang), math.sin(ang)]); right = np.cross(fwd, [0, 0, 1]); right /= np.linalg.norm(right)
    return o, fwd, right, np.cross(right, fwd)


def rays(t, ss=1):
    o, f, r, u = camera(t); k = math.tan(math.radians(HFOV / 2))
    xs = ((np.arange(W * ss) + 0.5) / (W * ss) * 2 - 1) * k; ys = (1 - (np.arange(H * ss) + 0.5) / (H * ss) * 2) * k * H / W
    X, Y = np.meshgrid(xs, ys); return o, f[None, None] + X[..., None] * r + Y[..., None] * u


def plane_uv(t, size, rect, ss=1):
    """uv (0..1 of the whole texture) of the plane z = 0, x in [-L/2, L/2], y in [-B/2, B/2]; mask of pixels on it"""
    o, d = rays(t, ss); dz = np.where(np.abs(d[..., 2]) < 1e-9, -1e-9, d[..., 2]); s = -o[2] / dz; p = o + s[..., None] * d
    L, B = size; a, b = p[..., 0] / L + 0.5, p[..., 1] / B + 0.5; on = (s > 0) & (a >= 0) & (a <= 1) & (b >= 0) & (b <= 1)
    u0, v0, u1, v1 = rect; return np.stack([u0 + a * (u1 - u0), v0 + b * (v1 - v0)], -1), on


def sample(lv, uv, tex_wh, aniso):
    """the game's sampler: footprint from the uv differences to the next pixel right / down"""
    tw, th = tex_wh
    dx = np.zeros_like(uv); dy = np.zeros_like(uv); dx[:, :-1] = uv[:, 1:] - uv[:, :-1]; dx[:, -1] = dx[:, -2]; dy[:-1] = uv[1:] - uv[:-1]; dy[-1] = dy[-2]
    dx = dx * [tw, th]; dy = dy * [tw, th]; lx, ly = np.hypot(dx[..., 0], dx[..., 1]), np.hypot(dy[..., 0], dy[..., 1])
    if not aniso: return trilinear(lv, uv, np.log2(np.maximum(np.maximum(lx, ly), 1e-6)))
    major, minor = np.maximum(lx, ly), np.maximum(np.minimum(lx, ly), 1e-6); n = np.clip(np.ceil(major / minor), 1, aniso)
    lod = np.log2(np.maximum(major / n, 1e-6)); axis = np.where((lx >= ly)[..., None], dx, dy) / [tw, th]
    out = np.zeros(uv.shape[:-1] + (3,), np.float32)
    for k in range(int(aniso)):                                                  # probes spread over the long axis (only the first n count)
        use = k < n
        if not use.any(): break
        off = ((k + 0.5) / n - 0.5)[..., None] * axis
        out[use] += trilinear(lv, (uv + off)[use], lod[use])
    return out / n[..., None]


def luma(c): return c @ np.array([0.299, 0.587, 0.114], np.float32)


def run(files, rect, size, frames, aniso, outdir):
    lvs = {os.path.basename(f): levels_of(f) for f in files}
    tex_wh = lvs[next(iter(lvs))][0].shape[1::-1]; ref = next(iter(lvs.values()))[0]; ss = 6
    truth, mask = [], None
    for t in range(frames):
        uv, on = plane_uv(t, size, rect, ss)
        g = bilinear(ref, uv[..., 0] * tex_wh[0], uv[..., 1] * tex_wh[1]) * on[..., None]
        truth.append(g.reshape(H, ss, W, ss, 3).mean((1, 3))); m = on.reshape(H, ss, W, ss).all((1, 3)); mask = m if mask is None else mask & m
    res, clips = {}, {}
    for name, lv in lvs.items():
        fr = []
        for t in range(frames):
            uv, on = plane_uv(t, size, rect); fr.append(sample(lv, uv, tex_wh, aniso) * on[..., None])
        E = [luma(f - g)[mask] for f, g in zip(fr, truth)]
        res[name] = dict(levels=len(lv), flicker=round(float(np.mean([np.abs(E[i] - E[i - 1]).mean() for i in range(1, frames)])), 3),
                         error=round(float(np.mean([np.abs(e).mean() for e in E])), 3),
                         frame_change=round(float(np.mean([np.abs(luma(fr[i] - fr[i - 1])[mask]).mean() for i in range(1, frames)])), 3))
        clips[name] = fr
        imgs = [Image.fromarray(np.clip(f, 0, 255).astype(np.uint8)) for f in fr]
        imgs[0].save(os.path.join(outdir, '%s_a%d.gif' % (os.path.splitext(name)[0], aniso)), save_all=True, append_images=imgs[1:], duration=33, loop=0)
    truth_change = float(np.mean([np.abs(luma(truth[i] - truth[i - 1])[mask]).mean() for i in range(1, frames)]))
    rows = [np.concatenate([np.clip(clips[n][t], 0, 255) for t in (0, 1, 2)], 1) for n in clips] + [np.concatenate([np.clip(truth[t], 0, 255) for t in (0, 1, 2)], 1)]
    Image.fromarray(np.concatenate(rows, 0).astype(np.uint8)).save(os.path.join(outdir, 'strip_a%d.png' % aniso))
    return dict(aniso=aniso, frames=frames, truth_frame_change=round(truth_change, 3), files=res)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('dds', nargs='+'); ap.add_argument('--uv', type=float, nargs=4, required=True); ap.add_argument('--size', type=float, nargs=2, required=True)
    ap.add_argument('--out', required=True); ap.add_argument('--frames', type=int, default=48); ap.add_argument('--aniso', type=int, nargs='+', default=[0, 8])
    a = ap.parse_args(); os.makedirs(a.out, exist_ok=True); out = []
    for an in a.aniso:
        r = run(a.dds, a.uv, a.size, a.frames, an, a.out); out.append(r)
        for n, v in r['files'].items(): print('aniso %2d  %-40s levels %2d  flicker %6.2f  error %6.2f  frame change %6.2f (truth %.2f)' % (an, n, v['levels'], v['flicker'], v['error'], v['frame_change'], r['truth_frame_change']))
    json.dump(dict(uv=a.uv, size=a.size, runs=out), open(os.path.join(a.out, 'flicker.json'), 'w'), indent=1)


if __name__ == '__main__':
    main()
