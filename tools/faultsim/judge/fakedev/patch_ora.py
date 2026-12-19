"""patch_ora.py ORA_DIR: o4fs17 = o4fs16 + fake device (fakedev.cpp) + message-pump stubs (lane E 17.12). Idempotent."""
import sys
d = sys.argv[1]; p = d + '/rt.cpp'; s = open(p, encoding='latin1').read(); n0 = s
A = '    if (n == "RaiseException") stop(THROWN);\n'
if 'PeekMessageA' not in s:
    assert A in s; s = s.replace(A, '    if (n == "PeekMessageA" || n == "PeekMessageW") return ret(0, 5);   // 17.12 lane E2 -> shared judge: no message waiting, so a pump (BA5240 buildGrid: PeekMessage + xlive #5030) ends\n'
        '    if (n == "#5030") return ret(0, 1);   // xlive XLivePreTranslateMessage(msg): not taken\n'
        '    if (n == "#651") return ret(0, 4);    // xlive XNotifyGetNext(handle, filter, id, param): no notification waiting\n' + A)
B = 'void ext(Cpu& c, u32 t) {\n'
if 'fd_call' not in s:
    assert B in s; s = s.replace(B, B + '    { bool fd_call(Cpu&, u32); if (!(t >= T0 && t < T1) && t - STUB >= 16 * x32::g_stub.size() && fd_call(c, t)) return; }   // 17.12 fake Direct3D device (fakedev.cpp)\n')
C = 'int enter(Fn f, Cpu& c, int budget) { '
if 'fd_reset' not in s:
    assert C in s; s = s.replace(C, C + '{ void fd_reset(); fd_reset(); } ')
if s != n0: open(p, 'w', encoding='latin1').write(s); print('rt.cpp patched')
else: print('rt.cpp already patched')
