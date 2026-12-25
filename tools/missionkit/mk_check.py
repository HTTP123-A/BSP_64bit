"""mk_check.py - `mk.py check`: what a mission maker should know about a mission before he flies it. Plain sentences, each with the place.

  python -B mk.py [--from STAGE] check MISSION [MISSION ...] [--quiet MIN] [--no-play] [--json OUT]    exit 1 when there is a FAIL
  python -B mk.py [--from STAGE] check --all [--jobs 3] [--json OUT]                                    every mission, and a count by kind
  python -B mk.py [--from STAGE] check --plants                                                          a planted fault of every kind must be found, the clean mission must not have it

  land    a ship on land (25 % of the hull over dry ground: FAIL) or over ground higher than 0.7 of its draught (the rule of HELM GROUND; the draught is an
the draught is
          the hull of the model under water, 3 to 12 m, as the game takes it: WARN). A ship the script never names, or that never comes in a trial run: INFO. A ship that is hidden at the start is placed by the script later: WARN
  range   an enemy ship or a coast gun has a ship of the player in the range of its guns at the start, or appears that near to where he starts within two minutes
          (submarines on neither side: under water they neither fire a gun nor are fired at)
  path    a path a ship sails has a point on land (FAIL: the ship never gets there) or crosses land (WARN: the helm goes round if there is a way)
  quiet   nothing to do for more than --quiet minutes (5). Two proofs: the way from the player's fastest unit to the nearest enemy with both sailing at full speed; and a
          run of the mission's own script (tools/checks/mission_run) with a player who sinks everything at once: from the last sinking to the next thing that comes
  reach   a step nobody can reach. The script is played by players who win, rout, or follow the plan in mission_run/ends: no run is won; a main objective that no run
          ever gets and no line gives (INFO when a line gives it in a case of its own); a step no other step leads to
  load    as many units as flights that missed the frame time had (WARN), or more than any flight that kept it (INFO): data/frame_limits.json; counted at the start and,
          played with nobody lost, at the peak
  text    a text the script or the menu shows is missing or empty in a language, or a key no language has
  edge    a unit that is there at the start stands outside the map
FAIL = the player meets it. WARN = worth a look. What the tool did not look at it says as INFO."""
import argparse, collections, fnmatch, functools, hashlib, json, math, os, re, sys, tempfile, time
from pathlib import Path

import numpy as np

import mklib as M

QUIET = 5.0
ON_LAND = 0.25                                                   # as tools/checks/scene_validate.py: the berths of the sold game reach 13 %
TOUCH = 0.7                                                      # as HELM GROUND
SHIP_NAME = re.compile(r'(?:USS|HMS|HMAS|HNLMS|IJN) [A-Z][\w.\' -]*')
SOON = 120                                                       # s: he is still near the place he starts at
CIRCLE = 'PATH_FM_CIRCLE'                                        # round and round
DIALOGUE = re.compile(r'\["(\w+)"\]\s*=\s*\{\s*\["sequence"\]')      # one of a table of dialogues
TITLE = {'land': 'Tàu trên đất hoặc nước quá nông', 'range': 'Địch bắn được ngay', 'path': 'Đường đi qua đất', 'quiet': 'Lâu không có gì để làm', 'reach': 'Bước không ai tới được', 'load': 'Quá nhiều đơn vị', 'text': 'Thiếu chữ', 'edge': 'Ngoài bản đồ'}
LANGUAGE = {'en': 'tiếng Anh', 'ja': 'tiếng Nhật', 'zh-TW': 'tiếng Trung', 'th': 'tiếng Thái', 'vi': 'tiếng Việt'}
km = lambda m: ('%.1f km' % (m / 1000)).replace('.', ',')
mmss = lambda t: '%d:%02d' % (t // 60, t % 60)


class Report(list):
    def add(self, kind, level, vi, names=(), at=None, src=None, **more):
        self.append(dict(kind=kind, level=level, title=TITLE[kind], vi=vi, names=list(names), at=at, src=src, **more))


def ships(s): return [u for u in s.js.get('units', []) if u.get('cat') == 'ship' and not u.get('removed')]
def shown(u): return not u.get('hidden')
def foe(s, side): return side not in (s.player, 'Neutral', None)
def some(names, n=6): return ', '.join(names[:n]) + (' và %d nữa' % (len(names) - n) if len(names) > n else '')
def size(s, u):
    import mk_scene
    c = mk_scene.classes().get(u.get('class_id')) or {}; return float(u.get('length') or c.get('length') or 100), float(c.get('width') or max(4.0, 0.11 * (u.get('length') or 100)))


def draught(s, u):
    """(metres, is it the hull of the model); an estimate only when the model is not there"""
    import mk_ranges
    d = mk_ranges.of(u.get('class_id')).get('draft'); return (d, True) if d else (M.draft(size(s, u)[0]), False)


# ----------------------------------------------------------------------------------------------- land, edge
def hull(s, u):
    """(share of the hull over dry ground, highest ground under bow, middle and stern)"""
    L, B = size(s, u); a = math.radians(u.get('hdg') or 0); f = np.array([math.sin(a), math.cos(a)]); r = np.array([f[1], -f[0]])
    al, ac = np.meshgrid(np.linspace(-.46, .46, 21) * L, np.linspace(-.42, .42, 7) * B)
    h = s.world.height(u['x'] + f[0] * al + r[0] * ac, u['z'] + f[1] * al + r[1] * ac, smooth=True)
    keel = s.world.height(u['x'] + f[0] * np.array([-.45, 0, .45]) * L, u['z'] + f[1] * np.array([-.45, 0, .45]) * L, smooth=True)
    return float((h > 0).mean()), float(keel.max())


def land(s, out, p=None):
    came = {x[5:].split('|')[0] for r in (p or {}).get('runs', []) if r.what == 'crowd' for k, _, x in r.rows if k == 'PASS' and x.startswith('born ')}; code = M.lua_strip(s.lua or '')
    sails = {n for v in sailors(s)[0].values() for n in v}
    for u in ships(s):
        share, top = hull(s, u); L = size(s, u)[0]; d, real = draught(s, u); need = TOUCH * d; n = u['name']
        if share < .02 and top <= -need: continue
        level = 'WARN'; more = ' Tàu buộc theo %s.' % u['parent'] if u.get('parent') else ''
        if not shown(u):
            more += ' Tàu này ẩn lúc đầu: chỉ là lỗi nếu kịch bản cho hiện ngay tại đó.'
            if came and n not in came: level = 'INFO'; more += ' Trong lần chơi thử nó không hề hiện ra.'
        elif n not in sails and '"%s"' % n not in code and u['side'] != s.player: level = 'INFO'; more += ' Kịch bản không nhắc tới tàu này: nó chỉ neo ở đó.'
        at = ', tại %d, %d.%s' % (u['x'], u['z'], more); who = '%s (%s): ' % (n, u.get('class'))
        if share >= ON_LAND: out.add('land', 'FAIL' if shown(u) else level, who + '%.0f %% thân tàu nằm trên đất khô' % (share * 100) + at, [n], [u['x'], u['z']], share=share)
        elif share >= .02 or top > 0: out.add('land', level, who + 'chạm đất khô (%.0f %% thân tàu, dưới sống tàu cao nhất %.1f m)' % (share * 100, top) + at, [n], [u['x'], u['z']], share=share)
        else: out.add('land', level, who + 'chỗ nông nhất dưới thân %.1f m nước, tàu ngập %.1f m%s: game coi là chạm đáy khi nông hơn %.1f m' % (-top, d, '' if real else ' (ước tính)', need) + at, [n], [u['x'], u['z']], share=share)


def border(s):
    mp = s.js.get('map') or {}; half = 2 if mp.get('border_full_width', True) else 1
    return (mp.get('border_x') or 0) / half, (mp.get('border_y') or 0) / half


def edge(s, out):
    bx, bz = border(s)
    if not bx or not bz: return
    for u in s.js.get('units', []):
        if u.get('removed') or not shown(u) or u.get('cat') not in ('ship', 'plane') or u.get('parent'): continue
        o = max(abs(u['x']) - bx, abs(u['z']) - bz)
        if o > 0: out.add('edge', 'FAIL', '%s (%s) đứng ngoài mép bản đồ %d m, tại %d, %d.' % (u['name'], u.get('class'), o, u['x'], u['z']), [u['name']], [u['x'], u['z']])


# ----------------------------------------------------------------------------------------------- range
def gun(cid):
    import mk_ranges
    r = mk_ranges.of(cid) if cid else None
    return float((r or {}).get('gun') or 0)


def in_range(s, out, born):
    surface = [u for u in ships(s) if u.get('type') != 'Submarine']                          # a boat under water neither fires its gun nor is fired at
    mine = [u for u in surface if u['side'] == s.player and shown(u)]
    if not mine: return
    P = np.array([(u['x'], u['z']) for u in mine], float)
    def near(x, z): d = np.hypot(P[:, 0] - x, P[:, 1] - z); i = int(d.argmin()); return float(d[i]), mine[i]
    hot = []
    for u in surface:
        if not foe(s, u['side']) or not shown(u): continue
        r = gun(u.get('class_id'))
        if r and (n := near(u['x'], u['z']))[0] <= r: hot.append((n[0], r, u['name'], n[1]['name'], u))
    for b in s.js.get('bases', []):
        if b.get('type') != 'LandFort' or not foe(s, b.get('side')) or b.get('hidden') or b.get('removed'): continue
        r = gun(b.get('class_id'))
        if r and (n := near(b['x'], b['z']))[0] <= r: hot.append((n[0], r, b['name'], n[1]['name'], b))
    if hot:
        d, r, a, b, u = min(hot, key=lambda h: h[0] / h[1])
        out.add('range', 'WARN', 'Ngay lúc bắt đầu %d đơn vị địch đã có tàu người chơi trong tầm pháo: gần nhất %s cách %s %s, pháo bắn tới %s. (%s)' % (len(hot), a, b, km(d), km(r), some([h[2] for h in hot])), [h[2] for h in hot] + [b], [u['x'], u['z']], nearest=round(d), gun=round(r))
    late = []
    sea = {u['name'] for u in surface}
    for t, name, side, x, z, cid in born:
        if not foe(s, side) or t > SOON or not cid or name not in sea: continue       # a squadron is no ship: it is the player's to shoot down
        r = gun(cid); d, m = near(x, z)
        if r and d <= r: late.append((d, r, name, m['name'], t, x, z))
    if late:
        d, r, a, b, t, x, z = min(late)
        out.add('range', 'WARN', '%d tàu địch xuất hiện trong %d giây đầu ngay trong tầm pháo tới chỗ người chơi xuất phát: %s hiện ra lúc %s, cách %s %s, pháo bắn tới %s.' % (len(late), SOON, a, mmss(t), b, km(d), km(r)), [h[2] for h in late] + [b], [x, z], nearest=round(d), gun=round(r))


# ----------------------------------------------------------------------------------------------- paths
def sailors(s):
    """{path name: [ships that follow it]}, {path: planes}: from the orders the script gives (mk_extract) and the call itself"""
    sea, air = collections.defaultdict(set), collections.defaultdict(set)
    U = {u['name']: u for u in s.js.get('units', [])}; G = {g['id']: g for g in s.js.get('groups', [])}
    def give(path, names):
        for n in names:
            u = U.get(n)
            if u: (sea if u.get('cat') == 'ship' else air)[path].add(n)
    for g in G.values():
        if g.get('path'): give(g['path'], [g.get('leader')] if g.get('leader') else g.get('units', []))
    for u in U.values():
        if u.get('path'): give(u['path'], [u['name']])
    for st in s.js.get('stages', []):
        for o in [*st.get('orders', []), *st.get('waves', [])]:
            if not o.get('path'): continue
            g = G.get(o.get('group')); give(o['path'], (o.get('units') or ([g.get('leader')] if g and g.get('leader') else g.get('units', []) if g else [])))
    names = {p['name'] for p in s.js.get('paths', [])}
    code = M.lua_strip(s.lua or ''); s.round = set()                                      # an order inside a comment is none
    for d in (sea, air):
        for n in [n for n in d if '"%s"' % n not in code and not any(u.get('path') == n for u in U.values())]: del d[n]
    var = {}
    for m in re.finditer(r'([\w.\[\]"]+)\s*=\s*(?:luaFindHidden|FindEntity)\s*\(\s*"([^"\n]+)"\s*\)', code):
        if m[2] in names: var.setdefault(m[1], set()).add(m[2])
    for m in re.finditer(r'\b(Navigator|Pilot)MoveOnPath\s*\(\s*([^,\n]+(?:\([^)\n]*\))?)\s*,\s*([^,\n)]+(?:\([^)\n]*\))?)', code):
        q = re.search(r'"([^"\n]+)"', m[3]); hit = {q[1]} & names if q else var.get(m[3].strip(), set())
        for p in hit: (sea if m[1] == 'Navigator' else air)[p].add('')
        if CIRCLE in code[m.end():code.find('\n', m.end())]: s.round |= hit
    return sea, air


def along(s, pts, step=25.0):
    """heights along a line of points: (way in m, x, z, ground)"""
    way, xs, zs, w = [], [], [], 0.0
    for (x0, z0), (x1, z1) in zip(pts, pts[1:]):
        d = math.hypot(x1 - x0, z1 - z0); n = max(1, int(d / step))
        for i in range(n): xs.append(x0 + (x1 - x0) * i / n); zs.append(z0 + (z1 - z0) * i / n); way.append(w + d * i / n)
        w += d
    xs.append(pts[-1][0]); zs.append(pts[-1][1]); way.append(w)
    return np.array(way), np.array(xs), np.array(zs), s.world.height(np.array(xs, float), np.array(zs, float), smooth=True)


def path(s, out):
    sea, air = sailors(s); U = {u['name']: u for u in s.js.get('units', [])}
    for p in s.js.get('paths', []):
        if p['name'] not in sea or len(p['points']) < 1: continue
        pts = [q[:2] for q in p['points']]; who = sorted(n for n in sea[p['name']] if n)
        need = TOUCH * max([draught(s, U[n])[0] for n in who if n in U] or [3.0])
        g = s.world.height(np.array([q[0] for q in pts], float), np.array([q[1] for q in pts], float), smooth=True)
        bad = [i for i, h in enumerate(g) if h > -need]; tell = ' (%s)' % some(who) if who else ''
        if bad:
            dry = [i for i in bad if g[i] > 0]; i = (dry or bad)[0]
            out.add('path', 'FAIL' if dry else 'WARN', 'Đường %s%s: điểm %s nằm %s, đầu tiên tại %d, %d (%.1f m).' % (p['name'], tell, some([str(k + 1) for k in dry or bad]), 'trên đất' if dry else 'ở nước nông hơn %.1f m' % need, pts[i][0], pts[i][1], g[i]), [p['name'], *who], pts[i], points=[k + 1 for k in dry or bad])
        if len(pts) < 2: continue
        way, xs, zs, h = along(s, [*pts, pts[0]] if p['name'] in s.round and len(pts) > 2 else pts);      # a path sailed round and round: the way back to its first point too
        on = h > 0; cuts = []; a = None
        for k, v in enumerate(on):
            if v and a is None: a = k
            if a is not None and (not v or k == len(on) - 1): cuts.append((way[k] - way[a], a, k)); a = None
        cuts = [c for c in cuts if c[0] >= 100]
        if cuts and not any(g[i] > 0 for i in bad):
            c = max(cuts); m = (c[1] + c[2]) // 2
            out.add('path', 'WARN', 'Đường %s%s cắt qua đất %d chỗ, dài nhất %s, quanh %d, %d. Các điểm đều ở dưới nước: tàu phải tự tìm lối vòng.' % (p['name'], tell, len(cuts), km(c[0]), xs[m], zs[m]), [p['name'], *who], [float(xs[m]), float(zs[m])], metres=round(c[0]))


# ----------------------------------------------------------------------------------------------- played: quiet, reach, load
@functools.lru_cache(maxsize=1)
def player_tools():
    d = str(M.HERE.parent / 'checks' / 'mission_run')
    if d not in sys.path: sys.path.insert(0, d)
    import mission_run as R, mission_judge as J
    return R, J


@functools.lru_cache(maxsize=1)
def game():
    R, _ = player_tools(); keep = M.GAME, M.STAGE
    g = R.Game([str(M.STAGE / 'overlay')] if M.STAGE else [], str(M.GAME))
    M.GAME, M.STAGE = keep
    return g


class Played:
    """what the checks need of one run (mission_run.Run), as it comes from the cache"""
    def __init__(p, d): p.what, p.rows, p.ends, p.faults, p.state = d['what'], [tuple(r) for r in d['rows']], d['ends'], d['faults'], d['state']; p.end_time = next((t for k, t, _ in p.rows if k == 'END'), None)


NEWS = ('KILL', 'OBJ', 'STEP', 'TEXT', 'SAY', 'CLOCK', 'CAPTURE', 'END')

# Put behind the script for the trial runs: every line of a dialogue and every message map it loads become rows (SAY, MAP). The world itself does not report them.
SPY = '''
do
	local tell, start, map = MissionNarrative, StartDialog, LoadMessageMap
	function StartDialog(id, t)
		if type(t) == "table" then for _, r in ipairs(t.sequence or {}) do if type(r) == "table" and r.message then tell("\\1SAY " .. tostring(r.message)) end end end
		return start(id, t)
	end
	local spawn = Spawn
	function Spawn(name, how, ref, low, high, ...)                       -- the trial world puts it 500 m off; here: as near as the script allows
		local e = spawn(name, how, ref, low, high, unpack(arg))
		if type(e) == "table" and type(ref) == "table" and type(low) == "number" then
			local p = ref.ID and GetPosition(ref) or ref
			if type(p) == "table" and p.x and p.z then PutTo(e, { x = p.x + low * 0.7072, y = p.y or 0, z = p.z + low * 0.7072 }) end
		end
		return e
	end
	function LoadMessageMap(name, n) tell("\\1MAP " .. tostring(name) .. " " .. tostring(n)); return map(name, n) end
end
'''


# One run more when nobody won: the trial world lets no computer unit hit anything, and a script may wait for such a hit ("hit" listener with the attackers named).
# Every five seconds each of these listeners hears of a hit; row NEED <t> hit ATTACKER > TARGET at the first one.
HITS = '''
do
	local add, hits, going, told = AddListener, {}, false, {}
	function mkHits()
		for name, t in pairs(hits) do
			local by, to
			for _, u in pairs(t.attacker) do if type(u) == "table" and not u.Dead then by = by or u end end
			for _, u in pairs(t.target) do if type(u) == "table" and not u.Dead then to = to or u end end
			if by and to and IsListenerActive("hit", name) then
				if not told[name] then told[name] = true; MissionNarrative("\\1HIT " .. tostring(by.Name) .. " > " .. tostring(to.Name)) end
				local f = type(t.callback) == "function" and t.callback or _G[t.callback]
				if f then f(to, nil, by, "BOMB", 8, 100, 0, 0) end
			end
		end
		luaDelay(mkHits, 5)
	end
	function AddListener(kind, name, t)
		if kind == "hit" and type(t.attacker) == "table" and next(t.attacker) and type(t.target) == "table" and next(t.target) then hits[name] = t; if not going then going = true; luaDelay(mkHits, 5) end end
		return add(kind, name, t)
	end
end
'''
SPAWNS = re.compile(r'\b(?:lua)?Spawn\s*\(')
WAITS_FOR_HIT = re.compile(r'AddListener\s*\(\s*"hit"')


def spied(row):
    k, t, x = row
    return (x[1:4], t, x[5:]) if k == 'TEXT' and x[:5] in ('\1SAY ', '\1MAP ', '\1HIT ') else row


@functools.lru_cache(maxsize=1)
def missions(): return game().missions()


@functools.lru_cache(maxsize=1)
def tools_key():
    """changes when the stand-in world, the plans or the data every script uses change"""
    R, J = player_tools(); h = hashlib.sha1()
    for f in [os.path.join(R.HERE, n) for n in ('world.lua', 'mission_run.py', 'lua_vm.cpp')] + [M.HERE / 'crowd.lua'] + [game().path(r) for r in R.SCRIPTS]: h.update(open(f, 'rb').read())
    return 'p2' + h.hexdigest()[:12] + M._srcs_key([M.VC, M.ENUMS])


def script_of(s):
    """the script the game runs: that of a kit mission is its own text with the runtime and the table of the JSON (mk_compile)"""
    if not s.kit or s.lua_how != 'own': return s.lua
    import mk_compile
    rt = mk_compile.rd(M.HERE / s.kit['runtime']) if s.kit.get('runtime') else ''
    js = dict(s.js, bases=[b for b in s.js.get('bases', []) if not b.get('found')])
    return mk_compile.compile_lua(js, rt, s.lua, s.json_path.name)


def play(s):
    """{'runs': [Played], 'why': text when it could not be played, 'known': rows of mission_judge.KNOWN}; from the cache when scene, script and tools are the same"""
    if not s.lua: return dict(runs=[], why='không có kịch bản', known=[])
    R, J = player_tools(); g = game(); rel = s.scn_rel.lower(); lua = script_of(s)
    info = next((dict(i) for i in missions() if i['scene'] == rel), None) or dict(group='', id=s.js.get('tree_id') or M.file_id(s.id), name=s.id, scene=rel)
    info['side'] = s.player.lower() if s.player != 'Neutral' else info.get('side') or 'allied'
    plan = os.path.join(J.ENDS, '%s_won.lua' % info['id']); plan = plan if os.path.isfile(plan) else None
    known = [k for k in J.KNOWN if k[1] == 'R2' and fnmatch.fnmatchcase(str(info['id']), k[0])]
    key = hashlib.sha1('|'.join([tools_key(), s.scn_text, lua, info['side'], str(info['id']), open(plan, encoding='utf-8').read() if plan else '', *(['spawn 2'] if SPAWNS.search(lua) else [])]).encode('utf-8', 'surrogatepass')).hexdigest()[:20]
    cp = M.CACHE / 'play' / (M.file_id(s.id).lower()[-80:] + '.json')
    if cp.exists():
        try:
            d = json.load(open(cp, encoding='utf-8'))
            won = d['why'] or any('won' in r['ends'] for r in d['runs'] if r['what'] != 'crowd') or any(r['what'] == 'mixed' for r in d['runs'])
            if d['key'] == key and won: return dict(runs=[Played(r) for r in d['runs']], why=d['why'], known=known)
        except (ValueError, KeyError, OSError): pass
    text = g.data.text; g.data.text = lambda r: s.scn_text if r.lower() == rel else text(r)
    if rel not in g.data.files: g.data.files[rel] = str(s.scn_path)
    runs = []; why = ''
    try:
        with tempfile.TemporaryDirectory(prefix='mk_check_') as d:
            g.common = None; m = R.Mission(g, info, d, text=lua + SPY)
            if not m.ok: why = m.why
            else:
                todo = [('win', 1, {}), ('rout', 1, {}), ('rout', 2, {})] + ([('plan', 1, dict(play=plan))] if plan else []) + [('plan', 1, dict(play=str(M.HERE / 'crowd.lua'))), ('mixed', 1, {}), ('mixed', 2, {}), ('hits', 1, {})]
                for sc, seed, kw in todo:
                    extra = sc == 'hits'
                    if sc in ('mixed', 'hits') and any('won' in r['ends'] for r in runs if r['what'] != 'crowd'): break           # only for a mission nobody has won so far
                    if extra:
                        if not WAITS_FOR_HIT.search(lua): break
                        with open(m.path, 'a', encoding='latin-1', newline='\n') as f: f.write(HITS)
                    sc = 'rout' if sc == 'hits' else sc; r = m.run(sc, 1, seed, **kw)
                    if not r.finished: print('mk check: %s %s stopped (exit %s), once more' % (s.id, sc, r.code), file=sys.stderr); r = m.run(sc, 1, seed, **kw)
                    if not r.finished: raise SystemExit('mk check: the stand-in world did not finish %s (%s): exit %s %s' % (s.id, sc, r.code, r.out[-300:]))
                    keep = [(k, t, x) for k, t, x in map(spied, r.rows) if k in NEWS or k in ('PASS', 'MAP', 'HIT') or k == 'NEED' and ' floor of ' in x]
                    runs.append(dict(what='crowd' if 'crowd' in (kw.get('play') or '') else 'hits' if extra else sc, rows=keep, ends=r.ends, faults=r.faults, state=r.state))
    finally: g.data.text = text; g.common = None
    cp.parent.mkdir(parents=True, exist_ok=True); M.save_cache(cp, dict(key=key, runs=runs, why=why), separators=(',', ':'))
    return dict(runs=[Played(r) for r in runs], why=why, known=known)


SIDES = {0: 'Allied', 1: 'Japanese', 2: 'Neutral'}


def born_of(s, p):
    """[(t, name, side, x, z, class id)] of the units the script made while nobody was lost"""
    U = {u['name'].lower(): u for u in s.js.get('units', [])}; out = []
    for r in p['runs']:
        if r.what != 'crowd': continue
        for k, t, x in r.rows:
            if k == 'PASS' and x.startswith('born '):
                n, kind, side, px, pz = x[5:].split('|'); u = U.get(n.lower()) or {}
                out.append((t, n, SIDES.get(int(float(side)), 'Neutral'), float(px), float(pz), u.get('class_id')))
    return out


def first_contact(s):
    """(seconds, own unit, enemy, distance): the soonest anything of the player can shoot at, or be shot at by, anything of the enemy; None = no enemy at the start"""
    import mk_scene, mk_ranges
    C = mk_scene.classes(); best = None
    sp = lambda u: float((C.get(u.get('class_id')) or {}).get('speed') or 0)
    live = [u for u in s.js.get('units', []) if shown(u) and not u.get('removed') and u.get('cat') in ('ship', 'plane')]
    def planes(b):                                               # a deck or a field: the fastest plane it has
        rows = [*((b.get('planes') or {}).get('stock') or []), *((b.get('planes') or {}).get('slots') or [])]
        return max([sp(dict(class_id=r.get('class_id'))) for r in rows] or [0])
    def reach(u):
        r = mk_ranges.of(u.get('class_id')) if u.get('class_id') else {}
        return max([float(r.get(k) or 0) for k in ('gun', 'torp', 'missile')] or [0])
    mine = [(u, max(sp(u), planes(u)), reach(u)) for u in live if u['side'] == s.player] + [(b, planes(b), reach(b)) for b in s.js.get('bases', []) if b.get('side') == s.player]
    their = [(u, max(sp(u), planes(u)), reach(u)) for u in live if foe(s, u['side'])] + [(b, planes(b), reach(b)) for b in s.js.get('bases', []) if foe(s, b.get('side')) and not b.get('hidden')]
    for a, va, ra in mine:
        for b, vb, rb in their:
            d = math.hypot(a['x'] - b['x'], a['z'] - b['z']); v = va + vb
            t = max(0.0, d - max(ra, rb)) / v if v > 0 else 0.0 if d <= max(ra, rb) else math.inf
            if best is None or t < best[0]: best = (t, a['name'], b['name'], d)
    return best


def quiet(s, out, p, minutes):
    lim = minutes * 60; first = first_contact(s)
    rows = {r.what + str(i): [(t, k, x) for k, t, x in r.rows if k in NEWS] for i, r in enumerate(p['runs']) if r.what == 'rout'}
    if first and first[0] > lim and first[0] < math.inf:
        soon = min([t for r in rows.values() for t, k, x in r if k in ('KILL', 'OBJ', 'CAPTURE') and t > 5] or [math.inf])
        if soon > lim: out.add('quiet', 'WARN', 'Từ lúc bắt đầu tới trận đầu tiên ít nhất %s phút: %s cách %s %s, cả hai chạy hết tốc độ thẳng vào nhau. Kịch bản cũng không cho gì mới trước đó.' % (mmss(first[0]), first[1], first[2], km(first[3])), first[1:3], seconds=round(first[0]))
    gaps = []
    for r in p['runs']:
        if r.what != 'rout': continue
        ev = sorted((t, k, x) for k, t, x in r.rows if k in NEWS); end = r.end_time
        if end is None or 'won' not in r.ends: continue          # it stood still: that is `reach`; lost: he sank what nobody had seen yet, and the script went on waiting to see it
        floors = {x.split(' ')[0] for k, t, x in r.rows if k == 'NEED' and ' floor of ' in x}; step = {t: x for t, k, x in ev if k == 'STEP'}
        g = []
        for a, b in zip(ev, ev[1:]):
            if a[0] >= end: break
            if b[0] - a[0] > lim:
                at = max((t for t in step if t <= a[0]), default=None); st = step.get(at, '? ')
                g.append((b[0] - a[0], a, b, st, st.split(' ')[0] in floors))
        gaps.append(g)
    if gaps and all(gaps):                                       # in every run: a chance draw alone is none
        d, a, b, st, floor = min((max(g) for g in gaps), key=lambda x: x[0])
        until = next(((x, u) for r in p['runs'] if r.what == 'rout' for k, u, x in r.rows if k == 'CLOCK' and x != 'over' and u <= a[0] and (m := re.search(r'^(.*) (\d+(?:\.\d+)?) s -> ', x)) and abs(u + float(m[2]) - b[0]) < 3), None)
        clock = ' Đồng hồ đang chạy: "%s".' % until[0].split(' s -> ')[0].rsplit(' ', 1)[0] if until else ''
        still = [n for n in re.findall(r'primary(\d+)\?', st)]; still = [text_of(o) for o in s.js.get('objectives', []) if str(o.get('n') or o.get('num')) in still and o.get('level', 'primary') == 'primary']
        clock += ' Mục tiêu còn mở: %s.' % '; '.join('"%s"' % x for x in still if x) if any(still) else ''
        if not floor: out.add('quiet', 'WARN', 'Người chơi hạ hết địch rồi vẫn phải chờ ít nhất %s phút không có gì để làm (từ %s tới %s; bước: %s). Việc kế tiếp: %s.' % (mmss(d), mmss(a[0]), mmss(b[0]), st.split(' ', 1)[-1][:90], {'KILL': 'địch mới', 'OBJ': 'mục tiêu', 'STEP': 'bước mới', 'TEXT': 'lời thoại', 'SAY': 'lời thoại', 'CLOCK': 'hết đồng hồ', 'CAPTURE': 'chiếm căn cứ', 'END': 'kết thúc'}[b[1]] + ('' if b[1:] == ('CLOCK', 'over') else ' "' + b[2][:80] + '"')) + clock, seconds=round(d))


def reach(s, out, p):
    runs = [r for r in p['runs'] if r.what not in ('crowd', 'hits', 'mixed')]
    if not runs: return
    won = [r for r in runs if 'won' in r.ends]; lost = [r for r in p['runs'] if r.what == 'mixed' and 'won' in r.ends]
    if lost and not won:                                         # own ships must go down first (Pearl Harbor)
        gone = [x.split(' (')[0] for k, t, x in lost[0].rows if k == 'KILL' and 'side %d' % {'Allied': 0, 'Japanese': 1}.get(s.player, 9) in x]
        out.add('reach', 'INFO', 'Nhiệm vụ chỉ đi tiếp khi phe người chơi mất tàu: chơi thử %d lần không mất tàu nào thì không thắng, có mất tàu (%s) thì thắng.' % (len(runs), some(gone, 3)))
        runs, won = runs + lost, lost
    helped = [r for r in p['runs'] if r.what == 'hits' and 'won' in r.ends]
    if helped and not won:                                       # won as soon as the computer's units hit what the script waits for
        hit = [(t, x) for k, t, x in helped[0].rows if k == 'HIT']
        out.add('reach', 'WARN', 'Chỉ đi tiếp được khi đơn vị máy điều khiển bắn / ném trúng: %s. Nếu chúng trượt hết hoặc bị hạ trước, nhiệm vụ đứng lại hoặc thua (chơi thử %d lần không có cú trúng nào: không lần nào thắng; có trúng: thắng).' % ('; '.join('%s trúng %s (từ %s)' % (*x.split(' > '), mmss(t)) for t, x in hit[:3]), len(runs)), errors=[])
        runs, won = runs + helped, helped
    if not won:
        last = [x for r in runs for k, t, x in r.rows if k == 'STEP']; r = max(runs, key=lambda r: sum(k == 'STEP' for k, _, _ in r.rows)); st = [x for k, t, x in r.rows if k == 'STEP']
        opened = sorted({k for r in runs for k, v in r.state.items() if v == 'open' and k.startswith('primary')})
        why = next(iter(p.get('known') or []), None)
        out.add('reach', 'INFO' if why else 'FAIL', 'Chơi thử kịch bản %d lần, không lần nào thắng: xa nhất tới bước %s%s.%s' % (len(runs), st[-1] if st else '0', ', còn mở: ' + ', '.join(opened) if opened else '', ' Đã biết: ' + why[3] if why else ''), errors=[f[:200] for r in runs for f in r.faults][:4])
        return
    never = set.intersection(*[{k for k, v in r.state.items() if v == 'never' and k.startswith('primary')} for r in runs])
    for k in sorted(never):
        n = k.split(' ')[1]; o = next((o for o in s.js.get('objectives', []) if str(o.get('n') or o.get('num')) == n and o.get('level', 'primary') == 'primary'), {})
        at = re.search(r'\bluaObj_Add\w*\s*\(\s*"primary"\s*,\s*%s\b' % n, script_of(s)); t = ' "%s"' % text_of(o) if text_of(o) else ''
        if at: out.add('reach', 'INFO', 'Mục tiêu chính %s%s: không lần chơi thử nào được giao (%d lần, thắng %d). Kịch bản chỉ giao nó trong một trường hợp riêng: xem dòng này.' % (n, t, len(runs), len(won)), src='lua:%d' % (script_of(s).count('\n', 0, at.start()) + 1), objective=n)
        else: out.add('reach', 'WARN', 'Mục tiêu chính %s%s: không dòng nào của kịch bản giao nó, %d lần chơi thử cũng không lần nào có.' % (n, t, len(runs)), objective=n)


def text_of(o):
    t = o.get('text') or o.get('string') or ''
    if not isinstance(t, str): return t.get('vi') or t.get('en') or ''
    import mk_scene
    k = mk_scene.low_ids().get(t.lower()); return mk_scene.lockit()['vi'].get(k) or t if k else t


def steps(s, out):
    """a step no other step and no start leads to, read from the text"""
    import mk_ask
    a = mk_ask.read(s.js, s.lua, s.lua_rel or ''); st = a['steps']; goal = {w.get('to') for x in st for w in x.get('waits', [])}
    for i, x in enumerate(st):
        if i == 0 or x['n'] in goal or (x.get('start') or {}).get('vi') or (x.get('start') or {}).get('t') is not None: continue
        out.add('reach', 'WARN', 'Chặng %s "%s": không thấy chỗ nào trong kịch bản dẫn tới nó.' % (x['n'], x.get('title', '')), step=x['n'])


@functools.lru_cache(maxsize=1)
def limits(): return json.load(open(M.HERE / 'data' / 'frame_limits.json', encoding='utf-8'))['limits']


def load(s, out, p):
    """against data/frame_limits.json: WARN from the count on that was measured as too slow, INFO between that and the largest count measured as fast enough. Few flights, never a FAIL"""
    L = limits(); live = [u for u in s.js.get('units', []) if not u.get('removed') and shown(u)]; tail = 'mức nặng nhất từng đo mà vẫn đủ nhanh là %d (số đo còn ít, chỉ để nhắc)'
    n = sum(u.get('cat') == 'ship' for u in live); wings = sum(int(u.get('wing') or 3) for u in live if u.get('cat') == 'plane')
    slow = L['slow']; more = lambda what, k: 'từ %d %s trở lên đã đo thấy chậm (hơn 16,7 mi-li-giây một khung hình)' % (slow[k], what)
    if n >= slow['ships']: out.add('load', 'WARN', '%d tàu có mặt ngay từ đầu; %s.' % (n, more('tàu', 'ships')), count=n, limit=slow['ships'])
    elif n > L['ships_near']: out.add('load', 'INFO', ('%d tàu có mặt ngay từ đầu: chưa có số đo; ' + tail + '.') % (n, L['ships_near']), count=n, limit=L['ships_near'])
    if wings > L['planes']: out.add('load', 'INFO', ('%d máy bay ở trên trời ngay từ đầu: chưa có số đo; ' + tail + '.') % (wings, L['planes']), count=wings, limit=L['planes'])
    for r in p['runs']:
        if r.what != 'crowd': continue
        for k, t, x in r.rows:
            if k != 'PASS' or not x.startswith('peak '): continue
            v = x.split(); both = int(v[2]) + int(v[3])
            if both <= L['units_total'] or float(v[1]) <= 5: continue
            high = both >= slow['units']; say = 'Nếu không ai bị hạ thì tới phút %s có %s tàu và %s tốp máy bay cùng lúc, cộng %d' % (mmss(float(v[1])), v[2], v[3], both)
            out.add('load', 'WARN' if high else 'INFO', '%s; %s.' % (say, more('đơn vị', 'units') if high else 'chưa có số đo; ' + tail % L['units_total']), count=both, limit=slow['units'] if high else L['units_total'])


# ----------------------------------------------------------------------------------------------- texts
def text(s, out):
    """the texts of the menu, what the script brings to the screen (mk_scene.shown), and the strings of a kit mission; an edit of the mission counts"""
    import mk_scene
    L = mk_scene.lockit(); use = collections.OrderedDict(); t = M.tree_entry(s.id) or {}
    for k in ('name', *[x for sd in t.get('sides', {}).values() for f in ('primary', 'secondary', 'hidden') for x in sd[f]]):
        k = t.get('name') if k == 'name' else k
        if isinstance(k, str) and mk_scene.KEY.match(k): use.setdefault(mk_scene.low_ids().get(k.lower(), k), (0, ''))
    for k, n, en, name in mk_scene.shown(s)[0]:
        if en and (name or SHIP_NAME.fullmatch(en)): continue           # SetGuiName("USS Laffey"): a ship's name is the same in every language
        use.setdefault(k, (n, en))
    ed = {(e['id'], e['lang']): e['set'] for e in s.edits if e['what'] == 'text'}; strings = s.js.get('strings') or {}; prefix = (s.kit or {}).get('key_prefix', '')
    absent, bare = [], []; empty = collections.defaultdict(list); src = lambda v: 'lua:%d' % v[0][1] if v[0][1] else None
    for k, (n, en) in use.items():
        if k in strings or k[len(prefix):] in strings and k.startswith(prefix) or k.split('.', 1)[-1] in strings: continue          # judged below, from the JSON
        have = [c for c in M.LANGS if (ed.get((k, c)) or L[c].get(k, '')).strip()]
        if en:                                                                                                                 # written in the script: English is there
            miss = [c for c in M.LANGS if c != 'en' and c not in have]
            if len(miss) == 4: bare.append((en, n)); continue
        else:
            miss = [c for c in M.LANGS if c not in have]
            if len(miss) == 5: absent.append((k, n)); continue
        for c in miss: empty[c].append((en or k, n))
    if absent: out.add('text', 'FAIL', '%d câu không có trong tệp chữ nào: %s. Người chơi đọc thấy tên khóa.' % (len(absent), some([a[0] for a in absent])), src=src(absent), keys=[a[0] for a in absent])
    if bare: out.add('text', 'FAIL', '%d câu chưa dịch ra tiếng nào, mọi người chơi đọc tiếng Anh: "%s".' % (len(bare), some([a[0][:60] for a in bare], 4)), src=src(bare), keys=[a[0] for a in bare])
    for c, v in empty.items(): out.add('text', 'FAIL', 'Thiếu %s: %d câu (%s).' % (LANGUAGE[c], len(v), some([a[0][:60] for a in v], 4)), src=src(v), keys=[a[0] for a in v], lang=c)
    for k, v in strings.items():
        if not isinstance(v, dict): continue
        miss = [LANGUAGE[c] for c in M.LANGS if not str(v.get(c) or '').strip()]
        if miss: out.add('text', 'FAIL', 'Câu %s của nhiệm vụ thiếu: %s.' % (k, ', '.join(miss)), keys=[k])


def subtitles(s, out, p):
    """a dialogue names a record of a message map the script has loaded (LoadMessageMap); without the record the player reads the name itself, "<missionglobals...>", and
    hears nothing. Names written in a dialogue: the rule of tools/checks/scene_validate.py; names in a variable: what the trial runs said."""
    if not s.lua: return
    sys.path[:0] = [d for d in (str(M.HERE.parent / 'checks'),) if d not in sys.path]
    import scene_validate as V
    data = game().data; lua = M.lua_strip(script_of(s)); tables = [(m.end(), m[1]) for m in DIALOGUE.finditer(lua)]; maps = set()
    def started(at):                                                              # a dialogue of a table that no line starts is never heard
        own = [n for e, n in tables if e < at][-1:]; return not own or len(re.findall('["\']' + own[0] + '["\']', lua)) > 1
    said = {name for at, name, _ in V.subtitles(lua, data) if started(at)}
    for r in p['runs']:
        maps |= {tuple(x.rsplit(' ', 1)) for k, _, x in r.rows if k == 'MAP'}
    have = set().union(*[(V.message_map(data, n) or {}).get(int(i), set()) for n, i in maps | set(re.findall(r'LoadMessageMap\s*\(\s*"([^"]+)"\s*,\s*(\d+)', lua)) if i.isdigit()])
    said |= {x.lower() for r in p['runs'] for k, _, x in r.rows if k == 'SAY'}
    miss = sorted(said - have)
    if miss: out.add('text', 'FAIL', '%d lời thoại không có trong bảng lời thoại mà nhiệm vụ nạp (%s): %s. Người chơi đọc thấy tên khóa.' % (len(miss), ', '.join('%s %s' % m for m in sorted(maps)) or 'không nạp bảng nào', some(miss, 4)), keys=miss)


# ----------------------------------------------------------------------------------------------- all of it
def run(s, played=True, minutes=QUIET, kinds=None):
    out = Report(); want = lambda *k: not kinds or set(k) & set(kinds)
    p = play(s) if played and want('land', 'range', 'quiet', 'reach', 'load', 'text') else dict(runs=[], why='--no-play')
    if want('land'): land(s, out, p)
    if want('edge'): edge(s, out)
    if want('range'): in_range(s, out, born_of(s, p))
    if want('path'): path(s, out)
    if want('quiet'): quiet(s, out, p, minutes)
    if want('reach'):
        reach(s, out, p)
        if s.lua: steps(s, out)
    if want('load'): load(s, out, p)
    if want('text'): text(s, out); subtitles(s, out, p)
    order = {'FAIL': 0, 'WARN': 1, 'INFO': 2}; kinds = list(TITLE)
    return sorted(out, key=lambda f: (order[f['level']], kinds.index(f['kind'])))


def job(a):
    name, played, minutes, kinds = a
    try:
        import mk_scene
        s = mk_scene.load(name); return s.id, s.js.get('tree_id'), run(s, played, minutes, kinds), None
    except (Exception, SystemExit) as x:
        import traceback
        return name, None, [], '%s: %s' % (type(x).__name__, x) + ('' if isinstance(x, SystemExit) else '\n' + traceback.format_exc(limit=-3))


def show(sid, tid, found, say=print):
    say('%s%s: %d lỗi, %d chỗ nên xem' % (sid, ' (%s)' % tid if tid else '', sum(f['level'] == 'FAIL' for f in found), sum(f['level'] == 'WARN' for f in found)))
    for f in found: say('  %-4s %-6s %s%s' % (f['level'], f['kind'], f['vi'], ' [%s]' % f['src'].replace('lua:', 'dòng ') if f.get('src') else ''))


def main(argv=None):
    ap = argparse.ArgumentParser(prog='mk.py check', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mission', nargs='*'); ap.add_argument('--all', action='store_true'); ap.add_argument('--plants', action='store_true'); ap.add_argument('--no-play', action='store_true')
    ap.add_argument('--quiet', type=float, default=QUIET, metavar='MIN'); ap.add_argument('--jobs', type=int, default=3); ap.add_argument('--json'); ap.add_argument('--kind', help='only these kinds, by comma')
    o = ap.parse_args(sys.argv[1:] if argv is None else argv)
    if hasattr(sys.stdout, 'reconfigure'): sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    if o.plants: import mk_check_plants; return mk_check_plants.main(o.mission, o.kind and o.kind.split(','))
    if not o.mission and not o.all: ap.print_help(); return 2
    import concurrent.futures, mk_scene
    todo = [(r[1] if o.all else r, not o.no_play, o.quiet, o.kind and o.kind.split(',')) for r in (mk_scene.names() if o.all else o.mission)]
    if len(todo) > 1:
        mk_scene.worth(); mk_scene.classes(); import mk_ranges; mk_ranges.ranges()
        if not o.no_play: player_tools()[0].vm()
    jobs = max(1, min(o.jobs, len(todo))); res = []; t0 = time.time(); bad = 0
    ex = concurrent.futures.ProcessPoolExecutor(jobs) if jobs > 1 else None
    for sid, tid, found, err in (ex.map(job, todo, chunksize=4) if ex else map(job, todo)):
        if err: bad += 1; print('%s: KHÔNG ĐỌC ĐƯỢC: %s' % (sid, err)); continue
        res.append(dict(id=sid, menu=tid, findings=found)); show(sid, tid, found) if found or not o.all else None
    if ex: ex.shutdown()
    if o.json: Path(o.json).write_text(json.dumps(res, ensure_ascii=False, indent=1) + '\n', encoding='utf-8', newline='\n')
    if len(todo) > 1:
        c = collections.Counter((f['kind'], f['level']) for r in res for f in r['findings']); print()
        for k in TITLE: print('%-6s %-34s %4d lỗi %4d nên xem' % (k, TITLE[k], c[k, 'FAIL'], c[k, 'WARN']))
        print('%d nhiệm vụ, %d không đọc được, %.0f giây' % (len(res), bad, time.time() - t0))
    return 1 if bad or any(f['level'] == 'FAIL' for r in res for f in r['findings']) else 0


if __name__ == '__main__': sys.exit(main())
