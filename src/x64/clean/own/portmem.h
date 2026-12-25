// portmem.h - memory + call adapter M for the AI ports written as template<class M> (modules/ai: planner, a3_tasks, a4_s2).
// Guest addresses are real; locals lie on the guest stack under the frame of the function (released when the adapter object ends).
#pragma once
#include "../pre_x64.h"
#include "exe/addresses.h"
namespace x32 {
struct PortMem {
    Cpu& c; const uint32_t esp0; const bool pc53;   // uint32_t, not u32: the member function u32() below would change its meaning (g++ 11 refuses)
    explicit PortMem(Cpu& k) : c(k), esp0(k.esp), pc53(((k.cw >> 8) & 3) >= 2) {}
    ~PortMem() { c.esp = esp0; }
    double r(double v) const { return pc53 ? v : (double)(float)v; }  double rnd(double v) const { return r(v); }
    static uint8_t u8(uint32_t a) { return m8(a); }  static uint16_t u16(uint32_t a) { return m16(a); }  static uint32_t u32(uint32_t a) { return m32(a); }
    static uint8_t r8(uint32_t a) { return m8(a); }  static uint32_t r32(uint32_t a) { return m32(a); }
    static float f32(uint32_t a) { return mf(a); }  static double f64(uint32_t a) { return md(a); }
    static void w8(uint32_t a, uint8_t v) { m8(a) = v; }  static void w32(uint32_t a, uint32_t v) { m32(a) = v; }  static void wf(uint32_t a, float v) { mf(a) = v; }
    uint32_t local(uint32_t n) { c.esp -= (n + 15) & ~15u; return c.esp; }
    uint32_t local64() { return local(64); }
    static bool halted() { return false; }
    uint32_t go(uint32_t fn, uint32_t ecx, uint32_t edx, std::initializer_list<uint32_t> a, int kind, double& st0) { uint32_t e, d; s32 l; asm_call(fn, ecx, edx, Regs{fn}, a.begin(), (int)a.size(), kind, e, d, st0, l); return e; }
    uint32_t callr(uint32_t fn, uint32_t ecx, uint32_t edx, std::initializer_list<uint32_t> a = {}) { double s; return go(fn, ecx, edx, a, 1, s); }
    uint32_t call(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a = {}) { return callr(fn, ecx, 0, a); }
    uint32_t tail(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a = {}) { return call(fn, ecx, a); }
    float callrf(uint32_t fn, uint32_t ecx, uint32_t edx, std::initializer_list<uint32_t> a = {}) { double s = 0; go(fn, ecx, edx, a, 2, s); return (float)s; }
    float callf(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a = {}) { return callrf(fn, ecx, 0, a); }
    uint32_t call(int, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) { return call(fn, ecx, a); }                         // a4_s2: first word = convention
    double call_st0(int, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) { double s = 0; go(fn, ecx, 0, a, 2, s); return s; }
    void invalid_parameter() { call(::game::exe::fn::crt::invalidParameter, 0); }
    static float fcosf(float x) { return (float)asm_cos(x); }  static float fsinf(float x) { return (float)asm_sin(x); }
};
// result kinds of the tables: 0 void, 1 al, 2 eax, 3 st0 (float bits)
inline void port_return(Cpu& c, u32 esp, u32 eax, int kind, u32 r, u32 pop) {
    c.esp = esp + 4 + pop;
    if (kind == 1) c.eax = (eax & 0xFFFFFF00u) | (r & 0xFF); else if (kind == 2) c.eax = r; else c.eax = eax;
    if (kind == 3) { float f; memcpy(&f, &r, 4); c.top = (c.top - 1) & 7; c.st[c.top & 7] = f; }
}
}
