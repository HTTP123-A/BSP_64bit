# menu_maps.py - M1/M2 (B20.11b dlcmap, 23.12): every mission list page of the Single Player menu looks up its map icons on the map it shows,
# and that map has an icon for every mission of the page's group.
#   python -B tools/checks/menu_maps.py [OVERLAY_OR_GAME_DIR] [--plant]      (default C:/BSP/BSP_Source/out/game)
# B20.11 crashed on the owner's PC when "Side Missions - Allies" (page 7, group 4) opened: the listener 5966F0 looked up
# "mission_mappoint_<n>_Icon" on the USN campaign map (group 2: 30 icons) and read address 0 at icon 31 (group 4 has 35 missions).
# Sources read (the code, not copies of it):
#   listener 5966F0     src/x64/clean/own/generated_menu/xmenu5966f0c_01.cpp   kPageMapOffset (listener offsets: screen = listener - 8)
#   page build 597870   src/game/features/last3_list.h                         SelectCampaign: page -> group, screen+110h = map
#   icon clones 58D9E0  src/x64/clean/own/generated_menu/xmenu58d9e0f_01.cpp   group -> map the icons are cloned into
#   page 8 (groups 0 / 5 / 6) re-clones the icons of the listed group into its map (last3_list.h ShowGroupIcons): icons = that group.
#   missiontree.lua     <dir>/scripts/datatables/missiontree.lua (missions per group)
# M1: the listener's map of a page is the map SelectCampaign shows. M2: missions of the page's group <= icons on that map; the group exists.
# Exit 1 = a finding (or a plant not caught with --plant).
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LISTENER = ROOT + '/src/x64/clean/own/generated_menu/xmenu5966f0c_01.cpp'
LAST3 = ROOT + '/src/game/features/last3_list.h'
CLONES = ROOT + '/src/x64/clean/own/generated_menu/xmenu58d9e0f_01.cpp'
PAGE8_GROUPS = (0, 5, 6)                    # Challenges, Training (row key 6), Post-War (row key 7): last3_list.h TrainingPageGroup


def read(p): return open(p, 'rb').read().decode('utf-8', 'replace').replace('\r\n', '\n')


def listener_maps(src):
    m = re.search(r'kPageMapOffset\[\d+\]\s*=\s*\{([^}]*)\}', src)
    if not m: raise ValueError('kPageMapOffset not found in the listener 5966F0')
    vals = [int(v, 0) for v in m[1].split(',') if v.strip()]
    return {page: vals[page] + 8 for page in range(4, 9)}           # listener at screen + 8


def select_campaign(src):
    """page -> (group or None for page 8, screen offset of the map it shows)"""
    body = src[src.index('SelectCampaign(u32 self)'):]
    body = body[:body.index('\n}\n')]
    out = {}
    for m in re.finditer(r'case (\d+):(.*?)(?=\n    case |\n    default:)', body, re.S):
        page, text = int(m[1]), m[2]
        g = re.search(r'selectedCampaign\)\s*=\s*(\d+)\s*;', text)
        mp = re.search(r'M<u32>\(self \+ 0x110\)\s*=\s*M<u32>\(self \+ (0x[0-9A-Fa-f]+)\)', text)
        if not mp: raise ValueError('SelectCampaign case %d: no map (self + 0x110)' % page)
        out[page] = (int(g[1]) if g else None, int(mp[1], 16))
    return out


def clone_maps(src):
    """group -> screen offset of the map 58D9E0 clones its icons into"""
    out = {}
    for m in re.finditer(r'checkIndex<52>\(advance\([^)]*\),\s*(\d+)\)(.*?)(?=checkIndex<52>|\Z)', src, re.S):
        c = re.search(r'GuiWidget_CloneSubtree\(self->guiWidget_114, self->field_([0-9A-Fa-f]+)\)', m[2])
        if c: out[int(m[1])] = int(c[1], 16)
    return out


def group_counts(tree_text):
    """missions per group of MissionTree["missionGroups"], in order"""
    raw = re.search(r'MissionTree\s*\[\s*"missionGroups"\s*\]\s*=\s*\{', strip_lua_keep_keys(tree_text))
    if not raw: raise ValueError('missiontree: MissionTree["missionGroups"] not found')
    t = strip_lua_keep_keys(tree_text)
    i, depth, counts = raw.end(), 1, []
    # walk the braces: depth 2 = a group, its ["missions"] = { at depth 2 opens depth 3, each mission is a { at depth 3
    in_missions = False
    while depth and i < len(t):
        ch = t[i]
        if ch == '{':
            if depth == 1: counts.append(0)
            elif depth == 2 and re.search(r'\["missions"\]\s*=\s*$', t[max(0, i - 40):i]): in_missions = True
            elif depth == 3 and in_missions: counts[-1] += 1
            depth += 1
        elif ch == '}':
            depth -= 1
            if depth == 2: in_missions = False
        i += 1
    return counts


def strip_lua_keep_keys(t):
    """same length as t: comments and strings (but "missionGroups" / "missions") become blanks, so positions agree with t"""
    blank = lambda m: re.sub(r'[^\n]', ' ', m[0])
    out, i, n = [], 0, len(t)
    while i < n:
        if t.startswith('--', i):
            m = re.match(r'--\[(=*)\[.*?\]\1\]', t[i:], re.S) or re.match(r'--[^\n]*', t[i:])
            out.append(blank(m)); i += len(m[0])
        elif t[i] in '"\'':
            m = re.match(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', t[i:])
            if not m: out.append(t[i]); i += 1; continue
            out.append(m[0] if m[0][1:-1] in ('missionGroups', 'missions') else '"' + ' ' * (len(m[0]) - 2) + '"'); i += len(m[0])
        else:
            m = re.match(r'[^-"\']+|-', t[i:]); out.append(m[0]); i += len(m[0])
    return ''.join(out)


def findings(listen, select, clones, counts):
    bad = []
    icons = {}
    for g, off in clones.items(): icons.setdefault(off, {})[g] = counts[g] if g < len(counts) else 0
    for page in range(4, 9):
        if page not in select: bad.append('M1 page %d: SelectCampaign has no case' % page); continue
        group, shown = select[page]
        if listen[page] != shown:
            bad.append('M1 page %d: the listener 5966F0 looks up icons on map +%Xh, the page shows map +%Xh' % (page, listen[page], shown))
        groups = PAGE8_GROUPS if group is None else (group,)
        for g in groups:
            if g >= len(counts):
                if group is not None: bad.append('M2 page %d: group %d is not in the tree (%d groups)' % (page, g, len(counts)))
                continue
            if group is None: have = counts[g]                       # page 8: ShowGroupIcons clones the listed group into its map
            else: have = max(icons.get(listen[page], {0: 0}).values())   # names 1..n per cloned group: the largest group cloned there
            if counts[g] > have:
                bad.append('M2 page %d group %d: %d missions, map +%Xh (looked up by 5966F0) has %d icons -> findChild gives 0 for icon %d (null read)'
                           % (page, g, counts[g], listen[page], have, have + 1))
    return bad


def run(game, listen_src=None, last3_src=None, clones_src=None, tree=None):
    listen = listener_maps(listen_src if listen_src is not None else read(LISTENER))
    select = select_campaign(last3_src if last3_src is not None else read(LAST3))
    clones = clone_maps(clones_src if clones_src is not None else read(CLONES))
    if tree is None:
        p = os.path.join(game, 'scripts', 'datatables', 'missiontree.lua')
        if not os.path.isfile(p): p = 'C:/BSP/BSP_Source/out/game/scripts/datatables/missiontree.lua'
        tree = read(p)
    counts = group_counts(tree)
    return findings(listen, select, clones, counts), counts, listen, select, clones


def plants(game):
    L, S, C = read(LISTENER), read(LAST3), read(CLONES)
    p = os.path.join(game, 'scripts', 'datatables', 'missiontree.lua')
    T = read(p if os.path.isfile(p) else 'C:/BSP/BSP_Source/out/game/scripts/datatables/missiontree.lua')
    vanilla = re.sub(r'(kPageMapOffset\[\d+\]\s*=\s*)\{[^}]*\}', r'\1{0, 0, 0, 0, 0x30C, 0x308, 0x30C, 0x308, 0x318}', L)   # the exe's maps (B20.11 crash)
    cases = [
        ('exe_listener_maps', dict(listen_src=vanilla)),
        ('page7_other_map', dict(last3_src=S.replace('M<u32>(self + 0x110) = M<u32>(self + 0x318);', 'M<u32>(self + 0x110) = M<u32>(self + 0x310);', 1))),
        ('icons_elsewhere', dict(clones_src=C.replace('self->guiWidget_114, self->field_318)', 'self->guiWidget_114, self->field_310)'))),
        ('no_group_4', dict(tree=_drop_groups(T, 4))),
    ]
    missed = []
    for name, kw in cases:
        try:
            bad = run(game, **kw)[0]
            caught = bool(bad); why = bad[0] if bad else ''
        except Exception as e:
            caught, why = True, repr(e)
        print('plant %-18s %s' % (name, ('caught: ' + why[:150]) if caught else 'MISSED'))
        if not caught: missed.append(name)
    return missed


def _drop_groups(tree_text, keep):
    """the tree with only the first `keep` groups (a missing side group)"""
    t = tree_text
    m = re.search(r'MissionTree\s*\[\s*"missionGroups"\s*\]\s*=\s*\{', t)
    s = strip_lua_keep_keys(t)                                    # same length as t: positions agree
    assert len(s) == len(t)
    i, depth, n = m.end(), 1, 0
    while i < len(s):
        if s[i] == '{':
            if depth == 1:
                if n == keep:
                    j, d = i, 0
                    while True:                                   # the end of missionGroups
                        if s[j] == '{': d += 1
                        elif s[j] == '}':
                            d -= 1
                            if d < 0: return t[:i] + t[j:]
                        j += 1
                n += 1
            depth += 1
        elif s[i] == '}': depth -= 1
        i += 1
    return t


if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    game = args[0] if args else 'C:/BSP/BSP_Source/out/game'
    bad, counts, listen, select, clones = run(game)
    for b in bad: print('FAIL ' + b)
    print('MENU MAPS: groups %s; pages 4-8 maps %s; %s' % (counts, ' '.join('%d:+%Xh' % (p, listen[p]) for p in range(4, 9)), 'PASS' if not bad else '%d findings' % len(bad)))
    missed = plants(game) if '--plant' in sys.argv else []
    sys.exit(1 if bad or missed else 0)
