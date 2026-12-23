// env64.h - the missing x64 twin of the modules' Game32Env: same interface, guest stack + table call instead of inline asm.
// CR = the module's CallRet {eax, st0, edx}. One of these replaces the 27 hand-made x86 Envs.
#pragma once
#include "x32lift.h"
namespace x32 { extern __declspec(thread) u32 g_fs; }
template <class CR> struct Env64 {
    using u8 = x32::u8; using u16 = x32::u16; using u32 = x32::u32; using u64 = x32::u64;
    x32::Cpu& c; u32 rin_[5] = {}; u32 esp_out = 0, csp = 0;
    explicit Env64(x32::Cpu& k) : c(k), rin_{k.eax, k.ebx, k.esi, k.edi, k.ebp} {}
    u8 r8(u32 a) { return x32::m8(a); }  u16 r16(u32 a) { return x32::m16(a); }  u32 r32(u32 a) { return x32::m32(a); }  u64 r64(u32 a) { return x32::m64(a); }
    float rf(u32 a) { return x32::mf(a); }  double rd64(u32 a) { return x32::md(a); }  double r64f(u32 a) { return x32::md(a); }
    void w8(u32 a, u8 v) { x32::m8(a) = v; }  void w16(u32 a, u16 v) { x32::m16(a) = v; }  void w32(u32 a, u32 v) { x32::m32(a) = v; }  void w64(u32 a, u64 v) { x32::m64(a) = v; }
    void wf(u32 a, float v) { x32::mf(a) = v; }  void w64f(u32 a, double v) { x32::md(a) = v; }
    // lifted bodies: stack = guest stack
    u8 sr8(u32 a) { return r8(a); } u16 sr16(u32 a) { return r16(a); } u32 sr32(u32 a) { return r32(a); } u64 sr64(u32 a) { return r64(a); } float srf(u32 a) { return rf(a); } double sr64f(u32 a) { return r64f(a); }
    void sw8(u32 a, u8 v) { w8(a, v); } void sw16(u32 a, u16 v) { w16(a, v); } void sw32(u32 a, u32 v) { w32(a, v); } void sw64(u32 a, u64 v) { w64(a, v); } void swf(u32 a, float v) { wf(a, v); } void sw64f(u32 a, double v) { w64f(a, v); }
    u32 rin(int k) { return rin_[k]; }  void tick() {}  void ret_esp(u32 v) { esp_out = v; }
    u32 fs_r32(u32 o) { return x32::m32(x32::g_fs + o); }  void fs_w32(u32 o, u32 v) { x32::m32(x32::g_fs + o) = v; }
    void retslot(u32 a, u32 ret) { csp = a; w32(a, ret); }
    void popchk(u32, u32) {}
    CR call_inplace(u32, u32 block, u32 r1, u32 r2, u32 target, u32 self, u32 dx) { retslot(block - 8, r1); call(0xB66FA0, block, nullptr, 1, 1, 0); retslot(block - 4, r2); return call(target, self, nullptr, 5, 1, dx); }
    double crt_fmod(double a, double b) { return fmod(a, b); }
    CR trap(u32 a) { x32::trap(c, a); return CR{}; }
    CR run(u32 target, u32 ecx, u32 edx, int kind) {
        c.ecx = ecx; c.edx = edx; x32::call(c, target); CR r{c.eax, 0.0, c.edx};
        if (kind == 2) { r.st0 = c.st[c.top & 7]; c.top = (c.top + 1) & 7; }
        return r;
    }
    // lifted caller: arguments already lie on the guest stack, return address written by retslot
    CR callx(u32 target, u32 ecx, const u32*, int, int kind, u32 edx, u32 eax, u32 ebx, u32 esi, u32 edi) { c.eax = eax; c.ebx = ebx; c.esi = esi; c.edi = edi; c.esp = csp; return run(target, ecx, edx, kind); }
    CR call(u32 target, u32 ecx, const u32* a, int n, int kind, u32 edx = 0) {
        if (csp) { c.esp = csp; return run(target, ecx, edx, kind); }
        const u32 old = c.esp; c.esp = (c.esp - 4 * n - 4); for (int i = 0; i < n; ++i) w32(c.esp + 4 + 4 * i, a[i]); w32(c.esp, 0xC0DE64u);   // hand-written caller: push here
        CR r = run(target, ecx, edx, kind); c.esp = old; return r;
    }
    u32 imp(u32 iat, const u32* a, int n) { return call(r32(iat), 0, a, n, 1).eax; }
    u32 local(u32 n) { c.esp -= (n + 15u) & ~15u; return c.esp; }  u32 local_mark() { return c.esp; }  void local_release(u32 m) { c.esp = m; }   // out-parameters must be guest addresses
    x32::s32 xinc(u32 a, u32 = 0) { return _InterlockedIncrement((volatile xlong32*)&x32::m32(a)); }  x32::s32 xdec(u32 a, u32 = 0) { return _InterlockedDecrement((volatile xlong32*)&x32::m32(a)); }
    double x87op(int, double, double) { x32::trap(c, 0x87); return 0; }  double x87crt(u32 t, double v) { c.top = (c.top - 1) & 7; c.st[c.top] = v; csp = 0; return call(t, 0, nullptr, 0, 2).st0; }
};
// table entry for an fxlift body: l_<va><PC, E>(e, ecx, edx, esp)
template <class CR, CR (*F24)(Env64<CR>&, x32::u32, x32::u32, x32::u32), CR (*F53)(Env64<CR>&, x32::u32, x32::u32, x32::u32), bool ST0 = false>
void lift_entry(x32::Cpu& c) {
    const x32::u32 bx = c.ebx, si = c.esi, di = c.edi, bp = c.ebp; Env64<CR> e(c);
    CR r = (((c.cw >> 8) & 3) ? F53 : F24)(e, c.ecx, c.edx, c.esp);
    c.eax = r.eax; c.edx = r.edx; c.esp = e.esp_out; c.ebx = bx; c.esi = si; c.edi = di; c.ebp = bp;
    if (ST0) { c.top = (c.top - 1) & 7; c.st[c.top] = r.st0; }
}
