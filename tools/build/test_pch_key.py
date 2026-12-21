# test_pch_key.py - the precompiled header's cache key covers every header it read, name tables in full (B10.48: addresses.h gained a name that
# no header of pre_x64.h uses, the old pre_x64.h .pch was kept, #pragma once hid the new name from the units). Scratch folder only, no cl run.
#   python -B tools/build/test_pch_key.py   (exit 0 = ok)
import json, os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'link', '--experiment']
import player
d = tempfile.mkdtemp().replace('\\', '/'); player.OUT = d; os.makedirs(d + '/notes'); os.makedirs(d + '/own/exe')
tab, pre, src, obj = d + '/own/exe/addresses.h', d + '/pre_x64.h', d + '/pch.cpp', d + '/pch.obj'
open(tab, 'w').write('#pragma once\nnamespace eh {\ninline constexpr unsigned AiGroup_Describe = 0x00512340;\n}\n')
open(pre, 'w').write('#pragma once\n#include "own/exe/addresses.h"\nstruct Pre { int a; };\n')
open(src, 'w').write('// precompiled pre_x64.h\n')
cmd = ['cl.exe', '/c', '/O2', '/Yc' + pre, '/FI' + pre, '/Fp' + d + '/pch.pch', '/Fo' + obj, src]
ran = []; player.unit_boundary = lambda: None; player.batch = type('NoBatch', (), {'checkpoint': staticmethod(lambda: None)})   # the checks batch exists only inside main()
class _cl:
    DEVNULL = None
    def run(c, **k): ran.append(c); open(obj, 'w').write('obj'); return player.Result(0)
player.subprocess = _cl; player.owner_playing = lambda: False; player.HELPERS.clear()
def build():
    n = len(ran); player.compile_cmd(cmd, d, {}); return len(ran) > n          # True = cl would run (the pch is remade)
key = player.hashlib.sha1(player.hashlib.sha1('\0'.join(cmd).encode()).hexdigest().encode() + b'\0' + player.hashlib.sha1(open(src, 'rb').read()).hexdigest().encode()).hexdigest()
json.dump({'Version': '1.2', 'Data': {'Source': src, 'Includes': [pre, tab]}}, open(d + '/notes/' + key + '.json', 'w'))   # what cl /sourceDependencies writes
first = build(); kept = not build()
k0 = player.deps_sha(d + '/notes/' + key + '.json', True); u0 = player.deps_sha(d + '/notes/' + key + '.json')
b = bytearray(open(tab, 'rb').read()); i = b.index(b'0x00512340') + 9; b[i] = ord('1'); open(tab, 'wb').write(bytes(b))   # one byte of the generated table
k1 = player.deps_sha(d + '/notes/' + key + '.json', True); u1 = player.deps_sha(d + '/notes/' + key + '.json'); remade1 = build()
open(tab, 'a').write('namespace eh {\ninline constexpr unsigned AiGroup_DescribeDebug_Unwind = 0x00512400;\n}\n')   # the B10.48 case: a new name
remade2 = build(); kept2 = not build()
print('first build ran: %s, unchanged kept: %s; one byte of addresses.h: pch key changed %s (unit-style key changed %s), pch remade %s; new name: remade %s, then kept %s'
      % (first, kept, k0 != k1, u0 != u1, remade1, remade2, kept2))
sys.exit(0 if first and kept and k0 != k1 and remade1 and remade2 and kept2 else 1)
