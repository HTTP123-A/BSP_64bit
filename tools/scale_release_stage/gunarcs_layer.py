"""gunarcs_layer.py - layer "gunarcs": no gun fires through its own ship (owner 25.12, the Perry's 76 mm). STAGED only: no install.
The game never asks whether the shooter's own hull is in the line of fire; only Platforms[p].Windows keeps a gun off it. This layer writes the windows
of every gun whose old ones let it hit its own ship (or stop its turret on the way, rule 3), from the measured ship (tools/mod/validate/gun_arcs.py survey --step 0.5 on the data BEFORE this layer).
  python -B gunarcs_layer.py repair TABLES.json OUT.json       (TABLES = gun_arcs.py tables; the survey is made with --tables OUT.json)
  python -B gunarcs_layer.py ARCS.json OUT --tables OUT.json [--changes TSV] [--jobs N]     OUT gets scripts/datatables/autoload/zz_zz_gun_arcs.lua (loads after every file that writes VehicleClass)
Rules
  1. The arc is cut in cells of 5 degrees (and at the old edges); a cell takes what blocks at any
     measured bearing in it and up to 0.7 degrees beside it (the game lets a gun fire half a degree outside), plus MARGIN.
  2. A cell never allows more than the old window did. It may: keep it; start higher (over the obstacle); stop lower (under an overhang: at 20 or
     from 45 degrees up, the game turns every highest pitch between 20 and 45 into 45); or be Nofire = the turret may turn through but not fire (the game's own way, 548 old uses).
  3. No stairs: on its way the turret obeys only the FIRST sector that does not fit (sectors.h turnToMake), so two raised (or lowered) sectors of different
     height next to each other stop it for good. Such neighbours get one height, or a Nofire cell between them; only towards the end of an arc they may go on
     narrowing.
  4. The pitch it goes for is that of the first sector ahead that does not fit, however far: no least pitch of an arc may lie above a highest one of it.
  The old windows keep to 3 and 4 in each of the 4830 guns (gun_arcs.py plays the turning, `traps`; with the long way round as corrected in own/weapons/sectors.h).
  Among all choices the one that keeps most elevations is taken; those a gun needs most (flat fire of artillery) weigh more."""
import argparse, json, math, os, sys
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'mod', 'validate'))
import numpy as np
import gun_arcs as G

NEW = 'scripts/datatables/autoload/zz_zz_gun_arcs.lua'
# side guns and throwers whose windows looked over their own ship to the other side (+ is to port): 1955 / 1957 / 1958 from tools/postwar_units/units.py
# (corrected there 25.12), 357 from the mod base; gun_arcs.py check finds them
MIRRORED = {357: (26, 28, 40), 1955: (4, 5, 21, 22, 23, 24), 1957: (4, 5, 21, 22, 23, 24), 1958: (4, 5, 21, 22, 23, 24)}
MARGIN, LOWTOP, LEAST = 1.0, 20.0, 5.0               # degrees above what blocks; the highest pitch the game leaves as it is; narrowest range worth a sector


def weight(fn):
    fn = fn.upper(); flat = 4.0 if fn.endswith('ARTILLERY') else 2.0 if 'ARTILLERY' in fn else 1.3
    return lambda a, b: max(0.0, b - a) + (flat - 1) * max(0.0, min(b, 15) - max(a, -5))


def cells_of(g, S):
    """[(yaw0, yaw1, old pitch0, old pitch1, may turn, may fire, blocked ranges)] around the ring"""
    got = [(y['yaw'] + k, y['blocked']) for y in g['yaws'] if y.get('blocked') for k in (-360, 0, 360)]
    out = []
    for q in S:
        if q[1] - q[0] < 0.1: continue                                                # a window that ends at the seam leaves a sector without width
        cuts = [q[0]] + [c for c in [k * 5 + 2.5 for k in range(-36, 36)] if q[0] + 1.5 < c < q[1] - 1.5] + [q[1]]
        for a, b in zip(cuts, cuts[1:]):
            out.append((a, b, *q[2:], G.merge([list(x) for y, B in got if a - .7 <= y <= b + .7 for x in B]) if q[5] else []))
    return out


def up(v): return float(np.ceil(v * 2) / 2 if v <= 10 else np.ceil(v / 2.5) * 2.5)
def down(v): return float(np.floor(v / 2.5) * 2.5)


def options(c, lows, caps, w, base, top):
    """(states n x 3 [least pitch, highest pitch, 1 = Nofire], values) of a cell"""
    a, b, lo, hi, turn, fire, bl = c; st, val = [(base, top, 1.0)], [-1.0]
    if fire:
        bad = [(q[0] - MARGIN + .01, q[1] + MARGIN - .01) for q in bl if min(q[1], hi) - max(q[0], lo) > 0.25]
        for v in {x for x in lows if x >= lo} | {lo}:
            for t in {x for x in caps if x <= hi} | {hi}:
                if t - v >= min(LEAST, hi - lo) and not any(min(q1, t) > max(q0, v) for q0, q1 in bad): st.append((v, t, 0.0)); val.append(w(v, t) * (b - a))
    return np.array(st), np.array(val)


def solve(cells, w):
    """states of the cells of one gun (None = outside the arc): the best path through the cells in which no turret can be caught (rule 3)"""
    n = len(cells); turn = [i for i in range(n) if cells[i][4]]; base, top = min(cells[i][2] for i in turn), max(cells[i][3] for i in turn)
    lows = {up(q[1] + MARGIN) for c in cells for q in c[6]} | {cells[i][2] for i in turn}
    caps = {down(q[0] - MARGIN) for c in cells for q in c[6]} | {LOWTOP}; caps = {x for x in caps if x >= 45 or x <= LOWTOP}
    opt = {i: options(cells[i], lows, caps, w, base, top) for i in turn}
    def step(A, B):
        """(compatible, B inside A, A inside B) for every pair of states"""
        s, t = A[:, None], B[None]; nf = (s[..., 2] + t[..., 2]) > 0
        lap = (s[..., 0] <= t[..., 1] - 1) & (t[..., 0] <= s[..., 1] - 1)
        low = (abs(s[..., 0] - t[..., 0]) < .1) | (s[..., 0] <= base + .4) | (t[..., 0] <= base + .4)
        cap = (abs(s[..., 1] - t[..., 1]) < .1) | (s[..., 1] >= top - .4) | (t[..., 1] >= top - .4)
        sn, tn = s[..., 2] > 0, t[..., 2] > 0                                       # towards an end of the arc Nofire only as its last cells
        return nf | (lap & low & cap), tn | (~sn & lap & (t[..., 0] >= s[..., 0]) & (t[..., 1] <= s[..., 1])), sn | (~tn & lap & (t[..., 0] <= s[..., 0]) & (t[..., 1] >= s[..., 1]))
    def pick(k, H):
        """the states of a cell that keep to rule 4"""
        S, V = opt[k]; ok = (S[:, 2] > 0) | ((S[:, 0] <= H) & (S[:, 1] >= H)); return S[ok], V[ok]
    def best(order, opt, first=None):
        """modes: 0 widening from the start of an arc, 1 middle, 2 narrowing to its end; first = fixed state of a full ring (only mode 1, closed)"""
        S, V = opt[order[0]]; bad = -1e9; back = []
        val = np.stack([V, V, V], 1) if first is None else np.full((len(V), 3), bad)
        if first is not None: val[first, 1] = V[first]
        for k in order[1:]:
            T, U = opt[k]; ok, inner, outer = step(S, T); change = np.where((abs(S[:, None] - T[None]) > .01).any(2), 0.5 * 5, 0.0); new = []; bk = []
            for m, ways in enumerate((((0, outer),), ((0, ok), (1, ok)), ((1, ok), (2, inner), (0, ok)))):
                if first is not None and m != 1: new.append(np.full(len(U), bad)); bk.append(np.zeros((len(U), 2), int)); continue
                M = np.stack([np.where(o, val[:, f, None] - change, bad) for f, o in ways]); flat = M.reshape(-1, len(U)); j = flat.argmax(0)
                new.append(flat[j, np.arange(len(U))] + U); bk.append(np.stack([j % len(S), np.array([f for f, _ in ways])[j // len(S)]], 1))
            val = np.stack(new, 1); back.append(bk); S = T
        if first is not None: val[~step(S, opt[order[0]][0][first:first + 1])[0][:, 0]] = bad
        i, m = np.unravel_index(val.argmax(), val.shape); v = val[i, m]; path = [i]
        for bk in back[::-1]: i, m = bk[m][i]; path.append(i)
        return v, {k: tuple(opt[k][0][i]) for k, i in zip(order, path[::-1])}
    levels = sorted({x for x in lows if x > base + .4} | {x for x in caps if x < top - .4} | {top})
    def search(order):
        res = []
        for H in levels:
            use = {k: pick(k, H) for k in order}
            if len(turn) < n: res.append(best(order, use)); continue
            clear = [(i, j) for i in order for j, s in enumerate(use[i][0]) if not s[2] and s[0] <= base + .1 and s[1] >= top - .1]
            if clear: tries = clear[:1]                                             # a full ring: start where nothing is in the way, else at the worst cell
            else: i = min(order, key=lambda i: use[i][1].max()); tries = [(i, j) for j in np.argsort(-use[i][1])[:6]] + [(i, 0)]
            res += [best([(i + k) % n for k in range(n)], use, j) for i, j in tries]
        return max(res, key=lambda t: t[0])[1]
    if len(turn) == n: got = search(list(range(n)))
    else:
        got = {}; first = next(i for i in range(n) if not cells[i][4]); arc = []
        for i in [(first + k) % n for k in range(n + 1)]:
            if cells[i][4]: arc.append(i)
            elif arc: got.update(search(arc)); arc = []
    return [got.get(i) for i in range(n)]


def windows_of(cells, states):
    fire = [c for c in cells if c[4]]; lo, hi = min(c[2] for c in fire), max(c[3] for c in fire); out = []
    for c, s in zip(cells, states):
        if s is None: continue
        q = [round(c[0], 2), round(c[1], 2), round(lo, 1), round(hi, 1), True] if s[2] else [round(c[0], 2), round(c[1], 2), round(float(s[0]), 1), round(float(s[1]), 1), False]
        if out and abs(out[-1][1] - q[0]) < .01 and out[-1][2:] == q[2:]: out[-1][1] = q[1]
        else: out.append(q)
    return out


def kept(S, cells, w):
    t = 0.0
    for c in cells:
        t += sum(w(*r) * (c[1] - c[0]) for r in G.fires(S, (c[0] + c[1]) / 2))
    return t


def fix(g):
    """(new windows, share of the weighted elevations lost, bearings (5 degrees) that may no longer fire) of a gun, None = nothing to change"""
    if g.get('missile') or not (g['traps'] or any(y['bad'] for y in g['yaws'])): return None
    S = G.ring(g['windows']); w = weight(g['fn']); cells = cells_of(g, S); st = solve(cells, w); new = windows_of(cells, st); N = G.ring(new)
    old = kept(S, cells, w); lost = sum(bool(c[5] and s[2]) for c, s in zip(cells, st))
    return new, 1 - kept(N, cells, w) / old if old else 0, lost, sum(c[5] for c in cells)


HEAD = '''-- generated by tools/scale_release_stage/gunarcs_layer.py (25.12): no gun fires through its own ship. Measured on the ship's model; the game itself
-- does not ask for the shooter's own hull. This file must run after every other file that writes VehicleClass.
-- M(class, platform, side 1 = port, -1 = starboard): its windows and its rest angle looked to the other side of the ship; one that looks to its own side
-- already (data made again with the corrected tools/postwar_units/units.py) stays as it is
-- W(class, platform, {from, to, least pitch, highest pitch [, 1 = may turn but not fire]} ..) in degrees, + = to port as in the other windows
local r = math.pi / 180
local function W(c, p, ...)
	local v = VehicleClass[c] and VehicleClass[c].Platforms and VehicleClass[c].Platforms[p]
	if not v then return end
	local n = {}
	for i, q in ipairs(arg or {...}) do
		n[i] = {["MinHorzAngle"] = q[1] * r, ["MaxHorzAngle"] = q[2] * r, ["MinVertAngle"] = q[3] * r, ["MaxVertAngle"] = q[4] * r}
		if q[5] then n[i]["Nofire"] = true end
	end
	v["Windows"] = n
end
local function M(c, p, side)
	local v = VehicleClass[c] and VehicleClass[c].Platforms and VehicleClass[c].Platforms[p]
	if not v then return end
	local t = 0
	for i, w in ipairs(v["Windows"] or {}) do t = t + math.cos(w["MinHorzAngle"]) - math.cos(w["MaxHorzAngle"]) end
	if t * side >= 0 then return end
	for i, w in ipairs(v["Windows"] or {}) do w["MinHorzAngle"], w["MaxHorzAngle"] = -w["MaxHorzAngle"], -w["MinHorzAngle"] end
	if type(v["RestAngles"]) == "table" and v["RestAngles"][1] then v["RestAngles"][1] = -v["RestAngles"][1] end
end
'''


def repair(tables, out):
    """the tables with the windows of MIRRORED turned to their own side, and windows past 180 degrees (100 .. 260: the game clamps them, the gun loses what lies
    behind the seam) as two pieces: the survey for this layer is made on them"""
    c, d = json.load(open(tables))
    for i, ps in MIRRORED.items():
        for p in ps: q = c[str(i)]['platforms'][str(p)]; q['windows'] = [[-w[1], -w[0], *w[2:]] for w in q['windows']]
    for v in c.values():
        if 'models/ships' not in v['mesh'].replace('\\', '/').lower(): continue
        for q in v['platforms'].values():
            if not any(max(abs(w[0]), abs(w[1])) > 180 + G.HALF for w in q['windows']): continue
            new = []
            for a, b, *rest in q['windows']:
                if b > 180 + G.HALF: new += [[a, 180.0, *rest], [-180.0, b - 360, *rest]]
                elif a < -180 - G.HALF: new += [[a + 360, 180.0, *rest], [-180.0, b, *rest]]
                else: new.append([a, b, *rest])
            q['windows'] = new; q['repaired'] = True
    json.dump([c, d], open(out, 'w'), separators=(',', ':'))


def main():
    if sys.argv[1:2] == ['repair']: return repair(*sys.argv[2:4])
    ap = argparse.ArgumentParser(); ap.add_argument('arcs'); ap.add_argument('out'); ap.add_argument('--changes'); ap.add_argument('--tables', required=True); ap.add_argument('--jobs', type=int, default=1); a = ap.parse_args()
    res = json.load(open(a.arcs)); T = json.load(open(a.tables))[0]; body, rows, ships = [], [], set(); num = lambda v: ('%.2f' % v).rstrip('0').rstrip('.')
    guns = [(cid, g['p'], g) for cid, r in res.items() for g in r.get('guns', ()) if 'yaws' in g]
    with ProcessPoolExecutor(a.jobs) as ex: done = {(c, p): f for (c, p, _), f in zip(guns, ex.map(fix, [g for _, _, g in guns], chunksize=8))}
    for cid, r in sorted(res.items(), key=lambda t: int(t[0])):
        part = ['\tM(%s, %d, %d)' % (cid, p, 1 if sum(math.cos(math.radians(w[0])) - math.cos(math.radians(w[1])) for w in T[cid]['platforms'][str(p)]['windows']) > 0 else -1) for p in MIRRORED.get(int(cid), ())]
        for g in r.get('guns', ()):
            f = done.get((cid, g['p']))
            if not f and T[cid]['platforms'][str(g['p'])].get('repaired') and 'yaws' in g: f = [[round(x, 2) for x in q[:4]] + [q[4]] for q in g['windows']], 0.0, 0, 0
            if not f: continue
            new, lost, nofire, cells = f
            part.append('\tW(%s, %d, %s)' % (cid, g['p'], ', '.join('{%s%s}' % (', '.join(map(num, q[:4])), ', 1' if q[4] else '') for q in new)))
            rows.append((cid, r['name'], g['p'], g['name'], g['fn'], len(g['windows']), len(new), '%.1f' % (100 * lost), nofire, cells, ' '.join('%s..%s:%s' % (num(q[0]), num(q[1]), 'nofire' if q[4] else num(q[2]) + '..' + num(q[3])) for q in new)))
        if part: ships.add(cid); body += ['do -- %s %s' % (cid, r['name'].encode('ascii', 'replace').decode())] + part + ['end']
    p = os.path.join(a.out, NEW); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write((HEAD + '\n'.join(body) + '\n').replace('\n', '\r\n').encode('ascii'))
    if a.changes:
        open(a.changes, 'w', encoding='utf-8').write('\n'.join('\t'.join(map(str, x)) for x in [('class', 'ship', 'platform', 'gun', 'function', 'old windows', 'new windows', 'lost % of weighted elevations', 'cells no longer firing', 'cells of the arc', 'windows')] + rows) + '\n')
    silent = [x for x in rows if x[8] and x[8] == x[9]]
    print('layer gunarcs: %d guns of %d ships, %d bytes; %d guns with nothing free: %s' % (len(rows), len(ships), os.path.getsize(p), len(silent), ', '.join('%s/%d' % (x[0], x[2]) for x in silent)))


if __name__ == '__main__': main()
