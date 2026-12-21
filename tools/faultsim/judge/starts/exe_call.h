// exe_call.h (zerocase1219 19.12): a start state built by the EXE'S OWN code. exe_call(va, ecx, edx, {stack args}) runs the exe function va (lifted core, real callees) on a
// stack of its own, low in the judge's guest stack (the case frame sits at the top), before the case is snapshotted: what it writes and the blocks it takes are the case's
// start, shared by the exe run and the C++ run. Used for constructors (an object of the row's class as the exe makes it) and singleton getters (getInstance builds the
// manager the way the game does). Returns eax; *ok = false when the call did not return normally (fault, timeout, throw): the caller then keeps the made-up start.
#pragma once
#include "setup.h"
namespace x32 { Fn find(u32 va); }
namespace ori { int enter(Fn f, Cpu& c, int budget); }
namespace ori {
inline u32 exe_call(u32 va, u32 ecx, u32 edx, std::initializer_list<u32> a, bool* ok = nullptr, int budget = 1 << 24) {
    Cpu c; std::memset((void*)&c, 0, sizeof c); c.df = 1; c.cw = 0x7F; c.ecx = ecx; c.edx = edx;
    c.esp = STACK + 0x60000; u32 k = c.esp; touch(STACK + 0x40000, 0x21000); *(u32*)(uintptr_t)k = STOP;
    for (u32 v : a) { k += 4; *(u32*)(uintptr_t)k = v; }
    const u32 entry = g_entry; const int s = enter(x32::find(va), c, budget); g_entry = entry; if (ok) *ok = s == OK;   // arg() means the row's arguments again (20.12: after a call it wrote into the stack of the call)
    static const bool dbg = std::getenv("ORA_ZDEBUG") != nullptr; if (dbg) std::fprintf(stderr, "exe_call %X: status %d address %X eax %X note %s\n", va, s, g_fault, c.eax, g_note.c_str());
    return c.eax;
}
// a fresh zeroed block of the guest heap, as operator new (BF681B) would hand to a constructor
inline u32 exe_new(u32 bytes) { bool ok = false; const u32 p = exe_call(0xBF681B, 0, 0, {bytes}, &ok); if (ok && p) { touch(p, bytes); std::memset((void*)(uintptr_t)p, 0, bytes); return p; } return empty(bytes); }
}
