# patch_exitstop.py SRC_DIR (after patch_crtio.py: ora_fs39 -> ora_fs40), zerocase1219 19.12: two judge artifacts that showed once the zero-case Lua rows ran real cases
# (lua_error / luaL_error / luaL_argerror / the library functions on a bad argument: luaD_throw A69330 with no errorJmp -> panic -> exit(1) BFBDBB).
# (1) 'memory at the stop global E0828C: before 5, exe 0, C++ 5; the exe writes it last in block 4072E5' in 13 rows: the exe's exit() runs the CRT's doexit, i.e. every atexit
#     destructor of the image (4072D0 = the std::string destructor of a global), before ExitProcess stops the run; the C++ side ends the program without them. What the CRT
#     tears down after exit() was called is not a result of the row: exit() itself (BFBDBB) is now the stop on both sides ('exe ends the program', note 'exit').
# (2) 'memory global E16834: before 0, exe 00A68BAB, C++ 0; the exe writes it last in block C16879' in 6 rows: C16870/C16879 = the CRT's _NLG_Notify, the debugger hook of
#     every non-local goto (longjmp, C++ unwinding), writes __NLG_Destination E16830..E1683F {+4 eax, +8 return address, +C ebp}. A debugger reads it, the game never does;
#     our C++ unwinds with the host's own runtime. Those 16 bytes are not compared any more.
# ORA_EXITSTOP=0 gives the o4fs39 behaviour back (the plant: the 13 + 6 rows diff again).
import sys
d = sys.argv[1]
p = d + '/rt.cpp'; t = open(p).read()
a1 = 'crt_io(); open_lua(); if (!getenv("ORA_KEEPFREED"))'
assert t.count(a1) == 1, 'rt.cpp: crt_io anchor (patch_crtio.py first)'
t = t.replace(a1, 'if (!getenv("ORA_EXITSTOP") || atoi(getenv("ORA_EXITSTOP")) != 0) put_fn(0xBFBDBB, [](Cpu&) { g_note = "exit"; stop(EXITED); });   /* zerocase1219 patch_exitstop.py: exit() is the end, atexit work is not the row\'s */ ' + a1)
open(p, 'w').write(t)
p = d + '/cmp.cpp'; t = open(p).read()
a2 = 'if (unset(x, y) || freed(x, y) || script_scratch(q, a + k) || g_skip.count(q)) continue;'
assert t.count(a2) == 1, 'cmp.cpp: first_diff skip anchor'
t = t.replace(a2, 'if (unset(x, y) || freed(x, y) || script_scratch(q, a + k) || g_skip.count(q)) continue; if (q >= 0xE16830 && q < 0xE16840 && (!getenv("ORA_EXITSTOP") || atoi(getenv("ORA_EXITSTOP")) != 0)) continue;   /* zerocase1219: __NLG_Destination (debugger hook of _NLG_Notify) */')
open(p, 'w').write(t); print('patched exitstop', d)
