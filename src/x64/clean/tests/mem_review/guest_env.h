// guest_env.h - the environment class E of the ported modules (src/game/**/*_port*.h: template <class E> void f(E& e, ...)) for these tests: plain
// guest memory, every local block of a function in its own poisoned surroundings (the frame of the exe has no gaps: a write past one is seen here).
#pragma once
#include "guest_test.h"
#include "../../asmx64.h"
template <class CallRet> struct GuestEnv {
    u8 r8(u32 a) { return *x32::gp<u8>(a); }
    u16 r16(u32 a) { return *x32::gp<u16>(a); }
    u32 r32(u32 a) { return *x32::gp<u32>(a); }
    float rf(u32 a) { return *x32::gp<float>(a); }
    void w8(u32 a, u8 v) { *x32::gp<u8>(a) = v; }
    void w16(u32 a, u16 v) { *x32::gp<u16>(a) = v; }
    void w32(u32 a, u32 v) { *x32::gp<u32>(a) = v; }
    void wf(u32 a, float v) { *x32::gp<float>(a) = v; }
    s32 xdec(u32 a, u32 = 0) { return s32(--*x32::gp<u32>(a)); }
    u32 local_mark() { return 0; }
    void local_release(u32) {}
    u32 local(u32 n) { return guest_test::block(n); }
    CallRet call(u32 target, u32 ecx, const u32* args, int n, int, u32 edx = 0, u32 = 0) {
        Cpu& c = *x32::cur(); const u32 esp = c.esp; const int top = c.top;
        c.esp -= 4 + 4 * u32(n); for (int i = 0; i < n; ++i) x32::m32(c.esp + 4 + 4 * i) = args[i];
        c.ecx = ecx; c.edx = edx; x32::call(c, target); c.esp = esp;
        CallRet r{}; r.eax = c.eax; if (c.top != top) { r.st0 = c.st[c.top & 7]; c.top = top; } return r;
    }
    void call_object(u32 ctor, u32 source, u32 bytes, u32 table, u32 first, u32 second, u32 target, u32 ecx) {   // by value and never moved: as in the product
        x32::asm_call_object_behind(ctor, source, bytes, table, first, second, target, ecx);
    }
    CallRet call_inplace(u32 ctor, const u32* ca, int nc, u32 bytes, u32 target, u32 ecx, int kind) {   // an argument by value, made by ctor
        const u32 made = local(bytes); call(ctor, made, ca, nc, 0); u32 a[16] = {}; const int n = int(bytes / 4); for (int i = 0; i < n && i < 16; ++i) a[i] = r32(made + 4 * u32(i)); return call(target, ecx, a, n, kind);
    }
};
