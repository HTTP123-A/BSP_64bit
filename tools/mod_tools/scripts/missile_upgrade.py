# 2026-12-05 MISSILE_UPG: offer the mod's missile ships at the unit selection of every mission (like BSM03 Palawan / Perry).
# 23.12 (branch unitsel): missiontree.lua is NOT edited any more. The 12-05 version appended these classes to "allunitsid" of every side block
#   with a matching changeable Type; that made DESIGNATED rows (Slava x3, Kirov x3 ... in IJN20) of ships that are not in the mission. The unit
#   selection offers an upgrade from VehicleClass (Unlock = true) + unitlib.lua + the side (50EF80 / 50A400), not from allunitsid, and the chosen
#   class is loaded with the scene. Layer 34 of the release stage (tools/scale_release_stage/unitsel_layer.py) removes the old rows.
#   Missile classes by side (what the game already pairs by Race: Japanese side = Race 1 / 4):
#   Allied:   Destroyer -> 985 Perry, 1022 Sa'ar 5;  Cruiser -> 969 Burke, 978 Ticonderoga;  BattleShip -> 984 Iowa 1984
#   Japanese: Destroyer -> 1023 Steregushchiy;       Cruiser -> 1012 Kongo DDG, 977 Slava, 982 Kirov, 979 Type 055
# unitlib.lua: entries for these classes (the unit selection takes the class from the unit library), Burke un-hidden
#   (the "50 Lua slots" limit that made it crash is gone with LUASLOT_C).
# Usage: python missile_upgrade.py <game dir>   (writes unitlib.lua; backups and LuaCheck are done by the caller)
import re, sys
GD = sys.argv[1]
DT = GD + r'\scripts\datatables'
UPG = {'allied': {'Destroyer': [985, 1022], 'Cruiser': [969, 978], 'BattleShip': [984]},
       'japanese': {'Destroyer': [1023], 'Cruiser': [1012, 977, 982, 979]}}
LIB = [  # class, name, background, foreground, description
    (969, 'USA - Arleigh Burke class', 'fletcher_ul.tga', 'CA_l.tga', 'Arleigh Burke class guided missile destroyer (DDG-51), US Navy 1991. Aegis, Mk 41 VLS with Standard, Tomahawk and Harpoon, 5 inch gun, Phalanx. Model: Yi Tsung Lee / WTigerTw.'),
    (978, 'USA - Ticonderoga class', 'baltimore_ul.tga', 'CA_l.tga', 'Ticonderoga class guided missile cruiser (CG-47), US Navy 1983. Aegis, Mk 41 VLS, two 5 inch guns, Harpoon.'),
    (984, 'USA - Iowa class 1984', 'iowa_ul.tga', 'BB_l.tga', 'USS New Jersey after the 1980s modernisation: nine 16 inch guns plus Tomahawk, Harpoon and Phalanx.'),
    (1022, "Israel - Sa'ar 5 class", 'fletcher_ul.tga', 'DD_l.tga', "Sa'ar 5 class corvette INS Lahav, Israeli Navy 1994. Harpoon, Barak VLS, Typhoon 25 mm, Mk 32 torpedo tubes."),
    (1023, 'Russia - Steregushchiy class', 'akizuki_ul.tga', 'DD_l.tga', 'Steregushchiy class corvette (Project 20380), Russian Navy 2008. A-190 100 mm gun, Redut VLS, Uran missiles. Model: Muhamad Mirza Arrafi.'),
    (1012, 'Japan - Kongo class DDG', 'kongo_ul.tga', 'CA_l.tga', 'Kongo class guided missile destroyer (DDG-173), JMSDF 1993. Aegis, Mk 41 VLS, Harpoon, 127 mm gun. Model: SB-129 / hrd4588.'),
    (977, 'Russia - Slava class', 'takao_ul.tga', 'CA_l.tga', 'Slava class missile cruiser (Project 1164), Soviet Navy 1982. 16 P-1000 Vulkan anti-ship missiles, S-300F, twin 130 mm.'),
    (982, 'Russia - Kirov class', 'myoko_ul.tga', 'BC_l.tga', 'Kirov class battlecruiser (Project 1144), Soviet Navy 1980. 20 P-700 Granit, S-300F, nuclear powered. Model: Muhamad Mirza Arrafi.'),
    (979, 'China - Type 055 class', 'mogami_ul.tga', 'CA_l.tga', 'Type 055 destroyer Nanchang, PLA Navy 2020. 112 VLS cells with YJ-18 and HHQ-9, 130 mm gun.'),
]

def rd(p): return open(p, encoding='latin-1', newline='').read()
def wr(p, s): open(p, 'w', encoding='latin-1', newline='').write(s)

vc = rd(DT + r'\autoload\vehicleclasses.lua')
idx = [(m.start(), int(m.group(1))) for m in re.finditer(r'(?m)^VehicleClass\[(\d+)\]\s*=', vc)]
T = {}
for k, (s, i) in enumerate(idx):
    e = idx[k + 1][0] if k + 1 < len(idx) else len(vc)
    m = re.search(r'\["Type"\]\s*=\s*"(\w+)"', vc[s:e]); T[i] = m.group(1) if m else None
for side in UPG.values():
    for ty, ids in side.items():
        for i in ids:
            if T.get(i) != ty: raise SystemExit('class %d is %s, expected %s' % (i, T.get(i), ty))

ul = rd(DT + r'\unitlib.lua')
have = set(int(x) for x in re.findall(r'\["VehicleClass"\]\s*=\s*(\d+)', ul))
anchor = '\t\t-- Arleigh Burke (969) hidden: loading it here nests missile classes past the engine limit'
if anchor not in ul: raise SystemExit('unitlib anchor not found')
blk = '\t\t-- 2026-12-05 MISSILE_UPG: missile ships offered at unit selection (Burke un-hidden: LUASLOT_C lifted the 50 Lua slot limit)\r\n'
for cid, name, bg, fg, desc in LIB:
    if cid in have: continue
    blk += ('\t\t{ -- %s\r\n\t\t\t["Name"] = "%s",\r\n\t\t\t["VehicleClass"] = %d,\r\n\t\t\t["GUITextureBackGround"] = "%s",\r\n'
            '\t\t\t["GUITextureForeGround"] = "%s",\r\n\t\t\t["Description"] =\r\n\t\t\t{\r\n\t\t\t\t"",\r\n\t\t\t\t"",\r\n\t\t\t\t"%s",\r\n\t\t\t},\r\n\t\t},\r\n'
            % (name, name, cid, bg, fg, desc.replace('"', '\\"')))
ul2 = ul.replace(anchor, blk.rstrip('\r\n'))
wr(DT + r'\unitlib.lua', ul2)
print('unitlib: %d missile classes listed' % sum(1 for c in LIB if c[0] not in have))
