#!/usr/bin/env python3
"""BSP texture enhancer (runs on the A40 host, GPU 2 only). Real-ESRGAN via spandrel.
No generative diffusion. See MOD/docs/proposals/TEXTURE_TOOL_A40_1219.md"""
import os, sys, time, math, argparse, json
os.environ.setdefault("CUDA_VISIBLE_DEVICES", "2")
assert os.environ["CUDA_VISIBLE_DEVICES"] == "2", "GPU 2 only (0,1 belong to the coding LLM)"
import numpy as np, cv2, torch
from PIL import Image
Image.MAX_IMAGE_PIXELS = None
cv2.setNumThreads(4)
torch.set_num_threads(4)

MODELS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "models")
MODEL_FILES = {"x4plus": "RealESRGAN_x4plus.pth", "x2plus": "RealESRGAN_x2plus.pth",
               "general": "realesr-general-x4v3.pth"}
EXTS = {".png", ".jpg", ".jpeg", ".tga", ".bmp", ".tif", ".tiff", ".dds"}
NORMAL_SUFFIX = ("_n", "_nm", "_nrm", "_normal", "_normals", "_norm", "_nor")

def is_normal(stem):
    s = stem.lower()
    return s.endswith(NORMAL_SUFFIX) or "normal" in s

_cache = {}
def load_model(name):
    if name not in _cache:
        from spandrel import ModelLoader
        m = ModelLoader().load_from_file(os.path.join(MODELS, MODEL_FILES[name]))
        m.cuda().eval().half()
        _cache[name] = m
    return _cache[name]

@torch.inference_mode()
def sr_rgb(rgb, model_name, tile=384, pad=24):
    """rgb uint8 HxWx3 -> uint8 (H*s)x(W*s)x3 using tiles."""
    m = load_model(model_name); s = m.scale
    h, w = rgb.shape[:2]
    out = np.zeros((h * s, w * s, 3), np.uint8)
    x = torch.from_numpy(np.ascontiguousarray(rgb).copy()).cuda().permute(2, 0, 1).unsqueeze(0).half() / 255.0
    for y0 in range(0, h, tile):
        for x0 in range(0, w, tile):
            y1, x1 = min(y0 + tile, h), min(x0 + tile, w)
            ya, xa = max(y0 - pad, 0), max(x0 - pad, 0)
            yb, xb = min(y1 + pad, h), min(x1 + pad, w)
            o = m(x[:, :, ya:yb, xa:xb]).clamp_(0, 1)
            o = o[:, :, (y0 - ya) * s:(y1 - ya) * s, (x0 - xa) * s:(x1 - xa) * s]
            out[y0 * s:y1 * s, x0 * s:x1 * s] = (o[0].permute(1, 2, 0).float() * 255 + 0.5).byte().cpu().numpy()
    return out

def bleed_fill(rgb, alpha):
    """Fill RGB under transparent pixels with nearby opaque colours so SR has no dark/white halos."""
    a = alpha.astype(np.float32) / 255.0
    f = rgb.astype(np.float32)
    num = f * a[..., None]; out = f.copy(); known = a > 0.5
    for k in (3, 9, 27, 81):
        bn = cv2.blur(num, (k, k)); bd = cv2.blur(a, (k, k))[..., None]
        est = bn / np.maximum(bd, 1e-4)
        fill = (~known)[..., None] & (bd > 1e-3)
        out = np.where(fill, est, out); known = known | fill[..., 0]
    return np.clip(out + 0.5, 0, 255).astype(np.uint8)

def pot_dim(v, mx):
    if v >= mx: return mx
    return int(min(mx, max(4, 2 ** round(math.log2(max(v, 1))))))

def target_size(w, h, mx):
    """Longer side -> mx if larger (aspect kept), then each side rounded to a power of two <= mx."""
    if max(w, h) > mx:
        k = mx / max(w, h); w2, h2 = w * k, h * k
    else: w2, h2 = w, h
    return pot_dim(w2, mx), pot_dim(h2, mx)

def resize(img, tw, th):
    h, w = img.shape[:2]
    if (w, h) == (tw, th): return img
    inter = cv2.INTER_AREA if (tw * th < w * h) else cv2.INTER_LANCZOS4
    return cv2.resize(img, (tw, th), interpolation=inter)

def renorm(rgb):
    v = rgb.astype(np.float32) / 255.0 * 2 - 1
    l = np.linalg.norm(v, axis=2, keepdims=True); l[l < 1e-6] = 1
    v = v / l
    return np.clip((v * 0.5 + 0.5) * 255 + 0.5, 0, 255).astype(np.uint8)

def read(path):
    im = Image.open(path)
    has_a = im.mode in ("RGBA", "LA", "PA") or "transparency" in im.info
    im = im.convert("RGBA" if has_a else "RGB")
    a = np.asarray(im)
    if has_a:
        alpha = a[..., 3]
        if alpha.min() > 250: return a[..., :3].copy(), None   # opaque alpha channel: drop (DXT1)
        return a[..., :3].copy(), alpha.copy()
    return a, None

def process(src, dst, args):
    t0 = time.time()
    rgb, alpha = read(src)
    h, w = rgb.shape[:2]
    stem = os.path.splitext(os.path.basename(src))[0]
    normal = is_normal(stem) and not args.treat_normal_as_color
    mode = args.mode
    if normal: kind = "normal-resize+renorm"
    elif mode == "downscale" or max(w, h) >= args.max: kind = "downscale"
    else: kind = "sr"
    sc = args.scale if kind == "sr" else 1
    tw, th = target_size(w * sc, h * sc, args.max)
    if kind == "normal-resize+renorm":
        out = resize(rgb, tw, th)
        if (tw, th) != (w, h): out = renorm(out)
        else: out = renorm(out) if args.renorm_always else out
    elif kind == "downscale":
        out = resize(rgb, tw, th)
    else:
        model = args.model or ("x4plus" if args.scale == 4 else "x2plus")
        if model == "general" and args.scale == 2: pass
        src_rgb = bleed_fill(rgb, alpha) if alpha is not None else rgb
        sr = sr_rgb(src_rgb, model)
        # if the model scale differs from requested (general is x4), reach requested scale via resize
        want = (w * args.scale, h * args.scale)
        if (sr.shape[1], sr.shape[0]) != want: sr = resize(sr, *want)
        out = resize(sr, tw, th)
    if alpha is not None:
        al = resize(alpha, tw, th) if alpha.shape[:2] != (th, tw) else alpha
        if al.shape[:2] != (th, tw): al = cv2.resize(al, (tw, th))
        out = np.dstack([out, al])
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    Image.fromarray(out).save(dst, optimize=False)
    if args.sync: torch.cuda.synchronize()
    dt = time.time() - t0
    return dict(file=os.path.relpath(src, args.in_dir), kind=kind, src=f"{w}x{h}", dst=f"{tw}x{th}",
                alpha=alpha is not None, seconds=round(dt, 2))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("in_dir"); ap.add_argument("out_dir")
    ap.add_argument("--scale", type=int, choices=(2, 4), default=2)
    ap.add_argument("--max", type=int, choices=(256, 512, 1024, 2048), default=1024)
    ap.add_argument("--mode", choices=("enhance", "downscale"), default="enhance")
    ap.add_argument("--model", choices=tuple(MODEL_FILES), default=None,
                    help="default: x2plus for --scale 2, x4plus for --scale 4; 'general' = mild/denoise-friendly")
    ap.add_argument("--treat-normal-as-color", action="store_true")
    ap.add_argument("--renorm-always", action="store_true")
    ap.add_argument("--sync", action="store_true", default=True)
    args = ap.parse_args()
    args.in_dir = os.path.abspath(args.in_dir); args.out_dir = os.path.abspath(args.out_dir)
    files = []
    for r, _, fs in os.walk(args.in_dir):
        for f in sorted(fs):
            if os.path.splitext(f)[1].lower() in EXTS: files.append(os.path.join(r, f))
    rows = []
    for f in files:
        rel = os.path.splitext(os.path.relpath(f, args.in_dir))[0] + ".png"
        try:
            r = process(f, os.path.join(args.out_dir, rel), args)
        except Exception as e:
            r = dict(file=os.path.relpath(f, args.in_dir), error=repr(e))
        print(json.dumps(r), flush=True); rows.append(r)
    with open(os.path.join(args.out_dir, "tex_enhance_report.json"), "w") as fh: json.dump(rows, fh, indent=1)
    print(f"done {len(rows)} files, {sum(1 for r in rows if 'error' in r)} errors")

if __name__ == "__main__":
    main()
