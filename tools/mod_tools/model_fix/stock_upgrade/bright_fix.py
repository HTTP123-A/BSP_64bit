"""Match the new body texture's game brightness to the stock body (x TARGET, owner: a little brighter is fine).
python bright_fix.py unit  -> rescales _work/<u>/<u>_diffuse.png in place (gamma space, game brightness is linear in it) and rewrites the DDS"""
import sys, subprocess, re, json, numpy as np
from PIL import Image
R = 'D:/BSP_work/models_1222/stock_upgrade/'; B = 'C:/BSP/Battlestation Pacifics/MOD/agents/sub/wave_2012/landing_cargo/bright_check/bright.py'
TARGET = 1.08
def body(path, tex):
    o = subprocess.run([sys.executable, '-B', B, path, STOCK, '--tex', R + 'overlay/models/textures'], capture_output=True, text=True).stdout
    v = [(int(m[2]), float(m[3])) for m in re.finditer(r'^\s+(\S+)\s+\S+\s+tris\s+(\d+).*?bright ([\d.]+)', o, re.M) if tex(m[1])]
    return sum(t * b for t, b in v) / sum(t for t, b in v)
u = sys.argv[1]; STOCK = 'C:/BSP/BSP_Source/out/game/models/vehicles/%s.mmod' % u
crew = lambda n: 'gyalogos' in n or 'tengeresz' in n
old = body('C:/BSP/BSP_Source/out/game/models/vehicles/%s.mmod' % u, lambda n: not crew(n))
new = body(R + 'overlay/models/vehicles/%s.mmod' % u, lambda n: n.startswith('SU_'))
f = TARGET * old / new; rep = dict(stock_body=old, new_body_before=new, factor=f)
if abs(f - 1) > 0.03:
    p = R + '_work/%s/%s_diffuse.png' % (u, u); a = np.asarray(Image.open(p).convert('RGB')).astype('f4') * f
    Image.fromarray(np.clip(a, 0, 255).round().astype('u1')).save(p)
    subprocess.run([sys.executable, '-B', R + 'tools/png2dds.py', p, R + 'overlay/models/textures/SU_%s.dds' % u], check=True)
    rep['new_body_after'] = body(R + 'overlay/models/vehicles/%s.mmod' % u, lambda n: n.startswith('SU_'))
rep['ratio_after'] = rep.get('new_body_after', new) / old
json.dump(rep, open(R + u + '/bright.json', 'w'), indent=1); print(u, rep)
