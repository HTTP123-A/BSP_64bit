"""make_all_unlocked.py - a TEST player profile with everything done: every single-player mission completed (all three difficulty slots), gold / silver /
bronze of every mission, every medal / bonus word the game data names, every achievement at its top value. For test packages and flights only.
NEVER writes into a real save: the owner's saves (game user folder, Documents\\Battlestations-Pacific, MOD\\hybrid profiles) are refused as --out;
the real save on the main PC is versioned by tools/mod/bsptool/save_guard.py and is not touched here.

  python -B make_all_unlocked.py [--data STAGE_OVERLAY] [--out DIR] [--name Tester] [--plain] [--check] [--plant]
    --data  a stage overlay (e.g. D:\\BSP_work\\b208\\data_menu\\overlay) read before the game folder: the profile then knows that release's mission ids
    --out   folder that receives save\\0\\player + save\\0\\valid (default tools\\save\\out\\all_unlocked); copy it to
            <test package>\\user\\user_folders\\csidl_5\\Battlestations-Pacific\\ (the 64-bit game keeps its saves in its own user folder)
    --plain write the profile as plain Lua text (storage.cpp reads files that start with "Play" as text); default = the game's own packed form
Profile file (src/x64/clean/own/mission/storage.cpp): blocks of [4-byte length][zlib stream of <= 64 KB text], the first 6 bytes of every block XOR
C7 04 0F 48 FE 4C. Text = "PlayerProfile = { ... }" (the form tools/mod/autotest/profcmp.py unpacks).
What unlocks what (scene/profile_is_unlock_satisfied.cpp): a word is fulfilled by a completed mission id, a name in Unlocks / Bonus, a counter > 0 in
Achievements, or bought content. Missions are completed by Score.missionScores[id].sum.mission_completed (mission_progress.cpp, keyed by the id string).
Checks (--check): the file unpacks to the same text, braces balance, every single-player id of the menu is completed and has its three medals,
every achievement of achievements.lua is at its top value. --plant: one mission left out / one achievement low / one block mask wrong -> caught.
"""
import os, re, sys, zlib

HERE = os.path.dirname(os.path.abspath(__file__))
GAME = r'C:\BSP\BSP_Source\out\game'
QUICK = os.path.join(HERE, 'quick_default')
MASK = bytes([0xC7, 0x04, 0x0F, 0x48, 0xFE, 0x4C])
BLOCK = 65536
DEFAULT_DATA = r'D:\BSP_work\b2010\data_B2010b\overlay'                 # the release overlay the flights use (its missiontree has groups 0..6)
REAL_SAVES = [os.path.join(GAME, 'user'), os.path.join(os.path.expanduser('~'), 'OneDrive', 'Documents', 'Battlestations-Pacific'), os.path.join(os.path.expanduser('~'), 'Documents', 'Battlestations-Pacific'),
              r'C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game\profiles', r'C:\BSP\Battlestation Pacifics\BSP_Modded\user']


def arg(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def rd(rel, data):
    for base in ([data] if data else []) + [GAME]:
        p = os.path.join(base, rel)
        if os.path.exists(p): return open(p, 'rb').read().decode('latin1')
    raise FileNotFoundError(rel)


def strip_comments(t):
    return re.sub(r'--[^\n]*', '', re.sub(r'--\[\[.*?\]\]', '', t, flags=re.S))


def menu_ids(data):
    """active single-player mission ids of MissionTree.missionGroups (multiMissionInfos left out)"""
    t = strip_comments(rd('scripts/datatables/missiontree.lua', data))
    t = t[:t.index('MissionTree["multiMissionInfos"]')]
    ids = re.findall(r'\["id"\]\s*=\s*"([^"]+)"', t)
    return list(dict.fromkeys(ids))


def achievements(data):
    """{name: top value}: the last number of Params (RANK: the index of its top step)"""
    t = strip_comments(rd('scripts/datatables/achievements.lua', data)); out = {}
    for m in re.finditer(r'Achievements\["(\w+)"\]\s*=\s*\{', t):
        body = t[m.end():t.find('Achievements[', m.end()) if t.find('Achievements[', m.end()) > 0 else len(t)]
        p = re.search(r'\["Params"\]\s*=\s*\{([^}]*)\}', body)
        nums = [float(x) for x in re.findall(r'\]\s*=\s*(-?[\d.]+)', p[1])] if p else []
        if not nums: continue
        out[m[1]] = len(nums) - 1 if m[1] == 'RANK' else int(max(nums))
    return out


def medal_words(data):
    """every <X>_GOLD / _SILVER / _BRONZE (and _SCORING_) word in the game's Lua: (unlock words, bonus words)"""
    words = set()
    for base in ([data] if data else []) + [GAME]:
        root = os.path.join(base, 'scripts')
        for a, _, fs in os.walk(root):
            for f in fs:
                if f.lower().endswith('.lua'):
                    words |= set(re.findall(r'"([A-Za-z0-9_]+_(?:GOLD|SILVER|BRONZE|gold|silver|bronze))"', open(os.path.join(a, f), 'rb').read().decode('latin1')))
    unl = sorted(w for w in words if '_SCORING_' not in w.upper())
    return unl, sorted(w for w in words if '_SCORING_' in w.upper())


def lua_list(items, ind):
    return ''.join('%s[%d] = "%s",\n' % (ind, i, w) for i, w in enumerate(items))


def mission_score(mid, ind):
    i1, i2, i3, i4 = ind + '\t', ind + '\t\t', ind + '\t\t\t', ind + '\t\t\t\t'
    total = 5000
    slots = ''.join('%s[%d] = {\n%s["completed"] = 1,\n%s["score"] = %d,\n%s},\n' % (i3, k, i4, i4, total, i3) for k in range(3))
    return ('%s["%s"] = {\n%s["sum"] = {\n%s["play_time"] = 600.000000,\n%s["mission_completed"] = 1,\n%s["ranking"] = 3,\n%s["completion_time"] = 600.000000,\n'
            '%s["TotalScores"] = {\n%s%s["winnerMode"] = 0,\n%s},\n%s["total"] = {\n%s["mission"] = %d,\n%s["action"] = 0,\n%s["ship"] = 0,\n%s["plane"] = 0,\n'
            '%s["command"] = 0,\n%s["badge"] = 0,\n%s["total"] = %d,\n%s},\n%s["ScoreMaps"] = {\n%s},\n%s["trace"] = {\n%s},\n%s["objective"] = {\n%s},\n'
            '%s["map_usage"] = 0.000000,\n%s["usedSlot"] = 0,\n%s},\n%s["count"] = 1,\n%s},\n') % (
        ind, mid, i1, i2, i2, i2, i2, i2, slots, i3, i2, i2, i3, total, i3, i3, i3, i3, i3, i3, total, i2, i2, i2, i2, i2, i2, i2, i2, i2, i1, i1, ind)


def profile_text(data, name):
    ids = menu_ids(data); ach = achievements(data); unl, bonus = medal_words(data)
    unlocks = sorted(set(unl) | {'%s_%s' % (i, m) for i in ids for m in ('gold', 'silver', 'bronze')})
    first = next((i for i in ids if i.startswith('IJN')), ids[0])
    t = 'PlayerProfile = {\n'
    t += '\t["Name"] = "%s",\n\t["Version"] = 2,\n\t["Voice"] = true,\n\t["Difficulty"] = 0,\n\t["SelectedDifficulty"] = 0,\n' % name
    t += '\t["JapanNoseArt"] = 1,\n\t["AlliedNoseArt"] = 1,\n\t["DropRateTC"] = 0,\n\t["DropRateDC"] = 0,\n\t["SelectedMissionID"] = "%s",\n' % first
    t += '\t["Bonus"] = {\n' + lua_list(bonus, '\t\t') + '\t},\n'
    t += '\t["Unlocks"] = {\n' + lua_list(unlocks, '\t\t') + '\t},\n'
    t += '\t["AllSeenHints"] = {\n\t},\n'
    t += ('\t["SavedLobbyFilters"] = {\n\t\t["filterPlayerCount"] = 0,\n\t\t["filterFreeSlots"] = 0,\n\t\t["filterLatency"] = 0,\n\t\t["arraySize"] = 9,\n'
          + ''.join('\t\t[%d] = %s,\n' % (k, 'true' if k < 5 else 'false') for k in range(9)) + '\t},\n')
    t += '\t["Achievements"] = {\n' + ''.join('\t\t["%s"] = %d,\n' % (k, v) for k, v in sorted(ach.items())) + '\t},\n'
    t += '\t["Score"] = {\n\t\t["singleBestScores"] = {\n' + ''.join('\t\t\t["%s"] = 5000,\n' % i for i in ids) + '\t\t},\n'
    t += '\t\t["MultiScores"] = {\n\t\t},\n\t\t["missionScores"] = {\n' + ''.join(mission_score(i, '\t\t\t') for i in ids) + '\t\t},\n\t},\n}\n'
    return t, ids, ach, unlocks


def pack(text):
    raw = text.encode('latin1'); out = b''
    for at in range(0, len(raw), BLOCK):
        z = zlib.compress(raw[at:at + BLOCK])
        blk = bytearray(len(z).to_bytes(4, 'little') + z)
        for i in range(6): blk[i] ^= MASK[i]
        out += bytes(blk)
    return out


def unpack(data):
    if data[:4] in (b'Play', b'Opti', b'BSP_', b'Save'): return data.decode('latin1')
    out, at = b'', 0
    while at < len(data):
        head = bytearray(data[at:at + 6])
        if len(head) < 6: raise ValueError('cut block at %d' % at)
        for i in range(6): head[i] ^= MASK[i]
        n = int.from_bytes(head[:4], 'little')
        if n > len(data) - at - 4: raise ValueError('block length %d beyond the end' % n)
        out += zlib.decompress(bytes(head[4:6]) + data[at + 6:at + 4 + n]); at += 4 + n
    return out.decode('latin1')


class Nil: pass


def parse_lua(t):
    """the profile text as the game's Lua sees it: {key: value}, keys str / int, values number / str / bool / dict"""
    at = [0]
    def ws():
        while at[0] < len(t) and t[at[0]] in ' \t\r\n': at[0] += 1
    def value():
        ws(); c = t[at[0]]
        if c == '{':
            at[0] += 1; d = {}
            while True:
                ws()
                if t[at[0]] == '}': at[0] += 1; return d
                if t[at[0]] != '[': raise ValueError('key expected at %d' % at[0])
                at[0] += 1; k = value(); ws()
                if t[at[0]:at[0] + 1] != ']': raise ValueError('] expected at %d' % at[0])
                at[0] += 1; ws()
                if t[at[0]] != '=': raise ValueError('= expected at %d' % at[0])
                at[0] += 1; d[k] = value(); ws()
                if t[at[0]] == ',': at[0] += 1
        if c == '"':
            e = t.index('"', at[0] + 1); v = t[at[0] + 1:e]; at[0] = e + 1; return v
        m = re.match(r'true|false|-?\d+(?:\.\d+)?(?:[eE][-+]?\d+)?', t[at[0]:])
        if not m: raise ValueError('value expected at %d' % at[0])
        at[0] += len(m[0]); w = m[0]
        return w == 'true' if w in ('true', 'false') else (float(w) if '.' in w or 'e' in w.lower() else int(w))
    m = re.match(r'\s*(\w+)\s*=', t)
    if not m: raise ValueError('no "Name =" at the start')
    at[0] = m.end(); return {m[1]: value()}


def game_read(t, tree_ids, strict_old_exe=True):
    """walks the profile as Profile::read / MissionProgress::read / ScoreRecord::read (src/x64/clean/own/mission) open it: a part they open
    without asking has() must be a table (else the game indexes nil: STOP). strict_old_exe: also the parts exes before fix2311 opened unasked
    (missionScores[id].sum, sum.trace). Every mission id must be one of the tree (an id the tree lacks is caught here, the game keeps it unused)."""
    bad = []
    try: root = parse_lua(t)
    except Exception as x: return ['parse: %s' % x]
    def need(d, k, where):
        v = d.get(k, Nil) if isinstance(d, dict) else Nil
        if not isinstance(v, dict): bad.append('%s["%s"] is %s, the game opens it unasked (STOP)' % (where, k, 'missing' if v is Nil else type(v).__name__)); return None
        return v
    p = need(root, 'PlayerProfile', '')
    if p is None: return bad
    for k in ('Voice', 'Difficulty', 'SelectedMissionID'):
        if k not in p: bad.append('PlayerProfile["%s"] missing (read unasked)' % k)
    need(p, 'Unlocks', 'PlayerProfile')
    sc = need(p, 'Score', 'PlayerProfile')
    if sc is None: return bad
    ms = sc.get('missionScores')
    if ms is None: return bad
    need(sc, 'singleBestScores', 'Score')
    if not isinstance(ms, dict): return bad + ['Score["missionScores"] is not a table']
    tree = set(tree_ids)
    for mid, one in ms.items():
        if not isinstance(one, dict): bad.append('missionScores["%s"] is not a table' % mid); continue
        if str(mid) not in tree: bad.append('missionScores["%s"]: no such mission in the overlay missiontree' % mid)
        if strict_old_exe:
            s_ = need(one, 'sum', 'missionScores["%s"]' % mid)
            if s_ is not None: need(s_, 'trace', 'missionScores["%s"].sum' % mid)
    for mid in tree:
        if mid not in ms: bad.append('tree mission %s has no missionScores entry' % mid)
    return bad


def checks(data_bytes, ids, ach):
    bad = []
    try: t = unpack(data_bytes)
    except Exception as x: return ['unpack: %s' % x]
    if not t.startswith('PlayerProfile = {'): bad.append('text does not start with PlayerProfile')
    bad += game_read(t, ids)
    if t.count('{') != t.count('}'): bad.append('braces do not balance')
    ms = t[t.find('["missionScores"]'):]
    for i in ids:
        m = re.search(r'\n\t\t\t\["%s"\] = \{\n\t\t\t\t\["sum"\] = \{\n(.*?)\n\t\t\t\t\},' % re.escape(i), ms, re.S)
        if not m or '["mission_completed"] = 1' not in m[1]: bad.append('mission %s not completed' % i); continue
        for med in ('gold', 'silver', 'bronze'):
            if '"%s_%s"' % (i, med) not in t: bad.append('medal %s_%s missing' % (i, med))
    for k, v in ach.items():
        m = re.search(r'\["%s"\] = (\d+),' % re.escape(k), t[t.find('["Achievements"]'):])
        if not m or int(m[1]) < v: bad.append('achievement %s below %d' % (k, v))
    return bad


def refuse(out):
    o = os.path.normcase(os.path.abspath(out))
    for r in REAL_SAVES:
        r = os.path.normcase(os.path.abspath(r))
        if o == r or o.startswith(r + os.sep): sys.exit('make_all_unlocked: %s is a real save location, refused' % out)


def main():
    data = arg('--data', DEFAULT_DATA if os.path.isdir(DEFAULT_DATA) else None)
    if not data: sys.exit('make_all_unlocked: give --data <release overlay>: the profile must name the missions of that release\'s missiontree.lua')
    print('mission tree: %s' % os.path.join(data, 'scripts', 'datatables', 'missiontree.lua'))
    out = arg('--out', os.path.join(HERE, 'out', 'all_unlocked')); name = arg('--name', 'Tester')
    refuse(out)
    text, ids, ach, unlocks = profile_text(data, name)
    blob = text.encode('latin1') if '--plain' in sys.argv else pack(text)
    if '--check' not in sys.argv:
        d = os.path.join(out, 'save', '0'); os.makedirs(d, exist_ok=True)
        open(os.path.join(d, 'player'), 'wb').write(blob); open(os.path.join(d, 'valid'), 'wb').write(b'')
        open(os.path.join(d, 'quick'), 'wb').write(open(QUICK, 'rb').read())   # options + key bindings as the game writes them for a new player; without this file every action has no key (no launch, no fire)
        open(os.path.join(out, 'player.txt'), 'w', encoding='latin1').write(text)
        print('profile: %d missions completed, %d unlock words, %d achievements -> %s' % (len(ids), len(unlocks), len(ach), d))
    else:
        p = os.path.join(out, 'save', '0', 'player'); blob = open(p, 'rb').read()
    bad = checks(blob, ids, ach)
    q = os.path.join(out, 'save', '0', 'quick')
    if not os.path.isfile(q) or '"FE_pc.cs_launch"' not in unpack(open(q, 'rb').read()): bad.append('save\\0\\quick missing or without key bindings')
    for b in bad: print('FAIL', b)
    if bad: return 1
    print('checks: unpacks, braces, %d missions completed with 3 medals, %d achievements at top: PASS' % (len(ids), len(ach)))
    if '--plant' in sys.argv:
        plants = {
            'mission_left_out': lambda: pack(text.replace('\t\t\t["%s"] = {\n\t\t\t\t["sum"]' % ids[-1], '\t\t\t["%s_x"] = {\n\t\t\t\t["sum"]' % ids[-1], 1)),
            'achievement_low': lambda: pack(re.sub(r'(\["%s"\] = )\d+' % sorted(k for k in ach if ach[k] > 1)[0], r'\g<1>0', text, count=1)),
            'mission_not_in_tree': lambda: pack(text.replace('\t\t["missionScores"] = {\n', '\t\t["missionScores"] = {\n' + mission_score('NOSUCH99', '\t\t\t'), 1)),
            'sum_without_trace': lambda: pack(text.replace('["trace"] = {', '["traceX"] = {', 1)),
            'mission_without_sum': lambda: pack(text.replace('\t\t\t\t["sum"] = {', '\t\t\t\t["sumX"] = {', 1)),
            'no_unlocks': lambda: pack(text.replace('\t["Unlocks"] = {', '\t["UnlocksX"] = {', 1)),
            'bad_mask': lambda: bytes([blob[0] ^ 0xFF]) + blob[1:] if '--plain' not in sys.argv else b'Xlay' + blob[4:],
        }
        missed = [n for n, f in plants.items() if not checks(f(), ids, ach)]
        print('plants: %d of %d caught%s' % (len(plants) - len(missed), len(plants), (' MISSED ' + ', '.join(missed)) if missed else ''))
        if missed: return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
