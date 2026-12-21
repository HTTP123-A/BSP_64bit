# patch_twincall.py SRC_DIR (after patch_twin.py: o4fs45), W1 20.12: a twin row that calls a function of the exe by its address.
# In the game such a callee that touches a moved word is a row of ours, too, and works on the owner. In the judge the callee is the EXE'S code: it reads and writes the shell. The shell still held
# the words from before the run (what our row had put into the owner was not there), and the export behind the row wrote the owner's old words over what the callee had written: 006FDC90, 006FE0D0,
# 0084C5B0, 006E5900, 00803480 (the base step 72D130 and holdTrigger 72D2C0 count +420 and +478) and 007CFD20 (the run ends inside a callee) were false diffs.
# So at every call that leaves our code: the owners' words go into the shells, the exe's code runs, the owners take the words of their shells again (own/native64/marshal.h meetCallees, a type
# says itself that it wants this). Nothing is left out of the compare: the bytes of the shell are compared at the end as before.
import sys
d = sys.argv[1]
p = d + '/rt.cpp'; t = open(p).read()
def rep(a, b, what):
    global t
    assert t.count(a) == 1, p + ': anchor for ' + what
    t = t.replace(a, b)
rep('void dispatch(Cpu& c, u32 va) { if (Fn f = find(va))', '''extern "C" { void fs_twin_leave() __attribute__((weak)); void fs_twin_return() __attribute__((weak)); }
int g_twin_crosses = 0;   /* patch_twincall: 1 = our code of a twin row is running; a call that leaves it is the outermost one */
static void dispatch_(Cpu& c, u32 va);
void dispatch(Cpu& c, u32 va) {
    if (!g_twin_crosses || !fs_twin_leave) { dispatch_(c, va); return; }
    struct Outside { Outside() { g_twin_crosses = 0; } ~Outside() { g_twin_crosses = 1; } } outside;
    fs_twin_leave(); dispatch_(c, va); fs_twin_return(); }
static void dispatch_(Cpu& c, u32 va) { if (Fn f = find(va))''', 'dispatch')
open(p, 'w').write(t)
p = d + '/cmp.cpp'; t = open(p).read()
rep('#include "int.h"\n', '#include "int.h"\nnamespace x32 { extern int g_twin_crosses; }   /* patch_twincall, rt.cpp */\n', 'declaration')
rep('g_twin_body(c); if (g_twin->mode & 2) g_twin->export_shell(self); }', 'x32::g_twin_crosses = 1; g_twin_body(c); x32::g_twin_crosses = 0; if (g_twin->mode & 2) g_twin->export_shell(self); }', 'the body of a twin row')
rep('g_depth = 0; x32::g_hook = g_mode == CALLS || g_note_calls; g_left = budget;', 'g_depth = 0; x32::g_twin_crosses = 0; x32::g_hook = g_mode == CALLS || g_note_calls; g_left = budget;', 'run')
open(p, 'w').write(t); print('patched twincall', d)
