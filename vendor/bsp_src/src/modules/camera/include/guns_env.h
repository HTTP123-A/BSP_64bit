// guns_env.h - khung chung cho ban C++ cua phao/thap phao/flak/AA lead (B5, 08/12).
//
// Moi ham port la template<class E> chay tren "Env" E:
//   doc/ghi bo nho theo DIA CHI 32-bit cua exe (u32), khong dung con tro C++ -> cung mot ma chay duoc
//   (a) trong bsp_ultra.dll x86 (Game32Env: dia chi = con tro that),
//   (b) trong harness x64 (HarnessEnv: vung nho phang do Python cap + callback ghi log loi goi),
//   (c) ve sau trong host 64-bit (Legacy32 image qua IPC).
// Ham con CHUA port (vcall, ham exe khac) di qua e.call(target, ecx, args, n, kind):
//   args theo THU TU BO NHO (args[0] = [esp] luc call = doi so dau tien), kind = RET_*.
// Ham con DA port thi goi thang ban C++ (vd wrap_angle_605070).
// Luat (MIGRATE_MAP muc 11): khong con tro qua bien, float 32-bit, phep x87 PC24 = phep float SSE
// tung buoc (store/reload) -> viet tung phep float rieng, khong gop, build /fp:precise, khong FMA.
#pragma once
#include "../../argchk/bsp_argchk.h"
#include <cstdint>
#include <cstring>
#include <cmath>
#include <initializer_list>

namespace guns {

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using i32 = int32_t;

enum : int { RET_VOID = 0, RET_EAX = 1, RET_ST0 = 2 };

struct CallRet {
    u32 eax;
    float st0;
    u32 edx = 0;
};

inline float fbits(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline u32 bitsf(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
inline float fabs_bits(float f) { return fbits(bitsf(f) & 0x7FFFFFFFu); }   // AND 7FFFFFFFh nhu exe

// ------------------------------------------------------------------ HarnessEnv (x64 / x86, test)
// Vung nho phang do nguoi goi cap. Truy cap ngoai vung -> fault (khong crash).
struct GunsRegion {
    u32 base;
    u32 size;
    u8* ptr;
};

// target: dia chi ham exe (hoac gia tri doc tu vtable); tra eax, ghi *st0 neu kind == RET_ST0.
typedef u32 (*guns_hook_fn)(void* user, u32 target, u32 ecx, const u32* args, int nargs, int kind,
                            float* st0);

struct GunsHarnessCtx {
    GunsRegion reg[6];
    int nreg;
    u32 local_base;      // vung "stack" cho bien cuc bo (message, out-param) - nam trong mot reg[]
    u32 local_size;
    u32 local_next;
    guns_hook_fn hook;
    void* user;
    u32 fault;           // != 0: co truy cap ngoai vung
    u32 fault_addr;
};

struct HarnessEnv {
    GunsHarnessCtx* c;

    u8* at(u32 a, u32 n) {
        for (int i = 0; i < c->nreg; ++i) {
            const GunsRegion& r = c->reg[i];
            if (a >= r.base && (uint64_t)a + n <= (uint64_t)r.base + r.size) return r.ptr + (a - r.base);
        }
        if (!c->fault) { c->fault = 1; c->fault_addr = a; }
        return nullptr;
    }
    u8 r8(u32 a) { u8* p = at(a, 1); return p ? *p : 0; }
    u16 r16(u32 a) { u8* p = at(a, 2); u16 v = 0; if (p) std::memcpy(&v, p, 2); return v; }
    u32 r32(u32 a) { u8* p = at(a, 4); u32 v = 0; if (p) std::memcpy(&v, p, 4); return v; }
    float rf(u32 a) { return fbits(r32(a)); }
    void w8(u32 a, u8 v) { u8* p = at(a, 1); if (p) *p = v; }
    void w16(u32 a, u16 v) { u8* p = at(a, 2); if (p) std::memcpy(p, &v, 2); }
    void w32(u32 a, u32 v) { u8* p = at(a, 4); if (p) std::memcpy(p, &v, 4); }
    void wf(u32 a, float v) { w32(a, bitsf(v)); }

    u32 local_mark() { return c->local_next; }
    void local_release(u32 m) { c->local_next = m; }
    u32 local(u32 n) {
        u32 a = c->local_next;
        c->local_next += (n + 15u) & ~15u;
        if (c->local_next > c->local_base + c->local_size) { c->fault = 2; c->fault_addr = a; }
        return a;
    }

    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0) {   // edx: harness hook has no slot yet (L 12/12)
        (void)edx;
        CallRet r{0, 0.0f};
        float st = 0.0f;
        r.eax = c->hook ? c->hook(c->user, target, ecx, args, n, kind, &st) : 0;
        r.st0 = st;
        return r;
    }
};

// ------------------------------------------------------------------ Game32Env (chi x86, trong DLL)
#if defined(_M_IX86)
struct Game32Env {
    u8 r8(u32 a) { return *reinterpret_cast<volatile u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<volatile u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<volatile u32*>(a); }
    float rf(u32 a) { return *reinterpret_cast<volatile float*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<volatile u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<volatile u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
    void wf(u32 a, float v) { *reinterpret_cast<volatile float*>(a) = v; }

    // bien cuc bo: bo dem trong Game32Env (khong tai nhap, 1 luong game)
    alignas(16) u8 buf[1024];
    u32 next = 0;
    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) { u32 a = (u32)(uintptr_t)(buf + next); next += (n + 15u) & ~15u; return a; }

    // goi thiscall/stdcall/cdecl: day args nguoc, dat ECX, khoi phuc ESP sau call (an toan ca 2 kieu don stack)
    // FIX HARPOON 10/12 (crash_harpoon_1012): giu XMM0-7 qua "call eax" (MSVC khong biet ham exe pha XMM, de gia tri
    // song qua loi goi; quet bsp_ultra 3B654136 thay o b15fx_guns emit_quad/build_frame_geometry). Xem guns\include\guns_env.h.
    // L 12/12 (audit A, 0x6EAFE0): edx_in = the edx the exe callee reads (fastcall 2nd arg / live-in); was the args pointer
    CallRet call(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_in = 0) {
        u32 eax_ = 0, edxr_ = 0;
        float st = 0.0f;
        int32_t argleft_ = 0;   // bytes of arguments left on the stack (bsp_argchk.h)
        __asm {
            push esi
            push edi
            sub esp, 128
            movups xmmword ptr [esp], xmm0
            movups xmmword ptr [esp + 16], xmm1
            movups xmmword ptr [esp + 32], xmm2
            movups xmmword ptr [esp + 48], xmm3
            movups xmmword ptr [esp + 64], xmm4
            movups xmmword ptr [esp + 80], xmm5
            movups xmmword ptr [esp + 96], xmm6
            movups xmmword ptr [esp + 112], xmm7
            mov esi, esp
            mov ecx, n
            mov edx, args
        lp:
            test ecx, ecx
            jz go
            dec ecx
            push dword ptr [edx + ecx * 4]
            jmp lp
        go:
            mov ecx, ecx_
            mov edx, edx_in
            mov eax, target
            call eax
            mov edxr_, edx
            mov ecx, esi
            sub ecx, esp
            mov argleft_, ecx
            mov esp, esi
            mov eax_, eax
            cmp kind, 2
            jne nost
            fstp st
        nost:
            movups xmm0, xmmword ptr [esp]
            movups xmm1, xmmword ptr [esp + 16]
            movups xmm2, xmmword ptr [esp + 32]
            movups xmm3, xmmword ptr [esp + 48]
            movups xmm4, xmmword ptr [esp + 64]
            movups xmm5, xmmword ptr [esp + 80]
            movups xmm6, xmmword ptr [esp + 96]
            movups xmm7, xmmword ptr [esp + 112]
            add esp, 128
            pop edi
            pop esi
        }
        BSP_ARGCHK(target, ecx_, n, argleft_);
        CallRet r{eax_, st, edxr_};
        return r;
    }
};
#endif

// ------------------------------------------------------------------ tien ich
template <class E>
inline u32 call_v(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_VOID).eax;
}
// L 12/12: call with an explicit edx (exe callee reads edx as an input register)
template <class E>
inline u32 call_vd(E& e, u32 target, u32 ecx, u32 edx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_VOID, edx).eax;
}
template <class E>
inline u32 call_i(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_EAX).eax;
}
template <class E>
inline float call_f(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_ST0).st0;
}
// vcall: target = [[obj] + off]
template <class E>
inline u32 vfn(E& e, u32 obj, u32 off) { return e.r32(e.r32(obj) + off); }

// So nguyen chia kieu MSVC (imul hang so + sar + sua dau) = chia C co dau (cat ve 0).
inline i32 vec_count(u32 begin, u32 end, i32 elem) { return (i32)(end - begin) / elem; }

}  // namespace guns
