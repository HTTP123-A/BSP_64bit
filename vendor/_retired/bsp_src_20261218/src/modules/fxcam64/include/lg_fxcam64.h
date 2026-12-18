// lg_fxcam64.h - FXCAM64 (claude2 b15b16_bit64, 09/12/2026): B15 particle track logic and B16 camera matrix chain on the
// 64-bit worker bsp_logic64.exe. Included by BOTH sides (adapter32\fxcam64.cpp in bsp_ultra.dll x86, the worker x64, the
// tests). Op range 0x340..0x35F (MOD\migrate\logic64\include\lg_ipc.h, coordinator 09/12 13:2x).
//
//   0x340 FX_CURVE_IN   count x FxCurveItem  (adapter -> worker): every track sample the particles of one container will ask
//                       in ParticleContainer_BuildGeometry 0xB05550 (B15 ids 2-5: 0xAFFD20 / 0xAFFCB0 / 0xAFFA70 / 0xAFFAE0)
//   0x341 FX_CURVE_OUT  count x uint32 (float bits, same order)
//   0x342 CAM_CHAIN_IN  count x CamChainReq  (adapter -> worker): a dirty camera's view / projection / view-projection chain,
//                       as Camera_GetViewProjection 0xB70490 is about to rebuild it (B16 ids 23, 21/22, 24)
//   0x343 CAM_CHAIN_OUT count x CamChainRes
//   0x344 FXCAM_STATS   no payload; the worker answers OP_FXCAM_STATS with one FxCamStatsRec (totals since OP_RESET)
//   0x345..0x35F free.
//
// Rules (lg_ipc.h, bsp-64bit-ipc-rules): fixed-width types only, pack(1) + explicit padding + static_assert (same size x86 and
// x64), no pointers: exe addresses never cross (the adapter copies the bytes the exe would read: the key record a track walk
// stops at, the camera matrices). Legacy32_ = exe layout (evidence address next to it).
//
// The arithmetic is the REPLACE-tested port (MOD\migrate\b15_particles\src\particles_core.h curve_x87,
// MOD\migrate\b16_camera\src\camera_core.h affine_inverse_x87 / perspective_x87 / multiply_x87), run on a small flat memory
// (FxFlatEnv) holding only what the exe function reads, PC24 or PC53 by the caller's fnstcw (item.pc). IEEE double + - * /
// only (no libm): MSVC x86 /arch:SSE2 and x64 give the same bits. The one libm call of the chain, TanRadians 0x412E20
// (std::tan; x86 and x64 CRTs differ by 1 ulp in 3.6 % of doubles, lg_math.h), stays in the DLL: CamChainReq.tanBits.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "lg_ipc.h"
#ifdef LG_FXCAM64_WORKER
#include "lg_worker.h"
#endif

// The ports live in namespace guns / camera (Codex). bsp_ultra and bsp_logic64 also link MOD\migrate\guns (namespace guns,
// another guns_env.h): rename here so no inline / template symbol is shared between translation units.
#pragma push_macro("guns")
#pragma push_macro("camera")
#undef guns
#undef camera
#define guns lgfx_guns
#define camera lgfx_camera
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4702 4244 4189)   // Codex's ports: unused harness args, if-constexpr returns
#endif
// Where the two Codex ports are, relative to THIS header (review_b15b16_bit64: the original had only the first form, so it broke as soon
// as the header was copied elsewhere): the job folder MOD\agents\claude2\b15b16_bit64\include (4 up), or a folder MOD\migrate\<x>\include (2 up).
// Keep lg_fxcam64.h + the guns_env.h shim TOGETHER in a folder of their own, NOT in migrate\logic64\include: the shim would shadow
// migrate\guns\include\guns_env.h for every guns .cpp of the worker / DLL.
#if __has_include("../../particles/src/particles_core.h")
#include "../../particles/src/particles_core.h"   // guns_env.h: the shim next to this file
#include "../../camera/src/camera_core.h"
#elif __has_include("../../particles/src/particles_core.h")
#include "../../particles/src/particles_core.h"
#include "../../camera/src/camera_core.h"
#else
#error "lg_fxcam64.h: migrate\\b15_particles\\src\\particles_core.h not found (expected 4 or 2 levels up from this header)"
#endif
#if defined(_MSC_VER)
#pragma warning(pop)
#endif
#pragma pop_macro("camera")
#pragma pop_macro("guns")
#include "../../camera/include/inverse_candidate.h"
#include "../../camera/include/matrix_eligibility.h"
#include <xmmintrin.h>

namespace lg {

enum : uint16_t {
    OP_FX_CURVE_IN = 0x340,
    OP_FX_CURVE_OUT = 0x341,
    OP_CAM_CHAIN_IN = 0x342,
    OP_CAM_CHAIN_OUT = 0x343,
    OP_FXCAM_STATS = 0x344,
};

#pragma pack(push, 1)
// Track key record (exe layout, 0xAFFD20 / 0xAFFCB0 / 0xAFFA70 / 0xAFFAE0): +0 start, +4 end (walk: k = [track+4];
// while t > [k+4]: k += stride), +8 value / constant, +0Ch.. coefficients. Linear stride 20 (5 floats), cubic 28 (7 floats).
struct Legacy32_TrackKey {
    uint32_t w[7];   // float bits; linear uses w[0..4], w[5..6] = 0
};
static_assert(offsetof(Legacy32_TrackKey, w) == 0, "Legacy32_TrackKey.w");
static_assert(sizeof(Legacy32_TrackKey) == 28, "Legacy32_TrackKey");
// 4x4 float matrix, row-major (camera +0F0h world, +60h view, +1E0h / +2A0h projection, +220h view-projection; 0x413920)
struct Legacy32_Mat4 {
    uint32_t m[16];   // float bits
};
static_assert(offsetof(Legacy32_Mat4, m) == 0, "Legacy32_Mat4.m");
static_assert(sizeof(Legacy32_Mat4) == 64, "Legacy32_Mat4");

struct FxCurveItem {             // 36 B
    uint8_t fn;                  // 2 linear integral, 3 cubic integral, 4 linear value, 5 cubic value (B15 dispatch id)
    uint8_t pc;                  // 0 = PC24, 2 = PC53 (x87 precision control of the calling thread)
    uint16_t stride;             // 20 / 28 (redundant with fn; checked)
    uint32_t tBits;              // t (float bits), argument of the track function
    Legacy32_TrackKey key;       // the key the exe's walk stops at for this t
};
static_assert(offsetof(FxCurveItem, fn) == 0, "FxCurveItem.fn");
static_assert(offsetof(FxCurveItem, pc) == 1, "FxCurveItem.pc");
static_assert(offsetof(FxCurveItem, stride) == 2, "FxCurveItem.stride");
static_assert(sizeof(FxCurveItem) == 36 && offsetof(FxCurveItem, tBits) == 4 && offsetof(FxCurveItem, key) == 8, "FxCurveItem");

enum : uint32_t {
    CAM_F_CLEAN = 4,    // request guarded matrix kernels
    CAM_F_WORLD = 1,    // view = affine inverse (0xB63B30) of `view` (holds the world +0F0h); else `view` is the cached view +60h
    CAM_F_PERSP = 2,    // proj = perspective (0xB642F0) of params / tanBits; else `proj` is the cached projection +2A0h
};
struct CamChainReq {             // 160 B
    uint32_t flags;              // CAM_F_*
    uint32_t pc;                 // 0 = PC24, 2 = PC53
    uint32_t params[4];          // fov +1C4h, aspect +1C8h, near +1D4h, far +1D8h (float bits; CAM_F_PERSP)
    uint32_t tanBits;            // TanRadians(float(fov * 0.5)) computed by the DLL (CAM_F_PERSP)
    uint32_t _pad;
    Legacy32_Mat4 view;          // world (CAM_F_WORLD) or cached view
    Legacy32_Mat4 proj;          // cached projection (no CAM_F_PERSP), else unused
};
static_assert(offsetof(CamChainReq, flags) == 0, "CamChainReq.flags");
static_assert(offsetof(CamChainReq, pc) == 4, "CamChainReq.pc");
static_assert(offsetof(CamChainReq, params) == 8, "CamChainReq.params");
static_assert(offsetof(CamChainReq, tanBits) == 24, "CamChainReq.tanBits");
static_assert(offsetof(CamChainReq, _pad) == 28, "CamChainReq._pad");
static_assert(sizeof(CamChainReq) == 160 && offsetof(CamChainReq, view) == 32 && offsetof(CamChainReq, proj) == 96, "CamChainReq");
struct CamChainRes {             // 200 B
    uint32_t flags;              // request flags echoed; bit 31 = computed
    uint32_t _pad;
    Legacy32_Mat4 view, proj, vp;
};
static_assert(offsetof(CamChainRes, flags) == 0, "CamChainRes.flags");
static_assert(offsetof(CamChainRes, _pad) == 4, "CamChainRes._pad");
static_assert(offsetof(CamChainRes, proj) == 72, "CamChainRes.proj");
static_assert(sizeof(CamChainRes) == 200 && offsetof(CamChainRes, view) == 8 && offsetof(CamChainRes, vp) == 136, "CamChainRes");

struct FxCamStatsRec {           // 32 B
    uint32_t curveRecs, curveItems, camRecs, camItems, badItems, _pad[3];
};
static_assert(offsetof(FxCamStatsRec, curveRecs) == 0, "FxCamStatsRec.curveRecs");
static_assert(offsetof(FxCamStatsRec, curveItems) == 4, "FxCamStatsRec.curveItems");
static_assert(offsetof(FxCamStatsRec, camRecs) == 8, "FxCamStatsRec.camRecs");
static_assert(offsetof(FxCamStatsRec, camItems) == 12, "FxCamStatsRec.camItems");
static_assert(offsetof(FxCamStatsRec, badItems) == 16, "FxCamStatsRec.badItems");
static_assert(offsetof(FxCamStatsRec, _pad) == 20, "FxCamStatsRec._pad");
static_assert(sizeof(FxCamStatsRec) == 32, "FxCamStatsRec");
#pragma pack(pop)

// ---------------------------------------------------------------- flat memory for the ports (fake 32-bit addresses)
struct FxFlatEnv {
    static constexpr uint32_t kBase = 0x1000, kSize = 0x400;
    uint8_t mem[kSize];
    bool fault = false;
    uint8_t* at(uint32_t a, uint32_t n) {
        if (a < kBase || uint64_t(a) + n > uint64_t(kBase) + kSize) { fault = true; return nullptr; }
        return mem + (a - kBase);
    }
    uint8_t r8(uint32_t a) { const uint8_t* p = at(a, 1); return p ? *p : 0; }
    uint16_t r16(uint32_t a) { uint16_t v = 0; if (const uint8_t* p = at(a, 2)) std::memcpy(&v, p, 2); return v; }
    uint32_t r32(uint32_t a) { uint32_t v = 0; if (const uint8_t* p = at(a, 4)) std::memcpy(&v, p, 4); return v; }
    float rf(uint32_t a) { const uint32_t b = r32(a); float f; std::memcpy(&f, &b, 4); return f; }
    void w8(uint32_t a, uint8_t v) { if (uint8_t* p = at(a, 1)) *p = v; }
    void w16(uint32_t a, uint16_t v) { if (uint8_t* p = at(a, 2)) std::memcpy(p, &v, 2); }
    void w32(uint32_t a, uint32_t v) { if (uint8_t* p = at(a, 4)) std::memcpy(p, &v, 4); }
    void wf(uint32_t a, float v) { uint32_t b; std::memcpy(&b, &v, 4); w32(a, b); }
    void put(uint32_t a, const void* src, uint32_t n) { if (uint8_t* p = at(a, n)) std::memcpy(p, src, n); }
    void get(uint32_t a, void* dst, uint32_t n) { if (const uint8_t* p = at(a, n)) std::memcpy(dst, p, n); else std::memset(dst, 0, n); }
};

inline float FxF(uint32_t b) { float f; std::memcpy(&f, &b, 4); return f; }
inline uint32_t FxB(float f) { uint32_t b; std::memcpy(&b, &f, 4); return b; }

// One track sample: the track object at kBase (+4 = key address), the key record at kBase + 40h. The walk of curve_x87
// stops at once: t > [key+4] is false for this key (the adapter found it with the same walk on the exe's memory; NaN t
// also stops). Returns float bits; *ok = false on a malformed item (fn / stride / pc), result 0.
inline uint32_t FxCurveEval(const FxCurveItem& it, bool* ok = nullptr) {
    const bool cubic = it.fn == 3 || it.fn == 5;
    const bool good = it.fn >= 2 && it.fn <= 5 && it.stride == (cubic ? 28 : 20) && (it.pc == 0 || it.pc == 2);
    if (ok) *ok = good;
    if (!good) return 0;
    FxFlatEnv e;
    std::memset(e.mem, 0, sizeof e.mem);
    const uint32_t self = FxFlatEnv::kBase, key = FxFlatEnv::kBase + 0x40;
    e.w32(self + 4, key);
    e.put(key, it.key.w, it.stride);
    const float t = FxF(it.tBits);
    float r = 0;
    const bool p53 = it.pc == 2;
    switch (it.fn) {
    case 2: r = p53 ? lgfx_guns::curve_x87<2, true>(e, self, t) : lgfx_guns::curve_x87<2, false>(e, self, t); break;
    case 3: r = p53 ? lgfx_guns::curve_x87<3, true>(e, self, t) : lgfx_guns::curve_x87<3, false>(e, self, t); break;
    case 4: r = p53 ? lgfx_guns::curve_x87<4, true>(e, self, t) : lgfx_guns::curve_x87<4, false>(e, self, t); break;
    default: r = p53 ? lgfx_guns::curve_x87<5, true>(e, self, t) : lgfx_guns::curve_x87<5, false>(e, self, t); break;
    }
    if (e.fault && ok) *ok = false;
    return FxB(r);
}

// Mat4_PerspectiveFovLH 0xB642F0 as camera_core.h perspective_x87<Pc53> runs it, with the TanRadians result given
// (t = TanRadians(float(fov * 0.5)), the exe's own child call 0x412E20). Same q() order and float stores as perspective_x87.
template <bool Pc53, class E>
uint32_t FxPerspectiveTan(E& e, uint32_t dst, float t, float aspect, float nearZ, float farZ) {
    const auto q = [](double v) { return lgfx_camera::x87_round<Pc53>(v); };
    const float height = float(q(1.0 / double(t)));
    const float depth = float(q(double(farZ) / q(double(farZ) - double(nearZ))));
    for (unsigned i = 0; i < 64; i += 4) e.w32(dst + i, 0);
    e.wf(dst + 20, height);
    e.wf(dst + 40, depth);
    e.wf(dst + 44, 1.0f);
    e.wf(dst, float(q(double(height) / double(aspect))));
    e.wf(dst + 56, float(q(double(-nearZ) * double(depth))));
    return dst;
}

// The chain of Camera_GetViewProjection 0xB70490 on a dirty camera ([cam+2F0h] & 10h == 0):
//   view = [cam+5Ch] & 8 ? cached +60h : affine inverse 0xB63B30 of world +0F0h ([cam+5Ch] & 2 set: no scene update 0xB6DB70)
//   proj = [cam+2F0h] & 8 ? cached +2A0h : Camera_GetProjection 0xB6FCF0 -> perspective 0xB642F0 (+1C4h, +1C8h, +1D4h, +1D8h)
//   vp = Mat4_Multiply 0x413920 (lhs = view, rhs = proj)
// Memory: in A = kBase, view V = +40h, proj P = +80h, vp M = +0C0h (no overlap: as the exe, which writes a stack temp).
template <bool Pc53>
inline void CamChainEvalPc(const CamChainReq& q, CamChainRes& r) {
    FxFlatEnv e;
    std::memset(e.mem, 0, sizeof e.mem);
    const uint32_t A = FxFlatEnv::kBase, V = A + 0x40, P = A + 0x80, M = A + 0xC0;
    if (q.flags & CAM_F_WORLD) {
        e.put(A, q.view.m, 64);
        lgfx_camera::affine_inverse_x87<Pc53>(e, V, A);
    } else {
        e.put(V, q.view.m, 64);
    }
    if (q.flags & CAM_F_PERSP)
        FxPerspectiveTan<Pc53>(e, P, FxF(q.tanBits), FxF(q.params[1]), FxF(q.params[2]), FxF(q.params[3]));
    else
        e.put(P, q.proj.m, 64);
    lgfx_camera::multiply_x87<Pc53>(e, V, M, P);
    r.flags = (q.flags & 3u) | (e.fault ? 0u : 0x80000000u);
    r._pad = 0;
    e.get(V, r.view.m, 64);
    e.get(P, r.proj.m, 64);
    e.get(M, r.vp.m, 64);
}
template<bool Pc53>
inline bool CamChainClean(const CamChainReq& q, CamChainRes& r) {
    float source[16], view[16], projection[16], product[16];
    // The request carries caller precision. Arithmetic here also needs gradual
    // underflow and nearest rounding on this worker thread.
    if ((_mm_getcsr() & 0xffc0) != 0x1f80) return false;
    std::memcpy(source, q.view.m, sizeof source);
    if (q.flags & CAM_F_WORLD) {
        if (!camera::clean::inverseEligible(view, source)) return false;
        camera::clean::affineInverse<Pc53>(view, source);
    } else {
        std::memcpy(view, source, sizeof view);
    }
    if (q.flags & CAM_F_PERSP) {
        FxFlatEnv env{};
        FxPerspectiveTan<Pc53>(env, FxFlatEnv::kBase, FxF(q.tanBits),
                               FxF(q.params[1]), FxF(q.params[2]), FxF(q.params[3]));
        env.get(FxFlatEnv::kBase, projection, sizeof projection);
    } else {
        std::memcpy(projection, q.proj.m, sizeof projection);
    }
    if (!camera::clean::multiplyEligible(view, product, projection)) return false;
    camera::clean::multiply<Pc53>(view, product, projection);
    std::memcpy(r.view.m, view, sizeof view);
    std::memcpy(r.proj.m, projection, sizeof projection);
    std::memcpy(r.vp.m, product, sizeof product);
    r.flags = q.flags | 0x80000000u;
    r._pad = 0;
    return true;
}
inline bool CamChainEval(const CamChainReq& q, CamChainRes& r) {
    if ((q.pc != 0 && q.pc != 2) || (q.flags & ~7u)) { std::memset(&r, 0, sizeof r); r.flags = q.flags; return false; }
    if (q.flags & CAM_F_CLEAN) {
        if (q.pc == 2 ? CamChainClean<true>(q, r) : CamChainClean<false>(q, r)) return true;
        r = {};
        r.flags = q.flags;
        return false;
    }
    if (q.pc == 2) CamChainEvalPc<true>(q, r);
    else CamChainEvalPc<false>(q, r);
    return (r.flags & 0x80000000u) != 0;
}

#ifdef LG_FXCAM64_WORKER
// ---------------------------------------------------------------- worker module (stateless: OP_RESET only zeroes counters)
#ifndef LG_FXCAM64_MUT
#define LG_FXCAM64_MUT 0   // test builds: 1 = PC24 <-> PC53 swapped on curves, 2 = cam view flag ignored, 3 = 1 ulp on vp[0]
#endif
struct FxCamModule {
    FxCamStatsRec st{};
};
inline void RegisterFxCam(Worker& w, FxCamModule& m) {
    w.OnReset([](void* p) { static_cast<FxCamModule*>(p)->st = FxCamStatsRec{}; }, &m);
    w.RegisterOp(OP_FX_CURVE_IN, [](void* p, const LgRec* r, RingW& out) {
        auto& M = *static_cast<FxCamModule*>(p);
        const uint32_t n = r->count;
        if (uint64_t(n) * sizeof(FxCurveItem) > r->size - sizeof(LgRec)) { ++M.st.badItems; return; }
        LgRec* o = out.Reserve(OP_FX_CURVE_OUT, n * 4u, r->tick, n);
        if (!o) return;
        const FxCurveItem* in = Payload<FxCurveItem>(r);
        uint32_t* res = Payload<uint32_t>(o);
        for (uint32_t i = 0; i < n; ++i) {
            FxCurveItem it = in[i];
            if constexpr (LG_FXCAM64_MUT == 1) it.pc = uint8_t(it.pc ^ 2);
            bool ok = true;
            res[i] = FxCurveEval(it, &ok);
            if (!ok) ++M.st.badItems;
        }
        ++M.st.curveRecs;
        M.st.curveItems += n;
    }, &m);
    w.RegisterOp(OP_CAM_CHAIN_IN, [](void* p, const LgRec* r, RingW& out) {
        auto& M = *static_cast<FxCamModule*>(p);
        const uint32_t n = r->count;
        if (uint64_t(n) * sizeof(CamChainReq) > r->size - sizeof(LgRec)) { ++M.st.badItems; return; }
        LgRec* o = out.Reserve(OP_CAM_CHAIN_OUT, n * uint32_t(sizeof(CamChainRes)), r->tick, n);
        if (!o) return;
        const CamChainReq* in = Payload<CamChainReq>(r);
        CamChainRes* res = Payload<CamChainRes>(o);
        for (uint32_t i = 0; i < n; ++i) {
            CamChainReq q = in[i];
            if constexpr (LG_FXCAM64_MUT == 2) q.flags &= ~uint32_t(CAM_F_WORLD);
            if (!CamChainEval(q, res[i])) ++M.st.badItems;
            if constexpr (LG_FXCAM64_MUT == 3) ++res[i].vp.m[0];
        }
        ++M.st.camRecs;
        M.st.camItems += n;
    }, &m);
    w.RegisterOp(OP_FXCAM_STATS, [](void* p, const LgRec* r, RingW& out) {
        auto& M = *static_cast<FxCamModule*>(p);
        if (LgRec* o = out.Reserve(OP_FXCAM_STATS, sizeof(FxCamStatsRec), r->tick, 1)) *Payload<FxCamStatsRec>(o) = M.st;
    }, &m);
}
#endif

}  // namespace lg
