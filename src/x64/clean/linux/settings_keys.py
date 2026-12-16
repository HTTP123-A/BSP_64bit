"""settings_keys.py LOADER.cpp > settings_keys.tsv: where the game's settings reader puts each key of shipglobals.lua.
Reads the generated translation of the reader (own/generated_script/xscript83b5e0l_01.cpp, function 0x83B5E0): every
  push "Key" ... [push N; GetByIndex] ... memory<float>(REG + 0xOFF) = float(fpu.pop())
becomes one row: key, index (1-based, empty for a plain value), base register, offset, type, line. esi = the settings object;
edi inside the Physics block = settings + 0x38 * hull kind (Ship, TBoat, Submarine). Used by linux/assets.cpp (loadShipSettings)."""
import re, sys
src = open(sys.argv[1], encoding='latin1').read().splitlines()
key = idx = None
for i, l in enumerate(src):
    m = re.search(r'(?:push\(c, (?:0x[0-9A-F]+u|[\w:]+)\)|word[0-9A-F]+ = (?:0x[0-9A-F]+u|[\w:]+));\s*// "([^"]+)"', l)   # the key's text by address or by its exe.tsv name
    if m: key, idx = m.group(1), None; continue
    m = re.match(r'\s*push\(c, (\d+)\);', l)
    if m and any('GetByIndex' in s for s in src[i + 1:i + 7]): idx = int(m.group(1))
    m = re.search(r'memory<(float|u32|s32|u8)>\((\w+) \+ 0x([0-9A-F]+)\) = (?:float\(fpu\.pop\(\)\)|eax|al)', l)
    if m and key and m.group(2) != 'esp':
        print(f"{key}\t{idx or ''}\t{m.group(2)}\t0x{int(m.group(3), 16):X}\t{m.group(1)}\t{i + 1}")
