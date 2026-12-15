// rr_env.h - Env cho port cum effect/particle (port_effect_1211, claude3 11/12/2026).
//
// Cung mo hinh voi MOD\migrate\guns\include\guns_env.h (B5) va b15_particles:
//   moi ham port la template<int PC, class E> tren "Env" E, doc/ghi bo nho exe theo DIA CHI 32-bit (u32),
//   khong con tro C++ qua bien -> cung mot nguon chay o:
//     Game32Env  (x86, trong bsp_ultra.dll / hybrid): dia chi = con tro that, ham con goi thang exe;
//     LabEnv     (x64/x86 harness): trang nho "luoi" do Python cap (cung noi dung khoi dau voi Unicorn),
//                ham con chua port -> callback ghi log;
//     (native64) Legacy32 image env: cung giao dien r8..w32/call (xem HOOK_NOTES.md muc native64).
// Ham con CHUA port goi qua call_*(e, target, ecx, {args theo thu tu bo nho}); target la dia chi exe (hoac gia tri
// doc tu vtable/IAT). Trong game, neu ham con cung da duoc thay (hook) thi jmp tai dia chi exe tu dua ve C++.
//
// x87: PC = 0 (PC24, luong device CW 007F) hoac 1 (PC53, luong worker CW 027F). Gia tri trong thanh ghi x87 =
// double C++; sau MOI phep x87 goi x87r<PC>() (PC24: lam tron 24 bit dung, ke ca truong hop hoa (tie) qua fma);
// FSTP dword = (float). Lenh SSE (movss/mulss/comiss...) cua exe = phep float C++ (khong phu thuoc PC).
// Build /fp:precise, x86 them /arch:SSE2, khong FMA tu dong.
#pragma once
#include "../../x32common/include/x87fast.h"
#include "../../x32common/include/dcall.h"
#include <cstdint>
#include <cstring>
#include <cmath>
#include <initializer_list>
#if defined(_M_IX86)
#include <intrin.h>
#endif

#if defined(_M_IX86)
extern "C" volatile long rr32_slow;
#endif

namespace rr {

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using i32 = int32_t;
using u64 = uint64_t;

enum : int { RET_VOID = 0, RET_EAX = 1, RET_ST0 = 2 };
enum : int { PC24 = 0, PC53 = 1 };

struct CallRet {
    u32 eax;
    double st0;      // ST0 nguyen ban trong thanh ghi (PC53 = 53 bit, PC24 = 24 bit mu rong)
    u32 edx = 0;
};

inline float fbits(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline u32 bitsf(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
inline u64 bitsd(double d) { u64 b; std::memcpy(&b, &d, 8); return b; }
inline double dbits(u64 b) { double d; std::memcpy(&d, &b, 8); return d; }

// ------------------------------------------------------------------ x87 theo PC
// Lam tron gia tri double (= ket qua RN53 cua phep chinh xac) ve 24 bit dinh tri, mu giu nguyen (thanh ghi x87).
// resid = dau cua (gia tri chinh xac - v); chi can khi v nam dung diem hoa 24 bit (bit thap = 1000..0).
inline double round24(double v, double resid) {
    u64 b = bitsd(v);
    const u64 ex = (b >> 52) & 0x7FF;
    if (ex == 0 || ex == 0x7FF) return v;                     // 0, so duoi chuan double (khong gap), inf, NaN
    const u64 low = b & 0x1FFFFFFFull;
    if (low == 0x10000000ull && resid != 0.0) {
        const bool away = (resid > 0.0) == (v > 0.0);        // gia tri chinh xac xa 0 hon diem hoa
        b = away ? (b + 0x10000000ull) : b;
        b &= ~0x1FFFFFFFull;
        return dbits(b);
    }
    b += 0x0FFFFFFFull + ((b >> 29) & 1);                    // round-to-nearest-even 24 bit
    b &= ~0x1FFFFFFFull;
    return dbits(b);
}
inline bool tie24(double v) {
    const u64 b = bitsd(v);
    const u64 ex = (b >> 52) & 0x7FF;
    return ex != 0 && ex != 0x7FF && (b & 0x1FFFFFFFull) == 0x10000000ull;
}
// render_rest 11/12 (theo port_model_anim_1211, luat NaN x87 do tren CPU that): 2 toan hang NaN -> NaN co significand
// lon hon; significand bang nhau: dau khac -> NaN duong, cung dau -> giu dau. SSE/C++ lay toan hang dau -> chon tay.
inline bool nan_pick(double a, double b, double& r) {
    if (!(a != a && b != b)) return false;
    const u64 M = 0x000FFFFFFFFFFFFFull | 0x0008000000000000ull;
    const u64 ba = bitsd(a) | 0x0008000000000000ull, bb = bitsd(b) | 0x0008000000000000ull;   // quiet
    if ((ba & M) > (bb & M)) r = dbits(ba);
    else if ((bb & M) > (ba & M)) r = dbits(bb);
    else r = dbits(ba & (bb | ~0x8000000000000000ull));
    return true;
}
template <int PC> __declspec(noinline) double xadd_slow(double a, double b) {
    { double r; if (nan_pick(a, b, r)) return r; }
    const double s = a + b;
    if (PC == PC53 || !tie24(s)) return PC == PC53 ? s : round24(s, 0.0);
    const double bb = s - a;
    const double err = (a - (s - bb)) + (b - bb);             // TwoSum: phan du chinh xac
    return round24(s, err);
}
// a - b TRUC TIEP (khong phai a + (-b)): x87 fsub voi toan hang NaN tra NaN do nguyen dau; -b se dao dau NaN.
template <int PC> __declspec(noinline) double xsub_slow(double a, double b) {
    { double r; if (nan_pick(a, b, r)) return r; }
    const double s = a - b;
    if (PC == PC53 || !tie24(s)) return PC == PC53 ? s : round24(s, 0.0);
    const double nb = -b;                                     // s huu han o day (tie24): TwoSum tren a + (-b)
    const double bb = s - a;
    const double err = (a - (s - bb)) + (nb - bb);
    return round24(s, err);
}
template <int PC> __declspec(noinline) double xmul_slow(double a, double b) {
    { double r; if (nan_pick(a, b, r)) return r; }
    const double p = a * b;
    if (PC == PC53 || !tie24(p)) return PC == PC53 ? p : round24(p, 0.0);
    return round24(p, std::fma(a, b, -p));
}
template <int PC> __declspec(noinline) double xdiv_slow(double a, double b) {
    { double r; if (nan_pick(a, b, r)) return r; }
    const double q = a / b;
    if (PC == PC53 || !tie24(q)) return PC == PC53 ? q : round24(q, 0.0);
    const double r = std::fma(-q, b, a);                     // a - q*b chinh xac
    return round24(q, (r > 0.0) == (b > 0.0) ? 1.0 : (r == 0.0 ? 0.0 : -1.0));
}
template <int PC> __declspec(noinline) double xsqrt_slow(double a) {
    const double q = std::sqrt(a);
    if (PC == PC53 || !tie24(q)) return PC == PC53 ? q : round24(q, 0.0);
    return round24(q, std::fma(-q, q, a));
}
// L 12/12: fast paths (x87fast.h), bit-identical; NaN / tie / zero / extreme exponents take the functions above
template <int PC> __forceinline double xadd(double a, double b) {
    if constexpr (PC == PC24) { double r; if (x87fast::add(a, b, r)) return r; }
    else { const double s = a + b; if (s == s) return s; }
    return xadd_slow<PC>(a, b);
}
template <int PC> __forceinline double xsub(double a, double b) {
    if constexpr (PC == PC24) { double r; if (x87fast::sub(a, b, r)) return r; }
    else { const double s = a - b; if (s == s) return s; }
    return xsub_slow<PC>(a, b);
}
template <int PC> __forceinline double xmul(double a, double b) {
    if constexpr (PC == PC24) { double r; if (x87fast::mul(a, b, r)) return r; }
    else { const double s = a * b; if (s == s) return s; }
    return xmul_slow<PC>(a, b);
}
template <int PC> __forceinline double xdiv(double a, double b) {
    if constexpr (PC == PC24) { double r; if (x87fast::div(a, b, r)) return r; }
    else { const double s = a / b; if (s == s) return s; }
    return xdiv_slow<PC>(a, b);
}
template <int PC> __forceinline double xsqrt(double a) {
    if constexpr (PC == PC24) { double r; if (x87fast::sqrt(a, r)) return r; return xsqrt_slow<PC>(a); }
    else return std::sqrt(a);
}
// FSTP/FST dword: lam tron ve float (IEEE, nearest-even), giong x87 voi CW RC = 00.
inline float st32(double v) { return static_cast<float>(v); }
// FLD dword/qword, FILD dword: chinh xac.
inline double ld(float f) { return static_cast<double>(f); }
// FISTP (RC nearest): gia tri ngoai dai int32 -> 0x80000000 (integer indefinite).
inline i32 fist32(double v) {
    const double r = std::nearbyint(v);
    if (!(r >= -2147483648.0 && r <= 2147483647.0)) return (i32)0x80000000;
    return (i32)r;
}
// 0xBF7420 _ftol2_sse (game: co SSE2 -> fstp qword + cvttsd2si): cat ve 0; NaN / ngoai int32 -> 0x80000000.
inline i32 ftol_sse(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return (i32)0x80000000;
    return (i32)v;
}
// render_rest 11/12: 0xBF7456 _ftol2 (nhanh x87, goi thang): cat ve 0 sang int64; NaN / ngoai dai -> 0x8000000000000000.
inline int64_t ftol64_x87(double v) {
    if (!(v >= -9223372036854775808.0 && v < 9223372036854775808.0)) return INT64_MIN;
    return (int64_t)v;
}
// x87 fcom/fcomp/fucom + fnstsw: C3 C2 C0 (ZF PF CF sau sahf). Unordered -> ca 3 bit = 1.
struct FCmp {
    bool c0, c2, c3;
};
inline FCmp fcom(double st0, double src) {
    if (st0 != st0 || src != src) return {true, true, true};
    return {st0 < src, false, st0 == src};
}

// ------------------------------------------------------------------ LabEnv (harness x64/x86)
// Trang 4 KB "luoi": lan dau cham dia chi, goi page() de Python cap trang (cung noi dung khoi dau voi Unicorn).
// page() tra nullptr = vung cam (stack exe, stub...) -> fault, gia tri doc = 0.
typedef u8* (*rr_page_fn)(void* user, u32 page);
typedef u32 (*rr_call_fn)(void* user, u32 target, u32 ecx, u32 edx, const u32* args, int nargs, int kind,
                          double* st0);
typedef double (*rr_x87_fn)(void* user, int op, double a, double b);   // lenh sieu viet (fsin...) qua Python

struct RrLabCtx {
    void* user;
    rr_page_fn page;
    rr_call_fn callf;
    rr_x87_fn x87;
    u32 local_base, local_size, local_next;
    u32 fault, fault_addr;
    // cache nho trang (mo phong TLB)
    u32 tlb_page[64];
    u8* tlb_ptr[64];
    u32 budget;          // so lan goi ham con / trang moi con lai; 0 -> nem RrAbort (vong lap vo han khi stub)
    // ---- ham lift (rr_lifted.h)
    u32 rin[5];          // eax ebx esi edi ebp luc vao
    u32 esp_out;         // ESP sau ret (e.ret_esp)
    u32 xr[4];           // eax ebx esi edi cua lan callx gan nhat (Python ghi log)
    u32 xr_valid;
    u32 strict;          // 1: cham vung cam -> dung ngay (RrAbort), harness so dia chi fault voi exe
    u32 loops;           // so buoc nhay nguoc con lai (ham lift, e.tick); 0 -> RrAbort (fault 3)
};
struct RrAbort {};

struct LabEnv {
    RrLabCtx* c;

    u8* at(u32 a, u32 n) {
        const u32 pg = a & ~0xFFFu;
        if (((a + n - 1) & ~0xFFFu) != pg) return nullptr;      // cat trang: xu ly tung byte o r/w
        const u32 slot = (pg >> 12) & 63;
        u8* p;
        if (c->tlb_ptr[slot] && c->tlb_page[slot] == pg) {
            p = c->tlb_ptr[slot];
        } else {
            if (c->budget == 0 || --c->budget == 0) { c->fault = 3; c->fault_addr = a; throw RrAbort{}; }
            p = c->page(c->user, pg);
            if (!p) {
                if (!c->fault) { c->fault = 1; c->fault_addr = a; }
                if (c->strict) throw RrAbort{};
                return nullptr;
            }
            c->tlb_page[slot] = pg;
            c->tlb_ptr[slot] = p;
        }
        return p + (a - pg);
    }
    template <class T> T rd(u32 a) {
        T v{};
        if (u8* p = at(a, sizeof(T))) { std::memcpy(&v, p, sizeof(T)); return v; }
        u8 b[sizeof(T)] = {};
        for (u32 i = 0; i < sizeof(T); ++i) { u8* q = at(a + i, 1); b[i] = q ? *q : 0; }
        std::memcpy(&v, b, sizeof(T));
        return v;
    }
    template <class T> void wr(u32 a, T v) {
        if (u8* p = at(a, sizeof(T))) { std::memcpy(p, &v, sizeof(T)); return; }
        u8 b[sizeof(T)];
        std::memcpy(b, &v, sizeof(T));
        if (c->strict) {   // ghi vat trang: CPU that fault thi KHONG ghi byte nao -> kiem moi trang truoc
            for (u32 i = 0; i < sizeof(T); ++i) at(a + i, 1);   // at() strict: nem RrAbort neu trang cam
        }
        for (u32 i = 0; i < sizeof(T); ++i) { if (u8* q = at(a + i, 1)) *q = b[i]; }
    }
    u8 r8(u32 a) { return rd<u8>(a); }
    u16 r16(u32 a) { return rd<u16>(a); }
    u32 r32(u32 a) { return rd<u32>(a); }
    float rf(u32 a) { return rd<float>(a); }
    double rd64(u32 a) { return rd<double>(a); }
    void w8(u32 a, u8 v) { wr<u8>(a, v); }
    void w16(u32 a, u16 v) { wr<u16>(a, v); }
    void w32(u32 a, u32 v) { wr<u32>(a, v); }
    void wf(u32 a, float v) { wr<float>(a, v); }

    u32 local_mark() { return c->local_next; }
    void local_release(u32 m) { c->local_next = m; }
    u32 local(u32 n) {
        const u32 a = c->local_next;
        c->local_next += (n + 15u) & ~15u;
        if (c->local_next > c->local_base + c->local_size) { c->fault = 2; c->fault_addr = a; }
        return a;
    }
    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0) {
        if (c->budget == 0 || --c->budget == 0) { c->fault = 3; c->fault_addr = target; throw RrAbort{}; }
        double st = 0.0;
        const u32 eax = c->callf ? c->callf(c->user, target, ecx, edx, args, n, kind, &st) : 0;
        return CallRet{eax, st};
    }
    double x87op(int op, double a, double b) { return c->x87 ? c->x87(c->user, op, a, b) : 0.0; }

    // ---- ham lift: stack (cung bo nho, trang do Python cap), 64-bit, thanh ghi vao/ra
    u8 sr8(u32 a) { return r8(a); }
    u16 sr16(u32 a) { return r16(a); }
    u32 sr32(u32 a) { return r32(a); }
    float srf(u32 a) { return rf(a); }
    double sr64f(u32 a) { return rd64(a); }
    void sw8(u32 a, u8 v) { w8(a, v); }
    void sw16(u32 a, u16 v) { w16(a, v); }
    void sw32(u32 a, u32 v) { w32(a, v); }
    void swf(u32 a, float v) { wf(a, v); }
    void sw64f(u32 a, double v) { wr<double>(a, v); }
    void sw64(u32 a, u64 v) { wr<u64>(a, v); }
    u64 r64(u32 a) { return rd<u64>(a); }
    double r64f(u32 a) { return rd<double>(a); }
    void w64(u32 a, u64 v) { wr<u64>(a, v); }
    void w64f(u32 a, double v) { wr<double>(a, v); }
    u64 sr64(u32 a) { return r64(a); }
    void retslot(u32 a, u32 ret) { w32(a, ret); }
    CallRet trap(u32 a) { c->fault = 4; c->fault_addr = a; throw RrAbort{}; }
    void popchk(u32, u32) {}   // L 12/12: real-pop check only in Game32Env
    u32 rin(int k) { return c->rin[k]; }
    void tick() { if (c->loops && --c->loops == 0) { c->fault = 3; c->fault_addr = 0; throw RrAbort{}; } }
    void ret_esp(u32 v) { c->esp_out = v; }
    CallRet callx(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx, u32 eax, u32 ebx, u32 esi,
                  u32 edi) {
        c->xr[0] = eax; c->xr[1] = ebx; c->xr[2] = esi; c->xr[3] = edi; c->xr_valid = 1;
        CallRet r = call(target, ecx, args, n, kind, edx);
        c->xr_valid = 0;
        return r;
    }
    // ham CRT x87 (_CIexp... ST0 -> ST0): op = dia chi exe; Python chay chinh ham do trong Unicorn
    double x87crt(u32 target, double v) { return x87op((int)target, v, 0.0); }
};

// lenh sieu viet: so hieu op (ca LabEnv lan Game32Env)
enum : int { X87_FSIN = 1, X87_FCOS = 2, X87_FPATAN = 3, X87_FYL2X = 4, X87_F2XM1 = 5, X87_FRNDINT = 6,
             X87_FSCALE = 7 };

// ------------------------------------------------------------------ Game32Env (chi x86, trong DLL)
#if defined(_M_IX86)
inline unsigned pc_bits_now() {
    unsigned short cw = 0;
    __asm {
        fnstcw cw
    }
    return (cw >> 8) & 3u;
}

extern "C" void (*rr32_pop_hook)(u32 site, u32 lifted, u32 real);   // rr_game32.cpp; L 12/12
// ---- k_lift_entry_cost 12/12 (CHUA THU trong game): cheaper lifted calls, no behaviour change (REPORT.md of that job).
// a2: e.call / e.callx run the exe callee from an OUT-OF-LINE naked helper reached through a volatile function pointer:
//     the C++ compiler must then assume the ABI (XMM0-7 volatile on x86) around it and keeps nothing live in XMM, so the
//     8+8 movups of FIX HARPOON are not needed (FIX HARPOON exists because MSVC does not see what a `call` inside an
//     __asm block clobbers). Build /DRR32_ECALL_XMM=1 -> the old inline-asm calls.
// d:  e.call / e.callx to a render_rest site that install hooked (rr32_live) run its C++ body directly
//     (rr32_call_direct: own private frame, same PC, same ESP / pop checks); else the normal path. Build /DRR32_DIRECT=0.
#ifndef RR32_ECALL_XMM
#define RR32_ECALL_XMM 0
#endif
#ifndef RR32_DIRECT
#define RR32_DIRECT 1
#endif

struct Game32Env;
struct Rr32XCall {                       // layout used by rr32_xcall_impl (asm offsets in rr_game32.cpp)
    u32 target, ecx, edx, eax, ebx, esi, edi;   // 0 4 8 12 16 20 24
    const u32* args;                            // 28
    int n, kind;                                // 32 36
    u32 eax_out, edx_out, popd, saved;          // 40 44 48 52
    double st0;                                 // 56
};
static_assert(sizeof(Rr32XCall) == 64, "Rr32XCall");
extern "C" void(__cdecl* volatile rr32_xcall_fn)(Rr32XCall*);    // e.call : eax = target (as the old `mov eax, target`)
extern "C" void(__cdecl* volatile rr32_xcallx_fn)(Rr32XCall*);   // e.callx: eax ebx esi edi given
extern "C" volatile long rr32_direct_on;
extern "C" int __cdecl rr32_call_direct(Game32Env& caller, u32 target, u32 ecx, u32 edx, u32 eax, u32 ebx, u32 esi,
                                        u32 edi, const u32* args, int n, int kind, CallRet* out);
struct Game32Env {
    u8 r8(u32 a) { return *reinterpret_cast<volatile u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<volatile u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<volatile u32*>(a); }
    float rf(u32 a) { return *reinterpret_cast<volatile float*>(a); }
    double rd64(u32 a) { return *reinterpret_cast<volatile double*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<volatile u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<volatile u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
    void wf(u32 a, float v) { *reinterpret_cast<volatile float*>(a) = v; }

    // bien cuc bo cua ham port (message, vector tam, out-param): bo dem tren stack C++ cua wrapper
    alignas(16) u8 buf[512];
    u32 next = 0;
    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) { u32 a = (u32)(uintptr_t)(buf + next); next += (n + 15u) & ~15u; return a; }

    // Giong guns_env.h (FIX HARPOON 10/12): giu XMM0-7 qua "call eax"; ST0 luu qword (giu 53 bit).
    CallRet call(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_ = 0) {
#if RR32_DIRECT   // k_lift_entry_cost step d: a hooked render_rest site starts with the HookJmp E9
        if ((target - 0x401000u) < 0x7FF000u && rr32_direct_on && *reinterpret_cast<const volatile u8*>(target) == 0xE9u) {
            CallRet d;
            if (rr32_call_direct(*this, target, ecx_, edx_, target, 0u, 0u, 0u, args, n, kind, &d)) return d;
        }
#endif
#if DCALL_ENABLE   // claude2 direct_calls_1312: converted -> converted across modules (dcall.h), [direct_calls] default 0
        if (dcall_on) { dcall::Res d_; if (dcall::Try(dcall::M_RENDER_REST, target, ecx_, edx_, target, 0u, 0u, 0u, args, n, kind, last_ret_, 0, d_)) { last_pop_ = d_.pop; return CallRet{d_.eax, d_.st0, d_.edx}; } }
#endif
#if !RR32_ECALL_XMM   // k_lift_entry_cost step a2
        if (!rr32_slow) {
            Rr32XCall c;
            c.target = target; c.ecx = ecx_; c.edx = edx_; c.eax = target; c.args = args; c.n = n; c.kind = kind; c.st0 = 0.0;
            rr32_xcall_fn(&c);
            last_pop_ = c.popd + 4u * (u32)n;
            return CallRet{c.eax_out, c.st0, c.edx_out};
        }
#endif
        u32 eax_ = 0, edxr_ = 0; int popd_ = 0;
        double st0v = 0.0;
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
            mov edx, edx_
            mov eax, target
            call eax
            mov edxr_, edx
            mov ecx, esp                    // L 12/12: callee pop = esp after - (esi - 4n)
            sub ecx, esi
            mov popd_, ecx
            mov esp, esi
            mov eax_, eax
            cmp kind, 2
            jne nost
            fstp qword ptr [st0v]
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
        last_pop_ = (u32)(popd_ + 4 * n);
        return CallRet{eax_, st0v, edxr_};
    }
    // L 12/12 (A19e Clone crash): bytes the real callee popped at the last call/callx; the lifted code says how many it
    // assumed (esp += 4k) -> a mismatch = the lifter split the pushes wrongly between calls (args lost / shifted).
    u32 last_pop_ = 0;
    void popchk(u32 site, u32 k) { if (last_pop_ != 4u * k && rr32_pop_hook) rr32_pop_hook(site, k, last_pop_ / 4u); }
    // ---- ham lift (thunk dat rin_ tu thanh ghi luc vao, doc esp_out sau khi ham tra ve)
    u32 rin_[5] = {};
    u32 esp_out = 0;
    u8 sr8(u32 a) { return r8(a); }
    u16 sr16(u32 a) { return r16(a); }
    u32 sr32(u32 a) { return r32(a); }
    float srf(u32 a) { return rf(a); }
    double sr64f(u32 a) { return rd64(a); }
    void sw8(u32 a, u8 v) { w8(a, v); }
    void sw16(u32 a, u16 v) { w16(a, v); }
    void sw32(u32 a, u32 v) { w32(a, v); }
    void swf(u32 a, float v) { wf(a, v); }
    void sw64f(u32 a, double v) { *reinterpret_cast<volatile double*>(a) = v; }
    void sw64(u32 a, u64 v) { *reinterpret_cast<volatile u64*>(a) = v; }
    u64 r64(u32 a) { return *reinterpret_cast<volatile u64*>(a); }
    u64 sr64(u32 a) { return r64(a); }
    double r64f(u32 a) { return rd64(a); }
    void w64(u32 a, u64 v) { sw64(a, v); }
    void w64f(u32 a, double v) { sw64f(a, v); }
    void retslot(u32 a, u32 ret) { w32(a, ret); last_ret_ = ret; }
    u32 last_ret_ = 0;   // k_lift_entry_cost step d: return VA of the next call (copied into a direct callee's frame)
    // exe gap lenh nay thi cung nem ngoai le (int3 / #DE): ud2 de crash log chi dung dia chi
    CallRet trap(u32 a) { esp_out = a; __ud2(); return CallRet{0, 0.0}; }
    u32 rin(int k) { return rin_[k]; }
    void tick() {}
    void ret_esp(u32 v) { esp_out = v; }
    // ham con quy uoc rieng (doc eax/ebx/esi/edi luc vao). Khong dong vao ebp (MSVC dia chi bien cuc bo theo ebp).
    CallRet callx(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_, u32 eax_in, u32 ebx_in,
                  u32 esi_in, u32 edi_in) {
#if RR32_DIRECT
        if ((target - 0x401000u) < 0x7FF000u && rr32_direct_on && *reinterpret_cast<const volatile u8*>(target) == 0xE9u) {
            CallRet d;
            if (rr32_call_direct(*this, target, ecx_, edx_, eax_in, ebx_in, esi_in, edi_in, args, n, kind, &d)) return d;
        }
#endif
#if DCALL_ENABLE   // claude2 direct_calls_1312: converted -> converted across modules (dcall.h), [direct_calls] default 0
        if (dcall_on) { dcall::Res d_; if (dcall::Try(dcall::M_RENDER_REST, target, ecx_, edx_, eax_in, ebx_in, esi_in, edi_in, args, n, kind, last_ret_, 1, d_)) { last_pop_ = d_.pop; return CallRet{d_.eax, d_.st0, d_.edx}; } }
#endif
#if !RR32_ECALL_XMM
        if (!rr32_slow) {
            Rr32XCall c;
            c.target = target; c.ecx = ecx_; c.edx = edx_; c.eax = eax_in; c.ebx = ebx_in; c.esi = esi_in; c.edi = edi_in;
            c.args = args; c.n = n; c.kind = kind; c.st0 = 0.0;
            rr32_xcallx_fn(&c);
            last_pop_ = c.popd + 4u * (u32)n;
            return CallRet{c.eax_out, c.st0, c.edx_out};
        }
#endif
        struct { u32 eax, ebx, esi, edi, ecx, edx, tgt; } R = {eax_in, ebx_in, esi_in, edi_in, ecx_, edx_, target};
        u8 xs[128];            // KHONG alignas: alignas lam MSVC dung ebx lam con tro khung (C4731) ma asm doi ebx
        u32 saved = 0, eax_ = 0, edxr_ = 0; int popd_ = 0;
        double st0v = 0.0;
        __asm {
            lea eax, xs
            movups xmmword ptr [eax], xmm0
            movups xmmword ptr [eax + 16], xmm1
            movups xmmword ptr [eax + 32], xmm2
            movups xmmword ptr [eax + 48], xmm3
            movups xmmword ptr [eax + 64], xmm4
            movups xmmword ptr [eax + 80], xmm5
            movups xmmword ptr [eax + 96], xmm6
            movups xmmword ptr [eax + 112], xmm7
            push ebx
            push esi
            push edi
            mov saved, esp
            mov ecx, n
            mov edx, args
        lpx:
            test ecx, ecx
            jz gox
            dec ecx
            push dword ptr [edx + ecx * 4]
            jmp lpx
        gox:
            lea eax, R
            mov ebx, [eax + 4]
            mov esi, [eax + 8]
            mov edi, [eax + 12]
            mov ecx, [eax + 16]
            mov edx, [eax + 20]
            mov eax, [eax]
            call R.tgt
            mov edxr_, edx
            mov ecx, esp                    // L 12/12: callee pop = esp after - (saved - 4n)
            sub ecx, saved
            mov popd_, ecx
            mov esp, saved
            pop edi
            pop esi
            pop ebx
            mov eax_, eax
            cmp kind, 2
            jne nostx
            fstp qword ptr [st0v]
        nostx:
            lea eax, xs
            movups xmm0, xmmword ptr [eax]
            movups xmm1, xmmword ptr [eax + 16]
            movups xmm2, xmmword ptr [eax + 32]
            movups xmm3, xmmword ptr [eax + 48]
            movups xmm4, xmmword ptr [eax + 64]
            movups xmm5, xmmword ptr [eax + 80]
            movups xmm6, xmmword ptr [eax + 96]
            movups xmm7, xmmword ptr [eax + 112]
        }
        last_pop_ = (u32)(popd_ + 4 * n);
        return CallRet{eax_, st0v, edxr_};
    }
    double x87crt(u32 target, double v) {
        double r = 0.0;
        __asm {
            fld v
            call target
            fstp r
        }
        return r;
    }
    // Lenh sieu viet chay bang chinh lenh x87 cua CPU (khop bit voi exe tren cung may). CW cua luong goi giu nguyen.
    static double x87op(int op, double a, double b) {   // k_lift_entry_cost: static (no member used) for Game32LeafEnv
        double r = 0.0;
        switch (op) {
        case X87_FSIN: __asm { fld a
                               fsin
                               fstp r } break;
        case X87_FCOS: __asm { fld a
                               fcos
                               fstp r } break;
        case X87_FPATAN: __asm { fld a
                                 fld b
                                 fpatan
                                 fstp r } break;      // ST1 = a (y), ST0 = b (x) -> atan(a/b)
        case X87_FYL2X: __asm { fld a
                                fld b
                                fyl2x
                                fstp r } break;       // ST1 = a (y), ST0 = b (x) -> a*log2(b)
        case X87_F2XM1: __asm { fld a
                                f2xm1
                                fstp r } break;
        case X87_FRNDINT: __asm { fld a
                                  frndint
                                  fstp r } break;
        case X87_FSCALE: __asm { fld b
                                 fld a
                                 fscale
                                 fstp st(1)
                                 fstp r } break;      // ST0 = a, ST1 = b -> a * 2^trunc(b)
        default: break;
        }
        return r;
    }
};

// k_lift_entry_cost step c (CHUA THU trong game): env of a LEAF lift (no call / callx / x87crt / local): memory access,
// entry registers, ESP out, CPU x87 transcendental ops. A body that calls anything does not compile with it (= proof).
struct Game32LeafEnv {
    u8 r8(u32 a) { return *reinterpret_cast<volatile u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<volatile u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<volatile u32*>(a); }
    float rf(u32 a) { return *reinterpret_cast<volatile float*>(a); }
    double rd64(u32 a) { return *reinterpret_cast<volatile double*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<volatile u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<volatile u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
    void wf(u32 a, float v) { *reinterpret_cast<volatile float*>(a) = v; }
    u32 rin_[5];
    u32 esp_out;
    u8 sr8(u32 a) { return r8(a); }
    u16 sr16(u32 a) { return r16(a); }
    u32 sr32(u32 a) { return r32(a); }
    float srf(u32 a) { return rf(a); }
    double sr64f(u32 a) { return rd64(a); }
    void sw8(u32 a, u8 v) { w8(a, v); }
    void sw16(u32 a, u16 v) { w16(a, v); }
    void sw32(u32 a, u32 v) { w32(a, v); }
    void swf(u32 a, float v) { wf(a, v); }
    void sw64f(u32 a, double v) { *reinterpret_cast<volatile double*>(a) = v; }
    void sw64(u32 a, u64 v) { *reinterpret_cast<volatile u64*>(a) = v; }
    u64 r64(u32 a) { return *reinterpret_cast<volatile u64*>(a); }
    u64 sr64(u32 a) { return r64(a); }
    double r64f(u32 a) { return rd64(a); }
    void w64(u32 a, u64 v) { sw64(a, v); }
    void w64f(u32 a, double v) { sw64f(a, v); }
    void retslot(u32 a, u32 ret) { w32(a, ret); }
    CallRet trap(u32 a) { esp_out = a; __ud2(); return CallRet{0, 0.0}; }
    u32 rin(int k) { return rin_[k]; }
    void tick() {}
    void ret_esp(u32 v) { esp_out = v; }
    static double x87op(int op, double a, double b) { return Game32Env::x87op(op, a, b); }
};
#endif

// ------------------------------------------------------------------ tien ich
template <class E>
inline u32 call_v(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_VOID).eax;
}
template <class E>
inline u32 call_i(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_EAX).eax;
}
template <class E>
inline double call_f(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_ST0).st0;
}
// vcall: target = [[obj] + off]
template <class E>
inline u32 vfn(E& e, u32 obj, u32 off) { return e.r32(e.r32(obj) + off); }

// imports (IAT cua exe). Trong game target = ham kernel32 that; harness = stub co log.
constexpr u32 IAT_InterlockedIncrement = 0xCE221C;
constexpr u32 IAT_InterlockedDecrement = 0xCE2220;

// "neg r; sbb r,r; test r, IMM; je" cua MSVC = (r != 0) (IMM != 0 la dia chi vtable/hang).
inline bool nz(u32 v) { return v != 0; }

}  // namespace rr
