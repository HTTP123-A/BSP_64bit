# keys_patch.py - the keys our mod added become normal rows of the game's Controls menu (rebindable), with defaults that clash with no
# stock key of the same context; and a check that the default keys of the menu have no duplicate inside one context.
#   python -B tools/keys/keys_patch.py stage [ASSETS] [OUT]   writes OUT/before/tables/*.lua (copies) and OUT/after/tables/*.lua (patched)
#                                                             (default ASSETS C:\BSP\BSP_Source\assets, OUT out/keys_stage). Assets are not touched.
#   python -B tools/keys/keys_patch.py check [ASSETS] [--selftest]   patches in memory and checks; --selftest: a plant (X on two actions) must fail
# The game reads three tables (shipped as scripts/datatables/*.lua):
#   Inputs.lua        action numbers (IC_*) and their built-in keys; our rows come from tools/msl_groups/inputs_patch.lua (in assets since 17/12)
#   keyboardsetup.lua the Controls menu: sections, rows { name, { IC_... } } and Conflicts (groups of rows that are live together + pairs
#                     of groups that are live together). The menu marks a key that is bound twice inside one group or a pair (stock),
#                     and our C++ refuses such a key ([input] no_duplicate_keys, menu/binding_guard.cpp).
#   controlpresets.lua the default key of every row (DIK code), by section and row name. A row name may be plain text (BSM rows do that).
import os, re, shutil, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ASSETS = r'C:\BSP\BSP_Source\assets'
FILES = ('Inputs.lua', 'keyboardsetup.lua', 'controlpresets.lua')
SEA = 'FE_pc.cs_sealandaa'
OPTION = 'No duplicate keys'
TOGGLE = '{ "%s", KSST_MOUSE_INVERT, {}, },' % OPTION
PRESET = '["%s"] = 1.000000,' % OPTION
WEAPON_GROUP = 11                      # Conflicts group of the weapon keys 1..4: paired with movement, look, zoom, map, jump-in (X), repair ...
# stock ship rows that no Conflicts group lists, so neither the menu nor the duplicate guard nor the load (B20.51 settings.cpp) saw a key
# shared with them: a saved profile had T = smokescreen and B = sub decoy, which our Target lock (T) / Next shell kind (B) would fire too.
# They are ship keys (IG_SHIP, IG_SUBMARINE) like the weapon keys: members of WEAPON_GROUP.
STOCK_SHIP_ROWS = ('Smokescreen / Sub missile salvo', 'Sub missile (single)', 'Sub decoy')
# (row name in the menu, action, default key name, DIK code). Ordered like WoWs: number keys pick the weapon, a letter next to them steps it.
ROWS = [
    ('Anti-ship missiles', 'IC_MSL_ASM', 'KC_5', 6),
    ('SAM missiles', 'IC_MSL_SAM', 'KC_6', 7),
    ('Next missile type', 'IC_MSL_CYCLE', 'KC_G', 34),
    ('Target lock (crosshair)', 'IC_PICK_TARGET', 'KC_T', 20),   # was X = stock "jump in" (switch ship): T is free in every context
    ('Next shell kind', 'IC_SHELL_CYCLE', 'KC_B', 48),            # branch scale_cpp (21.12): only when Inputs.lua has the row (WoWs: ammo type)
    ('Star shell', 'IC_STAR_SHELL', 'KC_L', 38),                  # branch vlight (22.12, fx/night_light.cpp): only when Inputs.lua has the row
    ('Searchlight', 'IC_SEARCHLIGHT', 'KC_O', 24),                # branch vlight: the own ship's searchlight on / off
    ('Air group preset 1', 'IC_AG_PRESET_1', 'KC_F5', 63),        # fix2311: the carrier air group panel (menu/airgroup_panel.cpp); rows from AG_ACTIONS
    ('Air group preset 2', 'IC_AG_PRESET_2', 'KC_F6', 64),
    ('Air group preset 3', 'IC_AG_PRESET_3', 'KC_F7', 65),
    ('Air group launch all', 'IC_AG_LAUNCH_ALL', 'KC_F8', 66),
    ('Screenshot', 'IC_SCREENSHOT', 'KC_SYSRQ', 183),             # branch shotkey (23.12): own/menu/screenshot_key.cpp; Print Screen (F9..F12 are the stock IC_CHEAT_F* rows, F12 is Steam's)
    ('Fleet merge', 'IC_FLEET_MERGE', 'KC_PGUP', 201),             # aitactics (23.12): merge / split friendly groups (own/ai/tactics.cpp); rows from FLEET_ACTIONS
    ('Fleet split', 'IC_FLEET_SPLIT', 'KC_PGDOWN', 209),
]
# ---- fix2311 (23.12): the keys of the carrier air group panel (src/x64/clean/own/menu/airgroup_panel.cpp). The first version read F5..F8 with
# GetAsyncKeyState, which the 64-bit exe does not import ("GetProcAddress user32!GetAsyncKeyState: not there"): the keys did nothing. Now they
# are input actions like the Support Manager's own (IG_INGAMEALWAYS). Numbers: unnamed in the stock Inputs.lua and no exe call of
# input::wasPressed / isHeld / wasReleased / wentDown / actionRepeats with them (capstone scan of bsp_hybrid.exe 23.12: 104..110 free).
# Preset 1..3 and launch all are Controls menu rows (ROWS); the saves are Shift + the preset's built-in key (a menu row has one key, no Shift),
# not rows of the menu. airgroup_panel.cpp names the same numbers (check_airgroup).
AG_PANEL = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'menu', 'airgroup_panel.cpp')
def _kb(key, shift=None):
    if shift is None: return '{ ["press"] = { IDT_KEYBOARD, %s }, },' % key
    return '{ ["press"] = { IDT_KEYBOARD, %s }, ["and"] = { { IDT_KEYBOARD, %s }, }, },' % (key, shift)
AG_ACTIONS = [   # (name, number, keyboard inputs)
    ('IC_AG_PRESET_1', 104, [_kb('KC_F5')]), ('IC_AG_PRESET_2', 105, [_kb('KC_F6')]), ('IC_AG_PRESET_3', 106, [_kb('KC_F7')]),
    ('IC_AG_SAVE_1', 107, [_kb('KC_F5', 'KC_LSHIFT'), _kb('KC_F5', 'KC_RSHIFT')]),
    ('IC_AG_SAVE_2', 108, [_kb('KC_F6', 'KC_LSHIFT'), _kb('KC_F6', 'KC_RSHIFT')]),
    ('IC_AG_SAVE_3', 109, [_kb('KC_F7', 'KC_LSHIFT'), _kb('KC_F7', 'KC_RSHIFT')]),
    ('IC_AG_LAUNCH_ALL', 110, [_kb('KC_F8')]),
]
# ---- shotkey (23.12): the screenshot key. IC_SCREENSHOT = 111 (unnamed in the stock Inputs.lua, next to the air group numbers), IG_ALWAYS (menus too, like the
# console key), Print Screen (KC_SYSRQ = DIK 183: Raw Input on Windows maps it to 0xB7 (imports/imp_live.cpp), SDL PRINTSCREEN on Linux (native_input.cpp)).
# own/menu/screenshot_key.cpp names the same number (check_screenshot). F12 is Steam's screenshot key and the stock IC_CHEAT_F12 row, so it is not the default.
SHOT_ACTION = ('IC_SCREENSHOT', 111, [_kb('KC_SYSRQ')])
SHOT_SRC = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'menu', 'screenshot_key.cpp')
SHOT_MARK = '-- keys_patch.py shotkey'
def patch_inputs_screenshot(text):
    ic, num, inputs = SHOT_ACTION
    if '[%s] =' % ic in text: return text
    n = nl(text)
    m = re.search(r'(?m)^IC_AG_LAUNCH_ALL = 110[^\n]*\n', text)
    if not m: sys.exit('keys_patch: Inputs.lua has no line IC_AG_LAUNCH_ALL = 110 (the anchor of the screenshot number)')
    text = text[:m.end()] + '%s = %d\t%s%s' % (ic, num, SHOT_MARK, n) + text[m.end():]
    a = re.search(r'(?m)^\t\[IC_AG_LAUNCH_ALL\] =[^\n]*\n\t\{', text)           # the air group rows have a comment between "=" and "{" (patch_inputs_airgroup)
    if not a: sys.exit('keys_patch: Inputs.lua has no row [IC_AG_LAUNCH_ALL] (the anchor of the screenshot row)')
    depth = 0
    for k in range(a.end() - 1, len(text)):
        depth += text[k] == '{'; depth -= text[k] == '}'
        if depth == 0: break
    end = k + 1 + (1 if text[k + 1:k + 2] == ',' else 0)
    row = n + '\t[%s] =\t%s%s\t{%s\t\t["comment"] = "%s",%s\t\t["groups"] = { IG_ALWAYS },%s\t\t["inputs"] = PlatformCompatibility(%s\t\t{%s\t\t\t%s%s\t\t},%s\t\t{}),%s\t},' % (
        ic, SHOT_MARK, n, n, ic, n, n, n, n, inputs[0], n, n, n)
    return text[:end] + row + text[end:]
def check_screenshot(tables, src=None, replace=None):
    """the screenshot action: number unique in Inputs.lua, a row in IG_ALWAYS with Print Screen, and the consumer wired end to end: screenshot_key.cpp asks the
    same number and calls ring::screenshot, replace.cpp installs it (and the Linux boot builds it), ring.cpp sends the note "shot", the renderer takes it"""
    out = []; ic, num, ins = SHOT_ACTION; inputs = code(tables['Inputs.lua']); known = constants(tables['Inputs.lua'])
    by = [k for k, v in known.items() if v == num and k.startswith(('IC_', 'MP_'))]
    if known.get(ic) != num: out.append('Inputs.lua: %s = %s, want %d' % (ic, known.get(ic), num))
    elif len(by) > 1: out.append('Inputs.lua: %d is %s' % (num, ', '.join(by)))
    span = row_span(inputs, ic)
    if not span: out.append('Inputs.lua: no row [%s]' % ic)
    else:
        row = inputs[span[0]:span[1]]
        if 'IG_ALWAYS' not in row: out.append('Inputs.lua %s: not in IG_ALWAYS (dead in a menu or in a mission)' % ic)
        if ins[0] not in row: out.append('Inputs.lua %s: input %s missing' % (ic, ins[0]))
    def cpp(*p): return open(os.path.join(REPO, 'src', 'x64', *p), encoding='utf-8', errors='replace').read()
    s = open(SHOT_SRC, encoding='utf-8').read() if src is None else src
    m = re.search(r'constexpr u32 kAction = (\d+);', s)
    if not m or int(m.group(1)) != num: out.append('screenshot_key.cpp kAction = %s, the row has %d' % (m.group(1) if m else None, num))
    body = re.sub(r'//[^\n]*', '', s)
    if 'ring::screenshot()' not in body: out.append('screenshot_key.cpp does not call ring::screenshot() (the key would do nothing)')
    if 'Application_RunFrame' not in body or 'wrap_fn' not in body: out.append('screenshot_key.cpp does not wrap the frame function')
    if re.search(r'\bGet(?:Async)?KeyState\s*\(', body): out.append('screenshot_key.cpp calls GetAsyncKeyState / GetKeyState (no such import in the 64-bit exe)')
    r = cpp('clean', 'replace.cpp') if replace is None else replace
    if not re.search(r'(?m)^\s+screenshot_key_install\(\);', r): out.append('replace.cpp does not call screenshot_key_install() (module never installed)')
    if 'screenshot_key' not in cpp('clean', 'modules.json'): out.append('modules.json has no module screenshot_key')
    if 'screenshot_key_install' not in cpp('clean', 'linux', 'boot', 'rows_weak.cpp'): out.append('Linux boot: rows_weak.cpp has no screenshot_key_install (it would not link)')
    if 'screenshot_key.cpp' not in cpp('clean', 'linux', 'boot', 'rows.mk'): out.append('Linux boot: rows.mk BOOT_EXTRA does not build screenshot_key.cpp (no key on Linux)')
    if 's == "shot"' not in cpp('renderer', 'src', 'host_dx11', 'bsp_r4host.cpp'): out.append('bsp_r4host.cpp does not take the note "shot" (the renderer would ignore the key)')
    if 'note("shot")' not in cpp('d3d9', 'ring.cpp'): out.append('ring.cpp does not send the note "shot"')
    return out
AG_MARK = '-- keys_patch.py airgroup'
def patch_inputs_airgroup(text):
    if '[IC_AG_PRESET_1] =' in text: return text
    n = nl(text)
    m = re.search(r'(?m)^IC_MSL_ASM = 275[^\n]*\n', text)
    if not m: sys.exit('keys_patch: Inputs.lua has no line IC_MSL_ASM = 275 (the anchor of the air group numbers)')
    names = ''.join('%s = %d\t%s%s' % (ic, num, AG_MARK, n) for ic, num, _ in AG_ACTIONS)
    text = text[:m.end()] + names + text[m.end():]
    span = row_span(text, 'IC_MSL_CYCLE')
    if not span: sys.exit('keys_patch: Inputs.lua has no row [IC_MSL_CYCLE] (the anchor of the air group rows)')
    end = span[1] + (1 if text[span[1]:span[1] + 1] == ',' else 0)
    rows = ''.join(n + '\t[%s] =\t%s%s\t{%s\t\t["comment"] = "%s",%s\t\t["groups"] = { IG_INGAMEALWAYS },%s\t\t["inputs"] = PlatformCompatibility(%s\t\t{%s%s\t\t},%s\t\t{}),%s\t},' % (
        ic, AG_MARK, n, n, ic, n, n, n, n, ''.join('\t\t\t%s%s' % (i, n) for i in inputs), n, n) for ic, _, inputs in AG_ACTIONS)
    return text[:end] + rows + text[end:]
def check_airgroup(tables, panel=None):
    """the air group actions: numbers unique in Inputs.lua, rows in IG_INGAMEALWAYS with their keys, and airgroup_panel.cpp asks the same numbers"""
    out = []; inputs = code(tables['Inputs.lua']); known = constants(tables['Inputs.lua'])
    by = {}
    for k, v in known.items():
        if k.startswith(('IC_', 'MP_')): by.setdefault(v, []).append(k)
    for ic, num, ins in AG_ACTIONS:
        if known.get(ic) != num: out.append('Inputs.lua: %s = %s, want %d' % (ic, known.get(ic), num)); continue
        if len(by.get(num, [])) > 1: out.append('Inputs.lua: %d is %s' % (num, ', '.join(by[num])))
        span = row_span(inputs, ic)
        if not span: out.append('Inputs.lua: no row [%s]' % ic); continue
        row = inputs[span[0]:span[1]]
        if 'IG_INGAMEALWAYS' not in row: out.append('Inputs.lua %s: not in IG_INGAMEALWAYS (dead while the Support Manager shows)' % ic)
        for i in ins:
            if i not in row: out.append('Inputs.lua %s: input %s missing' % (ic, i))
    src = open(AG_PANEL, encoding='utf-8').read() if panel is None else panel
    want = {'kPresetAction': [104, 105, 106], 'kSaveAction': [107, 108, 109], 'kLaunchAllAction': [110]}
    for name, nums in want.items():
        m = re.search(r'constexpr u32 %s(?:\[3\])? = \{?([\d, ]+)\}?;' % name, src)
        got = [int(x) for x in m.group(1).split(',')] if m else None
        if got != nums: out.append('airgroup_panel.cpp %s = %s, the rows have %s' % (name, got, nums))
    if re.search(r'\bGet(?:Async)?KeyState\s*\(', re.sub(r'//[^\n]*', '', src)): out.append('airgroup_panel.cpp calls GetAsyncKeyState / GetKeyState (no such import in the 64-bit exe)')
    return out
# ---- aitactics (23.12): fleet merge / split (src/x64/clean/own/ai/tactics.cpp keys()). Input actions like the air group's (IG_INGAMEALWAYS: they
# work in the 3D view and on the tactical map). Numbers: 118 and 119 are unnamed in the stock Inputs.lua and no exe call of input::actionPressed /
# actionRepeats / isHeld / wasPressed / wasReleased pushes them (byte scan of bsp_hybrid.exe, 23.12, aitactics); 111 = shotkey's IC_SCREENSHOT,
# 112 / 113 = deployzoom's IC_FORM_ZOOM / PAN (other branches), 104..110 = the air group.
TACTICS = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'ai', 'tactics.cpp')
FLEET_ACTIONS = [('IC_FLEET_MERGE', 118, [_kb('KC_PGUP')]), ('IC_FLEET_SPLIT', 119, [_kb('KC_PGDOWN')])]
FLEET_MARK = '-- keys_patch.py fleet'
def patch_inputs_fleet(text):
    if '[IC_FLEET_MERGE] =' in text: return text
    n = nl(text)
    m = re.search(r'(?m)^IC_AG_LAUNCH_ALL = 110[^\n]*\n', text)
    if not m: sys.exit('keys_patch: Inputs.lua has no line IC_AG_LAUNCH_ALL = 110 (the anchor of the fleet numbers)')
    names = ''.join('%s = %d\t%s%s' % (ic, num, FLEET_MARK, n) for ic, num, _ in FLEET_ACTIONS)
    text = text[:m.end()] + names + text[m.end():]
    span = row_span(text, 'IC_MSL_CYCLE')                                 # as the air group rows (whose own row heads carry a comment)
    if not span: sys.exit('keys_patch: Inputs.lua has no row [IC_MSL_CYCLE] (the anchor of the fleet rows)')
    end = span[1] + (1 if text[span[1]:span[1] + 1] == ',' else 0)
    rows = ''.join(n + '\t[%s] =\t%s%s\t{%s\t\t["comment"] = "%s",%s\t\t["groups"] = { IG_INGAMEALWAYS },%s\t\t["inputs"] = PlatformCompatibility(%s\t\t{%s%s\t\t},%s\t\t{}),%s\t},' % (
        ic, FLEET_MARK, n, n, ic, n, n, n, n, ''.join('\t\t\t%s%s' % (i, n) for i in inputs), n, n) for ic, _, inputs in FLEET_ACTIONS)
    return text[:end] + rows + text[end:]
def check_fleet(tables, source=None):
    """the fleet actions: numbers unique in Inputs.lua, rows in IG_INGAMEALWAYS with their keys, and tactics.cpp asks the same numbers"""
    out = []; inputs = code(tables['Inputs.lua']); known = constants(tables['Inputs.lua'])
    by = {}
    for k, v in known.items():
        if k.startswith(('IC_', 'MP_')): by.setdefault(v, []).append(k)
    for ic, num, ins in FLEET_ACTIONS:
        if known.get(ic) != num: out.append('Inputs.lua: %s = %s, want %d' % (ic, known.get(ic), num)); continue
        if len(by.get(num, [])) > 1: out.append('Inputs.lua: %d is %s' % (num, ', '.join(by[num])))
        span = row_span(inputs, ic)
        if not span: out.append('Inputs.lua: no row [%s]' % ic); continue
        row = inputs[span[0]:span[1]]
        if 'IG_INGAMEALWAYS' not in row: out.append('Inputs.lua %s: not in IG_INGAMEALWAYS (dead on the tactical map)' % ic)
        for i in ins:
            if i not in row: out.append('Inputs.lua %s: input %s missing' % (ic, i))
    src = open(TACTICS, encoding='utf-8').read() if source is None else source
    for name, num in (('kMergeAction', 118), ('kSplitAction', 119)):
        m = re.search(r'constexpr u32 %s = (\d+);' % name, src)
        if not m or int(m.group(1)) != num: out.append('tactics.cpp %s = %s, the row has %d' % (name, m.group(1) if m else None, num))
    return out
def rows_for(inputs):
    """the rows whose action Inputs.lua has (IC_SHELL_CYCLE comes with another branch)"""
    return [r for r in ROWS if re.search(r'\[%s\] =' % r[1], inputs)]
MARK = '-- keys_patch.py'
# ---- deployzoom (B20.11): zoom and pan of the formation screen (Orders > Formations; src/x64/clean/own/menu/formation_view.cpp). Two input
# actions of IG_FORMATION: IC_FORM_ZOOM 112 (an axis, below 0 = in, as IC_MAP_ZOOM 196) and IC_FORM_PAN 113 (held: the view follows the
# pointer). Numbers: unnamed in the stock Inputs.lua and no exe call of input::actionPressed / isHeld / wasPressed / wasReleased with them (byte
# scan of bsp_hybrid.exe 23.12: no push 112 / 113 before those calls); 111 is IC_SCREENSHOT of another branch. Controls menu rows in the
# command section after "Map zoom out" (rebindable; the zoom rows an axis pair, base sensitivity as IC_MAP_ZOOM), defaults wheel + '=' / '-'
# and the right mouse button, pad RT (in) / LT (out) as the map. Their own Conflicts group, paired with the groups live in the formation screen
# (2 next / previous unit = IC_FORM_PREV / NEXT, 14 cursor = IC_FORM_H / V, 23 apply = IC_FORM_OK); not with 15 (map zoom: the same wheel,
# never live together) nor 16 (map jump-in / target: the right mouse of the map). formation_view.cpp names the same numbers (check_formation).
FORM_VIEW = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'menu', 'formation_view.cpp')
FORM_SECTION = 'FE_pc.cs_command'
FORM_MARK = MARK + ' formation'
FORM_PAD_IN = '{ ["press"] = { IDT_GAMECONTROLLER, BUTTON_TRIGGER_RIGHT }, ["mul"] = -1.0, }'
FORM_PAD_OUT = '{ ["press"] = { IDT_GAMECONTROLLER, BUTTON_TRIGGER_LEFT }, }'
# built-in PC inputs (as the air group rows): used when neither the profile nor the preset names the row (an old profile); the wheel up
# and '=' give a negative value (zoom in) as the Controls rows' reverse = true
FORM_PC = {'IC_FORM_ZOOM': ['{ ["press"] = { IDT_MOUSE, MC_AXIS_SCROLL }, ["mul"] = -1.0, }', '{ ["press"] = { IDT_KEYBOARD, KC_EQUALS }, ["mul"] = -1.0, }',
                            '{ ["press"] = { IDT_KEYBOARD, KC_MINUS }, }'],
           'IC_FORM_PAN': ['{ ["press"] = { IDT_MOUSE, MC_BUTTON_RIGHT }, }']}
FORM_ACTIONS = [('IC_FORM_ZOOM', 112, [FORM_PAD_IN, FORM_PAD_OUT]), ('IC_FORM_PAN', 113, [])]   # (name, number, pad inputs)
FORM_ROWS = [   # (row, action, default bindings (deviceType 0 key / 1 mouse, key or mouse code, reverse))
    ('Formation zoom in', 'IC_FORM_ZOOM', [(1, 10, True), (0, 13, False)]),      # wheel up, '='
    ('Formation zoom out', 'IC_FORM_ZOOM', [(1, 10, False), (0, 12, False)]),    # wheel down, '-'
    ('Formation pan (hold)', 'IC_FORM_PAN', [(1, 1, False)]),                     # right mouse button
]
FORM_AXIS = ('Formation zoom out', 'Formation zoom in')
FORM_PAIRS = (2, 14, 23)
FORM_SENS = '[IC_FORM_ZOOM] = { [IDT_KEYBOARD] = 1, [IDT_MOUSE] = 1, [IDT_GAMECONTROLLER] = 1, },'
def form_group(text):
    """the number of our Conflicts group (the group that lists "Formation zoom in"), else the next free one"""
    g = lua_block(code(text), code(text).index('Conflicts["Groups"]'))
    for m in re.finditer(r'\[(\d+)\] =\s*\{', g):
        if '"Formation zoom in"' in lua_block(g, m.end() - 1): return int(m.group(1))
    return max(int(x) for x in re.findall(r'\[(\d+)\] =\s*\{', g)) + 1
def patch_inputs_formation(text):
    if '[IC_FORM_ZOOM] =' in text: return text
    n = nl(text)
    m = re.search(r'(?m)^IC_FORM_V_UNIT_PC = 222[^\n]*\n', text)
    if not m: sys.exit('keys_patch: Inputs.lua has no line IC_FORM_V_UNIT_PC = 222 (the anchor of the formation numbers)')
    text = text[:m.end()] + ''.join('%s = %d\t%s%s' % (ic, num, FORM_MARK, n) for ic, num, _ in FORM_ACTIONS) + text[m.end():]
    span = row_span(text, 'IC_FORM_NEXT')
    if not span: sys.exit('keys_patch: Inputs.lua has no row [IC_FORM_NEXT] (the anchor of the formation rows)')
    end = span[1] + (1 if text[span[1]:span[1] + 1] == ',' else 0)
    rows = ''.join(n + '\t[%s] =\t%s%s\t{%s\t\t["comment"] = "%s",%s\t\t["groups"] = { IG_FORMATION },%s\t\t["inputs"] = PlatformCompatibility(%s\t\t{%s%s\t\t},%s\t\t{%s%s\t\t}),%s\t},' % (
        ic, FORM_MARK, n, n, ic, n, n, n, n, ''.join('\t\t\t%s,%s' % (i, n) for i in FORM_PC[ic]), n, n, ''.join('\t\t\t%s,%s' % (i, n) for i in pad), n)
        for ic, _, pad in FORM_ACTIONS)
    return text[:end] + rows + text[end:]
def patch_setup_formation(text):
    if '{ "%s", { IC_FORM_ZOOM, }, },' % FORM_ROWS[0][0] in text: return text
    n = nl(text)
    anchor = '\t\t\t{ "FE_pc.cs_mapzoomout", { IC_MAP_ZOOM, }, },' + n
    if text.count(anchor) != 1: sys.exit('keys_patch: keyboardsetup.lua: the row "FE_pc.cs_mapzoomout" is gone or twice')
    text = text.replace(anchor, anchor + ''.join('\t\t\t{ "%s", { %s, }, },\t%s%s' % (r, ic, FORM_MARK, n) for r, ic, _ in FORM_ROWS), 1)
    pair = '\t\t\t{ "FE_pc.cs_mapzoomout", "FE_pc.cs_mapzoomin" },' + n
    if text.count(pair) != 1: sys.exit('keys_patch: keyboardsetup.lua: the axis pair of the map zoom is gone or twice')
    text = text.replace(pair, pair + '\t\t\t{ "%s", "%s" },\t%s%s' % (FORM_AXIS[0], FORM_AXIS[1], FORM_MARK, n), 1)
    sens = '\t\t\t[IC_MAP_ZOOM] = { [IDT_KEYBOARD] = 1, [IDT_MOUSE] = 1, [IDT_GAMECONTROLLER] = 1, },' + n
    if text.count(sens) != 1: sys.exit('keys_patch: keyboardsetup.lua: the base sensitivity of IC_MAP_ZOOM is gone or twice')
    text = text.replace(sens, sens + '\t\t\t%s\t%s%s' % (FORM_SENS, FORM_MARK, n), 1)
    k = form_group(text)
    i = text.index('Conflicts["Pairs"]'); j = text.rindex('}', 0, i)            # the end of Conflicts["Groups"]
    group = '\t[%d] =\t%s%s\t{%s%s\t},%s' % (k, FORM_MARK, n, n, ''.join('\t\t{ "%s", "%s" },%s' % (FORM_SECTION, r, n) for r, _, _ in FORM_ROWS), n)
    text = text[:j] + group + text[j:]
    i = text.index('Conflicts["Pairs"]'); j = text.index('{', i); depth = 0
    for e in range(j, len(text)):
        depth += text[e] == '{'; depth -= text[e] == '}'
        if depth == 0: break
    return text[:e] + ''.join('\t{ %d, %d },\t%s%s' % (g, k, FORM_MARK, n) for g in FORM_PAIRS) + text[e:]
def patch_presets_formation(text):
    if '\t\t\t["%s"] = {' % FORM_ROWS[0][0] in text: return text
    n = nl(text)
    anchor = '\t["%s"] = {%s\t\t["inputSettings"] = {%s' % (FORM_SECTION, n, n)
    if anchor not in text: sys.exit('keys_patch: controlpresets.lua: section %s not found' % FORM_SECTION)
    def slot(k, d, key, rev): return ('\t\t\t\t[%d] = {%s\t\t\t\t\t["deviceType"] = %d,%s\t\t\t\t\t["deviceIdx"] = 0,%s\t\t\t\t\t["key"] = %d,%s%s\t\t\t\t},%s'
                                      % (k, n, d, n, n, key, n, ('\t\t\t\t\t["reverse"] = true,' + n) if rev else '', n))
    rows = ''.join('\t\t\t["%s"] = {\t%s%s%s\t\t\t},%s' % (r, FORM_MARK, n, ''.join(slot(k, *b) for k, b in enumerate(binds)), n) for r, _, binds in FORM_ROWS)
    return text.replace(anchor, anchor + rows, 1)
def check_formation(tables, view=None):
    """the formation screen's zoom / pan: numbers unique, rows in IG_FORMATION with the pad triggers, Controls rows with their defaults, the
    axis pair, the base sensitivity, a Conflicts group paired with the formation screen's groups, and formation_view.cpp asks the same numbers"""
    out = []; inputs = code(tables['Inputs.lua']); known = constants(tables['Inputs.lua']); setup = tables['keyboardsetup.lua']
    by = {}
    for k, v in known.items():
        if k.startswith(('IC_', 'MP_')): by.setdefault(v, []).append(k)
    for ic, num, pad in FORM_ACTIONS:
        if known.get(ic) != num: out.append('Inputs.lua: %s = %s, want %d' % (ic, known.get(ic), num)); continue
        if len(by.get(num, [])) > 1: out.append('Inputs.lua: %d is %s' % (num, ', '.join(by[num])))
        span = row_span(inputs, ic)
        if not span: out.append('Inputs.lua: no row [%s]' % ic); continue
        row = inputs[span[0]:span[1]]
        if 'IG_FORMATION' not in row: out.append('Inputs.lua %s: not in IG_FORMATION (dead on the formation screen)' % ic)
        for i in pad + FORM_PC[ic]:
            if i not in row: out.append('Inputs.lua %s: input %s missing' % (ic, i))
    rows = menu_rows(setup)
    t = code(tables['controlpresets.lua']); body = lua_block(t, t.index('ControlPresets["FE_pc.cs_cp_keyboard"]'))
    sec = lua_block(body, body.index('["%s"] = {' % FORM_SECTION))
    for r, ic, binds in FORM_ROWS:
        if rows.get((FORM_SECTION, r)) != [ic]: out.append('keyboardsetup.lua: row %s / %s is %s, want [%s]' % (FORM_SECTION, r, rows.get((FORM_SECTION, r)), ic)); continue
        i = sec.find('["%s"] = {' % r)
        got = [] if i < 0 else [(int(d), int(k), 'reverse' in s) for s in re.findall(r'\[\d\] = \{[^}]*\}', lua_block(sec, i))
                                for d, k in re.findall(r'"deviceType"\] = (\d+),.*?"key"\] = (\d+)', s, re.S)]
        if got != binds: out.append('controlpresets.lua: %s defaults %s, want %s' % (r, got, binds))
    c = code(setup)
    if '{ "%s", "%s" }' % FORM_AXIS not in c: out.append('keyboardsetup.lua: no axis pair %s / %s (the zoom rows would both zoom one way)' % FORM_AXIS)
    if FORM_SENS not in c: out.append('keyboardsetup.lua: no base sensitivity for IC_FORM_ZOOM')
    groups, pairs = conflicts(setup)
    mine = [g for g, ms in groups.items() if (FORM_SECTION, FORM_ROWS[0][0]) in ms]
    if len(mine) != 1: out.append('keyboardsetup.lua: the formation rows are in %d Conflicts groups, want 1' % len(mine))
    else:
        if sorted(groups[mine[0]]) != sorted((FORM_SECTION, r) for r, _, _ in FORM_ROWS): out.append('Conflicts group %d is not the formation rows' % mine[0])
        for g in FORM_PAIRS:
            if tuple(sorted((g, mine[0]))) not in pairs: out.append('Conflicts: group %d (formation rows) not paired with %d (live on the formation screen)' % (mine[0], g))
    src = open(FORM_VIEW, encoding='utf-8').read() if view is None else view
    m = re.search(r'constexpr u32 kZoomAction = (\d+), kPanAction = (\d+);', src)
    got = [int(m.group(1)), int(m.group(2))] if m else None
    if got != [num for _, num, _ in FORM_ACTIONS]: out.append('formation_view.cpp kZoomAction / kPanAction = %s, the rows have %s' % (got, [num for _, num, _ in FORM_ACTIONS]))
    return out


def read(path): return open(path, 'rb').read().decode('latin1')
def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(text.encode('latin1'))
def nl(text): return '\r\n' if '\r\n' in text else '\n'

def patch_inputs(text):
    """the built-in key of IC_PICK_TARGET: X -> T (used when no preset or profile names the row)"""
    i = text.find('[IC_PICK_TARGET] =')
    if i < 0: sys.exit('keys_patch: Inputs.lua has no row [IC_PICK_TARGET] (tools/msl_groups/inputs_patch.lua not in assets)')
    j = text.find('}),', i)
    row = text[i:j]
    new = row.replace('KC_X }', 'KC_T }').replace('-- X: the unit', '-- T (keys_patch.py; X is jump-in): the unit')
    return text[:i] + new + text[j:]

# ---- 23.12 (msl groups for planes and submarines, the pad). The missile keys 5 / 6 / G act on a submarine (smartweapons.lua: 5 = one missile),
# on the player's jet and in a bomber (weapon_groups.cpp planeMissileKeys): their actions join IG_SUBMARINE (IG_SHIP is off while a submarine is
# selected), IG_PLANE and IG_BOMBER. The pad (Xbox compatibility mode, the second table of PlatformCompatibility; the PC Controls menu has no pad
# rows, the stock pad keys live only there): B = next missile type / into the missile groups (B is used by no ship, submarine or plane action);
# LT held + B = out of them: guns on a ship (IC_GUNC_ARTILLERY), bombs / rockets on a jet (IC_AAM_FIRE). LT alone stays the stock weapon step.
MSL_GROUPS = '{ IG_SHIP, IG_SUBMARINE, IG_PLANE, IG_BOMBER }'
MSL_ACTIONS = ('IC_MSL_ASM', 'IC_MSL_SAM', 'IC_MSL_CYCLE')
PAD_B = '{ ["press"] = { IDT_GAMECONTROLLER, BUTTON_B }, ["not"] = { { IDT_GAMECONTROLLER, BUTTON_TRIGGER_LEFT }, }, }'
PAD_LT_B = '{ ["press"] = { IDT_GAMECONTROLLER, BUTTON_B }, ["and"] = { { IDT_GAMECONTROLLER, BUTTON_TRIGGER_LEFT }, }, }'
PAD_ROWS = (('IC_MSL_CYCLE', PAD_B), ('IC_AAM_FIRE', PAD_LT_B), ('IC_GUNC_ARTILLERY', PAD_LT_B))
def row_span(text, ic):
    """(start, end) of the row [IC] = { ... } of the input table (end after its closing brace); None: no row"""
    m = re.search(r'(?m)^\t\[%s\] =\s*\{' % ic, text)
    if not m: return None
    depth = 0
    for k in range(m.end() - 1, len(text)):
        depth += text[k] == '{'; depth -= text[k] == '}'
        if depth == 0: return m.start(), k + 1
    raise ValueError('unbalanced row ' + ic)
def patch_inputs_mslgroups(text):
    for ic in MSL_ACTIONS:
        span = row_span(text, ic)
        if not span: continue
        row = text[span[0]:span[1]]
        new = re.sub(r'\["groups"\] = \{[^}]*\}', '["groups"] = ' + MSL_GROUPS, row, count=1)
        text = text[:span[0]] + new + text[span[1]:]
    for ic, pad in PAD_ROWS:
        span = row_span(text, ic)
        if not span: continue
        row = text[span[0]:span[1]]
        if 'IDT_GAMECONTROLLER, BUTTON_B' in row: continue
        n = '\r\n' if '\r\n' in row else '\n'
        if 'PlatformCompatibility(' in row:
            i = row.rindex('}),')                                          # the end of the second (pad) table
            j = row.rindex('{', 0, i)
            if row[j + 1:i].strip(): new = row[:i].rstrip() + n + '\t\t\t' + pad + ',' + n + '\t\t' + row[i:]   # stock pad rows there: add
            else: new = row[:j] + '{' + n + '\t\t\t' + pad + ',\t' + MARK + n + '\t\t' + row[i:]
        else:                                                              # plain ["inputs"] = { } (no keyboard key: the menu gives it)
            m = re.search(r'\["inputs"\] =\s*\{\s*\},', row)
            if not m: sys.exit('keys_patch: Inputs.lua %s: inputs not empty, not PlatformCompatibility' % ic)
            new = row[:m.start()] + '["inputs"] = PlatformCompatibility(' + n + '\t\t{' + n + '\t\t},' + n + '\t\t{' + n + '\t\t\t' + pad + ',\t' + MARK + \
                  n + '\t\t}),' + row[m.end():]
        text = text[:span[0]] + new + text[span[1]:]
    return text
AIR_GROUP = 3                          # Conflicts group of the flight keys (pitch, roll, power, fire, bomb mode ...): 5 / 6 / G work in a plane too
AIR_MARK = MARK + ' air'
def patch_setup_air(text):
    if AIR_MARK in text: return text
    n = nl(text)
    g = re.search(r'\t\[%d\] =%s\t\{%s' % (AIR_GROUP, re.escape(n), re.escape(n)), text)
    if not g: sys.exit('keys_patch: keyboardsetup.lua: Conflicts group %d not found' % AIR_GROUP)
    members = ''.join('\t\t{ "%s", "%s" },\t%s%s' % (SEA, name, AIR_MARK, n) for name, ic, _, _ in ROWS if ic in MSL_ACTIONS)
    return text[:g.end()] + members + text[g.end():]

def drop_disabled_freecam(text):
    # The action number is reserved, but Inputs.lua disables the entire binding.
    return text.replace('\t\t\t{ "Free Camera Toggle", { IC_FREECAM_TOGGLE, }, },' + nl(text), '')

def patch_setup(text, rows_):
    text = drop_disabled_freecam(text)
    n = nl(text)
    rows_ = [r for r in rows_ if '\t\t\t{ "%s", { %s, }, },' % (r[0], r[1]) not in text]      # per row: tables patched before keep their rows (fix2311)
    if not rows_: return text
    anchor = '\t\t\t{ "Sub decoy", { IC_SUB_DECOY, }, },' + n
    if anchor not in text: sys.exit('keys_patch: keyboardsetup.lua: the row "Sub decoy" is gone')
    rows = ''.join('\t\t\t{ "%s", { %s, }, },\t%s%s' % (name, ic, MARK, n) for name, ic, _, _ in rows_)
    text = text.replace(anchor, anchor + rows, 1)
    g = re.search(r'\t\[%d\] =%s\t\{%s' % (WEAPON_GROUP, re.escape(n), re.escape(n)), text)
    if not g: sys.exit('keys_patch: keyboardsetup.lua: Conflicts group %d not found' % WEAPON_GROUP)
    members = ''.join('\t\t{ "%s", "%s" },\t%s%s' % (SEA, name, MARK, n) for name in [r[0] for r in rows_] + list(STOCK_SHIP_ROWS)
                      if '\t\t{ "%s", "%s" },' % (SEA, name) not in text)
    return text[:g.end()] + members + text[g.end():]

def patch_presets(text, rows_):
    n = nl(text)
    rows_ = [r for r in rows_ if '\t\t\t["%s"] = {' % r[0] not in text]
    if not rows_: return text
    anchor = '\t["%s"] = {%s\t\t["inputSettings"] = {%s' % (SEA, n, n)
    if anchor not in text: sys.exit('keys_patch: controlpresets.lua: section %s not found' % SEA)
    rows = ''.join(('\t\t\t["%s"] = {\t%s%s\t\t\t\t[0] = {%s\t\t\t\t\t["deviceType"] = 0,%s\t\t\t\t\t["deviceIdx"] = 0,%s'
                    '\t\t\t\t\t["key"] = %d,%s\t\t\t\t},%s\t\t\t},%s') % (name, MARK, n, n, n, n, dik, n, n, n) for name, _, _, dik in rows_)
    return text.replace(anchor, anchor + rows, 1)

def add_toggle(text, anchor, row):
    if OPTION in text: return text
    if text.count(anchor) != 1: sys.exit('keys_patch: missing or ambiguous ship setting ' + anchor)
    i = text.index(anchor)
    return text[:i] + row + '  ' + MARK + nl(text) + '\t\t\t' + text[i:]

def patched(tables):
    tables = dict(tables, **{'Inputs.lua': patch_inputs_fleet(patch_inputs_screenshot(patch_inputs_formation(patch_inputs_airgroup(tables['Inputs.lua']))))})
    rows_ = rows_for(tables['Inputs.lua'])
    setup = patch_setup_formation(patch_setup(tables['keyboardsetup.lua'], rows_))
    presets = patch_presets_formation(patch_presets(tables['controlpresets.lua'], rows_))
    return {'Inputs.lua': patch_inputs_mslgroups(patch_inputs(tables['Inputs.lua'])),
            'keyboardsetup.lua': patch_setup_air(add_toggle(setup, '{ "FE_pc.cs_invertmouseshipy",', TOGGLE)),
            'controlpresets.lua': add_toggle(presets, '["FE_pc.cs_invertmouseshipy"] =', PRESET)}

def check_toggle(tables):
    for file, section, field, row in (
            ('keyboardsetup.lua', '["Name"] = "' + SEA + '"', 'Sensitivities', TOGGLE),
            ('controlpresets.lua', '["' + SEA + '"] =', 'sensitivitySettings', PRESET)):
        text = code(tables[file])
        start = text.index(section)
        block = lua_block(text, text.rindex('{', 0, start) if file == 'keyboardsetup.lua' else start)
        body = lua_block(block, block.index('["' + field + '"]'))
        if text.count(OPTION) != 1 or row not in body:
            yield file + ': invalid No duplicate keys setting'

# ---- the check
def code(text): return re.sub(r'--[^\n]*', '', text)
def lua_block(text, start):
    """the text of the { ... } that opens at or after start"""
    i = text.index('{', start); depth = 0
    for k in range(i, len(text)):
        depth += text[k] == '{'; depth -= text[k] == '}'
        if depth == 0: return text[i:k + 1]
    raise ValueError('unbalanced')
def defaults(presets):
    """{(section, row): [(deviceType, key)]} of the keyboard preset"""
    out = {}; t = code(presets); body = lua_block(t, t.index('ControlPresets["FE_pc.cs_cp_keyboard"]'))
    for s in re.finditer(r'\n\t\["([^"]+)"\] = \{', body):
        sec = lua_block(body, s.end() - 1)
        for r in re.finditer(r'\n\t\t\t\["([^"]+)"\] = \{', sec):
            row = lua_block(sec, r.end() - 1)
            out[(s.group(1), r.group(1))] = [(int(d), int(k)) for d, k in re.findall(r'"deviceType"\] = (\d+),.*?"key"\] = (\d+)', row, re.S)]
    return out
def conflicts(setup):
    t = code(setup)
    groups = {}
    g = lua_block(t, t.index('Conflicts["Groups"]'))
    for m in re.finditer(r'\[(\d+)\] =\s*\{', g):
        groups[int(m.group(1))] = re.findall(r'\{ "([^"]+)", "([^"]+)" \}', lua_block(g, m.end() - 1))
    pairs = {tuple(sorted((int(a), int(b)))) for a, b in re.findall(r'\{ (\d+), (\d+) \}', lua_block(t, t.index('Conflicts["Pairs"]')))}
    return groups, pairs
def menu_rows(setup):
    t = code(setup); rows = {}
    body = lua_block(t, t.index('KeyboardSetup ='))
    for s in re.finditer(r'\["Name"\] = "([^"]+)"', body):
        inputs = lua_block(body, body.index('["Inputs"]', s.end()))
        for name, ics in re.findall(r'\{ "([^"]+)", \{([^}]*)\}', inputs):
            rows[(s.group(1), name)] = [x.strip() for x in ics.split(',') if x.strip()]
    return rows
def constants(inputs):
    """{NAME: number} of the globals Inputs.lua sets (IC_*, MP_*, KC_* ...)"""
    return {k: int(v) for k, v in re.findall(r'(?m)^([A-Z][A-Z0-9_]*) = (\d+)', code(inputs))}
def default_preset(presets):
    m = re.search(r'DefaultPreset = "([^"]+)"', code(presets))
    return m.group(1) if m else None
def builtin_key(inputs, ic):
    """the DIK code of the built-in keyboard key of an action in Inputs.lua (None: none)"""
    t = code(inputs); i = t.find('[%s] =' % ic)
    if i < 0: return None
    m = re.search(r'IDT_KEYBOARD, (KC_[A-Z0-9_]+) \}', lua_block(t, i))
    return constants(inputs).get(m.group(1)) if m else None
def check_rows(tables, mod_actions):
    r"""how the game finds a row (B20.51): LoadDataTables 6A7BE0 keeps a row's actions as numbers up to the first nil, so a name
    that Inputs.lua does not set silently ends the list; rows are a case-insensitive map per section (a second row of the same name
    is lost); the profile archive cannot read back a name with " or \ (save README). The preset ControlPresets[DefaultPreset] is the only
    default of a row: ApplyKeyboardBindings 6AA640 writes a row's two slots over the action's built-in key of Inputs.lua, so a mod row
    with no keyboard key there leaves its action without a key; its key must be the built-in key (the same key with and without the menu)."""
    inputs, setup, presets = tables['Inputs.lua'], tables['keyboardsetup.lua'], tables['controlpresets.lua']
    known = constants(inputs); rows = menu_rows(setup); out = []
    t = code(setup); body = lua_block(t, t.index('KeyboardSetup ='))
    for s in re.finditer(r'\["Name"\] = "([^"]+)"', body):
        names = re.findall(r'\{ "((?:[^"\\]|\\.)*)", \{', lua_block(body, body.index('["Inputs"]', s.end())))
        seen = set()
        for name in names:
            if '"' in name or '\\' in name: out.append('row %s / %s: a name with " or \\ does not read back from the profile' % (s.group(1), name))
            if name.lower() in seen: out.append('row %s / %s: twice in the section (case-insensitive map: one is lost)' % (s.group(1), name))
            seen.add(name.lower())
    for (sec, name), ics in rows.items():
        for ic in ics:
            if ic not in known and sec != 'DevInputs':   # DevInputs: the developers' section, off (DEVINPUTS); stock "MovCam Up Item" names an unset IC_MOVCAM_UPITEM
                out.append('row %s / %s: %s is not set by Inputs.lua (nil ends the action list: the row does nothing)' % (sec, name, ic))
    dp = default_preset(presets); keys = defaults(presets) if dp == 'FE_pc.cs_cp_keyboard' else {}
    if dp != 'FE_pc.cs_cp_keyboard': out.append('DefaultPreset is %r, the check reads FE_pc.cs_cp_keyboard' % dp)
    for (sec, name), ics in rows.items():
        mine = [ic for ic in ics if ic in mod_actions]
        if not mine: continue
        kb = [k for d, k in keys.get((sec, name), []) if d == 0]
        if not kb: out.append('mod row %s / %s (%s): no keyboard key in the default preset (the action would have no key)' % (sec, name, ', '.join(mine))); continue
        for ic in mine:
            b = builtin_key(inputs, ic)
            if b is not None and b != kb[0]: out.append('mod row %s / %s: preset key %d but Inputs.lua %s has key %d' % (sec, name, kb[0], ic, b))
    return out
GUARD_H = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'menu', 'binding_guard.h')
def fallbacks(text=None):
    """{row: [DIK...]} of binding_guard.h fallbacks[] (the keys a mod row takes when a saved profile already uses its default, B20.51)"""
    text = open(GUARD_H, encoding='utf-8').read() if text is None else text
    return {r: [int(x) for x in ks.split(',')] for r, ks in re.findall(r'\{"([^"]+)", \{([\d, ]+)\}\}', text)}
def live_with(tables):
    groups, pairs = conflicts(tables['keyboardsetup.lua']); live = {}
    for g, ms in groups.items():
        for m in ms: live.setdefault(m, set()).add(g)
    return lambda a, b: any(x == y or tuple(sorted((x, y))) in pairs for x in live.get(a, ()) for y in live.get(b, ()))
def load_rule(tables, fb, saved):
    """model of own/mission/settings.cpp yieldTakenDefaults: saved = {(section, row): key} that the profile names (keyboard keys);
    every other row has its default; a default key that a live saved row uses moves to the row's first free fallback, else none.
    Returns {(section, row): key or None}."""
    together = live_with(tables); keys = {m: [k for d, k in ks if d == 0][0] for m, ks in defaults(tables['controlpresets.lua']).items()
                                           if any(d == 0 for d, k in ks)}
    out = dict(saved)
    for m, k in keys.items():
        if m in saved: continue
        def free(key): return not any(o != m and v == key and together(m, o) for o, v in out.items())
        if free(k): out[m] = k; continue
        out[m] = next((f for f in fb.get(m[1], []) if m[0] == SEA and free(f)), None)
    return out
def check_fallbacks(tables, fb):
    """one fallback list per mod row; its keys no default of a live row, distinct from every other mod row's keys; and the load rule on
    a save with T = smokescreen and B = sub decoy (the package profile of 11.12) gives the mod rows keys with no duplicate"""
    out = []; mods = [r[0] for r in rows_for(tables['Inputs.lua'])]; together = live_with(tables)
    dflt = {m: k for m, ks in defaults(tables['controlpresets.lua']).items() for d, k in ks if d == 0}
    for r in mods:
        if len(fb.get(r, [])) < 2: out.append('mod row %s: fewer than 2 fallback keys in binding_guard.h' % r)
    seen = {}
    for r, ks in fb.items():
        for k in ks:
            if k in seen and seen[k] != r: out.append('fallback key %d of %s is also one of %s' % (k, r, seen[k]))
            seen[k] = r
            for m, v in dflt.items():
                if v == k and together((SEA, r), m): out.append('fallback key %d of %s is the default of %s / %s (live with it)' % (k, r, m[0], m[1]))
    got = load_rule(tables, fb, {(SEA, 'Smokescreen / Sub missile salvo'): 20, (SEA, 'Sub decoy'): 48})
    for r in mods:
        if got.get((SEA, r)) is None: out.append('old save (T smokescreen, B sub decoy): %s gets no key' % r)
    live = [(m, v) for m, v in got.items() if v is not None]
    for i in range(len(live)):
        for j in range(i + 1, len(live)):
            if live[i][1] == live[j][1] and together(live[i][0], live[j][0]): out.append('old save: key %d on %s and %s' % (live[i][1], live[i][0][1], live[j][0][1]))
    return out
def check_mslgroups(tables):
    """23.12: the missile keys act on ships, submarines, jets and bombers; the pad has B (next type / in) and LT + B (out); the menu sees 5 / 6 / G
    next to the flight keys (Conflicts group AIR_GROUP)"""
    out = []; inputs = code(tables['Inputs.lua']); groups, _ = conflicts(tables['keyboardsetup.lua'])
    for ic in MSL_ACTIONS:
        span = row_span(inputs, ic)
        if not span: out.append('Inputs.lua: no row [%s]' % ic); continue
        g = re.search(r'\["groups"\] = \{([^}]*)\}', inputs[span[0]:span[1]])
        have = {x.strip() for x in g.group(1).split(',') if x.strip()} if g else set()
        for want in ('IG_SHIP', 'IG_SUBMARINE', 'IG_PLANE', 'IG_BOMBER'):
            if want not in have: out.append('Inputs.lua %s: not in %s (the key does nothing there)' % (ic, want))
    for ic, pad in PAD_ROWS:
        span = row_span(inputs, ic)
        if not span or pad not in inputs[span[0]:span[1]]: out.append('Inputs.lua %s: no pad input %s' % (ic, pad))
        elif 'PlatformCompatibility(' not in inputs[span[0]:span[1]]: out.append('Inputs.lua %s: the pad input is not in the pad table' % ic)
    for name, ic, _, _ in ROWS:
        if ic in MSL_ACTIONS and (SEA, name) not in groups.get(AIR_GROUP, []):
            out.append('%s / %s: not in the Conflicts group %d of the flight keys' % (SEA, name, AIR_GROUP))
    return out
CLEAN_OWN = os.path.join(REPO, 'src', 'x64', 'clean', 'own')
def check_keystate(files=None):
    """game code (src/x64/clean/own) reads keys through the game's input actions, never GetAsyncKeyState / GetKeyState: the guest exe asks
    GetProcAddress for them and the 64-bit host has no such import ("user32!GetAsyncKeyState: not there"), the Linux host's shim gives 0, and the
    raw key ignores the Controls menu. The guest's own import (memory of import::user32_GetKeyState) is not a call of ours and is allowed.
    files: {path: text} (a plant), else every .cpp / .h under CLEAN_OWN"""
    if files is None:
        files = {}
        for root, _, fs in os.walk(CLEAN_OWN):
            for f in fs:
                if f.endswith(('.cpp', '.h')): files[os.path.join(root, f)] = open(os.path.join(root, f), encoding='utf-8', errors='replace').read()
    out = []
    for path, text in files.items():
        body = re.sub(r'/\*.*?\*/', '', re.sub(r'//[^\n]*', '', text), flags=re.S)
        for m in re.finditer(r'(?<![\w:.>])(?:::)?(Get(?:Async)?KeyState)\s*\(', body):
            out.append('%s:%d calls %s (no such import in the 64-bit exe; use an input action)' % (os.path.relpath(path, REPO), body.count('\n', 0, m.start()) + 1, m.group(1)))
    return out
_KEYSTATE = []
def keystate_of_tree():
    """check_keystate() of the tree, read once per process: check() runs once per plant (25 here, 16 in build_release.py), and reading own/ each time was most of 8 minutes"""
    if not _KEYSTATE: _KEYSTATE.append(check_keystate())
    return _KEYSTATE[0]
def check(tables, mod_actions=None, fb=None):
    """the problems of a set of tables: a key bound twice in one group or a pair of groups; a mod action that the menu does not list"""
    if mod_actions is None: mod_actions = [ic for _, ic, _, _ in rows_for(tables['Inputs.lua'])]
    keys = defaults(tables['controlpresets.lua']); groups, pairs = conflicts(tables['keyboardsetup.lua']); rows = menu_rows(tables['keyboardsetup.lua'])
    problems = list(check_toggle(tables)) + check_rows(tables, mod_actions) + check_fallbacks(tables, fallbacks() if fb is None else fb)
    problems += check_mslgroups(tables)
    problems += check_airgroup(tables)
    problems += check_screenshot(tables)
    problems += check_formation(tables)
    problems += check_fleet(tables)
    problems += keystate_of_tree()
    listed = {ic for ics in rows.values() for ic in ics}
    problems += ['%s is not a row of the Controls menu (not rebindable)' % ic for ic in mod_actions if ic not in listed]
    problems += ['%s / %s: a Conflicts row that the menu does not have' % m for ms in groups.values() for m in ms if m not in rows]
    problems += ['%s / %s: in no Conflicts group (a key shared with it is never seen as a duplicate)' % (SEA, r) for r in [x[0] for x in rows_for(tables['Inputs.lua'])] + list(STOCK_SHIP_ROWS)
                 if (SEA, r) not in groups.get(WEAPON_GROUP, [])]
    live = {}                                                              # (section, row) -> set of groups
    for g, ms in groups.items():
        for m in ms: live.setdefault(m, set()).add(g)
    def together(a, b):
        return any(x == y or tuple(sorted((x, y))) in pairs for x in live.get(a, ()) for y in live.get(b, ()))
    bound = [(m, d, k) for m, ks in keys.items() for d, k in ks if d == 0]  # keyboard only: mouse axes are shared by pairs of rows on purpose
    for i in range(len(bound)):
        for j in range(i + 1, len(bound)):
            (a, _, k1), (b, _, k2) = bound[i], bound[j]
            if k1 == k2 and a != b and together(a, b):
                problems.append('key %d is bound to %s / %s and %s / %s, which are live together' % (k1, a[0], a[1], b[0], b[1]))
    return problems

def load(assets): return {f: read(os.path.join(assets, 'tables', f)) for f in FILES}

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not args or args[0] not in ('stage', 'check'): sys.exit('usage: keys_patch.py stage|check [ASSETS] [OUT] [--selftest]')
    assets = args[1] if len(args) > 1 else ASSETS
    tables = load(assets); after = patched(tables)
    if args[0] == 'stage':
        out = args[2] if len(args) > 2 else os.path.join(REPO, 'out', 'keys_stage')
        problems = check(after)
        if problems: sys.exit('keys_patch: the patched tables fail the check:\n  ' + '\n  '.join(problems))
        for f in FILES:
            write(os.path.join(out, 'before', 'tables', f), tables[f]); write(os.path.join(out, 'after', 'tables', f), after[f])
        changed = [f for f in FILES if tables[f] != after[f]]
        print('keys_patch: staged %s (changed: %s; copy after\\tables over <game>\\scripts\\datatables or the assets tables)' % (out, ', '.join(changed) or 'nothing'))
        return
    problems = check(after)
    if problems: sys.exit('keys_check: FAIL\n  ' + '\n  '.join(problems))
    if again := [f for f in FILES if patched(after)[f] != after[f]]: sys.exit('keys_check: FAIL the patch is not idempotent: %s' % again)
    msg = 'keys_check: %d menu rows, defaults without duplicates in a context, %d mod actions rebindable' % (len(menu_rows(after['keyboardsetup.lua'])), len(rows_for(after['Inputs.lua'])))
    if '--selftest' in sys.argv:
        plant = dict(after)                                                # plant: the target lock back on X, where jump-in (switch ship) is
        i = plant['controlpresets.lua'].index('["Target lock (crosshair)"] = {')
        plant['controlpresets.lua'] = plant['controlpresets.lua'][:i] + plant['controlpresets.lua'][i:].replace('["key"] = 20,', '["key"] = 45,', 1)
        if not any('key 45' in p for p in check(plant)): sys.exit('keys_check: FAIL the plant (target lock on X = jump-in) was not caught')
        plant = dict(after); plant['keyboardsetup.lua'] = plant['keyboardsetup.lua'].replace('{ "Target lock (crosshair)", { IC_PICK_TARGET, }, },', '', 1)
        if not any('IC_PICK_TARGET is not a row' in p for p in check(plant)): sys.exit('keys_check: FAIL the plant (target lock not in the menu) was not caught')
        plant = dict(after)
        plant['keyboardsetup.lua'] = plant['keyboardsetup.lua'].replace(TOGGLE, '', 1)
        if not any(OPTION in p for p in check(plant)): sys.exit('keys_check: missing toggle was not caught')
        def caught(name, file, a, b, text):
            plant = dict(after)
            if a not in plant[file]: sys.exit('keys_check: FAIL plant %s: %r not in %s' % (name, a, file))
            plant[file] = plant[file].replace(a, b, 1)
            if not any(text in p for p in check(plant)): sys.exit('keys_check: FAIL the plant (%s) was not caught' % name)
        caught('no preset key', 'controlpresets.lua', '["Anti-ship missiles"] = {', '["Anti-ship missilez"] = {', 'no keyboard key in the default preset')
        i = after['controlpresets.lua'].index('["Next missile type"] = {')
        plant = dict(after); plant['controlpresets.lua'] = plant['controlpresets.lua'][:i] + plant['controlpresets.lua'][i:].replace('["key"] = 34,', '["key"] = 35,', 1)
        if not any('but Inputs.lua IC_MSL_CYCLE has key 34' in p for p in check(plant)): sys.exit('keys_check: FAIL the plant (preset key not the built-in key) was not caught')
        caught('unknown action', 'keyboardsetup.lua', '{ IC_MSL_SAM, }', '{ IC_MSL_SAMX, }', 'IC_MSL_SAMX is not set by Inputs.lua')
        caught('quote in a name', 'keyboardsetup.lua', '{ "SAM missiles", {', '{ "SAM \\"missiles", {', 'does not read back')
        caught('name twice', 'keyboardsetup.lua', '{ "SAM missiles", {', '{ "anti-ship MISSILES", {', 'twice in the section')
        caught('sub decoy not conflict-checked', 'keyboardsetup.lua', '\t\t{ "%s", "Sub decoy" },' % SEA, '', 'Sub decoy: in no Conflicts group')
        fb = fallbacks()
        bad = dict(fb, **{'Target lock (crosshair)': [6, 22]})                 # plant: Y -> 5, the default of Anti-ship missiles
        if not any('fallback key 6 of Target lock' in p for p in check(after, fb=bad)): sys.exit('keys_check: FAIL the plant (fallback = a default key) was not caught')
        bad = dict(fb, **{'Next shell kind': [20, 22]})                       # plant: B -> T, U (T taken in the old save, U Target lock's 2nd)
        if not any('also one of' in p for p in check(after, fb=bad)): sys.exit('keys_check: FAIL the plant (shared fallback key) was not caught')
        bad = dict(fb, **{'Target lock (crosshair)': [20, 48]})               # plant: fallbacks both taken in the old save
        if not any('Target lock (crosshair) gets no key' in p for p in check(after, fb=bad)): sys.exit('keys_check: FAIL the plant (old save leaves Target lock without a key) was not caught')
        caught('missile cycle not in planes', 'Inputs.lua', MSL_GROUPS, '{ IG_SHIP, IG_SUBMARINE, IG_BOMBER }', 'not in IG_PLANE')
        caught('no pad B', 'Inputs.lua', PAD_B, '{}', 'no pad input')
        caught('missile keys unseen in a plane', 'keyboardsetup.lua', '\t\t{ "%s", "Next missile type" },\t%s' % (SEA, AIR_MARK), '', 'flight keys')
        # fix2311 plants: the panel asks another number / still reads raw keys; a save row out of IG_INGAMEALWAYS; a raw key read anywhere in own/
        panel = open(AG_PANEL, encoding='utf-8').read()
        if not any('kLaunchAllAction' in p for p in check_airgroup(after, panel.replace('kLaunchAllAction = 110;', 'kLaunchAllAction = 111;', 1))):
            sys.exit('keys_check: FAIL the plant (air group panel number not the row\'s) was not caught')
        if not any('GetAsyncKeyState' in p for p in check_airgroup(after, panel + '\nbool down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }\n')):
            sys.exit('keys_check: FAIL the plant (raw key in the air group panel) was not caught')
        caught('air group save not in game', 'Inputs.lua', '["comment"] = "IC_AG_SAVE_2",\r\n\t\t["groups"] = { IG_INGAMEALWAYS }' if '\r\n' in after['Inputs.lua'] else
               '["comment"] = "IC_AG_SAVE_2",\n\t\t["groups"] = { IG_INGAMEALWAYS }', '["comment"] = "IC_AG_SAVE_2", ["groups"] = { IG_MAINMENU }', 'IC_AG_SAVE_2: not in IG_INGAMEALWAYS')
        # shotkey plants: the row out of IG_ALWAYS; the consumer asks another number / never calls the renderer / is never installed
        eol = '\r\n' if '\r\n' in after['Inputs.lua'] else '\n'
        caught('screenshot not in IG_ALWAYS', 'Inputs.lua', '["comment"] = "IC_SCREENSHOT",' + eol + '\t\t["groups"] = { IG_ALWAYS }', '["comment"] = "IC_SCREENSHOT",' + eol + '\t\t["groups"] = { IG_MAINMENU }', 'IC_SCREENSHOT: not in IG_ALWAYS')
        shot = open(SHOT_SRC, encoding='utf-8').read(); rep_cpp = open(os.path.join(REPO, 'src', 'x64', 'clean', 'replace.cpp'), encoding='utf-8').read()
        if not any('kAction' in p for p in check_screenshot(after, src=shot.replace('kAction = 111;', 'kAction = 112;', 1))): sys.exit('keys_check: FAIL the plant (screenshot consumer asks another number) was not caught')
        if not any('ring::screenshot' in p for p in check_screenshot(after, src=shot.replace('ring::screenshot()', 'ring::frame()'))): sys.exit('keys_check: FAIL the plant (screenshot consumer never asks the renderer) was not caught')
        if not any('screenshot_key_install' in p for p in check_screenshot(after, replace=rep_cpp.replace('    screenshot_key_install();', '    // screenshot_key_install();'))): sys.exit('keys_check: FAIL the plant (screenshot consumer not installed) was not caught')
        # deployzoom plants: the formation view asks another number; the zoom out of IG_FORMATION; the rows' group not paired with the cursor's;
        # the zoom-out key on the key of Apply (live on the formation screen)
        view = open(FORM_VIEW, encoding='utf-8').read()
        if not any('kZoomAction' in p for p in check_formation(after, view.replace('kZoomAction = 112,', 'kZoomAction = 111,', 1))):
            sys.exit('keys_check: FAIL the plant (formation view number not the row\'s) was not caught')
        n_ = nl(after['Inputs.lua'])
        caught('formation zoom not on the screen', 'Inputs.lua', '["comment"] = "IC_FORM_ZOOM",' + n_ + '\t\t["groups"] = { IG_FORMATION }',
               '["comment"] = "IC_FORM_ZOOM", ["groups"] = { IG_MAP }', 'IC_FORM_ZOOM: not in IG_FORMATION')
        fg = form_group(after['keyboardsetup.lua'])
        caught('formation rows unpaired', 'keyboardsetup.lua', '\t{ 14, %d },\t%s' % (fg, FORM_MARK), '', 'not paired with 14')
        apply_key = [k for d, k in defaults(after['controlpresets.lua'])[(FORM_SECTION, 'FE_pc.cs_apply')] if d == 0][0]
        i = after['controlpresets.lua'].index('["Formation zoom out"] = {')
        plant = dict(after); plant['controlpresets.lua'] = plant['controlpresets.lua'][:i] + plant['controlpresets.lua'][i:].replace('["key"] = 12,', '["key"] = %d,' % apply_key, 1)
        if not any('key %d is bound to' % apply_key in p and 'Formation zoom out' in p for p in check(plant)):
            sys.exit('keys_check: FAIL the plant (formation zoom out on the key of Apply) was not caught')
        planted = {os.path.join(CLEAN_OWN, 'menu', 'plant.cpp'): '// GetKeyState(1) in a comment is fine\nbool f() { return ::GetKeyState(VK_SHIFT) < 0 || GetAsyncKeyState(0x74); }\n',
                   os.path.join(CLEAN_OWN, 'x.cpp'): 'u32 a = memory<u32>(game::exe::var::import::user32_GetKeyState);\n'}
        if len(check_keystate(planted)) != 2: sys.exit('keys_check: FAIL the plant (GetKeyState / GetAsyncKeyState calls) gave %s' % check_keystate(planted))
        tsrc = open(TACTICS, encoding='utf-8').read()                         # aitactics plants: the C++ asks another number; a fleet row out of the game
        if not any('kSplitAction' in p for p in check_fleet(after, tsrc.replace('kSplitAction = 119;', 'kSplitAction = 120;', 1))):
            sys.exit('keys_check: FAIL the plant (fleet split number not the row\'s) was not caught')
        caught('fleet merge not in game', 'Inputs.lua', '["comment"] = "IC_FLEET_MERGE",\r\n\t\t["groups"] = { IG_INGAMEALWAYS }' if '\r\n' in after['Inputs.lua'] else
               '["comment"] = "IC_FLEET_MERGE",\n\t\t["groups"] = { IG_INGAMEALWAYS }', '["comment"] = "IC_FLEET_MERGE", ["groups"] = { IG_MAINMENU }', 'IC_FLEET_MERGE: not in IG_INGAMEALWAYS')
        got = load_rule(after, fb, {(SEA, 'Smokescreen / Sub missile salvo'): 20, (SEA, 'Sub decoy'): 48})
        msg += '; 25 plants caught; old save T/B taken -> Target lock %s, Next shell kind %s' % (got[(SEA, 'Target lock (crosshair)')], got.get((SEA, 'Next shell kind')))
    print(msg)

if __name__ == '__main__':
    main()

