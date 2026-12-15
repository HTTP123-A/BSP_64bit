# gui_pops.py : the bytes every adapter of gui_cpp / effect_cpp / anim_cpp / lua_cpp takes from the guest stack = the "ret N" of the exe's function (read from its code)
import os, subprocess, sys
T = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(T); N = ['gui_cpp', 'effect_cpp', 'anim_cpp', 'lua_cpp', 'weapon_cpp', 'camera64', 'gui_call']
H = os.environ.get('GUI_HARNESS', r'C:\Users\ngqua\AppData\Local\Temp\claude\s\815193330760\scratchpad\wt_gui\tools\harness'); sys.path[:0] = [H, C]
import gui_fuzz as F
r = subprocess.run([sys.executable, T + '/build.py', 'gui_reg', C + '/entry.cpp', C + '/replace.cpp'] + sys.argv[1:] + [C + f'/obj/{n}.obj' for n in N], capture_output=True, text=True)
if r.returncode: sys.exit(r.stdout + r.stderr)
L = C + '/obj/t/gui_pops.txt'; open(L, 'w').close()
o = subprocess.run([C + '/obj/t/gui_reg.exe'], cwd=C + '/obj/t', env={**os.environ, 'GUI_POPS': L}, capture_output=True, text=True); print(o.stdout[-600:])
# a module of port.py with a site table: its adapters and its table in one program
import port
for mod, table, addr in (('camera_input', 'ultra::camport::sites', 'address'),):
    src = C + f'/obj/t/pops_{mod}.cpp'
    open(src, 'w').write(f'#include "{C}/wrap/{mod}.cpp"\nnamespace x32 {{ void gui_pops_more(FILE* f) {{ for (const auto& s : {table}) {{ bool seen = false; for (const auto& a : x64_abi) if (a.entry == s.entry) {{ fprintf(f, "%06X\\t%u\\t%s\\n", s.{addr}, a.pop, s.name); seen = true; }} if (!seen) printf("no adapter %06X %s\\n", s.{addr}, s.name); }} }} }}\nstatic const bool more = [] {{ if (FILE* f = fopen(getenv("GUI_POPS"), "a")) {{ x32::gui_pops_more(f); fclose(f); }} return true; }}();\n'.replace('\\\\', '\\'))
    q = port.cl(port.flags(port.MOD[mod]) + ['/Fo' + src[:-4] + '.obj', src])
    if q.returncode: sys.exit(q.stdout.decode('mbcs', 'replace')[-2000:])
    r = subprocess.run([sys.executable, T + '/build.py', 'gui_reg', C + '/entry.cpp', C + '/replace.cpp', src[:-4] + '.obj'], capture_output=True, text=True)
    if r.returncode: sys.exit(r.stdout + r.stderr)
    o = subprocess.run([C + '/obj/t/gui_reg.exe'], cwd=C + '/obj/t', env={**os.environ, 'GUI_POPS': L}, capture_output=True, text=True); print(o.stdout[-900:])
img = F.Image(F.EXE.read_bytes()); bad = 0; rows = [l.rstrip('\n').split('\t') for l in open(L)]
for va, pop, name in rows:
    fl = F.flow(img, int(va, 16)); n = {i.operands[0].imm if i.operands else 0 for i in fl.values() if i.mnemonic == 'ret'}
    if n and n != {int(pop)}: bad += 1; print(va, name, 'adapter', pop, 'exe', sorted(n))
    if not n: print(va, name, 'adapter', pop, 'exe: no ret seen')
print(len(rows), 'rows,', bad, 'wrong')
