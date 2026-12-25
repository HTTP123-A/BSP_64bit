// ours.h - for a state in which the exe itself faults: our row alone. It must come back with the stack, the registers and the exception list as every function
// of the game does, and only with the calls the test expects. Include after ../effects_twin/twin.cpp.
#pragma once
namespace {
u32 ours(const Function& f, u32 ecx, u32 edx, std::initializer_list<u32> stack) {          // -> eax; what was called is in g_log
    const auto row = x32::rows().find(f.va);
    if (row == x32::rows().end()) { std::printf("%06X %s: no row in our modules\n", f.va, f.name); std::exit(3); }
    ++g_cases; g_side = "our"; g_log.clear(); memset(&m8(kStack), 0xCC, kStackBytes); x32::g_fs = kFs; m32(kFs) = 0xFFFFFFFFu;
    Cpu& c = x32::g_cpu; memset(static_cast<void*>(&c), 0, sizeof c); c.df = 1; c.cw = 0x007F; c.esp = kStack + kStackBytes - 0x1000;
    u32 at = c.esp; m32(at) = kReturnTo; for (u32 w : stack) m32(at += 4) = w;
    c.ecx = ecx; c.edx = edx; c.ebx = 0xB0B0B0B0; c.ebp = 0xB1B1B1B1; c.esi = 0xB2B2B2B2; c.edi = 0xB3B3B3B3;
    const u32 esp = c.esp + 4 + (f.pops == Pops::All ? 4 * f.stack : 0);
    row->second->fn(c);
    if (c.esp != esp) fault("%s: esp %+d", f.name, s32(c.esp - esp));
    if (c.ebx != 0xB0B0B0B0 || c.ebp != 0xB1B1B1B1 || c.esi != 0xB2B2B2B2 || c.edi != 0xB3B3B3B3) fault("%s: ebx/ebp/esi/edi lost", f.name);
    if (m32(kFs) != 0xFFFFFFFFu) fault("%s: the exception list is not as before", f.name);
    if (c.top != 0) fault("%s: x87 top %u", f.name, c.top);
    return c.eax;
}
int called(const char* who) { int n = 0; for (const Seen& s : g_log) n += s.who == who; return n; }
void quiet(Cpu&, Answer&) { g_log.pop_back(); }                                // a call that need not be the same on both sides
}
namespace ultra { int IniInt(const char*, const char*, int v) { return v; } float IniFloat(const char*, const char*, float v) { return v; } void Log(const char*, ...) {} }
