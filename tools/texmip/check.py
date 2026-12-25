r"""check.py - texture mips + coplanar faces of a data overlay (B20.11b shimmer). Run on a release stage or any overlay folder.
  python -B check.py OVERLAY [--game GAME] [--plant] [--json OUT] [--no-models]
T1 complete mips: every model texture of the overlay (models\**.dds) and every texture an overlay MMOD names (found in the overlay, else in the
   game) has every level down to 1x1 (the game's loader never makes missing levels: the exe asks D3DX for the file's own level count, and our
   d3dx makes none for DXT). Pictures under 16 px and interface\ (drawn 1:1) are left out. A texture of the game named by an overlay MMOD
   that lacks mips fails too, unless the overlay replaces it.
T2 sane mips: every stored level down to 8 px against a linear-light box reduction of level 0:
   drift = mean |level - reference| (8-bit, RGB, both box-halved once more) <= 14 on levels of 32 px and more (below, DXT blocks dominate)  (a level made from another picture / a broken encoder)
   alias (levels of 32 px and more) = high-frequency energy (|L - 3x3 box blur of L|, luma) of the level / of the reference <= 2.2  (point-sampled or unfiltered
           levels keep every second texel: thin planks and rails come out at full contrast and crawl)
M1 coplanar faces inside an item (the hull agent's tools/mod/validate/hull_skin_check.py, branch wf 367c2eabe, found in this tree, in
   env BSP_HULLCHECK or in C:\BSP\w\wf): coplanar_m2 of LOD 0 summed per model <= 2 m2 (its WARN level; it FAILs at 30).
M2 (INFO only) coplanar faces ACROSS items (coplanar.py: a deck / detail item lying on the hull item; hull_skin_check looks inside one item
   only). Only a lead: a model's intact / damaged / wreck items and some LOD items are never drawn together, coplanar.py cannot tell them all.
   M1 / M2: a model listed in coplanar_open.tsv (model, m2 of M1 + M2) with an area at least as large is reported (OPEN), not failed: open
   items of other work (the hull agent's Kilmuir / Kirov / Typhoon ...); a model whose area grows fails.
--plant: a level-0-only DDS, a point-sampled chain, a chain with a foreign level, a hull copy 1 mm above itself - each must be caught."""
import argparse, glob, io, json, os, struct, sys, tempfile
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import dds, coplanar

GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
DRIFT, ALIAS, AREA, MIN_PX, AREA_ITEM = 14.0, 2.2, 0.10, 16, 2.0


def hull_check():
    """hull_skin_check module of the hull agent, or None"""
    import importlib.util
    for d in [os.environ.get('BSP_HULLCHECK'), os.path.join(os.path.dirname(os.path.dirname(HERE)), 'tools', 'mod', 'validate'), r'C:\BSP\w\wf\tools\mod\validate']:
        p = os.path.join(d, 'hull_skin_check.py') if d else None
        if p and os.path.isfile(p):
            sys.path.insert(0, d); spec = importlib.util.spec_from_file_location('hull_skin_check', p); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m); return m
    return None
OPEN = os.path.join(HERE, 'coplanar_open.tsv')


def _lin(rgb): return (np.asarray(rgb, np.float32) / 255) ** 2.2
def _srgb(lin): return np.clip(lin, 0, 1) ** (1 / 2.2) * 255
def _luma(x): return x @ np.array([0.299, 0.587, 0.114], np.float32)


def _box(lin, w, h):
    H, W = lin.shape[:2]
    if H % h == 0 and W % w == 0: return lin.reshape(h, H // h, w, W // w, -1).mean((1, 3))
    return np.stack([np.asarray(Image.fromarray(np.ascontiguousarray(lin[..., c]), 'F').resize((w, h), Image.BOX)) for c in range(lin.shape[2])], -1)


def _hf(l):
    p = np.pad(l, 1, mode='wrap'); b = sum(p[1 + dy:p.shape[0] - 1 + dy, 1 + dx:p.shape[1] - 1 + dx] for dy in (-1, 0, 1) for dx in (-1, 0, 1)) / 9
    return float(np.abs(l - b).mean())


def mip_report(d):
    """[(level, drift, alias)] of the stored levels 1.. (down to 8 px)"""
    l0 = d.decode(0)[..., :3]; lin0 = _lin(l0); out = []; bump = dds.is_normal_map(l0)
    for l in range(1, len(d.levels)):
        w, h = d.size(l)
        if min(w, h) < 8: break
        lv = d.decode(l)[..., :3].astype(np.float32); ref = _srgb(_box(lin0, w, h))
        if bump:                                                             # directions: against the mean direction, no light curve
            m = _box(l0.astype(np.float32) / 127.5 - 1, w, h); ref = (m / np.maximum(np.sqrt((m ** 2).sum(-1, keepdims=True)), 1e-6) + 1) * 127.5; hr = _hf(_luma(ref))
            out.append((l, round(float(np.abs(_box(lv, max(1, w // 2), max(1, h // 2)) - _box(ref, max(1, w // 2), max(1, h // 2))).mean()), 2), round(_hf(_luma(lv)) / hr, 3) if hr > 0.25 else 1.0)); continue
        hw, hh = max(1, w // 2), max(1, h // 2)                             # drift one step lower: filters differ only near Nyquist (box vs Lanczos)
        drift = float(np.abs(_srgb(_box(_lin(lv), hw, hh)) - _srgb(_box(_box(lin0, w, h), hw, hh))).mean()); hr = _hf(_luma(ref))
        out.append((l, round(drift, 2), round(_hf(_luma(lv)) / hr, 3) if hr > 0.25 else 1.0))
    return out


def tex_faults(path, data=None, content=True):
    """list of fault strings of one DDS"""
    data = data if data is not None else open(path, 'rb').read()
    try: d = dds.Dds(data)
    except ValueError: return []                                           # a PNG / JPG inside a .dds (menus): not ours to judge
    if d.kind != 'tex' or max(d.w, d.h) < MIN_PX or not (d.levels): return []
    f = []
    if len(d.levels) < d.full: f.append('T1 %s %dx%d %s: %d of %d mip levels' % (path, d.w, d.h, d.fmt, len(d.levels), d.full))
    elif content:
        for l, drift, alias in mip_report(d):
            if drift > DRIFT and min(d.size(l)) >= 32: f.append('T2 %s level %d: drift %.1f > %.0f (not a reduction of level 0)' % (path, l, drift, DRIFT)); break
            if alias > ALIAS and min(d.size(l)) >= 32: f.append('T2 %s level %d: alias %.2f > %.1f (unfiltered / point-sampled level)' % (path, l, alias, ALIAS)); break
    return f


_LS = {}


def _ls(d):
    if d not in _LS: _LS[d] = {x.lower(): x for x in os.listdir(d)} if os.path.isdir(d) else {}
    return _LS[d]


def find_file(rel, roots):
    """a file of the first root that has it, case-insensitive (listings cached: models\\textures has 20,000 files)"""
    for root in roots:
        cur = root
        for part in rel.replace('\\', '/').split('/'):
            hit = _ls(cur).get(part.lower())
            if not hit: cur = None; break
            cur = os.path.join(cur, hit)
        if cur: return cur
    return None


def mmod_textures(path):
    import mmodio
    m = mmodio.Model(path); names = set()
    for c in m.resources:
        if c.name.lower() in ('mesh', 'matrixindexedmesh', 'skinedmesh'):
            for s in mmodio.mesh_parts(c)[2]:
                for _, n in s['tex']: names.add(n)
    return names


def load_open():
    o = {}
    if os.path.exists(OPEN):
        for line in open(OPEN, encoding='utf-8'):
            if line.strip() and not line.startswith('#') and not line.startswith('model\t'):
                k, a = line.rstrip('\n').split('\t')[:2]; o[k.lower()] = float(a)
    return o


def run(ov, game, models=True, out=None):
    faults, info, rep = [], [], dict(textures={}, models={})
    texs = {os.path.normcase(p): p for p in glob.glob(os.path.join(ov, 'models', '**', '*.dds'), recursive=True)}
    mm = sorted(glob.glob(os.path.join(ov, 'models', '**', '*.mmod'), recursive=True))
    named = {}
    for p in mm:
        try: ns = mmod_textures(p)
        except Exception as e: faults.append('M0 %s: cannot read (%s)' % (p, e)); continue
        for n in ns:
            q = find_file('models/textures/' + n, [ov, game]) or find_file('models/textures/' + os.path.splitext(n)[0] + '.dds', [ov, game])
            if q and q.lower().endswith('.dds'): named.setdefault(os.path.normcase(q), (q, p))
    for k, p in sorted(texs.items()): f = tex_faults(p); faults += f; rep['textures'][p] = f
    for k, (q, by) in sorted(named.items()):
        if k in texs: continue
        f = tex_faults(q, content=False); faults += [x + ' (game texture named by %s)' % os.path.basename(by) for x in f]; rep['textures'][q] = f
    for p in glob.glob(os.path.join(ov, 'interface', '**', '*.dds'), recursive=True):
        try:
            d = dds.Dds(open(p, 'rb').read())
            if d.kind == 'tex' and len(d.levels) < d.full: info.append('INFO interface %s: %d of %d levels (UI, drawn 1:1: allowed)' % (os.path.relpath(p, ov), len(d.levels), d.full))
        except ValueError: pass
    if models:
        op = load_open(); hc = hull_check()
        if hc is None: info.append('INFO M1 hull_skin_check.py not found (branch wf): only M2')
        for p in mm:
            rel = os.path.relpath(p, ov).replace('\\', '/')
            item = 0.0
            if hc is not None:
                try: item = round(sum(r['coplanar_m2'] for r in hc.check_model(p)[1] if r['lod'] == 0), 2)
                except Exception as e: info.append('INFO M1 %s: hull_skin_check failed (%s)' % (rel, str(e)[:80]))
            t, o = coplanar.triangles(p); hits, dup = coplanar.find(t, o); area = round(sum(h['area'] for h in hits), 3)
            rep['models'][rel] = dict(item_m2=item, cross_m2=area, cross_pairs=len(hits), dup=dup, groups=coplanar.summary(hits)[:8])
            if area > AREA: info.append('INFO M2 %s: across items %.3f m2 in %d pairs (damage-state / LOD items of one model are drawn apart: a lead, not a fault)' % (rel, area, len(hits)))
            if item > AREA_ITEM:
                tot = item
                if rel.lower() in op and tot <= op[rel.lower()] + 1e-3: info.append('OPEN M1/M2 %s: inside items %.2f m2, across items %.3f m2 (coplanar_open.tsv %.2f)' % (rel, item, area, op[rel.lower()]))
                else: faults.append('M1 %s: coplanar overlap inside items %.2f m2 (> %.0f; across items %.3f m2)' % (rel, item, AREA_ITEM, area))
    if out: json.dump(dict(faults=faults, info=info, report=rep), open(out, 'w'), indent=1)
    return faults, info


def plants():
    """each plant must give a fault"""
    rng = np.random.default_rng(7); y, x = np.mgrid[0:256, 0:256]
    img = np.dstack([((x // 2 + y // 2) % 2 * 200 + 30).astype(np.uint8)] * 3 + [np.full((256, 256), 255, np.uint8)])   # 2-texel planks: the case of the deck
    img[..., 1] = (img[..., 1] * 0.8 + rng.integers(0, 40, (256, 256))).astype(np.uint8)
    good = dds.write(dds.Dds(_hdr(256, 256)), dds.make_chain(img))
    base = dds.Dds(good); ok = []
    one = dds.write(base, [img]); ok.append(('level0_only', bool(tex_faults('plant_level0.dds', one))))
    pts = [img[::2 ** l, ::2 ** l] for l in range(9)]; ok.append(('point_sampled', bool(tex_faults('plant_point.dds', dds.write(base, pts)))))
    ch = dds.make_chain(img); ch[2] = 255 - ch[2]; ok.append(('foreign_level', bool(tex_faults('plant_foreign.dds', dds.write(base, ch)))))
    ok.append(('good_chain_passes', not tex_faults('plant_good.dds', good)))
    t = np.array([[[0, 0, 0], [10, 0, 0], [10, 0, 10]], [[0, 0, 0], [10, 0, 10], [0, 0, 10]]], float); t2 = t + [0, 0.001, 0]
    hits, _ = coplanar.find(np.concatenate([t, t2]), [('hull', 0, 'a')] * 2 + [('deck', 0, 'b')] * 2)
    ok.append(('hull_copy_1mm', sum(h['area'] for h in hits) > AREA))
    return ok


def _hdr(w, h):
    b = bytearray(128); b[:4] = b'DDS '; struct.pack_into('<7I', b, 4, 124, 0x1007, h, w, 0, 0, 1); struct.pack_into('<2I4s', b, 76, 32, 4, b'DXT1')
    struct.pack_into('<I', b, 108, 0x1000); return bytes(b) + b'\0' * (w * h // 2)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('overlay', nargs='?'); ap.add_argument('--game', default=GAME); ap.add_argument('--plant', action='store_true')
    ap.add_argument('--json'); ap.add_argument('--no-models', action='store_true')
    a = ap.parse_args(); rc = 0
    if a.plant:
        r = plants(); miss = [n for n, k in r if not k]
        print('texmip plants: %d of %d caught%s' % (len(r) - len(miss), len(r), (' MISSED ' + ', '.join(miss)) if miss else '')); rc |= bool(miss)
    if a.overlay:
        f, i = run(a.overlay, a.game, not a.no_models, a.json)
        for x in i: print(x)
        for x in f: print('FAIL', x)
        print('texmip check %s: %s (%d faults, %d notes)' % (a.overlay, 'FAIL' if f else 'PASS', len(f), len(i))); rc |= bool(f)
    return rc


if __name__ == '__main__':
    sys.exit(main())
