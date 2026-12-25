r"""sweep_classes.py VEHICLECLASSES.LUA [OUT] - every ship class of the game data as 'id|type|name|length m|model' (one line each), for sweep_fly.sh.
A later VehicleClass[id] of the same id replaces the earlier one, as in the game. Only the classes whose model lies in models/ships/."""
import re, sys
s = open(sys.argv[1], encoding='utf-8', errors='replace').read(); P = list(re.finditer(r'(?m)^VehicleClass\[(\d+)\]\s*=', s)); C = {}
for a, b in zip(P, P[1:] + [None]):
    t = s[a.end(): b.start() if b else len(s)]
    f = lambda k: re.search(r'(?m)^\t\["%s"\]\s*=\s*(.*)$' % k, t)
    m = re.search(r'\["Mesh"\]\s*=\s*(?:Platform\()?\s*"([^"]+)"', t)
    if not m or 'models/ships/' not in m[1].lower().replace('\\', '/'): continue
    n, ty, l = f('Name'), f('Type'), f('Length'); v = lambda x: x[1].split('--')[0].strip().rstrip(',').strip('"') if x else '?'
    C[int(a[1])] = '%s|%s|%s|%s|%s' % (a[1], v(ty), v(n).replace('|', '/'), v(l), m[1])
o = '\n'.join(C[k] for k in sorted(C)) + '\n'
open(sys.argv[2], 'w', encoding='utf-8').write(o) if len(sys.argv) > 2 else print(o); print(len(C), 'classes', file=sys.stderr)
