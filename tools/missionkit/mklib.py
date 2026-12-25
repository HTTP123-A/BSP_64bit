"""mklib.py - shared readers of missionkit (READ ONLY on the game's files).

Vendored (copied + trimmed, 23.12.2026) so missionkit never imports from MOD/docs at runtime:
  * scene / terrain / nav / land-index code from MOD/docs/proposals/scale_ranges/world/wlib.py (21.12.2026)
  * the Lua data-table evaluator from MOD/docs/proposals/scale_ranges/luatab.py (+ `local x` without a value)
  * game_path() (case-insensitive game paths) after tools/newmis/layer.py
  * carrier-capable plane rule (CarrierBased + LAND_ONLY / CARRIER_EXTRA) from tools/airgroup/airgroup_data.py
  * designated / upgradeable data of the unit selection page as tools/scale_release_stage/unitsel_layer.py (branch unitsel) reads it:
    missiontree side block `allunitsid` / `allunitsnum` (= the fleet rows) and `changeables` (= the upgradeable classes)
  * gun_new (new scale gun range per ship class) = data/gun_new.json, a snapshot of world/cache/classes.json (wlib.classes())

Facts (see wlib.py / world/README.md):
  * .scn is text: `entity "name" (Kind) {`, `localframe` = 16 floats row-major (rows X, Y, Z axes, row 4 = position); child entities are in
    the parent's frame (world = local @ parent); path points `Pos = V3` are in the path's frame.
  * heightmap terrain/<name>_heightmap.tdt: NODE blocks of 33x33 u16 (height = A + v / B, 65535 = no land); node = 300 m, step 9.375 m;
    local = index * 9.375 - off, off = (1 - floor(bbmin / 300)) * 300, bbmin from models/terrain/<name>.mmod BoundingBox.
  * .nav: centred on the world origin, `half` = half side (12 km for most scenes).
  * header Map/BorderSizeX is the WHOLE width of the playable square (centred on the origin).
All distances are engine metres; heading degrees: 0 = +z (north), 90 = +x (east).
Environment: BSP_GAME = game folder (default C:/BSP/BSP_Source/out/game). Only stdlib + numpy.
"""
import collections, functools, glob, json, math, os, re, struct, sys, threading, time
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
GAME = Path(os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game')
STAGE = Path(os.environ['MK_STAGE']) if os.environ.get('MK_STAGE') else None     # a data stage (overlay/ inside) read before the game
CACHE = HERE / 'cache'
DATA = HERE / 'data'
MISSIONS = HERE / 'missions'
FORMAT = 'missionkit/1'

STEP = 9.375
NODE = 300.0
SUB = 2                                     # keep every 2nd height: 18.75 m cells
SHIPKINDS = ('DestroyerGen', 'MotherShipGen', 'TBoatGen', 'SubmarineGen', 'LandingShipGen', 'CargoGen', 'CruiserGen', 'BattleShipGen')
PLANEKINDS = ('PlaneSquadronGen', 'PlaneGen')
GROUNDKINDS = ('LandConvoy', 'LandVehicleGen')
BASEKINDS = ('CommandBuilding', 'AirField', 'Shipyard')
ALLIED_RACES = ('USA', 'GB', 'UK', 'Britain', 'Australia', 'Netherlands', 'NL', 'Dutch', 'French', 'USSR')
PLANE_TYPES = ('Fighter', 'DiveBomber', 'LevelBomber', 'TorpedoBomber', 'SmallReconPlane', 'LargeReconPlane')
BOMBER_TYPES = ('DiveBomber', 'LevelBomber', 'TorpedoBomber')
SHIP_TYPES = ('BattleShip', 'Cruiser', 'Destroyer', 'MotherShip', 'Submarine', 'TorpedoBoat', 'Cargo', 'LandingShip')

# nominal strike radius of an air group (carrier or airfield), engine m. Basis: world/README.md round 3-4, the median distance at which a
# second air strike still lands before the gun fight (D_air ~ 19.5 km) with planes at the new 38 m/s; a planning circle, not a game limit.
AIR_STRIKE_RADIUS = 20000.0
LANGS = ('en', 'ja', 'zh-TW', 'th', 'vi')

# ----------------------------------------------------------------------------------------------- game paths (case-insensitive)
_CASE = {}


def game_path(rel, base=None):
    """case-insensitive path of a game file / folder (the game's file system ignores case); None when missing"""
    if not base and STAGE:                      # --stage DIR: the overlay of a data stage lies over the game
        p = game_path(rel, STAGE / 'overlay')
        if p and not p.is_dir(): return p
        q = game_path(rel, GAME)
        return q or p
    base = Path(base) if base else GAME
    rel = str(rel).replace('\\', '/').strip('/')
    key = (str(base), rel.lower())
    if key in _CASE: return _CASE[key]
    cur = base
    for part in [p for p in rel.split('/') if p]:
        if not cur.is_dir(): cur = None; break
        p = cur / part
        if p.exists(): cur = p; continue
        hit = [x for x in os.listdir(cur) if x.lower() == part.lower()]
        if not hit: cur = None; break
        cur = cur / hit[0]
    _CASE[key] = cur
    return cur


def rel_of(p, base=None):
    """game-relative forward-slash path"""
    for b in [Path(base)] if base else ([STAGE / 'overlay'] if STAGE else []) + [GAME]:
        try: return Path(p).resolve().relative_to(b.resolve()).as_posix()
        except ValueError: pass
    return Path(p).as_posix()


def read_text(p):
    return open(p, encoding='latin-1', newline='').read()


def r1(v):
    """round to 1 m (int)"""
    return None if v is None else int(round(float(v)))


def hdg_of(vx, vz):
    """heading degrees 0..359 (0 = +z north, 90 = +x east)"""
    return int(round(math.degrees(math.atan2(vx, vz)))) % 360


def angle_diff(a, b):
    return abs((a - b + 180) % 360 - 180)


# ----------------------------------------------------------------------------------------------- Lua data tables (luatab.py)
TOK = re.compile(r'''
 (?P<ws>\s+)
|(?P<com>--[^\n]*)
|(?P<num>0x[0-9a-fA-F]+|\d+\.?\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?)
|(?P<str>"(?:[^"\\\n]|\\.)*"|'(?:[^'\\\n]|\\.)*')
|(?P<name>[A-Za-z_][A-Za-z0-9_]*)
|(?P<op>==|~=|<=|>=|\.\.\.|\.\.|[-+*/%^#=<>(){}\[\];:,.])
''', re.S | re.X)
_LB = re.compile(r'\[(=*)\[')


def _long_end(src, pos):
    """pos at the first '[' of '[[' or '[=*['. Lua 5.0 (the game's) nests level-0 [[ ]]."""
    m = _LB.match(src, pos)
    eq = m.group(1)
    i = m.end()
    if eq:
        j = src.find(']' + eq + ']', i)
        return len(src) if j < 0 else j + len(eq) + 2
    depth = 1
    while depth:
        a = src.find('[[', i); b = src.find(']]', i)
        if b < 0: return len(src)
        if 0 <= a < b: depth += 1; i = a + 2
        else: depth -= 1; i = b + 2
    return i


def lua_tokens(src):
    """(kind, text, line) tokens of Lua source; comments dropped, long strings kept as 'str'"""
    out = []
    pos = 0
    line = 1
    n = len(src)
    while pos < n:
        if src.startswith('--', pos) and _LB.match(src, pos + 2):
            e = _long_end(src, pos + 2)
            line += src.count('\n', pos, e); pos = e; continue
        if src[pos] == '[' and _LB.match(src, pos):
            e = _long_end(src, pos)
            out.append(('str', src[pos:e], line))
            line += src.count('\n', pos, e); pos = e; continue
        m = TOK.match(src, pos)
        if not m:
            pos += 1; continue                      # stray byte (latin-1 junk): skip
        k = m.lastgroup
        t = m.group(0)
        if k in ('num', 'str', 'name', 'op'):
            out.append((k, t, line))
        line += t.count('\n')
        pos = m.end()
    out.append(('eof', '', line))
    return out


class LuaEval:
    """tiny evaluator of the game's Lua data tables: assignments of tables / numbers / strings, simple arithmetic, globals;
    function bodies and control blocks are skipped. Read only, no execution."""

    def __init__(self, src, env=None):
        self.t = lua_tokens(src)
        self.p = 0
        self.env = env if env is not None else {}

    def peek(self, o=0): return self.t[min(self.p + o, len(self.t) - 1)]

    def nxt(self):
        x = self.t[self.p]
        if x[0] != 'eof': self.p += 1
        return x

    def expect(self, v):
        x = self.nxt()
        if x[1] != v: raise SyntaxError('expected %s got %r line %d' % (v, x[1], x[2]))

    def prim(self):
        k, v, ln = self.nxt()
        if k == 'num': return float(int(v, 16)) if v.startswith('0x') else float(v)
        if k == 'str':
            if v.startswith('['): return re.sub(r'^\[=*\[\n?|\]=*\]$', '', v)
            return bytes(v[1:-1], 'latin-1').decode('unicode_escape', 'ignore') if '\\' in v else v[1:-1]
        if v == '{': return self.table()
        if v == '(':
            e = self.expr(); self.expect(')'); return e
        if v == '-':
            e = self.pow_(); return -e if isinstance(e, float) else e
        if v == 'not': self.pow_(); return False
        if v == '#': self.pow_(); return '<len>'
        if k == 'name':
            if v == 'true': return True
            if v == 'false': return False
            if v == 'nil': return None
            if v == 'function': self.skip_block(); return '<function>'
            val = self.env.get(v, '<%s>' % v)
            while self.peek()[1] in ('.', '[', '(', ':') or (self.peek()[0] == 'str' and self.peek()[1][:1] in '"\''):
                o = self.nxt()[1]
                if o == '.':
                    nm = self.nxt()[1]
                    val = val.get(nm) if isinstance(val, dict) else '<%s>' % nm
                elif o == '[':
                    key = self.expr(); self.expect(']')
                    val = val.get(key) if isinstance(val, dict) else None
                elif o == ':':
                    self.nxt(); self.expect('('); self.args(); val = '<call>'
                elif o == '(':
                    a = self.args(); val = self.call(v, a)
                else:
                    val = '<call>'
            return val
        if v == '...': return None
        raise SyntaxError('unexpected %r line %d' % (v, ln))

    def pow_(self):
        a = self.prim()
        if self.peek()[1] == '^':
            self.nxt(); b = self.pow_()
            return a ** b if isinstance(a, float) and isinstance(b, float) else '<expr>'
        return a

    def args(self):
        out = []
        if self.peek()[1] == ')': self.nxt(); return out
        while True:
            out.append(self.expr())
            x = self.nxt()[1]
            if x == ')': return out
            if x != ',': raise SyntaxError('args')

    def call(self, name, a):
        if name == 'DEG' and a and isinstance(a[0], float): return math.radians(a[0])
        fn = self.env.get(name)
        if callable(fn): return fn(*a)
        return '<call %s>' % name

    def term(self):
        a = self.pow_()
        while self.peek()[1] in ('*', '/', '%'):
            o = self.nxt()[1]; b = self.pow_()
            if isinstance(a, float) and isinstance(b, float) and not (o != '*' and b == 0):
                a = a * b if o == '*' else (a / b if o == '/' else a % b)
            else: a = '<expr>'
        return a

    def arith(self):
        a = self.term()
        while self.peek()[1] in ('+', '-', '..'):
            o = self.nxt()[1]; b = self.term()
            if o == '..': a = str(a) + str(b)
            elif isinstance(a, float) and isinstance(b, float): a = a + b if o == '+' else a - b
            else: a = '<expr>'
        return a

    def expr(self):
        a = self.arith()
        while self.peek()[1] in ('==', '~=', '<', '>', '<=', '>=', 'and', 'or'):
            op = self.nxt()[1]; b = self.arith()
            if op == 'or': a = a if a not in (None, False) else b
            elif op == 'and': a = b if a not in (None, False) else a
            else: a = '<expr>'
        return a

    def table(self):
        d = {}
        i = 1
        while self.peek()[1] != '}':
            if self.peek()[0] == 'eof': raise SyntaxError('eof in table')
            if self.peek()[1] == '[':
                self.nxt(); k = self.expr(); self.expect(']'); self.expect('=')
                d[k] = self.expr()
            elif self.peek()[0] == 'name' and self.peek(1)[1] == '=':
                k = self.nxt()[1]; self.nxt(); d[k] = self.expr()
            else:
                d[float(i)] = self.expr(); i += 1
            if self.peek()[1] in (',', ';'): self.nxt()
        self.nxt()
        return d

    def skip_block(self):
        depth = 1
        while depth:
            k, v, _ = self.nxt()
            if k == 'eof': return
            if k == 'name' and v in ('function', 'do', 'if', 'repeat'): depth += 1
            elif k == 'name' and v in ('end', 'until'): depth -= 1

    def run(self):
        while self.peek()[0] != 'eof':
            k, v, ln = self.peek()
            if v == ';': self.nxt(); continue
            if k == 'name' and v == 'local':
                self.nxt()
                if self.peek()[1] == 'function': self.nxt(); self.skip_block(); continue
                if self.peek(1)[1] not in ('=', ','):      # `local x` without a value
                    self.nxt(); continue
            k, v, ln = self.peek()
            if k == 'name' and v == 'function': self.nxt(); self.skip_block(); continue
            if k == 'name' and v in ('for', 'while'):
                while self.nxt()[1] not in ('do', ''): pass
                self.skip_block(); continue
            if k == 'name' and v in ('do', 'if', 'repeat'): self.nxt(); self.skip_block(); continue
            if k == 'name' and v == 'return': break
            if k != 'name': self.nxt(); continue
            try:
                self._statement()
            except SyntaxError:
                # resync: skip to the next line start
                l0 = self.peek()[2]
                while self.peek()[0] != 'eof' and self.peek()[2] == l0: self.nxt()
        return self.env

    def _statement(self):
        name = self.nxt()[1]
        keys = []
        while self.peek()[1] in ('[', '.'):
            o = self.nxt()[1]
            if o == '[': keys.append(self.expr()); self.expect(']')
            else: keys.append(self.nxt()[1])
        if self.peek()[1] in ('(', ':') or (self.peek()[0] == 'str'):
            if self.peek()[1] == ':': self.nxt(); self.nxt()
            if self.peek()[0] == 'str': self.nxt(); return
            self.nxt(); a = self.args()
            if not keys and callable(self.env.get(name)): self.env[name](*a)
            return
        if self.peek()[1] == ',':
            while self.peek()[1] not in ('=', ''): self.nxt()
        self.expect('=')
        val = self.expr()
        while self.peek()[1] == ',': self.nxt(); self.expr()
        if not keys: self.env[name] = val
        else:
            tgt = self.env.setdefault(name, {})
            for kk in keys[:-1]:
                if not isinstance(tgt, dict): break
                tgt = tgt.setdefault(kk, {})
            if isinstance(tgt, dict): tgt[keys[-1]] = val


def lua_load(path, env=None):
    return LuaEval(read_text(path), env).run()


def lua_list(t):
    """Lua array table (float keys 1..n) -> python list"""
    if not isinstance(t, dict): return []
    ks = sorted(k for k in t if isinstance(k, float))
    return [t[k] for k in ks]


# ----------------------------------------------------------------------------------------------- scenes (wlib)
NUM = r'-?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?'


class Entity:
    __slots__ = ('i', 'name', 'kind', 'template', 'frame', 'fline', 'parent', 'props', 'blocks', 'points', 'line', 'depth', 'world', 'end')

    def __init__(s, i, name, kind, line, depth, parent):
        s.i, s.name, s.kind, s.line, s.depth, s.parent = i, name, kind, line, depth, parent
        s.template = s.frame = s.fline = s.world = s.end = None
        s.props = {}
        s.blocks = {}        # "Block name" -> {prop: (type, value)} (one level: PlaneStock 1, Slot 1, Command, Hangar 1 ...)
        s.points = []        # (local x, y, z, line index)

    @property
    def pos(self):
        return None if self.world is None else (float(self.world[3, 0]), float(self.world[3, 2]))

    def heading(self):
        """unit vector of the local Z axis on the map (x, z)"""
        v = self.world[2, [0, 2]]
        n = float(np.hypot(*v))
        if n < 1e-6:                                     # degenerate frame: use the X axis turned by -90 deg
            v = self.world[0, [0, 2]]; n = float(np.hypot(*v))
            if n < 1e-6: return (0.0, 1.0)
            return (float(-v[1] / n), float(v[0] / n))
        return (float(v[0] / n), float(v[1] / n))

    def hdg(self):
        hx, hz = self.heading()
        return hdg_of(hx, hz)


ENT = re.compile(r'^(\s*)entity "([^"]*)" \((\w+)\)')
PROP = re.compile(r'^\s*(\w+) = (\w+) (.*?)\s*;\s*$')
BLOCK = re.compile(r'^\s*"([^"]+)"\s*\{\s*$')
FRAME = re.compile(r'^(?:%s\s+){16};$' % NUM)


def parse_scene(path, text=None):
    """dict(header=..., ents=[Entity], lines=[...]); entity props at depth+2, named sub-blocks one level below (blocks)"""
    if text is None: text = read_text(path)
    lines = text.split('\n')
    ents, stack, hdr, hlines = [], [], {}, {}
    depth = 0
    section = []
    blk = None                                          # (entity, block name, depth of its props)
    for n, l in enumerate(lines):
        m = ENT.match(l)
        opens, closes = l.count('{'), l.count('}')
        if m:
            while stack and stack[-1].depth >= depth: stack.pop()
            e = Entity(len(ents), m.group(2), m.group(3), n, depth, stack[-1].i if stack else None)
            ents.append(e); stack.append(e)
            depth += opens - closes
            blk = None
            continue
        t = l.strip()
        if stack:
            e = stack[-1]
            # the game does not mind a missing word localframe (ExpectToken 8D9930 keeps the token, ReadFloat reads it: scene906, ijn_8_north_sol)
            if e.frame is None and depth == e.depth + 1 and (t.startswith('localframe') or FRAME.match(t)):
                f = [float(x) for x in re.findall(NUM, t.removeprefix('localframe'))]
                if len(f) >= 16:
                    e.frame = np.array(f[:16]).reshape(4, 4); e.fline = n
            elif t.startswith('template ') and e.template is None:
                e.template = t.split('"')[1] if '"' in t else t
            elif depth == e.depth + 2:
                pm = PROP.match(l)
                if pm and pm.group(1) not in e.props: e.props[pm.group(1)] = (pm.group(2), pm.group(3))
                bm = BLOCK.match(l)
                if bm: blk = (e, bm.group(1), depth + 1); e.blocks.setdefault(bm.group(1), {})
            elif blk and blk[0] is e and depth == blk[2]:
                pm = PROP.match(l)
                if pm: e.blocks[blk[1]].setdefault(pm.group(1), (pm.group(2), pm.group(3)))
            if t.startswith('Pos = V3') and depth == e.depth + 4 and e.kind == 'Path':
                f = [float(x) for x in re.findall(NUM, t[8:])]
                if len(f) >= 3: e.points.append((f[0], f[1], f[2], n))
        else:
            q = re.match(r'^\s*(?:"([^"]+)"|(\w+))[^{}]*\{\s*$', l)
            if q: section.append(q.group(1) or q.group(2))
            else:
                pm = PROP.match(l)
                if pm:
                    key = '/'.join(section[-2:] + [pm.group(1)])
                    hdr.setdefault(key, pm.group(3)); hlines.setdefault(key, n)
                elif t == '}' and section: section.pop()
        depth += opens - closes
        while stack and depth <= stack[-1].depth:
            stack[-1].end = n; stack.pop()
    for e in ents:
        if e.frame is None: continue
        p = ents[e.parent] if e.parent is not None else None
        e.world = e.frame if p is None or p.world is None else e.frame @ p.world
    return dict(path=str(path), header=hdr, hlines=hlines, ents=ents, lines=lines)


def pval(t, s, default=None):
    if t == 'E': return s.split(':')[-1].strip().strip('"').strip()
    if t == 'S': return s.strip('"')
    if t in ('R', 'RFort', 'RPath'): return s.strip().strip('"')
    if t in ('F', 'I'):
        try: return float(s)
        except ValueError: return default
    if t == 'B': return s.strip() == 'true'
    return s


def val(e, key, default=None, block=None):
    d = e.blocks.get(block, {}) if block else e.props
    v = d.get(key)
    if not v: return default
    return pval(v[0], v[1], default)


def script_craft(js):
    """class ids of the player's landing craft that only the script brings: every one of them is a hidden wave unit. The player does not choose them on
    the unit-select page, so they have no row there"""
    us = [u for u in js.get('units', []) if u.get('type') == 'LandingShip' and not u.get('removed') and u.get('side') == js.get('player_party')]
    return {u['class_id'] for u in us} - {u['class_id'] for u in us if not u.get('hidden')}


def side_of(e):
    p = val(e, 'Party')
    if p in ('Allied', 'Japanese', 'Neutral'): return p
    r = val(e, 'Race')
    if r is None: return None
    return 'Japanese' if r in ('Japan', 'German') else 'Allied' if r in ALLIED_RACES else None


def header_num(h, key):
    for k, v in h.items():
        if k.endswith(key):
            try: return float(re.findall(NUM, v)[0])
            except (IndexError, ValueError): return None
    return None


def stage_script(sc):
    for k, v in sc['header'].items():
        if k.endswith('StageScript'):
            return v.strip().strip('"').replace('\\\\', '/').replace('\\', '/')
    return ''


def path_world(e):
    """world (x, z) of a path's points"""
    if e.world is None: return []
    out = []
    for x, y, z, n in e.points:
        w = np.array([x, y, z, 1.0]) @ e.world
        out.append((float(w[0]), float(w[2])))
    return out


def entity_names(sc):
    return {e.name for e in sc['ents']}


# ----------------------------------------------------------------------------------------------- terrain (wlib)
class Terrain:
    def __init__(s, name):
        s.name = name
        s.ok = False
        p = game_path('terrain/' + name + '_heightmap.tdt')
        if not p or not p.exists(): return
        b = open(p, 'rb').read()
        k = struct.unpack_from('<I', b, 0)[0]
        if b[4:7] != b'TRN' or k not in (3, 5): return
        o = 4 + k + 4
        s.w, s.h = struct.unpack_from('<II', b, o)
        s.version = b[4:4 + k].decode()
        n = 32 // SUB
        m = np.full((s.h * n + 1, s.w * n + 1), np.nan, np.float32)
        i = b.find(b'NODE')
        while i >= 0:
            size, x, z, _ = struct.unpack_from('<IIII', b, i + 4)
            A, B = struct.unpack_from('<ff', b, i + 27)
            v = np.frombuffer(b, '<u2', 33 * 33, i + 35).reshape(33, 33)
            if x < s.w and z < s.h:
                hv = np.where(v == 65535, np.nan, A + v.astype(np.float32) / B)[::SUB, ::SUB]
                m[z * n:z * n + hv.shape[0], x * n:x * n + hv.shape[1]] = hv
            i = b.find(b'NODE', i + max(size, 1))
        s.m = m
        s.cell = STEP * SUB
        # LoadTdt (ADDA60) moves the map by the model's box for the root TRNV2 only; an old TRN map starts at the origin (24.12: with the box moved
        # luzon, palawan, tulagi ... 300-2000 m, ships in open water stood on "land"; test: scene_validate.py --selftest)
        s.off = (0.0, 0.0) if s.version == 'TRN' else None
        mm = game_path('models/terrain/' + name + '.mmod') if s.off is None else None
        if mm and mm.exists():
            mb = open(mm, 'rb').read(4096)
            j = mb.find(b'BoundingBox')
            if j > 0:
                bb = struct.unpack_from('<6f', mb, j + 15)
                s.off = ((1 - math.floor(bb[0] / NODE)) * NODE, (1 - math.floor(bb[2] / NODE)) * NODE)
        if s.off is None: s.off = (s.w * NODE / 2, s.h * NODE / 2)
        s.ok = True

    def local_height(s, lx, lz):
        c = np.rint((np.asarray(lx) + s.off[0]) / s.cell).astype(np.int64)
        r = np.rint((np.asarray(lz) + s.off[1]) / s.cell).astype(np.int64)
        ok = (c >= 0) & (c < s.m.shape[1]) & (r >= 0) & (r < s.m.shape[0])
        out = np.full(np.shape(c), np.nan, np.float32)
        out[ok] = s.m[r[ok], c[ok]]
        return out

    def smooth_height(s, lx, lz):
        """as local_height, between the four points around the place (no land counts as -50)"""
        gx = (np.asarray(lx) + s.off[0]) / s.cell; gz = (np.asarray(lz) + s.off[1]) / s.cell
        c, r = np.floor(gx).astype(np.int64), np.floor(gz).astype(np.int64)
        ok = (c >= 0) & (c < s.m.shape[1] - 1) & (r >= 0) & (r < s.m.shape[0] - 1)
        out = np.full(np.shape(c), np.nan, np.float32)
        c, r, fx, fz = c[ok], r[ok], (gx - c)[ok], (gz - r)[ok]
        at = lambda i, j: np.nan_to_num(s.m[i, j], nan=-50.0)
        out[ok] = (at(r, c) * (1 - fx) + at(r, c + 1) * fx) * (1 - fz) + (at(r + 1, c) * (1 - fx) + at(r + 1, c + 1) * fx) * fz
        return out

    def land_cells_local(s, level=0.5):
        r, c = np.nonzero(s.m > level)
        return c * s.cell - s.off[0], r * s.cell - s.off[1]


@functools.lru_cache(maxsize=16)
def terrain(name):
    t = Terrain(re.sub(r'[\\/]+', '/', name).lower())
    return t if t.ok else None


def frame_of(x, z, hdg=0.0, y=0.0, scale=1.0):
    """4x4 row-major frame (rows X, Y, Z axes, position) for a landscape given by position / heading / scale"""
    a = math.radians(hdg)
    f = np.eye(4)
    f[0, :3] = [math.cos(a) * scale, 0, -math.sin(a) * scale]
    f[1, :3] = [0, scale, 0]
    f[2, :3] = [math.sin(a) * scale, 0, math.cos(a) * scale]
    f[3, :3] = [x, y, z]
    return f


class World:
    """all landscapes of a scene placed in world coordinates. parts: list of (terrain, 4x4 world frame)"""

    def __init__(s, landscapes, extra=None):
        s.parts = []
        for name, W in landscapes:
            t = terrain(name)
            if t: s.parts.append((t, W, np.linalg.inv(W[:3, :3]), W[3, :3]))
        s.extra = list(extra or [])                     # (x0, z0, x1, z1, height) boxes planted by tests
        s._idx = None

    @classmethod
    def from_scene(cls, sc):
        L = [(val(e, 'FilePath'), e.world) for e in sc['ents'] if e.kind == 'Landscape' and val(e, 'FilePath') and e.world is not None]
        return cls(L)

    @classmethod
    def from_map(cls, mp):
        """from missionkit map.landscapes [{name, x, z, hdg?, y?, scale?}]"""
        L = [(l['name'], frame_of(l['x'], l['z'], l.get('hdg', 0.0), l.get('y', 0.0), l.get('scale', 1.0))) for l in mp.get('landscapes', [])]
        return cls(L)

    def height(s, x, z, smooth=False):
        """terrain height at world points; -50 where no terrain"""
        x = np.atleast_1d(np.asarray(x, float)); z = np.atleast_1d(np.asarray(z, float))
        out = np.full(x.shape, -50.0)
        for t, W, Ri, T in s.parts:
            P = np.stack([x - T[0], np.zeros_like(x) - T[1], z - T[2]], -1) @ Ri
            sx = np.linalg.norm(W[0, :3])
            h = (t.smooth_height if smooth else t.local_height)(P[..., 0], P[..., 2])
            h = np.where(np.isnan(h), -50.0, h * sx + T[1])
            out = np.maximum(out, h)
        for x0, z0, x1, z1, hh in s.extra:
            out = np.where((x >= x0) & (x <= x1) & (z >= z0) & (z <= z1), np.maximum(out, hh), out)
        return out

    def land_points(s, level=0.5):
        xs, zs = [], []
        for t, W, Ri, T in s.parts:
            lx, lz = t.land_cells_local(level)
            if not len(lx): continue
            P = np.stack([lx, np.zeros_like(lx), lz], -1) @ W[:3, :3] + T
            xs.append(P[:, 0]); zs.append(P[:, 2])
        for x0, z0, x1, z1, hh in s.extra:
            gx, gz = np.meshgrid(np.arange(x0, x1 + 1, 9.0), np.arange(z0, z1 + 1, 9.0))
            xs.append(gx.ravel()); zs.append(gz.ravel())
        if not xs: return np.zeros(0), np.zeros(0)
        return np.concatenate(xs), np.concatenate(zs)

    def index(s):
        if s._idx is None:
            x, z = s.land_points()
            s._idx = LandIndex(x, z)
        return s._idx

    def land_distance(s, x, z, limit=6000.0):
        return s.index().nearest(x, z, limit)

    def bbox(s):
        """world extent of the land (x0, z0, x1, z1) or None"""
        x, z = s.land_points()
        if not len(x): return None
        return float(x.min()), float(z.min()), float(x.max()), float(z.max())

    def raster(s, x0, z0, x1, z1, w, h):
        """land height image (h rows from north to south, w columns west to east)"""
        xs = np.linspace(x0, x1, w)
        zs = np.linspace(z1, z0, h)
        out = np.empty((h, w), np.float32)
        step = max(1, 400000 // max(w, 1))
        for r0 in range(0, h, step):
            Z, X = np.meshgrid(zs[r0:r0 + step], xs, indexing='ij')
            out[r0:r0 + step] = s.height(X.ravel(), Z.ravel()).reshape(X.shape)
        return out


class LandIndex:
    """nearest-land queries on a bucket grid"""

    def __init__(s, x, z, bucket=500.0):
        s.b = bucket
        s.cells = {}
        if len(x):
            k = np.floor(np.stack([x, z], 1) / bucket).astype(np.int64)
            order = np.lexsort((k[:, 1], k[:, 0]))
            k, xx, zz = k[order], x[order], z[order]
            br = np.nonzero(np.any(np.diff(k, axis=0) != 0, axis=1))[0] + 1
            for a, b in zip(np.r_[0, br], np.r_[br, len(k)]):
                s.cells[(int(k[a, 0]), int(k[a, 1]))] = np.stack([xx[a:b], zz[a:b]], 1)
        s.empty = not s.cells

    def nearest(s, x, z, limit=6000.0):
        """distance to the nearest land cell (capped at limit) and that cell"""
        if s.empty: return limit, None
        kx, kz = int(math.floor(x / s.b)), int(math.floor(z / s.b))
        best, bp = limit, None
        R = int(math.ceil(limit / s.b))
        for ring in range(R + 1):
            if (ring - 1) * s.b > best: break
            for i in range(-ring, ring + 1):
                for j in ((-ring, ring) if abs(i) != ring else range(-ring, ring + 1)):
                    a = s.cells.get((kx + i, kz + j))
                    if a is None: continue
                    d = np.hypot(a[:, 0] - x, a[:, 1] - z)
                    k = int(np.argmin(d))
                    if d[k] < best: best, bp = float(d[k]), (float(a[k, 0]), float(a[k, 1]))
        return best, bp


def draft(length):
    """draught estimate (m): 4 % of length, 2.5-11 m (Yamato 263 m -> 10.5, Fletcher 115 m -> 4.6)"""
    return max(2.5, min(11.0, 0.04 * float(length or 100.0)))


def clearance(length, typ=None):
    """land clearance a ship needs at its start / spawn (m): 250 m for big ships (BB, CV, >= 180 m), else its hull length, 60-250 m"""
    L = float(length or 100.0)
    if typ in ('BattleShip', 'MotherShip') or L >= 180: return 250.0
    if typ in ('TorpedoBoat', 'LandingShip'): return 60.0
    return max(60.0, min(250.0, L))


# ----------------------------------------------------------------------------------------------- nav grid
def nav_info(scn_path):
    p = Path(str(scn_path)[:-4] + '.nav')
    if not p.exists():
        q = game_path(rel_of(scn_path)[:-4] + '.nav')
        if not q: return None
        p = q
    b = open(p, 'rb').read(4096)
    try:
        k = struct.unpack_from('<I', b, 0)[0]
        o = 4 + k + 4
        n = struct.unpack_from('<I', b, o)[0]
        o += 4 + n
        hs, cells, cs = struct.unpack_from('<fIf', b, o)
        return dict(half=float(hs), cells=int(cells), cell=float(cs))
    except struct.error:
        return None


# ----------------------------------------------------------------------------------------------- classes
ENUMS = 'universe/library/global.enums'
VC = 'scripts/datatables/autoload/vehicleclasses.lua'
BUL = 'scripts/datatables/classtables/arcade/bulletclasses.lua'
DEV = 'scripts/datatables/classtables/arcade/deviceclasses.lua'
REC = 'scripts/datatables/classtables/arcade/reconclasses.lua'
UNITLIB = 'scripts/datatables/unitlib.lua'
MTREE = 'scripts/datatables/missiontree.lua'

# carrier-capable = CarrierBased flag corrected by history (tools/airgroup/airgroup_data.py, owner 22./23.12): LAND_ONLY never on a carrier deck
LAND_ONLY = {907, 1907, 910, 1910, 922, 1922, 341, 908, 911, 909, 912, 923, 924, 925, 926, 1006, 927, 928, 929, 930, 931, 887, 1004, 324, 329, 183,
             949, 878}
CARRIER_EXTRA = {1025}                                 # F-14 Tomcat (CarrierBased false in the tables)
CARRIER_WHATIF_OK = {312: 'A8M Rikufu', 326: 'N1K2 Shiden-Kai', 322: 'A7M Reppu'}


def carrier_capable(cid, c):
    """plane class may be on a carrier (CarrierBased + corrections)"""
    if cid in LAND_ONLY: return False
    if cid in CARRIER_EXTRA or cid in CARRIER_WHATIF_OK: return True
    return bool(c.get('carrier_based'))


def enums():
    """{enum name: {member: id}}"""
    t = read_text(game_path(ENUMS))
    out = {}
    for name, body in re.findall(r'enum\s+(\w+)\s*\{(.*?)\}', t, re.S):
        body = re.sub(r'//[^\n]*', '', body)
        d = out.setdefault(name, {})
        for n, i in re.findall(r'(\w+)\s*=\s*(-?\d+)', body):
            d.setdefault(n, int(i))
    return out


def _srcs_key(rels):
    parts = []
    for r in rels:
        p = game_path(r)
        parts.append('%s:%d:%d' % (r, p.stat().st_size, int(p.stat().st_mtime)) if p else r + ':missing')
    return '|'.join(parts)


def _gun(v, bul, dev):
    best = 0.0
    P = v.get('Platforms') if isinstance(v, dict) else None
    if not isinstance(P, dict): return 0.0
    for p in P.values():
        if not isinstance(p, dict) or not isinstance(p.get('Gun'), dict): continue
        for g in p['Gun'].values():
            try: x = dev.get(int(g))
            except (TypeError, ValueError): continue
            if not isinstance(x, dict) or not isinstance(x.get('Bullet'), dict): continue
            for s in x['Bullet'].values():
                if not isinstance(s, dict): continue
                try: bb = bul.get(int(s.get('Bullet', 0) or 0), {})
                except (TypeError, ValueError): continue
                if isinstance(bb, dict) and bb.get('Type') == 'Artillery':
                    try: best = max(best, float(bb.get('Range') or 0))
                    except (TypeError, ValueError): pass
    return best


def _recon(rt):
    """{recon class: (sight, radar)} from reconclasses ArcadeTable GUIRange (RawType 0 vision, 1 radar)"""
    out = {}
    for k, v in rt.items():
        if not isinstance(k, float) or not isinstance(v, dict): continue
        sight = radar = 0.0
        det = v.get('Details') or {}
        for obs in (det.values() if isinstance(det, dict) else []):
            if not isinstance(obs, dict): continue
            for r in lua_list(obs.get('GUIRange')):
                if not isinstance(r, dict) or not isinstance(r.get('Range'), float): continue
                if r.get('RawType') == 1.0: radar = max(radar, r['Range'])
                elif r.get('RawType') == 0.0: sight = max(sight, r['Range'])
        out[int(k)] = (sight, radar)
    return out


def own_tmp(cp): return cp.with_suffix('.%d_%d.tmp' % (os.getpid(), threading.get_ident()))


def save_cache(cp, data, **kw):
    """whole or not at all, also when several runs write the same cache at once: each has a temporary file of its own"""
    tmp = own_tmp(cp)
    with open(tmp, 'w', encoding='utf-8') as f: json.dump(data, f, **kw)
    for wait in [0.05] * 100 + [None]:          # Windows refuses the replace while another run reads or replaces the file at that moment
        try: os.replace(tmp, cp); return
        except PermissionError:
            if wait is None: os.remove(tmp); raise
            time.sleep(wait)


# tables the game loads after vehicleclasses.lua: rows P(id, "Field", value) / V(id, "Field", value) over the fields of a class. Without them a plane flies 1.6 times and a
# landing craft 2.5 times as fast here as in the game (25.12.2026: raids that turned for home before they arrived were never seen offline)
OVERRIDES = ['scripts/datatables/autoload/zz_one_mode_planes.lua', 'scripts/datatables/autoload/zz_realism_speeds.lua']


def speed_overrides(texts):
    """{(class id, field): value} for the speeds, the later file wins"""
    return {(int(i), k): float(v) for t in texts for i, k, v in re.findall(r'(?m)^\s*[PV]\((\d+),\s*"(MaxSpeed|MaxSpd|TravelSpeed)",\s*([-\d.]+)\)', t)}


def classes(verbose=False):
    """{class id (str): dict(id, enum, kind (ship|plane|fort|ground|other), type, name, length, width, speed, race, unlock, carrier_based,
    gun_game, gun_new, gun, radar, sight)}; cached in cache/classes.json (key = game file sizes / times)"""
    srcs = [ENUMS, VC, BUL, DEV, REC] + OVERRIDES
    key = _srcs_key(srcs) + '|v4|' + str((DATA / 'gun_new.json').stat().st_size if (DATA / 'gun_new.json').exists() else 0)
    cp = CACHE / 'classes.json'
    if cp.exists():
        try:
            d = json.load(open(cp, encoding='utf-8'))
            if d.get('key') == key: return d['classes']
        except (ValueError, OSError): pass
    if verbose: print('mklib: reading class tables (once; cached in %s)' % cp, file=sys.stderr)
    en = enums()
    veh = lua_load(game_path(VC)).get('VehicleClass', {})
    bul = {int(k): v for k, v in lua_load(game_path(BUL)).get('ArcadeTable', {}).items() if isinstance(k, float)}
    dev = {int(k): v for k, v in lua_load(game_path(DEV)).get('ArcadeTable', {}).items() if isinstance(k, float)}
    rec = _recon(lua_load(game_path(REC)).get('ArcadeTable', {}))
    gn = json.load(open(DATA / 'gun_new.json', encoding='utf-8'))['classes'] if (DATA / 'gun_new.json').exists() else {}
    names = {}
    for enum_name, kind in (('ShipClasses', 'ship'), ('PlaneClasses', 'plane'), ('LandFortClasses', 'fort'), ('LandVehicleClasses', 'ground'),
                            ('AirFieldClasses', 'base'), ('ShipyardClasses', 'base')):
        for n, i in en.get(enum_name, {}).items():
            names.setdefault(i, (n, kind))
    out = {}
    fast = speed_overrides([read_text(p) for p in map(game_path, OVERRIDES) if p])
    for k, v in veh.items():
        if not isinstance(k, float) or not isinstance(v, dict): continue
        i = int(k)
        for field in ('MaxSpeed', 'MaxSpd', 'TravelSpeed'):
            if (i, field) in fast and field in v: v[field] = fast[i, field]
        en_name, kind = names.get(i, (None, 'other'))
        f = lambda key, d=0.0: float(v.get(key)) if isinstance(v.get(key), float) else d
        typ = v.get('Type') if isinstance(v.get('Type'), str) else None
        if typ in PLANE_TYPES: kind = 'plane'
        elif typ in SHIP_TYPES: kind = 'ship'
        g = _gun(v, bul, dev)
        sight, radar = rec.get(int(f('ReconClass', -1)), (0.0, 0.0))
        gnew = gn.get(en_name, {}).get('gun_new') if en_name else None
        out[str(i)] = dict(id=i, enum=en_name, kind=kind, type=typ, name=v.get('Name') if isinstance(v.get('Name'), str) else v.get('Comment'),
                           length=f('Length', 100.0), width=f('Width', 12.0), speed=f('MaxSpeed', f('MaxSpd')), travel=f('TravelSpeed'), race=int(f('Race', 0)),
                           unlock=v.get('Unlock') is True, carrier_based=v.get('CarrierBased') is True,
                           gun_game=g, gun_new=gnew, gun=float(gnew) if gnew else g, sight=sight, radar=radar)
    CACHE.mkdir(parents=True, exist_ok=True)
    save_cache(cp, dict(key=key, classes=out), separators=(',', ':'))
    return out


class Classes:
    """lookup by id or by enum name (ShipClasses / PlaneClasses / LandFortClasses member)"""

    def __init__(s, verbose=False):
        s.by_id = classes(verbose)
        s.en = enums()
        s.by_enum = {}
        for enum_name in ('ShipClasses', 'PlaneClasses', 'LandFortClasses', 'LandVehicleClasses', 'AirFieldClasses', 'ShipyardClasses'):
            for n, i in s.en.get(enum_name, {}).items():
                s.by_enum.setdefault((enum_name, n), i)

    def get(s, cid):
        return s.by_id.get(str(cid)) if cid is not None else None

    def id_of(s, enum_name, member):
        if member is None: return None
        i = s.by_enum.get((enum_name, member))
        if i is None:
            low = member.lower()
            for (e, n), j in s.by_enum.items():
                if e == enum_name and n.lower() == low: return j
        return i


@functools.lru_cache(maxsize=1)
def unitlib_ids():
    p = game_path(UNITLIB)
    if not p: return frozenset()
    return frozenset(int(x) for x in re.findall(r'\["VehicleClass"\]\s*=\s*(\d+)', re.sub(r'--[^\n]*', '', read_text(p))))


# ----------------------------------------------------------------------------------------------- missiontree
def _norm_list(t):
    out = []
    for x in lua_list(t):
        if isinstance(x, float): out.append(int(x))
        elif isinstance(x, str) and re.match(r'^\s*-?\d+\s*$', x): out.append(int(x))
    return out


@functools.lru_cache(maxsize=1)
def mission_tree():
    """single-player missions of missiontree.lua MissionTree["missionGroups"]: list of dict(group, id, name, scene (game-relative .scn, real case or
    as written), scene_id, date, sides {japanese|allied: dict(allunitsid, allunitsnum, changeables, allunitslockid, allunitslocknum, primary,
    secondary, hidden)}); cached in cache/missiontree.json"""
    key = _srcs_key([MTREE]) + '|v2'
    cp = CACHE / 'missiontree.json'
    if cp.exists():
        try:
            d = json.load(open(cp, encoding='utf-8'))
            if d.get('key') == key: return d['missions']
        except (ValueError, OSError): pass
    env = lua_load(game_path(MTREE), {'DoFile': lambda *a: None})
    mt = env.get('MissionTree', {})
    out = []
    for g in lua_list(mt.get('missionGroups') if isinstance(mt, dict) else {}):
        if not isinstance(g, dict): continue
        for m in lua_list(g.get('missions')):
            if not isinstance(m, dict) or not isinstance(m.get('sceneFile'), str): continue
            sf = m['sceneFile'].replace('\\', '/')
            sides = {}
            for sd in ('japanese', 'allied'):
                b = m.get(sd)
                if not isinstance(b, dict): continue
                sides[sd] = dict(allunitsid=_norm_list(b.get('allunitsid')), allunitsnum=_norm_list(b.get('allunitsnum')),
                                 changeables=_norm_list(b.get('changeables')), allunitslockid=_norm_list(b.get('allunitslockid')),
                                 allunitslocknum=_norm_list(b.get('allunitslocknum')),
                                 primary=[x for x in lua_list(b.get('primaryObjectives')) if isinstance(x, str)],
                                 secondary=[x for x in lua_list(b.get('secondaryObjectives')) if isinstance(x, str)],
                                 hidden=[x for x in lua_list(b.get('hiddenObjectives')) if isinstance(x, str)])
            sid = re.sub(r'(?i)^.*?universe/scenes/missions/', '', sf)
            sid = re.sub(r'(?i)\.scn$', '', sid)
            date = [int(x) for x in lua_list(m.get('date')) if isinstance(x, float)]
            out.append(dict(group=g.get('groupName'), id=m.get('id'), name=m.get('name'), scene=sf, scene_id=sid, date=date, sides=sides))
    CACHE.mkdir(parents=True, exist_ok=True)
    save_cache(cp, dict(key=key, missions=out), separators=(',', ':'))
    return out


def tree_entry(scene_id):
    s = scene_id.lower()
    for m in mission_tree():
        if m['scene_id'].lower() == s: return m
    return None


def scene_file(scene_id):
    """game path of universe/scenes/missions/<scene_id>.scn (case-insensitive)"""
    return game_path('universe/scenes/missions/' + scene_id + '.scn')


def canon_id(scene_id):
    """scene id in the real case of the files on disk ('IJN/ijn_20_fiji' -> 'ijn/ijn_20_fiji')"""
    p = scene_file(scene_id)
    if not p: return scene_id
    return re.sub(r'(?i)^.*?universe/scenes/missions/', '', Path(p).as_posix())[:-4]


def file_id(scene_id):
    return scene_id.replace('/', '__')


# ----------------------------------------------------------------------------------------------- mission Lua helpers
def lua_strip(src):
    """source with comments blanked (line numbers kept; strings kept)"""
    out = []
    i, n = 0, len(src)
    while i < n:
        c = src[i]
        if c == '-' and src.startswith('--', i):
            if _LB.match(src, i + 2):
                e = _long_end(src, i + 2)
                out.append(re.sub(r'[^\n]', ' ', src[i:e])); i = e; continue
            e = src.find('\n', i)
            e = n if e < 0 else e
            out.append(' ' * (e - i)); i = e; continue
        if c in '"\'':
            j = i + 1
            while j < n and src[j] != c and src[j] != '\n':
                j += 2 if src[j] == '\\' else 1
            out.append(src[i:j + 1]); i = j + 1; continue
        if c == '[' and _LB.match(src, i):
            e = _long_end(src, i)
            out.append(src[i:e]); i = e; continue
        out.append(c); i += 1
    return ''.join(out)


FUNC_RX = re.compile(r'^\s*(?:local\s+)?function\s+([\w.:]+)\s*\(([^)]*)\)', re.M)


def lua_functions(code):
    """{name: (first line, last line)} of top-level functions (1-based lines), by keyword depth counting"""
    lines = code.split('\n')
    out = {}
    cur, start, depth = None, 0, 0
    kw = re.compile(r'\b(function|if|do|repeat|end|until)\b')
    for n, l in enumerate(lines, 1):
        s = re.sub(r'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'', '""', l)
        if cur is None:
            m = re.match(r'^\s*(?:local\s+)?function\s+([\w.:]+)', s)
            if m:
                cur, start, depth = m.group(1), n, 0
            else:
                continue
        for t in kw.findall(s):
            if t in ('function', 'if', 'do', 'repeat'): depth += 1
            else: depth -= 1
        # `for ... do` / `while ... do`: the do counts; `elseif` is not matched (\bif\b does not match elseif)
        if depth <= 0:
            out[cur] = (start, n); cur = None
    if cur: out[cur] = (start, len(lines))
    return out


def func_at(funcs, line):
    for f, (a, b) in funcs.items():
        if a <= line <= b: return f
    return None


KW_RX = re.compile(r'\b(if|then|elseif|else|end|for|while|do|function|repeat|until)\b')
STR_RX = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'')


class LuaScript:
    """light static view of a mission script: functions, block conditions per line, tables of entities, call graph.
    Line numbers are 1-based (as `src: lua:<line>`)."""
    OWNER = r'(?:Mission|this)'

    def __init__(s, path=None, text=None):
        s.path = path
        s.src = text if text is not None else (read_text(path) if path else '')
        s.code = lua_strip(s.src)
        s.lines = s.code.split('\n')
        s.funcs = lua_functions(s.code)
        s.conds = s._conditions()

    # -- per-line enclosing conditions
    def _conditions(s):
        out = [None] * (len(s.lines) + 2)
        stack = []                                       # [kind, cond, line]
        pending_do = 0
        pending_if = None                                # (cond text so far, line) of an `if` whose `then` is on a later line
        for n, raw in enumerate(s.lines, 1):
            l = STR_RX.sub(lambda m: '"' + 'x' * max(0, len(m.group(0)) - 2) + '"', raw)
            pos = 0
            for m in KW_RX.finditer(l):
                k = m.group(1)
                if pending_if is not None and k != 'then':
                    pass
                if k == 'if':
                    pending_if = ['if', m.end(), n]
                elif k == 'elseif':
                    pending_if = ['elseif', m.end(), n]
                elif k == 'then' and pending_if is not None:
                    kind, st, ln = pending_if
                    cond = (raw[st:m.start()] if ln == n else raw[st:] if False else raw[:m.start()]).strip()
                    if ln == n: cond = raw[st:m.start()].strip()
                    cond = re.sub(r'\s+', ' ', cond)
                    if kind == 'if': stack.append(['if', cond, ln])
                    elif stack and stack[-1][0] == 'if': stack[-1][1] = cond; stack[-1][2] = ln
                    pending_if = None
                elif k == 'else':
                    if stack and stack[-1][0] == 'if': stack[-1][1] = 'not (%s)' % stack[-1][1]
                elif k in ('for', 'while'):
                    stack.append([k, raw[m.end():].split(' do')[0].strip(), n]); pending_do += 1
                elif k == 'do':
                    if pending_do: pending_do -= 1
                    else: stack.append(['do', '', n])
                elif k in ('function', 'repeat'):
                    stack.append([k, '', n])
                elif k in ('end', 'until'):
                    if stack: stack.pop()
            out[n] = [(c[1], c[2]) for c in stack if c[0] == 'if']
            out[n] = out[n] if out[n] else []
            if pending_if is not None and pending_if[2] == n and pending_if[0] in ('if', 'elseif'):
                pending_if[1] = 0                         # continued on the next line(s): take the whole text up to `then`
        return out

    def cond_at(s, line):
        """[(condition text, line)] of the if-blocks around a line (outermost first)"""
        return s.conds[line] if 0 < line < len(s.conds) and s.conds[line] else []

    def func_at(s, line):
        return func_at(s.funcs, line)

    def body(s, f):
        a, b = s.funcs[f]
        return a, b, s.lines[a - 1:b]

    def finditer(s, rx, flags=0):
        """(line, match) over the comment-free code"""
        rx = re.compile(rx, flags) if isinstance(rx, str) else rx
        starts = [0]
        for l in s.lines: starts.append(starts[-1] + len(l) + 1)
        import bisect
        for m in rx.finditer(s.code):
            yield bisect.bisect_right(starts, m.start()), m

    # -- entity names the script uses
    def entity_refs(s):
        """{name: [lines]} of FindEntity / luaFindHidden / GenerateObject string arguments"""
        out = collections.defaultdict(list)
        for ln, m in s.finditer(r'\b(?:FindEntity|luaFindHidden|GenerateObject|luaFindEntity)\s*\(\s*"([^"]+)"'):
            out[m.group(1)].append(ln)
        return out

    # -- tables of entities
    def tables(s):
        """{table: dict(line, members [names], hidden [names], union [tables], params)} for Mission.X / this.X tables, in definition order"""
        T = collections.OrderedDict()
        O = s.OWNER

        def tab(name, ln):
            if name not in T: T[name] = dict(line=ln, members=[], hidden=[], union=[], filled_from=[])
            return T[name]
        for ln, m in s.finditer(r'\b%s\.(\w+)\s*=\s*\{' % O):
            t = tab(m.group(1), ln)
            # inline members
            depth, i = 0, m.end() - 1
            j = i
            while j < len(s.code):
                c = s.code[j]
                if c == '{': depth += 1
                elif c == '}':
                    depth -= 1
                    if depth == 0: break
                j += 1
            inner = s.code[i:j]
            if len(inner) < 20000:
                for mm in re.finditer(r'\b(FindEntity|luaFindHidden)\s*\(\s*"([^"]+)"\s*\)', inner):
                    if mm.group(2) not in t['members']:
                        t['members'].append(mm.group(2))
                        if mm.group(1) == 'luaFindHidden': t['hidden'].append(mm.group(2))
        for ln, m in s.finditer(r'table\.insert\s*\(\s*%s\.(\w+)\s*,\s*(FindEntity|luaFindHidden)\s*\(\s*"([^"]+)"\s*\)\s*\)' % O):
            t = tab(m.group(1), ln)
            if m.group(3) not in t['members']:
                t['members'].append(m.group(3))
                if m.group(2) == 'luaFindHidden': t['hidden'].append(m.group(3))
        for ln, m in s.finditer(r'\b%s\.(\w+)\s*=\s*luaSumTables\w*\s*\(([^)]*)\)' % O):
            t = tab(m.group(1), ln)
            t['union'] = re.findall(r'%s\.(\w+)' % O, m.group(2))
        # table.insert(Mission.T, unit) inside `for _, unit in pairs(Mission.S)` -> T filled from S (with a class type filter if any)
        for ln, m in s.finditer(r'table\.insert\s*\(\s*%s\.(\w+)\s*,\s*(\w+)\s*\)' % O):
            var = m.group(2)
            src = s.loop_source(ln, var)
            if src:
                filt = None
                for c, _ in s.cond_at(ln):
                    fm = re.search(r'Class\.Type\s*==\s*"(\w+)"', c)
                    if fm: filt = fm.group(1)
                tab(m.group(1), ln)['filled_from'].append((src, filt, ln))
        return T

    def loop_source(s, line, var):
        """the Mission.X (or parameter name) a loop variable `var` iterates at this line, by the nearest `for _, var in pairs(...)` above it"""
        f = s.func_at(line)
        a = s.funcs[f][0] if f else 1
        for n in range(line, a - 1, -1):
            l = s.lines[n - 1]
            m = re.search(r'\bfor\s+\w+\s*,\s*%s\s+in\s+i?pairs\s*\(\s*(?:(?:Mission|this)\.(\w+)|(\w+))\s*\)' % re.escape(var), l)
            if m: return ('T', m.group(1)) if m.group(1) else ('P', m.group(2), f)
            m = re.search(r'\blocal\s+%s\s*=\s*(?:Mission|this)\.(\w+)\s*\[' % re.escape(var), l)
            if m: return ('T', m.group(1))
        return None

    def params(s, f):
        a = s.funcs[f][0]
        m = re.search(r'function\s+[\w.:]+\s*\(([^)]*)\)', s.lines[a - 1])
        return [p.strip() for p in m.group(1).split(',')] if m and m.group(1).strip() else []

    def call_args(s, f):
        """[(line, [arg texts])] of every call of function f"""
        out = []
        for ln, m in s.finditer(r'(?<![\w.:])%s\s*\(' % re.escape(f)):
            if s.funcs.get(f, (0, 0))[0] == ln: continue
            i = m.end(); depth = 1; j = i
            while j < len(s.code) and depth:
                if s.code[j] == '(': depth += 1
                elif s.code[j] == ')': depth -= 1
                j += 1
            args, cur, d = [], '', 0
            for c in s.code[i:j - 1]:
                if c in '({[': d += 1
                elif c in ')}]': d -= 1
                if c == ',' and d == 0: args.append(cur.strip()); cur = ''
                else: cur += c
            if cur.strip(): args.append(cur.strip())
            out.append((ln, args))
        return out

    # -- call graph: how each function is reached
    def edges(s):
        """[(caller, callee, how, delay s or None, line, conditions)]; how = call | delay | callback | listener"""
        out = []
        names = [f for f in s.funcs if re.match(r'^\w+$', f)]
        if not names: return out
        rx = re.compile(r'(?<![\w.:"])(%s)\b' % '|'.join(re.escape(f) for f in sorted(names, key=len, reverse=True)))
        rx_str = re.compile(r'"(%s)"' % '|'.join(re.escape(f) for f in names))
        for g, (a, b) in s.funcs.items():
            for n in range(a + 1, b + 1):
                l = s.lines[n - 1]
                for m in list(rx.finditer(l)) + list(rx_str.finditer(l)):
                    f = m.group(1)
                    if f == g and not re.search(r'luaDelay\s*\(\s*%s\b' % re.escape(f), l): continue
                    rest = l[m.end():]
                    before = l[:m.start()]
                    d = None
                    dm = re.search(r'luaDelay\s*\(\s*"?%s"?\s*,\s*([\w.]+)' % re.escape(f), l)
                    if dm:
                        how = 'delay'
                        try: d = float(dm.group(1))
                        except ValueError: d = None
                    elif re.search(r'Blackout\s*\([^,]*,\s*"%s"\s*,\s*([\d.]+)' % re.escape(f), l):
                        how = 'delay'; d = float(re.search(r'Blackout\s*\([^,]*,\s*"%s"\s*,\s*([\d.]+)' % re.escape(f), l).group(1))
                    elif m.re is rx and re.match(r'\s*\(', rest):
                        how = 'call'
                    else:
                        how = 'callback'
                        ctx = '\n'.join(s.lines[max(a, n - 8) - 1:n])
                        if 'AddListener' in ctx: how = 'listener'
                    out.append((g, f, how, d, n, s.cond_at(n)))
        return out
