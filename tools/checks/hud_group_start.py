"""hud_group_start.py - check: the HUD fields that a Lua call may read before the first unit is bound are set by the screen's constructor.
The exe's constructor of the weapon group screen (HudScreen2E, 0x5472F0) sets every field round +44h, the weapon group, and leaves that one out:
in the exe only binding a unit (0x549260) sets it and nobody asks earlier. smartweapons.lua asks GetPlayerActWeapon (0x8BE2F0) in every tick,
also in the first ones of a mission. The block then still held text of a freed one ("lose it! We must inf...": group 65736F6C), and the weapon name
was read 6.5 GB behind its table. ASan sweep 24.12: BSM05, BSM09, JM11 and JM14 stopped with C0000005 in the first second, every time; a release
build stops or not, as the old bytes of the block have it.
Rule: each (reader, screen part, field) of ASKED is in the list of zeroed fields of that part's constructor in menu/screens/screen_base.cpp. The offsets
come from the reader's own structs, not from a copy here.
  python -B tools/checks/hud_group_start.py              exit 0 = all set, 1 = a field that is not
  python -B tools/checks/hud_group_start.py --selftest   the tree passes and each plant is found
"""
import os
import re
import sys

OWN = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'src', 'x64', 'clean', 'own')
READER = 'script/lua_binding_get_player_act_weapon.cpp'
SCREENS = 'menu/screens/screen_base.cpp'
GROUPS = 'weapons/parts/weapon_groups.h'
# Lua function, struct and field it reads, the constructor of that object
ASKED = [('GetPlayerActWeapon', 'Selection', 'weaponKind', 'constructGroupView')]


def source(name):
    with open(os.path.join(OWN, *name.split('/')), encoding='utf-8') as f: return f.read()


def faults(reader, screens, groups):
    out = []
    for lua, struct, field, constructor in ASKED:
        at = re.search(r'offsetof\(%s, %s\) == (0x[0-9A-Fa-f]+)' % (struct, field), reader)
        if not at: out.append('%s: no offsetof(%s, %s) in %s' % (lua, struct, field, READER)); continue
        at = int(at[1], 16)
        same = re.search(r'\bscreenGroup = (0x[0-9A-Fa-f]+)', groups)       # the same field, as the weapon group code knows it
        if not same or int(same[1], 16) != at: out.append('%s reads +%X, weapon_groups.h has the group at %s' % (lua, at, same[1] if same else 'no place'))
        body = re.search(r'\b%s\(WatchingScreen\* s\) \{(.*?)\n\}' % constructor, screens, re.S)
        if not body: out.append('no constructor %s in %s' % (constructor, SCREENS)); continue
        code = re.sub(r'//[^\n]*', '', body[1])
        zeroed = {int(x, 0) for part in re.findall(r'constructWatching<([^>]*)>', code) for x in re.findall(r'(?<![\w:])(?:0x[0-9A-Fa-f]+|\d+)\b', part)}
        zeroed |= {int(x, 16) for x in re.findall(r'field<[us]32>\(s, (0x[0-9A-Fa-f]+)\) =', code)}
        if at not in zeroed: out.append('%s: %s does not set +%X, which %s may read before a unit is bound' % (SCREENS, constructor, at, lua))
    return out


def selftest(reader, screens, groups):
    line = next(l for l in screens.split('\n') if 'constructWatching<' in l and 'HudScreen2E' in l)
    code = line.split('//')[0]
    plants = [('the constructor of the exe (group left out)', reader, screens.replace(line, code.replace('68, ', '')), groups),
              ('the group only named in the comment', reader, screens.replace(line, code.replace('68, ', '') + '// 68, set'), groups),
              ('a reader at another field', reader.replace('weaponKind) == 0x44', 'weaponKind) == 0x48'), screens, groups),
              ('the screen laid out anew', reader, screens, groups.replace('screenGroup = 0x44', 'screenGroup = 0x4C')),
              ('a constructor with another name', reader, screens.replace('constructGroupView(WatchingScreen* s) {', 'constructGroups(WatchingScreen* s) {'), groups)]
    bad = 0
    for name, *texts in plants:
        changed = texts != [reader, screens, groups]; found = faults(*texts)
        print('plant %-45s %s' % (name, 'caught: ' + found[0] if changed and found else 'MISSED' if changed else 'NOT PLANTED')); bad += not (changed and found)
    return bad


def main():
    texts = source(READER), source(SCREENS), source(GROUPS); found = faults(*texts)
    for f in found: print('FAIL', f)
    bad = selftest(*texts) if '--selftest' in sys.argv[1:] and not found else 0
    print('HUD GROUP START %s' % ('FAIL' if found or bad else 'OK (%d fields)' % len(ASKED)))
    return 1 if found or bad else 0


if __name__ == '__main__': sys.exit(main())
