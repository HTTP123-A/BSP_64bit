// guns_game32.cpp - adapter x86 cho bsp_ultra.dll (CHUA GHEP, CHUA THU GAME).
// 10/12 FIX HOUSTON: log/dem GUNSFIX khi Gun_Fire gap sung khong co ban ghi giat nong (xem guns_fire.h).
// Moi diem vao co dung quy uoc goi cua ham exe (thiscall -> __fastcall(ecx, edx rac, ...), stdcall, fastcall) de
// native-logic dat "jmp entry" tai dia chi exe (kieu hook shipphys). Bang guns32_sites[] liet ke tung site.
//
// Hai tang (xem HOOK_NOTES.md):
//   A = shadow duoc: ham thuan hoac chi goi ham con chi-doc (getter, toan). Wrapper goi ban exe qua trampoline
//       guns32_orig[fn] (game dung ket qua exe), chay C++ tren ban sao dau ra, so tung bit, dem + log GUNSHADOW.
//       Bit fn trong guns_enable_mask = 1 -> chi chay C++ (thay han), khong goi ban exe.
//   B = chi thay han: ham co ham con co tac dung phu (RNG, spawn, effect, message) -> khong chay 2 lan duoc.
//       Chi dat hook khi bit fn = 1 (sau khi shadow/replay offline sach). Khong can trampoline.
// guns32_log: native-logic gan = ultra::Log (1 dong, khong '\n'). guns32_shadow_report(): goi ~10 s / luc thoat.
#if defined(_M_IX86)
#include <intrin.h>
#include <cstdarg>
#include <cstdio>
#include "guns_core.h"
#include "guns_fire.h"
#include "guns_aa.h"
#include "guns_fast_api.h"
#include "fast_guns.h"   // [fast_guns] (claude3 modern_algos_1312 p3, 13/12)
#include "../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
using namespace guns;

// gun reload timers (dll\features\world_reload.cpp sets it at the start); nullptr only without that file (other programs)
extern "C" void(__cdecl* volatile bsp_gun_countdown)(u32 gun, float dt) = nullptr;
// clean weapon code (modules\weapon64, world_projectiles): set by dll\features\weapon64.cpp at the start; nullptr = the bodies of this file
#include "../../weapon64/weapon64_hooks.h"
extern "C" const Weapon64Hooks* volatile weapon64_gun_hooks = nullptr;
// An env type of its own: lg_remote_guns.cpp instantiates the same ticks with Game32Env and without the hook; with one type for both the linker kept
// only one of the two bodies, the other one (flight A106: the hook was never called).
namespace { struct CountdownEnv : Game32Env {}; }
namespace guns {
template <> inline bool gun_countdown_hook<CountdownEnv>(CountdownEnv&, u32 gun, float dt) {
    const auto hook = bsp_gun_countdown;   // read once: another thread may switch it off
    if (!hook) return false;
    hook(gun, dt);
    return true;
}
}  // namespace guns

extern "C" {
volatile unsigned long long guns_enable_mask = 0;   // bit fn: 1 = thay han bang C++
void(__cdecl* guns32_log)(const char*) = nullptr;
void* guns32_orig[64] = {};                         // trampoline ban exe (tang A), native-logic dien
// Che do fast (09/12, FAST_MODE_TOLERANCE.md; giao keo o guns_fast_api.h). Mac dinh tat.
volatile unsigned long long guns_fast_mask = 0;
volatile long guns_fast_check = 64;
void* guns_fast_fn[64] = {};
void guns_fast_register(int fn, void* entry) { if (fn >= 0 && fn < 64) guns_fast_fn[fn] = entry; }
unsigned long long guns_fast_registered_mask() {
    unsigned long long m = 0;
    for (int fn = 0; fn < 64; ++fn)
        if (guns_fast_fn[fn]) m |= 1ull << fn;
    return m;
}
}

namespace {
volatile long g_calls[64], g_diff[64], g_logged[64], g_pc53[64];
volatile long g_fcalls[64], g_fchk[64], g_fbad[64], g_flogged[64];
volatile long g_rcalls[64];   // tang B: so lan C++ chay thay exe (GUNSREPL)
volatile long g_tot[64];      // moi lan vao wrapper (shadow + replace + fast) -> dong COMP

// Do chinh xac x87 cua luong goi (fnstcw luc vao): device = PC24, worker = PC53 (goc, khong ep). Ban C++ chon
// bien the theo pc_mode() trong PcScope (thread_local). Dem so lan vao tu luong PC53/64 de bao cao.
int EnterPc(int fn) {
    const unsigned b = pc_bits_now();
    if (fn >= 0 && fn < 64) {
        _InterlockedIncrement(&g_tot[fn]);
        if (guns32_orig[fn] == nullptr) _InterlockedIncrement(&g_rcalls[fn]);   // khong co trampoline = replace
    }
    if (b) ::lift_bridge::Count(&g_pc53[fn]);
    return b ? PC53 : PC24;
}
const int kLogPerFn = 20;

bool Replace(int fn) { return ((guns_enable_mask >> fn) & 1ull) != 0; }
bool Shadow(int fn) { return !Replace(fn) && guns32_orig[fn] != nullptr; }
// Fast: entry co dang ky va bit bat. FastF<T>(fn) tra con tro da ep kieu hoac nullptr.
template <class T> T FastF(int fn) {
    if (!((guns_fast_mask >> fn) & 1ull)) return nullptr;
    void* p = guns_fast_fn[fn];
    if (p) _InterlockedIncrement(&g_fcalls[fn]);
    return reinterpret_cast<T>(p);
}
// 1/N lan goi (dem theo fn) thi so them voi ban khop bit.
bool FastCheck(int fn) {
    const long n = guns_fast_check;
    return n > 0 && (g_fcalls[fn] % n) == 0;
}
// Luat sai so: |a-b| <= max(atol, rtol*max(|a|,|b|)). Game luu float nen rtol >= 16*2^-24 (~9.5e-7) moi phep,
// nhan sqrt(n) theo do dai chuoi. NaN chi khop NaN; vo cuc phai bang.
const double kEps24 = 1.0 / 16777216.0;
bool Near(float a, float b, double rtol, double atol) {
    if (std::isnan(a) || std::isnan(b)) return std::isnan(a) && std::isnan(b);
    if (std::isinf(a) || std::isinf(b)) return a == b;
    const double d = std::fabs((double)a - (double)b);
    const double m = std::fmax(std::fabs((double)a), std::fabs((double)b));
    return d <= std::fmax(atol, rtol * m);
}
// Goc: so theo modulo 2*pi (bien +-pi coi nhu cung goc).
bool NearAngle(float a, float b, double rtol, double atol) {
    if (Near(a, b, rtol, atol)) return true;
    const double tp = 6.283185307179586;
    double d = std::fmod(std::fabs((double)a - (double)b), tp);
    if (d > tp * 0.5) d = tp - d;
    return d <= std::fmax(atol, rtol * tp);
}

void Logf(const char* fmt, ...) {
    if (!guns32_log) return;
    char b[320];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    guns32_log(b);
}
bool IsNan(u32 v) { return (v & 0x7F800000u) == 0x7F800000u && (v & 0x007FFFFFu) != 0; }
bool Same(u32 x, u32 y) { return x == y || (IsNan(x) && IsNan(y)); }
bool SameF(float a, float b) { return Same(bitsf(a), bitsf(b)); }
// ok=false: dem + log (toi da kLogPerFn dong moi fn). what = mo ta dau vao/ra (hex).
void Count(int fn, bool ok, const char* what) {
    ::lift_bridge::Count(&g_calls[fn]);
    if (ok) return;
    _InterlockedIncrement(&g_diff[fn]);
    if (_InterlockedIncrement(&g_logged[fn]) <= kLogPerFn) Logf("GUNSHADOW fn=%d diff pc=%d %s", fn, pc_mode() == PC53 ? 53 : 24, what);
}
}  // namespace

// Fast: lech ngoai sai so -> dem + log (toi da kLogPerFn dong moi fn).
static void CountFast(int fn, bool ok, const char* what) {
    _InterlockedIncrement(&g_fchk[fn]);
    if (ok) return;
    _InterlockedIncrement(&g_fbad[fn]);
    if (_InterlockedIncrement(&g_flogged[fn]) <= kLogPerFn) Logf("FASTCHK fn=%d bad pc=%d %s", fn, pc_mode() == PC53 ? 53 : 24, what);
}

// FIX HOUSTON 10/12: Gun_Fire bo qua giat nong vi sung khong co ban ghi (truoc day = 0xC000000D tai 0x7F671F).
// Dem + log 20 lan dau (dia chi gun/class de doi chieu model/device). Goi tu luong game, khong goi exe.
namespace {
volatile long g_norecoil = 0;
// REVIEW 10/12: doc 1 dword trong doi tuong sung de log chan doan (SEH, khong C++ object trong ham). Muc dich: phan biet
// (a) sung da qua destructor 0x72DB8B (begin=end=cap=0) / bi tao lai, (b) Gun init 0x72E6D0 bo qua buoc tao ban ghi vi
// khong tim thay node "base"/"barrel" (+3C4/+3C8 = 0) hoac chua co model (+360 = 0).
u32 PeekU32(u32 base, u32 off) {
    u32 v = 0xDEADBEEFu;
    __try { v = *reinterpret_cast<const volatile u32*>(static_cast<uintptr_t>(base) + off); }
    __except (1) { }
    return v;
}
void NoRecoilNote(u32 self, u32 cls, u32 dm, u32 idx, u32 nrec, u32 rb) {
    if (_InterlockedIncrement(&g_norecoil) <= kLogPerFn) {
        Logf("GUNSFIX fn=20 no recoil record: gun=%08X class=%08X DistMax=%08X idx=%u records=%u begin=%08X", self, cls,
             dm, idx, nrec, rb);
        Logf("GUNSFIX fn=20   gun state: vt=%08X model360=%08X base3C4=%08X barrel3C8=%08X node3CC=%08X cap3DC=%08X "
             "end3D8=%08X flag5C=%08X owner3F0=%08X muzzles448=%08X",
             PeekU32(self, 0x00), PeekU32(self, 0x360), PeekU32(self, 0x3C4), PeekU32(self, 0x3C8), PeekU32(self, 0x3CC),
             PeekU32(self, 0x3DC), PeekU32(self, 0x3D8), PeekU32(self, 0x05C), PeekU32(self, 0x3F0), PeekU32(self, 0x448));
    }
}
const bool g_norecoil_init = (gun_fire_norecoil_cb() = &NoRecoilNote, true);
}  // namespace

extern "C" volatile long* guns32_entry_counter(int fn) { return &g_tot[fn]; }

extern "C" void guns32_shadow_report() {
    if (g_norecoil) Logf("GUNSFIX fn=20 no recoil record total=%ld", g_norecoil);
    for (int fn = 0; fn < 64; ++fn) {
        if (g_calls[fn] || g_pc53[fn]) Logf("GUNSHADOW fn=%d calls=%ld diff=%ld pc53=%ld", fn, g_calls[fn], g_diff[fn], g_pc53[fn]);
        if (g_rcalls[fn]) Logf("GUNSREPL fn=%d calls=%ld pc53=%ld", fn, g_rcalls[fn], g_pc53[fn]);
        if (g_fcalls[fn]) Logf("GUNSFAST fn=%d calls=%ld checked=%ld bad=%ld", fn, g_fcalls[fn], g_fchk[fn], g_fbad[fn]);
    }
}

// Dong COMP (MOD/native/COMP_LINE.md): native-logic goi trong ham CompStats cua ultra::CompRegister("guns", ...).
// CHI doc bo dem (khong goi exe, khong khoa, khong cap phat). calls = moi lan vao wrapper (shadow so sanh + C++ chay
// thay + fast); fallback = 0 (guns khong tra ve exe giua chung); bad = lech shadow + lech kiem fast.
// mode: "fast" khi co entry fast dang bat, "replace" khi replace_mask != 0, con lai "shadow".
extern "C" void guns32_comp_stats(long long* calls, long long* fallback, long long* bad, const char** mode) {
    long long c = 0, b = 0;
    for (int fn = 0; fn < 64; ++fn) {
        c += g_tot[fn];
        b += (long long)g_diff[fn] + g_fbad[fn];
    }
    if (calls) *calls = c;
    if (fallback) *fallback = 0;
    if (bad) *bad = b;
    if (mode) *mode = (guns_fast_mask & guns_fast_registered_mask()) ? "fast" : guns_enable_mask ? "replace" : "shadow";
}

// ================================================================== tang A (shadow)
// fn 2: 0x438B10 SubtractWrappedAngle, stdcall(a, b) RET 8 -> st0
extern "C" float __stdcall guns32_sub_wrapped_438b10(float a, float b) {
    PcScope pcs(EnterPc(2));
    if (auto f = FastF<guns_fast_ff_t>(2)) {
        const float v = f(a, b);
        if (FastCheck(2)) {
            const float x = sub_wrapped_438b10(a, b);
            char w[96] = "";
            const bool ok = NearAngle(v, x, 16 * kEps24, 1e-7);
            if (!ok) snprintf(w, sizeof w, "a=%08X b=%08X fast=%08X exact=%08X", bitsf(a), bitsf(b), bitsf(v), bitsf(x));
            CountFast(2, ok, w);
        }
        return v;
    }
    const float c = sub_wrapped_438b10(a, b);
    if (!Shadow(2)) return c;
    const float r = reinterpret_cast<float(__stdcall*)(float, float)>(guns32_orig[2])(a, b);
    char w[96] = "";
    if (!SameF(r, c)) snprintf(w, sizeof w, "a=%08X b=%08X exe=%08X cpp=%08X", bitsf(a), bitsf(b), bitsf(r), bitsf(c));
    Count(2, SameF(r, c), w);
    return r;
}
// fn 34: 0x438AA0 AddWrappedAngle, stdcall(a, b) RET 8 -> st0
extern "C" float __stdcall guns32_add_wrapped_438aa0(float a, float b) {
    PcScope pcs(EnterPc(34));
    if (auto f = FastF<guns_fast_ff_t>(34)) {
        const float v = f(a, b);
        if (FastCheck(34)) {
            const float x = add_wrapped_438aa0(a, b);
            char w[96] = "";
            const bool ok = NearAngle(v, x, 16 * kEps24, 1e-7);
            if (!ok) snprintf(w, sizeof w, "a=%08X b=%08X fast=%08X exact=%08X", bitsf(a), bitsf(b), bitsf(v), bitsf(x));
            CountFast(34, ok, w);
        }
        return v;
    }
    const float c = add_wrapped_438aa0(a, b);
    if (!Shadow(34)) return c;
    const float r = reinterpret_cast<float(__stdcall*)(float, float)>(guns32_orig[34])(a, b);
    char w[96] = "";
    if (!SameF(r, c)) snprintf(w, sizeof w, "a=%08X b=%08X exe=%08X cpp=%08X", bitsf(a), bitsf(b), bitsf(r), bitsf(c));
    Count(34, SameF(r, c), w);
    return r;
}
// fn 3: 0x419010 InterpClamped, stdcall(5 float) RET 14h -> st0
extern "C" float __stdcall guns32_interp_clamped_419010(float a, float b, float c0, float d, float x) {
    PcScope pcs(EnterPc(3));
    if (auto f = FastF<guns_fast_interp_t>(3)) {
        const float v = f(a, b, c0, d, x);
        if (FastCheck(3)) {
            const float ex = interp_clamped_419010(a, b, c0, d, x);
            const bool ok = Near(v, ex, 4 * 16 * kEps24, 1e-6);
            char w[128] = "";
            if (!ok) snprintf(w, sizeof w, "x=%08X fast=%08X exact=%08X", bitsf(x), bitsf(v), bitsf(ex));
            CountFast(3, ok, w);
        }
        return v;
    }
    const float c = interp_clamped_419010(a, b, c0, d, x);
    if (!Shadow(3)) return c;
    const float r = reinterpret_cast<float(__stdcall*)(float, float, float, float, float)>(guns32_orig[3])(a, b, c0, d, x);
    char w[128] = "";
    if (!SameF(r, c))
        snprintf(w, sizeof w, "in=%08X,%08X,%08X,%08X,%08X exe=%08X cpp=%08X", bitsf(a), bitsf(b), bitsf(c0), bitsf(d),
                 bitsf(x), bitsf(r), bitsf(c));
    Count(3, SameF(r, c), w);
    return r;
}
// fn 1: 0x605070 WrapAngle, thiscall(float* p) tai cho
extern "C" void __fastcall guns32_wrap_angle_605070(u32 p, u32) {
    PcScope pcs(EnterPc(1));
    Game32Env e;
    if (auto f = FastF<guns_fast_wrap_t>(1)) {
        if (!FastCheck(1)) { f(p, 0); return; }
        float l = e.rf(p);
        const float in = l;
        f(p, 0);
        wrap_angle_605070(e, (u32)(uintptr_t)&l);
        const bool ok = NearAngle(e.rf(p), l, 16 * kEps24, 1e-7);
        char w[96] = "";
        if (!ok) snprintf(w, sizeof w, "in=%08X fast=%08X exact=%08X", bitsf(in), bitsf(e.rf(p)), bitsf(l));
        CountFast(1, ok, w);
        return;
    }
    if (!Shadow(1)) { wrap_angle_605070(e, p); return; }
    const float in = e.rf(p);
    float l = in;
    reinterpret_cast<void(__fastcall*)(u32, u32)>(guns32_orig[1])(p, 0);
    wrap_angle_605070(e, (u32)(uintptr_t)&l);
    const float r = e.rf(p);
    char w[96] = "";
    if (!SameF(r, l)) snprintf(w, sizeof w, "in=%08X exe=%08X cpp=%08X", bitsf(in), bitsf(r), bitsf(l));
    Count(1, SameF(r, l), w);
}
// fn 30: 0x8FB8D0 SolveInterceptTime, fastcall(ecx=p1, edx=p2, s, vel*, out1*, out2*) RET 10h -> eax
extern "C" u32 __fastcall guns32_intercept_time_8fb8d0(u32 p1, u32 p2, float s, u32 vel, u32 o1, u32 o2) {
    PcScope pcs(EnterPc(30));
    Game32Env e;
    if (auto f = FastF<guns_fast_itime_t>(30)) {
        if (!FastCheck(30)) return f(p1, p2, s, vel, o1, o2);
        float l[2] = {e.rf(o1), e.rf(o2)};
        const u32 v = f(p1, p2, s, vel, o1, o2);
        const u32 x = solve_intercept_time_8fb8d0(e, p1, p2, s, vel, (u32)(uintptr_t)&l[0], (u32)(uintptr_t)&l[1]);
        // so nghiem la roi rac; t chi so khi co nghiem (nghiem 0 -> out co the khong ghi)
        bool ok = v == x;
        if (ok && x >= 1) ok = Near(e.rf(o1), l[0], 1e-5, 1e-6);
        if (ok && x >= 2) ok = Near(e.rf(o2), l[1], 1e-5, 1e-6);
        char w[160] = "";
        if (!ok) snprintf(w, sizeof w, "s=%08X fast=%u,%08X,%08X exact=%u,%08X,%08X", bitsf(s), v, bitsf(e.rf(o1)),
                          bitsf(e.rf(o2)), x, bitsf(l[0]), bitsf(l[1]));
        CountFast(30, ok, w);
        return v;
    }
    if (!Shadow(30)) return solve_intercept_time_8fb8d0(e, p1, p2, s, vel, o1, o2);
    float l[2] = {e.rf(o1), e.rf(o2)};
    const u32 r = reinterpret_cast<u32(__fastcall*)(u32, u32, float, u32, u32, u32)>(guns32_orig[30])(p1, p2, s, vel, o1, o2);
    const u32 c = solve_intercept_time_8fb8d0(e, p1, p2, s, vel, (u32)(uintptr_t)&l[0], (u32)(uintptr_t)&l[1]);
    const bool ok = r == c && SameF(e.rf(o1), l[0]) && SameF(e.rf(o2), l[1]);
    char w[160] = "";
    if (!ok)
        snprintf(w, sizeof w, "s=%08X exe=%u,%08X,%08X cpp=%u,%08X,%08X", bitsf(s), r, bitsf(e.rf(o1)), bitsf(e.rf(o2)), c,
                 bitsf(l[0]), bitsf(l[1]));
    Count(30, ok, w);
    return r;
}
// fn 31: 0x8FBB00 SolveInterceptPoint, fastcall(ecx=p1, edx=p2, s, vel*, out*) RET 0Ch -> al
static bool __fastcall old_guns32_intercept_point_8fbb00(u32 p1, u32 p2, float s, u32 vel, u32 out) {
    PcScope pcs(EnterPc(31));
    Game32Env e;
    if (auto f = FastF<guns_fast_ipoint_t>(31)) {
        if (!FastCheck(31)) return f(p1, p2, s, vel, out);
        float l[3] = {e.rf(out), e.rf(out + 4), e.rf(out + 8)};
        const bool v = f(p1, p2, s, vel, out);
        const bool x = solve_intercept_point_8fbb00(e, p1, p2, s, vel, (u32)(uintptr_t)l);
        bool ok = v == x;
        for (int k = 0; ok && x && k < 3; ++k) ok = Near(e.rf(out + 4 * k), l[k], 1e-5, 1e-6);
        char w[160] = "";
        if (!ok) snprintf(w, sizeof w, "s=%08X fast=%d,%08X,%08X,%08X exact=%d,%08X,%08X,%08X", bitsf(s), v, bitsf(e.rf(out)),
                          bitsf(e.rf(out + 4)), bitsf(e.rf(out + 8)), x, bitsf(l[0]), bitsf(l[1]), bitsf(l[2]));
        CountFast(31, ok, w);
        return v;
    }
    if (!Shadow(31)) return solve_intercept_point_8fbb00(e, p1, p2, s, vel, out);
    float l[3] = {e.rf(out), e.rf(out + 4), e.rf(out + 8)};
    const u32 ra = reinterpret_cast<u32(__fastcall*)(u32, u32, float, u32, u32)>(guns32_orig[31])(p1, p2, s, vel, out);
    const bool r = (ra & 0xFF) != 0;
    const bool c = solve_intercept_point_8fbb00(e, p1, p2, s, vel, (u32)(uintptr_t)l);
    bool ok = r == c;
    for (int k = 0; k < 3; ++k) ok = ok && SameF(e.rf(out + 4 * k), l[k]);
    char w[160] = "";
    if (!ok)
        snprintf(w, sizeof w, "s=%08X exe=%d,%08X,%08X,%08X cpp=%d,%08X,%08X,%08X", bitsf(s), r, bitsf(e.rf(out)),
                 bitsf(e.rf(out + 4)), bitsf(e.rf(out + 8)), c, bitsf(l[0]), bitsf(l[1]), bitsf(l[2]));
    Count(31, ok, w);
    return r;
}
extern "C" bool __fastcall guns32_intercept_point_8fbb00(u32 p1, u32 p2, float s, u32 vel, u32 out) { const Weapon64Hooks* const h = weapon64_gun_hooks; return h && h->meeting ? h->meeting(p1, p2, s, vel, out, &old_guns32_intercept_point_8fbb00) : old_guns32_intercept_point_8fbb00(p1, p2, s, vel, out); }
// fn 32: 0x901C20 GunBot_InterceptSolution, fastcall(ecx=p*, edx=tgt, speed, own_vel*, out*, out_d*) RET 10h.
// Ham con deu chi-doc (vt34 GetVel, vt5C IsKind, 42B2F0 length, 85E4D0/4142E0/415690 toan tren bien cuc bo,
// 424C40 getter) tru 414DB0 RefreshPos (lam tuoi cache vi tri, lan 2 bo qua vi co C8h da bat) -> shadow duoc.
static void __fastcall old_guns32_intercept_solution_901c20(u32 p, u32 tgt, float s, u32 own, u32 out, u32 out_d) {
    PcScope pcs(EnterPc(32));
    Game32Env e;
    if (auto f = FastF<guns_fast_isol_t>(32)) {
        if (!FastCheck(32)) { f(p, tgt, s, own, out, out_d); return; }
        float l[4] = {e.rf(out), e.rf(out + 4), e.rf(out + 8), e.rf(out_d)};
        f(p, tgt, s, own, out, out_d);
        intercept_solution_901c20(e, p, tgt, s, own, (u32)(uintptr_t)l, (u32)(uintptr_t)&l[3]);
        const float r[4] = {e.rf(out), e.rf(out + 4), e.rf(out + 8), e.rf(out_d)};
        bool ok = true;
        for (int k = 0; k < 4; ++k) ok = ok && Near(r[k], l[k], 1e-5, 1e-6);
        char w[200] = "";
        if (!ok) snprintf(w, sizeof w, "s=%08X fast=%08X,%08X,%08X,%08X exact=%08X,%08X,%08X,%08X", bitsf(s), bitsf(r[0]),
                          bitsf(r[1]), bitsf(r[2]), bitsf(r[3]), bitsf(l[0]), bitsf(l[1]), bitsf(l[2]), bitsf(l[3]));
        CountFast(32, ok, w);
        return;
    }
    if (!Shadow(32)) { intercept_solution_901c20(e, p, tgt, s, own, out, out_d); return; }
    float l[4] = {e.rf(out), e.rf(out + 4), e.rf(out + 8), e.rf(out_d)};
    reinterpret_cast<void(__fastcall*)(u32, u32, float, u32, u32, u32)>(guns32_orig[32])(p, tgt, s, own, out, out_d);
    intercept_solution_901c20(e, p, tgt, s, own, (u32)(uintptr_t)l, (u32)(uintptr_t)&l[3]);
    const float r[4] = {e.rf(out), e.rf(out + 4), e.rf(out + 8), e.rf(out_d)};
    bool ok = true;
    for (int k = 0; k < 4; ++k) ok = ok && SameF(r[k], l[k]);
    char w[200] = "";
    if (!ok)
        snprintf(w, sizeof w, "s=%08X exe=%08X,%08X,%08X,%08X cpp=%08X,%08X,%08X,%08X", bitsf(s), bitsf(r[0]),
                 bitsf(r[1]), bitsf(r[2]), bitsf(r[3]), bitsf(l[0]), bitsf(l[1]), bitsf(l[2]), bitsf(l[3]));
    Count(32, ok, w);
}
extern "C" void __fastcall guns32_intercept_solution_901c20(u32 p, u32 tgt, float s, u32 own, u32 out, u32 out_d) { const Weapon64Hooks* const h = weapon64_gun_hooks; if (h && h->lead) h->lead(p, tgt, s, own, out, out_d, &old_guns32_intercept_solution_901c20); else old_guns32_intercept_solution_901c20(p, tgt, s, own, out, out_d); }

// ================================================================== tang B (chi thay han, bit mask)
#define THUNK_DT(name, fnc, fn) THUNK_DT_ENV(name, fnc, fn, Game32Env)
#define THUNK_DT_ENV(name, fnc, fn, Env) \
    extern "C" void __fastcall name(u32 self, u32 /*edx*/, float dt) {                                          \
        PcScope pcs(EnterPc(fn));                                                                              \
        if (auto f = FastF<guns_fast_dt_t>(fn)) { f(self, 0, dt); return; }                                     \
        Env e;                                                                                                 \
        fnc(e, self, dt);                                                                                      \
    }
THUNK_DT_ENV(guns32_fixed_step_72d130, gun_fixed_step_tick_72d130, 5, CountdownEnv)               // fn 5  thiscall(dt) RET 4
THUNK_DT_ENV(guns32_turning_fixed_step_84c5b0, turning_gun_fixed_step_84c5b0, 6, CountdownEnv)    // fn 6
THUNK_DT_ENV(guns32_mstgun_tick_6fe0d0, mstgun_tick_6fe0d0, 9, CountdownEnv)                      // fn 9
THUNK_DT(old_guns32_step_aim_85ad80, turning_gun_step_aim_85ad80, 10)            // fn 10
extern "C" void __fastcall guns32_step_aim_85ad80(u32 self, u32, float dt) { const Weapon64Hooks* const h = weapon64_gun_hooks; if (h && h->step) h->step(self, dt, &old_guns32_step_aim_85ad80); else old_guns32_step_aim_85ad80(self, 0, dt); }
THUNK_DT(guns32_update_85a270_old, turning_gun_update_85a270, 11)                // fn 11
extern "C" void __fastcall guns32_update_85a270(u32 self, u32 edx, float dt) {
    if (bsp_fast_guns) { bsp_fast_gun_update(self, dt, &guns32_update_85a270_old); return; }   // [fast_guns] enabled=1 / 2
    guns32_update_85a270_old(self, edx, dt);
}
THUNK_DT(guns32_age_pending_72ad40, gun_age_pending_timers_72ad40, 4)           // fn 4
THUNK_DT(old_guns32_flak_tick_70c370, flak_tick_70c370, 40)                      // fn 40
extern "C" void __fastcall guns32_flak_tick_70c370(u32 self, u32, float dt) { const Weapon64Hooks* const h = weapon64_gun_hooks; if (h && h->flak) h->flak(self, dt, &old_guns32_flak_tick_70c370); else old_guns32_flak_tick_70c370(self, 0, dt); }
extern "C" bool __fastcall guns32_fire_if_ready_727e30(u32 self, u32) { PcScope pcs(EnterPc(7)); if (auto f = FastF<guns_fast_ready_t>(7)) return f(self, 0); Game32Env e; return gun_fire_if_ready_727e30(e, self); }        // fn 7
extern "C" bool __fastcall guns32_stgun_fire_if_ready_84c4e0(u32 self, u32) { PcScope pcs(EnterPc(8)); if (auto f = FastF<guns_fast_ready_t>(8)) return f(self, 0); Game32Env e; return stgun_fire_if_ready_84c4e0(e, self); }  // fn 8
// fn 20: 0x730160 thiscall(this, u8 forced, a, b) RET 0Ch
extern "C" void __fastcall guns32_gun_fire_730160(u32 self, u32, u32 forced, u32 a, u32 b) {
    PcScope pcs(EnterPc(20));
    if (auto f = FastF<guns_fast_fire_t>(20)) { f(self, 0, forced, a, b); return; }
    Game32Env e;
    gun_fire_730160(e, self, (u8)forced, a, b);
}
// fn 41: 0x70C210 thiscall(this, unused) RET 4
extern "C" void __fastcall guns32_flak_detonate_70c210(u32 self, u32, u32 u) { PcScope pcs(EnterPc(41)); if (auto f = FastF<guns_fast_det_t>(41)) { f(self, 0, u); return; } Game32Env e; flak_detonate_70c210(e, self); }
// fn 33: 0x902920 thiscall(bot, dt) RET 4; exe ket thuc bang tail-jmp gun->vt1E8 -> tra eax cua no
static u32 __fastcall old_guns32_lead_aim_tick_902920(u32 self, u32, float dt) {
    PcScope pcs(EnterPc(33));
    if (auto f = FastF<guns_fast_lead_t>(33)) return f(self, 0, dt);
    Game32Env e;
    return lead_aim_tick_902920(e, self, dt);
}
extern "C" u32 __fastcall guns32_lead_aim_tick_902920(u32 self, u32, float dt) { const Weapon64Hooks* const h = weapon64_gun_hooks; return h && h->gunner ? h->gunner(self, dt, &old_guns32_lead_aim_tick_902920) : old_guns32_lead_aim_tick_902920(self, 0, dt); }

// ================================================================== bang site cho native-logic
// nprolog = so byte lenh nguyen dau ham chep sang trampoline (>= 5, khong co rel32) cho tang A; 0 = tang B.
struct Guns32Site {
    int fn;
    u32 addr;
    u8 nprolog;
    char tier;
    void* entry;
    const char* name;
};
extern "C" const Guns32Site guns32_sites[] = {
    {1, ::game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, 6, 'A', (void*)guns32_wrap_angle_605070, "WrapAngle"},                 // 51 56 8BF1 D906
    {2, ::game::exe::fn::math::turnBetween, 8, 'A', (void*)guns32_sub_wrapped_438b10, "SubWrappedAngle"},          // D9442404 D8642408
    {3, ::game::exe::fn::math::rampThroughTwo, 6, 'A', (void*)guns32_interp_clamped_419010, "InterpClamped"},         // D944240C D9C0
    {34, ::game::exe::fn::math::addWrappedAngle, 8, 'A', (void*)guns32_add_wrapped_438aa0, "AddWrappedAngle"},         // D9442404 D8442408
    {30, ::game::exe::fn::network::Math_SolveInterceptTime, 5, 'A', (void*)guns32_intercept_time_8fb8d0, "SolveInterceptTime"},   // 83EC10 D901
    {31, ::game::exe::fn::other::BSP_Math_SolveInterceptPoint, 7, 'A', (void*)guns32_intercept_point_8fbb00, "SolveInterceptPoint"}, // D9442404 83EC18
    {32, ::game::exe::fn::crew::leadTarget, 8, 'A', (void*)guns32_intercept_solution_901c20, "InterceptSolution"}, // F30F10055839CE00
    {4, ::game::exe::fn::script::Gun_AgePendingTimers, 0, 'B', (void*)guns32_age_pending_72ad40, "Gun_AgePendingTimers"},
    {5, ::game::exe::fn::gun::fixedStep, 0, 'B', (void*)guns32_fixed_step_72d130, "Gun_FixedStepTick"},
    {6, ::game::exe::fn::gun::fixedStepOfTurret, 0, 'B', (void*)guns32_turning_fixed_step_84c5b0, "TurningGun_FixedStep"},
    {7, ::game::exe::fn::gun::fires, 0, 'B', (void*)guns32_fire_if_ready_727e30, "Gun_FireIfReady"},
    {8, ::game::exe::fn::script::STGun_FireIfReady, 0, 'B', (void*)guns32_stgun_fire_if_ready_84c4e0, "STGun_FireIfReady"},
    {9, ::game::exe::fn::weapons::BSP_MSTGun_Tick, 0, 'B', (void*)guns32_mstgun_tick_6fe0d0, "MSTGun_Tick"},
    {10, ::game::exe::fn::weapons::BSP_TurningGun_StepAim, 0, 'B', (void*)guns32_step_aim_85ad80, "TurningGun_StepAim"},
    {11, ::game::exe::fn::weapons::BSP_TurningGun_Update, 0, 'B', (void*)guns32_update_85a270, "TurningGun_Update"},
    {20, ::game::exe::fn::weapons::BSP_Gun_Fire, 0, 'B', (void*)guns32_gun_fire_730160, "BSP_Gun_Fire"},
    {33, ::game::exe::fn::ai::GunBot_LeadAimTick, 0, 'B', (void*)guns32_lead_aim_tick_902920, "GunBot_LeadAimTick"},
    {40, ::game::exe::fn::weapons::BSP_FlakProjectile_TickAdvance, 0, 'B', (void*)guns32_flak_tick_70c370, "FlakProjectile_TickAdvance"},
    {41, ::game::exe::fn::shot::flakBursts, 0, 'B', (void*)guns32_flak_detonate_70c210, "FlakProjectile_Detonate"},
};
extern "C" const int guns32_nsites = (int)(sizeof(guns32_sites) / sizeof(guns32_sites[0]));

// Tang B (09/12): byte dau ham cua bsp_vanilla.exe (doc tu file, PE map), lenh nguyen, khong co toan hang tuong doi.
// Native-logic: bit fn trong replace_mask -> memcmp(addr, bytes, n) roi HookJmp(addr, bytes, n, entry). Khong trampoline
// (C++ lam het viec, ban exe khong duoc goi lai). Fn khong co trong bang -> chua kiem, khong dat.
struct Guns32Prolog { int fn; u8 n; u8 bytes[8]; };
extern "C" const Guns32Prolog guns32_tierb_prolog[] = {
    {4, 6, {0x8B, 0x51, 0x0C, 0x8B, 0x41, 0x10}},              // mov edx,[ecx+0Ch]; mov eax,[ecx+10h]
    {5, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}},              // mov eax,fs:[0]
    {6, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}},              // mov eax,fs:[0]
    {7, 5, {0x56, 0x8B, 0xF1, 0x8B, 0x06}},                    // push esi; mov esi,ecx; mov eax,[esi]
    {9, 6, {0xD9, 0x44, 0x24, 0x04, 0x56, 0x51}},              // fld [esp+4]; push esi; push ecx
    {10, 6, {0x83, 0xEC, 0x1C, 0x56, 0x8B, 0xF1}},             // sub esp,1Ch; push esi; mov esi,ecx
    {11, 7, {0xD9, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x20}},       // fld [esp+4]; sub esp,20h
    {20, 6, {0x81, 0xEC, 0xFC, 0x00, 0x00, 0x00}},             // sub esp,0FCh
    {33, 5, {0x83, 0xEC, 0x40, 0x53, 0x55}},                   // sub esp,40h; push ebx; push ebp
    {40, 6, {0x81, 0xEC, 0x94, 0x00, 0x00, 0x00}},             // sub esp,94h
    {41, 5, {0x83, 0xEC, 0x08, 0x53, 0x56}},                   // sub esp,8; push ebx; push esi
    // fn 8 (84C4E0): 56 8BF1 E8 rel32 -> lenh thu 3 la call tuong doi, chi 3 byte truoc no -> chua dat duoc bang jmp 5 byte
};
extern "C" const int guns32_ntierb_prolog = (int)(sizeof(guns32_tierb_prolog) / sizeof(guns32_tierb_prolog[0]));

// ---- dcall DC_ENTRY rows (claude2 direct_calls_1312, generated by tools/gen_entry_rows.py; CHUA THU) ----
// 19 rows: {exe VA, the HookJmp target (exe-convention C entry), stack dwords, ret N, F_ST0 1 | F_CDECL 16}.
// A row counts only when the VA's E9 really reaches the entry (dcall_build); [direct_calls] default 0 = unused.
#include "../../x32common/include/dcall.h"
#if DCALL_ENABLE   // bsp_ultra only (CMakeLists.txt): module harnesses link without dcall.cpp
static constexpr dcall::EntryRow kguns32_dc_rows[] = {
    {::game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, (const void*)&guns32_wrap_angle_605070, 0, 0, 0u},
    {::game::exe::fn::math::turnBetween, (const void*)&guns32_sub_wrapped_438b10, 2, 8, dcall::F_ST0},
    {::game::exe::fn::math::rampThroughTwo, (const void*)&guns32_interp_clamped_419010, 5, 20, dcall::F_ST0},
    {::game::exe::fn::math::addWrappedAngle, (const void*)&guns32_add_wrapped_438aa0, 2, 8, dcall::F_ST0},
    {::game::exe::fn::network::Math_SolveInterceptTime, (const void*)&guns32_intercept_time_8fb8d0, 4, 16, 0u},
    {::game::exe::fn::other::BSP_Math_SolveInterceptPoint, (const void*)&guns32_intercept_point_8fbb00, 3, 12, 0u},
    {::game::exe::fn::crew::leadTarget, (const void*)&guns32_intercept_solution_901c20, 4, 16, 0u},
    {::game::exe::fn::script::Gun_AgePendingTimers, (const void*)&guns32_age_pending_72ad40, 1, 4, 0u},
    {::game::exe::fn::gun::fixedStep, (const void*)&guns32_fixed_step_72d130, 1, 4, 0u},
    {::game::exe::fn::gun::fixedStepOfTurret, (const void*)&guns32_turning_fixed_step_84c5b0, 1, 4, 0u},
    {::game::exe::fn::gun::fires, (const void*)&guns32_fire_if_ready_727e30, 0, 0, 0u},
    {::game::exe::fn::script::STGun_FireIfReady, (const void*)&guns32_stgun_fire_if_ready_84c4e0, 0, 0, 0u},
    {::game::exe::fn::weapons::BSP_MSTGun_Tick, (const void*)&guns32_mstgun_tick_6fe0d0, 1, 4, 0u},
    {::game::exe::fn::weapons::BSP_TurningGun_StepAim, (const void*)&guns32_step_aim_85ad80, 1, 4, 0u},
    {::game::exe::fn::weapons::BSP_TurningGun_Update, (const void*)&guns32_update_85a270, 1, 4, 0u},
    {::game::exe::fn::weapons::BSP_Gun_Fire, (const void*)&guns32_gun_fire_730160, 3, 12, 0u},
    {::game::exe::fn::ai::GunBot_LeadAimTick, (const void*)&guns32_lead_aim_tick_902920, 1, 4, 0u},
    {::game::exe::fn::weapons::BSP_FlakProjectile_TickAdvance, (const void*)&guns32_flak_tick_70c370, 1, 4, 0u},
    {::game::exe::fn::shot::flakBursts, (const void*)&guns32_flak_detonate_70c210, 1, 4, 0u},
};
extern "C" void __cdecl guns32_dcall_register() {
    dcall_add_entry(dcall::M_GUNS, kguns32_dc_rows, (int)(sizeof(kguns32_dc_rows) / sizeof(kguns32_dc_rows[0])));
}
#endif  // DCALL_ENABLE
#endif
