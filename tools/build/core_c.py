# core_c.py : step C of docs/proposals/g2_one_tree.md - game_core.lib from THIS repository's lifter, compared member by member with d16f2960..
# (the library B10.11 .. B10.13 linked: guest64 TRAIN3 33f5d83b.. with g_900.obj of the class-42 fix, see core_d16f.py).
#
#   d16f mixes two lifter states (step gen does both; needs out/bsp_guest.exe from tools/lifter/patches/image.py):
#   X32LIFT_BF7420=ftol2 python -B tools/lifter/gen_all.py out/gen   (BF7420 = ftol2 as TRAIN3: the 303 big files)
#   python -B tools/lifter/gen_more.py                               (BF7420 = cvtt as f89076c8c: g_900.cpp)
#   A gen_all without the variable gives a NEWER game_core (every BF7420 site as cvtt): that is lane A's change, not d16f.
# Result 16.12 (g2b): 302 of 304 members identical after masking; g_105.obj = same size, same instructions (dumpbin /disasm), same symbol set,
# only the symbol table order (guest64's g_105.cpp has 8 'extern Fn' lines in another order); g_900.obj differs only by the object path LENGTH
# (d16f compiled it in autotrain_x\core, 61 characters): core_d16f.py, which compiles at that length, gets it equal after masking.
#   python -B tools/build/core_c.py [--jobs 6] [gen] [diff] [compile] [lib] [compare]      (no step = gen compile lib compare)
# Output: LIB below (tools/build/player.py links it).
# diff    : out/gen/*.cpp against guest64 game_core\gen (TRAIN3 sources, 14.12) and g_900.cpp against autotrain_x\core (sha 11346390..)
# compile : every out/gen/*.cpp with guest64 build.py's GEN flags (-O1 -GS- -EHsc -std:c++20 -Iruntime -w; g_table.cpp -Od), runtime = src/runtime/x32lift.h,
#           in a folder whose path has the length of guest64's, so the object path inside each .obj keeps its length
# lib     : lib.exe in sorted order (as guest64 build.py)
# compare : each member against out/prebuilt/game_core.lib (d16f) after masking the COFF time stamp, the object path and the .chks64 section
import concurrent.futures as F, glob, hashlib, os, re, shutil, subprocess, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
GUEST = os.environ.get('GUEST64', r'C:/BSP/Battlestation Pacifics/MOD/agents/sub/guest64')
REF = REPO + '/out/prebuilt/game_core.lib'
W = (REPO + '/out/core_c_' + 'w' * 52)[:52] + '/'               # len('C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64') = 52
assert len(W) == 53
args = sys.argv[1:]; J = int(args[args.index('--jobs') + 1]) if '--jobs' in args else 6
STEPS = [a for a in args if not a.startswith('--') and not a.isdigit()] or ['gen', 'compile', 'lib', 'compare']
LIB = W + 'game_core/game_core.lib'
IDLE = 0x40 | 0x08000000
sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
env = dict(l.rstrip('\n').split('=', 1) for l in open(REPO + '/out/prebuilt/env64.txt', errors='replace') if '=' in l)
PATH = env[next(x for x in env if x.upper() == 'PATH')].split(';')
tool = lambda n: next(p + '\\' + n for p in PATH if os.path.exists(p + '\\' + n))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core_d16f import members


def mask_obj(b):
    """core_d16f.mask_obj for any g_*.obj: COFF time stamp, the object path, the .chks64 section"""
    b = bytearray(b); b[4:8] = b'\0' * 4
    for m in re.finditer(rb'[A-Za-z]:\\[ -~]*?\\game_core\\obj\\g_\w+\.obj\0', b): b[m.start():m.end() - 1] = b'#' * (m.end() - 1 - m.start())
    for i in range(int.from_bytes(b[2:4], 'little')):
        s = 20 + 40 * i
        if b[s:s + 8].rstrip(b'\0') == b'.chks64':
            size, ptr = int.from_bytes(b[s + 16:s + 20], 'little'), int.from_bytes(b[s + 20:s + 24], 'little'); b[ptr:ptr + size] = b'\0' * size
    return bytes(b)


def gen():
    for cmd, extra in ((['tools/lifter/gen_all.py', 'out/gen'], {'X32LIFT_BF7420': 'ftol2'}), (['tools/lifter/gen_more.py'], {})):
        r = subprocess.run([sys.executable, '-B'] + cmd, cwd=REPO, env=dict(os.environ, **extra), capture_output=True, creationflags=IDLE)
        print(cmd[0], r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip().split('\n')[-1][:300], flush=True)
        if r.returncode: sys.exit(1)
    print('g_900.cpp sha', sha(REPO + '/out/gen/g_900.cpp')[:16], '(d16f: 113463905502e2c5)')


def diff():
    gen = sorted(os.path.basename(p) for p in glob.glob(REPO + '/out/gen/*.cpp')); ref = sorted(os.path.basename(p) for p in glob.glob(GUEST + '/game_core/gen/*.cpp'))
    if gen != ref: print('file lists differ: only ours', sorted(set(gen) - set(ref))[:10], 'only guest64', sorted(set(ref) - set(gen))[:10])
    same = [f for f in gen if f in ref and open(REPO + '/out/gen/' + f, 'rb').read() == open(GUEST + '/game_core/gen/' + f, 'rb').read()]
    print('out/gen vs guest64 game_core/gen: %d of %d files identical; differ: %s' % (len(same), len(gen), ' '.join(sorted(set(gen) - set(same)))[:2000]))
    print('g_900.cpp sha', sha(REPO + '/out/gen/g_900.cpp')[:16], '(class-42 g_900 of autotrain_x\\core = 113463905502e2c5)')


def compile_():
    """objects are kept when source, header and flags are the same (key file next to each object)"""
    os.makedirs(W + 'game_core/obj', exist_ok=True); os.makedirs(W + 'runtime', exist_ok=True); os.makedirs(W + 'game_core/gen', exist_ok=True)
    shutil.copy(REPO + '/src/runtime/x32lift.h', W + 'runtime/x32lift.h'); head = sha(W + 'runtime/x32lift.h')
    for f in glob.glob(W + 'game_core/gen/*.cpp'):
        if not os.path.exists(REPO + '/out/gen/' + os.path.basename(f)): os.remove(f)
    for f in glob.glob(REPO + '/out/gen/*.cpp'):
        d = W + 'game_core/gen/' + os.path.basename(f)
        if not os.path.exists(d) or open(d, 'rb').read() != open(f, 'rb').read(): shutil.copy(f, d)
    GEN = ['-O1', '-GS-', '-EHsc', '-std:c++20', '-Iruntime', '-w']
    def one(f):
        o = 'game_core/obj/' + os.path.basename(f)[:-4] + '.obj'; c = [tool('cl.exe'), '/nologo', '/c', 'game_core/gen/' + os.path.basename(f), '/Fo' + o] + (['-Od'] + GEN[1:] if f.endswith('g_table.cpp') else GEN)
        key = hashlib.sha1(('\0'.join(c) + head + sha(f)).encode()).hexdigest()
        if os.path.exists(W + o) and os.path.exists(W + o + '.key') and open(W + o + '.key').read() == key: return f, 0, 'kept'
        r = subprocess.run(c, cwd=W, env=env, capture_output=True, creationflags=IDLE)
        if not r.returncode: open(W + o + '.key', 'w').write(key)
        return f, r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-600:]
    fs = sorted(glob.glob(W + 'game_core/gen/*.cpp')); bad = kept = 0
    with F.ThreadPoolExecutor(J) as p:
        for i, (f, code, text) in enumerate(p.map(one, fs[::-1])):     # the big g_table.cpp first
            kept += text == 'kept'
            if code: bad += 1; print('FAILED', f, text, flush=True)
            if i % 50 == 0: print('compiled', i + 1, 'of', len(fs), flush=True)
    print('compile done, %d units, %d kept, failed %d' % (len(fs), kept, bad)); bad and sys.exit(1)


def lib():
    objs = ['game_core/obj/' + os.path.basename(f)[:-4] + '.obj' for f in sorted(glob.glob(W + 'game_core/gen/*.cpp'))]
    open(W + 'lib.rsp', 'w').write('\n'.join('"%s"' % o for o in objs))
    r = subprocess.run([tool('lib.exe'), '/nologo', '/OUT:game_core/game_core.lib', '@lib.rsp'], cwd=W, env=env, capture_output=True, creationflags=IDLE)
    print('lib', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-400:]); r.returncode and sys.exit(1)


def compare():
    if not os.path.exists(REF): print('no reference', REF); return
    a, b = members(LIB), members(REF)
    same = [k for k in b if k in a and mask_obj(a[k]) == mask_obj(b[k])]
    differ = sorted(k for k in b if k in a and k not in same)
    lines = ['game_core.lib from this repository vs d16f2960 (%s): %d members, %d identical after masking time stamp / object path / .chks64'
             % (REF, len(b), len(same)), 'differ: ' + ' '.join(differ), 'only ours: ' + ' '.join(sorted(set(a) - set(b))), 'only d16f: ' + ' '.join(sorted(set(b) - set(a)))]
    open(REPO + '/out/core_c_compare.txt', 'w').write('\n'.join(lines) + '\n'); print('\n'.join(lines))


if __name__ == '__main__':
    for s in STEPS: {'gen': gen, 'diff': diff, 'compile': compile_, 'lib': lib, 'compare': compare}[s]()
