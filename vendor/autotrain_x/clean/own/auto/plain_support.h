// plain_support.h - for the functions in their plain form (autocpp/plain.py): registers and stack words are variables, the stack is the game's own.
// Arithmetic of the floating point unit goes through x32::xadd and so on, which round like the unit does under its control word.
#pragma once
#include "auto_support.h"
#include <cmath>
#include <limits>
#include <utility>

namespace game::plain {
template <class T> T& memory(u32 address) { return *pointer<T>(address); }
inline void setLow(u32& reg, u32 value) { reg = (reg & 0xFFFFFF00u) | (value & 0xFFu); }
inline void setHigh(u32& reg, u32 value) { reg = (reg & 0xFFFF00FFu) | (value & 0xFFu) << 8; }
inline void setWord(u32& reg, u32 value) { reg = (reg & 0xFFFF0000u) | (value & 0xFFFFu); }
inline u32 high(u32 reg) { return reg >> 8 & 0xFFu; }
inline bool even(u32 value) { return x32::par8(value & 0xFFu) != 0; }        // the parity flag: an even number of bits in the low byte
inline u32 push(Cpu& c, u32 value) { c.esp -= 4; return memory<u32>(c.esp) = value; }
inline u32 pop(Cpu& c) { const u32 value = memory<u32>(c.esp); c.esp += 4; return value; }
inline void enter(Cpu& c, u32 stack, u32 function, u32 back) {               // the arguments stand at `stack`; back = the address the game's own code returns to
    c.esp = stack - 4;
    memory<u32>(c.esp) = back;
    x32::call(c, function);
}
inline void enterPatch(Cpu& c, u32 stack, void (*patch)(Cpu&), u32 back) { c.esp = stack - 4; memory<u32>(c.esp) = back; patch(c); }
inline void leaveTo(Cpu& c, u32 stack, u32 function) { c.esp = stack; x32::call(c, function); }        // the other function returns to our caller

struct Fpu {                                                                 // the registers of the floating point unit, [0] is the top
    Cpu& c;
    double& operator[](u32 i) const { return c.st[(c.top + i) & 7]; }
    void push(double v) const { c.top = (c.top - 1) & 7; c.st[c.top] = v; }
    double pop() const { const double v = c.st[c.top & 7]; c.top = (c.top + 1) & 7; return v; }
    void drop() const { c.top = (c.top + 1) & 7; }
    double add(double a, double b) const { return x32::xadd(c.cw, a, b); }
    double sub(double a, double b) const { return x32::xsub(c.cw, a, b); }
    double mul(double a, double b) const { return x32::xmul(c.cw, a, b); }
    double div(double a, double b) const { return x32::xdiv(c.cw, a, b); }
    double root(double a) const { return x32::xsqrt(c.cw, a); }
    u32 whole(double v) const { return x32::fi32(x32::rnd(v, c.cw)); }       // to an integer, rounded as the control word says
    u64 whole64(double v) const { return static_cast<u64>(x32::rnd(v, c.cw)); }
    void compare(double a, double b) const { c.sw = a != a || b != b ? 0x4500 : a < b ? 0x100 : a == b ? 0x4000 : 0; }
    u32 status() const { return static_cast<u16>(c.sw | c.top << 11); }
};
inline u32 truncated(double v) { return x32::cvtt(v); }
// the game's atan2 answers two infinite numbers with "not a number"
inline double arcTangent(double y, double x) { return std::isinf(y) && std::isinf(x) ? -std::numeric_limits<double>::quiet_NaN() : std::atan2(y, x); }
inline bool sameOrUnordered(double a, double b) { return !(a < b || a > b); }
}  // namespace game::plain
