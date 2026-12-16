# test_flret.py - functions that answer in the flags (x32lift.FLRET) must hand the caller the flags the exe gives.
# 0x125162A (our WPNCYCLE patch, "is the weapon-group filter on for this plane") is asked by Weapons_FireGroupLoop
# (7C0D90, islands.cpp) for every rack: ZF=1 = filter on (drop only racks of class [125500C]), ZF=0 = drop every rack.
# The old liveness let 'ret' kill all flags, so the last cmp and 'or eax,1' were dropped: with no group chosen the lifted
# function still said ZF=1, every rack was skipped, and no plane released a bomb or a torpedo (owner B10.42: Dauntless).
# The test lifts 125162A with this lifter, compiles it (x64, cl from out/env64.json) and compares eax + CF ZF SF OF PF
# with the exe bytes run in unicorn, for every way through the function.
# usage: python -B tools/lifter/test_flret.py          exit 0 = PASS
import json, os, shutil, struct, subprocess, sys, tempfile
import unicorn as uc, unicorn.x86_const as X
H = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(H))
sys.path.insert(0, H)
import uidis as U

FN, SEL, PLAYER, VTAB, CLS = 0x125162A, 0x125500C, 0x1255000, 0x1255004, 0x1255008
DATA, PLANE = 0x1250000, 0x1258000              # one block: patch data (125xxxx) and a plane (+538h = its class)
CASES = [   # selected class, plane is the player's, plane vtable / class (player's: 0xCF0000 / 0x2000)
    (0, True, 0xCF0000, 0x2000), (0, False, 0xCF0000, 0x2000), (0, False, 0xAB0000, 0x3000),
    (0x5000, True, 0xCF0000, 0x2000), (0x5000, False, 0xCF0000, 0x2000), (0x5000, False, 0xCF0000, 0x3000),
    (0x5000, False, 0xCF0000, 0x1000), (0x5000, False, 0xAB0000, 0x2000), (0x5000, False, 0xAB0000, 0x3000)]
FLAGS = (('cf', 0, 0), ('zf', 6, 1), ('sf', 7, 2), ('of', 11, 3), ('pf', 2, 4))   # name, EFLAGS bit, c.fl bit


def setup(case):
    sel, own, vt, cls = case
    words = {SEL: sel, PLAYER: PLANE if own else 0x1259000, VTAB: 0xCF0000, CLS: 0x2000, PLANE: vt, PLANE + 0x538: cls}
    return words, (0xFFFF_FFFF if not own else 0x1234)   # eax before: any value


def exe(case):
    words, eax = setup(case)
    m = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_32)
    m.mem_map(0x1250000, 0x10000); m.mem_map(0x100000, 0x10000)
    lo = FN & ~0xFFF; m.mem_write(lo, U.b[U.off(lo):U.off(lo) + 0x1000])
    for a, v in words.items(): m.mem_write(a, struct.pack('<I', v))
    esp = 0x10F000; m.mem_write(esp, struct.pack('<I', 0x100000))       # return to 100000 = stop
    for r, v in ((X.UC_X86_REG_ESP, esp), (X.UC_X86_REG_EBP, PLANE), (X.UC_X86_REG_EAX, eax), (X.UC_X86_REG_EFLAGS, 0x2)): m.reg_write(r, v)
    m.emu_start(FN, 0x100000, count=100)
    fl = m.reg_read(X.UC_X86_REG_EFLAGS)
    return m.reg_read(X.UC_X86_REG_EAX), {n: fl >> b & 1 for n, b, _ in FLAGS}


HARNESS = r'''
#include <windows.h>
#include <cstdio>
#include "t_decl.h"
using namespace x32;
int main() {
    if (!VirtualAlloc((void*)0x1250000, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) { printf("noalloc\n"); return 2; }
    unsigned w[64][2]; int n; unsigned eax;
    while (scanf("%d %x", &n, &eax) == 2) {
        for (int i = 0; i < n; ++i) { scanf("%x %x", &w[i][0], &w[i][1]); m32(w[i][0]) = w[i][1]; }
        Cpu c{}; c.eax = eax; c.ebp = 0x%PLANE%u; c.esp = 0x125F000u; m32(c.esp) = 0x100000u; c.fl = 0;
        f_%FN%(c);
        printf("%x %x\n", c.eax, (unsigned)c.fl);
        for (int i = 0; i < n; ++i) m32(w[i][0]) = 0;
    }
    return 0;
}
'''


def lifted(cases):
    d = tempfile.mkdtemp(prefix='flret_')
    open(d + '/list.txt', 'w').write('%X\n' % FN)
    r = subprocess.run([sys.executable, '-B', H + '/x32lift.py', d + '/list.txt', d, 't'], capture_output=True, text=True)
    if r.returncode: sys.exit('lift failed: ' + r.stdout + r.stderr)
    open(d + '/main.cpp', 'w').write(HARNESS.replace('%PLANE%', '%X' % PLANE).replace('%FN%', '%08X' % FN))
    env = json.load(open(REPO + '/out/env64.json')) if os.path.exists(REPO + '/out/env64.json') else json.load(open(r'C:/BSP/BSP_Source/out/env64.json'))
    env = dict(os.environ, **env)
    cl = subprocess.run([shutil.which('cl.exe', path=env.get('PATH') or env.get('Path')), '/nologo', '/O1', '/EHsc', '/std:c++20', '/w', '/I' + REPO + '/src/runtime', '/I' + d, 't_00.cpp', 'main.cpp', '/Fe:t.exe'],
                        cwd=d, env=env, capture_output=True, text=True)
    if cl.returncode: sys.exit('cl failed: ' + cl.stdout[-2000:])
    feed = ''
    for case in cases:
        words, eax = setup(case)
        feed += '%d %x\n' % (len(words), eax) + ''.join('%x %x\n' % kv for kv in words.items())
    out = subprocess.run([d + '/t.exe'], input=feed, capture_output=True, text=True).stdout.split('\n')
    res = []
    for line in out[:len(cases)]:
        a, f = (int(x, 16) for x in line.split())
        res.append((a, {n: f >> b & 1 for n, _, b in FLAGS}))
    return res


def main():
    got = lifted(CASES); bad = 0
    for case, (ga, gf) in zip(CASES, got):
        ea, ef = exe(case)
        ok = ga == ea and gf == ef
        bad += not ok
        print('%s sel=%X player=%d vt=%X cls=%X: exe eax=%X %s | lifted eax=%X %s' % ('ok ' if ok else 'BAD', *case, ea, ef, ga, gf))
    print('FLRET 0x%X: %d of %d cases equal -> %s' % (FN, len(CASES) - bad, len(CASES), 'PASS' if not bad else 'FAIL'))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
