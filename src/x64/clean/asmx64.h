// asmx64.h - x64 meaning of the inline asm blocks of the module Envs. port.py puts these names where the x86 source has __asm { ... }.
// Guest registers and guest stack come from the Cpu of the running thread (x32::cur()).
#pragma once
#include "../runtime/guest.h"
#include "call_check.h"
namespace x32 {
struct Regs { u32 eax = 0, ebx = 0, esi = 0, edi = 0, ebp = 0; };
// core_va(va): stands for the TRANSLATED function at va even while one of ours replaces it (the trampolines of the 32-bit hooks). No guest memory lies there.
inline u32 core_va(u32 va) { return 0xF0000000u | va; }
inline void call_any(Cpu& c, u32 target) { if (target >= 0xF0401000u && target < 0xF0CE3000u) core_fn(target & 0x0FFFFFFFu)(c); else call(c, target); }
// P4: a pointer in guest memory has 4 bytes. vtab(o)[i] = slot i of the object's function table
struct P4 { u32 v; operator u32() const { return v; } template <class T> operator T*() const { return (T*)(uintptr_t)v; } };
template <class T> struct Ptr4 { u32 v = 0; Ptr4() = default; Ptr4(T* p) : v((u32)(uintptr_t)p) {} operator T*() const { return (T*)(uintptr_t)v; } T* operator->() const { return *this; } };   // typed, also written
inline const P4* vtab(const void* o) { return (const P4*)(uintptr_t)*(const u32*)o; }
// push args (args[0] = [esp] at the call), set registers, call the guest address, put esp back. left = argument bytes the callee did not pop.
inline void asm_call(u32 target, u32 ecx, u32 edx, const Regs& r, const u32* args, int n, int kind, u32& eax_out, u32& edx_out, double& st0, s32& left, const double* st_in = nullptr) {
    if (call_check) [[unlikely]] call_check(target, ecx, n);
    Cpu& c = *cur(); const u32 sp = c.esp, bx = c.ebx, si = c.esi, di = c.edi, bp = c.ebp;
    const u32 a0 = sp - 4u * (u32)n; for (int i = 0; i < n; ++i) m32(a0 + 4u * (u32)i) = args[i];
    c.esp = a0 - 4u; m32(c.esp) = 0x0000C0DEu;
    c.eax = r.eax; c.ebx = r.ebx; c.esi = r.esi; c.edi = r.edi; c.ebp = r.ebp; c.ecx = ecx; c.edx = edx;
    if (st_in) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = *st_in; }
    call_any(c, target);
    left = (s32)(sp - c.esp); eax_out = c.eax; edx_out = c.edx;
    if (kind == 2) { st0 = c.st[c.top & 7]; c.top = (c.top + 1) & 7; }
    c.esp = sp; c.ebx = bx; c.esi = si; c.edi = di; c.ebp = bp;
}
// object built by a constructor straight in the argument area of the next call: room of nbytes, ctor(ecx = room, its own args), target(ecx, room)
inline void asm_call_inplace(u32 ctor, const u32* ca, int nc, u32 nbytes, u32 target, u32 tecx, int kind, u32& eax_out, u32& edx_out, double& st0, s32& left) {
    Cpu& c = *cur(); const u32 sp = c.esp, room = sp - nbytes; u32 e, d; double s; s32 l;
    c.esp = room; asm_call(ctor, room, 0, Regs{ctor}, ca, nc, 1, e, d, s, l);
    const u32 bx = c.ebx, si = c.esi, di = c.edi;
    c.esp = room - 4u; m32(c.esp) = 0x0000C0DEu; c.eax = target; c.ecx = tecx; c.edx = 0; call(c, target);
    left = (s32)(sp - c.esp); eax_out = c.eax; edx_out = c.edx;
    if (kind == 2) { st0 = c.st[c.top & 7]; c.top = (c.top + 1) & 7; }
    c.esp = sp; c.ebx = bx; c.esi = si; c.edi = di;
}
inline bool (*draw_many)(u32 entries, int count) = nullptr;             // d3d9/short_many.h: all entries of a batch at once; false = draw them one by one
inline unsigned short asm_cw() { return cur()->cw; }                   // fnstcw
inline void asm_setcw(unsigned short v) { cur()->cw = v; }             // fldcw
inline double asm_sin(double a) { x87_sin(&a); return a; }
inline double asm_cos(double a) { x87_cos(&a); return a; }
inline double asm_2xm1(double a) { x87_2xm1(&a); return a; }
inline double asm_patan(double y, double x) { x87_patan(&y, &x); return y; }
inline double asm_yl2x(double y, double x) { x87_yl2x(&y, &x); return y; }
inline double asm_rndint(double a) { switch ((cur()->cw >> 10) & 3) { case 0: return std::nearbyint(a); case 1: return std::floor(a); case 2: return std::ceil(a); default: return std::trunc(a); } }
inline double asm_scale(double a, double b) { return std::ldexp(a, (int)std::trunc(b)); }
inline double asm_crt(u32 target, double v) { u32 e, d; double r = 0; s32 l; asm_call(target, 0, 0, Regs{target}, nullptr, 0, 2, e, d, r, l, &v); return r; }
}
namespace x32 {
// room of nbytes in the argument area; ctor(ecx = cecx, pointer to the room) fills it; target(ecx = tecx) takes it as its by-value argument. Returns eax of target
inline u32 asm_call_object(u32 ctor, u32 cecx, u32 nbytes, u32 target, u32 tecx) {
    Cpu& c = *cur(); const u32 sp = c.esp, room = sp - nbytes, bx = c.ebx, si = c.esi, di = c.edi;
    c.esp = room; u32 e, d; double s; s32 l; asm_call(ctor, cecx, 0, Regs{ctor}, &room, 1, 1, e, d, s, l);
    c.esp = room - 4u; m32(c.esp) = 0x0000C0DEu; c.eax = target; c.ecx = tecx; call(c, target); const u32 r = c.eax;
    c.esp = sp; c.ebx = bx; c.esi = si; c.edi = di; return r;
}
// the same behind two plain words: ctor(ecx = room, source) makes the object, it gets its class table, target(ecx = tecx, first, second, object) ends it
inline void asm_call_object_behind(u32 ctor, u32 source, u32 nbytes, u32 table, u32 first, u32 second, u32 target, u32 tecx) {
    Cpu& c = *cur(); const u32 sp = c.esp, room = sp - nbytes, bx = c.ebx, si = c.esi, di = c.edi, bp = c.ebp;
    c.esp = room; u32 e, d; double s; s32 l; asm_call(ctor, room, 0, Regs{ctor}, &source, 1, 1, e, d, s, l);
    m32(room) = table; m32(room - 4u) = second; m32(room - 8u) = first;
    c.esp = room - 12u; m32(c.esp) = 0x0000C0DEu; c.eax = target; c.ecx = tecx; call(c, target);
    c.esp = sp; c.ebx = bx; c.esi = si; c.edi = di; c.ebp = bp;
}
// plain call for the short helper blocks: eax only
inline u32 asm_calli(u32 target, u32 ecx, u32 edx, const u32* args, int n) { u32 e, d; double s; s32 l; asm_call(target, ecx, edx, Regs{target}, args, n, 1, e, d, s, l); return e; }
// call with x87 operands already loaded (a pushed first, then b); kind 1 = eax, 2 = st0
inline double asm_call_x87(u32 target, double a, double b, u32* eax = nullptr) {
    Cpu& c = *cur(); c.top = (c.top - 1) & 7; c.st[c.top & 7] = a; u32 e, d; double s = 0; s32 l; asm_call(target, 0, 0, Regs{target}, nullptr, 0, eax ? 1 : 2, e, d, s, l, &b); if (eax) *eax = e; return s;
}
}
