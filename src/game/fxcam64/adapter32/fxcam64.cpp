// [fxcam64] FXCAM64 (claude2 b15b16_bit64, 09/12/2026): B15 particle track logic and B16 camera matrix chain on the 64-bit
// worker bsp_logic64.exe (ops 0x340..0x344, ..\include\lg_fxcam64.h). Rendering is not touched (vertex writes, buffers, D3D
// state stay in the exe / r4host). CHUA THU trong game.
//   bsp_ultra.ini
//   [fxcam64]
//   enabled=0
//   fx=1             ; B15: pre-hook ParticleContainer_BuildGeometry 0xB05550 (once per container per frame) -> every track
//                    ; sample its particles will ask = ONE worker round trip; hooks 0xAFFD20 / 0xAFFCB0 / 0xAFFA70 /
//                    ; 0xAFFAE0 (B15 ids 2-5) answer from it. Takes over [fxshadow] replace ids 2-5.
//   cam=1            ; B16: pre-hook Camera_GetViewProjection 0xB70490: a dirty camera's view / projection / view-projection
//                    ; chain = ONE round trip; hooks 0xB63B30 / 0xB642F0 / 0xB6FCF0 / 0x413920 (B16 ids 23, 21, 22, 24)
//                    ; answer from it. Takes over [camshadow] replace ids 21-24.
//   min_batch=4      ; fewer track samples in a container: no round trip (the hooks compute in the DLL, same bits)
//   max_items=2048   ; track samples per container (more: the rest is computed in the DLL)
//   check_every=256  ; 1 answer in N: the exe function runs instead (trampoline, caller's registers) and its result is
//                    ; compared with the worker's; the game gets the exe's. 0 = never
//   fallback=1       ; a difference -> that half (fx / cam) stops asking the worker for the rest of the process
//   budget_us=300    ; wait for the worker; later -> no answers, the hooks compute in the DLL (same bits)
//   spin_us=200      ; worker spin before it sleeps on its event
//   worker=          ; default bsp_logic64.exe next to the game exe
//   report_s=60
//   capture=0        ; N > 0: the first N batches (request + the DLL's own answers) -> bsp_fxcam64_cap.bin in the working
//                    ; directory (test\fxcam64_test.exe run <worker> <file> replays it: 32 vs 64)
//
// Why it stays bit-exact (offline tests: ..\HOOK_NOTES.md section 4):
// - A worker answer is used only when the hook sees EXACTLY the inputs the answer was computed from, compared at the call:
//   track functions: same track object, fn, t bits, x87 precision, the walk stops at the same key AND the key's 20/28 bytes
//   are unchanged; matrix functions: same precision and the same 64 / 128 input bytes (params for the projection), no
//   overlap of destination and source. Anything else (no answer, other inputs, other mode) -> the DLL port, as [fxshadow] /
//   [camshadow] replace.
// - The worker runs the same port (curve_x87 / affine_inverse_x87 / perspective_x87 / multiply_x87, PC24 or PC53 by the
//   caller's fnstcw) on a copy of those bytes. IEEE + - * / only; TanRadians (CRT tan) is computed here and sent.
// - Registers: the hooks leave what the exe leaves, exactly as the [fxshadow] / [camshadow] replace bodies (b15b16_regs
//   tables copied below). The pre-hooks keep every register and jump to the original prologue.
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "ultra.h"
#include "lg_client.h"
#include "lg_fxcam64.h"
#include "../../camera/include/inverse_candidate.h"
#include "../../camera/include/matrix_eligibility.h"
#include "shadow_env.h"   // MOD\migrate\b16_camera\hook (read only): Frame, BSPSH_ENTRY, CallExe, Trampoline, X87Mode ...

namespace ultra::fxcam64 {
namespace {
using namespace bspshadow;
using u32 = uint32_t;
static_assert(sizeof(void*) == 4, "fxcam64 hooks exe code: 32-bit DLL only");

// ------------------------------------------------------------------------------------------------ config + counters
bool g_cleanMatrices;
volatile long g_cleanLocalMatrices;
bool CleanMatrixControls() {
    unsigned short control;
    __asm fnstcw control
    return camera::clean::matrixControlsEligible(control, _mm_getcsr());
}
void CountLocalMatrix() {
    if (InterlockedIncrement(&g_cleanLocalMatrices) == 1)
        Log("fxcam64: clean_cpp camera_matrices first local call");
}
bool g_fxOn, g_camOn;              // halves on (fallback clears them)
int g_minBatch = 4, g_maxItems = 2048, g_fallback = 1, g_reportS = 60, g_capture = 0;
long g_checkEvery = 256;
double g_budget = 300;
lg::Client g_cl;
bool g_clOk;
SRWLOCK g_clLock = SRWLOCK_INIT;
u32 g_tick;
void* g_orig[32];                  // trampolines: track ids 2-5, matrix ids 21-24
void* g_preFx;                     // trampoline of 0xB05550
void* g_preCam;                    // trampoline of 0xB70490

struct Ctr { volatile long long v; };
inline void Inc(Ctr& c, long long n = 1) { InterlockedExchangeAdd64(&c.v, n); }
struct IdStat { Ctr calls, hits, local, checks, checkDiff, exeMode, noSlot, stale; };   // noSlot / stale: DLL calls with a prefetch on the thread
void (*g_missHook)(int id, u32 self, u32 tBits, int pc, bool stale);   // test only
IdStat g_id[32];
Ctr c_fxPre, c_fxBatch, c_fxItems, c_fxAnswered, c_fxSmall, c_fxTrunc, c_fxNoAns, c_fxFault, c_fxSkip;
Ctr c_camPre, c_camCached, c_camScene, c_camBatch, c_camAnswered, c_camNoAns, c_camSkip;
Ctr c_busy, c_deep;

// ------------------------------------------------------------------------------------------------ capture file
CRITICAL_SECTION g_capCs;
FILE* g_cap;
long g_capLeft;
// record: u16 op, u16 0, u32 count, then count x request, then count x the DLL's answer (u32 bits / CamChainRes)
void Capture(uint16_t op, const void* req, u32 reqBytes, u32 count, const void* res, u32 resBytes) {
    if (!g_cap) return;
    EnterCriticalSection(&g_capCs);
    if (g_cap && g_capLeft > 0) {
        const uint16_t hdr[2] = {op, 0};
        fwrite(hdr, 4, 1, g_cap);
        fwrite(&count, 4, 1, g_cap);
        fwrite(req, 1, reqBytes, g_cap);
        fwrite(res, 1, resBytes, g_cap);
        if (--g_capLeft == 0) { fclose(g_cap); g_cap = nullptr; Log("fxcam64: capture done"); }
    }
    LeaveCriticalSection(&g_capCs);
}

// ------------------------------------------------------------------------------------------------ worker round trip
// One tick = one request record + its answer. false: busy (another thread on the channel), worker not healthy, ring full,
// later than budget_us, malformed answer -> caller computes nothing remotely (the hooks use the DLL port).
bool Remote(uint16_t op, const void* req, u32 reqBytes, u32 count, uint16_t resOp, void* res, u32 resBytes) {
    if (!g_clOk) return false;
    if (!TryAcquireSRWLockExclusive(&g_clLock)) { Inc(c_busy); return false; }
    g_cl.Drain([](const lg::LgRec*) {});   // late answers of an earlier timed-out tick: dropped
    const u32 tick = ++g_tick;
    bool got = false;
    if (g_cl.BeginTick(tick, 0.0) && g_cl.Post(op, req, reqBytes, count) && g_cl.EndTick() && g_cl.WaitDone(tick, g_budget)) {
        g_cl.Drain([&](const lg::LgRec* r) {
            if (r->op == resOp && r->tick == tick && r->count == count && r->size >= sizeof(lg::LgRec) + resBytes) {
                memcpy(res, r + 1, resBytes);
                got = true;
            }
        });
        got = got && g_cl.TickOk(tick);
    }
    ReleaseSRWLockExclusive(&g_clLock);
    return got;
}

// ================================================================================================ B15: track samples
// Memo of one thread (the thread that runs 0xB05550 runs its emit calls right after, same thread). Slot valid while
// slot.gen == gen; a new container prefetch bumps gen (no clear). Open addressing, 16 probes.
constexpr u32 kFxSlots = 4096, kFxMaxItems = 2048;
struct FxSlot {
    u32 gen, self, key, tBits, res;
    uint8_t fn, pc, ok, _p;
    u32 kb[7];
};
struct FxTls {
    u32 gen;
    u32 n;
    FxSlot slot[kFxSlots];
    lg::FxCurveItem item[kFxMaxItems];
    u32 itemSlot[kFxMaxItems];
    u32 res[kFxMaxItems];
};
thread_local FxTls* t_fx;

inline u32 FxHash(u32 self, u32 tb, u32 fnpc) {
    u32 h = self * 0x9E3779B1u ^ (tb + 0x7F4A7C15u) * 0x85EBCA77u ^ fnpc * 0xC2B2AE3Du;
    return h ^ (h >> 15);
}
// insert = true: returns the matching slot or a fresh one (gen set, ok = 0); nullptr = table crowded
FxSlot* FxFind(FxTls* T, u32 self, int fn, int pc, u32 tb, bool insert, bool* fresh = nullptr) {
    const u32 h = FxHash(self, tb, u32(fn * 4 + pc));
    for (u32 i = 0; i < 16; ++i) {
        FxSlot* s = &T->slot[(h + i) & (kFxSlots - 1)];
        if (s->gen != T->gen) {
            if (!insert) return nullptr;
            s->gen = T->gen; s->self = self; s->tBits = tb; s->fn = uint8_t(fn); s->pc = uint8_t(pc); s->ok = 0;
            if (fresh) *fresh = true;
            return s;
        }
        if (s->self == self && s->tBits == tb && s->fn == fn && s->pc == pc) return s;
    }
    return nullptr;
}

u32 KeyAt(u32 self, float t, u32 stride) {   // the exe's walk (unbounded, as 0xAFFD20 ...)
    u32 k = *reinterpret_cast<const u32*>(self + 4);
    while (t > *reinterpret_cast<const float*>(k + 4)) k += stride;
    return k;
}

// t of one particle, as 0xB05550 (0xB056B1..0xB056D9) and 0xB0C8B0 (0xB0C8C3..0xB0C8FB) compute it at the caller's
// precision: fld [p+40h]; fmul qword 100.0; fdiv [p+44h]; fstp dword; > 100.0 -> 100.0f (unordered keeps t).
template <bool Pc53>
float ParticleT(float age, float life) {
    const auto q = [](double v) { return lgfx_guns::x87_round<Pc53>(v); };
    float t = float(q(q(double(age) * 100.0) / double(life)));
    if (t > 100.0f) t = 100.0f;
    return t;
}

// The tracks one particle's emit asks (ParticleSprite_EmitQuad 0xB09510 / ParticleAxial_EmitQuad 0xB06B10, read off
// ..\..\..\..\migrate\b15_particles\src\particles_core.h emit_quad + advance_frame, Codex: 3000/3000 vs exe):
//   sprite: 84h I, 2Ch/30h/34h I (motion), 48h I if [def+48h], 5Ch I (advance, if byte [def+4Ch]), 38h V, 88h V, 3Ch/40h/44h V
//   axial:  2Ch/30h/34h I, 5Ch I (advance), 38h V, 3Ch/40h/44h V, 2Ch/30h/34h V if byte [def+80h], 8Ch/90h V
// (I = integral: fn 2 linear / 3 cubic; V = value: fn 4 / 5; track type [tr+0Ah] 0 = constant, no call). Over-prediction
// only costs an unused answer; a missed one is computed in the DLL.
struct FxGather {
    FxTls* T;
    int pc;
    u32 n, max;
    bool trunc;
    void Add(u32 tr, bool integral, float t) {
        if (!tr) return;
        const uint16_t type = *reinterpret_cast<const uint16_t*>(tr + 10);
        if (!type) return;
        const int fn = integral ? (type == 1 ? 2 : 3) : (type == 1 ? 4 : 5);
        const u32 stride = type == 1 ? 20u : 28u;
        const u32 tb = lg::FxB(t);
        bool fresh = false;
        FxSlot* s = FxFind(T, tr, fn, pc, tb, true, &fresh);
        if (!s || !fresh) { if (!s) trunc = true; return; }   // crowded, or already asked in this batch
        if (n >= max) { s->gen = 0; trunc = true; return; }
        u32 k = *reinterpret_cast<const u32*>(tr + 4);
        for (int i = 0; t > *reinterpret_cast<const float*>(k + 4); ++i) {
            if (i >= 4096) { s->gen = 0; return; }   // the exe walks unbounded; a runaway walk here is just not prefetched
            k += stride;
        }
        s->key = k;
        memcpy(s->kb, reinterpret_cast<const void*>(k), stride);
        lg::FxCurveItem& it = T->item[n];
        memset(&it, 0, sizeof it);
        it.fn = uint8_t(fn); it.pc = uint8_t(pc); it.stride = uint16_t(stride); it.tBits = tb;
        memcpy(it.key.w, s->kb, stride);
        T->itemSlot[n++] = u32(s - T->slot);
    }
};
// SEH: the container / particles / definitions are read like 0xB05550 reads them; a fault drops the batch.
bool GatherContainer(FxGather& g, u32 c) {
    __try {
        if (!*reinterpret_cast<const u32*>(c + 0x18)) return true;
        const u32 x = *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(c + 8) + 0xC);
        if (!*reinterpret_cast<const uint8_t*>(x + 0x2C)) return true;
        const int count = *reinterpret_cast<const int*>(c + 0x1C);
        const u32 list = *reinterpret_cast<const u32*>(c + 0xC), parts = *reinterpret_cast<const u32*>(c + 0x14);
        for (int i = 0; i < count; ++i) {
            const u32 p = parts + 0x6Cu * *reinterpret_cast<const uint16_t*>(list + 8u * u32(i));
            const float age = *reinterpret_cast<const float*>(p + 0x40), life = *reinterpret_cast<const float*>(p + 0x44);
            const float t = g.pc == 2 ? ParticleT<true>(age, life) : ParticleT<false>(age, life);
            const u32 def = *reinterpret_cast<const u32*>(p + 0x64);
            const u32 emit = *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(def) + 0x28);
            const bool sprite = emit == 0xB09510;
            if (!sprite && emit != 0xB06B10) continue;   // another emitter class: its calls are computed in the DLL
            const auto tr = [&](u32 off) { return *reinterpret_cast<const u32*>(def + off); };
            if (sprite) g.Add(tr(0x84), true, t);
            g.Add(tr(0x2C), true, t); g.Add(tr(0x30), true, t); g.Add(tr(0x34), true, t);
            if (sprite && tr(0x48)) g.Add(tr(0x48), true, t);
            if (*reinterpret_cast<const uint8_t*>(def + 0x4C)) g.Add(tr(0x5C), true, t);
            g.Add(tr(0x38), false, t);
            if (sprite) g.Add(tr(0x88), false, t);
            g.Add(tr(0x3C), false, t); g.Add(tr(0x40), false, t); g.Add(tr(0x44), false, t);
            if (!sprite) {
                if (*reinterpret_cast<const uint8_t*>(def + 0x80)) { g.Add(tr(0x2C), false, t); g.Add(tr(0x30), false, t); g.Add(tr(0x34), false, t); }
                g.Add(tr(0x8C), false, t); g.Add(tr(0x90), false, t);
            }
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// pre-hook body: the container 0xB05550 is about to build (ECX). Never changes game memory.
void __cdecl FxPre(u32 c) {
    if (!g_fxOn) return;
    Inc(c_fxPre);
    const int mode = X87Mode();
    if (mode < 0) { Inc(c_fxSkip); return; }
    if (X87Used() > kPortX87) { Inc(c_deep); return; }
    FxTls* T = t_fx;
    if (!T) {
        T = static_cast<FxTls*>(VirtualAlloc(nullptr, sizeof(FxTls), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
        if (!T) return;
        t_fx = T;
    }
    ++T->gen;
    if (T->gen == 0) ++T->gen;   // gen 0 = never valid
    FxGather g{T, mode, 0, u32(g_maxItems) < kFxMaxItems ? u32(g_maxItems) : kFxMaxItems, false};
    if (!GatherContainer(g, c)) { Inc(c_fxFault); ++T->gen; return; }
    if (g.trunc) Inc(c_fxTrunc);
    T->n = g.n;
    if (g.n < u32(g_minBatch)) { Inc(c_fxSmall); ++T->gen; return; }   // nothing valid: the hooks compute
    Inc(c_fxBatch);
    Inc(c_fxItems, g.n);
    if (!Remote(lg::OP_FX_CURVE_IN, T->item, g.n * u32(sizeof(lg::FxCurveItem)), g.n, lg::OP_FX_CURVE_OUT, T->res, g.n * 4u)) {
        Inc(c_fxNoAns);
        ++T->gen;
        return;
    }
    Inc(c_fxAnswered);
    for (u32 i = 0; i < g.n; ++i) {
        FxSlot& s = T->slot[T->itemSlot[i]];
        s.res = T->res[i];
        s.ok = 1;
    }
    if (g_cap) {   // the DLL's own answers next to the request (test: worker vs these)
        if (u32* mine = static_cast<u32*>(HeapAlloc(GetProcessHeap(), 0, g.n * 4u))) {
            for (u32 i = 0; i < g.n; ++i) mine[i] = lg::FxCurveEval(T->item[i]);
            Capture(lg::OP_FX_CURVE_IN, T->item, g.n * u32(sizeof(lg::FxCurveItem)), g.n, mine, g.n * 4u);
            HeapFree(GetProcessHeap(), 0, mine);
        }
    }
}

void DisableFx(const char* why, int id, u32 self, float t, u32 a, u32 b) {
    if (!g_fallback) return;
    if (g_fxOn) {
        g_fxOn = false;
        Log("fxcam64 fx: id %d track %08X t %08X: %s (exe %08X, worker %08X) - fx64 OFF for the rest of the process", id, self,
            lg::FxB(t), why, a, b);
    }
}

// Track hooks, ids 2-5: thiscall(track, t) RET 4 -> st0. Registers as [fxshadow] replace (b15b16_regs, regflow.py):
//   2/3 0xAFFD20 / 0xAFFCB0  ecx = key found; eax, edx kept.
//   4/5 0xAFFA70 / 0xAFFAE0  ecx = same key; AH = lahf after fucompi(key start, t): 02 + ZF 40 + PF 04 + CF 01
//               (unordered 47, equal 42, start < t 03, else 02); AL, upper EAX and EDX kept. No xmm written. ST0 = result.
template <int ID>
void R_curve(Frame* f) {
    IdStat& st = g_id[ID];
    Inc(st.calls);
    const int mode = X87Mode();
    if (mode < 0) {   // unreproducible x87/SSE mode -> the exe original with the caller's registers
        if (InterlockedIncrement64(&st.exeMode.v) == 1)
            Log("fxcam64: id %d runs the exe: x87/SSE mode is not PC24/PC53 round-to-nearest", ID);
        CallExe(f, g_orig[ID], 1, 1);
        return;
    }
    constexpr u32 stride = ID == 3 || ID == 5 ? 28u : 20u;
    const u32 self = f->ecx;
    const float t = ArgF(f, 0);
    const u32 k = KeyAt(self, t, stride);
    float r = 0;
    bool have = false;
    if (FxTls* T = t_fx) {
        FxSlot* s = FxFind(T, self, ID, mode, lg::FxB(t), false);
        if (!s || !s->ok) Inc(st.noSlot);
        else if (s->key != k || memcmp(reinterpret_cast<const void*>(k), s->kb, stride)) Inc(st.stale);
        if (g_missHook && (!s || !s->ok || s->key != k)) g_missHook(ID, self, lg::FxB(t), mode, s && s->ok);
        if (s) {
            if (s->ok && s->key == k && !memcmp(reinterpret_cast<const void*>(k), s->kb, stride)) {
                if (g_checkEvery > 0 && InterlockedIncrement64(&st.checks.v) % g_checkEvery == 0) {
                    CallExe(f, g_orig[ID], 1, 1);   // the game gets the exe's registers and result
                    const u32 exe = Bits(St0F(f));
                    if (exe != s->res && !(IsNan(exe) && IsNan(s->res))) {
                        Inc(st.checkDiff);
                        DisableFx("worker answer differs from the exe", ID, self, t, exe, s->res);
                    }
                    return;
                }
                r = lg::FxF(s->res);
                have = true;
            }
        }
    }
    if (have) Inc(st.hits);
    else {
        Inc(st.local);
        lgfx_guns::Game32Env e;
        r = mode == 2 ? lgfx_guns::curve_x87<ID, true>(e, self, t) : lgfx_guns::curve_x87<ID, false>(e, self, t);
    }
    if constexpr (ID == 4 || ID == 5) {
        const float s0 = *reinterpret_cast<const float*>(k);
        const u32 ah = (s0 != s0 || t != t) ? 0x47u : s0 == t ? 0x42u : s0 < t ? 0x03u : 0x02u;
        f->eax = (f->eax & 0xFFFF00FFu) | (ah << 8);
    }
    f->ecx = k;
    SetSt0(f, r);
}
void __cdecl R_curve2(Frame* f) { R_curve<2>(f); }   // inline asm cannot call a template instance
void __cdecl R_curve3(Frame* f) { R_curve<3>(f); }
void __cdecl R_curve4(Frame* f) { R_curve<4>(f); }
void __cdecl R_curve5(Frame* f) { R_curve<5>(f); }
BSPSH_ENTRY(RE_curve2, R_curve2, 4, BSPSH_FLD)
BSPSH_ENTRY(RE_curve3, R_curve3, 4, BSPSH_FLD)
BSPSH_ENTRY(RE_curve4, R_curve4, 4, BSPSH_FLD)
BSPSH_ENTRY(RE_curve5, R_curve5, 4, BSPSH_FLD)

// ================================================================================================ B16: camera chain
// Memo of one thread: the last 4 chains (3 answers each). Kinds: 21 = perspective by params, 23 = affine inverse by the
// 64 source bytes, 24 = multiply by lhs + rhs bytes.
struct CamSlot {
    u32 kind, pc, ok, _p;
    u32 in1[16], in2[16], out[16];
};
struct CamTls {
    CamSlot s[12];
    u32 next;
};
thread_local CamTls* t_cam;

CamSlot* CamPut(CamTls* T, u32 kind, u32 pc) {
    CamSlot* s = &T->s[T->next++ % 12];
    memset(s, 0, sizeof *s);
    s->kind = kind; s->pc = pc;
    return s;
}
// in2 == nullptr: kind 23 / 21 (n1 dwords of in1 compared)
const CamSlot* CamFind(u32 kind, u32 pc, const void* in1, u32 n1, const void* in2) {
    CamTls* T = t_cam;
    if (!T) return nullptr;
    for (const CamSlot& s : T->s)
        if (s.ok && s.kind == kind && s.pc == pc && !memcmp(s.in1, in1, 4 * n1) && (!in2 || !memcmp(s.in2, in2, 64))) return &s;
    return nullptr;
}

// Read the camera like 0xB70490 is about to; false = nothing to prefetch (cached, scene update pending, fault).
bool CamGather(u32 cam, int pc, lg::CamChainReq& q) {
    __try {
        const u32 f2f0 = *reinterpret_cast<const u32*>(cam + 0x2F0);
        if (f2f0 & 0x10) { Inc(c_camCached); return false; }   // 0xB70499: cached view-projection
        const u32 f5c = *reinterpret_cast<const u32*>(cam + 0x5C);
        memset(&q, 0, sizeof q);
        q.pc = u32(pc);
        if (f5c & 8) memcpy(q.view.m, reinterpret_cast<const void*>(cam + 0x60), 64);
        else if (f5c & 2) { q.flags |= lg::CAM_F_WORLD; memcpy(q.view.m, reinterpret_cast<const void*>(cam + 0xF0), 64); }
        else { Inc(c_camScene); return false; }   // 0xB704AD calls the scene update 0xB6DB70 first: world not known yet
        if (f2f0 & 8) memcpy(q.proj.m, reinterpret_cast<const void*>(cam + 0x2A0), 64);
        else {
            q.flags |= lg::CAM_F_PERSP;
            const u32 offs[4] = {0x1C4, 0x1C8, 0x1D4, 0x1D8};
            for (int i = 0; i < 4; ++i) q.params[i] = *reinterpret_cast<const u32*>(cam + offs[i]);
            const float fov = lg::FxF(q.params[0]);
            const double h = pc == 2 ? lgfx_camera::x87_round<true>(double(fov) * 0.5) : lgfx_camera::x87_round<false>(double(fov) * 0.5);
            q.tanBits = lg::FxB(lgfx_camera::tangent(float(h)));   // = perspective_x87's own TanRadians call
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void __cdecl CamPre(u32 cam) {
    if (!g_camOn) return;
    Inc(c_camPre);
    const int mode = X87Mode();
    if (mode < 0) { Inc(c_camSkip); return; }
    if (X87Used() > kPortX87) { Inc(c_deep); return; }
    lg::CamChainReq q;
    if (!CamGather(cam, mode, q)) return;
    if (g_cleanMatrices && CleanMatrixControls()) q.flags |= lg::CAM_F_CLEAN;
    CamTls* T = t_cam;
    if (!T) {
        T = static_cast<CamTls*>(VirtualAlloc(nullptr, sizeof(CamTls), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
        if (!T) return;
        t_cam = T;
    }
    Inc(c_camBatch);
    lg::CamChainRes r;
    if (!Remote(lg::OP_CAM_CHAIN_IN, &q, sizeof q, 1, lg::OP_CAM_CHAIN_OUT, &r, sizeof r) || !(r.flags & 0x80000000u) ||
        (r.flags & 7u) != q.flags) {
        Inc(c_camNoAns);
        return;
    }
    Inc(c_camAnswered);
    if (q.flags & lg::CAM_F_WORLD) {
        CamSlot* s = CamPut(T, 23, q.pc);
        memcpy(s->in1, q.view.m, 64); memcpy(s->out, r.view.m, 64); s->ok = 1;
    }
    if (q.flags & lg::CAM_F_PERSP) {
        CamSlot* s = CamPut(T, 21, q.pc);
        memcpy(s->in1, q.params, 16); memcpy(s->out, r.proj.m, 64); s->ok = 1;
    }
    CamSlot* s = CamPut(T, 24, q.pc);
    memcpy(s->in1, r.view.m, 64); memcpy(s->in2, r.proj.m, 64); memcpy(s->out, r.vp.m, 64); s->ok = 1;
    if (g_cap) {
        lg::CamChainRes mine;
        lg::CamChainEval(q, mine);
        Capture(lg::OP_CAM_CHAIN_IN, &q, sizeof q, 1, &mine, sizeof mine);
    }
}

void DisableCam(int id, u32 at) {
    if (!g_fallback) return;
    if (g_camOn) {
        g_camOn = false;
        Log("fxcam64 cam: id %d: worker answer at %08X differs from the exe - cam64 OFF for the rest of the process", id, at);
    }
}
// check: 1 answer in N -> the exe runs (caller's registers), its written bytes are compared with the answer
bool CamCheck(int id) { return g_checkEvery > 0 && InterlockedIncrement64(&g_id[id].checks.v) % g_checkEvery == 0; }
void CamCheckBytes(int id, u32 at, const u32* want) {
    if (memcmp(reinterpret_cast<const void*>(at), want, 64)) { Inc(g_id[id].checkDiff); DisableCam(id, at); }
}
bool ExeMode(int id, int mode, Frame* f, int nargs, int fpu) {
    if (mode >= 0) return false;
    if (InterlockedIncrement64(&g_id[id].exeMode.v) == 1)
        Log("fxcam64: id %d runs the exe: x87/SSE mode is not PC24/PC53 round-to-nearest", id);
    CallExe(f, g_orig[id], nargs, fpu);
    return true;
}

// Registers as [camshadow] replace (b15b16_regs, regflow.py on bsp_vanilla.exe):
//   21 0xB642F0  eax = dst, ecx = bits of TanRadians(float(fov * 0.5)), edx kept; xmm0 = 0, xmm1 = {1.0f, 0, 0, 0}.
//   22 0xB6FCF0  eax = cam + 2A0h; edx kept. Cached ([cam+2F0h] & 8): ecx kept, no xmm. Else: ecx = cam + 1E0h,
//                xmm0 = 0, xmm1 = {1.0f, 0, 0, 0}.
//   23 0xB63B30  eax = dst, ecx = 0, edx kept; xmm1/xmm2/xmm0 = {dst[0Ch]/dst[0Dh]/dst[0Eh], 0, 0, 0}.
//   24 0x413920  eax = dst, edx = rhs, ecx kept; no xmm.
void __cdecl R_persp(Frame* f) {
    Inc(g_id[21].calls);
    const int mode = X87Mode();
    if (ExeMode(21, mode, f, 4, 0)) return;
    const u32 d = f->ecx;
    const float fv = ArgF(f, 0), as = ArgF(f, 1), n = ArgF(f, 2), z = ArgF(f, 3);
    const CamSlot* s = CamFind(21, u32(mode), f->a, 4, nullptr);
    if (s && CamCheck(21)) { CallExe(f, g_orig[21], 4, 0); CamCheckBytes(21, d, s->out); return; }
    if (s) { memcpy(reinterpret_cast<void*>(d), s->out, 64); Inc(g_id[21].hits); f->eax = d; }
    else {
        Inc(g_id[21].local);
        lgfx_guns::Game32Env e;
        f->eax = mode == 2 ? lgfx_camera::perspective_x87<true>(e, d, fv, as, n, z) : lgfx_camera::perspective_x87<false>(e, d, fv, as, n, z);
    }
    f->ecx = Bits(lgfx_camera::tangent(float(double(fv) * 0.5)));
    SetXmmLo(f, 0, 0);
    SetXmmLo(f, 1, 0x3F800000u);
}
void __cdecl R_projection(Frame* f) {
    Inc(g_id[22].calls);
    const int mode = X87Mode();
    if (ExeMode(22, mode, f, 0, 0)) return;
    const u32 cam = f->ecx;
    const bool cached = (*reinterpret_cast<const u32*>(cam + 0x2F0) & 8) != 0;
    const CamSlot* s = nullptr;
    if (!cached) {
        const u32 p[4] = {*reinterpret_cast<const u32*>(cam + 0x1C4), *reinterpret_cast<const u32*>(cam + 0x1C8),
                          *reinterpret_cast<const u32*>(cam + 0x1D4), *reinterpret_cast<const u32*>(cam + 0x1D8)};
        s = CamFind(21, u32(mode), p, 4, nullptr);
    }
    if (s && CamCheck(22)) { CallExe(f, g_orig[22], 0, 0); CamCheckBytes(22, cam + 0x2A0, s->out); return; }
    if (s) {
        memcpy(reinterpret_cast<void*>(cam + 0x1E0), s->out, 64);   // 0xB6FD3C copy temp -> +1E0h, 0xB6FD48 +1E0h -> +2A0h
        memcpy(reinterpret_cast<void*>(cam + 0x2A0), s->out, 64);
        *reinterpret_cast<u32*>(cam + 0x2F0) |= 8;
        Inc(g_id[22].hits);
        f->eax = cam + 0x2A0;
    } else {
        Inc(g_id[22].local);
        lgfx_guns::Game32Env e;
        f->eax = mode == 2 ? lgfx_camera::projection_x87<true>(e, cam) : lgfx_camera::projection_x87<false>(e, cam);
    }
    if (!cached) {
        f->ecx = cam + 0x1E0;
        SetXmmLo(f, 0, 0);
        SetXmmLo(f, 1, 0x3F800000u);
    }
}
void __cdecl R_affine_inverse(Frame* f) {
    Inc(g_id[23].calls);
    const int mode = X87Mode();
    if (ExeMode(23, mode, f, 0, 0)) return;
    const u32 d = f->ecx, src = f->edx;
    const CamSlot* s = Overlap(d, 64, src, 64) ? nullptr : CamFind(23, u32(mode), reinterpret_cast<const void*>(src), 16, nullptr);
    if (s && CamCheck(23)) { CallExe(f, g_orig[23], 0, 0); CamCheckBytes(23, d, s->out); return; }
    if (s) { memcpy(reinterpret_cast<void*>(d), s->out, 64); Inc(g_id[23].hits); f->eax = d; }
    else if (g_cleanMatrices) {
        float* dst = reinterpret_cast<float*>(d);
        const float* source = reinterpret_cast<const float*>(src);
        if (!CleanMatrixControls() || !camera::clean::inverseEligible(dst, source)) {
            CallExe(f, g_orig[23], 0, 0);
            return;
        }
        Inc(g_id[23].local);
        CountLocalMatrix();
        if (mode == 2) camera::clean::affineInverse<true>(dst, source);
        else camera::clean::affineInverse<false>(dst, source);
        f->eax = d;
    }
    else {
        Inc(g_id[23].local);
        lgfx_guns::Game32Env e;
        f->eax = mode == 2 ? lgfx_camera::affine_inverse_x87<true>(e, d, src) : lgfx_camera::affine_inverse_x87<false>(e, d, src);
    }
    f->ecx = 0;
    const u32* m = reinterpret_cast<const u32*>(d);
    SetXmmLo(f, 1, m[12]);
    SetXmmLo(f, 2, m[13]);
    SetXmmLo(f, 0, m[14]);
}
void __cdecl R_mul(Frame* f) {
    Inc(g_id[24].calls);
    const int mode = X87Mode();
    if (ExeMode(24, mode, f, 2, 0)) return;
    const u32 l = f->ecx, d = f->a[0], rh = f->a[1];
    const CamSlot* s = (Overlap(d, 64, l, 64) || Overlap(d, 64, rh, 64))
                           ? nullptr
                           : CamFind(24, u32(mode), reinterpret_cast<const void*>(l), 16, reinterpret_cast<const void*>(rh));
    if (s && CamCheck(24)) { CallExe(f, g_orig[24], 2, 0); CamCheckBytes(24, d, s->out); return; }
    if (s) { memcpy(reinterpret_cast<void*>(d), s->out, 64); Inc(g_id[24].hits); f->eax = d; }
    else if (g_cleanMatrices) {
        float* dst = reinterpret_cast<float*>(d);
        const float* left = reinterpret_cast<const float*>(l);
        const float* right = reinterpret_cast<const float*>(rh);
        if (!CleanMatrixControls() || !camera::clean::multiplyEligible(left, dst, right)) {
            CallExe(f, g_orig[24], 2, 0);
            return;
        }
        Inc(g_id[24].local);
        CountLocalMatrix();
        if (mode == 2) camera::clean::multiply<true>(left, dst, right);
        else camera::clean::multiply<false>(left, dst, right);
        f->eax = d;
    }
    else {
        Inc(g_id[24].local);
        lgfx_guns::Game32Env e;
        f->eax = mode == 2 ? lgfx_camera::multiply_x87<true>(e, l, d, rh) : lgfx_camera::multiply_x87<false>(e, l, d, rh);
    }
    f->edx = rh;
}
BSPSH_ENTRY(RE_persp, R_persp, 16, BSPSH_NOFLD)
BSPSH_ENTRY(RE_projection, R_projection, 0, BSPSH_NOFLD)
BSPSH_ENTRY(RE_affine_inverse, R_affine_inverse, 0, BSPSH_NOFLD)
BSPSH_ENTRY(RE_mul, R_mul, 8, BSPSH_NOFLD)

// ================================================================================================ pre-hook entries
// Keep EAX/ECX/EDX/XMM0-7 (EBX/ESI/EDI/EBP: callee-saved in the body), x87 untouched (the body checks X87Used), then
// continue in the original prologue (trampoline). Flags are not kept: both functions start with sub esp (no flag read).
__declspec(naked) void PRE_fx() {
    __asm {
        push eax
        push ecx
        push edx
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        push ecx
        call FxPre
        add esp, 4
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        pop edx
        pop ecx
        pop eax
        jmp dword ptr [g_preFx]
    }
}
__declspec(naked) void PRE_cam() {
    __asm {
        push eax
        push ecx
        push edx
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        push ecx
        call CamPre
        add esp, 4
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        pop edx
        pop ecx
        pop eax
        jmp dword ptr [g_preCam]
    }
}

// ================================================================================================ install + report
template<int Id> bool ReadFxCamCalls(unsigned long long& n) {
    if constexpr (Id == 100) {
        if (!g_fxOn) return false;
        n = InterlockedCompareExchange64(&c_fxPre.v, 0, 0);
    } else if constexpr (Id == 126) {
        if (!g_camOn) return false;
        n = InterlockedCompareExchange64(&c_camPre.v, 0, 0);
    } else n = InterlockedCompareExchange64(&g_id[Id].calls.v, 0, 0);
    return true;
}
struct Site {
    int id;   // B15 ids 2-5 (fx), B16 ids 21-24 (cam), 100 = 0xB05550 pre-hook, 126 = 0xB70490 pre-hook
    uintptr_t addr;
    uint8_t n;
    uint8_t orig[8];
    const void* entry;
    const char* name;
};
// prologue bytes: bsp_vanilla.exe (MD5 06154A80...) = installed exe at these sites (checked 09/12, tools\dis.py)
const Site kFx[] = {
    {2, 0xAFFD20, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&RE_curve2, "Track_LinearIntegral"},
    {3, 0xAFFCB0, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&RE_curve3, "Track_CubicIntegral"},
    {4, 0xAFFA70, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&RE_curve4, "Track_LinearValue"},
    {5, 0xAFFAE0, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&RE_curve5, "Track_CubicValue"},
    {100, 0xB05550, 6, {0x81, 0xEC, 0xC8, 0x00, 0x00, 0x00}, (const void*)&PRE_fx, "ParticleContainer_BuildGeometry (pre)"},
};
const Site kCam[] = {
    {21, 0xB642F0, 5, {0xD9, 0x44, 0x24, 0x04, 0x56}, (const void*)&RE_persp, "Mat4_PerspectiveFovLH"},
    {22, 0xB6FCF0, 6, {0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1}, (const void*)&RE_projection, "Camera_GetProjection"},
    {23, 0xB63B30, 6, {0x83, 0xEC, 0x34, 0x56, 0x8B, 0xC1}, (const void*)&RE_affine_inverse, "Mat4_InvertOrthogonalAxes"},
    {24, 0x413920, 7, {0x83, 0xEC, 0x40, 0x8B, 0x54, 0x24, 0x48}, (const void*)&RE_mul, "Mat4_Multiply"},
    {126, 0xB70490, 6, {0x81, 0xEC, 0x80, 0x00, 0x00, 0x00}, (const void*)&PRE_cam, "Camera_GetViewProjection (pre)"},
};

// Leaf hooks first (all or none of a half: a pre-hook without its leaf hooks would prefetch for nobody), pre-hook last.
int InstallHalf(const Site* sites, int n, const char* half, void** pre) {
    for (int i = 0; i < n; ++i)
        if (memcmp(reinterpret_cast<const void*>(sites[i].addr), sites[i].orig, sites[i].n) != 0) {
            Log("fxcam64: %s: bytes at %08X (%s) are not the original (another hook: [fxshadow] / [camshadow] replace or "
                "shadow of this id?) - %s half NOT installed", half, unsigned(sites[i].addr), sites[i].name, half);
            return 0;
        }
    int ok = 0;
    for (int i = 0; i < n; ++i) {
        const Site& s = sites[i];
        void* t = Trampoline(s.addr, s.orig, s.n);
        if (!t) { Log("fxcam64: trampoline alloc failed (%s)", s.name); break; }
        if (s.id < 32) g_orig[s.id] = t;
        else *pre = t;
        char name[96];
        wsprintfA(name, "fxcam64 %s %s", half, s.name);
        if (!HookJmp(name, s.addr, s.orig, s.n, s.entry)) break;
        CallReader reader = nullptr;
        switch (s.id) {
        case 2: reader = &ReadFxCamCalls<2>; break;
        case 3: reader = &ReadFxCamCalls<3>; break;
        case 4: reader = &ReadFxCamCalls<4>; break;
        case 5: reader = &ReadFxCamCalls<5>; break;
        case 21: reader = &ReadFxCamCalls<21>; break;
        case 22: reader = &ReadFxCamCalls<22>; break;
        case 23: reader = &ReadFxCamCalls<23>; break;
        case 24: reader = &ReadFxCamCalls<24>; break;
        case 100: reader = &ReadFxCamCalls<100>; break;
        case 126: reader = &ReadFxCamCalls<126>; break;
        }
        RegisterCalls(nullptr, s.addr, name, nullptr, reader);
        ++ok;
    }
    if (ok != n) Log("fxcam64: %s: only %d of %d hooks placed", half, ok, n);
    return ok;
}

void Report(const char* when) {
    auto v = [](const Ctr& c) { return c.v; };
    if (g_fxOn || c_fxPre.v)
        Log("fxcam64 fx %s: %s, containers %lld: batches %lld (items %lld, answered %lld, no answer %lld), small %lld, "
            "truncated %lld, fault %lld, other mode %lld; track calls 2/3/4/5: %lld/%lld/%lld/%lld, worker answers %lld, DLL %lld (no slot %lld, stale %lld), "
            "checks vs exe %lld (differ %lld), exe mode %lld",
            when, g_fxOn ? "ON" : "OFF", v(c_fxPre), v(c_fxBatch), v(c_fxItems), v(c_fxAnswered), v(c_fxNoAns), v(c_fxSmall),
            v(c_fxTrunc), v(c_fxFault), v(c_fxSkip), v(g_id[2].calls), v(g_id[3].calls), v(g_id[4].calls), v(g_id[5].calls),
            v(g_id[2].hits) + v(g_id[3].hits) + v(g_id[4].hits) + v(g_id[5].hits),
            v(g_id[2].local) + v(g_id[3].local) + v(g_id[4].local) + v(g_id[5].local),
            v(g_id[2].noSlot) + v(g_id[3].noSlot) + v(g_id[4].noSlot) + v(g_id[5].noSlot),
            v(g_id[2].stale) + v(g_id[3].stale) + v(g_id[4].stale) + v(g_id[5].stale),
            (g_checkEvery > 0 ? (v(g_id[2].checks) + v(g_id[3].checks) + v(g_id[4].checks) + v(g_id[5].checks)) / g_checkEvery : 0),
            v(g_id[2].checkDiff) + v(g_id[3].checkDiff) + v(g_id[4].checkDiff) + v(g_id[5].checkDiff),
            v(g_id[2].exeMode) + v(g_id[3].exeMode) + v(g_id[4].exeMode) + v(g_id[5].exeMode));
    if (g_camOn || c_camPre.v)
        Log("fxcam64 cam %s: %s, getVP calls %lld: cached %lld, scene update %lld, chains %lld (answered %lld, no answer %lld), "
            "other mode %lld; id 21/22/23/24 calls %lld/%lld/%lld/%lld, worker answers %lld/%lld/%lld/%lld, checks differ %lld",
            when, g_camOn ? "ON" : "OFF", v(c_camPre), v(c_camCached), v(c_camScene), v(c_camBatch), v(c_camAnswered),
            v(c_camNoAns), v(c_camSkip), v(g_id[21].calls), v(g_id[22].calls), v(g_id[23].calls), v(g_id[24].calls),
            v(g_id[21].hits), v(g_id[22].hits), v(g_id[23].hits), v(g_id[24].hits),
            v(g_id[21].checkDiff) + v(g_id[22].checkDiff) + v(g_id[23].checkDiff) + v(g_id[24].checkDiff));
    Log("fxcam64 channel %s: busy %lld, x87 deep %lld, posted %u, timeouts %u, unhealthy %u, ring-full %u, launches %u, bad ticks %u, "
        "wait avg %.1f max %.1f us, worker pid %u",
        when, v(c_busy), v(c_deep), g_cl.posted, g_cl.timeouts, g_cl.unhealthy, g_cl.ringFull, g_cl.launches, g_cl.badTicks,
        g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0, g_cl.maxWaitUs, g_cl.WorkerPid());
}
DWORD WINAPI FxCamReportThread(void*) {
    for (;;) {
        Sleep(DWORD(g_reportS) * 1000);
        Report("report");
    }
}
}  // namespace

void Install() {
    const bool fx = IniInt("fxcam64", "fx", 1) != 0, cam = IniInt("fxcam64", "cam", 1) != 0;
    g_cleanMatrices = IniInt("clean_cpp", "camera_matrices", 0) != 0;
    g_minBatch = IniInt("fxcam64", "min_batch", 4);
    g_maxItems = IniInt("fxcam64", "max_items", 2048);
    g_checkEvery = IniInt("fxcam64", "check_every", 256);
    g_fallback = IniInt("fxcam64", "fallback", 1);
    g_budget = double(IniInt("fxcam64", "budget_us", 300));
    const int spin = IniInt("fxcam64", "spin_us", 200);
    g_reportS = IniInt("fxcam64", "report_s", 60);
    if (g_reportS < 1) g_reportS = 1;
    g_capture = IniInt("fxcam64", "capture", 0);
    char worker[MAX_PATH] = {};
    IniString("fxcam64", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = std::strrchr(worker, '\\')) std::strcpy(s + 1, "bsp_logic64.exe");
    }
    g_cl.module = "fxcam";   // S5: BSP.exe may serve this ring
    g_clOk = g_cl.Create(1u << 18, 1u << 16, worker, unsigned(spin < 0 ? 0 : spin), false);
    if (!g_clOk && g_cl.h) g_clOk = true;   // mapping there, worker late: Recover() retries; DLL port until then
    if (g_capture > 0) {
        InitializeCriticalSection(&g_capCs);
        g_cap = fopen("bsp_fxcam64_cap.bin", "wb");
        g_capLeft = g_capture;
        if (g_cap) fwrite("FXC1", 4, 1, g_cap);
    }
    int nf = 0, nc = 0;
    if (fx) nf = InstallHalf(kFx, int(sizeof kFx / sizeof kFx[0]), "fx", &g_preFx);
    if (cam) nc = InstallHalf(kCam, int(sizeof kCam / sizeof kCam[0]), "cam", &g_preCam);
    g_fxOn = nf == int(sizeof kFx / sizeof kFx[0]);
    g_camOn = nc == int(sizeof kCam / sizeof kCam[0]);
    Log("fxcam64: fx64 %s (%d hooks), cam64 %s (%d hooks); worker %s %s (rings 256 + 64 KB, spin %d us, budget %.0f us), ops "
        "0x340..0x344, min batch %d, max items %d, check every %ld, fallback %d. CHUA THU",
        g_fxOn ? "ON" : "OFF", nf, g_camOn ? "ON" : "OFF", nc, worker, g_clOk ? "started" : "NOT started (DLL port only)", spin,
        g_budget, g_minBatch, g_maxItems, g_checkEvery, g_fallback);
    if (nf || nc) CloseHandle(CreateThread(nullptr, 0, &FxCamReportThread, nullptr, 0, nullptr));
    // COMP line (L 09/12, native COMP_LINE.md): calls = worker answers used (fx ids 2-5 + cam ids 21-24), fallback = computed by
    // the DLL port (fx) + chains with no answer (cam), bad = checks vs exe that differed. mode remote64 while a half is on, off when
    // both halves are off (not installed or switched off by a mismatch).
    if (nf || nc) ultra::CompRegister("fxcam64", "remote64", [](ultra::CompStats& c) {
        long long hits = 0, local = 0, diff = 0;
        for (int id : {2, 3, 4, 5, 21, 22, 23, 24}) { hits += g_id[id].hits.v; diff += g_id[id].checkDiff.v; }
        for (int id : {2, 3, 4, 5}) local += g_id[id].local.v;
        c.calls = hits; c.fallback = local + c_camNoAns.v; c.bad = diff;
        c.mode = (g_fxOn || g_camOn) ? "remote64" : "off";
    });
}
void Shutdown() { Report("exit"); }   // optional: native-logic may call it at process exit
}  // namespace ultra::fxcam64
