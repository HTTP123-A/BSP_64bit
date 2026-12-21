# test_unit_key.py - a kept object of a unit (runtime step: cl /c src /Fo obj + HOST) is used only while every header it read is unchanged.
# 21/12: d3d9/cascade_walk.cpp includes ../clean/own/camera_input/lens.h; when lens.h lost a member the unit had to compile again (and fail).
# Plants: a header change, a changed table name the unit uses, a missing /sourceDependencies note (no key = compile again), an assembler unit
# with an include line. Scratch folder only, no cl run.
#   python -B tools/build/test_unit_key.py   (exit 0 = ok)
import json, os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'link', '--experiment']
import player
d = tempfile.mkdtemp().replace('\\', '/'); player.OUT = d + '/out'; os.makedirs(d + '/out/notes'); os.makedirs(d + '/own/exe'); os.makedirs(d + '/d3d9'); os.makedirs(d + '/own/lens')
tab, head, src = d + '/own/exe/addresses.h', d + '/own/lens/lens.h', d + '/d3d9/walk.cpp'
open(tab, 'w').write('#pragma once\nnamespace fn {\ninline constexpr unsigned BSP_Camera_Far = 0x00512340;\ninline constexpr unsigned BSP_Other = 0x00600000;\n}\n')
open(head, 'w').write('#pragma once\nstruct Lens { float draw; float near; };\n')
open(src, 'w').write('#include "../own/lens/lens.h"\nfloat far(const Lens& l) { return l.draw + fn::BSP_Camera_Far; }\n')
ran = []; player.unit_boundary = lambda: None; player.batch = type('NoBatch', (), {'checkpoint': staticmethod(lambda: None)})   # the checks batch exists only inside main()
class _cl:
    DEVNULL = None
    def run(c, **k):
        ran.append(c); o = next(x[3:] for x in c if x[:3] == '/Fo'); open(o, 'w').write('obj'); return player.Result(0)
player.subprocess = _cl; player.owner_playing = lambda: False; player.HELPERS.clear(); player.spot = lambda *a: None
H = player.hashlib
def key_of(cmd, s): return H.sha1(H.sha1('\0'.join(cmd).encode()).hexdigest().encode() + b'\0' + H.sha1(open(s, 'rb').read()).hexdigest().encode()).hexdigest()
def build(cmd):
    n = len(ran); player.compile_cmd(cmd, d, {}); return len(ran) > n          # True = cl ran (the unit was compiled again)
cmd = ['cl.exe', '/nologo', '/c', src, '/Fo' + d + '/out/walk.obj', '-I.', '-FI' + tab, '-O2']
note = d + '/out/notes/' + key_of(cmd, src) + '.json'
json.dump({'Version': '1.2', 'Data': {'Source': src, 'Includes': [tab, head]}}, open(note, 'w'))   # what cl /sourceDependencies writes
bad = []
def want(what, got, expected):
    if got != expected: bad.append('%s: cl %s' % (what, 'ran' if got else 'did not run'))
want('first build', build(cmd), True); want('nothing changed', build(cmd), False)
open(head, 'w').write('#pragma once\nstruct Lens { float near; };\n')                     # the header lost a member the unit names
want('the included header changed', build(cmd), True); want('then unchanged', build(cmd), False)
open(tab, 'a').write('namespace fn {\ninline constexpr unsigned BSP_Unused_New = 0x00700000;\n}\n')
want('a new table name the unit does not use', build(cmd), False)
b = open(tab).read().replace('0x00512340', '0x00512344'); open(tab, 'w').write(b)
want('a table name the unit uses changed', build(cmd), True)
os.remove(note)
want('no note after the compile', build(cmd), True); want('still no note', build(cmd), True)
asm = d + '/d3d9/x.asm'; open(asm, 'w').write('.code\nx proc\n ret\nx endp\nend\n')
am = ['ml64.exe', '/nologo', '/c', '/Fo' + d + '/out/x.obj', asm]
want('assembler unit, first', build(am), True); want('assembler unit without includes, unchanged', build(am), False)
open(asm, 'w').write('include consts.inc\n.code\nx proc\n ret\nx endp\nend\n')
want('assembler unit with an include, first', build(am), True); want('assembler unit with an include, again', build(am), True)
for x in bad: print('FAIL', x)
print('test_unit_key: %s (%d plants: header change, table names, missing note, assembler include)' % ('FAILED' if bad else 'ok', 13))
sys.exit(1 if bad else 0)
