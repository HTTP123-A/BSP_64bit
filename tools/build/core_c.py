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
#   python -B tools/build/core_c.py [--jobs 6] [gen] [k2] [diff] [compile] [lib] [compare]      (no step = gen k2 compile lib compare)
# k2      : B10.16's K2 (src/x64/k2/k2gen.py): the 27,815 lifted functions of src/x64/k2/dead.txt are cut out of out/gen into out/k2gen,
#           each address keeps a one-line entry into k2_dead_call (g_k2dead.cpp, /bigobj). compile/lib then use out/k2gen; the lib is compared
#           with lane A's K2 lib (REF_K2). Without the k2 step (gen compile lib) the full d16f lib is built and compared as before.
#           G1: the functions of src/x64/k2/guest_off.tsv (rows of native64 done ranges that always run) and of guest_off_cascade.tsv (only those call them)
#           are cut the same way; their entry STOPs (GUEST_OFF_CALL).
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
REF_K2 = os.environ.get('REF_K2', r'C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain_k2/game_core/game_core.lib')   # B10.16 / B10.17
K2SRC = REPO + '/out/k2gen'
WATCH = os.environ.get('BSP_WORD_WATCH') == '1'                 # player.py --word-watch
MEMCHK = os.environ.get('BSP_MEM_CHECK') == '1'                 # player.py --checked (memguard): every load and store of the translated code checked (tools/native64/mem_check.py)
W = (REPO + ('/out/core_w_' if WATCH else '/out/core_m_' if MEMCHK else '/out/core_c_') + 'w' * 52)[:52] + '/'               # len('C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64') = 52
assert len(W) == 53
args = sys.argv[1:]; J = int(args[args.index('--jobs') + 1]) if '--jobs' in args else 6
STEPS = [a for a in args if not a.startswith('--') and not a.isdigit()] or ['gen', 'k2', 'compile', 'lib', 'compare']
SRC = REPO + ('/out/k2gen' if 'k2' in STEPS or ('gen' not in STEPS and os.path.exists(REPO + '/out/k2gen/STAMP')) else '/out/gen')   # what compile/lib take
LIB = W + 'game_core/game_core.lib'
IDLE = 0x40 | 0x08000000
ONE_THREAD = (0x20 if os.environ.get('BSP_BUILD_KIND') == 'product' else 0x4000) | 0x08000000   # 23.12: the generators (gen, k2): Normal / BelowNormal, never Idle
sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
env = dict(l.rstrip('\n').split('=', 1) for l in open(REPO + '/out/prebuilt/env64.txt', errors='replace') if '=' in l)
PATH = env[next(x for x in env if x.upper() == 'PATH')].split(';')
tool = lambda n: next(p + '\\' + n for p in PATH if os.path.exists(p + '\\' + n))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core_d16f import members


def mask_obj(b):
    """core_d16f.mask_obj for any g_*.obj: COFF time stamp, the object path, the .chks64 section"""
    b = bytearray(b); big = b[:4] == b'\0\0\xff\xff'                      # 23.12: /bigobj header (g_k2dead): time stamp at 8, 32-bit section count at 44
    if big: b[8:12] = b'\0' * 4
    else: b[4:8] = b'\0' * 4
    for m in re.finditer(rb'[A-Za-z]:\\[ -~]*?\\game_core\\obj\\g_\w+\.obj\0', b): b[m.start():m.end() - 1] = b'#' * (m.end() - 1 - m.start())
    for i in range(int.from_bytes(b[44:48], 'little') if big else int.from_bytes(b[2:4], 'little')):
        s = (56 if big else 20) + 40 * i
        if b[s:s + 8].rstrip(b'\0') == b'.chks64':
            size, ptr = int.from_bytes(b[s + 16:s + 20], 'little'), int.from_bytes(b[s + 20:s + 24], 'little'); b[ptr:ptr + size] = b'\0' * size
    return bytes(b)


def gen():
    for cmd, extra in ((['tools/lifter/gen_all.py', 'out/gen'], {'X32LIFT_BF7420': 'ftol2'}), (['tools/lifter/gen_more.py'], {})):
        r = subprocess.run([sys.executable, '-B'] + cmd, cwd=REPO, env=dict(os.environ, **extra), capture_output=True, creationflags=ONE_THREAD)
        print(cmd[0], r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip().split('\n')[-1][:300], flush=True)
        if r.returncode: sys.exit(1)
    print('g_900.cpp sha', sha(REPO + '/out/gen/g_900.cpp')[:16], '(d16f: 113463905502e2c5)')


def diff():
    gen = sorted(os.path.basename(p) for p in glob.glob(REPO + '/out/gen/*.cpp')); ref = sorted(os.path.basename(p) for p in glob.glob(GUEST + '/game_core/gen/*.cpp'))
    if gen != ref: print('file lists differ: only ours', sorted(set(gen) - set(ref))[:10], 'only guest64', sorted(set(ref) - set(gen))[:10])
    same = [f for f in gen if f in ref and open(REPO + '/out/gen/' + f, 'rb').read() == open(GUEST + '/game_core/gen/' + f, 'rb').read()]
    print('out/gen vs guest64 game_core/gen: %d of %d files identical; differ: %s' % (len(same), len(gen), ' '.join(sorted(set(gen) - set(same)))[:2000]))
    print('g_900.cpp sha', sha(REPO + '/out/gen/g_900.cpp')[:16], '(class-42 g_900 of autotrain_x\\core = 113463905502e2c5)')


def k2():
    """out/gen -> out/k2gen with the committed dead list (k2gen.py checks it against what it computes now and reports both)"""
    X = REPO + '/src/x64/k2/'
    e = dict(os.environ, K2_LEAD_GEN=REPO + '/out/gen', K2_G900=REPO + '/out/gen/g_900.cpp', K2_IMAGE=REPO + '/out/bsp_guest.exe',
             K2_UNREACH=REPO + '/docs/proposals/step10/unreachable_lifted.txt', K2_HITS=X + 'k1_hits.txt', K2_OUT=K2SRC,
             K2_REPORT=REPO + '/out/k2report', K2_DEAD=X + 'dead.txt', K2_CPP_ROOT=REPO + '/src/x64',
             K2_GUEST_OFF=X + 'guest_off.tsv',   # G1: the bodies of rows that always run (tools/checks/guest_off.py)
             K2_GUEST_CASCADE=X + 'guest_off_cascade.tsv')   # G1 cascade: the bodies only cut bodies call (k2gen.py proves the graph, guest_off.py R7 the C++)
    if os.path.exists(K2SRC + '/STAMP'): os.remove(K2SRC + '/STAMP')
    r = subprocess.run([sys.executable, '-B', X + 'k2gen.py'], cwd=REPO, env=e, capture_output=True, creationflags=ONE_THREAD)
    out = (r.stdout + r.stderr).decode('mbcs', 'replace'); print(out.strip()[-1500:]); r.returncode and sys.exit('k2gen failed')
    a, b = open(REPO + '/out/k2report/dead.txt').read(), open(X + 'dead.txt').read()
    if a != b: sys.exit('k2: written dead list differs from src/x64/k2/dead.txt')
    open(K2SRC + '/STAMP', 'w').write('k2gen from out/gen, dead list sha %s, guest off sha %s, cascade sha %s\n' % (sha(X + 'dead.txt')[:16], sha(X + 'guest_off.tsv')[:16], sha(X + 'guest_off_cascade.tsv')[:16]))


def compile_():
    """objects are kept when source, header and flags are the same (key file next to each object)"""
    os.makedirs(W + 'game_core/obj', exist_ok=True); os.makedirs(W + 'runtime', exist_ok=True); os.makedirs(W + 'game_core/gen', exist_ok=True)
    shutil.copy(REPO + '/src/runtime/x32lift.h', W + 'runtime/x32lift.h'); head = sha(W + 'runtime/x32lift.h')
    for f in glob.glob(W + 'game_core/gen/*.cpp'):
        if not os.path.exists(SRC + '/' + os.path.basename(f)): os.remove(f)
    print('compile from', SRC)
    for f in glob.glob(SRC + '/*.cpp'):
        d = W + 'game_core/gen/' + os.path.basename(f)
        if not os.path.exists(d) or open(d, 'rb').read() != open(f, 'rb').read(): shutil.copy(f, d)
    GEN = ['-O1', '-GS-', '-EHsc', '-std:c++20', '-Iruntime', '-w']
    if WATCH:
        sys.path.insert(0, REPO + '/tools/native64'); import word_watch; GEN += word_watch.flags('g.cpp')
    if MEMCHK:
        sys.path.insert(0, REPO + '/tools/native64'); import mem_check; GEN += mem_check.flags('g.cpp')
    def one(f):
        o = 'game_core/obj/' + os.path.basename(f)[:-4] + '.obj'; c = [tool('cl.exe'), '/nologo', '/c', 'game_core/gen/' + os.path.basename(f), '/Fo' + o] + (['-Od'] + GEN[1:] if f.endswith('g_table.cpp') else GEN) + (['/bigobj'] if f.endswith('g_k2dead.cpp') else [])
        key = hashlib.sha1(('\0'.join(c) + head + sha(f)).encode()).hexdigest()
        if os.path.exists(W + o) and os.path.exists(W + o + '.key') and open(W + o + '.key').read() == key: return f, 0, 'kept'
        h = farm.pick(LOCAL) if CFG else None                              # 23.12: a helper PC compiles it (same command, same paths), or here (LOCAL held)
        got = h.run(c, W[:-1], 'game_core/gen/' + os.path.basename(f)) if h else None
        if got == 'ok':
            open(W + o + '.key', 'w').write(key); farm.STATS['remote'] = farm.STATS.get('remote', 0) + 1; return f, 0, 'remote ' + h.name
        if h or not CFG: LOCAL.acquire()                                  # at most J compiles here (the pool is bigger with helpers)
        try: r = subprocess.run(c, cwd=W, env=env, capture_output=True, creationflags=IDLE)
        finally: LOCAL.release()
        if got == 'check': check(h, W + o)
        if not r.returncode: open(W + o + '.key', 'w').write(key)
        return f, r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-600:]
    if '--helpers' in args: helpers(W + 'game_core/gen', [W + 'runtime/x32lift.h'])
    fs = sorted(glob.glob(W + 'game_core/gen/*.cpp')); bad = kept = 0
    with F.ThreadPoolExecutor(J + sum(c.get('jobs', 8) for c in CFG)) as p:
        for i, (f, code, text) in enumerate(p.map(one, fs[::-1])):     # the big g_table.cpp first
            kept += text == 'kept'
            if code: bad += 1; print('FAILED', f, text, flush=True)
            if i % 50 == 0: print('compiled', i + 1, 'of', len(fs), flush=True)
    if farm.HELPERS or farm.STATS.get('remote'): print('helpers: %d units compiled remotely, %d spot checks equal' % (farm.STATS.get('remote', 0), farm.STATS.get('checked', 0)), flush=True)
    farm.drop_helpers('core compile done')
    if farm.FATAL: sys.exit('core: a helper object differs from main (fail closed): ' + farm.FATAL[0])
    print('compile done, %d units, %d kept, failed %d' % (len(fs), kept, bad)); bad and sys.exit(1)


# ---- 23.12: helper PCs (tools/build/farm.py, local.json "helpers") for the compile step: player.py passes --helpers. The g_*.obj carry a COFF time
# stamp (no /Brepro in GEN), so a spot check compares them as compare() does: time stamp, object path and .chks64 masked (mask_obj); anything else
# different = FATAL (the build stops).
import farm, threading
LOCAL = threading.Semaphore(J); CFG = []
def helpers(gen, extra):
    import subprocess as sp
    farm.log = lambda *a: print(*a, flush=True); farm.KIND = os.environ.get('BSP_BUILD_KIND', 'experiment'); farm.REPO = REPO
    farm.MAIN = os.path.dirname(sp.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=REPO, capture_output=True, text=True).stdout.strip() or REPO + '/.git').replace('\\', '/')
    cfg = [c for c in farm.helper_config() if c.get('os') == 'win' or c.get('core')]   # Linux: only with a remote_cl.py that returns relative outputs (23.12), "core": true
    if not cfg: return
    if not os.environ.get('COMPUTERNAME'): print('helpers NOT used: no COMPUTERNAME'); return
    CFG.extend(cfg)
    d = os.path.dirname(tool('cl.exe')); md5 = {d + '\\' + f: hashlib.md5(open(d + '\\' + f, 'rb').read()).hexdigest() for f in ('cl.exe', 'c1.dll', 'c1xx.dll', 'c2.dll')}
    files = glob.glob(gen + '/*.cpp') + extra
    tree = {os.path.normpath(f): hashlib.sha1(open(f, 'rb').read()).hexdigest() for f in files}
    farm.connect(cfg, {k: v for k, v in env.items() if k.upper() in ('INCLUDE', 'LIB')}, md5, tree)
def check(h, o):
    """spot check of a helper object (o.remote) against the one compiled here"""
    a = open(o, 'rb').read() if os.path.exists(o) else None; b = open(o + '.remote', 'rb').read() if os.path.exists(o + '.remote') else None
    farm.STATS['checked'] = farm.STATS.get('checked', 0) + 1
    if a is None or b is None or mask_obj(a) != mask_obj(b):
        farm.FATAL.append('%s: %s differs from main (sizes %s/%s)' % (h.name, os.path.basename(o), len(a or b''), len(b or b''))); farm.HELPERS.clear()
    else: os.remove(o + '.remote')


def lib():
    objs = ['game_core/obj/' + os.path.basename(f)[:-4] + '.obj' for f in sorted(glob.glob(W + 'game_core/gen/*.cpp'))]
    open(W + 'lib.rsp', 'w').write('\n'.join('"%s"' % o for o in objs))
    r = subprocess.run([tool('lib.exe'), '/nologo', '/OUT:game_core/game_core.lib', '@lib.rsp'], cwd=W, env=env, capture_output=True, creationflags=IDLE)
    print('lib', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-400:]); r.returncode and sys.exit(1)


def compare():
    ref = REF_K2 if SRC.endswith('k2gen') else REF
    if not os.path.exists(ref): print('no reference', ref); return
    a, b = members(LIB), members(ref)
    same = [k for k in b if k in a and mask_obj(a[k]) == mask_obj(b[k])]
    differ = sorted(k for k in b if k in a and k not in same)
    lines = ['game_core.lib from this repository (%s) vs %s (%s): %d members, %d identical after masking time stamp / object path / .chks64'
             % (SRC[len(REPO) + 1:], 'the K2 lib of B10.16' if ref == REF_K2 else 'd16f2960', ref, len(b), len(same)), 'differ: ' + ' '.join(differ), 'only ours: ' + ' '.join(sorted(set(a) - set(b))), 'only reference: ' + ' '.join(sorted(set(b) - set(a)))]
    open(REPO + '/out/core_c_compare.txt', 'w').write('\n'.join(lines) + '\n'); print('\n'.join(lines))


if __name__ == '__main__':
    for s in STEPS: {'gen': gen, 'k2': k2, 'diff': diff, 'compile': compile_, 'lib': lib, 'compare': compare}[s]()
