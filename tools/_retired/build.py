# build.py - builds the whole program:  python -B build.py            result: out/bin
#   python -B build.py --jobs 4        so many compilers at once (default 6, idle priority)
#   python -B build.py --only PATH...  compiles these source files only
#   python -B build.py --translate     translates the game's code again although its inputs look unchanged
# Steps, each only when something changed: 1 the game's program file with our patches (out/bsp_guest.exe)  2 its code translated to C++ (out/gen, from tools/lifter)  3 the entry
# tables of our modules (out/wrap)  4 compile  5 link bsp64.exe  6 the renderer, bsp_r4.dll, and the film decoder, bink64.dll
# Needs Visual Studio Build Tools, Python with capstone, and the game's program file: BSP_GAME_EXE, default assets/ref/bsp_hybrid.exe (read only).
import concurrent.futures as F, glob, hashlib, json, os, shutil, subprocess, sys, time
ROOT = os.path.dirname(os.path.abspath(__file__)).replace('\\', '/'); os.chdir(ROOT); sys.path.insert(0, 'tools/build')
import toolchain, wrap
from locks import SET, compiler_slot
IDLE = 0x40; args = sys.argv[1:]; JOBS = int(args[args.index('--jobs') + 1]) if '--jobs' in args else SET.get('jobs', 6)
PLAIN = ['/nologo', '/c', '/O2', '/GS-', '/EHsc', '/std:c++20', '/W3', '/Isrc/runtime']
CODE = ['/nologo', '/c', '/O1', '/GS-', '/EHsc', '/std:c++20', '/w', '/Isrc/runtime']                         # the translated code
MODULE = ['/nologo', '/c', '/O2', '/GS-', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/FIpre_x64.h', '/DBSP_LIFT_PLAIN_COUNTER=1', '/DDCALL_ENABLE=0', '/DX64_PORT=1',
          '/D_CRT_SECURE_NO_WARNINGS']
ROOTS = ['/Isrc/game/replace']                                               # after the folders of the module: those may have a header of the same name
LIBS = 'user32 advapi32 ole32 winmm shell32 dbghelp gdi32 ws2_32 powrprof shlwapi'.split()
def run(cmd, what):
    with compiler_slot(): r = subprocess.run(cmd, env=toolchain.env(), capture_output=True, creationflags=IDLE)
    return r.returncode, [l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').splitlines() if 'error' in l or 'warning' in l and '/w' not in cmd or 'fatal' in l]
def mtime(p): return os.path.getmtime(p) if os.path.exists(p) else 0
def python(script, *a):
    if subprocess.run([sys.executable, '-B', script, *a], creationflags=IDLE).returncode: sys.exit('stopped: ' + script)
def stamp(name, files):                                                      # True when the files differ from the last time; call the returned function after the work
    h = hashlib.md5(); [h.update(f.encode() + open(f, 'rb').read()) for f in sorted(files)]; p = 'out/stamps/' + name; old = open(p).read() if os.path.exists(p) else ''
    def done(): os.makedirs('out/stamps', exist_ok=True); open(p, 'w').write(h.hexdigest())
    return old != h.hexdigest(), done

# ---- one object file. What a source file reads is kept beside the object (.dep), so a changed header compiles only its users
class Unit:
    def __init__(self, source, flags): self.source = source; self.flags = flags; self.object = 'out/obj/' + source.replace('/', '__').replace('src__', '').replace('out__', '') + '.obj'
    def stale(self):
        t = mtime(self.object); d = self.object + '.dep'
        if not t or not os.path.exists(d): return True
        key, *files = open(d).read().split('\n'); return key != repr(self.flags) or any(mtime(f) > t or not os.path.exists(f) for f in [self.source] + files)
    def build(self):
        t = time.time(); os.makedirs('out/obj', exist_ok=True); asm = self.source.endswith('.asm'); deps = self.object + '.json'
        cmd = [toolchain.tool('ml64.exe'), '/nologo', '/c', '/Fo' + self.object, self.source] if asm else [toolchain.tool('cl.exe'), *self.flags, '/sourceDependencies', deps, '/Fo' + self.object, self.source]
        code, lines = run(cmd, self.source)
        if code:
            if os.path.exists(self.object): os.remove(self.object)
            return self.source, lines or ['no message'], False
        files = [] if asm else [f for f in json.load(open(deps, encoding='utf-8'))['Data']['Includes'] if f.lower().startswith(ROOT.replace('/', '\\').lower())]
        if not asm: os.remove(deps)
        open(self.object + '.dep', 'w').write('\n'.join([repr(self.flags)] + files))
        if time.time() - t > 120: print('slow: %s %.0f s' % (self.source, time.time() - t), flush=True)
        return self.source, lines, True
def compile_all(units):
    todo = [u for u in units if u.stale()]; failed = 0; done = 0; t = time.time(); print('compile %d of %d files' % (len(todo), len(units)), flush=True)
    with F.ThreadPoolExecutor(JOBS) as p:
        for s, lines, ok in p.map(Unit.build, todo):
            done += 1; failed += not ok
            if not ok or lines: print(('FAILED ' if not ok else 'warning ') + s, *lines[:12], sep='\n   ', flush=True)
            if time.time() - t > 60: t = time.time(); print('   %d / %d' % (done, len(todo)), flush=True)
    if failed: sys.exit('%d files do not compile' % failed)
def link(out, objects, *more, rsp):
    open(rsp, 'w').write('\n'.join('"%s"' % x for x in ['/OUT:' + out, *more, *objects])); r = subprocess.run([toolchain.tool('link.exe'), '/nologo', '@' + rsp], env=toolchain.env(), capture_output=True)
    if r.returncode: print('\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').splitlines() if 'LNK4281' not in l and 'LNK4254' not in l)[-4000:]); sys.exit('link ' + out)

# ---- the steps
def game_code():
    python('tools/lifter/patches/image.py') if subprocess.run([sys.executable, '-B', 'tools/lifter/patches/image.py', '--check'], capture_output=True).returncode else None
    inputs = ['out/bsp_guest.exe'] + [f for f in glob.glob('tools/lifter/**/*', recursive=True) if os.path.isfile(f) and not f.endswith('extra_vas.txt') and '/patches/' not in f.replace('\\', '/')]
    changed, done = stamp('translate', inputs + ['tools/lifter/patches/entries.tsv'])
    if changed or '--translate' in args: print('translating the game (some minutes)', flush=True); python('tools/lifter/gen_all.py', 'out/gen'); done(); stamp('extra', ['tools/lifter/extra_vas.txt'])
    again, done = stamp('extra', ['tools/lifter/extra_vas.txt', 'out/gen/g_table.cpp'])
    if again: python('tools/lifter/gen_more.py'); done()
def program():
    ours = [f for d in ('runtime', 'runtime/eh', 'runtime/boot', 'runtime/patches', 'platform/windows', 'platform/render/d3d9', 'game/replace') for e in ('cpp', 'asm') for f in sorted(glob.glob('src/%s/*.%s' % (d, e)))]
    mod = json.load(open('src/game/modules.json')); listed = {m['source'] for m in mod.values()} | {x for m in mod.values() for x in m.get('extra', [])}
    U = [Unit(f.replace('\\', '/'), PLAIN) for f in ours if f.replace('\\', '/') not in listed]
    folders = sorted({i for m in mod.values() for i in m['include']})
    U += [Unit(x, MODULE + ['/I' + i for i in folders] + ROOTS) for x in sorted({x for m in mod.values() for x in m.get('extra', [])})]
    U += [Unit(s, MODULE + ['/D' + d for d in m.get('def', [])] + ['/I' + i for i in m['include']] + ROOTS) for m, s in wrap.sources(mod, MODULE, ROOTS, JOBS)]
    U += [Unit(f.replace('\\', '/'), ['/Od' if x == '/O1' and f.endswith('g_table.cpp') else x for x in CODE]) for f in sorted(glob.glob('out/gen/*.cpp'))]
    one = {}                                                                 # several parts of modules.json may live in one source file: compiled and linked once
    for u in U:
        if one.setdefault(u.object, u).flags != u.flags: sys.exit('modules.json: %s is listed twice with different settings' % u.source)
    return list(one.values())
def renderer():
    P = 'src/platform/render/'; ocean = 'src/game/effects/ocean'; S = 'out/shaders/ocean_v5'; os.makedirs(S, exist_ok=True); hlsl = P + 'host_dx11/ocean_v5/ocean_v5_game.hlsl'
    for entry, kind, name, o in (('PS_OceanV5', 'ps_5_0', 'g_psOceanV5', 'v5_ocean_ps.h'), ('CS_SurfaceV5', 'cs_5_0', 'g_csSurfaceV5', 'v5_ocean_cs.h')):
        if mtime(S + '/' + o) < mtime(hlsl) and subprocess.run([toolchain.fxc(), '/nologo', '/T', kind, '/O3', '/E', entry, '/Vn', name, '/Fh', S + '/' + o, hlsl], capture_output=True).returncode: sys.exit(hlsl)
    B = ['/nologo', '/c', '/Brepro', '/O2', '/EHsc', '/W3', '/utf-8', '/MT', '/D_CRT_SECURE_NO_WARNINGS']; oc = B + ['/std:c++17', '/fp:precise', '/I' + ocean + '/include']
    return [RUnit('%s/src/ocean_%s.cpp' % (ocean, n), oc + (['/arch:AVX2'] if n == 'avx2' else [])) for n in ('scalar', 'sse2', 'avx2', 'foam', 'host')] + [
        RUnit(P + 'r4core.cpp', B + ['/std:c++17', '/DBSP_R4_LIB', '/I' + P, '/Isrc', '/I' + ocean + '/include', '/Iout/shaders']), RUnit(P + 'r4dll.cpp', B + ['/std:c++20', '/I' + P])]
def films():
    P = 'src/platform/films/bink64/'; D = '/DHAVE_AV_CONFIG_H /D_USE_MATH_DEFINES /D_CRT_SECURE_NO_WARNINGS /DWIN32_LEAN_AND_MEAN /D_WIN32_WINNT=0x0A00 /Dinline=__inline'.split()
    I = ['/I' + P + x for x in ('glue', 'ffmpeg', 'ffmpeg/libavcodec', 'ffmpeg/compat/atomics/win32')]; B = ['/nologo', '/c', '/O2', '/MT', '/std:c11', '/utf-8', '/w'] + D + I
    main = 'bink binkaudio binkdsp blockdsp hpeldsp vlc wma_freqs'.split(); util = 'mem tx tx_float mathematics rational intmath reverse log2_tab'.split()
    files = [P + 'ffmpeg/%s/%s.c' % (d, n) for d, l in (('libavcodec', main), ('libavutil', util)) for n in l] + [P + 'glue/bink64.c']; return [RUnit(f, B) for f in files if os.path.exists(f)]
class RUnit(Unit):                                                           # the DLL has its own objects: other flags for the same source
    def __init__(self, source, flags): super().__init__(source, flags); self.object = self.object.replace('out/obj/', 'out/obj/dll__')

def built():                                                                 # which commit out/ belongs to, for tools/build/copy_out.py; empty with changed files
    g = lambda *a: subprocess.run([toolchain.git(), *a], capture_output=True, text=True).stdout.strip()
    open('out/stamps/built', 'w').write('' if g('status', '--porcelain', '--untracked-files=no') else g('rev-parse', 'HEAD'))
def main():
    if '--only' in args:
        want = {a.replace('\\', '/') for a in args[args.index('--only') + 1:]}; U = [u for u in program() + renderer() + films() if u.source in want]; [os.path.exists(u.object) and os.remove(u.object) for u in U]; return compile_all(U)
    for d in ('out/obj', 'out/bin/renderer'): os.makedirs(d, exist_ok=True)
    python('tools/build/exe_names.py', 'check')                            # names of the game program: headers up to date, no new raw address
    python('tools/faultsim/abi/abi_check.py', '--out', 'out/abi_check.tsv', *(['--strict'] if os.environ.get('FS_ABI_STRICT') else []))   # fault sim B: 8-byte members in structs the exe reads, structs > 8 bytes by value (report; FS_ABI_STRICT=1 stops)
    python('tools/faultsim/abi/regargs_check.py', 'out/ref/bsp_hybrid.exe', 'src/x64/clean/own') if os.path.exists('out/ref/bsp_hybrid.exe') and os.environ.get('FS_ABI_STRICT') else None   # fault sim B: indirect calls that drop edx (0xBCCB20 class)
    python('tools/faultsim/abi/conv_check.py', 'out/ref/bsp_hybrid.exe', 'src/x64/clean/own') if os.path.exists('out/ref/bsp_hybrid.exe') and os.environ.get('FS_ABI_STRICT') else None   # fault sim B: convention of each call into the exe vs the callee's machine code
    game_code(); U = program(); R = renderer(); B = films(); compile_all(U + R + B)
    if max(mtime(u.object) for u in U) > mtime('out/bin/bsp64.exe'):
        link('out/bin/bsp64.exe', [u.object for u in U] + [l + '.lib' for l in LIBS], '/DEBUG', '/PDB:out/bin/bsp64.pdb', '/STACK:67108864', '/BASE:0x3F0000', '/FIXED', '/DYNAMICBASE:NO', '/MAP:out/obj/bsp64.map', '/INCREMENTAL:NO', '/OPT:NOREF,NOICF', rsp='out/obj/bsp64.rsp')
    if max(mtime(u.object) for u in R) > mtime('out/bin/renderer/bsp_r4.dll'): link('out/bin/renderer/bsp_r4.dll', [u.object for u in R], '/DLL', '/IMPLIB:out/obj/bsp_r4.lib', rsp='out/obj/r4.rsp')
    if max(mtime(u.object) for u in B) > mtime('out/bin/bink64.dll'): link('out/bin/bink64.dll', [u.object for u in B], '/DLL', '/IMPLIB:out/obj/bink64.lib', '/OPT:REF,ICF', rsp='out/obj/bink64.rsp')
    shutil.copy2('out/bsp_guest.exe', 'out/bin/bsp_guest.exe'); built(); print('ready: out/bin')
    python('tools/build/assets.py', 'place')                                 # game data of out/game = hard links of assets/ (skips while the game runs)
if __name__ == '__main__': main()
