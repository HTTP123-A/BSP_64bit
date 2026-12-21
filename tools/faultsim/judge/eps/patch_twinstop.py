# patch_twinstop.py SRC_DIR (after patch_twinshared.py: o4fs46), 20.12: a twin whose shell has to go back also when the C++ run was ended in the middle.
# stop() leaves the run by longjmp, so twin_body_ never came to its export: a case where the exe throws or ends the program ("memory at the stop") then compared our native words
# with the exe's. Seen on the Lua heap (own/script/lua_handles_twin.cpp): 007F3B10, 004426C0 ... "before 0F800000, exe 0F800000, C++ 00000001; the exe leaves it alone".
# A row says so itself: FsTwinRow.mode & 8 (own/native64/marshal.h kTwinStopped). All other twins are judged as before.
import sys
p = sys.argv[1] + '/cmp.cpp'; t = open(p).read()
def rep(a, b, what):
    global t
    assert t.count(a) == 1, 'cmp.cpp: anchor for ' + what
    t = t.replace(a, b)
rep('extern std::vector<u32> g_pool; static int run(Fn f, Cpu& c, int budget) {', 'static void twin_stopped_(Fn f); extern std::vector<u32> g_pool; static int run(Fn f, Cpu& c, int budget) {', 'run')
rep('const int s = enter(f, c, g_slow ? 0 : budget); x32::g_hook = 0;', 'const int s = enter(f, c, g_slow ? 0 : budget); x32::g_hook = 0; if (s != OK) twin_stopped_(f);', 'the end of a run')
rep('static bool twin_masked_(u32 w) {', 'static void twin_stopped_(Fn f) { if (g_twin && f == twin_body_ && (g_twin->mode & 8)) g_twin->export_shell(g_twin_self); }\nstatic bool twin_masked_(u32 w) {', 'twin_stopped_')
# The import itself uses the stack that enter() had just filled: a byte that our row never writes then showed old words of the import (0088F3C0 ClearFailure). The part below is filled again.
rep('static void twin_body_(Cpu& c) {', 'extern "C" void fs_low_again();\nstatic void twin_body_(Cpu& c) {', 'fs_low_again')
rep('    g_twin_body(c); if (g_twin->mode & 2)', '    fs_low_again(); g_twin_body(c); if (g_twin->mode & 2)', 'the stack after the import')
# A case where only the exe ends the program says nothing about a row and is dropped. For a twin row the first one is named, as the bridge itself could be the reason.
rep('if (s == EXITED && s2 != EXITED) { --stops;', 'if (s == EXITED && s2 != EXITED) { if (g_twin && !g_twin_exits++) g_twin_exit = fmt("case %u, C++ ", k) + how(take(b, s2), true); --stops;', 'only the exe ends')
rep('g_twin_invalid = g_twin_ran = g_twin_masked = 0;', 'g_twin_exits = 0; g_twin_exit.clear(); g_twin_invalid = g_twin_ran = g_twin_masked = 0;', 'start of a row')
rep('static std::string g_twin_first;', 'static std::string g_twin_first, g_twin_exit; static u32 g_twin_exits = 0;', 'its words')
rep('if (g_twin_invalid) v.detail += fmt(', 'if (g_twin_exits) v.detail += fmt(" |only the exe ends %u: ", g_twin_exits) + g_twin_exit; if (g_twin_invalid) v.detail += fmt(', 'its report')
open(p, 'w').write(t)
p = sys.argv[1] + '/rt.cpp'; t = open(p).read(); assert 'memset(P(LOW + LOWN - 0x8000), fs_low_fill >= 0 ? fs_low_fill : empty_, 0x8000);' in t, 'rt.cpp: enter() fills another part'
a = 'int enter(Fn f, Cpu& c, int budget) {'; assert t.count(a) == 1, 'rt.cpp: anchor for enter'
t = t.replace(a, '''extern "C" __attribute__((noinline)) void fs_low_again() {   /* patch_twinstop: what enter() fills, as far as it lies below this frame; no call in here */
    static const int empty_ = getenv("ORA_FILL0") ? 0 : 0xEE; const unsigned char fill = (unsigned char)(fs_low_fill >= 0 ? fs_low_fill : empty_);
    volatile unsigned char* p = (volatile unsigned char*)P(LOW + LOWN - 0x8000); volatile unsigned char* const end = (volatile unsigned char*)__builtin_frame_address(0) - 256;
    if (end < p + 0x8000) for (; p < end; ++p) *p = fill; }
''' + a)
open(p, 'w').write(t); print('patched twinstop', sys.argv[1])
