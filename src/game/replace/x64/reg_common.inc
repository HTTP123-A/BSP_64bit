// what the hand-made entries below share. thiscall / fastcall bodies in C++; every register but the result stays as it was (the 32-bit hooks did the same)
#include "../guestfn.h"
namespace x64 {
struct Keep {                                                             // ecx, edx as at entry, pops n argument bytes
    x32::Cpu& c; x32::u32 sp, cx, dx, n;
    Keep(x32::Cpu& c_, x32::u32 n_) : c(c_), sp(c_.esp), cx(c_.ecx), dx(c_.edx), n(n_) {}
    ~Keep() { c.ecx = cx; c.edx = dx; c.esp = sp + 4 + n; }
};
inline void push_st0(x32::Cpu& c, double v) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = v; }
inline int pc53(const x32::Cpu& c) { return (c.cw & 0x300) != 0; }        // 0 = 24 bits, 1 = 53 (the two the game uses)
// guest address that runs the translated original, for code that calls its "trampoline"
inline x32::u32 original(x32::u32 va) { return x32::host_fn("original", x32::core_fn(va)); }
}
