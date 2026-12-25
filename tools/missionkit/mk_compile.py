#!/usr/bin/env python3
"""mk_compile.py - missionkit compiler: a mission description (missions/<id>.json, format missionkit/1) -> game-ready overlay files.

  python -B tools/missionkit/mk_compile.py missions/ijn_20_fiji.json --out DIR [--src STAGE_DIR] [--check] [--keep]

Reads the original scene / nav / script from --src STAGE_DIR/overlay when that has them (case-insensitive), else from the game
(BSP_GAME, default C:/BSP/BSP_Source/out/game). Deterministic: the same inputs give byte-identical outputs. Writes into DIR:
  overlay/<scene>.scn         the source scene with only the intended entity blocks changed: localframe of moved / re-headed units, Hidden of
                              hidden / unhidden units, cloned blocks for "copy_of" units, removed blocks, new paths (and edited path points),
                              the border; every other byte as the source
  overlay/<scene>.nav         copy of the source .nav
  overlay/<script>.lua        = generated header + runtime/mk_stages.lua (inlined: no DoFile path to get wrong on any platform) + the MK data
                              table made from the JSON + lua/<script>.lua with every NMT English text replaced by its lockit key
                              ("missionglobals.<key>", English kept as a comment)
  overlay/lockit/englishauthentic.lan, bsp_ja / bsp_zh_tw / bsp_th / bsp_vi .lan   the source tables + the JSON's strings (Thai: '|' word
                              breaks -> U+200B, clusters -> the loc layer's Private Use codes); overlay/fonts/bsp_<x>/* rebuilt only when a
                              language atlas lacks a glyph a new text needs (tools/loc/fonts.py, as the newmis layer does)
  files.tsv                   every new / edited file (path, layer, replaces a game file, kind, sha1)
  changes.tsv                 every entity / path / text change (what, name, before, after)
  unitsel/<tree id>.tsv       designated / changeable rows of the player's side (class, count, units) + unitsel/<tree id>_missiontree.lua
                              (allunitsid / allunitsnum / changeables lines for the missiontree side block): what tools/unitsel must read
  flight/mkt_head.lua         the MKT table the flight tail (flights/mk_tail.lua) needs: think function, own / foe / transports / bases names
  loc_report/thai_clusters.tsv, mk_loc_rows/<lang>.tsv   (Thai cluster table used; rows for the loc pipeline so a later loc build keeps them)
--check: compile into a temporary folder and run the checks with their plants (each plant must be caught); without --check the checks run
on DIR (no plants). Checks:
  C1 the compiled Lua parses in the game's own Lua VM (mk_mock.lua_vm) and passes a token / block check                 plant lua_syntax
  C2 every entity the compiled Lua names (FindEntity / luaFindHidden / GenerateObject literals, MK groups / paths / objective targets)
     exists in the compiled scene; wave and luaFindHidden units are hidden there, start-group units are visible            plant missing_entity
  C3 MK: every rule of the JSON ("rules" -> MK.rules) is read by the script and the other way round (plant unknown_rule); stages 1..N, start / end / wave conditions refer to existing stages, every wave group exists, spawns once and is hidden, objectives
     referenced exist and are added, luaObj_* calls name defined objectives, Mission fields of "when" expressions are set by the script,
     MK_Start / MK_Tick / MK_End(true|false) and a win and a loss call exist                                              plants bad_wave, unknown_field
     pace / quiet / checkpoint / effects: known pace, numbers in range, checkpoints 1..N ascending on an own script with the hooks save and load,
     nothing of the game's checkpoint system called by the script itself, apply functions defined   plants bad_quiet, checkpoint_order, no_load_hook, no_apply
  C4 every lockit key the compiled Lua uses has its English record (= JSON en = NMT English) and a record in the 4 language files (= JSON
     text, Thai encoded), every character in both atlases of its language                                                plants no_translation, english_changed
  C5 the compiled scene parses, has the source's entities (+ clones / new paths - removed), and differs from the source only in the
     intended lines of the intended blocks                                                                             plants stray_edit, frame_not_written
  C6 placement and rules: units on water (heightmap, when the readers are there), inside the border and the nav grid, no enemy (ship or armed
     base) within 1.15 x the longer gun range of a visible start unit, planes that attack a target head for it (30 deg), carriers carry only
     carrier-capable planes (tools/airgroup data), new path points on water                                               plants on_land (open sea: off_map), in_range
  C7 unit_select of the JSON = the player's units of the compiled scene (class, count)                                    plant count_shift
"""
import importlib.util
import argparse, glob, hashlib, json, math, os, re, shutil, subprocess, sys, tempfile, unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)
import mk_script
REPO = os.path.dirname(os.path.dirname(HERE))
GAME = (os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game').replace('\\', '/')
LAYER = 'missionkit'
EN_LAN = 'lockit/englishauthentic.lan'
GROUP = 'missionglobals'
WORLD_DIRS = [os.environ.get('BSP_WORLD_TOOLS') or '', 'C:/BSP/Battlestation Pacifics/MOD/docs/proposals/scale_ranges/world']
LOC_DIRS = [os.environ.get('BSP_LOC_TOOLS') or '', os.path.join(REPO, 'tools', 'loc'), 'C:/BSP/w/loc/tools/loc', 'C:/BSP/BSP_Source/tools/loc']
AIRGROUP_INC = [os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes', 'airgroup_data.inc'), 'C:/BSP/w/unitsel/src/x64/clean/own/planes/airgroup_data.inc']
# land-only planes when no airgroup table is found (G4M, B-17, B-24, B-25, B-29, J7W, Ki-43/44/61/84, P-38/39/40/47/51, PBY, H8K ...)
LAND_ONLY = {'Betty', 'FlyingFortress', 'Liberator', 'Mitchell', 'Superfortress', 'Shinden', 'Oscar', 'Tojo', 'Tony', 'Frank', 'Lightning',
             'Airacobra', 'Warhawk', 'Thunderbolt', 'Mustang', 'Catalina', 'Emily', 'Nell', 'Peggy', 'Lily'}
MARGIN = 1.15
LANGS_FALLBACK = [('ja', 'bsp_ja', ''), ('zh-TW', 'bsp_zh_tw', ''), ('th', 'bsp_th', ''), ('vi', 'bsp_vi', '')]


# ---------------------------------------------------------------- optional readers
def _try_import(dirs, name):
    for d in dirs:
        if d and os.path.isdir(d) and os.path.exists(os.path.join(d, name + '.py')):
            if d not in sys.path: sys.path.insert(0, d)
            try:
                m = sys.modules.get(name)                                   # several tools have a layer.py: the one of THIS folder is wanted, whatever was imported before
                if m is None or os.path.dirname(os.path.abspath(m.__file__ or '')) != os.path.abspath(d):
                    spec = importlib.util.spec_from_file_location('loc_' + name if m else name, os.path.join(d, name + '.py')); m = importlib.util.module_from_spec(spec); sys.modules[spec.name] = m; spec.loader.exec_module(m)
                return m
            except Exception as e:                                          # numpy / PIL missing: the part that needs it says "not run"
                print('note: %s from %s not usable: %s' % (name, d, e))
                return None
    return None


_LOC = {}
def loc():
    """the loc tools (lan, fonts, layout, layer) or {} pieces that are missing"""
    if not _LOC:
        _LOC['lan'] = _try_import(LOC_DIRS, 'lan')
        _LOC['fonts'] = _try_import(LOC_DIRS, 'fonts')
        _LOC['layout'] = _try_import(LOC_DIRS, 'layout')
        _LOC['layer'] = _try_import(LOC_DIRS, 'layer') if _LOC['fonts'] else None
    return _LOC


def langs():
    L = loc().get('layer')
    return list(L.LANGS) if L else LANGS_FALLBACK


# ---------------------------------------------------------------- files
_CASE = {}
def find(base, rel):
    """base/rel with every part matched case-insensitively (the game's file system ignores case); None when absent"""
    if not base: return None
    rel = rel.replace('\\', '/').strip('/')
    key = (base, rel.lower())
    if key in _CASE: return _CASE[key]
    cur = base
    for part in rel.split('/'):
        if not os.path.isdir(cur): cur = None; break
        hit = sorted(x for x in os.listdir(cur) if x.lower() == part.lower())
        if not hit: cur = None; break
        cur = os.path.join(cur, hit[0])
    _CASE[key] = cur if cur and os.path.isfile(cur) else None
    return _CASE[key]


def source(rel, src):
    """(path, from 'src'|'game') of a file the compile reads"""
    p = find(os.path.join(src, 'overlay'), rel) if src else None
    if p: return p, 'src'
    p = find(GAME, rel)
    return (p, 'game') if p else (None, None)


def game_rel(rel):
    """rel with the game's own spelling of the existing parts (so the overlay file replaces exactly that file)"""
    p = find(GAME, rel)
    if not p: return rel
    return os.path.relpath(p, GAME).replace('\\', '/')


def rd_bytes(p): return open(p, 'rb').read()
def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, data):
    os.makedirs(os.path.dirname(p) or '.', exist_ok=True)
    open(p, 'wb').write(data.encode('latin-1') if isinstance(data, str) else data)
def sha1(b): return hashlib.sha1(b).hexdigest()


# ---------------------------------------------------------------- scene
ENT = re.compile(r'^(\s*)entity "([^"]*)" \((\w+)\)')
PROP = re.compile(r'^\s*(\w+) = (\w+) (.*?)\s*;\s*$')
NUM = r'-?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?'


def mat_mul(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def parse_scene(text):
    lines = text.split('\n')
    ents, stack, depth = [], [], 0
    hdr = {}
    for n, l in enumerate(lines):
        m = ENT.match(l)
        opens, closes = l.count('{'), l.count('}')
        if m:
            while stack and stack[-1]['depth'] >= depth: stack.pop()
            e = dict(i=len(ents), name=m.group(2), kind=m.group(3), line=n, depth=depth, parent=stack[-1]['i'] if stack else None,
                     fline=None, frame=None, hline=None, propline=None, end=None, props={}, points=[])
            ents.append(e); stack.append(e)
            depth += opens - closes
            if depth <= e['depth']: e['end'] = n; stack.pop()
            continue
        t = l.strip()
        if stack:
            e = stack[-1]
            if t.startswith('localframe') and e['fline'] is None and depth == e['depth'] + 1:
                f = [float(x) for x in re.findall(NUM, t[10:])]
                if len(f) >= 16:
                    e['frame'] = [f[0:4], f[4:8], f[8:12], f[12:16]]; e['fline'] = n
            elif t.startswith('properties') and e['propline'] is None and depth == e['depth'] + 1:
                e['propline'] = n
            elif depth == e['depth'] + 2:
                pm = PROP.match(l)
                if pm and pm.group(1) not in e['props']:
                    e['props'][pm.group(1)] = (pm.group(2), pm.group(3))
                    if pm.group(1) == 'Hidden': e['hline'] = n
            elif t.startswith('Pos = V3') and depth == e['depth'] + 4:
                f = [float(x) for x in re.findall(NUM, t[8:])]
                if len(f) >= 3: e['points'].append((f[0], f[1], f[2], n))
        else:
            pm = PROP.match(l)
            if pm: hdr.setdefault(pm.group(1), (n, pm.group(3)))
        depth += opens - closes
        while stack and depth <= stack[-1]['depth']:
            stack[-1]['end'] = n
            stack.pop()
    for e in ents:
        if e['frame'] is None: e['world'] = None; continue
        p = ents[e['parent']] if e['parent'] is not None else None
        e['world'] = e['frame'] if p is None or p.get('world') is None else mat_mul(e['frame'], p['world'])
    return dict(lines=lines, ents=ents, by={e['name']: e for e in ents}, hdr=hdr, depth_end=depth)


def pval(e, key, default=None):
    v = e['props'].get(key)
    if not v: return default
    t, s = v
    if t == 'E': return s.split(':')[-1].strip().strip('"').strip()
    if t == 'S': return s.strip('"')
    if t in ('F', 'I'):
        try: return float(s)
        except ValueError: return default
    if t == 'B': return s.strip() == 'true'
    return s


def side_of(e):
    p = pval(e, 'Party')
    if p in ('Allied', 'Japanese'): return p
    r = pval(e, 'Race')
    if r is None: return None
    return 'Japanese' if r == 'Japan' else 'Allied'


def pos_of(e):
    return None if e['world'] is None else (e['world'][3][0], e['world'][3][2])


def hdg_of(e):
    w = e['world']
    if w is None: return 0.0
    x, z = w[2][0], w[2][2]
    if abs(x) < 1e-9 and abs(z) < 1e-9: return 0.0
    return math.degrees(math.atan2(x, z)) % 360.0


def adiff(a, b):
    return abs((a - b + 180.0) % 360.0 - 180.0)


def path_world(e):
    out = []
    w = e['world']
    if w is None: return out
    for x, y, z, n in e['points']:
        out.append((x * w[0][0] + y * w[1][0] + z * w[2][0] + w[3][0], x * w[0][2] + y * w[1][2] + z * w[2][2] + w[3][2]))
    return out


SHIPKINDS = ('DestroyerGen', 'MotherShipGen', 'TBoatGen', 'SubmarineGen', 'LandingShipGen', 'CargoGen', 'CruiserGen', 'BattleShipGen')
PLANEKINDS = ('PlaneSquadronGen', 'PlaneGen')


def f4(v):
    s = '%.4f' % v
    return '0.0000' if s == '-0.0000' else s


def frame_line(old, x, z, hdg=None):
    """the localframe line with a new world position (and heading: rows X = (cos, 0, -sin), Y = up, Z = forward (sin, 0, cos))"""
    body = old.rstrip('\r')
    cr = '\r' if old.endswith('\r') else ''
    ind = body[:len(body) - len(body.lstrip())]
    end = ' ;' if body.rstrip().endswith(';') else ''
    toks = re.findall(NUM, body.strip()[10:])[:16]
    if hdg is not None:
        h = math.radians(hdg)
        c, s = math.cos(h), math.sin(h)
        rot = [c, 0.0, -s, 0.0, 0.0, 1.0, 0.0, 0.0, s, 0.0, c, 0.0]
        toks[:12] = [f4(v) for v in rot]
    toks[12], toks[14] = f4(x), f4(z)
    return ind + 'localframe ' + ' '.join(toks) + end + cr


PATH_BLOCK = '''entity "{name}" (Path) {{
  localframe 1.0000 0.0000 0.0000 0.0000 0.0000 1.0000 0.0000 0.0000 0.0000 0.0000 1.0000 0.0000 {x} 0.0000 {z} 1.0000 ;
  template "Path" ;

  properties (Common, Path, MultiEntity)  {{
    "MultiType" {{
    }}
    Party = E Party : Neutral  ;
    "PathPoints" {{
{points}    }}
  }}
}}'''


def path_block(name, pts):
    x0, z0 = pts[0]
    pp = ''.join('      "Point%02d" {\n        Pos = V3 %s 0.0000 %s ;\n      }\n' % (i, f4(x - x0), f4(z - z0)) for i, (x, z) in enumerate(pts))
    return PATH_BLOCK.format(name=name, x=f4(x0), z=f4(z0), points=pp).split('\n')


def compile_scene(m, text):
    """(new text, changes [(what, name, before, after)], intended {entity name: set of line kinds}, added names, removed names)"""
    sc = parse_scene(text)
    lines = list(sc['lines'])
    repl, ins_after, drop = {}, {}, set()
    changes, intended, added, removed = [], {}, [], []
    clones = []
    for u in m.get('units', []):
        n = u['name']
        e = sc['by'].get(n)
        if u.get('removed'):
            if e:
                drop.update(range(e['line'], e['end'] + 1)); removed.append(n); changes.append(('remove', n, '', ''))
            continue
        if e is None:
            if u.get('copy_of') and u['copy_of'] in sc['by']:
                clones.append(u); continue
            raise SystemExit('unit %s: not in the scene and no copy_of' % n)
        if e['world'] is None: continue
        if e['parent'] is not None:
            px, pz = pos_of(e)
            if abs(px - u['x']) > 1 or abs(pz - u['z']) > 1:
                raise SystemExit('unit %s is a child entity: moving it is not supported' % n)
            continue
        px, pz = pos_of(e); ph = hdg_of(e)
        move = math.hypot(px - u['x'], pz - u['z']) > 1.0
        turn = u.get('hdg') is not None and adiff(ph, u['hdg']) > 0.5
        if move or turn:
            repl[e['fline']] = frame_line(lines[e['fline']], u['x'], u['z'], u['hdg'] if turn else None)
            intended.setdefault(n, set()).add('localframe')
            changes.append(('move' if move else 'heading', n, '%.0f %.0f %.0f' % (px, pz, ph), '%.0f %.0f %.0f' % (u['x'], u['z'], u.get('hdg') or ph)))
        hid = bool(pval(e, 'Hidden', False))
        want = bool(u.get('hidden', False))
        if hid != want:
            if e['hline'] is not None:
                l = lines[e['hline']]
                repl[e['hline']] = re.sub(r'B\s+(true|false)', 'B ' + ('true' if want else 'false'), l, count=1)
            elif want:
                ref = lines[e['propline'] + 1] if e['propline'] is not None else ''
                cr = '\r' if ref.endswith('\r') else ''
                ins_after.setdefault(e['propline'], []).append('\tHidden = B true ;' + cr)
            intended.setdefault(n, set()).add('Hidden')
            changes.append(('hide' if want else 'unhide', n, str(hid).lower(), str(want).lower()))
    # existing paths whose points the JSON changes (same count, top-level)
    for p in m.get('paths', []):
        e = sc['by'].get(p['name'])
        if p.get('new') or e is None: continue
        wp = path_world(e)
        if len(wp) != len(p['points']): continue
        if all(math.hypot(a[0] - b[0], a[1] - b[1]) <= 1.0 for a, b in zip(wp, p['points'])): continue
        w = e['world']
        if e['parent'] is not None or abs(w[0][0] - 1) > 1e-6 or abs(w[2][2] - 1) > 1e-6: raise SystemExit('path %s: rotated / child path edit not supported' % p['name'])
        for (x, y, z, ln), (wx, wz) in zip(e['points'], p['points']):
            l = lines[ln]; cr = '\r' if l.endswith('\r') else ''
            ind = l[:len(l) - len(l.lstrip())]
            repl[ln] = ind + 'Pos = V3 %s %s %s ;' % (f4(wx - w[3][0]), f4(y), f4(wz - w[3][2])) + cr
        intended.setdefault(p['name'], set()).add('Pos')
        changes.append(('edit_path', p['name'], ' '.join('%.0f,%.0f' % q for q in wp), ' '.join('%.0f,%.0f' % tuple(q) for q in p['points'])))
    # border
    mp = m.get('map') or {}
    for key in ('BorderSizeX', 'BorderSizeY'):
        want = mp.get('border_x' if key.endswith('X') else 'border_y')
        if want and key in sc['hdr']:
            ln, v = sc['hdr'][key]
            have = float(re.findall(NUM, v)[0])
            if abs(have - want) > 0.5:
                repl[ln] = re.sub(r'F ' + NUM, 'F %.4f' % want, lines[ln], count=1)
                intended.setdefault('<header>', set()).add(key)
                changes.append(('border', key, '%.0f' % have, '%.0f' % want))
    # new blocks after the last top-level entity
    tops = [e for e in sc['ents'] if e['parent'] is None]
    last = max(e['end'] for e in tops)
    new = []
    for u in clones:
        e = sc['by'][u['copy_of']]
        blk = lines[e['line']:e['end'] + 1]
        blk = list(blk)
        blk[0] = blk[0].replace('entity "%s"' % e['name'], 'entity "%s"' % u['name'], 1)
        fl = e['fline'] - e['line']
        blk[fl] = frame_line(blk[fl], u['x'], u['z'], u.get('hdg'))
        hl = (e['hline'] - e['line']) if e['hline'] is not None else None
        if hl is not None:
            blk[hl] = re.sub(r'B\s+(true|false)', 'B ' + ('true' if u.get('hidden') else 'false'), blk[hl], count=1)
        elif u.get('hidden'):                                                     # the original has no Hidden line: a new one behind its properties' brace
            i = e['propline'] - e['line']; ref = blk[i + 1]
            blk.insert(i + 1, '\tHidden = B true ;' + ('\r' if ref.endswith('\r') else ''))
        new += blk; added.append(u['name']); changes.append(('clone', u['name'], u['copy_of'], '%.0f %.0f %.0f' % (u['x'], u['z'], u.get('hdg') or 0)))
    for p in m.get('paths', []):
        if p.get('new') and p['name'] not in sc['by']:
            new += path_block(p['name'], p['points']); added.append(p['name'])
            changes.append(('new_path', p['name'], '', ' '.join('%.0f,%.0f' % tuple(q) for q in p['points'])))
    if new:
        ins_after.setdefault(last, []).extend(new)
    out = []
    for i, l in enumerate(lines):
        if i in drop: continue
        out.append(repl.get(i, l))
        out.extend(ins_after.get(i, []))
    return '\n'.join(out), changes, intended, added, removed


# ---------------------------------------------------------------- Lua
NMT_LINE = re.compile(r'^(\t(\w+) = )"((?:[^"\\\n]|\\.)*)",[ \t]*$', re.M)


def nmt(text):
    a = re.search(r'^NMT = \{\n(.*?)^\}', text, re.S | re.M)
    if not a: return []
    return [(n, v) for _, n, v in NMT_LINE.findall(a.group(1))]


def key_of(m, name):
    return GROUP + '.' + m['mk']['key_prefix'] + name


def nmt_sub(m, text):
    a = re.search(r'^NMT = \{\n', text, re.M)
    if not a: return text
    b = text.index('\n}', a.end())
    body = NMT_LINE.sub(lambda x: x.group(0) if x.group(3).startswith(GROUP + '.') else '%s"%s",\t-- %s' % (x.group(1), key_of(m, x.group(2)), x.group(3)), text[a.end():b])
    return text[:a.end()] + body + text[b:]


class Raw(str):
    pass


def lua_str(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n') + '"'


def lua_val(v, ind=1):
    pad = '\t' * ind
    if isinstance(v, Raw): return str(v)
    if v is None: return 'nil'
    if isinstance(v, bool): return 'true' if v else 'false'
    if isinstance(v, int): return str(v)
    if isinstance(v, float): return ('%.3f' % v).rstrip('0').rstrip('.') if v != int(v) else str(int(v))
    if isinstance(v, str): return lua_str(v)
    if isinstance(v, (list, tuple)):
        if not v: return '{}'
        if all(not isinstance(x, (dict, list, tuple)) for x in v):
            return '{ ' + ', '.join(lua_val(x, ind) for x in v) + ' }'
        return '{\n' + ''.join(pad + lua_val(x, ind + 1) + ',\n' for x in v) + '\t' * (ind - 1) + '}'
    if isinstance(v, dict):
        if not v: return '{}'
        items = []
        for k in v:
            if v[k] is None: continue
            kk = k if re.match(r'^[A-Za-z_]\w*$', k) and k not in ('end', 'and', 'or', 'not', 'function', 'if', 'then', 'for', 'do', 'in', 'local', 'nil',
                                                                    'true', 'false', 'return', 'while', 'repeat', 'until', 'else', 'elseif', 'break') else '[%s]' % lua_str(k)
            items.append(pad + kk + ' = ' + lua_val(v[k], ind + 1) + ',\n')
        return '{\n' + ''.join(items) + '\t' * (ind - 1) + '}'
    raise TypeError(type(v))


def lua_cond(c):
    if c is None: return None
    out = {}
    if 'any' in c: out['any'] = [lua_cond(x) for x in c['any']]
    if 'all' in c: out['all'] = [lua_cond(x) for x in c['all']]
    if 'after' in c: out['after'] = int(c['after'])
    if 'delay' in c: out['delay'] = c['delay']
    if 't' in c and c['t'] is not None: out['t'] = c['t']
    if 'when' in c:
        out['when'] = Raw('function() return (%s) end' % c['when'])
        out['src'] = c['when']
    return out


def text_key(m, k):
    if not k: return None
    return k if k.startswith(GROUP + '.') else GROUP + '.' + k


def rules_of(m):
    """the numbers of the JSON's "rules" (without "fields", which is text for the reader): MK.rules in the compiled script"""
    return {k: v for k, v in (m.get('rules') or {}).items() if k != 'fields'}


def uses_pace(m): return any(s.get('pace') or s.get('quiet') for s in m.get('stages', []))
def uses_checkpoints(m): return any(s.get('checkpoint') is not None for s in m.get('stages', []))


def cp_key(m):
    """what a saved checkpoint depends on: a save of a mission with other groups, stages, orders, waves or effects is not loaded"""
    s = [[(g['id'], g['units']) for g in m.get('groups', [])], [(e['id'], e.get('when_dead'), e.get('count_dead')) for e in m.get('effects') or []],
         [(s['n'], s.get('checkpoint'), [w['group'] for w in s.get('waves', [])], [(o.get('group'), o.get('path'), o.get('follow')) for o in s.get('orders', [])]) for s in m.get('stages', [])]]
    return sha1(json.dumps(s).encode())[:10]


def mk_table(m, sc):
    """the MK data table (Lua source) from the JSON"""
    U = {u['name']: u for u in m['units']}
    P = {p['name']: p for p in m.get('paths', [])}
    groups = {}
    for g in m.get('groups', []):
        groups[g['id']] = {'side': g['side'], 'role': g.get('role'), 'leader': g['leader'], 'units': list(g['units']), 'spawn': g.get('spawn', 'start'),
                           'path': g.get('path'), 'mode': g.get('mode'), 'join': g.get('join'), 'hunt': True if g.get('hunt') else None,
                           'stage': g.get('stage')}
    ad = m['mk'].get('adapter')                                      # the mission adds and judges its own objectives
    objs = []
    for o in m.get('objectives', []) if not ad else []:
        objs.append({'level': o['level'], 'n': o['n'], 'id': o['id'], 'text': text_key(m, o['text']), 'targets': list(o.get('targets') or []),
                     'stage': o.get('stage'), 'score': o.get('score', 1000), 'add': o.get('add')})
    stages = []
    for s in m.get('stages', []):
        orders = []
        for o in s.get('orders', []):
            oo = {'group': o['group'], 'path': o.get('path'), 'mode': o.get('mode'), 'follow': o.get('follow'), 'offset': o.get('offset'),
                  'wait_for': o.get('wait_for'), 'margin': o.get('margin'), 'max_hold': o.get('max_hold'), 'text': text_key(m, o.get('text'))}
            if o.get('path') and o['path'] in P:
                oo['path_end'] = list(P[o['path']]['points'][-1])
            orders.append(oo)
        waves = []
        for w in s.get('waves', []):
            g = next((x for x in m['groups'] if x['id'] == w['group']), None)
            xs = [U[n] for n in (g['units'] if g else []) if n in U]
            ww = {'group': w['group'], 'side': w.get('side'), 'at': lua_cond(w.get('at')), 'text': text_key(m, w.get('text')),
                  'min_enemy_dist': w.get('min_enemy_dist'), 'max_delay': w.get('max_delay'), 'difficulty': w.get('difficulty'),
                  'on_spawn': w.get('on_spawn'), 'after_end': w.get('after_end')}
            if xs:
                ww['x'] = round(sum(u['x'] for u in xs) / len(xs)); ww['z'] = round(sum(u['z'] for u in xs) / len(xs))
            waves.append(ww)
        tx = s.get('texts') or {}
        stages.append({'n': s['n'], 'title': text_key(m, s.get('title')), 'start': lua_cond(s.get('start')), 'end': lua_cond(s.get('end')),
                       'objectives': [list((r.split('/')[0], int(r.split('/')[1]))) for r in (s.get('objectives', []) if not ad else [])],
                       'orders': orders, 'waves': waves,
                       'texts': {'start': text_key(m, tx.get('start')), 'extra': [text_key(m, k) for k in tx.get('extra', [])] or None},
                       'on_start': s.get('on_start'), 'on_end': s.get('on_end'),
                       'pace': s.get('pace'), 'quiet': s.get('quiet'), 'checkpoint': s.get('checkpoint'), 'call_off': s.get('call_off')})
    hk = m['mk'].get('hooks') or {}
    t = {'id': m['mk']['log_id'], 'source': m['id'], 'hooks': hk, 'groups': groups, 'objectives': objs, 'stages': stages}
    if rules_of(m): t['rules'] = rules_of(m)
    ef = m.get('effects') or []
    if ef: t['effects'] = [{k: e.get(k) for k in ('id', 'when_dead', 'count_dead', 'apply')} for e in ef]
    if ef or uses_pace(m): t['player'] = m['player_party']                       # a mission without the new fields has the MK table it always had
    if uses_checkpoints(m): t['cpkey'] = cp_key(m)
    return 'MK = ' + lua_val(t, 1) + '\n'


def subtitle_number(m):
    """the number of a released mission in the message map mkdlg (mk_stage.py message_map): its place among the released ones; 0 = not released"""
    ids = [x['tree_id'] for x in (json.load(open(p, encoding='utf-8')) for p in sorted(glob.glob(os.path.join(HERE, 'missions', '*.json')))) if x.get('format') == 'missionkit/1' and x.get('release')]
    return 1 + ids.index(m['tree_id']) if m.get('release') and m.get('tree_id') in ids else 0


def with_subtitles(m, text):
    """the script loads its subtitles. The number moves when a mission is added, so it is written here and not by hand: a script without the line gets one"""
    n = subtitle_number(m)
    if not n: return text
    call = '\tLoadMessageMap("mkdlg", %d)\t-- the subtitles of this mission (mk_compile.py); without it the player reads <missionglobals...>' % n
    out, k = re.subn(r'\tLoadMessageMap\("mkdlg", \d+\)[^\n]*', lambda x: call, text)
    return out if k else re.sub(r'(?m)^\tthis\.Party = SetParty\(this, PARTY_\w+\)[^\n]*\n', lambda x: x.group(0) + call + '\n', text, count=1)


def compile_lua(m, runtime_text, src_text, json_rel):
    head = ('-- ==== COMPILED by tools/missionkit/mk_compile.py from %s (%s): do not edit this file - edit the JSON or %s ====\n'
            % (json_rel, m.get('format'), m['mk'].get('script') or 'the source script'))
    if not m['mk'].get('runtime'): return src_text                               # data only: positions, paths, fleet; the script as it is
    src_text = with_subtitles(m, src_text)
    body = src_text.rstrip('\n') + '\n' if m['mk'].get('adapter') else nmt_sub(m, src_text)
    return head + runtime_text.rstrip('\n') + '\n\n-- ==== MK data (generated from the mission description) ====\n' + mk_table(m, None) + '\n' + body + adapter(m)


ADAPTER = '''
-- ==== missionkit adapter (mk.adapter in the JSON): the mission's own script above is unchanged; stages, waves, orders and texts run beside it ====
MKA = { think = %(think)s, won = luaMissionCompletedNew, lost = luaMissionFailedNew, last = -999 }
function %(think)s(this, msg)
	local r = MKA.think(this, msg)
	if not MKR.started and Mission and (%(ready)s) then MK_Start() end
	local t = MKR.now()
	if t - MKA.last >= 2 then MKA.last = t; MK_Tick() end
	return r
end
function luaMissionCompletedNew(...) MK_End(true); return MKA.won(...) end
function luaMissionFailedNew(...) MK_End(false); return MKA.lost(...) end
'''


def adapter(m):
    a = m['mk'].get('adapter')
    return ADAPTER % {'think': a['think'], 'ready': a.get('ready') or 'true'} if a else ''


# ---------------------------------------------------------------- lockit
def thai_table(src):
    """{cluster: PUA code} of the Thai atlas the game / stage uses: <src>/loc_report/thai_clusters.tsv, MK_THAI_TABLE, a stage whose Thai atlas
    is the game's (D:/BSP_work/*/data_*), else rebuilt from the game's bsp_th.lan + data/loc/th.tsv (same ids)"""
    lan = loc()['lan']
    cands = []
    if src: cands.append(os.path.join(src, 'loc_report', 'thai_clusters.tsv'))
    if os.environ.get('MK_THAI_TABLE'): cands.append(os.environ['MK_THAI_TABLE'])
    for p in cands:
        if p and os.path.exists(p):
            return {r['cluster']: int(r['code'], 16) for r in lan.read_tsv(p)}, p
    gfont = find(GAME, 'fonts/bsp_th/arial18.dat')
    if gfont:
        want = sha1(rd_bytes(gfont))
        for p in sorted(glob.glob('D:/BSP_work/*/data_*/loc_report/thai_clusters.tsv')):
            st = os.path.dirname(os.path.dirname(p))
            f = find(os.path.join(st, 'overlay'), 'fonts/bsp_th/arial18.dat')
            if f and sha1(rd_bytes(f)) == want:
                return {r['cluster']: int(r['code'], 16) for r in lan.read_tsv(p)}, p.replace('\\', '/')
    # rebuild from the game's records: align the clusters of each data/loc/th.tsv text with the codes of its record
    fonts, L = loc()['fonts'], loc()['layer']
    th_tsv = os.path.join(REPO, 'data', 'loc', 'th.tsv')
    glan = find(GAME, 'lockit/bsp_th.lan')
    table = {}
    if fonts and L and glan and os.path.exists(th_tsv):
        recs = dict(lan.read_lan(glan))
        for r in lan.read_tsv(th_tsv):
            enc = recs.get(r['id'])
            if not enc: continue
            t = L.thai_breaks(unicodedata.normalize('NFC', r['text']), '')
            pieces = fonts.thai_clusters(t)
            if len(pieces) != len(enc): continue
            for (pc, cl), ch in zip(pieces, enc):
                if cl and 0xE000 <= ord(ch) <= 0xF8FF: table.setdefault(pc, ord(ch))
        return table, 'rebuilt from game bsp_th.lan + data/loc/th.tsv'
    return {}, 'none'


def lang_text(code, t, table, en):
    """the text a language file holds: Thai with word breaks and cluster codes"""
    L, fonts = loc().get('layer'), loc().get('fonts')
    t = unicodedata.normalize('NFC', t)
    if code == 'th' and L and fonts:
        t = L.thai_breaks(t, en)
        nxt = max(table.values(), default=fonts.PUA0 - 1) + 1
        for piece, cl in fonts.thai_clusters(t):
            if cl and piece not in table:
                table[piece] = nxt; nxt += 1
        t = fonts.thai_encode(t, table)
    return t


def compile_lockit(m, src, out_ov, files, changes):
    """writes the 5 .lan files (+ atlases when needed); returns {code: {id: text}} expected and the font report"""
    lan = loc()['lan']
    if not lan: raise SystemExit('tools/loc/lan.py not found (BSP_LOC_TOOLS): cannot write the lockit records')
    strings = m.get('strings') or {}
    want_en = [(GROUP + '.' + k, strings[k]['en']) for k in sorted(strings)]
    expect = {'en': dict(want_en)}
    p, _ = source(EN_LAN, src)
    recs = lan.read_lan(p)
    have = {i: n for n, (i, _) in enumerate(recs)}
    for i, t in want_en:
        if i in have:
            if recs[have[i]][1] != t: changes.append(('text', i, recs[have[i]][1], t))
            recs[have[i]] = (i, t)
        else:
            recs.append((i, t)); have[i] = len(recs) - 1; changes.append(('text', i, '', t))
    wr(os.path.join(out_ov, EN_LAN), lan.lan_bytes(recs)); files[EN_LAN] = 'edit'
    table, tsrc = thai_table(src)
    n_table = len(table)
    fontrep = []
    for code, lanfile, _ in langs():
        rel = 'lockit/%s.lan' % lanfile
        p, _ = source(rel, src)
        recs = lan.read_lan(p) if p else []
        have = {i: n for n, (i, _) in enumerate(recs)}
        exp = {}
        for k in sorted(strings):
            i = GROUP + '.' + k
            t = strings[k].get(code, '')
            if not t or t == strings[k]['en']: continue
            t = lang_text(code, t, table, strings[k]['en'])
            exp[i] = t
            if i in have: recs[have[i]] = (i, t)
            else: recs.append((i, t)); have[i] = len(recs) - 1
        expect[code] = exp
        wr(os.path.join(out_ov, rel), lan.lan_bytes(recs)); files[rel] = 'edit'
        fontrep += atlases(code, lanfile, recs, src, out_ov, files, table if code == 'th' else None)
    if len(table) != n_table or tsrc.startswith('rebuilt'):
        lan.write_tsv(os.path.join(os.path.dirname(out_ov), 'loc_report', 'thai_clusters.tsv'), ['code', 'cluster'],
                      [{'code': '%04X' % c, 'cluster': k} for k, c in sorted(table.items(), key=lambda kv: kv[1])])
    for code, _, _ in langs():
        lan.write_tsv(os.path.join(os.path.dirname(out_ov), 'mk_loc_rows', code + '.tsv'), ['id', 'text'],
                      [{'id': GROUP + '.' + k, 'text': strings[k][code]} for k in sorted(strings) if strings[k].get(code)])
    return expect, {'thai_table': tsrc, 'thai_new': len(table) - n_table, 'fonts': fontrep}


def font_file(lanfile, fname, ext, src, out_ov):
    rel = 'fonts/%s/%s.%s' % (lanfile, fname, ext)
    p = os.path.join(out_ov, rel)
    if os.path.exists(p): return p
    return source(rel, src)[0]


def atlases(code, lanfile, recs, src, out_ov, files, table):
    """rebuild the two atlases of a language when its texts need a code they lack (fonts.build, as tools/newmis/layer.py)"""
    fonts, layout, L = loc().get('fonts'), loc().get('layout'), loc().get('layer')
    if not (fonts and layout and L): return [{'lang': code, 'note': 'atlas check not run (tools/loc fonts / layout not importable)'}]
    texts = ''.join(t for _, t in recs) + ''.join(L.lang_names().values())
    need = False
    for fname, upper in (('arial18', False), ('viper19', True)):
        d = font_file(lanfile, fname, 'dat', src, out_ov)
        if not d or layout.Font(d, None, 1.0, upper).missing_codes(texts): need = True
    if not need: return []
    rep = []
    chars = set(texts); chars |= {chr(layout.upper_latin(ord(c))) for c in chars}
    for fname in L.FONT_FILES:
        dat, tga, r = fonts.build(code, fname, os.path.join(GAME, 'fonts'), chars, table)
        wr(os.path.join(out_ov, 'fonts', lanfile, fname + '.dat'), dat); wr(os.path.join(out_ov, 'fonts', lanfile, fname + '.tga'), tga)
        files['fonts/%s/%s.dat' % (lanfile, fname)] = files['fonts/%s/%s.tga' % (lanfile, fname)] = 'edit'
        rep.append({'lang': code, 'font': fname, 'added': r['added'], 'missing': ['%04X' % c for c in r['missing']]})
    return rep


# ---------------------------------------------------------------- unit select, flight head
def unit_rows(m, sc):
    """{class name: count} of the player's ships / planes in the compiled scene (hidden waves included, carrier stocks counted)"""
    party = m.get('player_party', 'Japanese')
    names = {u['name'] for u in m['units'] if not u.get('removed')}
    wing = {u['name']: u.get('wing') or 1 for u in m['units'] if u.get('cat') == 'plane'}          # a squadron counts its planes, as the game's lists do
    out = {}
    for e in sc['ents']:
        if e['name'] not in names or side_of(e) != party: continue
        if e['kind'] in SHIPKINDS or e['kind'] in PLANEKINDS:
            c = pval(e, 'Type')
            out[c] = out.get(c, 0) + wing.get(e['name'], 1)
    return out


def json_name(p):
    """how the compiled script names its description: the path in the kit, else only the file (no path of this PC in game files)"""
    p, h = os.path.abspath(p), HERE + os.sep
    return p[len(h):].replace('\\', '/') if os.path.normcase(p).startswith(os.path.normcase(h)) else os.path.basename(p)


def write_unitsel(m, out):
    us = m.get('unit_select') or {}
    tid = us.get('mission_id') or m.get('tree_id') or 'MISSION'
    rows = us.get('rows', [])
    d = os.path.join(out, 'unitsel')
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, tid + '.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('class_id\tclass\ttype\tcount\tkind\tunits\n')
        for r in rows:
            f.write('%d\t%s\t%s\t%d\t%s\t%s\n' % (r['class_id'], r.get('class') or r.get('cls'), r['type'], r['count'], r['kind'], ' '.join(r.get('units', []))))
    ids = ','.join('"%d"' % r['class_id'] for r in rows); nums = ','.join('"%d"' % r['count'] for r in rows)
    chg = ','.join('"%d"' % r['class_id'] for r in rows if r['kind'] == 'changeable')
    with open(os.path.join(d, tid + '_missiontree.lua'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('-- %s ["%s"] side block of scripts/datatables/missiontree.lua, generated by mk_compile.py from %s:\n' % (tid, us.get('side', 'japanese'), m['id']))
        f.write('-- designated = exactly the fleet of the mission (every unit of the player\'s side in the scene, waves included); changeable = may be swapped\n')
        f.write('\t\t\t\t\t["allunitsid"]  = {%s},\n\t\t\t\t\t["allunitsnum"] = {%s},\n\t\t\t\t\t["changeables"] = {%s},\n' % (ids, nums, chg))
    return [os.path.join('unitsel', tid + '.tsv'), os.path.join('unitsel', tid + '_missiontree.lua')]


def write_flight_head(m, path):
    party = m.get('player_party', 'Japanese')
    live = [u for u in m['units'] if not u.get('removed')]
    own = [u['name'] for u in live if u['side'] == party and u.get('cat', 'ship') == 'ship']
    foe = [u['name'] for u in live if u['side'] != party and u.get('cat', 'ship') == 'ship' and u.get('type') != 'Cargo']
    tr = [u['name'] for u in live if u['side'] == party and u.get('type') in ('LandingShip', 'Cargo')]
    bases = [b['name'] for b in m.get('bases', []) if b.get('capturable')]
    cvs = [u['name'] for u in live if u['side'] != party and u.get('type') == 'MotherShip']
    t = {'id': m['mk']['log_id'], 'think': m['mk'].get('think', ''), 'own': own, 'foe': foe, 'transports': tr, 'bases': bases, 'carriers': cvs,
         'destroy': [t for o in m['objectives'] if o['kind'] == 'destroy' and o['level'] != 'hidden' for t in o.get('targets') or []]}
    f = m['mk'].get('flight') or {}                                              # how the tail plays a duel (FORMAT.md): stand, retire, prio, go
    if not bases: t['fair'] = True                                               # nothing to capture: "win" is played out with the guns, nothing is helped
    if not tr: t['victims'] = [n for o in m['objectives'] if o['kind'] == 'protect' and o['level'] == 'primary' for n in o.get('targets') or []] or own   # "loss" sinks these
    t.update({k: f[k] for k in ('stand', 'retire', 'prio', 'prio_until', 'go') if k in f})
    wr(path, '-- generated by mk_compile.py from %s: the names the flight tail (flights/mk_tail.lua) plays with; MKT.mode is set by MISSIONKIT.sh\n'
          'MKT = %s\n' % (m['id'], lua_val(t, 1)))


# ---------------------------------------------------------------- build
def build(m, json_path, out, src):
    if os.path.isdir(out) and os.listdir(out):                                    # only a folder this tool wrote may be replaced
        if not os.path.isfile(os.path.join(out, 'compile.json')): raise SystemExit('--out %s: a folder with other content (no compile.json); give a new one' % out)
        shutil.rmtree(out)
    ov = os.path.join(out, 'overlay')
    os.makedirs(ov)
    wr(os.path.join(out, 'compile.json'), '{}')
    files, changes = {}, []
    srcs = m['source']
    scn_rel, nav_rel, lua_rel = game_rel(srcs['scn']), game_rel(srcs['nav']), game_rel(srcs['lua'])
    p, frm = source(scn_rel, src)
    if not p: raise SystemExit('scene %s not found (src / game)' % scn_rel)
    stext = rd(p)
    ntext, ch, intended, added, removed = compile_scene(m, stext)
    changes += ch
    wr(os.path.join(ov, scn_rel), ntext); files[scn_rel] = 'edit'
    pn, _ = source(nav_rel, src)
    if pn:
        wr(os.path.join(ov, nav_rel), rd_bytes(pn)); files[nav_rel] = 'copy'
    rt = rd(os.path.join(HERE, m['mk']['runtime'])) if m['mk'].get('runtime') else ''
    lsrc = mk_script.text(m, src)
    json_rel = json_name(json_path)
    ltext = compile_lua(m, rt, lsrc, json_rel)
    wr(os.path.join(ov, lua_rel), ltext); files[lua_rel] = 'edit' if find(GAME, lua_rel) else 'new'
    for k, en in nmt(lsrc) if m['mk'].get('script') else []:
        changes.append(('lua_text', key_of(m, k), '', en))
    expect, locrep = compile_lockit(m, src, ov, files, changes)
    extra = write_unitsel(m, out) + [os.path.join('flight', 'mkt_head.lua')]
    write_flight_head(m, os.path.join(out, extra[-1]))
    # files.tsv / changes.tsv
    with open(os.path.join(out, 'files.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('path\tlayer\treplaces_game\tkind\tsha1\n')
        for rel in sorted(files):
            f.write('%s\t%s\t%s\t%s\t%s\n' % (rel, LAYER, bool(find(GAME, rel)), files[rel], sha1(rd_bytes(os.path.join(ov, rel)))))
    with open(os.path.join(out, 'changes.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('mission\twhat\tname\tbefore\tafter\n')
        for c in changes:
            f.write('%s\t%s\t%s\t%s\t%s\n' % ((m['id'],) + tuple(str(x).replace('\t', ' ').replace('\n', ' ') for x in c)))
    meta = {'json': json_rel, 'source_from': frm, 'scn': scn_rel, 'nav': nav_rel, 'lua': lua_rel, 'intended': {k: sorted(v) for k, v in intended.items()},
            'added': added, 'removed': removed, 'loc': locrep, 'extra': extra}
    with open(os.path.join(out, 'compile.json'), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(meta, f, indent=1, sort_keys=True, ensure_ascii=False)
    return dict(out=out, ov=ov, files=files, changes=changes, meta=meta, expect=expect, src_scene=stext, scene=ntext, lua=ltext, lua_src=lsrc,
                runtime=rt, intended=intended, added=added, removed=removed)


# ---------------------------------------------------------------- checks
LUA_TOK = re.compile(r'''
    (?P<ws>\s+) | (?P<lcomment>--\[(?P<eq>=*)\[) | (?P<comment>--[^\n]*) | (?P<lstr>\[(?P<eq2>=*)\[) |
    (?P<str>"(?:[^"\\\n]|\\.)*"|'(?:[^'\\\n]|\\.)*') | (?P<num>0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?) |
    (?P<name>[A-Za-z_]\w*) | (?P<op>\.\.\.|\.\.|==|~=|<=|>=|[-+*/%^#<>=(){}\[\];:,.])''', re.X)


def lua_check_py(src):
    """Lua 5.1 tokens and block structure (no full grammar): '' or the first problem"""
    i, line, stack, pend = 0, 1, [], []
    br = {')': '(', '}': '{', ']': '['}
    while i < len(src):
        mm = LUA_TOK.match(src, i)
        if not mm: return 'line %d: unexpected character %r' % (line, src[i])
        k = mm.lastgroup
        if k in ('lcomment', 'lstr'):
            eq = mm.group('eq') if k == 'lcomment' else mm.group('eq2')
            j = src.find(']' + eq + ']', mm.end())
            if j < 0: return 'line %d: unfinished long %s' % (line, 'comment' if k == 'lcomment' else 'string')
            line += src.count('\n', i, j); i = j + len(eq) + 2; continue
        tok = mm.group(0)
        line += tok.count('\n')
        i = mm.end()
        if k == 'name':
            if tok in ('function', 'if', 'repeat'): stack.append((tok, line))
            elif tok in ('for', 'while'): stack.append((tok, line)); pend.append(len(stack))
            elif tok == 'do':
                if pend and pend[-1] == len(stack): pend.pop()
                else: stack.append(('do', line))
            elif tok == 'end':
                if not stack or stack[-1][0] not in ('function', 'if', 'for', 'while', 'do'): return 'line %d: unexpected end' % line
                stack.pop()
            elif tok == 'until':
                if not stack or stack[-1][0] != 'repeat': return 'line %d: unexpected until' % line
                stack.pop()
        elif k == 'op' and tok in '({[':
            stack.append((tok, line))
        elif k == 'op' and tok in ')}]':
            if not stack or stack[-1][0] != br[tok]: return 'line %d: unexpected %s' % (line, tok)
            stack.pop()
        elif k == 'str' and '\n' in tok:
            return 'line %d: unfinished string' % line
    if stack: return 'line %d: %s not closed' % (stack[-1][1], stack[-1][0])
    return ''


def c1_lua(texts):
    """{name: error}, how: the syntax check of the game's own Lua VM (mk_mock.lua_vm) + the built-in block check"""
    import mk_mock
    errs = {n: lua_check_py(t) for n, t in texts.items()}
    vm = mk_mock.lua_vm()
    if not vm: return errs, 'python block check only (NO Lua VM found, see mk_mock.py)'
    with tempfile.TemporaryDirectory(prefix='mkc1_') as tmp:
        for i, (n, t) in enumerate(sorted(texts.items())):
            p = os.path.join(tmp, 'f%d.lua' % i); wr(p, t)
            e = mk_mock.syntax(p, vm)
            if e: errs[n] = (errs[n] + ' ' if errs[n] else '') + 'lua: ' + e
    return errs, os.path.basename(vm)


def lua_names(text):
    """entity names the Lua passes as literals: FindEntity / luaFindHidden / GenerateObject"""
    code = re.sub(r'--\[\[.*?\]\]', '', text, flags=re.S)
    code = re.sub(r'--[^\n]*', '', code)
    out = {}
    for f, n in re.findall(r'\b(FindEntity|luaFindHidden|GenerateObject)\s*\(\s*"([^"]+)"\s*[,)]', code):
        out.setdefault(n, set()).add(f)
    return out, code


def c2_entities(o):
    bad = []
    sc = parse_scene(o['scene'])
    by = sc['by']
    m = o['m']
    names, code = lua_names(o['lua'])
    wave_units = {n for g in m['groups'] if g.get('spawn') == 'wave' for n in g['units']}
    for n, fs in sorted(names.items()):
        e = by.get(n)
        if e is None: bad.append('C2 Lua names %r (%s): not in the compiled scene' % (n, '/'.join(sorted(fs)))); continue
        hid = bool(pval(e, 'Hidden', False))
        if ('luaFindHidden' in fs or 'GenerateObject' in fs) and not hid: bad.append('C2 %r is spawned by the Lua but not hidden in the scene' % n)
        if fs == {'FindEntity'} and hid and n not in wave_units: bad.append('C2 FindEntity(%r): hidden in the scene and spawned by no wave' % n)
    for g in m['groups']:
        for n in g['units'] + [g['leader']]:
            e = by.get(n)
            if e is None: bad.append('C2 group %s: unit %s not in the compiled scene' % (g['id'], n)); continue
            hid = bool(pval(e, 'Hidden', False))
            if g.get('spawn') == 'wave' and not hid: bad.append('C2 wave group %s: %s is not hidden (it would be there at the start and GenerateObject would fail)' % (g['id'], n))
            if g.get('spawn', 'start') == 'start' and hid: bad.append('C2 start group %s: %s is hidden' % (g['id'], n))
        if g.get('path') and g['path'] not in by: bad.append('C2 group %s: path %s not in the compiled scene' % (g['id'], g['path']))
    for s in m.get('stages', []):
        for od in s.get('orders', []):
            if od.get('path') and od['path'] not in by: bad.append('C2 stage %d order: path %s not in the compiled scene' % (s['n'], od['path']))
    for ob in m.get('objectives', []):
        for n in ob.get('targets') or []:
            if n not in by: bad.append('C2 objective %s/%d target %s not in the compiled scene' % (ob['level'], ob['n'], n))
    for ef in m.get('effects') or []:
        for n in (ef.get('when_dead') or []) + (ef.get('count_dead') or []):
            if n not in by: bad.append('C2 effect %s: target %s not in the compiled scene' % (ef.get('id'), n))
    return bad


def when_fields(m):
    out = set()
    def walk(c):
        if not isinstance(c, dict): return
        if 'when' in c: out.update(re.findall(r'Mission\.(\w+)', c['when']))
        for x in c.get('any', []) + c.get('all', []): walk(x)
    for s in m.get('stages', []):
        walk(s.get('start')); walk(s.get('end'))
        for w in s.get('waves', []): walk(w.get('at'))
    return out


def new_fields(m):
    """faults of pace / quiet / checkpoint / effects that need only the JSON; also used by mk_validate V3"""
    bad = []
    st = m.get('stages', [])
    num = lambda v, lo, hi: isinstance(v, (int, float)) and not isinstance(v, bool) and lo <= v <= hi
    for s in st:
        n, q = s.get('n'), s.get('quiet')
        for f, x in [('call_off', s)] + [('after_end of wave %s' % w.get('group'), w) for w in s.get('waves', [])]:
            if x.get(f.split()[0]) not in (None, True, False): bad.append('stage %s: %s = %r, want true or false' % (n, f, x[f.split()[0]]))
        if s.get('pace') not in (None, 'battle', 'quiet'): bad.append('stage %s: pace %r is neither "battle" nor "quiet"' % (n, s['pace']))
        if s.get('pace') != 'quiet':
            if q is not None: bad.append('stage %s: has "quiet" but its pace is %r' % (n, s.get('pace')))
            continue
        if not isinstance(q, dict): bad.append('stage %s: a quiet stage needs "quiet": {factor, contact_range, calm_s}' % n); continue
        for k in sorted(set(q) - {'factor', 'contact_range', 'calm_s', 'safety', 'scout_range'}): bad.append('stage %s: quiet.%s is not a known field' % (n, k))
        for k, lo, hi in (('factor', 1.5, 8), ('contact_range', 1000, 50000), ('calm_s', 5, 300)):
            if not num(q.get(k), lo, hi): bad.append('stage %s: quiet.%s = %r, want a number from %g to %g' % (n, k, q.get(k), lo, hi))
        sf = q.get('safety', 2500)
        if not num(sf, 500, 50000): bad.append('stage %s: quiet.safety = %r, want a number from 500 m' % (n, sf))
        elif num(q.get('contact_range'), 1000, 50000) and not num(q.get('scout_range', 500), 500, q['contact_range']): bad.append('stage %s: quiet.scout_range = %r, want 500 m to contact_range' % (n, q['scout_range']))
        elif num(q.get('contact_range'), 1000, 50000) and sf > q['contact_range']: bad.append('stage %s: quiet.safety %g is wider than contact_range %g' % (n, sf, q['contact_range']))
    cps = [(s['checkpoint'], s.get('n')) for s in st if s.get('checkpoint') is not None]
    for c, n in cps:
        if isinstance(c, bool) or not isinstance(c, int) or c < 1: bad.append('stage %s: checkpoint %r is no number from 1' % (n, c))
    nums = [c for c, _ in cps]
    if all(isinstance(c, int) for c in nums) and any(b <= a for a, b in zip(nums, nums[1:])): bad.append('checkpoint numbers are not unique and ascending over the stages: %s' % nums)
    ids = [e.get('id') for e in m.get('effects') or []]
    for i in sorted({str(i) for i in ids if ids.count(i) > 1 or not re.match(r'^[A-Za-z_]\w*$', str(i or ''))}): bad.append('effect id %s: missing, used twice or not a plain word' % i)
    for e in m.get('effects') or []:
        w, c = e.get('when_dead'), e.get('count_dead')
        if bool(w) == bool(c): bad.append('effect %s: needs either when_dead or count_dead with names' % e.get('id'))
        for l in (w or [], c or []):
            if len(set(l)) != len(l): bad.append('effect %s: a target is named twice' % e.get('id'))
        if not e.get('apply'): bad.append('effect %s: no apply function' % e.get('id'))
    return bad


# the runtime saves and loads: a second call of the script would load twice or save a state without the stages
OWN_CP = re.compile(r'\b(luaCheckSavedCheckpoint|luaLoadCheckpoint|luaCheckpoint|SaveCheckpoint|LoadCheckpoint)\s*\(|\bMission\.Checkpoint(?:Save|Load)Functions\s*=')


def c3_mk(o):
    bad = []
    m = o['m']
    G = {g['id']: g for g in m['groups']}
    O = {(x['level'], x['n']): x for x in m.get('objectives', [])}
    st = m.get('stages', [])
    if [s['n'] for s in st] != list(range(1, len(st) + 1)): bad.append('C3 stages are not numbered 1..%d: %s' % (len(st), [s['n'] for s in st]))
    def refs(c, n, where):
        if not isinstance(c, dict): return
        if 'after' in c and not (1 <= c['after'] < n): bad.append('C3 stage %d %s: after %s is not an earlier stage' % (n, where, c['after']))
        for x in c.get('any', []) + c.get('all', []): refs(x, n, where)
        if not any(k in c for k in ('t', 'after', 'when', 'any', 'all')): bad.append('C3 stage %d %s: empty condition %r' % (n, where, c))
    spawned = {}
    added = set()
    for s in st:
        refs(s.get('start'), s['n'], 'start')
        if s.get('end'): refs(s['end'], s['n'], 'end')
        elif s['n'] < len(st): bad.append('C3 stage %d has no end condition (the next stage could never start)' % s['n'])
        for r in s.get('objectives', []):
            lv, n = r.split('/')[0], int(r.split('/')[1])
            if (lv, n) not in O: bad.append('C3 stage %d: objective %s not defined' % (s['n'], r))
            added.add((lv, n))
        for w in s.get('waves', []):
            if w['group'] not in G: bad.append('C3 stage %d: wave group %s not defined' % (s['n'], w['group'])); continue
            if G[w['group']].get('spawn') != 'wave': bad.append('C3 wave group %s is not spawn "wave"' % w['group'])
            spawned[w['group']] = spawned.get(w['group'], 0) + 1
            if w.get('at'): refs(w['at'], s['n'], 'wave %s' % w['group'])
            if w.get('on_spawn') and not re.search(r'\bfunction\s+%s\s*\(' % re.escape(w['on_spawn']), o['lua']): bad.append('C3 wave %s: on_spawn %s not defined' % (w['group'], w['on_spawn']))
        for od in s.get('orders', []):
            for k in ('group', 'follow', 'wait_for'):
                if od.get(k) and od[k] not in G: bad.append('C3 stage %d order: group %s not defined' % (s['n'], od[k]))
    for gid, n in spawned.items():
        if n > 1: bad.append('C3 wave group %s spawns %d times' % (gid, n))
    for g in m['groups']:
        if g.get('spawn') == 'wave' and g['id'] not in spawned and not g.get('note', '').startswith('spawned by the mission'):
            bad.append('C3 wave group %s is spawned by no stage' % g['id'])
        for k in ('join',):
            if g.get(k) and g[k] not in G: bad.append('C3 group %s: %s %s not defined' % (g['id'], k, g[k]))
    _, code = lua_names(o['lua'])
    if m['mk'].get('adapter'):
        t = m['mk']['adapter']['think']
        if len(re.findall(r'\bfunction\s+%s\s*\(' % re.escape(t), code)) != 2: bad.append('C3 adapter: the script has no function %s' % t)
        own = set(re.findall(r'"([^"\\\n]+)"', o['lua_src']))
        for w in [w for s in st for w in s.get('waves', []) if w['group'] in G]:
            for n in G[w['group']]['units']:
                if n in own: bad.append('C3 wave %s: the unchanged script looks up %s itself; a wave unit is not there yet at the start (use a new unit, "copy_of")' % (w['group'], n))
        O = {}
    for (lv, n), x in O.items():
        if (lv, n) not in added and x.get('add') != 'hook': bad.append('C3 objective %s/%d is added by no stage' % (lv, n))
        if x.get('add') == 'hook' and not re.search(r'luaObj_Add\s*\(\s*"%s"\s*,\s*%d\b' % (lv, n), code): bad.append('C3 objective %s/%d (add = hook): no luaObj_Add in the script' % (lv, n))
    for lv, n in re.findall(r'luaObj_(?:Add|Completed|Failed|IsActive|AddUnit|GetSuccess)\s*\(\s*"(\w+)"\s*,\s*(\d+)', code):
        if not m['mk'].get('adapter') and (lv, int(n)) not in O and lv != 'marker2': bad.append('C3 the script uses objective %s/%s that MK.objectives lacks' % (lv, n))
    for fld in sorted(when_fields(m)):
        if not re.search(r'Mission\.%s\s*=[^=]' % re.escape(fld), code): bad.append('C3 condition reads Mission.%s but the script never sets it' % fld)
    for need, what in ((r'\bMK_Start\s*\(', 'MK_Start()'), (r'\bMK_Tick\s*\(', 'MK_Tick()'), (r'\bMK_End\s*\(\s*true', 'MK_End(true)'),
                       (r'\bMK_End\s*\(\s*false', 'MK_End(false)'), (r'\bluaMissionCompletedNew\s*\(', 'a win call'), (r'\bluaMissionFailedNew\s*\(', 'a loss call')):
        if not re.search(need, code): bad.append('C3 the script has no %s' % what)
    if rules_of(m) or 'MK.rules' in code:
        al = set(re.findall(r'\blocal\s+(?:\w+\s*,\s*)*(\w+)\s*=\s*(?:[\w.]+\s*,\s*)*MK\.rules\b(?!\.)', code))                # local s, R = Mission.Spee, MK.rules
        used = set(re.findall(r'\bMK\.rules\.(\w+)', code)) | {n for a in al for n in re.findall(r'\b%s\.(\w+)' % re.escape(a), code)}
        for n in sorted(used - set(rules_of(m))): bad.append('C3 the script reads MK.rules.%s, the JSON has no such rule' % n)
        for n in sorted(set(rules_of(m)) - used): bad.append('C3 rule %s of the JSON is read by no line of the script' % n)
    bad += ['C3 ' + x for x in new_fields(m)]
    for e in m.get('effects') or []:
        if e.get('apply') and not re.search(r'\bfunction\s+%s\s*\(' % re.escape(e['apply']), code): bad.append('C3 effect %s: apply = %s is not a function of the script' % (e.get('id'), e['apply']))
    if uses_checkpoints(m):
        if m['mk'].get('adapter'): bad.append('C3 checkpoint: an unchanged script (mk.adapter) cannot put its own state back; use an own script')
        for k in ('save', 'load'):
            if not (m['mk'].get('hooks') or {}).get(k): bad.append('C3 checkpoint: mk.hooks.%s is missing (the script\'s own state would be lost by a load)' % k)
        for x in OWN_CP.finditer(lua_names(o['lua_src'])[1]): bad.append('C3 checkpoint: the script uses %s itself; saving and loading is the runtime\'s' % x.group(0).strip('( ='))
    for fn in sorted({s[k] for s in st for k in ('on_start', 'on_end') if s.get(k)}):
        if not re.search(r'\bfunction\s+%s\s*\(' % re.escape(fn), code): bad.append('C3 stage function %s is not a function of the script' % fn)
    for k, f in (m['mk'].get('hooks') or {}).items():
        if not re.search(r'\bfunction\s+%s\s*\(' % re.escape(f), code): bad.append('C3 hook %s = %s is not a function of the script' % (k, f))
    return bad


def c4_lockit(o):
    bad = []
    lan = loc()['lan']
    m = o['m']
    strings = m.get('strings') or {}
    en = dict(lan.read_lan(os.path.join(o['ov'], EN_LAN))) if o.get('en') is None else o['en']
    used = set(re.findall(r'"(%s\.[A-Za-z0-9_]+)"' % GROUP, o['lua']))
    for k in sorted(used):
        short = k[len(GROUP) + 1:]
        if short not in strings and k in o['lua_src'] and not m['mk'].get('script'):      # the unchanged script's own text
            if not en.get(k): bad.append('C4 %s of the source script has no English record in this stage' % k)
            continue
        if short not in strings: bad.append('C4 %s used by the Lua: not in the JSON strings' % k); continue
        if en.get(k) != strings[short]['en']: bad.append('C4 English %s = %r, want %r' % (k, (en.get(k) or '')[:40], strings[short]['en'][:40]))
    for n, e in nmt(o['lua_src']) if m_runtime(o) and not m['mk'].get('adapter') else []:
        if e.startswith(GROUP + '.'): continue
        s = strings.get(m['mk']['key_prefix'] + n)
        if not s: bad.append('C4 NMT %s has no JSON string %s' % (n, m['mk']['key_prefix'] + n))
        elif s['en'] != e: bad.append('C4 NMT %s English %r differs from the JSON %r' % (n, e[:40], s['en'][:40]))
    for k, s in sorted(strings.items()):
        for code in ('en', 'ja', 'zh-TW', 'th', 'vi'):
            if not s.get(code): bad.append('C4 string %s has no %s text' % (k, code))
    for code, lanfile, _ in langs():
        L = o['langs'][code]
        for i, t in sorted(o['expect'].get(code, {}).items()):
            if i not in L: bad.append('C4 %s: %s has no record' % (code, i))
            elif L[i] != t: bad.append('C4 %s: %s differs from the JSON text' % (code, i))
        for k in sorted(used):
            if k[len(GROUP) + 1:] in strings and k not in L: bad.append('C4 %s: key %s used by the Lua has no record (English would show)' % (code, k))
        texts = ''.join(L.values())
        lay = loc().get('layout')
        if lay:
            for fname, upper in (('arial18', False), ('viper19', True)):
                d = font_file(lanfile, fname, 'dat', o.get('src'), o['ov'])
                if not d: bad.append('C4 %s: no atlas %s' % (code, fname)); continue
                miss = lay.Font(d, None, 1.0, upper).missing_codes(texts)
                if miss: bad.append('C4 %s %s: %d codes missing in the atlas, e.g. %s' % (code, fname, len(miss), ' '.join('%04X' % c for c in miss[:6])))
    return bad


def c5_scene(o):
    bad = []
    try:
        a, b = parse_scene(o['src_scene']), parse_scene(o['scene'])
    except Exception as e:
        return ['C5 compiled scene does not parse: %s' % e]
    if b['depth_end'] != a['depth_end']: bad.append('C5 braces: depth at the end %d, source %d' % (b['depth_end'], a['depth_end']))
    an = [e['name'] for e in a['ents'] if e['name'] not in o['removed']]
    bn = [e['name'] for e in b['ents'] if e['name'] not in o['added']]
    if an != bn: bad.append('C5 entity list differs from the source (+ added - removed): first difference at %s' % next((x for x, y in zip(an, bn) if x != y), '?'))
    for n in o['added']:
        if n not in b['by']: bad.append('C5 added block %s missing' % n)
    intended = o['intended']
    # compare block by block (line kinds of each entity) and the lines outside the blocks
    ab, bb = a['by'], b['by']
    def kind(l):
        t = l.strip()
        if t.startswith('localframe'): return 'localframe'
        if t.startswith('Hidden ='): return 'Hidden'
        if t.startswith('Pos = V3'): return 'Pos'
        mm = PROP.match(l)
        return mm.group(1) if mm else None
    for n, e in ab.items():
        if n in o['removed'] or n not in bb: continue
        if any(x['name'] == n for x in a['ents'] if x['parent'] is not None and ab.get(n) is not x): continue
        la = a['lines'][e['line']:e['end'] + 1]
        f = bb[n]
        lb = b['lines'][f['line']:f['end'] + 1]
        want = intended.get(n, set())
        if la == lb:
            for k in want:
                if k in ('localframe', 'Pos'): bad.append('C5 %s: intended %s change not written' % (n, k))
            continue
        ia, ib = 0, 0
        while ia < len(la) or ib < len(lb):
            x = la[ia] if ia < len(la) else None
            y = lb[ib] if ib < len(lb) else None
            if x == y: ia += 1; ib += 1; continue
            if y is not None and kind(y) == 'Hidden' and 'Hidden' in want and (x is None or kind(x) != 'Hidden'): ib += 1; continue   # inserted Hidden line
            if x is not None and y is not None and kind(x) == kind(y) and kind(x) in want: ia += 1; ib += 1; continue
            inner = [c for c in a['ents'] if c['parent'] == e['i']]
            if inner and any(c['line'] <= e['line'] + ia <= c['end'] for c in inner): ia += 1; ib += 1; continue
            bad.append('C5 %s: line %d changed outside the intended %s: %r -> %r' % (n, e['line'] + ia + 1, sorted(want) or 'nothing', (x or '')[:60], (y or '')[:60]))
            break
    # lines outside every top-level block (header, tail)
    def outside(sc):
        cover = set()
        for e in sc['ents']:
            if e['parent'] is None: cover.update(range(e['line'], e['end'] + 1))
        return [l for i, l in enumerate(sc['lines']) if i not in cover]
    oa, ob = outside(a), outside(b)
    hdr_ok = intended.get('<header>', set())
    if oa != ob:
        diffs = [(x, y) for x, y in zip(oa, ob) if x != y]
        if len(oa) != len(ob) or any(not (PROP.match(y) and PROP.match(y).group(1) in hdr_ok) for x, y in diffs):
            bad.append('C5 lines outside the entity blocks changed: %r' % (diffs[:1] or 'line count %d -> %d' % (len(oa), len(ob))))
    return bad


_W = {}
def world_of(scene_text):
    """heightmap reader of the world tools (wlib) for the land test; None when not available"""
    if 'w' not in _W:
        _W['w'] = _try_import(WORLD_DIRS, 'wlib')
    wl = _W['w']
    if not wl: return None
    try:
        sc = wl.parse_scene('compiled.scn', scene_text)
        return wl.World(sc)
    except Exception as e:
        print('note: heightmap land test not run: %s' % e)
        return None


def carrier_capable():
    for p in AIRGROUP_INC:
        if os.path.exists(p):
            t = open(p, encoding='utf-8').read()
            return {int(i): c == 'true' for i, c in re.findall(r'AIRGROUP_PLANE\((\d+),\s*\w+,\s*"[^"]*",\s*\d+,\s*(true|false)\)', t)}, p
    return None, 'built-in land-only list'


def c6_place(o, world=None):
    bad = []
    m = o['m']
    sc = parse_scene(o['scene'])
    mp = m.get('map') or {}
    hx = (mp.get('border_x') or 0) / 2.0 if mp.get('border_full_width', True) else (mp.get('border_x') or 0)
    hz = (mp.get('border_y') or 0) / 2.0 if mp.get('border_full_width', True) else (mp.get('border_y') or 0)
    nav = mp.get('nav_half') or 0
    U = {u['name']: u for u in m['units'] if not u.get('removed')}
    party = m.get('player_party', 'Japanese')
    gun = lambda u: (u.get('ranges') or {}).get('gun', 0) or 0
    # positions from the compiled scene (what the game reads)
    live = []
    for n, u in U.items():
        e = sc['by'].get(n)
        if not e or e['world'] is None: continue
        x, z = pos_of(e)
        live.append(dict(u, x=x, z=z, hidden=bool(pval(e, 'Hidden', False)), hdg=hdg_of(e)))
    ships = [u for u in live if u.get('cat', 'ship') == 'ship']
    moved = {c[1] for c in o['changes'] if c[0] in ('move', 'heading', 'unhide', 'clone')}
    for u in live:
        if hx and (abs(u['x']) > hx or abs(u['z']) > hz): bad.append('C6 %s at %.0f %.0f outside the border +-%.0f' % (u['name'], u['x'], u['z'], hx))
        if nav and u['name'] in moved and (abs(u['x']) > nav or abs(u['z']) > nav): bad.append('C6 %s outside the nav grid +-%.0f' % (u['name'], nav))
    if world is not None:
        import numpy as np
        for u in ships:
            if u['name'] not in moved and u['name'] not in o['added']: continue
            L = u.get('length') or 100.0
            h = float(np.max(world.height([u['x'] + dx for dx in (0, L / 2, -L / 2, 0, 0)], [u['z'] + dz for dz in (0, 0, 0, L / 2, -L / 2)])))
            if h > -3.0: bad.append('C6 %s at %.0f %.0f is on land / in shallow water (ground %.1f m)' % (u['name'], u['x'], u['z'], h))
        for p in m.get('paths', []):
            if not p.get('new'): continue
            pts = p['points']
            for (x0, z0), (x1, z1) in zip(pts, pts[1:]):
                xs = [x0 + (x1 - x0) * t / 20.0 for t in range(21)]; zs = [z0 + (z1 - z0) * t / 20.0 for t in range(21)]
                hh = world.height(xs, zs)
                k = int(np.argmax(hh))
                if hh[k] > -3.0: bad.append('C6 path %s crosses land near %.0f %.0f' % (p['name'], xs[k], zs[k])); break
    # start: no enemy in gun range x 1.15 (visible units and armed bases)
    armed = [b for b in m.get('bases', []) if gun(b) > 0]
    vis = [u for u in ships if not u['hidden'] and u.get('type') != 'Submarine']
    for a in vis:
        if a['side'] != party: continue
        for b in [v for v in vis if v['side'] != a['side']] + [b for b in armed if b.get('side') and b['side'] != a['side']]:
            if not ({a['name'], b['name']} & (moved | set(o['added']))): continue             # as the source mission has it (a duel starts in range)
            r = max(gun(a), gun(b)) * MARGIN
            d = math.hypot(a['x'] - b['x'], a['z'] - b['z'])
            if d < r: bad.append('C6 start: %s and %s %.0f m apart < 1.15 x gun %.0f' % (a['name'], b['name'], d, r / MARGIN))
    # planes that attack something head for it
    for g in m['groups']:
        if not g.get('attack'): continue
        t = sc['by'].get(g['attack'])
        if not t: bad.append('C6 group %s attacks %s: not in the scene' % (g['id'], g['attack'])); continue
        tx, tz = pos_of(t)
        for n in g['units']:
            u = next((x for x in live if x['name'] == n), None)
            if not u: continue
            want = math.degrees(math.atan2(tx - u['x'], tz - u['z'])) % 360
            if adiff(want, u['hdg']) > 30: bad.append('C6 %s heads %.0f deg, its target %s is at %.0f deg' % (n, u['hdg'], g['attack'], want))
            d = math.hypot(tx - u['x'], tz - u['z'])
            near = min((math.hypot(u['x'] - v['x'], u['z'] - v['z']) for v in vis if v['side'] != u['side']), default=1e9)
            if near < 6000: bad.append('C6 %s starts %.0f m from an enemy ship' % (n, near))
    # carriers: carrier-capable planes only
    cap, how = carrier_capable()
    ids = {}
    for e in sc['ents']:
        if e['kind'] != 'MotherShipGen': continue
        lines = sc['lines'][e['line']:e['end'] + 1]
        for l in lines:
            mm = re.search(r'Type = E PlaneClasses : (\w+)', l)
            if not mm: continue
            pc = mm.group(1)
            if cap is not None:
                if not ids:
                    ids.update(enum_ids())
                pid = ids.get(pc)
                if pid is not None and cap.get(pid) is False: bad.append('C6 carrier %s carries %s (land-based only)' % (e['name'], pc))
            elif pc in LAND_ONLY:
                bad.append('C6 carrier %s carries %s (land-based only)' % (e['name'], pc))
    return bad


_EN = {}
def enum_ids():
    if not _EN:
        p = find(GAME, 'universe/library/global.enums')
        t = rd(p) if p else ''
        for body in re.findall(r'enum PlaneClasses\s*\{([^}]*)', t):
            for n, i in re.findall(r'([^\s=,]+)\s*=\s*(\d+)', body): _EN[n.strip('"')] = int(i)
    return _EN


def c7_unitsel(o):
    bad = []
    m = o['m']
    us = m.get('unit_select') or {}
    have = unit_rows(dict(m, units=[u for u in m['units'] if not u.get('ai_only')]), parse_scene(o['scene']))                    # ai_only: the script's own ships
    want = {}
    for r in us.get('rows', []):
        if r['type'] == 'plane': continue
        want[r.get('class') or r.get('cls')] = want.get(r.get('class') or r.get('cls'), 0) + r['count']
    import mklib
    ids = mklib.script_craft(m); craft = {u['class'] for u in m['units'] if u.get('class_id') in ids}
    air = {u['class'] for u in m['units'] if u.get('cat') == 'plane'} - {p.get('class') for u in m['units'] for k in ('stock', 'slots') for p in (u.get('planes') or {}).get(k, [])}
    for c in sorted(set(have) | set(want)):
        if (c in craft or c in air) and not want.get(c): continue                 # landing craft the script brings, squadrons of the scene: no row
        if have.get(c, 0) != want.get(c, 0): bad.append('C7 unit_select %s: %d rows, the scene has %d of the player\'s units' % (c, want.get(c, 0), have.get(c, 0)))
    if not us.get('rows'): bad.append('C7 no unit_select rows')
    return bad


def load_state(m, b, src):
    lan = loc()['lan']
    o = dict(m=m, ov=b['ov'], src=src, scene=b['scene'], src_scene=b['src_scene'], lua=b['lua'], lua_src=b['lua_src'], intended=b['intended'],
             added=b['added'], removed=b['removed'], changes=b['changes'], expect=b['expect'])
    o['en'] = dict(lan.read_lan(os.path.join(b['ov'], EN_LAN)))
    o['langs'] = {c: dict(lan.read_lan(os.path.join(b['ov'], 'lockit', lf + '.lan'))) for c, lf, _ in langs()}
    return o


def m_runtime(o): return bool(o['m']['mk'].get('runtime'))


def run_checks(o, world=None):
    res = {}
    errs, how = c1_lua({'mission': o['lua']})
    res['C1'] = ['C1 %s: %s' % (n, e) for n, e in errs.items() if e]
    res['C1_how'] = how
    res['C2'] = c2_entities(o)
    res['C3'] = c3_mk(o) if m_runtime(o) else []
    res['C4'] = c4_lockit(o)
    res['C5'] = c5_scene(o)
    res['C6'] = c6_place(o, world)
    res['C7'] = c7_unitsel(o)
    return res


def plant_stray(x):
    """the scene with one property of an entity the mission does not change edited"""
    b = parse_scene(x['scene'])
    e = next(e for e in b['ents'] if e['name'] not in x['intended'] and e['name'] not in x['added'] and e['kind'] in SHIPKINDS + ('Path', 'NavPoint'))
    lines = x['scene'].split('\n')
    for i in range(e['line'], e['end'] + 1):
        if 'Party = E Party' in lines[i]: lines[i] = re.sub(r'(Party : )\w+', r'\g<1>Planted', lines[i]); break
    else: raise AssertionError('plant_stray: %s has no Party' % e['name'])
    return '\n'.join(lines)


import copy as _copy
def plants(o):
    """(name, check, mutate) - each must make its check fail"""
    m = o['m']
    def mm(f):
        def g(x):
            x['m'] = _copy.deepcopy(x['m']); f(x['m']); return x
        return g
    def scene_sub(a, b):
        def g(x):
            assert a in x['scene'], a
            x['scene'] = x['scene'].replace(a, b, 1); return x
        return g
    guns = {u['name'] for u in m['units'] if (u.get('ranges') or {}).get('gun') and u.get('type') != 'Submarine' and not u.get('hidden') and u['side'] == m.get('player_party')}
    mv = [c[1] for c in o['changes'] if c[0] == 'move']
    first_moved = next((n for n in mv if n in guns), mv[0] if mv else None)
    subject = first_moved or next(iter(sorted(guns)), None)                      # a mission that moves nothing: any armed ship of the player
    def frame_back(x):
        a, b = parse_scene(x['src_scene']), parse_scene(x['scene'])
        e, f = a['by'][first_moved], b['by'][first_moved]
        lines = x['scene'].split('\n'); lines[f['fline']] = a['lines'][e['fline']]; x['scene'] = '\n'.join(lines); return x
    def stray(x): x['scene'] = plant_stray(x); return x
    def put(x, px, pz):
        b = parse_scene(x['scene']); f2 = b['by'][subject]
        lines = x['scene'].split('\n'); lines[f2['fline']] = frame_line(lines[f2['fline']], px, pz); x['scene'] = '\n'.join(lines)
        x['changes'] = x['changes'] + [('move', subject, '', '')]
        return x
    def on_land(x):                                                                 # the highest point of this map's land on a 1 km grid (a fixed point was water on the Okinawa map)
        W = world_of(x['scene'])
        if W is None: return put(x, -7270.0, 1877.0)                                # no heightmap readers: the land check does not run at all
        hx, hz = (m['map'].get('border_x') or 40000) / 2.0 - 500, (m['map'].get('border_y') or 40000) / 2.0 - 500
        g = [(a, b) for a in range(int(-hx), int(hx), 1000) for b in range(int(-hz), int(hz), 1000)]
        hh = list(W.height([float(a) for a, _ in g], [float(b) for _, b in g])); k = hh.index(max(hh)); return put(x, float(g[k][0]), float(g[k][1]))
    def off_map(x): return put(x, (m['map'].get('border_x') or 40000) + 500.0, 0.0)
    def in_range(x):
        mm_ = x['m']; foes = [u for u in mm_['units'] if u['side'] != mm_['player_party'] and not u['hidden'] and u.get('cat', 'ship') == 'ship']
        if not foes:                                                                # no enemy ship at the start: water 3 km from an armed base (on land the land check would catch it, not the range check)
            W = world_of(x['scene'])
            for b in (b for b in mm_['bases'] if b['side'] != mm_['player_party'] and (b.get('ranges') or {}).get('gun')):
                q = [(b['x'] + 3000.0 * math.sin(k * math.pi / 8), b['z'] + 3000.0 * math.cos(k * math.pi / 8)) for k in range(16)]
                hh = W.height([a for a, _ in q], [c for _, c in q]) if W else [-99.0] * 16; k = min(range(16), key=lambda i: hh[i])
                if hh[k] < -10: return put(x, *q[k])
        tgt = foes[0]
        return put(x, tgt['x'] + 3000.0, tgt['z'])
    def no_translation(x):
        x['langs'] = dict(x['langs']); L = dict(x['langs']['vi']); k = sorted(x['expect']['vi'])[0]; L.pop(k, None); x['langs']['vi'] = L; return x
    def english_changed(x):
        x['en'] = dict(x['en']); k = sorted(x['expect']['en'])[0]; x['en'][k] = x['en'][k] + ' (old)'; return x
    def bad_wave(mj):
        mj['stages'][-1]['waves'].append({'group': 'NoSuchGroup', 'at': {'t': 0}})
    def unknown_field(mj):
        mj['stages'][0]['end'] = {'any': [mj['stages'][0]['end'], {'when': 'Mission.NoSuchFlag'}]}
    def count_shift(mj):
        r = next(r for r in mj['unit_select']['rows'] if r['type'] != 'plane'); r['count'] += 1
    def lua_syntax(x):
        f = m['mk'].get('tick') or m['mk']['think']
        x['lua'] = re.sub(r'(?m)^function %s\s*\([^)]*\)' % re.escape(f), 'function %s(' % f, x['lua'], count=1); return x
    def unknown_rule(mj): mj['rules'].pop(sorted(rules_of(mj))[0])
    def bad_quiet(mj): next(s for s in mj['stages'] if s.get('pace') == 'quiet')['quiet'].pop('contact_range')
    def checkpoint_order(mj): next(s for s in mj['stages'] if s.get('checkpoint') is None or s['n'] == len(mj['stages']))['checkpoint'] = 0
    def no_load_hook(mj): mj['mk']['hooks'].pop('load')
    def no_apply(x):
        f = m['effects'][0]['apply']; x['lua'] = re.sub(r'\bfunction\s+%s\s*\(' % re.escape(f), 'function %s_X(' % f, x['lua']); return x
    def missing_entity(x):
        g = next(g for g in x['m']['groups'] if g.get('spawn', 'start') == 'start' and g['side'] == x['m']['player_party'])
        return scene_sub('entity "%s" (' % g['leader'], 'entity "%s_X" (' % g['leader'])(x)
    land = bool((m.get('map') or {}).get('landscapes'))                            # open sea: nothing to run aground on
    P = [('missing_entity', 'C2', missing_entity), ('stray_edit', 'C5', stray), ('count_shift', 'C7', mm(count_shift))]
    if first_moved: P.append(('frame_not_written', 'C5', frame_back))
    if subject: P += [('on_land', 'C6', on_land) if land else ('off_map', 'C6', off_map), ('in_range', 'C6', in_range)]
    if m_runtime(o):
        P += [('lua_syntax', 'C1', lua_syntax), ('bad_wave', 'C3', mm(bad_wave)), ('unknown_field', 'C3', mm(unknown_field)),
              ('no_translation', 'C4', no_translation), ('english_changed', 'C4', english_changed)]
        if rules_of(m): P.append(('unknown_rule', 'C3', mm(unknown_rule)))
        if any(s.get('pace') == 'quiet' for s in m['stages']): P.append(('bad_quiet', 'C3', mm(bad_quiet)))
        if uses_checkpoints(m): P += [('checkpoint_order', 'C3', mm(checkpoint_order)), ('no_load_hook', 'C3', mm(no_load_hook))]
        if m.get('effects'): P.append(('no_apply', 'C3', no_apply))
    return sorted(P, key=lambda p: p[1])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('json')
    ap.add_argument('--out')
    ap.add_argument('--src', help='stage folder (overlay/ ...) read before the game')
    ap.add_argument('--check', action='store_true', help='compile into a temporary folder, run the checks and their plants')
    ap.add_argument('--head', metavar='FILE', help='write only the MKT table of the flight tail')
    ap.add_argument('--keep', action='store_true', help='--check: keep the temporary folder')
    a = ap.parse_args()
    jp = os.path.abspath(a.json if os.path.exists(a.json) else os.path.join(HERE, a.json))
    m = json.load(open(jp, encoding='utf-8'))
    if m.get('format') != 'missionkit/1': raise SystemExit('%s: format %r, want missionkit/1' % (jp, m.get('format')))
    if a.head: write_flight_head(m, os.path.abspath(a.head)); return 0
    if not a.check and not a.out: raise SystemExit('--out DIR (or --check)')
    out = tempfile.mkdtemp(prefix='mk_compile_') if a.check else os.path.abspath(a.out)
    src = os.path.abspath(a.src) if a.src else None
    b = build(m, jp, out, src)
    n = {}
    for c in b['changes']: n[c[0]] = n.get(c[0], 0) + 1
    print('compiled %s -> %s: %d files, changes %s' % (m['id'], out, len(b['files']), ' '.join('%s %d' % kv for kv in sorted(n.items()))))
    lr = b['meta']['loc']
    print('  lockit: %d keys x 5 languages, Thai table: %s (+%d clusters), atlases rebuilt: %s' % (len(m.get('strings') or {}), lr['thai_table'], lr['thai_new'],
          ', '.join('%s %s +%d%s' % (r['lang'], r.get('font', ''), r.get('added', 0), (' MISSING ' + ' '.join(r['missing'])) if r.get('missing') else '') for r in lr['fonts']) or 'none'))
    o = load_state(m, b, src)
    world = world_of(o['scene'])
    res = run_checks(o, world)
    rc = 0
    for k in ('C1', 'C2', 'C3', 'C4', 'C5', 'C6', 'C7'):
        extra = (' [%s]' % res['C1_how']) if k == 'C1' else (' [land test %s]' % ('heightmap' if world is not None else 'NOT RUN')) if k == 'C6' else ''
        print('%s %s%s' % (k, 'PASS' if not res[k] else 'FAIL (%d)' % len(res[k]), extra))
        for x in res[k][:12]: print('   ', x)
        if res[k]: rc = 1
    if a.check:
        missed = []
        for name, chk, f in plants(o):
            x = f(_copy.copy(o))
            if chk == 'C1':
                e, _ = c1_lua({'mission': x['lua']}); bad = [v for v in e.values() if v]
            else:
                bad = {'C2': c2_entities, 'C3': c3_mk, 'C4': c4_lockit, 'C5': c5_scene, 'C7': c7_unitsel}[chk](x) if chk != 'C6' else c6_place(x, world)
            if not bad: missed.append(name)
            print('  plant %-17s %s %s' % (name, chk, ('caught: ' + bad[0][:110]) if bad else 'MISSED'))
        print('plants: %d of %d caught%s' % (len(plants(o)) - len(missed), len(plants(o)), (' MISSED ' + ', '.join(missed)) if missed else ''))
        if missed: rc = 1
        if not a.keep: shutil.rmtree(out, ignore_errors=True)
        else: print('kept', out)
    return rc


if __name__ == '__main__':
    sys.exit(main())
