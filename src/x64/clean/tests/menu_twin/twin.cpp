// twin.cpp - the runner of tests/effects_twin, for the groups of this folder, and a call of our side alone
#include "../effects_twin/twin.cpp"
#include "world.h"
u32 twin::oursAlone(const Function& f, u32 ecx, std::initializer_list<u32> stack, const std::function<void(u32 eax)>& look, u32 edx) {
    const auto row = x32::rows().find(f.va);
    if (row == x32::rows().end() || static_cast<int>(stack.size()) != f.stack) { std::printf("%06X %s: no row in our modules or not %d stack words\n", f.va, f.name, f.stack); std::exit(3); }
    static State start; keep(start); ++g_cases; g_side = "our"; g_log.clear(); g_stop = false;
    x32::g_fs = kFs; m32(kFs) = 0xFFFFFFFFu;
    Cpu& c = x32::g_cpu; memset(static_cast<void*>(&c), 0, sizeof c); c.df = 1; c.cw = 0x7F; c.esp = kStack + kStackBytes - 0x1000; const u32 top = c.esp;
    u32 at = c.esp; m32(at) = kReturnTo; for (u32 w : stack) m32(at += 4) = w;
    c.ecx = ecx; c.edx = edx; c.eax = 0xA0A0A0A0;
    row->second->fn(c);
    if (g_stop) ++g_bad;
    if (c.esp != top + 4 + (f.pops == Pops::All ? 4 * f.stack : 0)) fault("%s: our side left esp %+d", f.name, s32(c.esp - top));
    const u32 eax = c.eax; look(eax); put(start); return eax;
}
void twin::expect(bool holds, const char* what) { if (!holds) fault("expected: %s", what); }
size_t twin::callsOut() { return g_log.size(); }
