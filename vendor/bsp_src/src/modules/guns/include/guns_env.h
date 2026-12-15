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
#if defined(_M_IX86)
#include "../../x32common/include/dcall.h"   // claude2 direct_calls_1312
#endif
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
    double st0;      // ST0 nguyen ban (PC53: ham exe tra ket qua trong thanh ghi = double, chua lam tron float)
    u32 edx = 0;
};

// ------------------------------------------------------------------ do chinh xac x87 (PC) cua luong goi
// Game: luong device chay CW 007F (PC24), luong worker giu CW 027F (PC53, hanh vi goc) - KHONG ep.
// Ham nhay PC co 2 ban (template R: float = PC24, double = PC53), chon theo pc_mode() cua luong:
//   DLL x86: wrapper doc fnstcw luc vao (PcScope); harness: guns_set_pc() theo --fpcw.
// Quy tac ban PC53: gia tri nam trong thanh ghi x87 = double (C++ double = x87 PC53, khong FMA),
// moi FSTP/FST dword = (float). PC24: R = float -> dung y ban cu (moi phep lam tron float).
enum : int { PC24 = 0, PC53 = 1 };
inline int& pc_mode() { static thread_local int m = PC24; return m; }
struct PcScope {
    int old;
    explicit PcScope(int m) : old(pc_mode()) { pc_mode() = m; }
    ~PcScope() { pc_mode() = old; }
};
#if defined(_M_IX86)
// PC = bit 8..9 cua CW: 0 = 24, 2 = 53, 3 = 64 (64 khong gap trong game; xu ly nhu 53 va dem rieng).
// (MSVC __asm 1 dong: ';' la chu thich asm -> phai dung khoi { } rieng dong; ban 08/12 nuot mat "return ...; }")
inline unsigned pc_bits_now() {
    unsigned short cw = 0;
    __asm {
        fnstcw cw
    }
    return (cw >> 8) & 3u;
}
#endif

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
                            double* st0);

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
    u32 edx;             // EDX cua loi goi hien tai (fastcall), callback doc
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

    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0) {
        CallRet r{0, 0.0};
        double st = 0.0;
        c->edx = edx;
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
    //
    // FIX HARPOON 10/12 (crash_harpoon_1012): GIU NGUYEN XMM0..XMM7 qua loi goi exe.
    //   MSVC khong biet "call eax" trong khoi __asm pha thanh ghi nao ngoai cac thanh ghi viet ten trong khoi, nen
    //   no de gia tri SONG trong XMM qua loi goi (vd gun_fire_730160: xmm3 = 0.0f dat truoc SpawnShot 0x72F830, roi
    //   "ucomiss xmm0(DistMax), xmm3" sau do). Ham exe (va hook C++ /arch:SSE2 chay ben trong no) ghi de XMM ->
    //   phep so sai: DistMax = 0 van vao nhanh giat nong -> 0x728180 tren vector rong -> 0xC000000D (3 lan van
    //   10/12 02:35-02:54) / dong GUNSFIX "DistMax=00000000" (03:50). Quet bsp_ultra 3B654136: 17 cho XMM song qua
    //   call exe (guns fire/flak/lead/intercept/turning, b15). Luu 8 XMM ngay quanh "call eax" -> gia dinh cua
    //   trinh bien dich thanh DUNG, khong phu thuoc codegen. EAX/ST0 tra ve khong doi; exe (MSVC 2008, x86) khong
    //   tra gia tri qua XMM. Chi them 16 lenh movups + 128 byte stack moi loi goi, khong doi thu tu/doi so.
    CallRet call(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_ = 0) {
#if DCALL_ENABLE   // claude2 direct_calls_1312 (dcall.h), [direct_calls] default 0
        if (dcall_on) {   // converted callee run directly (no exe address / E9 / bridge); same eax, edx, ST0 qword, popped bytes
            dcall::Res d_;
            if (dcall::Try(dcall::M_GUNS, target, ecx_, edx_, target, 0u, 0u, 0u, args, n, kind, 0u, 0, d_)) {
                BSP_ARGCHK(target, ecx_, n, (int32_t)(4 * n) - (int32_t)d_.pop);
                CallRet r{d_.eax, kind == RET_ST0 ? d_.st0 : 0.0, d_.edx};
                return r;
            }
        }
#endif
        u32 eax_ = 0, edxr_ = 0;
        // LOI 08/12 (shadow laptop): ban cu "fstp st" chi bo ST0, khong luu -> moi ket qua st0 = 0 trong game.
        // PC53 (08/12): luu qword de giu ST0 53 bit (ham exe khong FSTP truoc RET).
        double st0v = 0.0;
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
            mov edx, edx_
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
        BSP_ARGCHK(target, ecx_, n, argleft_);
        CallRet r{eax_, st0v, edxr_};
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
// call_f/call_fc_f: ST0 lam tron float (dung khi exe FSTP dword ngay, hoac PC24). call_d/call_fc_d: ST0 nguyen.
template <class E>
inline float call_f(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return (float)e.call(target, ecx, a.begin(), (int)a.size(), RET_ST0).st0;
}
template <class E>
inline double call_d(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_ST0).st0;
}
// fastcall co EDX
template <class E>
inline u32 call_fc(E& e, u32 target, u32 ecx, u32 edx, std::initializer_list<u32> a, int kind = RET_EAX) {
    return e.call(target, ecx, a.begin(), (int)a.size(), kind, edx).eax;
}
template <class E>
inline float call_fc_f(E& e, u32 target, u32 ecx, u32 edx, std::initializer_list<u32> a) {
    return (float)e.call(target, ecx, a.begin(), (int)a.size(), RET_ST0, edx).st0;
}
template <class E>
inline double call_fc_d(E& e, u32 target, u32 ecx, u32 edx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_ST0, edx).st0;
}
// vcall: target = [[obj] + off]
template <class E>
inline u32 vfn(E& e, u32 obj, u32 off) { return e.r32(e.r32(obj) + off); }

// So nguyen chia kieu MSVC (imul hang so + sar + sua dau) = chia C co dau (cat ve 0).
inline i32 vec_count(u32 begin, u32 end, i32 elem) { return (i32)(end - begin) / elem; }

}  // namespace guns
