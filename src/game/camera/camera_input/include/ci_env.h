// ci_env.h - Env for the camera/input port (port_camera_input_1211, claude3, 11/12/2026). CHUA THU trong game.
// Every ported function is template<class E> over 32-bit exe ADDRESSES (u32), so the same source runs
//   (a) in bsp_ultra.dll (x86)  : GameEnv    - address = pointer, unported children called at their exe address;
//   (b) in the x64 harness      : HarnessEnv - flat regions shared with Python, children = logged callback;
//   (c) in native64             : HarnessEnv over a Legacy32 image, or the plain C++ kernels (namespace ci::k).
// Numbers: float SSE per x87 op (threshold rule of 11/12, not bit-exact). Build /fp:precise.
#pragma once
#include "../../argchk/bsp_argchk.h"
#if defined(_M_IX86)
#include "../../x32common/include/dcall.h"   // claude2 direct_calls_1312
#endif
#include "../../../shared/low32.h"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include "../../../entry_x64/common/motion_kernel.h"   // motk::R
#include "../../guns/include/guns_env.h"               // guns::pc_mode(): x87 precision of the caller, set at every entry (CAM_ENTRY)

namespace ci {
// What an x87 register holds after one operation: 24 bits on the game thread, 53 on the job threads. A value the exe keeps in a register between two
// operations must go through this, or the stored dword is off by one bit now and then ([camera64] mode=1 found it).
struct Reg { const bool bits24 = guns::pc_mode() == guns::PC24; double operator()(double v) const { return bits24 ? motk::R(v) : v; } };
using u8 = uint8_t; using u16 = uint16_t; using u32 = uint32_t; using i16 = int16_t; using i32 = int32_t;
inline float fb(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline u32 bf(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
struct Ret { u32 eax; float st0; };
enum : int { R_EAX = 0, R_ST0 = 1 };
struct V3 { float x, y, z; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - b.y * a.z, a.z * b.x - b.z * a.x, a.x * b.y - a.y * b.x}; }

struct Region { u32 base, size; u8* ptr; };
// cb(user, target, ecx, edx, args, n, kind, &st0) -> eax. Unported exe child / vtable slot.
typedef u32 (*HookFn)(void* user, u32 target, u32 ecx, u32 edx, const u32* args, int n, int kind, float* st0);
struct Ctx { Region reg[4]; int nreg; u32 localBase, localSize, localNext; HookFn hook; void* user; u32 fault, faultAddr; };

template <class D> struct EnvBase {
    D& d() { return *static_cast<D*>(this); }
    float rf(u32 a) { return fb(d().r32(a)); }
    void wf(u32 a, float v) { d().w32(a, bf(v)); }
    i32 ri(u32 a) { return i32(d().r32(a)); }
    V3 rv(u32 a) { return {rf(a), rf(a + 4), rf(a + 8)}; }
    void wv(u32 a, V3 v) { wf(a, v.x); wf(a + 4, v.y); wf(a + 8, v.z); }
    void rm(u32 a, float* m, int n = 16) { for (int i = 0; i < n; i++) m[i] = rf(a + 4 * i); }
    void wm(u32 a, const float* m, int n = 16) { for (int i = 0; i < n; i++) wf(a + 4 * i, m[i]); }
    u32 call(u32 target, u32 ecx, std::initializer_list<u32> args = {}) { return d().raw(target, ecx, 0, args.begin(), int(args.size()), R_EAX).eax; }
    float callf(u32 target, u32 ecx, std::initializer_list<u32> args = {}) { return d().raw(target, ecx, 0, args.begin(), int(args.size()), R_ST0).st0; }
    u32 slot(u32 obj, u32 off) { return d().r32(d().r32(obj) + off); }
    u32 v(u32 obj, u32 off, std::initializer_list<u32> args = {}) { return call(slot(obj, off), obj, args); }       // thiscall vcall -> eax
    bool vb(u32 obj, u32 off, std::initializer_list<u32> args = {}) { return u8(v(obj, off, args)) != 0; }           // -> al
    float vf(u32 obj, u32 off, std::initializer_list<u32> args = {}) { return callf(slot(obj, off), obj, args); }    // -> st0
};

struct HarnessEnv : EnvBase<HarnessEnv> {
    Ctx* c;
    explicit HarnessEnv(Ctx* p) { c = p; }
    u8* at(u32 a, u32 n) {
        for (int i = 0; i < c->nreg; ++i) { const Region& r = c->reg[i]; if (a >= r.base && uint64_t(a) + n <= uint64_t(r.base) + r.size) return r.ptr + (a - r.base); }
        if (!c->fault) { c->fault = 1; c->faultAddr = a; }
        return nullptr;
    }
    u8 r8(u32 a) { u8* p = at(a, 1); return p ? *p : 0; }
    u16 r16(u32 a) { u8* p = at(a, 2); u16 v = 0; if (p) std::memcpy(&v, p, 2); return v; }
    u32 r32(u32 a) { u8* p = at(a, 4); u32 v = 0; if (p) std::memcpy(&v, p, 4); return v; }
    void w8(u32 a, u8 v) { if (u8* p = at(a, 1)) *p = v; }
    void w16(u32 a, u16 v) { if (u8* p = at(a, 2)) std::memcpy(p, &v, 2); }
    void w32(u32 a, u32 v) { if (u8* p = at(a, 4)) std::memcpy(p, &v, 4); }
    u32 mark() { return c->localNext; }
    void release(u32 m) { c->localNext = m; }
    u32 local(u32 n) { u32 a = c->localNext; c->localNext += (n + 15u) & ~15u; if (c->localNext > c->localBase + c->localSize) { c->fault = 2; c->faultAddr = a; } return a; }
    Ret raw(u32 t, u32 ecx, u32 edx, const u32* a, int n, int kind) { Ret r{0, 0}; if (c->hook && !c->fault) r.eax = c->hook(c->user, t, ecx, edx, a, n, kind, &r.st0); return r; }
};

#if defined(_M_IX86)
// x86 call with ECX/EDX + stack args (args[0] = [esp] at the call); callee cleans or not, ESP restored from EDI.
__declspec(noinline) inline u32 __cdecl CallX86(u32 t, u32 rcx, u32 rdx, const u32* a, int n, int st0, float* out) {
    u32 r;
    int32_t argleft_ = 0;   // bytes of arguments left on the stack (bsp_argchk.h)
    __asm {
        mov edi, esp
        mov ecx, n
        mov eax, a
    next:
        test ecx, ecx
        jz go
        dec ecx
        push dword ptr [eax + ecx * 4]
        jmp next
    go:
        mov ecx, rcx
        mov edx, rdx
        mov eax, t
        call eax
        mov ecx, edi
        sub ecx, esp
        mov argleft_, ecx
        mov esp, edi
        mov r, eax
        cmp st0, 0
        je done
        mov ecx, out
        fstp dword ptr [ecx]
    done:
    }
    BSP_ARGCHK(t, rcx, n, argleft_);
    return r;
}
struct GameEnv : EnvBase<GameEnv> {
    u8 mem[512]; u32 used = 0;   // out-buffers passed to exe children (real addresses)
    u8 r8(u32 a) { return *reinterpret_cast<u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<u32*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<u32*>(a) = v; }
    u32 mark() { return used; }
    void release(u32 m) { used = m; }
    u32 local(u32 n) { u32 p = used; used += (n + 15u) & ~15u; return x32::low32(mem) + p; }   // biggest user: KeepAboveWater (0x150); GameEnv lives on the stack (below 4 GB), never static
    Ret raw(u32 t, u32 ecx, u32 edx, const u32* a, int n, int kind) {
        Ret r{0, 0};
#if DCALL_ENABLE   // claude2 direct_calls_1312 (dcall.h), [direct_calls] default 0
        if (dcall_on) {   // converted callee run directly; ST0: CallX86 stores fstp dword = (float) of the qword
            dcall::Res d_;
            if (dcall::Try(dcall::M_CAMERA_INPUT, t, ecx, edx, t, 0u, 0u, 0u, a, n, kind == R_ST0 ? dcall::RK_ST0 : dcall::RK_EAX, 0u, 0, d_)) {
                BSP_ARGCHK(t, ecx, n, (int32_t)(4 * n) - (int32_t)d_.pop);
                r.eax = d_.eax;
                if (kind == R_ST0) r.st0 = (float)d_.st0;
                return r;
            }
        }
#endif
        r.eax = CallX86(t, ecx, edx, a, n, kind, &r.st0);
        return r;
    }
};
#endif
}  // namespace ci
