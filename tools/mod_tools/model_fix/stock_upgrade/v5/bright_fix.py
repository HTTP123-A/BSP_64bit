"""Match the new body texture's game brightness to the stock body (x TARGET, owner: a little brighter is fine).
python bright_fix.py unit  -> rescales _work/<u>/<u>_diffuse.png in place (gamma space, game brightness is linear in it) and rewrites the DDS"""
import sys as _s4, os as _o4; _s4.path.insert(0, _o4.path.dirname(_o4.path.abspath(__file__))) if '__file__' in dir() else None
from paths5 import R, WORK, OVL, TAG, T4, merged
import sys, os, subprocess, re, json, numpy as np
from PIL import Image
R = 'D:/BSP_work/vehtex/'; B = 'C:/BSP/Battlestation Pacifics/MOD/agents/sub/wave_2012/landing_cargo/bright_check/bright.py'
TARGET = 1.08
def body(path, tex):
    o = subprocess.run([sys.executable, '-B', B, path, STOCK, '--tex', OVL + 'models/textures'], capture_output=True, text=True).stdout
    v = [(int(m[2]), float(m[3])) for m in re.finditer(r'^\s+(\S+)\s+\S+\s+tris\s+(\d+).*?bright ([\d.]+)', o, re.M) if tex(m[1])]
    return sum(t * b for t, b in v) / sum(t for t, b in v)
def vis_body(path, dirs, flt):
    """v4, cfg-gated (merged cfg 'bright': {'ref': 'visible', 'target': t}): bright.py's game formula (texture^2.2, 24 Dirichlet samples per
    triangle, area weighted, display = mean^(1/2.2)) over the VISIBLE surface only, same rule for stock and new: triangles facing down
    (normal y < -0.5: hull bottoms) or whose texels are black (display mean < 6/255: the stock map paints its hidden faces black - Ka-Chi hull
    bottom, deck slab under the deck plate, track-box insides, hood underside = 34 % of its area) are left out. The full-area measure compares
    the stock's 34 % black area with the Tripo hull's dark-textured bottom (31 m2), which made the Ka-Chi reference ~13 % too dark."""
    import importlib.util; sp = importlib.util.spec_from_file_location('bright_mod', B); bm = importlib.util.module_from_spec(sp); sp.loader.exec_module(bm)
    mm = bm.mmodio; m = mm.Model(path); Bc = np.random.default_rng(1).dirichlet((1, 1, 1), 24); num = den = 0.0
    for ri, c in enumerate(m.resources):
        if c.name != 'Mesh': continue
        own = [i['name'].lower() for i in m.items if ri in i['res']]
        if own and any(w in own[0] for w in ('roncs', 'fizika', 'wreck')): continue
        st, idx, subs, lods, wm = mm.mesh_parts(c)
        if not lods: continue
        l = lods[0]
        for s in subs[l[2]:l[3] + 1]:
            if not s['tex'] or not flt(s['tex'][0][1]): continue
            f, a, raw, tr = mm.decode_stream(*st[s['stream']]); t = idx[s['i0']:s['i0'] + 3 * s['tc']].reshape(-1, 3).astype(int)
            T_, _ = bm.load(s['tex'][0][1], dirs)
            if T_ is None or not len(t): continue
            p = a['p'][t][:, :, :3]; cr = np.cross(p[:, 1] - p[:, 0], p[:, 2] - p[:, 0]); ar = np.linalg.norm(cr, axis=1) / 2; n = cr / np.maximum(2 * ar, 1e-12)[:, None]
            if 'n' in a: n *= np.where((n * a['n'][t][:, :, :3].mean(1)).sum(1) < 0, -1, 1)[:, None]
            C = bm.sample(T_, np.einsum('nj,tjk->tnk', Bc, a['u0'][t][:, :, :2]).reshape(-1, 2))[:, :3].reshape(len(t), 24, 3)
            disp = (C @ [.2126, .7152, .0722]).mean(1); lin = ((C ** 2.2) @ [.2126, .7152, .0722]).mean(1); k = (disp >= 6 / 255) & (n[:, 1] > -0.5)
            num += float((lin[k] * ar[k]).sum()); den += float(ar[k].sum())
    return (num / den) ** (1 / 2.2)
u = sys.argv[1]; STOCK = 'D:/BSP_work/vehtex/before/models/vehicles/%s.mmod' % u
crew = lambda n: 'gyalogos' in n or 'tengeresz' in n
old = body('D:/BSP_work/vehtex/before/models/vehicles/%s.mmod' % u, lambda n: not crew(n))
new = body(OVL + 'models/vehicles/%s.mmod' % u, lambda n: n.startswith('SU_'))
rep = dict(stock_body=old, new_body_before=new, steps=[])
KA = json.load(open(R + u + '/cfg.json')).get('v2', {}).get('keep_all_lods')
if KA: new = body(OVL + 'models/vehicles/%s.mmod' % u, lambda n: not crew(n)); rep['note'] = 'stock hull kept: whole non-crew body measured, only the SU running-gear texture is rescaled'; rep['new_body_before'] = new
flt = (lambda n: not crew(n)) if KA else (lambda n: n.startswith('SU_')); TG = 1.02 if KA else TARGET
BV = merged(json.load(open(R + u + '/cfg.json'))).get('bright', {})
if BV.get('ref') == 'visible' and not KA:      # v4 cfg-gated (Ka-Chi): visible-surface measure for both models, own target
    rep['full_area'] = dict(stock_body=old, new_body_before=new); TG = BV.get('target', TARGET)
    body_full = body
    body = lambda path, tex: vis_body(path, (OVL + 'models/textures',) if path.startswith(OVL) else (), tex)
    old = body(STOCK, lambda n: not crew(n)); new = body(OVL + 'models/vehicles/%s.mmod' % u, flt)
    rep.update(stock_body=old, new_body_before=new, ref='visible surface (cfg bright.ref), target %.3f' % TG)
p = WORK + '%s/%s_diffuse.png' % (u, u); orig = np.asarray(Image.open(p).convert('RGB')).astype('f4')
m = np.ones(orig.shape[:2], bool); m[1792:, 1280:1536] = False     # the whole atlas is scaled like the body; only the white/red decal keeps its paint
def apply(k):
    a = orig.copy(); a[m] *= k; Image.fromarray(np.clip(a, 0, 255).round().astype('u1')).save(p)
    subprocess.run([sys.executable, '-B', T4 + 'png2dds.py', p, OVL + 'models/textures/SU_%s.dds' % u], check=True, capture_output=True)
    return body(OVL + 'models/vehicles/%s.mmod' % u, flt) / old
lo_, hi_ = 0.3, 3.0; k = TG * old / new
PV = R + u + '/bright_v4.json'     # v5: start at the factor v4 ended with (same LOD0 + near-same texture: one step instead of up to eight)
if os.path.exists(PV) and json.load(open(PV)).get('steps'): k = json.load(open(PV))['steps'][-1][0]
for it in range(8):      # bisection on one global factor (measured brightness is monotonic in it)
    r_ = apply(k); rep['steps'].append([k, r_])
    if abs(r_ / TG - 1) <= 0.015: break
    if r_ < TG: lo_ = k
    else: hi_ = k
    k = (lo_ + hi_) / 2
rep['new_body_after'] = r_ * old     # apply() has just measured the written files
rep['ratio_after'] = rep.get('new_body_after', new) / old
if 'full_area' in rep: rep['full_area']['ratio_after'] = body_full(OVL + 'models/vehicles/%s.mmod' % u, flt) / rep['full_area']['stock_body']
json.dump(rep, open(R + u + '/bright_%s.json' % TAG, 'w'), indent=1); print(u, rep)
