r"""tone_check.py (pw_polish 23.12, helper C) - fault kind: "unit texture far brighter/darker than the stock units of its nation/role".
For every converted unit (cfg\*.json) the used texels of its own colour map (pw_<unit>_c.dds, UV-rasterised from its MMOD LOD0) are compared
in LINEAR luminance (the shaders do pow(c, 2.2) before lighting) with the stock models of the same role (ships / planes / vehicles) and,
for ships, where the navy dir has >= 5 distinct stock texture sets, of the same navy (black_swan_v2 -> RN ships).
Stock model value = used-texel stats of its main colour maps (most LOD0 triangles, + any map with >= 40 % of that; destroyed/Blank/... skipped).
PASS if the unit's linear mean lies in the band [p5 / TOL, p95 * TOL] (widened to the 2nd darkest/brightest stock model) of every group it is checked against (TOL = 1.35, i.e. about
+-0.13 in sRGB at mid grey); else FAIL with the numbers.
  python -B tone_check.py                 all units (PW_OUT build if present, else the reference build D:/BSP_work/models_1222/mmod)
  python -B tone_check.py --unit black_swan_v2 [--dds other.dds] [--expect-fail]   one unit; --dds = planted texture -> CAUGHT if it fails
Stock stats are cached in <PW_OUT>/tone/stock_cache.json (delete it to re-measure)."""
import os, sys, json, glob, re, argparse
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import tone, mmodio, paths

GAME, OUT = paths.GAME, paths.OUT
REF = paths.PACK + 'mmod/'
CACHE = OUT + 'tone/stock_cache.json'
TOL = 1.35
NOT_UNITS = re.compile(r'aim\d|_ultra|_aam|r33_|p700|granat|kalibr|tomahawk|yj18|p1000|roncs|teszt', re.I)   # missiles / debris in models/planes etc. are not units
SKIP = re.compile(r'destroyed|^blank|^spec|^bump|glass|pilot|soldier|rotor|propeller|crew|flag|shadow|^pw_', re.I)
COLOR_SHADERS = ('ship', 'gun', 'airplane', 'tank', 'vehicle', 'simple', 'textured')


def find_tex(name):
    b = os.path.splitext(name)[0]
    for e in ('.dds', '.DDS', '.tga', '.TGA'):
        p = GAME + 'models/textures/' + b + e
        if os.path.exists(p): return p
    lo = b.lower()
    for f in os.listdir(GAME + 'models/textures/'):
        if os.path.splitext(f)[0].lower() == lo: return GAME + 'models/textures/' + f


def main_textures(mmod):
    """colour maps that cover most of the model's LOD0 surface (world-space triangle area): the top one + any with >= 25 % of its area."""
    m = mmodio.Model(mmod); area = {}
    for it in m.items:
        if any(k in it['name'].lower() for k in ('roncs', 'destroyed', 'dead', 'lod4', 'lod 4')): continue
        for r in it['res']:
            c = m.resources[r]
            if c.name.lower() not in ('mesh', 'matrixindexedmesh', 'skinedmesh'): continue
            try: st, idx, subs, lods, wm = mmodio.mesh_parts(c)
            except Exception: continue
            for k, s in enumerate(subs):
                if lods and not (lods[0][2] <= k <= lods[0][3]): continue
                if not s['tex'] or not s['shader'].lower().startswith(COLOR_SHADERS): continue
                t = s['tex'][0][1]
                if SKIP.search(t): continue
                T = idx[s['i0']:s['i0'] + 3 * s['tc']].astype(int).reshape(-1, 3)
                if not len(T): continue
                try: _, a, _, _ = mmodio.decode_stream(*st[s['stream']])
                except Exception: continue
                P = a['p'][:, :3] if c.name.lower() != 'mesh' else mmodio.xf(a['p'][:, :3], it['w'])[:, :3]
                A = 0.5 * np.linalg.norm(np.cross(P[T[:, 1]] - P[T[:, 0]], P[T[:, 2]] - P[T[:, 0]]), axis=1).sum()
                area[t.lower()] = area.get(t.lower(), 0) + float(A)
    if not area: return []
    top = max(area.values()); return sorted(t for t, v in area.items() if v >= 0.25 * top)


def model_stats(mmod, texs, paths=None):
    """used-texel stats over the union of the given colour maps of one model."""
    px = []
    for i, t in enumerate(texs):
        p = (paths or {}).get(t) or find_tex(t)
        if not p: continue
        try: rgb = tone.load_rgb(p)
        except MemoryError: raise
        except Exception as e: print('  cannot read', p, repr(e)); continue
        M = tone.used_mask(tone.uv_tris(mmod, t))
        if M.sum() < 500: continue
        px.append(rgb[M])
    if not px: return None
    allp = np.concatenate(px)[:, None, :]
    return tone.stats(allp)


GROUPS = {'rn_ships': 'ships/rn/*', 'ships': 'ships/*/*', 'planes': 'planes/*/*', 'vehicles': 'vehicles/*'}


def group_files(g):
    if g in GROUPS: pat = GROUPS[g]
    else: pat = g + '/*'          # e.g. ships/ussr
    fs = [f for f in glob.glob(GAME + 'models/' + pat) if f.lower().endswith('.mmod') and '/wreck/' not in f.replace('\\', '/')
          and not NOT_UNITS.search(os.path.basename(f))]
    return sorted(fs)


def group_stats(g, verbose=False):
    cache = {}
    if os.path.exists(CACHE): cache = json.load(open(CACHE))
    out, seen, dirty = [], set(), False
    for f in group_files(g):
        key = os.path.relpath(f, GAME).replace('\\', '/').lower()
        if key not in cache:
            for attempt in range(6):   # the PC's commit charge is shared with other jobs: a MemoryError is waited out, not cached
                try:
                    try: texs = main_textures(f)
                    except MemoryError: raise
                    except Exception as e: texs = []; print('  skip', key, e)
                    s = model_stats(f, texs) if texs else None
                    break
                except MemoryError:
                    import gc, time; gc.collect(); print('  low memory, retry', key, flush=True); time.sleep(30)
            else: raise MemoryError(key)
            cache[key] = dict(tex=texs, stats=s); dirty = True
            if verbose: print('  measured', key, texs, s and round(s['lin_mean'], 4), 'rss %.0f MB' % rss(), flush=True)
            import gc; gc.collect()
            if len(cache) % 10 == 0: save_cache(cache)
        e = cache[key]
        if not e['stats'] or tuple(e['tex']) in seen: continue   # same texture set (e.g. *_enemy copies) counted once
        seen.add(tuple(e['tex'])); out.append(dict(e['stats'], model=key, tex=e['tex']))
    if dirty: save_cache(cache)
    return out


def save_cache(cache):
    os.makedirs(os.path.dirname(CACHE), exist_ok=True); json.dump(cache, open(CACHE + '.tmp', 'w'), indent=0); os.replace(CACHE + '.tmp', CACHE)


def rss():
    try:
        import psutil; return psutil.Process().memory_info().rss / 2**20
    except Exception: return -1


def band(g):
    """band of the stock per-model linear means: [p5 / TOL, p95 * TOL], widened to the 2nd-darkest / 2nd-brightest stock model
    (a scheme that at least two stock units have - glossy sea blue, natural metal - is not a fault)."""
    v = np.sort([r['lin_mean'] for r in group_stats(g)]); k = 1 if len(v) >= 2 else 0
    p5, p95 = float(np.percentile(v, 5)), float(np.percentile(v, 95))
    return dict(group=g, n=len(v), p5=p5, p50=float(np.median(v)), p95=p95, lo=min(p5 / TOL, float(v[k])), hi=max(p95 * TOL, float(v[-1 - k])),
                min=float(v[0]), max=float(v[-1]))


def unit_info(cfgp):
    c = json.load(open(cfgp)); u = c['unit']; rel = c['out']             # models/ships/rn/black_swan_v2.mmod
    parts = rel.replace('\\', '/').split('/'); role = parts[1]; nation = parts[2] if len(parts) > 3 else None
    tex = c.get('tex', 'pw_%s_c.dds' % u)
    base = OUT + 'mmod/%s/' % u
    if not os.path.exists(base + rel): base = REF + '%s/' % u
    return dict(unit=u, rel=rel, role=role, nation=nation, tex=tex, mmod=base + rel, dds=base + 'models/textures/' + tex, private=u in paths.PRIVATE)


def groups_for(info):
    """role group; + nation group for ships (navy dirs are real nations; planes/japan etc. are game sides) when it has >= 5 distinct stock texture sets."""
    gs = [info['role']]
    if info['role'] == 'ships' and info['nation'] == 'rn': gs.append('rn_ships')
    elif info['role'] == 'ships' and info['nation'] and len(group_stats('%s/%s' % (info['role'], info['nation']))) >= 5:
        gs.append('%s/%s' % (info['role'], info['nation']))
    return gs


def check(info, dds=None):
    d = dds or info['dds']
    s = model_stats(info['mmod'], [info['tex']], {info['tex'].lower(): d, info['tex']: d})
    if s is None: return 'FAIL', 'no used texels / texture %s' % d, None
    res, why = 'PASS', []
    for g in groups_for(info):
        b = band(g); ok = b['lo'] <= s['lin_mean'] <= b['hi']
        r = s['lin_mean'] / b['p50']
        why.append('%s: lin_mean %.4f (sRGB %.3f) vs stock %s n=%d p5/p50/p95 %.4f/%.4f/%.4f band [%.4f, %.4f] -> x%.2f of median %s'
                   % (info['unit'], s['lin_mean'], s['srgb_mean'], g, b['n'], b['p5'], b['p50'], b['p95'], b['lo'], b['hi'], r, 'ok' if ok else 'OUT'))
        if not ok: res = 'FAIL'
    return res, '; '.join(why), s


def main():
    p = argparse.ArgumentParser(); p.add_argument('--unit'); p.add_argument('--dds'); p.add_argument('--expect-fail', action='store_true')
    p.add_argument('--warm', action='store_true', help='measure all stock groups (fills the cache)'); o = p.parse_args()
    if o.warm:
        for g in ('ships', 'planes', 'vehicles'): print(g, len(group_stats(g, True)))
        return
    cfgs = [paths.cfg(u) for u in sorted(paths.units()) if not o.unit or u == o.unit]
    rows = []; bad = 0
    for c in cfgs:
        info = unit_info(c)
        if not os.path.exists(info['mmod']): print('SKIP %s (no build at %s)' % (info['unit'], info['mmod'])); continue
        r, why, s = check(info, o.dds)
        if o.expect_fail:
            line = '%s %s plant %s: %s' % ('CAUGHT' if r == 'FAIL' else 'MISSED', info['unit'], o.dds or info['dds'], why)
            bad += r != 'FAIL'
        else:
            line = '%s %s [%s]: %s' % (r, info['unit'], info['dds'], why); bad += r != 'PASS'
        print(line); rows.append(dict(unit=info['unit'], result=r, dds=o.dds or info['dds'], detail=why, stats=s))
    os.makedirs(OUT + 'tone', exist_ok=True)
    json.dump(rows, open(OUT + 'tone/tone_check%s.json' % ('_' + o.unit if o.unit else ''), 'w'), indent=1)
    print('RESULT', 'PASS' if not bad else 'FAIL (%d)' % bad)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
