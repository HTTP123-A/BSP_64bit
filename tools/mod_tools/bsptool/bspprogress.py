"""bsptool progress: how far hybrid is from "every exe function runs as C/C++" (user 11/12: short page, 4 parts).

One data set -> MOD\\analysis\\dash\\progress.html (+ progress.json, progress.csv) and a one-screen summary.
Percent = (ported + reused + stub + dropped/library) / baseline total (5844); ported/reused/... are unique exe addresses.
Sources, all read only:
  MOD\\native64\\REMAINING_32BIT.md   baseline: summary table (system, functions) = denominator; detail table maps
                                     address -> system, its last column != CHƯA = already found in native source
  MOD\\native64\\PORT_STATUS_*.md     per-job port lists (XONG / CHƯA rows, formats differ: tolerant parser + warnings)
  MOD\\hybrid\\PORT_COVERAGE.md       kept by L: ported / hooked / on per cluster (preferred when present)
  MOD\\agents\\claude3\\*\\            job folders: who works on what, REPORT.md = done
  MOD\\notify\\user_session.txt       last line = the user's last play session
The public outputs carry only names, counts, percentages and times (scrub() cuts addresses, user names, keys, paths)."""
import hashlib
import csv
import datetime
import glob
import html
import io
import json
import os
import re
import time

from bsptext import MOD

NATIVE64 = os.path.join(MOD, 'native64')
REMAINING = os.path.join(NATIVE64, 'REMAINING_32BIT.md')
COVERAGE = os.path.join(MOD, 'hybrid', 'PORT_COVERAGE.md')
MODULES = os.path.join(MOD, 'hybrid', 'modules')
FEATURES = os.path.join(MOD, 'hybrid', 'src', 'ultra', 'features')
KHAC_CSV = os.path.join(NATIVE64, 'clusters_khac.csv')
AGENTS = os.path.join(MOD, 'agents')
CLAUDE3 = os.path.join(AGENTS, 'claude3')
ACTIVE = os.path.join(AGENTS, 'ACTIVE.json')
USER_SESSION =os.path.join(MOD, 'notify', 'user_session.txt')
OUT_DIR = os.path.join(MOD, 'analysis', 'dash')
ACTIVE_MIN = 30
NEWS_MAX = 10
NEWS_LEN = 120

W_CODEX, W_CLAUDE3, W_SUB = 'Codex', 'claude3', 'Điều phối (subagent)'


def _now():
    return datetime.datetime.now()


def _read(path):
    """text of a file (BOM, NUL bytes of mixed UTF-16 output dropped); '' when missing"""
    try:
        with open(path, 'rb') as f:
            b = f.read()
    except OSError:
        return ''
    return b.replace(b'\x00', b'').decode('utf-8-sig', errors='replace')


def _cells(line):
    s = line.strip()
    if not s.startswith('|'):
        return None
    return [c.strip() for c in s.strip('|').split('|')]


def _is_sep(cells):
    return all(re.fullmatch(r':?-{2,}:?', c) for c in cells if c)


def _sysname(s):
    return s.replace('★', '').strip()


# ------------------------------------------------------------------ baseline
def baseline(path=REMAINING):
    """-> (totals {system: functions}, addr {ADDR: system}, native {ADDR} found in native source, warnings)"""
    totals, addr, native, warn = {}, {}, set(), []
    txt = _read(path)
    if not txt:
        return totals, addr, native, [f'không đọc được {os.path.basename(path)}']
    kind = None
    for line in txt.splitlines():
        c = _cells(line)
        if c is None:
            kind = None
            continue
        if _is_sep(c):
            continue
        h = [x.lower() for x in c]
        if kind is None:   # header row of a new table
            if len(c) >= 2 and h[0] == 'hệ' and h[1] == 'hàm':
                kind = 'sum'
            elif len(c) >= 3 and h[0] == 'hệ' and 'địa chỉ' in h[1]:
                kind = 'detail'
            else:
                kind = 'other'
            continue
        if kind == 'sum':
            m = re.match(r'\d+', c[1])
            if m:
                totals[_sysname(c[0])] = totals.get(_sysname(c[0]), 0) + int(m.group())
        elif kind == 'detail' and re.fullmatch(r'[0-9A-Fa-f]{8}', c[1]):
            a = c[1].upper()
            addr.setdefault(a, _sysname(c[0]))
            if 'chưa' not in c[-1].lower():
                native.add(a)
    if not totals:
        warn.append(f'{os.path.basename(path)}: không thấy bảng tổng (Hệ | Hàm)')
    return totals, addr, native, warn


# ------------------------------------------------------------------ PORT_STATUS_*.md
# Per-address state: port (C++ written) > reuse (existing C++ reused) > stub (replaced by a stub) > lib (dropped / replaced by a
# library / compiler-generated) > todo. The formats differ per file, so the state comes from the status cell when there is one,
# else from the row text, else from the nearest heading. Addresses are counted once (a set), whatever the number of files/rows.
STATES = ('port', 'reuse', 'stub', 'lib')
_RANK = {'port': 0, 'reuse': 1, 'stub': 2, 'lib': 3}
_ADDR = re.compile(r'^`?(?:0x([0-9A-Fa-f]{5,8})|([0-9A-Fa-f]{8}))`?$')
_TOKEN = re.compile(r'(?<![0-9A-Za-z_])(?:0x)?([0-9A-Fa-f]{5,8})(?![0-9A-Za-z_])')


def _addr(cell):
    m = _ADDR.match(cell.strip())
    return (m.group(1) or m.group(2)).upper().zfill(8) if m else None


def _state(s):
    """status text -> 'port' | 'reuse' | 'stub' | 'lib' | 'todo' | None (not readable)"""
    s = re.sub(r'chưa thử( trong game)?|chua thu', '', s.lower())
    if re.search(r'\bstub\b|thay stub', s):
        return 'stub'
    if re.search(r'\bbo:|\bbỏ\b|không port|khong port|funclet|cố ý bỏ|thay thư viện|compiler sinh', s):
        return 'lib'
    if 'đã build' in s:
        return 'port'
    if re.search(r'dùng lại|dung lai|đã có|\bda co\b', s):
        return 'reuse'
    if re.search(r'chưa|\bchua\b|\bcòn\b|\bcon lai\b|hoãn|\bhoan\b|không làm', s):
        return 'todo'
    if re.search(r'xong|\bport\b|\bdone\b|khớp|khop|native-only|không hook|khong hook|nohook|\bok\b|\bpass\b|đã port', s):
        return 'port'
    if re.search(r'\bcrt\b|\bstl\b|\beh\b', s):
        return 'lib'
    return None


def _section_state(head):
    """heading -> state of the rows/lines below it, None when unknown (harness, notes ...)"""
    h = re.sub(r'chưa thử( trong game)?', '', head.lower()).strip()
    if re.search(r'thay stub|\bstub\b', h):
        return 'stub'
    if re.search(r'đã có ở module khác', h):
        return 'reuse'
    if re.match(r'(\(cũ\)\s*)?(còn lại|nên làm)', h):
        return 'todo'
    if re.search(r'lượt|xong|đã port|đã có', h):
        return 'port'
    if re.search(r'chưa|còn lại', h):
        return 'todo'
    return None


def _prose(line, sec):
    """a non-table line under a heading -> [(state, text)] (a 'Còn:' tail inside a done line is split off)"""
    low = line.lower()
    if sec is None and not re.search(r'cố ý bỏ|không làm', low):
        return []
    if 'cố ý bỏ' in low:
        return [('lib', line)]
    if 'không làm' in low:
        return [('todo', line)]
    m = re.search(r'\bcòn:', line, flags=re.I)
    if m and sec != 'todo':
        return [(sec, line[:m.start()]), ('todo', line[m.start():])]
    return [(sec, line)]


def parse_port_status(text):
    """one PORT_STATUS file -> ({state: {ADDR}} for the four done states + 'todo', rows with an address but no readable state)

    A table with a 'Trạng thái' column decides per row; a table without one follows its heading ('## Đã port', '## Lượt 2',
    '## Còn lại ...'), a 'Hàm C++' column filled in meaning port; lines outside tables follow the heading too."""
    out = {k: set() for k in STATES + ('todo',)}
    unknown, sec, header, col, cpp = 0, None, None, None, None
    for line in text.splitlines():
        if line.startswith('#'):
            sec = _section_state(line.lstrip('#'))
            header = None
            continue
        c = _cells(line)
        if c is None:
            header = None
            for st, seg in _prose(line, sec):
                for m in _TOKEN.finditer(seg):
                    if re.search(r'\d', m.group(1)) and st:
                        out[st].add(m.group(1).upper().zfill(8))
            continue
        if _is_sep(c):
            continue
        if header is None:
            header = [x.lower() for x in c]
            col = next((i for i, x in enumerate(header) if 'trạng thái' in x), None)
            cpp = next((i for i, x in enumerate(header) if 'hàm c++' in x), None)
            continue
        a = next((x for x in map(_addr, c) if x), None)
        if not a:
            continue
        st = None
        if col is not None and col < len(c):
            st = _state(c[col]) or _state(' '.join(c))
        else:
            st = sec
            if st is None and cpp is not None and cpp < len(c) and c[cpp].strip(' `-'):
                st = 'port'
            if st is None:
                st = _state(' '.join(c))
        if st is None:
            unknown += 1
        else:
            out[st].add(a)
    done = set().union(*(out[k] for k in STATES))
    out['todo'] -= done
    return out, unknown


def port_status(root=NATIVE64):
    """-> ({ADDR: state} best state per address over all files, per-file {name: [done, todo]}, warnings)"""
    best, files, warn = {}, {}, []
    for p in sorted(glob.glob(os.path.join(root, 'PORT_STATUS_*.md'))):
        name = os.path.basename(p)[len('PORT_STATUS_'):-3]
        try:
            d, u = parse_port_status(_read(p))
        except Exception as e:   # noqa: BLE001 - one bad file must not break the page
            warn.append(f'PORT_STATUS_{name}: lỗi đọc ({type(e).__name__})')
            continue
        nd = len(set().union(*(d[k] for k in STATES)))
        files[name] = [nd, len(d['todo'])]
        if not nd and not d['todo']:
            warn.append(f'PORT_STATUS_{name}: không đọc được dòng trạng thái nào')
        elif u:
            warn.append(f'PORT_STATUS_{name}: {u} dòng có địa chỉ nhưng không rõ trạng thái')
        for k in STATES:
            for a in d[k]:
                if a not in best or _RANK[k] < _RANK[best[a]]:
                    best[a] = k
    return best, files, warn


# ------------------------------------------------------------------ hook sites (hybrid modules)
# features site tables (L 11/12): rows `{0x00VA, ...}` without a leading index (ui_hooks / ui_menu_sites / phy_lift_hooks /
# cam_unified ...). Only used for hybrid\src\ultra\features tables, where every row is a hook site.
_FEAT_ROW = re.compile(r'^\s*\{\s*(?:\d+\s*,\s*)?0x0*([0-9A-Fa-f]{5,6})u?\b', re.M)
_SITE_ROW = re.compile(r'^\s*(?:S_\(\s*(?:\d+\s*,\s*)?|\{\s*\d+\s*,\s*)0x0*([0-9A-Fa-f]{5,6})\b', re.M)
_SKIP_DIRS = {'build', 'out', 'test', 'tests', 'tools', 'asm', 'ref', 'obj', 'docs'}


def hook_sites(modules=MODULES, features=FEATURES):
    """-> ({ADDR set}, {module: sites}) read from the site tables: S_(fn, 0xVA, ...) / {fn, 0xVA, ...} rows in the module's
    *sites*, *_game32.cpp and *hooks* sources (and hybrid\\src\\ultra\\features\\*_hooks.inc for the older ports). Read only."""
    addrs, per = set(), {}
    files = []
    for dp, dn, fn in os.walk(modules):
        dn[:] = [d for d in dn if d.lower() not in _SKIP_DIRS and not d.lower().startswith('build') and not d.startswith('_')]
        rel = os.path.relpath(dp, modules).split(os.sep)[0]
        for f in fn:
            lf = f.lower()
            if lf.endswith(('.inc', '.h', '.cpp')) and ('site' in lf or 'hooks' in lf or lf.endswith('_game32.cpp')):
                files.append((rel, os.path.join(dp, f)))
    for pat in ('*_hooks.inc', '*_sites.inc', 'cam_unified.inc'):
        for p in sorted(glob.glob(os.path.join(features, pat))):
            files.append(('ultra/' + re.sub(r'_(hooks|sites)\.inc$|\.inc$', '', os.path.basename(p)), p))
    for mod, p in files:
        rx = _FEAT_ROW if mod.startswith('ultra/') else _SITE_ROW
        got = {m.upper().zfill(8) for m in rx.findall(_read(p))}
        if got:
            per.setdefault(mod, set()).update(got)
            addrs |= got
    return addrs, {k: len(v) for k, v in sorted(per.items())}


# ------------------------------------------------------------------ PORT_COVERAGE.md
_CLUSTER_ALIAS = (('physics', 'physics/flight/ship'), ('flight', 'physics/flight/ship'), ('ship', 'physics/flight/ship'),
                  ('weapon', 'weapon'), ('render', 'render'), ('audio', 'audio'), ('app_core', 'app_core'),
                  ('vfs', 'vfs/asset'), ('camera', 'camera/input'), ('input', 'camera/input'), ('ai', 'AI'),
                  ('scene', 'scene/LOD/visibility'), ('lod', 'scene/LOD/visibility'), ('lua', 'Lua binding'),
                  ('effect', 'effect/particle'), ('particle', 'effect/particle'), ('model', 'model/animation'),
                  ('anim', 'model/animation'), ('ui', 'UI/menu'), ('menu', 'UI/menu'), ('net', 'net/xlive'))


def _cluster_systems(name):
    out = []
    for tok in re.split(r'[\s/,]+', name.split('(')[0].lower()):
        for key, sysn in _CLUSTER_ALIAS:
            if tok == key or tok.startswith(key + '_') or (len(key) > 3 and tok.startswith(key)):
                if sysn not in out:
                    out.append(sysn)
                break
    return out


def parse_coverage(text):
    """-> ({system: [ported, hooked, on]}, warnings). A cluster naming several systems counts for the first one."""
    out, warn, header = {}, [], None
    for line in text.splitlines():
        c = _cells(line)
        if c is None:
            header = None
            continue
        if _is_sep(c):
            continue
        if header is None:
            header = [x.lower() for x in c]
            continue
        if not ('ported' in header and 'hooked' in header and len(c) >= 4):
            continue
        idx = [header.index(k) if k in header else None for k in ('ported', 'hooked', 'on')]
        nums = []
        for i in idx:
            m = re.match(r'\s*(\d+)', c[i]) if i is not None and i < len(c) else None
            nums.append(int(m.group(1)) if m else None)
        sysl = _cluster_systems(c[0])
        if not sysl:
            warn.append(f'PORT_COVERAGE: không gán được cụm "{c[0][:40]}" vào hệ nào')
            continue
        if nums[0] is None:
            warn.append(f'PORT_COVERAGE: cụm "{c[0][:40]}" chưa có số')
            continue
        if len(sysl) > 1:
            warn.append(f'PORT_COVERAGE: cụm "{c[0][:40]}" gộp {len(sysl)} hệ, tính vào {sysl[0]}')
        v = out.setdefault(sysl[0], [0, 0, 0])
        for k, n in enumerate(nums):
            v[k] += n or 0
    return out, warn


# ------------------------------------------------------------------ clusters of "khác"
def khac_clusters(path=KHAC_CSV):
    """clusters_khac.csv -> ({ADDR: cluster}, {ADDR: action})"""
    cl, act = {}, {}
    try:
        with open(path, encoding='utf-8-sig', newline='') as f:
            for r in csv.DictReader(f):
                a = (r.get('addr') or '').strip().upper().zfill(8)
                if a.strip('0'):
                    cl[a], act[a] = (r.get('cluster') or '').strip(), (r.get('action') or '').strip()
    except OSError:
        pass
    return cl, act


def _cluster_label(c):
    return 'thư viện thay (lib_*)' if c.startswith('lib_') else c


# INI section -> installer name in the successful per-site startup records.
INSTALLERS = {
    'dyn64': 'dyncap', 'r4': 'r4shadow', 'wpn': 'wpn', 'exitfix': 'exitfix', 'jetland': 'jetland',
    'alloc': 'alloc', 'sensor': 'sensor sensor64', 'a4s2': 'a4s2',
    'camshadow': 'camshadow', 'fxshadow': 'fxshadow', 'a3tasks': 'a3tasks',
    'shipdrive': 'shipdrive', 'shipphys': 'shipphys', 'ballistic': 'ballistic',
    'animdrive': 'animdrive', 'anim64': 'anim64', 'frame64': 'frame64',
    'vdclass': 'vdclass', 'mmodload': 'mmodload', 'dmgq': 'dmgq',
    'vfs64': 'vfs64', 'fxcam64': 'fxcam64', 'guns': 'guns',
}
PORT_INSTALLERS = {'audio_port': 'aup', 'mission_rules': 'mr', 'scene_data': 'scd',
                   'world_geo': 'wgeo', 'app_core': 'appc', 'game_world': 'gw',
                   'platform_core': 'pcore', 'scene_lod': 'slod', 'unit_entity': 'ue',
                   'vfs_asset': 'vfsa'}
# Older installers report success for a group. Addresses here follow their
# Retarget / HookDive / slot tables. Require the matching success record.
GROUP_SITES = {
    'subai': [('air hooked', '85591C'), ('crush hooked', '85592B'),
              ('dive hooked', '936DF8 936DC0')],
    'gunbot': [('7/7 call sites hooked', '9F5BB4 9F5BC1 9F5CDE 9F5CF9 9F5D8E 9F5EA7 8FFF12')],
    'actuator': [('3/3 call sites hooked', '7DE3B1 7DE3D8 7DE400')],
    'coord': [('8/8 call sites hooked', 'A2CAED A2CC56 A2CC48 A2CD39 A1A74E A1CEEF A261BA A2649C'),
              ('tick hooked', 'A32D50'), ('party gate 4/4 sites', 'A18361 A2E124 A3155E A32A63')],
    'safepos': [('GetPosition guarded', '8A7B00')],
    'ocean': [('AdvanceHook', 'B96C94'), ('BuildInitial call sites hooked 3/3', 'B96BFA B96C42 B96C6C')],
    'vfshook': [('installed (slots', 'D691D4 D691B4 D691CC')],
    'scale': [('0051EFDF call ->', '51EFDF')],
    'missionload': [('11 hooks', '8F67B0 469BF0 4E82F0 4EB9B0 4ECA30 4ED690 4E6C00 4EE450 4EE9E0 4E8510 4E7220')],
}

USED_SYSTEM = {'audioport': ('audio_port', 'audio'), 'mrport': ('mission_rules', 'mission_rules'),
               'scdport': ('scene_data', 'scene_data'), 'luaport': ('luabinding', 'Lua binding')}


# coordinator 12/12: enabled sections that do not replace exe game functions, so they never count as "Đang bật"
# (they are listed with the reason on the page, not as "unmapped").
NOT_COUNTED = {
    'replace_all': 'chỉ đổi mặc định của các section khác (đã tính qua các section đó)',
    'heapcheck': 'chỉ kiểm tra heap (an toàn), không thay hàm',
    'luasys': 'hệ thống đang bật: 10 hệ thống Lua chạy bằng C++, không phải hàm exe',
    'msl': 'hệ thống đang bật: dẫn đường tên lửa, không có bảng hàm exe',
    'ai64': 'worker 64-bit; hàm AI tính qua [gunbot]/[coord]/[a3tasks]',
    'dmgq64': 'worker 64-bit của dmgq (dmgq tính riêng)',
    'audio64': 'hệ thống đang bật: 54 import FMOD sang mixer 64-bit (thư viện)',
}


def replace_all_defaults(src=None):
    """(section, key, value) rows of kReplaceAll in hybrid/src/ultra/settings.cpp."""
    if src is None:
        src = _read(os.path.join(MOD, 'hybrid', 'src', 'ultra', 'settings.cpp'))
    m = re.search(r'kReplaceAll\[\]\s*=\s*\{(.*?)\n\};', src, re.S)
    return re.findall(r'\{"(\w+)",\s*"(\w+)",\s*"([^"]*)"\}', m.group(1)) if m else []


def apply_replace_all(cfg, rows=None):
    """[replace_all] enabled=1: a key the ini does not set takes the kReplaceAll value (settings.cpp Find: ini first)."""
    if not (cfg.has_section('replace_all') and cfg['replace_all'].get('enabled') == '1'):
        return
    for sec, key, val in (replace_all_defaults() if rows is None else rows):
        if not cfg.has_section(sec):
            cfg.add_section(sec)
        if key not in cfg[sec]:
            cfg[sec][key] = val


def render_rest_sites(opts, src=None, gate=None):
    """VAs render_rest_install.cpp hooks: replace=1; row flags RR32_HOOKABLE; group bit in groups= (default 0x3f) or
    listed in sites=, not in exclude=; never kRrNoHook / 0xAD4C30; kRrSeh only with seh=1."""
    if opts.get('replace') != '1':
        return set()
    if src is None:
        src = _read(os.path.join(MODULES, 'render_rest', 'src', 'rr_game32.cpp'))
    if gate is None:
        gate = _read(os.path.join(FEATURES, 'rr_gate.inc'))
    def arr(name):
        m = re.search(name + r'\[\]\s*=\s*\{([^}]*)\}', gate)
        return {int(x, 16) for x in re.findall(r'0x[0-9A-Fa-f]+', m.group(1))} if m else set()
    nohook, seh = arr('kRrNoHook') | {0xAD4C30}, arr('kRrSeh')
    hexes = lambda k: {int(x, 16) for x in re.findall(r'[0-9A-Fa-f]{5,8}', opts.get(k, ''))}
    on, off = hexes('sites'), hexes('exclude')
    mask = int(opts.get('groups', '0x3f'), 0)
    out = set()
    for va, grp, fl in re.findall(r'^\s*S_\(\d+,\s*(0x[0-9a-fA-F]+),\s*\'\w\',\s*\d+,\s*(\d+),\s*([^,]+),', src, re.M):
        v = int(va, 16)
        if 'RR32_HOOKABLE' not in fl or v in off:
            continue
        if not (v in on or mask & int(grp)):
            continue
        if v in nohook or (v in seh and opts.get('seh') != '1'):
            continue
        out.add(v)
    return out


def camera_input_sites(opts, src=None):
    """VAs camera_input_install.cpp hooks for these [camera_input] options (only when replace=1)."""
    if opts.get('replace') != '1':
        return set()
    if src is None:
        src = _read(os.path.join(FEATURES, 'cam_hooks.inc'))
    seh_ok = opts.get('seh') == '1'
    lua_ok = seh_ok and opts.get('lua_group') == '1'
    only = {int(x, 16) for x in re.findall(r'[0-9A-Fa-f]{6,8}', opts.get('only', ''))}
    skip = {int(x, 16) for x in re.findall(r'[0-9A-Fa-f]{6,8}', opts.get('skip', ''))}
    out = set()
    for va, seh, lua in re.findall(r'^\s*\{\d+,\s*(0x[0-9A-Fa-f]+),\s*\d+,\s*\{[^}]*\},\s*(true|false),\s*(true|false)\}', src, re.M):
        v = int(va, 16)
        if (seh == 'true' and not seh_ok) or (lua == 'true' and not lua_ok):
            continue
        if (only and v not in only) or v in skip:
            continue
        out.add(v)
    return out


HONEST_IGNORE = {'crash', 'autostart', 'status', 'hud'}   # test-copy keys that do not change what is hooked
PROOF = {}   # filled by honest_sites(): which log proved the count


def _ini_map(path):
    import configparser
    c = configparser.ConfigParser(interpolation=None, inline_comment_prefixes=(';',), strict=False); c.optionxform = str
    c.read_string(_read(path))
    return {(sec, k): v.strip() for sec in c.sections() if sec not in HONEST_IGNORE for k, v in c[sec].items()}


def honest_sites():
    """user 12/12 ("% ao qua"): 'dang bat' = ONLY the VAs a real run of out\\game (or of an exact out\\game copy: same DLL
    md5, same ini but test keys) logged as hooked. No credit from source tables, ini masks or caches of another DLL."""
    out = os.path.join(MOD, 'hybrid', 'out'); game = os.path.join(out, 'game')
    ug = os.path.join(MOD, 'pipeline', 'USER_GAME.txt')   # auto-test 13/12: one line = the folder the user plays from
    if os.path.isfile(ug) and os.path.isfile(os.path.join(_read(ug).strip(), 'bsp_ultra.dll')): game = _read(ug).strip()
    dll = hashlib.md5(open(os.path.join(game, 'bsp_ultra.dll'), 'rb').read()).hexdigest()[:8].upper()
    ini = _ini_map(os.path.join(game, 'bsp_ultra.ini'))
    best = None
    for d in [game] + sorted(glob.glob(os.path.join(out, 'game_*'))):
        lp = os.path.join(d, 'bsp_ultra.log')
        if not os.path.isfile(lp) or not os.path.isfile(os.path.join(d, 'bsp_ultra.dll')):
            continue
        if d != game and (hashlib.md5(open(os.path.join(d, 'bsp_ultra.dll'), 'rb').read()).hexdigest()[:8].upper() != dll
                          or _ini_map(os.path.join(d, 'bsp_ultra.ini')) != ini):
            continue
        tail = _read(lp).rsplit('bsp_ultra loaded md5 ', 1)
        if len(tail) < 2 or not tail[1].upper().startswith(dll):
            continue
        if best is None or os.path.getmtime(lp) > best[0]:
            best = (os.path.getmtime(lp), lp, tail[1])
    # coordinator 12/12: logs of remote smokes kept by startup_raw.ps1 (analysis\\progress_logs\\<dll>_<time>_<target>.log + .ini)
    for lp in glob.glob(os.path.join(MOD, 'analysis', 'progress_logs', dll + '_*.log')):
        ip = lp[:-4] + '.ini'
        if not os.path.isfile(ip) or _ini_map(ip) != ini:
            continue
        tail = _read(lp).rsplit('bsp_ultra loaded md5 ', 1)
        if len(tail) < 2 or not tail[1].upper().startswith(dll):
            continue
        if best is None or os.path.getmtime(lp) > best[0]:
            best = (os.path.getmtime(lp), lp, tail[1])
    PROOF.clear()
    if best is None:
        try:
            st = json.loads(_read(STAGES) or '{}')
        except ValueError:
            st = {}
        for k in ('user_test', 'tested'):   # installed DLL known, its exact ini has no log yet: use the stage's log minus its VAs
            if st.get(k, {}).get('dll') == dll and _stage_sites(st[k]):
                PROOF.update(dll=dll, log=st[k]['log'], stage=k)
                return _stage_sites(st[k]), {}, []
        PROOF.update(dll=dll, log=None)
        return set(), {}, ['(no out\\game-equivalent log for DLL ' + dll + ': run STARTUPRAW of an exact copy)']
    sites = _log_sites(best[2])
    PROOF.update(dll=dll, log=best[1], time=time.strftime('%Y-%m-%d %H:%M', time.localtime(best[0])), sites=len(sites))
    return {f'{va:08X}' for va in sites}, {}, []


# coordinator 13/12 (user: "57% tested, plus a 75% bar: Big test by user"): analysis\\dash\\progress_stages.json holds the last
# fully tested version and the build the user is trying; every number still comes from a real start-up log, minus listed VAs.
STAGES = os.path.join(OUT_DIR, 'progress_stages.json')


def _stage_sites(st, lua=True):
    # the named log first, else the newest start-up log of the same DLL (a wrong name must not show 0%)
    d = os.path.join(MOD, 'analysis', 'progress_logs')
    names = [os.path.join(d, st['log'])] + sorted(glob.glob(os.path.join(d, st['dll'] + '_*.log')), key=os.path.getmtime, reverse=True)
    for lp in names:
        tail = _read(lp).rsplit('bsp_ultra loaded md5 ', 1)
        if len(tail) == 2 and tail[1].upper().startswith(st['dll']):
            break
    else:
        return set()
    return {f'{va:08X}' for va in _log_sites(tail[1], lua)} - {v.upper().replace('0X', '').zfill(8) for v in st.get('minus', [])}


def stages():
    try:
        d = json.loads(_read(STAGES) or '{}')
    except ValueError:
        return []
    cl = khac_clusters()[0]
    nm = {a: (s if s != 'khác' else _cluster_label(cl.get(a, 'khác'))) for a, s in baseline()[1].items()}
    uni = {a for a, s in nm.items() if not s.startswith(('lib_', 'thư viện thay')) and s != 'bo_xlive_stub'}
    out = []
    for k in ('tested', 'user_test'):
        if k in d:
            on = len((_stage_sites(d[k]) & uni) - not_functions())
            out.append(dict(d[k], key=k, on=on, old_pct=round(100.0 * len(_stage_sites(d[k], lua=False) & uni) / len(uni), 1)))
    return out


NOT_FUNCTIONS = os.path.join(OUT_DIR, 'not_functions.txt')


def not_functions():
    """coordinator 13/12: list entries that are no functions (compiler handler stubs, empty, pieces); out of the total"""
    return {x.upper() for x in re.findall(r'^([0-9A-Fa-f]{8})\b', _read(NOT_FUNCTIONS), re.M)}


def _lua_slot_sites(log):
    """coordinator 13/12: script functions replaced through their Lua registration slot, which log no 'hooked' line. Counted only
    when THIS log proves them: luabinding = table rows minus the rows the log says it skipped, and only if that is exactly the
    logged number; luabindhot = its table, only if the logged number is the whole table."""
    sites = set()
    m = re.search(r'luabinding installed=(\d+) replace=(\d)', log)
    if m:
        skipped = set(re.findall(r'luabinding skip (\w+)', log))
        src = _read(os.path.join(FEATURES, 'lua_binding_install.cpp'))
        vas = {int(va, 16) for name, va, writes in re.findall(r'^\s*X\((\w+), (0x\w+), 0x\w+, (true|false)\)', src, re.M)
               if name not in skipped and (writes == 'false' or m[2] == '1')}
        if len(vas) == int(m[1]):
            sites |= vas
    m = re.search(r'luabindhot: mode native, (\d+) binding\(s\) patched', log)
    if m:
        src = _read(os.path.join(MODULES, 'lua_bindhot', 'adapter32', 'lua_bind_hot_feature.cpp'))
        vas = {int(va, 16) for va in re.findall(r'^\s*B\(\w+, 0x\w+, (0x\w+)', src, re.M)}
        if len(vas) == int(m[1]):
            sites |= vas
    return sites


def _log_sites(log, lua=True):
    sites = {int(va, 16) for _, _, va in re.findall(r'^\[[^\]]+\] (\w+)\b([^\n]*?): (?:REPLACE )?hooked ([\dA-F]{8})\b', log, re.M)}
    for pat in (r'wpn \w+: ([0-9A-F]{8}) was asm', r'jetland \d+: ([0-9A-F]{8}) was asm', r'exitfix: call ([0-9A-F]{8}) -> guard',
                r'anim64: [^\n:]+ 0x([0-9A-F]+): slot'):
        sites.update(int(va, 16) for va in re.findall(pat, log))
    # 13/12: replaced by a pointer or a whole-module hook, logged without 'hooked <address>'; counted only when this log shows the module replacing
    if re.search(r'COMP fast_scene mode=replace calls=[1-9]', log): sites |= {0xB1DFF0, 0xB6D990, 0xB748E0}
    if re.search(r'COMP ocean mode=replace calls=[1-9]|OCEANSH,1,\d+,\d+,\d+,[0-9A-F]+,\d,[0-9A-F]+,\d,replace', log): sites.add(0xB95D30)
    return sites | (_lua_slot_sites(log) if lua else set())


def enabled_sites():
    import configparser
    game = os.path.join(MOD, 'hybrid', 'out', 'game')
    cfg = configparser.ConfigParser(interpolation=None, inline_comment_prefixes=(';',), strict=False)
    cfg.read_string(_read(os.path.join(game, 'bsp_ultra.ini')))
    log = _read(os.path.join(game, 'bsp_ultra.log')).rsplit('bsp_ultra loaded', 1)[-1]
    sitemap = json.loads(_read(os.path.join(MOD, 'analysis', 'risk', 'sitemap.json')) or '{}').get('sections', {})
    records = re.findall(r'^\[[^\]]+\] (\w+)\b([^\n]*?): (?:REPLACE )?hooked ([\dA-F]{8})\b', log, re.M)
    active, used, unmapped = set(), {}, []
    apply_replace_all(cfg)
    ran = 'bsp_ultra loaded' in log   # L 12/12: the DLL ran with this ini -> a site counts only if the log shows it hooked
    for section in cfg.sections():
        if section in NOT_COUNTED:
            continue
        opts = cfg[section]
        if not any(opts.get(k) == '1' for k in ('enabled', 'enable', 'replace')):
            continue
        sites = set()
        if section in PORT_INSTALLERS and section in sitemap:
            src = _read(os.path.join(FEATURES, PORT_INSTALLERS[section] + '_install.cpp'))
            excluded = set()
            for label in (['kNoHook'] if opts.get('seh') == '1' else ['kNoHook', 'kSeh']):
                for body in re.findall(label + r'\[\]\s*=\s*\{([^}]*)', src):
                    excluded.update(int(x, 16) for x in re.findall(r'0x[\da-fA-F]+', body))
            installed = {int(va, 16) for label, _, va in records if label == section}
            for va, entry in sitemap[section].items():
                if (installed or ran) and int(va, 16) not in installed:   # L 12/12: see render_rest
                    continue
                bank, bit = divmod(entry['site'], 64)
                key = ('enable_mask', 'enable_mask_hi', 'enable_mask_hi2', 'enable_mask_hi3')[bank]
                if int(opts.get(key, '-1'), 0) & (1 << bit) and int(va, 16) not in excluded:
                    sites.add(int(va, 16))
        elif section == 'render_rest':
            # L 12/12: rr32_sites[] (modules/render_rest/src/rr_game32.cpp) filtered like render_rest_install.cpp
            sites.update(render_rest_sites(opts))
            installed = {int(va, 16) for label, _, va in records if label == 'render_rest'}
            if installed or ran:   # L 12/12: no hook lines after a run = not installed (render_rest +483 was counted from source)
                sites &= installed
        elif section == 'camera_input':
            # coordinator 12/12: step-2 camera port; the site list is the DLL's own guard table (cam_hooks.inc, generated
            # by gen_cam_hooks.py): {id, VA, len, {prologue}, seh, lua_group}. camera_input_install.cpp installs a row when
            # replace=1, unless it needs seh=1 / seh+lua_group=1, and it honours only= / skip= (hex VAs).
            sites.update(camera_input_sites(opts))
            installed = {int(va, 16) for label, _, va in records if label == 'camera_input'}
            if installed or ran:   # L 12/12: no hook lines after a run = not installed (render_rest +483 was counted from source)
                sites &= installed
        elif section == 'luabinding':
            skipped = set(re.findall(r'luabinding skip (\w+)', log))
            src = _read(os.path.join(FEATURES, 'lua_binding_install.cpp'))
            for name, va, writes in re.findall(r'^\s*X\((\w+), (0x\w+), 0x\w+, (true|false)\)', src, re.M):
                only = re.findall(r'\w+', opts.get('only', ''))
                if (name not in skipped and (not only or name in only)
                        and name not in re.findall(r'\w+', opts.get('skip', ''))
                        and (writes == 'false' or opts.get('replace') == '1')):
                    sites.add(int(va, 16))
        elif section == 'luabindhot':
            src = _read(os.path.join(MODULES, 'lua_bindhot', 'adapter32', 'lua_bind_hot_feature.cpp'))
            for name, va in re.findall(r'^\s*B\((\w+), 0x\w+, (0x\w+)', src, re.M):
                binds = opts.get('binds', 'all')
                if binds == 'all' or name in re.findall(r'\w+', binds):
                    sites.add(int(va, 16))
        elif section == 'guns':
            src = _read(os.path.join(MODULES, 'guns', 'src', 'guns_game32.cpp'))
            for bit, va in re.findall(r"^\s*\{(\d+), (0x\w+), \d+, '[AB]'", src, re.M):
                if int(opts.get('replace_mask', '0'), 0) & (1 << int(bit)):
                    sites.add(int(va, 16))
        elif section in INSTALLERS:
            for label, detail, va in records:
                if label.lower() not in INSTALLERS[section].split():
                    continue
                if section in ('camshadow', 'fxshadow'):
                    match = re.search(r'replace id (\d+)', detail)
                    if not match or not int(opts.get('replace_mask', '0'), 16) & (1 << int(match[1])):
                        continue
                sites.add(int(va, 16))
            patterns = {'wpn': r'wpn \w+: ([0-9A-F]{8}) was asm',
                        'jetland': r'jetland \d+: ([0-9A-F]{8}) was asm',
                        'exitfix': r'exitfix: call ([0-9A-F]{8}) -> guard',
                        'anim64': r'anim64: [^\n:]+ 0x([0-9A-F]+): slot'}
            if section in patterns:
                sites.update(int(va, 16) for va in re.findall(patterns[section], log))
        elif section in GROUP_SITES:
            messages = re.findall(r'^\[[^\]]+\] ' + section + r'\b([^\n]*)', log, re.M | re.I)
            if section != 'missionload' or not any('OFF for the rest' in line for line in messages):
                for success, addresses in GROUP_SITES[section]:
                    if any(success in line for line in messages):
                        sites.update(int(a, 16) for a in addresses.split())
        else:
            # Step-2 ports (camera_input, app_core, effect, render_rest, ...) hook with HookJmp labels
            # '<section> <name>' / '<section> lift <VA>' -> take the 'hooked VA' records of the section.
            sites.update(int(va, 16) for label, _, va in records if label == section)
            if not sites:
                # coordinator 12/12: a section switched on at install counts from the config at once: the sites its
                # gate run (same DLL) hooked, analysis/risk/section_sites_installed.json, used while out\game has no log
                # of it yet (the log-based count stays in `used`)
                cache = json.loads(_read(os.path.join(MOD, 'analysis', 'risk', 'section_sites_installed.json')) or '{}')
                ent = cache.get(section) or {}
                dll = os.path.join(game, 'bsp_ultra.dll')
                if ent.get('sites') and os.path.isfile(dll) and hashlib.md5(open(dll, 'rb').read()).hexdigest()[:8].upper() == ent.get('dll'):
                    sites.update(int(va, 16) for va in ent['sites'])
            if not sites:
                unmapped.append(section)
        active.update(f'{va:08X}' for va in sites)
    for counter, (section, system) in USED_SYSTEM.items():
        if section in cfg and any(cfg[section].get(k) == '1' for k in ('enabled', 'replace')):
            values = re.findall(r'\b(?:COMP|BSPCHECK) [^\n]*?\b' + counter + r'_used=(\d+)', log)
            if values:
                used[system] = int(values[-1])
    return active, used, unmapped


# ------------------------------------------------------------------ per-system table
def systems(rem=REMAINING, status_root=NATIVE64, coverage=COVERAGE, khac=KHAC_CSV, hooks=None):
    """-> (rows [{system, total, ported, reused, stub, lib, done, hooked, on, left}], totals dict, warnings, sources)

    Universe = the addresses of REMAINING_32BIT's detail table; the rows of system "khác" are split into clusters by
    clusters_khac.csv. done = ported + reused + stub + lib; left = total - done. A hook site (hook_sites()) or a baseline
    "found in native source" mark counts as ported when no PORT_STATUS row says more; library/dropped clusters of the
    csv (action thay thư viện / bỏ) count as lib unless a PORT_STATUS row says port."""
    totals, addr, native, warn = baseline(rem)
    state, files, w2 = port_status(status_root)
    warn += w2
    cl, act = khac_clusters(khac)
    if not cl:
        warn.append(f'không đọc được {os.path.basename(khac)}: hệ "khác" không chia cụm')
    hs, per_mod = hook_sites() if hooks is None else hooks
    using_game = hooks is None
    active, used, unmapped = honest_sites() if using_game else (set(), {}, [])   # user 12/12: log-proven only
    hs = hs | active
    cov = {}
    if not using_game:
        cov, w3 = parse_coverage(_read(coverage))
        warn.extend(w3)
        if not os.path.isfile(coverage):
            warn.append(f'không có {os.path.basename(coverage)}')
    warn.extend(f'Unmapped enabled section [{section}]' for section in unmapped)
    uni = {}   # ADDR -> row name
    nofn = not_functions() if using_game else set()   # coordinator 13/12: out of the total, the ported and the on numbers alike
    for a, s in addr.items():
        if a in nofn:
            totals[s] = totals.get(s, 1) - 1
            continue
        uni[a] = s if s != 'khác' else _cluster_label(cl.get(a, 'khác (chưa phân cụm)'))
    lp = os.path.join(status_root, 'PORT_STATUS_lua_binding.md')   # that file lists the bindings the baseline filed under other systems
    if os.path.isfile(lp):
        d, _ = parse_port_status(_read(lp))
        for a in set().union(*d.values()):
            if a in uni:
                uni[a] = 'Lua binding'
    n_by = {}
    for a, s in uni.items():
        n_by[s] = n_by.get(s, 0) + 1
    by = {s: {'port': 0, 'reuse': 0, 'stub': 0, 'lib': 0, 'hook': 0} for s in n_by}
    n_hook_only = 0
    for a, s in uni.items():
        st = state.get(a)
        if st is None:
            if act.get(a, '').startswith(('thay thư viện', 'bỏ')):
                st = 'lib'
            elif a in hs or a in native:
                st = 'port'
                n_hook_only += a in hs
        by[s][st or 'todo'] = by[s].get(st or 'todo', 0) + 1
        by[s]['hook'] += a in hs
        by[s]['on'] = by[s].get('on', 0) + (a in active)
    if n_hook_only:
        warn.append(f'{n_hook_only} hàm có site hook nhưng không có dòng PORT_STATUS: tính là đã port')
    rows = []
    for s, n in n_by.items():
        c, cv = by[s], (cov.get(s) or [0, 0, 0])
        done = c['port'] + c['reuse'] + c['stub'] + c['lib']
        hooked = c['hook']
        rows.append({'system': s, 'total': n, 'ported': c['port'], 'reused': c['reuse'], 'stub': c['stub'], 'lib': c['lib'],
                     'done': done, 'hooked': hooked, 'on': c['on'] if using_game else min(hooked, cv[2]), 'on_used': used.get(s), 'left': n - done})
    if len(uni) != sum(totals.values()):
        warn.append(f'bảng chi tiết có {len(uni)} địa chỉ, bảng tổng {sum(totals.values())}')
    rows.sort(key=lambda r: -r['total'])
    t = {k: sum(r[k] for r in rows) for k in ('total', 'ported', 'reused', 'stub', 'lib', 'done', 'hooked', 'on', 'left')}
    pct = lambda k: round(100.0 * t[k] / t['total'], 1) if t['total'] else 0.0   # noqa: E731
    t['on_used'] = sum(used.values()) if used else None
    t.update(pct_done=pct('done'), pct_ported=pct('ported'), pct_hooked=pct('hooked'), pct_on=pct('on'))
    return rows, t, warn, {'port_status': files, 'hook_sites': per_mod, 'hooks_total': len(hs), 'universe': len(uni),
                           'enabled_outside_table': len(active - set(uni)), 'unmapped_sections': unmapped,
                           'outside_table': len(set(state) - set(uni))}


# ------------------------------------------------------------------ who works on what
def _newest(path, since):
    """True when a file under path was modified after `since` (stops at the first hit)"""
    stack = [path]
    while stack:
        d = stack.pop()
        try:
            it = os.scandir(d)
        except OSError:
            continue
        with it:
            for e in it:
                try:
                    if e.is_symlink() or (hasattr(e, 'is_junction') and e.is_junction()):
                        continue   # job 'build' folders are junctions into MOD: they would look busy forever
                    if e.is_dir(follow_symlinks=False):
                        stack.append(e.path)
                    elif e.stat().st_mtime >= since:
                        return True
                except OSError:
                    continue
    return False


def _module_dirs(job, modules=MODULES):
    base = re.sub(r'_\d{4}$', '', re.sub(r'^(review_|port_|cx_|native_)+', '', job))
    return [p for p in (os.path.join(modules, base), os.path.join(modules, base + '_port')) if os.path.isdir(p)]


def worker(jobdir):
    """'Codex' when codex.log is the newest log, 'claude3' when job.log is (and it has no 'limit' line),
    otherwise the coordinator's subagent"""
    logs = []
    for n in ('codex.log', 'job.log'):
        p = os.path.join(jobdir, n)
        if os.path.isfile(p):
            logs.append((os.path.getmtime(p), n, p))
    if not logs:
        return W_SUB
    _, n, p = max(logs)
    if n == 'codex.log':
        return W_CODEX
    if _has_limit(jobdir):
        return W_SUB
    return W_CLAUDE3


def _has_limit(jobdir):
    return any('limit' in l.lower() for l in _read(os.path.join(jobdir, 'job.log')).splitlines())


def _is_done(jobdir):
    return os.path.isfile(os.path.join(jobdir, 'REPORT.md')) or os.path.isfile(os.path.join(jobdir, 'REVIEW.md'))


def active_file(path=ACTIVE):
    """MOD\\agents\\ACTIVE.json (kept by the coordinator) -> ({worker: [jobs]}, updated), None when missing/unreadable"""
    try:
        d = json.loads(_read(path))
    except ValueError:
        return None
    if not isinstance(d, dict) or not isinstance(d.get('jobs'), list):
        return None
    try:                                                                # 13/12: a hand-written list older than 3 h is stale -> file times
        if path == ACTIVE and (_now().replace(tzinfo=None) - datetime.datetime.fromisoformat(str(d.get('updated')))).total_seconds() > 3 * 3600: return None
    except (TypeError, ValueError):
        pass
    work = {}
    for j in d['jobs']:
        if isinstance(j, dict) and j.get('job'):
            work.setdefault(str(j.get('worker') or W_SUB), []).append(str(j['job']))
    return work, str(d.get('updated') or '')


def jobs(root=CLAUDE3, modules=MODULES, active_min=ACTIVE_MIN, now=None, active=ACTIVE):
    """-> {'workers': {name: [jobs]}, 'done_today': n, 'source': 'ACTIVE.json' | 'heuristic', 'updated': str}

    ACTIVE.json wins when present. Otherwise a job runs when it has no REPORT.md and a file of it (or of its module)
    changed in the last active_min minutes; review_* folders whose job.log hit a limit are ghosts and are skipped."""
    now = now or _now()
    since = now.timestamp() - active_min * 60
    af = active_file(active) if active else None
    work, done_today = (af[0] if af else {}), 0
    for d in sorted(glob.glob(os.path.join(root, '*')) + (glob.glob(os.path.join(AGENTS, 'claude2', '*')) if root == CLAUDE3 else [])):
        job = os.path.basename(d)
        if not os.path.isdir(d) or job.startswith(('_', '.')):
            continue
        if _is_done(d):
            rep = os.path.join(d, 'REPORT.md')
            if os.path.isfile(rep) and datetime.datetime.fromtimestamp(os.path.getmtime(rep)).date() == now.date():
                done_today += 1
            continue
        if af or (job.startswith('review_') and _has_limit(d)):
            continue
        if _newest(d, since) or any(_newest(m, since) for m in _module_dirs(job, modules)):
            work.setdefault(worker(d), []).append(re.sub(r'_\d{4}$', '', job))
    return {'workers': work, 'done_today': done_today, 'source': 'ACTIVE.json' if af else 'heuristic',
            'updated': af[1] if af else ''}


# ------------------------------------------------------------------ news
def _md_plain(s):
    return re.sub(r'\s+', ' ', re.sub(r'[*`]|\[([^\]]*)\]\([^)]*\)', lambda m: m.group(1) or '', s)).strip()


def report_headline(text, job):
    """first line of a REPORT.md; a bare 'REPORT <job> (date)' title falls back to the first useful body line"""
    lines = [l.strip() for l in text.splitlines() if l.strip()]
    if not lines:
        return ''
    title = _md_plain(lines[0].lstrip('#'))
    rest = re.sub(r'^REPORT\b\s*[:–—-]?\s*', '', title, flags=re.I)
    rest = re.sub(r'^' + re.escape(job) + r'\b\s*[:–—.-]?\s*', '', rest)
    rest = re.sub(r'\((?:claude\d?|coordinator|\d\d/\d\d)[^)]*\)', '', rest)              # "(claude3, 11/12/2026)"
    rest = re.sub(r'(toàn bộ |mọi thay đổi đều )?chưa thử( trong game)?\.?', '', rest, flags=re.I)
    rest = rest.strip(' .,;:–—-')
    if not re.search(r'\w', rest):
        for l in lines[1:]:
            if l.startswith('#') or l.startswith('|'):
                continue
            t = _md_plain(l.lstrip('-> '))
            if t and 'chưa thử' not in t.lower():
                return t
        return ''
    return rest


def _short(s, n=NEWS_LEN):
    return s if len(s) <= n else s[:n - 1] + '…'


def news(roots=(CLAUDE3, os.path.join(AGENTS, 'claude2')), session=USER_SESSION, now=None, limit=NEWS_MAX):
    """-> [(datetime, text)] newest first: REPORT.md finished in the last 24 h + the user's last play session"""
    now = now or _now()
    ev = []
    for r in roots:
        for p in glob.glob(os.path.join(r, '*', 'REPORT.md')):
            t = datetime.datetime.fromtimestamp(os.path.getmtime(p))
            if now - t > datetime.timedelta(hours=24):
                continue
            job = os.path.basename(os.path.dirname(p))
            h = report_headline(_read(p), job)
            ev.append((t, _short(f'{re.sub(r"_[0-9]{4}$", "", job)}: {h}' if h else job)))
    last = [l for l in _read(session).splitlines() if l.strip()][-1:]
    if last:
        f = [x.strip() for x in last[0].split('|')]
        try:
            t = datetime.datetime.strptime(f[0][:16], '%Y-%m-%d %H:%M')
        except ValueError:
            t = datetime.datetime.fromtimestamp(os.path.getmtime(session))
            f = ['', *f]
        keep = [x for x in f[1:] if x and not x.lower().startswith('summary') and not re.fullmatch(r'\d{8}_\d{6}\S*', x)]
        ev.append((t, _short('Phiên chơi: ' + ', '.join(keep))))
    ev.sort(key=lambda e: e[0], reverse=True)
    return ev[:limit]


# ------------------------------------------------------------------ data + outputs
_SECRET = [re.compile(p, re.I) for p in (r'\b\d{1,3}(\.\d{1,3}){3}\b', r'[A-Z]:\\', r'\\\\', r'\bUsers[\\/]', r'@',
                                          r'\b%s\b' % re.escape(os.environ.get('USERNAME') or 'no-name'), r'BEGIN [A-Z ]*KEY', r'/home/')]


def scrub(text):
    """public outputs: anything that looks like an address, a user name, a key or a full path is cut"""
    for rx in _SECRET:
        text = rx.sub('…', text)
    return text


def collect(probe=True):
    """probe is kept for the command line (--no-probe); the page needs no machine probe any more"""
    rows, tot, warn, src = systems()
    try:
        j = jobs()
    except Exception as e:   # noqa: BLE001 - the page must render anyway
        j, warn = {'workers': {}, 'done_today': 0, 'source': '', 'updated': ''}, warn + [f'quét job lỗi: {type(e).__name__}']
    try:
        nw = news()
    except Exception as e:   # noqa: BLE001
        nw, warn = [], warn + [f'tin mới lỗi: {type(e).__name__}']
    left = sorted((r for r in rows if r['left']), key=lambda r: -r['left'])[:5]
    return {'time': _now().isoformat(timespec='seconds'), 'total': tot, 'systems': rows,
            'top_left': [{'system': r['system'], 'left': r['left']} for r in left],
            'workers': j['workers'], 'done_today': j['done_today'], 'jobs_source': j['source'], 'jobs_updated': j['updated'],
            'news': [{'time': t.isoformat(timespec='minutes'), 'text': x} for t, x in nw],
            'warnings': warn, 'sources': src}


def to_csv(data):
    f = io.StringIO()
    w = csv.writer(f)
    w.writerow(['he', 'tong', 'da_port', 'dung_lai', 'stub', 'bo_thuvien', 'xong', 'da_hook', 'dang_bat', 'on_used', 'con_lai'])
    for r in data['systems']:
        w.writerow([r['system'], r['total'], r['ported'], r.get('reused', 0), r.get('stub', 0), r.get('lib', 0),
                    r.get('done', r['ported']), r['hooked'], r['on'], r.get('on_used'), r['left']])
    t = data['total']
    w.writerow(['TONG', t['total'], t['ported'], t.get('reused', 0), t.get('stub', 0), t.get('lib', 0),
                t.get('done', t['ported']), t['hooked'], t['on'], t.get('on_used'), t['left']])
    return scrub(f.getvalue())


def _e(s):
    return html.escape(str(s if s is not None else ''), quote=True)


_CSS = ('body{font:15px/1.5 system-ui,-apple-system,"Segoe UI",sans-serif;margin:0;background:#f6f7f9;color:#1d2330}'
        'main{padding:10px 12px;max-width:760px;margin:auto}'
        'section{background:#fff;border:1px solid #dde1e8;border-radius:10px;padding:10px 14px;margin:10px 0}'
        'h1{font-size:16px;margin:2px 0}h2{font-size:15px;margin:2px 0 6px}.big{font-size:46px;font-weight:700;margin:0;line-height:1.1}'
        '.muted{color:#6b7280;font-size:13px}.bar{background:#eceff3;border-radius:6px;height:16px;margin:6px 0}'
        '.bar div{background:#4a7bd0;height:100%;border-radius:6px}'
        'table{border-collapse:collapse;width:100%;font-size:13px}td,th{border-bottom:1px solid #eceff3;padding:3px 4px;text-align:right}'
        'td:first-child,th:first-child{text-align:left}ul{margin:4px 0;padding-left:18px}.tw{overflow-x:auto}')


def _header(h):
    c = h['changed']
    bar = lambda p, col: f'<div class=bar><div style="width:{max(0.0, min(100.0, p))}%;background:{col}"></div></div>'   # noqa: E731
    since = lambda k: f'<span class=muted> · đổi lần cuối {_e(c.get(k, "?"))}</span>'   # noqa: E731
    sg = {x['key']: x for x in h.get('stages', [])}
    if 'tested' in sg and 'user_test' in sg:
        a, b = sg['tested'], sg['user_test']
        top = (f'<div style="font-size:14px">Đã kiểm xong ({_e(a["label"])})</div><p class=big>{a["pct"]}%</p>' + bar(a['pct'], '#2e7d32')
               + f'<div>{a["on"]} / {h["game_total"]} hàm</div>'
               + f'<div style="font-size:14px;margin-top:8px"><b>BIG TEST</b>: {_e(b["label"])}</div><p class=big>{b["pct"]}%</p>'
               + bar(b['pct'], '#e08a00') + f'<div>{b["on"]} / {h["game_total"]} hàm <span class=muted>· {_e(b.get("note", ""))}</span></div>'
               + f'<div class=muted>{b["pct"]}% = {b["on"]} / {h["game_total"]}; cách đếm cũ {b.get("old_pct", "?")}%: thêm các hàm script đã chạy C++ '
                 f'mà trước chưa đếm, bỏ {len(not_functions())} đoạn compiler tự sinh, không phải hàm</div>'
               + '<div class=muted>% tính trên các hàm thấy chạy khi chơi (khoảng 20.300 hàm trong cả exe)</div>')
        rest = _header_rest(h, bar, since)
        return top + rest
    return _header_old(h, bar, since)


def _header_rest(h, bar, since):
    t = _header_old(h, bar, since)
    return t[t.index('<div style="margin-top:8px">Đã hook'):]


def _header_old(h, bar, since):
    return (f'<div style="font-size:14px">Đang bật trong out\\game (người chơi đang chạy code C/C++)</div>'
            f'<p class=big>{h["pct_on"]}%</p>' + bar(h['pct_on'], '#2e7d32')
            + f'<div>{h["game_on"]} / {h["game_total"]} hàm code game{since("pct_on")}</div>'
            + f'<div style="margin-top:8px">Đã hook (C/C++ đã nối vào exe, chưa chắc bật): <b>{h["pct_hooked"]}%</b>{since("pct_hooked")}</div>'
            + bar(h['pct_hooked'], '#4a7bd0')
            + f'<div style="margin-top:8px">Code game đã có C/C++: <b>{h["pct_ported"]}%</b> ({h["game_ported"]} / {h["game_total"]}; '
              f'không tính thư viện và xlive){since("pct_ported")}</div>'
            + f'<div class=muted>Thư viện (lib_*: CRT/STL/D3DX, {h["lib_total"]} hàm): thay bằng toolchain x64 khi exe 64-bit, không port tay'
              f'{since("lib_total")}</div>'
            + f'<div class=muted>xlive ({h["xl_total"]} hàm stub): {_e(h["xl_state"])}{since("xl_state")}</div>'
            + '<div class=muted>Bật nhưng không tính vào "Đang bật" (không thay hàm exe): '
            + _e('; '.join(f'[{k}] {v}' for k, v in NOT_COUNTED.items() if k in h.get('enabled_secs', NOT_COUNTED))) + '</div>')


def header_stats(data, persist_dir=None):
    """coordinator/user 11/12 ("why always 82.4%?"): honest, separate header numbers.
    Game code = every row except the statically linked libraries (lib_*: CRT/STL/D3DX, replaced by the x64 toolchain, not
    by porting) and the xlive stub (covered by our own xlive.dll once XLSVC_SMOKE_LG passes). Each number keeps the time
    of its last change in progress_changes.json."""
    rows = data['systems']
    isLib = lambda r: r['system'].startswith('thư viện thay') or r['system'].startswith('lib_')   # noqa: E731
    isXl = lambda r: r['system'] == 'bo_xlive_stub'   # noqa: E731
    g = [r for r in rows if not isLib(r) and not isXl(r)]
    gt = sum(r['total'] for r in g) or 1
    st = {'game_total': gt, 'game_ported': sum(r['ported'] for r in g), 'game_hooked': sum(r['hooked'] for r in g),
          'game_on': sum(r['on'] for r in g), 'lib_total': sum(r['total'] for r in rows if isLib(r)),
          'xl_total': sum(r['total'] for r in rows if isXl(r))}
    for k in ('ported', 'hooked', 'on'):
        st[f'pct_{k}'] = round(100.0 * st[f'game_{k}'] / gt, 1)
    # coordinator 11/12: newest XLSVC_SMOKE_LG* report (LG, LG2, ...) decides; a passing smoke is NOT the gate: "gate pending"
    rep = sorted(glob.glob(os.path.join(MOD, 'pipeline', 'reports', 'XLSVC_SMOKE_LG*_2*.md')), key=os.path.getmtime)
    gate = sorted(glob.glob(os.path.join(MOD, 'pipeline', 'reports', 'XLSVC_GATE*_2*.md')), key=os.path.getmtime)
    xs = 'chờ XLSVC_SMOKE_LG'
    if rep:
        head = _read(rep[-1]).split('\n', 1)[0]
        xs = 'smoke ĐẠT (xlive.dll của ta nạp, vào nhiệm vụ, không crash), chờ gate' if '(PASS)' in head else 'XLSVC_SMOKE_LG chưa đạt'
    # a smoke the pipeline graded INCONCLUSIVE (no check line) but a person verified from its log: analysis\dash\xlive_state.txt
    # (first line = the text, second line = who/when); used until a gate report passes
    manual = os.path.join(OUT_DIR, 'xlive_state.txt')
    if os.path.exists(manual) and (_read(manual).strip().splitlines() or [''])[0].strip():
        xs = _read(manual).strip().splitlines()[0].strip()
    if gate and '(PASS)' in _read(gate[-1]).split('\n', 1)[0]:
        xs = 'đã thay bằng xlive.dll của ta (smoke + gate đạt)'
    st['xl_state'] = xs
    path = os.path.join(persist_dir or OUT_DIR, 'progress_changes.json')
    try:
        ch = json.loads(_read(path) or '{}')
    except ValueError:
        ch = {}
    now = data['time'][:16].replace('T', ' ')
    for k in ('pct_ported', 'pct_hooked', 'pct_on', 'xl_state', 'lib_total'):
        if k not in ch or ch[k][0] != st[k]:
            ch[k] = [st[k], now]
    if persist_dir:   # only write_all (a real publish) records changes; renders and tests only read
        try:
            with open(path, 'w', encoding='utf-8') as f:
                json.dump(ch, f, ensure_ascii=False)
        except OSError:
            pass
    st['changed'] = {k: v[1] for k, v in ch.items()}
    st['stages'] = [dict(x, pct=round(100.0 * x['on'] / gt, 1)) for x in stages()]
    return st


def _exit32():
    """14/12 (user): the way until bsp_hybrid.exe and the 32-bit DLLs are gone. Hand-kept data: analysis\\dash\\exit32.json."""
    try:
        with open(os.path.join(OUT_DIR, 'exit32.json'), encoding='utf-8') as f:
            x = json.load(f)
    except (OSError, ValueError):
        return ''
    n = sum(k[1] for k in x.get('kinds', [])) or 1
    st = {'xong': ('#2e7d32', 'xong'), 'lam': ('#e08a00', 'đang làm'), 'chua': ('#8a8a8a', 'chưa')}
    cnt = lambda k: sum(1 for s in x.get('steps', []) if s[1] == k)   # noqa: E731
    seg = ''.join(f'<div style="width:{100 * k[1] / n:.1f}%;background:{k[2]}"></div>' for k in x.get('kinds', []))
    leg = ''.join(f'<li><span style="color:{k[2]}">■</span> {_e(k[0])}: <b>khoảng {k[1]} hàm ({100 * k[1] / n:.0f}%)</b> <span class=muted>· {_e(k[3])}</span></li>' for k in x.get('kinds', []))
    steps = ''.join(f'<tr><td>{i}. {_e(s[0])}' + (f'<div class=muted>{_e(s[2])}</div>' if s[2] else '')
                    + f'</td><td style="color:{st[s[1]][0]};white-space:nowrap"><b>{st[s[1]][1]}</b></td></tr>' for i, s in enumerate(x.get('steps', []), 1))
    one = x.get('one64') or []
    rows = ''.join(f'<tr><td>{i}. {_e(s[0])}' + (f'<div class=muted>{_e(s[2])}</div>' if s[2] else '')
                   + f'</td><td style="color:{st[s[1]][0]};white-space:nowrap"><b>{st[s[1]][1]}</b></td></tr>' for i, s in enumerate(one, 1))
    top = ('<p style="font-size:15px"><a href="plan.html">📋 Việc còn lại + ước tính công sức →</a></p>'
           '<section><h1>Một chương trình 64-bit duy nhất</h1>'
           f'<p class=big>{sum(1 for s in one if s[1] == "xong")}/{len(one)} mốc</p>'
           f'<div class=tw><table><tr><th>Mốc</th><th>Tình trạng</th></tr>{rows}</table></div></section>') if one else ''
    def grid(title, g):
        return (f'<section><h1>{title}</h1><div class=tw><table><tr>' + ''.join(f'<th>{_e(h)}</th>' for h in g['head']) + '</tr>'
                + ''.join('<tr>' + ''.join(f'<td>{_e(c)}</td>' for c in r) + '</tr>' for r in g['rows'])
                + f'</table></div><div class=muted>{_e(g["note"])}</div></section>')
    if x.get('bars'):   # 15/12 coordinator: progress bars per job (step 10, ship wake...)
        top += '<section><h1>Tiến độ từng việc</h1>' + ''.join(
            f'<div style="margin:8px 0"><b>{_e(b[0])}</b> <span class=muted>{b[1]}% · {_e(b[2])}</span>'
            f'<div class=bar><div style="width:{b[1]}%;background:{"#2e7d32" if b[1] >= 100 else "#e08a00"}"></div></div></div>'
            for b in x['bars']) + '</section>'
    if x.get('news'):
        top += '<section><h1>Tin mới</h1><ul>' + ''.join(f'<li><span class=muted>{_e(a)}</span> {_e(b)}</li>' for a, b in x['news']) + '</ul></section>'
    if x.get('now'):
        top += '<section><h1>Đang làm gì</h1><ul>' + ''.join(f'<li>{_e(a)}</li>' for a in x['now']) + '</ul></section>'
    if x.get('fps'):
        top += grid('Tốc độ', x['fps'])
    if x.get('lanes'):
        top += grid('Mã C++ viết tay hôm nay, từng phần', x['lanes'])
    if not x.get('steps'):   # 16/12: the finished stage table moved to exit32_archive_1612.json
        return top + f'<div class=muted>cập nhật {_e(x["updated"])}</div>'
    return top + ('<section><h1>Mã C++ sạch và các chặng</h1>'
            f'<p class=big>khoảng {x["pct"]}%</p><div class=bar><div style="width:{x["pct"]}%;background:#2e7d32"></div></div>'
            f'<div>{_e(x["pct_range"])} · {cnt("xong")}/{len(x["steps"])} chặng xong, {cnt("lam")} đang làm, {cnt("chua")} chưa bắt đầu</div>'
            '<div style="margin-top:10px">Mã thay exe hiện thuộc loại nào:</div>'
            f'<div class=bar style="display:flex">{seg}</div><ul>{leg}</ul>'
            f'<div class=tw><table><tr><th>Chặng</th><th>Tình trạng</th></tr>{steps}</table></div>'
            f'<div class=muted>đếm bằng coverage.py 14/12 · cập nhật {_e(x["updated"])}</div></section>')


def _pics_json():
    """16/12 coordinator: hand-picked pictures of new work (analysis/dash/pics.json + pics1612/), scp'd once by the coordinator"""
    try:
        j = json.load(open(os.path.join(OUT_DIR, 'pics.json'), encoding='utf-8'))
    except (OSError, ValueError):
        return ''
    cards = ''.join(f'<a href="{_e(x["src"])}" style="flex:1 1 260px;max-width:420px;text-decoration:none;color:inherit"><img loading=lazy alt="" style="width:100%;border-radius:6px" src="{_e(x["src"])}"><div style="font-size:12px">{_e(x["cap"])}</div></a>' for x in j.get('items', []))
    return f'<section><h1>{_e(j.get("title", "Hình mới"))}</h1><div style="display:flex;flex-wrap:wrap;gap:8px">{cards}</div></section>' if cards else ''


def _new_pictures():
    """coordinator 14/12: newest hand-picked pictures (analysis/run_shots_picked, sent by shots_gallery.py) above the numbers"""
    import glob
    root = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'analysis', 'run_shots_picked')
    out = []
    for f in sorted(glob.glob(os.path.join(root, '*', 'run.json')), reverse=True)[:3]:
        j = json.load(open(f, encoding='utf-8')); i = os.path.basename(os.path.dirname(f)); n = min(2, len(j['shots']) - 1)
        out.append(f'<a href="shots.html" style="flex:1 1 240px;max-width:420px;text-decoration:none;color:inherit"><img loading=lazy alt="" style="width:100%;border-radius:6px" src="shots/{i}/{n:02d}_t.jpg">'
                   f'<div style="font-size:12px">{_e(j["name"])} · {_e(j["start"][8:10])}/{_e(j["start"][5:7])} {_e(j["start"][11:16])}</div></a>')
    return '<section><h1>Hình mới nhất</h1><div style="display:flex;flex-wrap:wrap;gap:8px">' + ''.join(out) + '</div></section>' if out else ''


def to_html(data):
    t = data['total']
    pd = t.get('pct_done', t['pct_ported'])
    hm = lambda s: s[11:16] if s[:10] == data['time'][:10] else f'{s[8:10]}/{s[5:7]} {s[11:16]}'   # noqa: E731
    P = ['<!doctype html><html lang="vi"><head><meta charset="utf-8">'
         '<meta name="viewport" content="width=device-width,initial-scale=1"><meta http-equiv="refresh" content="60">'
         f'<title>BSP 64-bit</title><style>{_CSS}</style></head><body><main><p style="font-size:15px"><a href="plan.html">📋 Việc còn lại + ước tính công sức →</a></p>',
         # 16/12 user: no separate pictures tab, no old 32-bit block; only live work + 4-8 newest pictures
         _pics_json() + _exit32() +
         '<details hidden><summary></summary>'
         '<section><h1>Thay hàm của exe bằng mã C/C++ (vẫn chạy trong 32-bit)</h1>'
         + _header(header_stats(data)) +
         '<div class=tw><table><tr><th>Hệ</th><th>Tổng</th><th>Đã port</th><th>Đã hook</th><th>Đang bật</th><th>on_used</th><th>Còn</th></tr>'
         + ''.join(f'<tr><td>{_e(r["system"])}</td><td>{r["total"]}</td><td>{r["ported"]}</td><td>{r["hooked"]}</td>'
                   f'<td>{r["on"]}</td><td>{_e(r.get("on_used"))}</td><td>{r["left"]}</td></tr>' for r in data['systems'])
         + '</table></div>'
         f'<div class=muted>cập nhật {_e(data["time"][:16].replace("T", " "))} · tự tải lại 60 giây</div></section>',
         f'<section><h2>Còn {t["left"]} hàm</h2><ul>'
         + ''.join(f'<li>{_e(r["system"])}: {r["left"]}</li>' for r in data['top_left']) + '</ul></section>',
         '<section><h2>Ai đang nhận việc gì</h2><ul>'
         + (''.join(f'<li><b>{_e(w)}</b>: {len(j)} job · {_e(", ".join(j))}</li>' for w, j in sorted(data['workers'].items()))
            or '<li class=muted>không có job nào đang chạy</li>')
         + '</ul><div class=muted>' + (f'theo ACTIVE.json, cập nhật {_e(data["jobs_updated"].replace("T", " "))} · '
                                       if data.get('jobs_source') == 'ACTIVE.json' else 'đoán theo giờ sửa file · ')
         + f'xong hôm nay: {data["done_today"]} job</div></section>',
         '<section><h2>Tin mới</h2><ul>'
         + (''.join(f'<li><span class=muted>{_e(hm(n["time"]))}</span> {_e(n["text"])}</li>' for n in data['news'])
            or '<li class=muted>chưa có tin</li>') + '</ul></section>']
    if data.get('warnings'):
        P.append('<div class=muted>Cảnh báo nguồn: ' + _e('; '.join(data['warnings'])) + '</div>')
    P.append('</details></main></body></html>')
    return scrub('\n'.join(P))


def public_json(data):
    # coordinator 11/12: the honest header numbers too ('header'); total.pct_done (lib + xlive counted as done) stays only
    # for old readers and is not shown anywhere
    h = {k: v for k, v in header_stats(data).items() if k != 'changed'}
    return scrub(json.dumps(dict(data, header=h), ensure_ascii=False, indent=1, default=str))


def write_all(data, out_dir=OUT_DIR):
    os.makedirs(out_dir, exist_ok=True)
    header_stats(data, persist_dir=out_dir)
    paths = {}
    for name, text in (('progress.csv', to_csv(data)), ('progress.html', to_html(data)), ('progress.json', public_json(data))):
        p = os.path.join(out_dir, name)
        with open(p + '.tmp', 'w', encoding='utf-8', newline='') as f:
            f.write(text)
        os.replace(p + '.tmp', p)
        paths[name] = p
    return paths


def summary_text(data):
    t = data['total']
    h = header_stats(data)   # coordinator 11/12: the same honest numbers as the page header, nothing counted done that isn't
    L = [f'BSP tien do {data["time"][:16]}: dang bat trong out\\game {h["pct_on"]}% ({h["game_on"]}/{h["game_total"]} ham code game), '
         f'da hook {h["pct_hooked"]}%, code game da co C/C++ {h["pct_ported"]}% ({h["game_ported"]}/{h["game_total"]}), con {t["left"]} ham',
         f'  thu vien lib_* ({h["lib_total"]} ham): thay bang toolchain x64 khi exe 64-bit, khong tinh vao %',
         f'  xlive ({h["xl_total"]} ham stub): {h["xl_state"]}, khong tinh vao %',
         f'  "dang bat" = chi cac VA co dong "hooked" trong log that: {PROOF.get("log") or "CHUA CO log cua DLL " + str(PROOF.get("dll"))}'
         f' ({PROOF.get("time", "")}, DLL {PROOF.get("dll", "")}, {PROOF.get("sites", 0)} site)']
    L += [f'  {r["system"]:<22} {r["total"]:>5} port {r["ported"]:>4} lai {r.get("reused", 0):>3} stub {r.get("stub", 0):>3} '
          f'lib {r.get("lib", 0):>4} hook {r["hooked"]:>4} bat {r["on"]:>4} con {r["left"]:>5}'
          for r in data['systems']]
    for w, j in sorted(data['workers'].items()):
        L.append(f'{w}: {len(j)} job ({", ".join(j)})')
    L.append(f'nguon: {data.get("jobs_source")} {data.get("jobs_updated")}')
    L.append(f'xong hom nay: {data["done_today"]} job; tin moi: {len(data["news"])}')
    L += [f'canh bao: {w}' for w in data['warnings']]
    return '\n'.join(L)


def cmd_progress(a):
    try:   # 13/12: a new version of the saves on D: and E: whenever they changed (save_guard.py)
        import save_guard; save_guard.take()
    except Exception as e: print("save_guard:", e, file=__import__("sys").stderr)
    data = collect(probe=not a.no_probe)
    paths = write_all(data, a.out or OUT_DIR)
    print(summary_text(data))
    print('files: ' + ', '.join(paths.values()))
    return 0


def register(sub):
    p = sub.add_parser('progress', help='% exe functions running as C/C++ in hybrid, functions left, who works on what, '
                                         'news -> analysis\\dash\\progress.html/.csv/.json')
    p.add_argument('--no-probe', action='store_true', help='kept for compatibility (no machine probe any more)')
    p.add_argument('--out', help='output folder (default MOD\\analysis\\dash)')
    p.set_defaults(fn=cmd_progress)
