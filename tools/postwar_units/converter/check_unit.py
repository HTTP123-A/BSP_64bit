"""python check_unit.py <unit> <mmod rel>  -> mmod/<unit>/checks.json + one summary line
(last column 23.12: lod_check.py = far LOD: PASS/FAIL, tris LOD0/LOD1/far, worst 6-view coverage, open edge length LOD0/far)"""
import sys, os, json, subprocess, struct, re, numpy as np, mmodio, paths
R = paths.OUT; SUB = os.environ.get('PW_SUB', 'mmod')   # PW_SUB=fixed: the installed copies (fix_models.py)
u, rel = sys.argv[1], sys.argv[2]; p = R + SUB + '/%s/%s' % (u, rel)
MT = paths.MMODTOOL
res = {}
r = subprocess.run([MT, 'check', p], capture_output=True, text=True); res['mmodtool_check'] = 'PASS' if 'without problems' in r.stdout and '1 without' in r.stdout else 'FAIL: ' + r.stdout[-300:]
r = subprocess.run(['python', '-B', paths.REPO + 'tools/build/mesh_streams_check.py', p], capture_output=True, text=True); res['streams_check'] = 'PASS' if 'PASS' in r.stdout else 'FAIL: ' + r.stdout[-300:]
r = subprocess.run(['python', '-B', paths.REPO + 'tools/mod/validate/game_validate.py', p], capture_output=True, text=True); res['game_validate'] = 'PASS' if 'RESULT 1/1 pass' in r.stdout else 'FAIL: ' + r.stdout[-300:]
m = mmodio.Model(p); mx, ns, tex, tris0 = 0, 0, set(), 0
for it in m.items:
    for rr in it['res']:
        c = m.resources[rr]
        if c.name.lower() not in ('mesh', 'matrixindexedmesh'): continue
        st, idx, subs, lods, wm = mmodio.mesh_parts(c); ns = max(ns, len(st))
        mx = max([mx] + [struct.unpack_from('<I', v.data, 0)[0] for v, _ in st])
        for k, s in enumerate(subs):
            tex |= {t for _, t in s['tex']}
            if not lods or lods[0][2] <= k <= lods[0][3]: tris0 += s['tc']
res.update(max_streams_per_mesh=ns, max_verts_per_stream=mx, lod0_tris=tris0, items=[d['name'] for d in m.items])
mine = sorted(t for t in tex if t.startswith('pw_')); res['own_textures'] = mine; missing = []
for t in sorted(tex):
    b = os.path.splitext(t)[0]
    if not any(os.path.exists(d + b + e) for d in (R + SUB + '/%s/models/textures/' % u, paths.GAME + 'models/textures/') for e in ('.dds', '.tga', '.DDS', '.TGA')): missing.append(t)
res['missing_textures'] = missing
for t in mine:
    d = open(R + SUB + '/%s/models/textures/%s' % (u, t), 'rb').read(128); res['dds'] = '%s %dx%d %s mips %d' % (t, *struct.unpack_from('<II', d, 12)[::-1], d[84:88].decode(), struct.unpack_from('<I', d, 28)[0])
res['size_mb'] = round(os.path.getsize(p) / 1e6, 2)
import lod_check   # 23.12 helper D: far LOD (phase 2) watertight vs LOD0, 6-view coverage >= 98 % / IoU >= 96 %, far tris <= LOD1
lc, _ = lod_check.check(p); res['lod_check'] = 'PASS' if lc['RESULT'] == 'PASS' else 'FAIL: ' + '; '.join(lc['fails'])[:300]
res['far_lod'] = {k: lc[k] for k in ('tris', 'open_length', 'open_edges', 'worst_coverage', 'worst_iou', 'views')}
ok = all(res[k] == 'PASS' for k in ('mmodtool_check', 'streams_check', 'game_validate', 'lod_check')) and ns <= 6 and mx <= 65535 and not missing
res['RESULT'] = 'PASS' if ok else 'FAIL'
json.dump(res, open(R + SUB + '/%s/checks.json' % u, 'w'), indent=1)
print('| %s | %s | %s | %s | %s | %d | %d | %d | %s | %s | %s %s cov %.3f open %s |' % (u, res['mmodtool_check'][:4], res['streams_check'][:4], res['game_validate'][:4], res['RESULT'], ns, mx, tris0, res.get('dds', ''), rel,
      res['lod_check'][:4], '/'.join(map(str, lc['tris'])), lc['worst_coverage'], '/'.join('%.1f' % x for x in lc['open_length'])))
