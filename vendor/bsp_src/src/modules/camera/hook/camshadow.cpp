// CAMSHADOW (08/12/2026, claude2 B15/B16 shadow): in-game shadow of the B16 camera port (Codex, MOD\agents\codex\b16_camera,
// copied unchanged to ..\src + ..\include). One TU: also compiles ..\src\camera_game32.cpp (Codex's thunks, used by replace).
//   bsp_ultra.ini
//   [camshadow]
//   enabled=1
//   shadow_mask=1FE0007E   ; hex, bit = Codex dispatch ID. Shadowable: 1-6, 21-28 (= 1FE0007E). Others are logged and skipped.
//   replace_mask=0         ; hex, bit ID -> port only (Codex's thunk inside a register-exact naked entry, no exe code, no
//                          ; compare). Allowed: 1-4, 21-24 (= 1E0001E); 5, 6, 25-28 refused (shadow instead if their
//                          ; shadow bit is set). CHUA THU.
// review_b15b16_regs (09/12): ids 21-24 use the x87 cores (..\src\camera_core.h *_x87) for the caller's precision, PC24
// or PC53, in shadow AND replace (shadow counts PC53 as DIFF too). Replace of ids 2, 21-24 runs the exe when the x87/SSE
// mode is anything else (X87Mode, logged once per id).
// REGISTERS (b15b16_regs 08/12, crash 22:32 DLL B07CA2B6): every hook is a naked entry (BSPSH_ENTRY, hook\shadow_env.h);
// the game gets exactly the EAX/ECX/EDX/XMM0-7/ST0/ESP the exe function leaves (shadow: captured from the exe call;
// replace: computed per id, table above R_copy).
//   report_s=10            ; log the counters every N seconds
//   every=1                ; compare 1 call in N (all IDs); every_<id>=N overrides one ID (hot: 24 Mat4_Multiply, 5, 1)
//   overlap=0              ; 0 = skip the compare when destination overlaps a source (counted "overlap"); 1 = compare anyway
// Method (per call): fnstcw -> count PC24/PC53/PC64. On a sampled call the port runs FIRST on ShadowEnv (hook\shadow_env.h:
// reads real memory, writes go to a log, the real destination is untouched), then the exe function runs through the
// trampoline with the real arguments, then every byte the port wrote is compared with memory + the return value (float
// by bits). DIFF is counted only for PC24 (the port is PC24); other precision is counted as "not-PC24 calls N differ N".
// The game always gets the exe result. The port never calls exe code here: an exe child call aborts the case ("child").
// Not shadowed (child functions that write state, or no single output): 20 ShadowMap_UpdateViewFromCamera 0xA8F3B0 (calls
// 0xB71990, ref-count imports, light vcall, 0xAD7A30, 0xA8EA20 cascade setup), 29 Renderer_PrepareCamera 0xB285A0 (calls
// 0xB24460 state setter, 0xB23E50 plane submit, 0x4FB850). They are not wired for replace either.
// 0x419510 (Vec3_Normalize) is B16 id 5 = B15 id 7: hooked here only, fxshadow skips it.
// Hook = jmp at the entry, trampoline = copied prologue (whole instructions, no relative operand; checked against
// bsp_vanilla.exe and the installed exe by ..\tools\check_prologue.py) + jmp back. CHUA THU trong game.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <utility>
#include "ultra.h"

// Codex's port lives in namespace guns (env) + camera. bsp_ultra also links MOD\migrate\guns (namespace guns, a different
// guns_env.h): rename both here so no inline/template symbol is shared between the TUs.
#define guns b16cam_guns
#define camera b16cam
#include "../src/camera_game32.cpp"
#include "../include/inverse_candidate.h"
#include "../include/matrix_eligibility.h"
#include <xmmintrin.h>
#include "shadow_env.h"

namespace ultra::camshadow {
namespace {
using namespace bspshadow;
using u32 = uint32_t;
using Env = ShadowEnv<guns::Game32Env, guns::CallRet>;
static_assert(sizeof(void*) == 4, "camshadow hooks exe code: 32-bit DLL only");

void* g_orig[kMaxId];
int g_cleanMatrices;
volatile long g_cleanMatrixCalls;
bool EligibleControls() {
    unsigned short control;
    __asm fnstcw control
    return camera::clean::matrixControlsEligible(control, _mm_getcsr());
}
void CountCleanMatrix() {
    if (_InterlockedIncrement(&g_cleanMatrixCalls) == 1)
        Log("camshadow: clean_cpp camera_matrices first eligible call");
}
int g_overlapCmp;

// ---- shadow bodies (b15b16_regs 08/12): body(Frame*) behind a naked BSPSH_ENTRY thunk (hook\shadow_env.h). The exe
// original runs through CallExe with the caller's registers; the game gets the EAX/ECX/EDX/XMM/ST0 the exe left.
// Not sampled, overlap skipped, or x87 stack too deep for the port: exe only, same registers.
#define CAM_EXE_ONLY(ID, NARGS, FPU)                                                                             \
    int pc;                                                                                                      \
    if (!Begin(ID, pc) || !X87Room(ID)) { CallExe(f, g_orig[ID], NARGS, FPU); return; }
#define CAM_OVERLAP(ID, NARGS, COND)                                                                             \
    if ((COND) && !g_overlapCmp) { _InterlockedIncrement(&g_st[ID].overlap); CallExe(f, g_orig[ID], NARGS, 0); return; }

// dst = ecx, src = 1 stack arg: 1 copy (64/64), 6 planes (96 out, 64 in)
#define SHADOW_DXS(ID, NAME, DN, SN, PORT)                                                                       \
    void __cdecl S_##NAME(Frame* f) {                                                                            \
        CAM_EXE_ONLY(ID, 1, 0)                                                                                   \
        const u32 d = f->ecx, s = f->a[0];                                                                       \
        CAM_OVERLAP(ID, 1, Overlap(d, DN, s, SN))                                                                \
        Snap sn{{d, s}, 2}; Take(sn, s, (SN) / 4 > 16 ? 16 : (SN) / 4);                                          \
        Env e; u32 c = 0; auto run = [&] { c = PORT; };                                                          \
        const bool ran = RunPort(run);                                                                           \
        CallExe(f, g_orig[ID], 1, 0);                                                                            \
        Done(ID, pc, e, ran, sn, false, f->eax, c);                                                              \
    }
SHADOW_DXS(1, copy, 64, 64, camera::copy(e, d, s))
SHADOW_DXS(6, planes, 96, 64, camera::extract_planes(e, d, s))

// dst = ecx, src = edx: 5 normalize (12/12), 23 affine inverse (core by precision), 25 inverse (64/64)
#define SHADOW_DS(ID, NAME, N, PORT)                                                                             \
    void __cdecl S_##NAME(Frame* f) {                                                                            \
        CAM_EXE_ONLY(ID, 0, 0)                                                                                   \
        const u32 d = f->ecx, s = f->edx;                                                                        \
        CAM_OVERLAP(ID, 0, Overlap(d, N, s, N))                                                                  \
        Snap sn{{d, s}, 2}; Take(sn, s, (N) / 4);                                                                \
        Env e; u32 c = 0; auto run = [&] { c = PORT; };                                                          \
        const bool ran = RunPort(run);                                                                           \
        CallExe(f, g_orig[ID], 0, 0);                                                                            \
        Done(ID, pc, e, ran, sn, false, f->eax, c);                                                              \
    }
SHADOW_DS(5, normalize, 12, camera::normalize(e, d, s))
SHADOW_DS(23, affine_inverse, 64, pc == 2 ? camera::affine_inverse_x87<true>(e, d, s) : camera::affine_inverse_x87<false>(e, d, s))
SHADOW_DS(25, inverse, 64, camera::inverse(e, d, s))

// camera cache getters: thiscall(cam), output = cache fields in the camera + eax
// DIFF log inputs, picked by the cache flags at entry like camera_core.h reads them: args = cam, [cam+5Ch], [cam+2F0h];
// 22: projection params +1C4h (fov, aspect, -, -, near, far) or the cached matrix +2A0h; 26-28: cached view-projection
// +220h, else view source (+60h cached view / +F0h world) and projection source (+2A0h / +1C4h).
inline void TakeCamera(Snap& s, int id, u32 cam) {
    __try {
        s.a[1] = *reinterpret_cast<const u32*>(cam + 0x5c);
        s.a[2] = *reinterpret_cast<const u32*>(cam + 0x2f0);
        s.na = 3;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return; }
    const bool projCached = (s.a[2] & 8) != 0;
    const u32 proj = cam + (projCached ? 0x2a0 : 0x1c4);
    const int nproj = projCached ? 16 : 6;
    if (id == 22) Take(s, proj, nproj);
    else if (s.a[2] & 16) Take(s, cam + 0x220, 16);
    else {
        Take(s, cam + ((s.a[1] & 8) ? 0x60 : 0xf0), 16);
        TakeMore(s, proj, nproj);
    }
}
#define SHADOW_CAM(ID, NAME, PORT)                                                                               \
    void __cdecl S_##NAME(Frame* f) {                                                                            \
        CAM_EXE_ONLY(ID, 0, 0)                                                                                   \
        const u32 cam = f->ecx;                                                                                  \
        Snap sn{{cam}, 1}; TakeCamera(sn, ID, cam);                                                              \
        Env e; u32 c = 0; auto run = [&] { c = PORT; };                                                          \
        const bool ran = RunPort(run);                                                                           \
        CallExe(f, g_orig[ID], 0, 0);                                                                            \
        Done(ID, pc, e, ran, sn, false, f->eax, c);                                                              \
    }
SHADOW_CAM(22, projection, pc == 2 ? camera::projection_x87<true>(e, cam) : camera::projection_x87<false>(e, cam))
SHADOW_CAM(26, view_projection, camera::view_projection(e, cam))
SHADOW_CAM(27, inverse_view_projection, camera::inverse_view_projection(e, cam))
SHADOW_CAM(28, frustum, camera::frustum(e, cam))

// 2 TanRadians: stdcall(float) RET 4 -> st0
void __cdecl S_tan(Frame* f) {
    CAM_EXE_ONLY(2, 1, 1)
    const float x = ArgF(f, 0);
    Snap sn{{f->a[0]}, 1};
    sn.nm = 0;
    Env e;
    float c = 0;
    auto run = [&] { c = camera::tangent(x); };
    const bool ran = RunPort(run);
    CallExe(f, g_orig[2], 1, 1);
    Done(2, pc, e, ran, sn, true, Bits(St0F(f)), Bits(c));
}

// 3 Float_Max / 4 Float_Min: fastcall(float* a = ecx, float* b = edx) -> st0
#define SHADOW_MM(ID, NAME, PORTFN)                                                                              \
    void __cdecl S_##NAME(Frame* f) {                                                                            \
        CAM_EXE_ONLY(ID, 0, 1)                                                                                   \
        const u32 a = f->ecx, b = f->edx;                                                                        \
        Snap sn{{a, b}, 2}; sn.nm = 0;                                                                           \
        Env e; float c = 0;                                                                                      \
        auto run = [&] { c = PORTFN(e.rf(a), e.rf(b)); sn.a[2] = e.r32(a); sn.a[3] = e.r32(b); sn.na = 4; };     \
        const bool ran = RunPort(run);                                                                           \
        CallExe(f, g_orig[ID], 0, 1);                                                                            \
        Done(ID, pc, e, ran, sn, true, Bits(St0F(f)), Bits(c));                                                  \
    }
SHADOW_MM(3, max, camera::maximum)
SHADOW_MM(4, min, camera::minimum)

// 21 Mat4_PerspectiveFovLH: thiscall(dst, fov, aspect, near, far) RET 10h -> eax
void __cdecl S_persp(Frame* f) {
    CAM_EXE_ONLY(21, 4, 0)
    const u32 d = f->ecx;
    const float fv = ArgF(f, 0), as = ArgF(f, 1), n = ArgF(f, 2), z = ArgF(f, 3);
    Snap sn{{d, f->a[0], f->a[1], f->a[2], f->a[3]}, 5};
    sn.nm = 0;
    Env e;
    u32 c = 0;
    auto run = [&] {
        c = pc == 2 ? camera::perspective_x87<true>(e, d, fv, as, n, z) : camera::perspective_x87<false>(e, d, fv, as, n, z);
    };
    const bool ran = RunPort(run);
    CallExe(f, g_orig[21], 4, 0);
    Done(21, pc, e, ran, sn, false, f->eax, c);
}

// 24 Mat4_Multiply: thiscall(lhs, dst, rhs) RET 8 -> eax = dst
// b16_denorm 08/12: the PC24 core emulates the x87 (24-bit significand, full exponent: exact on denormal results); at PC53
// (fnstcw (cw >> 8) & 3 == 2) the PC53 core runs and the call is compared like PC24 (Stat::pc53, "pc53 core" log line).
void __cdecl S_mul(Frame* f) {
    CAM_EXE_ONLY(24, 2, 0)
    const u32 l = f->ecx, d = f->a[0], rh = f->a[1];
    CAM_OVERLAP(24, 2, Overlap(d, 64, l, 64) || Overlap(d, 64, rh, 64))
    Snap sn{{l, d, rh}, 3};
    Take(sn, l, 16);
    TakeMore(sn, rh, 16);
    Env e;
    u32 c = 0;
    auto run = [&] { c = pc == 2 ? camera::multiply_pc53(e, l, d, rh) : camera::multiply(e, l, d, rh); };
    const bool ran = RunPort(run);
    CallExe(f, g_orig[24], 2, 0);
    Done(24, pc, e, ran, sn, false, f->eax, c);
}

// entries: ret N = the exe function's own (regflow.py: 1/2/6 ret 4, 21 ret 10h, 24 ret 8, others ret)
BSPSH_ENTRY(E_copy, S_copy, 4, BSPSH_NOFLD)
BSPSH_ENTRY(E_tan, S_tan, 4, BSPSH_FLD)
BSPSH_ENTRY(E_max, S_max, 0, BSPSH_FLD)
BSPSH_ENTRY(E_min, S_min, 0, BSPSH_FLD)
BSPSH_ENTRY(E_normalize, S_normalize, 0, BSPSH_NOFLD)
BSPSH_ENTRY(E_planes, S_planes, 4, BSPSH_NOFLD)
BSPSH_ENTRY(E_persp, S_persp, 16, BSPSH_NOFLD)
BSPSH_ENTRY(E_projection, S_projection, 0, BSPSH_NOFLD)
BSPSH_ENTRY(E_affine_inverse, S_affine_inverse, 0, BSPSH_NOFLD)
BSPSH_ENTRY(E_mul, S_mul, 8, BSPSH_NOFLD)
BSPSH_ENTRY(E_inverse, S_inverse, 0, BSPSH_NOFLD)
BSPSH_ENTRY(E_view_projection, S_view_projection, 0, BSPSH_NOFLD)
BSPSH_ENTRY(E_inverse_view_projection, S_inverse_view_projection, 0, BSPSH_NOFLD)
BSPSH_ENTRY(E_frustum, S_frustum, 0, BSPSH_NOFLD)

// ---- replace bodies: Codex's thunk (..\src\camera_game32.cpp) gives the result; the other registers are set to what the
// exe function leaves, read off its disassembly (bsp_vanilla.exe = installed exe, ..\tools\regflow.py):
//   1  0x4134F0  eax = dst, ecx = src (stack arg), edx kept; no xmm.
//   2  0x412E20  ecx = bits of the float result (pop ecx of the fstp slot); eax, edx kept; no xmm.
//   3/4 0x415550 / 0x415510  eax, ecx, edx kept; xmm0 = {result, 0, 0, 0}.
//   21 0xB642F0  eax = dst, ecx = bits of TanRadians(float(fov * 0.5)) left by the child 0x412E20, edx kept;
//                xmm0 = 0 (xorps), xmm1 = {1.0f, 0, 0, 0} (last movss xmm1, [0xD7A24C]).
//   22 0xB6FCF0  eax = cam + 2A0h; edx kept. Cached ([cam+2F0h] & 8 at entry): ecx kept, no xmm. Else: ecx = cam + 1E0h
//                (arg of the last child 0x4134F0), xmm0 = 0, xmm1 = {1.0f, 0, 0, 0} (from 0xB642F0).
//   23 0xB63B30  eax = dst, ecx = 0 (rep movsd), edx kept; xmm1/xmm2/xmm0 = {dst[0Ch]/dst[0Dh]/dst[0Eh] floats, 0, 0, 0}.
//   24 0x413920  eax = dst, edx = rhs (stack args 1, 2), ecx kept; no xmm.
//   REFUSED (not computable without running the exe): 5 0x419510 and 6 0xB653F0 (CRT sqrt 0xBF7030 leaves EDX/XMM),
//   25 0xB632D0 (ECX/EDX = pivot loop state), 26 0xB70490 / 27 0xB70510 / 28 0xB70710 (children by cache flags: CRT sqrt,
//   0xB632D0, scene update 0xB6DB70; ECX can be a stack address inside the exe frame).
// review_b15b16_regs: unreproducible x87/SSE mode -> the exe original (trampoline) with the caller's registers.
bool ExeMode(int id, int mode, Frame* f, int nargs, int fpu) {
    if (mode >= 0) return false;
    if (_InterlockedIncrement(&g_st[id].exeMode) == 1)
        Log("camshadow: replace id %d runs the exe: x87/SSE mode is not PC24/PC53 round-to-nearest", id);
    CallExe(f, g_orig[id], nargs, fpu);
    return true;
}
void __cdecl R_copy(Frame* f) {
    const u32 s = f->a[0];
    f->eax = camera_copy(f->ecx, 0, s);
    f->ecx = s;
}
// x87_mode_1312: camera_tangent is float(std::tan(double)) on SSE2 and never reads the x87 precision, so PC64 (037F) is as good as
// PC24/PC53; only x87 rounding (the exe result) and MXCSR still decide. [x87] any_pc=0 = old gate (PC24/PC53 only).
int TanMode() {
    static int s_any = -1;
    if (s_any < 0) s_any = IniInt("x87", "any_pc", 1) != 0;
    if (!s_any) return X87Mode();
    unsigned short cw;
    __asm fnstcw cw
    return ((cw >> 10) & 3) != 0 || (_mm_getcsr() & 0xE040u) != 0 ? -1 : 0;
}
void __cdecl R_tan(Frame* f) {
    if (ExeMode(2, TanMode(), f, 1, 1)) return;
    const float r = camera_tangent(0, 0, ArgF(f, 0));
    f->ecx = Bits(r);
    SetSt0(f, r);
}
void __cdecl R_max(Frame* f) {
    const float r = camera_max(f->ecx, f->edx);
    SetXmmLo(f, 0, Bits(r));
    SetSt0(f, r);
}
void __cdecl R_min(Frame* f) {
    const float r = camera_min(f->ecx, f->edx);
    SetXmmLo(f, 0, Bits(r));
    SetSt0(f, r);
}
void __cdecl R_persp(Frame* f) {
    const int mode = X87Mode();
    if (ExeMode(21, mode, f, 4, 0)) return;
    guns::Game32Env e;
    const float fv = ArgF(f, 0), as = ArgF(f, 1), n = ArgF(f, 2), z = ArgF(f, 3);
    f->eax = mode == 2 ? camera::perspective_x87<true>(e, f->ecx, fv, as, n, z)
                       : camera::perspective_x87<false>(e, f->ecx, fv, as, n, z);
    f->ecx = Bits(camera_tangent(0, 0, float(double(fv) * 0.5)));
    SetXmmLo(f, 0, 0);
    SetXmmLo(f, 1, 0x3F800000u);
}
void __cdecl R_projection(Frame* f) {
    const int mode = X87Mode();
    if (ExeMode(22, mode, f, 0, 0)) return;
    guns::Game32Env e;
    const u32 cam = f->ecx;
    const bool cached = (*reinterpret_cast<const u32*>(cam + 0x2f0) & 8) != 0;
    f->eax = mode == 2 ? camera::projection_x87<true>(e, cam) : camera::projection_x87<false>(e, cam);
    if (!cached) {
        f->ecx = cam + 0x1e0;
        SetXmmLo(f, 0, 0);
        SetXmmLo(f, 1, 0x3F800000u);
    }
}
void __cdecl R_affine_inverse(Frame* f) {
    const int mode = X87Mode();
    if (ExeMode(23, mode, f, 0, 0)) return;
    guns::Game32Env e;
    const u32 d = f->ecx;
    if (g_cleanMatrices) {
        float* dst = reinterpret_cast<float*>(d);
        const float* source = reinterpret_cast<const float*>(f->edx);
        if (!EligibleControls() || !camera::clean::inverseEligible(dst, source)) {
            CallExe(f, g_orig[23], 0, 0);
            return;
        }
        CountCleanMatrix();
        if (mode == 2) camera::clean::affineInverse<true>(dst, source);
        else camera::clean::affineInverse<false>(dst, source);
        f->eax = d;
    } else {
        f->eax = mode == 2 ? camera::affine_inverse_x87<true>(e, d, f->edx) : camera::affine_inverse_x87<false>(e, d, f->edx);
    }
    f->ecx = 0;
    const u32* m = reinterpret_cast<const u32*>(d);
    SetXmmLo(f, 1, m[12]);
    SetXmmLo(f, 2, m[13]);
    SetXmmLo(f, 0, m[14]);
}
void __cdecl R_mul(Frame* f) {   // b16_denorm: core by the caller's precision (other modes: exe)
    const int mode = X87Mode();
    if (ExeMode(24, mode, f, 2, 0)) return;
    if (g_cleanMatrices) {
        const float* left = reinterpret_cast<const float*>(f->ecx);
        float* dst = reinterpret_cast<float*>(f->a[0]);
        const float* right = reinterpret_cast<const float*>(f->a[1]);
        if (!EligibleControls() || !camera::clean::multiplyEligible(left, dst, right)) {
            CallExe(f, g_orig[24], 2, 0);
            return;
        }
        CountCleanMatrix();
        if (mode == 2) camera::clean::multiply<true>(left, dst, right);
        else camera::clean::multiply<false>(left, dst, right);
        f->eax = f->a[0];
    } else {
        f->eax = (mode == 2 ? camera_multiply_pc53 : camera_multiply)(f->ecx, 0, f->a[0], f->a[1]);
    }
    f->edx = f->a[1];
}
BSPSH_ENTRY(RE_copy, R_copy, 4, BSPSH_NOFLD)
BSPSH_ENTRY(RE_tan, R_tan, 4, BSPSH_FLD)
BSPSH_ENTRY(RE_max, R_max, 0, BSPSH_FLD)
BSPSH_ENTRY(RE_min, R_min, 0, BSPSH_FLD)
BSPSH_ENTRY(RE_persp, R_persp, 16, BSPSH_NOFLD)
BSPSH_ENTRY(RE_projection, R_projection, 0, BSPSH_NOFLD)
BSPSH_ENTRY(RE_affine_inverse, R_affine_inverse, 0, BSPSH_NOFLD)
BSPSH_ENTRY(RE_mul, R_mul, 8, BSPSH_NOFLD)

struct Site {
    int id;
    uintptr_t addr;
    uint8_t n;
    uint8_t orig[8];
    const void* wrap;   // shadow entry (naked)
    const void* thunk;  // replace entry (naked, around Codex's thunk); nullptr = replace refused for this id
    const char* name;
};
// prologue bytes checked against bsp_vanilla.exe + installed exe (..\tools\check_prologue.py, 08/12)
const Site kSites[] = {
    {1, 0x4134F0, 6, {0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04}, (const void*)&E_copy, (const void*)&RE_copy, "Mat4_CopyForward"},
    {2, 0x412E20, 5, {0x51, 0xD9, 0x44, 0x24, 0x08}, (const void*)&E_tan, (const void*)&RE_tan, "TanRadians"},
    {3, 0x415550, 5, {0x83, 0xEC, 0x08, 0xD9, 0x01}, (const void*)&E_max, (const void*)&RE_max, "Float_Max"},
    {4, 0x415510, 5, {0x83, 0xEC, 0x08, 0xD9, 0x01}, (const void*)&E_min, (const void*)&RE_min, "Float_Min"},
    {5, 0x419510, 5, {0x51, 0x56, 0x57, 0x8B, 0xF2}, (const void*)&E_normalize, nullptr, "Vec3_Normalize"},
    {6, 0xB653F0, 6, {0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00}, (const void*)&E_planes, nullptr, "Frustum_ExtractSixNormalizedPlanes"},
    {21, 0xB642F0, 5, {0xD9, 0x44, 0x24, 0x04, 0x56}, (const void*)&E_persp, (const void*)&RE_persp, "Mat4_PerspectiveFovLH"},
    {22, 0xB6FCF0, 6, {0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1}, (const void*)&E_projection, (const void*)&RE_projection, "Camera_GetProjection"},
    {23, 0xB63B30, 6, {0x83, 0xEC, 0x34, 0x56, 0x8B, 0xC1}, (const void*)&E_affine_inverse, (const void*)&RE_affine_inverse, "Mat4_InvertOrthogonalAxes"},
    {24, 0x413920, 7, {0x83, 0xEC, 0x40, 0x8B, 0x54, 0x24, 0x48}, (const void*)&E_mul, (const void*)&RE_mul, "Mat4_Multiply"},
    {25, 0xB632D0, 6, {0x81, 0xEC, 0xB0, 0x00, 0x00, 0x00}, (const void*)&E_inverse, nullptr, "Mat4_Invert"},
    {26, 0xB70490, 6, {0x81, 0xEC, 0x80, 0x00, 0x00, 0x00}, (const void*)&E_view_projection, nullptr, "Camera_GetViewProjection"},
    {27, 0xB70510, 6, {0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1}, (const void*)&E_inverse_view_projection, nullptr, "Camera_GetInverseViewProjection"},
    {28, 0xB70710, 6, {0x83, 0xEC, 0x60, 0x56, 0x8B, 0xF1}, (const void*)&E_frustum, nullptr, "Camera_GetFrustum"},
};

const char* Why(int id) {
    switch (id) {
    case 20: return "ShadowMap_UpdateViewFromCamera 0xA8F3B0 calls children that write state (ref counts, 0xB71990, 0xA8EA20)";
    case 29: return "Renderer_PrepareCamera 0xB285A0 calls renderer state setters 0xB24460 / 0xB23E50";
    default: return "no B16 function with this dispatch ID";
    }
}
}  // namespace

void Install() {
    g_tag = "CAMSHADOW";
    char sm[32] = {}, rm[32] = {};
    g_cleanMatrices = IniInt("clean_cpp", "camera_matrices", 0);
    IniString("camshadow", "shadow_mask", "1FE0007E", sm, sizeof sm);
    IniString("camshadow", "replace_mask", "0", rm, sizeof rm);
    const unsigned long shadow = strtoul(sm, nullptr, 16), replace = strtoul(rm, nullptr, 16);
    g_reportS = IniInt("camshadow", "report_s", 10);
    if (g_reportS < 1) g_reportS = 1;
    const int every = IniInt("camshadow", "every", 1);
    g_overlapCmp = IniInt("camshadow", "overlap", 0);
    unsigned long known = 0;
    for (const Site& s : kSites) known |= 1ul << s.id;
    for (int id = 0; id < kMaxId; ++id)
        if (((shadow | replace) >> id & 1ul) && !(known >> id & 1ul)) Log("camshadow: id %d skipped: %s", id, Why(id));
    int a = 0, r = 0, bad = 0;
    for (const Site& s : kSites) {
        const bool rep = (replace >> s.id) & 1ul, sh = (shadow >> s.id) & 1ul;
        if (!rep && !sh) continue;
        char key[16], name[80];
        wsprintfA(key, "every_%d", s.id);
        g_st[s.id].name = s.name;
        g_st[s.id].every = IniInt("camshadow", key, every);
        g_st[s.id].pc53 = s.id >= 21 && s.id <= 24;   // these have a PC53 core: PC53 calls are scored like PC24
        if (rep && !s.thunk) {
            Log("camshadow: replace refused for id %d %s: the registers the exe leaves are not computable (children)%s",
                s.id, s.name, sh ? " - shadow instead" : "");
            ++bad;
            if (!sh) continue;
        }
        if (memcmp(reinterpret_cast<const void*>(s.addr), s.orig, s.n) != 0) {
            Log("camshadow: id %d %s: bytes at %08X are not the original - skipped", s.id, s.name, unsigned(s.addr));
            ++bad;
            continue;
        }
        void* t = Trampoline(s.addr, s.orig, s.n);
        if (!t) { Log("camshadow: trampoline alloc failed for id %d", s.id); ++bad; continue; }
        g_orig[s.id] = t;                                  // before the jmp goes in
        if (rep && s.thunk) {   // the trampoline stays for the X87Mode fallback
            wsprintfA(name, "camshadow replace id %d %s", s.id, s.name);
            if (HookJmp(name, s.addr, s.orig, s.n, s.thunk)) ++r;
            else { g_orig[s.id] = nullptr; ++bad; }
            continue;
        }
        wsprintfA(name, "camshadow id %d %s", s.id, s.name);
        if (HookJmpCounted(name, s.addr, s.orig, s.n, s.wrap, &g_st[s.id].seq)) ++a;
        else { g_orig[s.id] = nullptr; ++bad; }
    }
    if (a) CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
    Log("camshadow: B16 shadow %d site(s), replace %d, failed %d (shadow_mask %s, replace_mask %s, every %d, overlap %d, report %d s)",
        a, r, bad, sm, rm, every, g_overlapCmp, g_reportS);
}
}  // namespace ultra::camshadow
