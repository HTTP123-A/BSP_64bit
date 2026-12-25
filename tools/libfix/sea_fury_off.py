"""sea_fury_off.py - if the Sea Fury flight of train 8 fails: take the row of class 1954 out of the Tactical Library (layer file scripts/datatables/unitlib.lua).
  python -B sea_fury_off.py IN_unitlib.lua OUT_unitlib.lua       (IN = the unitlib.lua of the game data; OUT = the file of a data layer over it)
Only the row "{ -- Hawker Sea Fury FB.11" is wrapped in a Lua block comment; every other byte is kept. Checks with library_check.library_ids: the id 1954 is gone, all others stay."""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'checks'))
import library_check as L

def off(b):
    m = re.search(rb'(?m)^([ \t]*)\{ -- Hawker Sea Fury FB\.11[^\n]*\n.*?^\1\},[ \t]*\r?\n', b, re.S)
    if not m or b'["VehicleClass"] = 1954' not in m[0] or m[0].count(b'\n\t\t{') or b']]' in m[0]: sys.exit('sea_fury_off: the row was not found as expected (already off?)')
    return b[:m.start()] + b'--[[' + m[0].rstrip(b'\r\n').rstrip() + b']]\n' + b[m.end():]

if __name__ == '__main__':
    if len(sys.argv) != 3: sys.exit(__doc__)
    src = open(sys.argv[1], 'rb').read(); out = off(src)
    a, c = L.library_ids(src.decode('latin1')), L.library_ids(out.decode('latin1'))
    assert 1954 in a and 1954 not in c and sorted(set(a) - {1954}) == sorted(set(c)), 'ids differ'
    os.makedirs(os.path.dirname(os.path.abspath(sys.argv[2])), exist_ok=True); open(sys.argv[2], 'wb').write(out); print('1954 out: %d rows -> %d, %s' % (len(a), len(c), sys.argv[2]))
