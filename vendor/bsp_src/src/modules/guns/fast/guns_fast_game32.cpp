// guns_fast_game32.cpp - diem vao x86 cho bsp_ultra.dll, che do FAST (09/12). CHUA GHEP, CHUA THU GAME.
// Link CUNG guns_game32.obj (ban khop bit, ..\src) + guns_fast_kernels.obj (x86, /arch:SSE2, 1 lan/goi).
// Khong sua MOD\native: native-logic doc INI va chon bang site:
//   [guns] fast=0  (mac dinh) -> dung guns32_sites[] nhu cu (khop bit / shadow bit).
//   [guns] fast=1             -> goi guns32_fast_init(1, shadow) roi cai guns32_fast_sites[] (thay entry cung dia chi).
//       shadow=1: tang A (ham thuan 1,2,3,34,30,31,32) goi ban exe qua trampoline guns32_orig[fn] (game van dung ket
//                 qua exe), chay fast, so THEO LUAT (roi rac bang tuyet doi, lien tuc rtol/atol) -> log FASTSHADOW.
//       shadow=0: thay han bang fast.
//   Tang B (10 StepAim, 33 LeadAimTick): chi thay han, va chi khi bit fn trong guns_enable_mask = 1 (nhu ban khop bit).
// Moi diem vao doc PC cua luong goi (fnstcw) -> duong roi ve chay ban khop bit dung che do (PC24/PC53).
#if defined(_M_IX86)
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include "guns_fast_env.h"
using namespace guns;
using namespace guns_fast;

extern "C" {
extern void* guns32_orig[64];                    // guns_game32.cpp
extern void(__cdecl* guns32_log)(const char*);   // guns_game32.cpp
volatile int guns32_fast_shadow = 0;
}

namespace {
volatile long g_fcalls[64], g_fbad[64], g_flogged[64];
int Pc() { return pc_bits_now() ? PC53 : PC24; }
void Logf(const char* fmt, ...) {
    if (!guns32_log) return;
    char b[320];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    guns32_log(b);
}
const double kE24 = 5.9604644775390625e-8;
// luat: |a-b| <= max(atol, rtol*max(|a|,|b|,scale)); NaN == NaN
bool Close(float a, float b, int nops, double atol, double scale = 0.0) {
    if (a != a || b != b) return (a != a) && (b != b);
    const double rt = std::sqrt((double)nops) * 16.0 * kE24;
    const double m = std::max(std::max(std::fabs((double)a), std::fabs((double)b)), scale);
    return std::fabs((double)a - (double)b) <= std::max(atol, rt * m);
}
bool CloseAng(float a, float b, int nops) {
    if (a != a || b != b) return (a != a) && (b != b);
    double d = std::fmod(std::fabs((double)a - (double)b), 6.2831854820251465);
    d = std::min(d, 6.2831854820251465 - d);
    return d <= std::max(1e-7, std::sqrt((double)nops) * 16.0 * kE24 * std::max(std::fabs(a), std::fabs(b)));
}
void Count(int fn, bool ok, const char* what) {
    _InterlockedIncrement(&g_fcalls[fn]);
    if (ok) return;
    _InterlockedIncrement(&g_fbad[fn]);
    if (_InterlockedIncrement(&g_flogged[fn]) <= 20) Logf("FASTSHADOW fn=%d vuot pc=%d %s", fn, pc_mode() == PC53 ? 53 : 24, what);
}
bool Shadow(int fn) { return guns32_fast_shadow && guns32_orig[fn] != nullptr; }
bool On() { return guns_fast_enable != 0; }
}  // namespace

extern "C" int guns32_fast_init(int fast, int shadow) {
    if (fast && !guns_fast_cpu_ok()) fast = 0;
    guns_fast_enable = fast ? 1 : 0;
    guns32_fast_shadow = shadow ? 1 : 0;
    Logf("GUNSFAST init fast=%d shadow=%d", guns_fast_enable, guns32_fast_shadow);
    return guns_fast_enable;
}
extern "C" void guns32_fast_report() {
    for (int fn = 0; fn < 64; ++fn)
        if (g_fcalls[fn]) Logf("FASTSHADOW fn=%d calls=%ld vuot=%ld", fn, g_fcalls[fn], g_fbad[fn]);
}

// ================================================================== tang A
// fn 2 / 34: stdcall(a, b) RET 8 -> st0
extern "C" float __stdcall guns32f_sub_wrapped_438b10(float a, float b) {
    PcScope ps(Pc());
    if (!On()) return sub_wrapped_438b10(a, b);
    const float c = sub_wrapped_fast(a, b);
    if (!Shadow(2)) return c;
    const float r = reinterpret_cast<float(__stdcall*)(float, float)>(guns32_orig[2])(a, b);
    char w[96] = "";
    const bool ok = CloseAng(c, r, 2);
    if (!ok) snprintf(w, sizeof w, "a=%08X b=%08X exe=%08X fast=%08X", bitsf(a), bitsf(b), bitsf(r), bitsf(c));
    Count(2, ok, w);
    return r;
}
extern "C" float __stdcall guns32f_add_wrapped_438aa0(float a, float b) {
    PcScope ps(Pc());
    if (!On()) return add_wrapped_438aa0(a, b);
    const float c = add_wrapped_fast(a, b);
    if (!Shadow(34)) return c;
    const float r = reinterpret_cast<float(__stdcall*)(float, float)>(guns32_orig[34])(a, b);
    char w[96] = "";
    const bool ok = CloseAng(c, r, 2);
    if (!ok) snprintf(w, sizeof w, "a=%08X b=%08X exe=%08X fast=%08X", bitsf(a), bitsf(b), bitsf(r), bitsf(c));
    Count(34, ok, w);
    return r;
}
// fn 3: stdcall(5 float) RET 14h -> st0
extern "C" float __stdcall guns32f_interp_clamped_419010(float x0, float y0, float x1, float y1, float x) {
    PcScope ps(Pc());
    if (!On()) return interp_clamped_419010(x0, y0, x1, y1, x);
    // goi tung lan: dung ban khop bit theo PC (nhu fn 30/31). Ban float lech qua luat o luong PC53 (FASTCHK game 09/12).
    const float o = interp_clamped_419010(x0, y0, x1, y1, x);
    if (!Shadow(3)) return o;
    const float r = reinterpret_cast<float(__stdcall*)(float, float, float, float, float)>(guns32_orig[3])(x0, y0, x1, y1, x);
    const bool ok = Close(o, r, 5, 1e-7, std::fabs(y0) + std::fabs(y1));
    char w[96] = "";
    if (!ok) snprintf(w, sizeof w, "x=%08X exe=%08X fast=%08X", bitsf(x), bitsf(r), bitsf(o));
    Count(3, ok, w);
    return r;
}
// fn 1: thiscall(float*)
extern "C" void __fastcall guns32f_wrap_angle_605070(u32 p, u32) {
    PcScope ps(Pc());
    Game32Env e;
    if (!On()) { wrap_angle_605070(e, p); return; }
    if (!Shadow(1)) { wrap_angle_fast(e, p); return; }
    float l = e.rf(p);
    reinterpret_cast<void(__fastcall*)(u32, u32)>(guns32_orig[1])(p, 0);
    wrap_angle_fast(e, (u32)(uintptr_t)&l);
    const bool ok = CloseAng(l, e.rf(p), 1);
    char w[96] = "";
    if (!ok) snprintf(w, sizeof w, "exe=%08X fast=%08X", bitsf(e.rf(p)), bitsf(l));
    Count(1, ok, w);
}
// fn 30: fastcall(p1, p2, s, vel*, out1*, out2*) RET 10h -> eax (so nghiem: ROI RAC)
extern "C" u32 __fastcall guns32f_intercept_time_8fb8d0(u32 p1, u32 p2, float s, u32 vel, u32 o1, u32 o2) {
    PcScope ps(Pc());
    Game32Env e;
    if (!On()) return solve_intercept_time_8fb8d0(e, p1, p2, s, vel, o1, o2);
    if (!Shadow(30)) return intercept_time_fast(e, p1, p2, s, vel, o1, o2);
    float l[2] = {e.rf(o1), e.rf(o2)};
    const u32 r = reinterpret_cast<u32(__fastcall*)(u32, u32, float, u32, u32, u32)>(guns32_orig[30])(p1, p2, s, vel, o1, o2);
    const u32 c = intercept_time_fast(e, p1, p2, s, vel, (u32)(uintptr_t)&l[0], (u32)(uintptr_t)&l[1]);
    const bool ok = r == c && Close(l[0], e.rf(o1), 12, 1e-6) && Close(l[1], e.rf(o2), 12, 1e-6);
    char w[160] = "";
    if (!ok) snprintf(w, sizeof w, "exe=%u,%08X,%08X fast=%u,%08X,%08X", r, bitsf(e.rf(o1)), bitsf(e.rf(o2)), c, bitsf(l[0]), bitsf(l[1]));
    Count(30, ok, w);
    return r;
}
// fn 31: fastcall(p1, p2, s, vel*, out*) RET 0Ch -> al
extern "C" bool __fastcall guns32f_intercept_point_8fbb00(u32 p1, u32 p2, float s, u32 vel, u32 out) {
    PcScope ps(Pc());
    Game32Env e;
    if (!On()) return solve_intercept_point_8fbb00(e, p1, p2, s, vel, out);
    if (!Shadow(31)) return intercept_point_fast(e, p1, p2, s, vel, out);
    float l[3] = {e.rf(out), e.rf(out + 4), e.rf(out + 8)};
    const bool r = (reinterpret_cast<u32(__fastcall*)(u32, u32, float, u32, u32)>(guns32_orig[31])(p1, p2, s, vel, out) & 0xFF) != 0;
    const bool c = intercept_point_fast(e, p1, p2, s, vel, (u32)(uintptr_t)l);
    bool ok = r == c;
    for (int k = 0; k < 3; ++k) {
        const float ex = e.rf(out + 4 * k), p2k = e.rf(p2 + 4 * k);
        ok = ok && Close(l[k], ex, 14, 1e-6, std::fabs(p2k) + std::fabs(ex - p2k));
    }
    char w[160] = "";
    if (!ok) snprintf(w, sizeof w, "exe=%d,%08X fast=%d,%08X", r, bitsf(e.rf(out)), c, bitsf(l[0]));
    Count(31, ok, w);
    return r;
}
// fn 32: fastcall(p, tgt, s, own*, out*, out_d*) RET 10h. Shadow: ham con chi-doc (xem HOOK_NOTES ban khop bit).
extern "C" void __fastcall guns32f_intercept_solution_901c20(u32 p, u32 tgt, float s, u32 own, u32 out, u32 out_d) {
    PcScope ps(Pc());
    Game32Env e;
    if (!On()) { intercept_solution_901c20(e, p, tgt, s, own, out, out_d); return; }
    if (!Shadow(32)) { intercept_solution_fast(e, p, tgt, s, own, out, out_d); return; }
    float l[4] = {e.rf(out), e.rf(out + 4), e.rf(out + 8), e.rf(out_d)};
    reinterpret_cast<void(__fastcall*)(u32, u32, float, u32, u32, u32)>(guns32_orig[32])(p, tgt, s, own, out, out_d);
    intercept_solution_fast(e, p, tgt, s, own, (u32)(uintptr_t)l, (u32)(uintptr_t)&l[3]);
    bool ok = true;
    double sd = 0;
    for (int k = 0; k < 3; ++k) {
        const float ex = e.rf(out + 4 * k), P = e.rf(tgt + 0xFC + 4 * k);
        const double scl = std::fabs(P) + std::fabs(ex - P);
        ok = ok && Close(l[k], ex, 30, 1e-6, scl);
        sd += (scl + std::fabs(e.rf(p + 4 * k))) * (scl + std::fabs(e.rf(p + 4 * k)));
    }
    ok = ok && Close(l[3], e.rf(out_d), 34, 1e-6, std::sqrt(sd));
    char w[200] = "";
    if (!ok) snprintf(w, sizeof w, "s=%08X exe=%08X,%08X,%08X,%08X fast=%08X,%08X,%08X,%08X", bitsf(s), bitsf(e.rf(out)), bitsf(e.rf(out + 4)),
                      bitsf(e.rf(out + 8)), bitsf(e.rf(out_d)), bitsf(l[0]), bitsf(l[1]), bitsf(l[2]), bitsf(l[3]));
    Count(32, ok, w);
}

// ================================================================== tang B (thay han khi bit fn trong guns_enable_mask)
extern "C" void __fastcall guns32f_step_aim_85ad80(u32 self, u32, float dt) {
    PcScope ps(Pc());
    Game32Env e;
    if (On()) step_aim_fast(e, self, dt); else turning_gun_step_aim_85ad80(e, self, dt);
}
extern "C" u32 __fastcall guns32f_lead_aim_tick_902920(u32 self, u32, float dt) {
    PcScope ps(Pc());
    Game32Env e;
    return On() ? lead_aim_tick_fast(e, self, dt) : lead_aim_tick_902920(e, self, dt);
}

// ================================================================== bang site fast (cung dia chi/nprolog voi guns32_sites[])
struct Guns32FastSite {
    int fn;
    u32 addr;
    u8 nprolog;
    char tier;
    void* entry;
    const char* name;
};
extern "C" const Guns32FastSite guns32_fast_sites[] = {
    {1, ::game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, 6, 'A', (void*)guns32f_wrap_angle_605070, "WrapAngle"},
    {2, ::game::exe::fn::math::turnBetween, 8, 'A', (void*)guns32f_sub_wrapped_438b10, "SubWrappedAngle"},
    {3, ::game::exe::fn::math::rampThroughTwo, 6, 'A', (void*)guns32f_interp_clamped_419010, "InterpClamped"},
    {34, ::game::exe::fn::math::addWrappedAngle, 8, 'A', (void*)guns32f_add_wrapped_438aa0, "AddWrappedAngle"},
    {30, ::game::exe::fn::network::Math_SolveInterceptTime, 5, 'A', (void*)guns32f_intercept_time_8fb8d0, "SolveInterceptTime"},
    {31, ::game::exe::fn::other::BSP_Math_SolveInterceptPoint, 7, 'A', (void*)guns32f_intercept_point_8fbb00, "SolveInterceptPoint"},
    {32, ::game::exe::fn::crew::leadTarget, 8, 'A', (void*)guns32f_intercept_solution_901c20, "InterceptSolution"},
    {10, ::game::exe::fn::weapons::BSP_TurningGun_StepAim, 0, 'B', (void*)guns32f_step_aim_85ad80, "TurningGun_StepAim"},
    {33, ::game::exe::fn::ai::GunBot_LeadAimTick, 0, 'B', (void*)guns32f_lead_aim_tick_902920, "GunBot_LeadAimTick"},
};
extern "C" const int guns32_fast_nsites = (int)(sizeof(guns32_fast_sites) / sizeof(guns32_fast_sites[0]));
#endif
