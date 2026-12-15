# core_d16f.py : rebuild game_core.lib d16f2960.. (the one B10.11 linked) from its inputs, in out/core_d16f, and compare.
#
# Origin (found 16/12 by G2): NOT a full lifter run. The autotrain coordinator's B10.1 fix for crash class 42 (docs/handoff/CRASH_LESSONS.md,
# MOD\docs\handoff): 15.12 14:25:44 it copied guest64's lifter/eh/patches/runtime + game_core/gen/{g_table,g_900}.cpp + obj/bsp_guest.exe into
# autotrain_x\core (untracked), added 77 table targets to lifter/extra_vas.txt (75 lifted, 2 refused: autotrain\obj\not_targets.txt), ran
# lifter/gen_more.py (g_900.cpp only), then core\cc.py: cl g_900.cpp -O1 -GS- -EHsc -std:c++20 -Iruntime -w (guest64 proto\env64.txt) and
# `lib /out:game_core.lib game_core.lib game_core\obj\g_900.obj` on guest64's TRAIN3 library (33f5d83b..) -> 14:27:56 d16f2960..
# autotrain\obj\xbuild.py / xlink.py (the B10.x builds, not autotrain\night\xbuild.py) replace build.core() by a function that runs
# obj\check42.py and copies autotrain_x\core\game_core\game_core.lib over autotrain_x\game_core\game_core.lib. core_ok.txt was never updated.
#
# Inputs: guest64 commit f89076c8c (master 15.12 13:51; every lifter/eh/patches/runtime file in autotrain_x\core is byte-equal to it),
# vendor/core_d16f/extra_vas.txt (never committed anywhere), guest64 game_core\gen\g_table.cpp (generated 14.12, sha 3f4061e1..),
# out/prebuilt/bsp_guest.exe (0d5fa0cd..), out/prebuilt/game_core_guest64_train3_33f5.lib, MSVC from out/prebuilt/env64.txt.
# The lifter also reads MOD\migrate\*.tsv and MOD\native64\REMAINING_32BIT.md (absolute paths in uidis.py), read only.
#
#   python -B tools/build/core_d16f.py [REF_OBJ]   REF_OBJ = autotrain_x\core\game_core\obj\g_900.obj (read only) for the object compare
import hashlib, os, re, shutil, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
GUEST = os.environ.get('GUEST64', r'C:/BSP/Battlestation Pacifics/MOD/agents/sub/guest64')
COMMIT = 'f89076c8c'
# same length as C:\BSP\Battlestation Pacifics\MOD\agents\sub\autotrain_x\core (61): the object path inside g_900.obj keeps its length
W = (REPO + '/out/core_d16f_' + 'w' * 61)[:61] + '/'
WANT = {'g_900.cpp': '113463905502e2c5', 'g_table.cpp': '3f4061e195e13df9', 'extra_vas.txt': '3cb398f83ebaca0b',
        'train3': '33f5d83b13e9aa3b', 'd16f': 'd16f29603140024a', 'bsp_guest.exe': '0d5fa0cd00c40a48'}
LIB_TIME = b'1797316076'                                     # the archive header date lib.exe wrote at 15.12 14:27:56 +0800
IDLE = 0x40 | 0x08000000                                     # IDLE_PRIORITY_CLASS, CREATE_NO_WINDOW

sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
env = dict(l.rstrip('\n').split('=', 1) for l in open(REPO + '/out/prebuilt/env64.txt', errors='replace') if '=' in l)
PATH = env[next(x for x in env if x.upper() == 'PATH')].split(';')
tool = lambda n: next(p + '\\' + n for p in PATH if os.path.exists(p + '\\' + n))


def check(path, key):
    h = sha(path)
    if not h.startswith(WANT[key]): raise SystemExit('%s: sha %s, want %s..' % (path, h[:16], WANT[key]))


def run(cmd, **k):
    r = subprocess.run(cmd, cwd=W, capture_output=True, creationflags=IDLE, **k)
    if r.returncode: raise SystemExit('%s failed:\n%s' % (cmd[0], (r.stdout + r.stderr).decode('mbcs', 'replace')[-1500:]))
    return r.stdout.decode('mbcs', 'replace')


def members(lib):
    """COFF archive -> {member base name: bytes}"""
    d = open(lib, 'rb').read(); p = 8; longn = b''; out = {}
    while p < len(d):
        h = d[p:p + 60]; name = h[:16].decode().rstrip(); size = int(h[48:58]); body = d[p + 60:p + 60 + size]; p += 60 + size + (size & 1)
        if name == '//': longn = body; continue
        if name == '/': continue
        if name.startswith('/'): o = int(name[1:]); name = longn[o:longn.index(b'\0', o)].decode()
        out[name.replace('\\', '/').split('/')[-1]] = body
    return out


def mask_obj(b):
    b = bytearray(b); b[4:8] = b'\0' * 4                     # COFF TimeDateStamp
    for m in re.finditer(rb'[A-Za-z]:\\[ -~]*?\\game_core\\obj\\g_900\.obj\0', b): b[m.start():m.end() - 1] = b'#' * (m.end() - 1 - m.start())
    n = int.from_bytes(b[2:4], 'little')                     # .chks64 = one checksum per section; the .debug$S one follows the path
    for i in range(n):
        s = 20 + 40 * i
        if b[s:s + 8].rstrip(b'\0') == b'.chks64':
            size, ptr = int.from_bytes(b[s + 16:s + 20], 'little'), int.from_bytes(b[s + 20:s + 24], 'little'); b[ptr:ptr + size] = b'\0' * size
    return bytes(b)


def main():
    if os.path.exists(W): shutil.rmtree(W)
    os.makedirs(W + 'game_core/gen'); os.makedirs(W + 'game_core/obj'); os.makedirs(W + 'obj')
    a = subprocess.run(['git', '-C', GUEST, 'archive', COMMIT, 'lifter', 'eh', 'patches', 'runtime'], capture_output=True, check=True).stdout
    subprocess.run(['tar', '-x', '-C', W], input=a, check=True)
    shutil.copy(REPO + '/vendor/core_d16f/extra_vas.txt', W + 'lifter/extra_vas.txt'); check(W + 'lifter/extra_vas.txt', 'extra_vas.txt')
    shutil.copy(GUEST + '/game_core/gen/g_table.cpp', W + 'game_core/gen/'); check(W + 'game_core/gen/g_table.cpp', 'g_table.cpp')
    shutil.copy(REPO + '/out/prebuilt/bsp_guest.exe', W + 'obj/'); check(W + 'obj/bsp_guest.exe', 'bsp_guest.exe')
    print(run([sys.executable, '-B', 'lifter/gen_more.py']).strip().split('\n')[-1])
    check(W + 'game_core/gen/g_900.cpp', 'g_900.cpp'); print('g_900.cpp identical to autotrain_x\\core')
    run(env=env, cmd=[tool('cl.exe'), '/nologo', '/c', 'game_core/gen/g_900.cpp', '/Fogame_core/obj/g_900.obj', '-O1', '-GS-', '-EHsc', '-std:c++20', '-Iruntime', '-w'])
    base = REPO + '/out/prebuilt/game_core_guest64_train3_33f5.lib'; check(base, 'train3')
    ref = sys.argv[1] if len(sys.argv) > 1 else None
    for label, obj in (('own object', W + 'game_core/obj/g_900.obj'),) + ((('reference object', ref),) if ref else ()):
        shutil.copy(base, W + 'game_core/game_core.lib')
        if obj != W + 'game_core/obj/g_900.obj': shutil.copy2(obj, W + 'game_core/obj/g_900.obj')
        run(env=env, cmd=[tool('lib.exe'), '/nologo', '/out:game_core/game_core.lib', 'game_core/game_core.lib', 'game_core\\obj\\g_900.obj'])
        d = bytearray(open(W + 'game_core/game_core.lib', 'rb').read()); i = 8
        while i < len(d):                                    # lib.exe stamps the linker members and the long-name table with the time of day
            name, size = d[i:i + 16].decode().rstrip(), int(d[i + 48:i + 58])
            if name in ('/', '//'): d[i + 16:i + 26] = LIB_TIME
            i += 60 + size + (size & 1)
        h = hashlib.sha256(d).hexdigest(); M, R = members(W + 'game_core/game_core.lib'), members(REPO + '/out/prebuilt/game_core_treeX_d16f.lib')
        same = [k for k in R if k in M and M[k] == R[k]]; masked = [k for k in R if k in M and M[k] != R[k] and mask_obj(M[k]) == mask_obj(R[k])]
        print('%s: lib sha %s (%s), members %d/%d identical, %d equal after masking time/path/.chks64, %d differ' %
              (label, h[:16], 'IDENTICAL to d16f2960' if h.startswith(WANT['d16f']) else 'differs', len(same), len(R), len(masked), len(R) - len(same) - len(masked)))


if __name__ == '__main__':
    main()
