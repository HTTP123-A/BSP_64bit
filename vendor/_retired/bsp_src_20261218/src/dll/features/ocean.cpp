// OCEAN O1 (07/12, installed by the L session for the ocean-64 session; spec MOD\migrate\ocean\README.md 5.5):
// the ocean spectrum step OceanSpectrum_Advance 0xB95D30 (called once per Ocean_Update 0xB96C80 at 0xB96C94) runs in
// C++ (MOD\migrate\ocean library bspocean_s.lib: bit-exact with the exe code at PC24/PC53/PC64, SIMD).
//   bsp_ultra.ini [ocean] enabled=1 mode=shadow|replace
//   shadow : the original runs (the game uses its result); the library runs into separate buffers; every float of
//            height / displacement / slope is compared bit for bit (log: first differences, totals every ~10 s)
//   replace: the library writes straight into the exe's arrays; the original is not called
// Both modes log calls per second and the time step between calls (frame vs tick), and the cost in us per call.
#define _CRT_SECURE_NO_WARNINGS   // bsp_ocean_shadow.h uses fopen
#include "ultra.h"
#include "bsp_ocean.h"
#include "r4_ipc.h"            // ocean ops 0x180..0x182 (R9 B1, [ocean] host_shadow)
#include "bsp_ocean_shadow.h"   // ocean-64's log/dump format (README 5.6): OCEANSH lines + ocean_shadow_<call>.bin
#include "ocean_snap_ipc.h"     // ocean64_1412 B3 stage 9: height snapshots from the 64-bit host
#include "ocean_snap_post.h"    // finish9_sea_1412 DRAFT_2: post points in the C++ Game_OnMove (game_world)
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstring>
#include <emmintrin.h>
#include <intrin.h>

namespace ultra::ocean {
namespace {
static_assert(sizeof(void*) == 4, "Legacy32_ structs exist only in the 32-bit DLL");
#pragma pack(push, 1)
struct Legacy32_FloatVec {       // std::vector<float> of the exe (MSVC 2005: allocator word, first, last, end)
    uint32_t alloc;
    float* begin;                // +04h   (Advance reads [this+50h]/[this+54h] = freq begin/end, 0xB95D43)
    float* end;                  // +08h
    float* cap;                  // +0Ch
};
#pragma pack(pop)
static_assert(sizeof(Legacy32_FloatVec) == 16);

constexpr uintptr_t kSiteCall = 0xB96C94;      // Ocean_Update: call OceanSpectrum_Advance
constexpr uintptr_t kAdvance = 0xB95D30;       // thiscall (this, float time), ret 4
constexpr uintptr_t kEnabledByte = 0xE130B4;   // Advance returns at once when 0 (0xB95D33)
const uint8_t kOrig[5] = {0xE8, 0x97, 0xF0, 0xFF, 0xFF};
// vectors at this + 0Ch + 16*j: initial (65x65 complex), height, displacement, slope (64x64 complex), freq, weight (64x64)
const size_t kExpect[6] = {8450, 8192, 8192, 8192, 4096, 4096};
using AdvanceFn = void(__thiscall*)(uint8_t* self, float time);
const auto Original = reinterpret_cast<AdvanceFn>(kAdvance);

bool g_replace;
bool g_heightOnly;   // [ocean] height_only=1 (08/12, MOD\migrate\ocean\HEIGHT_ONLY_PATCH.md): replace computes the height grid only
uint32_t g_calls, g_secCalls, g_badSize, g_logDiff;
uint64_t g_diffFloats, g_comparedCalls, g_diffCalls;
double g_usOrig, g_usLib, g_lastTime = -1, g_dtMin = 1e9, g_dtMax = 0, g_dtSum;
uint32_t g_dtN;
LARGE_INTEGER g_freq, g_secStart, g_firstQpc;
float g_sh[8192], g_sd[8192], g_ss[8192];      // shadow outputs

// "real" difference (ocean-64 README 2 / 5.6): at PC24 the x87 code keeps tiny slope values that SSE floats flush, so floats
// with max(|a|,|b|) < 1e-30 may differ by design; only differences at or above that size count.
uint32_t RealDiff(const float* a, const float* b, int n) {
    uint32_t d = 0;
    for (int i = 0; i < n; ++i) {
        if (memcmp(a + i, b + i, 4) == 0) continue;
        const float m = fabsf(a[i]) > fabsf(b[i]) ? fabsf(a[i]) : fabsf(b[i]);
        if (!(m < 1e-30f)) ++d;   // NaN counts as real
    }
    return d;
}
uint64_t g_realFloats, g_realCalls;

double Us(const LARGE_INTEGER& a, const LARGE_INTEGER& b) { return double(b.QuadPart - a.QuadPart) * 1e6 / double(g_freq.QuadPart); }

void Stats(float time) {
    ++g_calls; ++g_secCalls;
    if (g_lastTime >= 0) {
        const double dt = double(time) - g_lastTime;
        if (dt > 0) { g_dtMin = dt < g_dtMin ? dt : g_dtMin; g_dtMax = dt > g_dtMax ? dt : g_dtMax; g_dtSum += dt; ++g_dtN; }
    }
    g_lastTime = time;
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    if (g_calls == 1) {
        unsigned int cw = 0; _controlfp_s(&cw, 0, 0);
        Log("ocean: first Advance call, time %.4f, x87 CW precision %s, impl %s, mode %s", time,
            (cw & _MCW_PC) == _PC_24 ? "PC24" : (cw & _MCW_PC) == _PC_53 ? "PC53" : "PC64", bspo::impl_name(bspo::best_impl()), g_replace ? "replace" : "shadow");
        g_secStart = now; g_firstQpc = now;
    } else if (Us(g_secStart, now) >= 10e6) {
        const double s = Us(g_secStart, now) / 1e6;
        Log("ocean: %.1f calls/s (incl. calls while 0xE130B4 = 0), time step %.4f..%.4f s (mean %.4f), orig %.1f us, lib %.1f us per call (height_only=%d); shadow %llu calls compared: bit differences in %llu calls (%llu floats, includes tiny PC24 slope values), REAL (>= 1e-30) in %llu calls (%llu floats)",
            g_secCalls / s, g_dtN ? g_dtMin : 0, g_dtMax, g_dtN ? g_dtSum / g_dtN : 0,
            g_usOrig / (g_secCalls ? g_secCalls : 1), g_usLib / (g_secCalls ? g_secCalls : 1), g_heightOnly ? 1 : 0, g_comparedCalls, g_diffCalls, g_diffFloats, g_realCalls, g_realFloats);
        g_secCalls = 0; g_usOrig = g_usLib = 0; g_dtMin = 1e9; g_dtMax = 0; g_dtSum = 0; g_dtN = 0; g_secStart = now;
    }
}

// ocean-64's open question: Ocean_Update calls [this+8]->vt[0] right after Advance (0xB96C99). The constructor
// (0xB97100) sets +8 = 0; who fills it is not visible statically, so the first call logs the object and its vtable.
void LogConsumer(uint8_t* self) {
    __try {
        void* obj = *reinterpret_cast<void**>(self + 8);
        void** vt = obj ? *reinterpret_cast<void***>(obj) : nullptr;
        Log("ocean: this %p, [this+8] = %p, its vtable %p, vt[0] = %p, vt[1] = %p (look up in migrate\\bsp_names.tsv)",
            static_cast<void*>(self), obj, static_cast<void*>(vt), vt ? vt[0] : nullptr, vt ? vt[1] : nullptr);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        Log("ocean: [this+8] not readable");
    }
}

// ---- R9 B1 (08/12, DX11 + ocean-64, MOD\migrate\ocean\RENDER_HOST.md section 4): [ocean] host_shadow=1 sends the ocean ops of
// r4_ipc.h to the DX11 host on the r4 ring. 0x180 OceanSpectrum on the first Advance of each sim and after every BuildInitial
// 0xB95750 (its 3 call sites 0xB96BFA / 0xB96C42 / 0xB96C6C, ecx = the sim, plain RET: gen + 1); 0x181 OceanTime on every
// Advance, i.e. inside Ocean_Update 0xB96C80 BEFORE RefreshGridTiles -> UploadHeightTexture 0xBA5030 locks the texture (same
// ring, same thread); 0x182 OceanDrop for a sim not advanced for 5 s once another one advances. field = [sim+8]
// (RefreshGridTiles' object), heightScale = field+B8h, textures field+274h / +278h (game wrappers, r4 id found by TexIdIn).
// Nothing comes back: the game still uploads as before (B1 = the host only compares).
bool g_hostShadow;
uint32_t g_nextOceanId = 1;
struct SimTrack { uint8_t* sim; uint32_t id, gen, frame; bool sent, dirty, dropped; LARGE_INTEGER last; };
SimTrack g_sims[8];
uint32_t g_texOffLogged;
constexpr uintptr_t kBuildInitial = 0xB95750, kBuildCalls[3] = {0xB96BFA, 0xB96C42, 0xB96C6C};
using BuildFn = void(__thiscall*)(uint8_t* sim);
const auto BuildOrig = reinterpret_cast<BuildFn>(kBuildInitial);

// ---- B2 (08/12, ocean-64 spec MOD\migrate\ocean\B2_PATCH.md, CHUA THU): [ocean] b2_skip_upload=1 (needs host_shadow=1).
// When the DX11 host owns this ocean (null device, host attached and recording, R4Header.oceanExt.owned == 1 for this oceanId)
// HostShadow flags OCEAN_DLL_SKIPPED_UPLOAD and RefreshGridTiles 0xB9D7B0 (thiscall ecx = field, no stack args; builds the
// mip pyramid field+2B0h, the 4 running maxima field+104h..+110h, then jmp [vt+0Ch] UploadHeightTexture 0xBA5030) is skipped
// for that field: the host packs and fills the texture; the DLL only max-merges the host's ext[4] (seqlock) into +104h..+110h.
// Merged with max, never assigned: the exe's maxima are older than the host's. Lag >= 1 frame, error <= 0.6 % (B2_PATCH 4).
bool g_b2;
const void* g_skipField;       // set by HostShadow for the RefreshGridTiles of the same Ocean_Update, consumed once
uint32_t g_skipId;
uint32_t g_b2Skipped, g_b2Self, g_b2Merged, g_b2SeqFail, g_b2IdMismatch, g_b2SendFail;
LARGE_INTEGER g_b2Last;
constexpr uintptr_t kRefresh = 0xB9D7B0;

// ---- B3 stage 9 (ocean64_1412 + finish9_sea_1412 REMOVE_OLD, CHUA THU): always on with mode=replace, host_shadow=1, b2_skip_upload=1.
// When B2 skips this frame's RefreshGridTiles (the host fills the texture), the height grid (vector j=1) and the displacement
// (j=2, OceanBeams) come from the host's snapshot "Local\bsp_ocean_snap_<pid>" (shared\ocean_snap_ipc.h), computed by the host
// worker for exactly this frame's time (posted early, see below): bit-identical sea. A miss: local bspo::advance height-only
// (bit-exact, ~32 us, counted), displacement left as it was (only underwater beams). Not skipped (host does not own the texture
// yet, first frames of a spectrum): full local advance, RefreshGridTiles needs displacement + slope.
// snap_compare=1: on every snapshot hit the local height grid is computed too and compared (bits, max abs).
int g_snapMode;
bool g_snapCompare;
const oceansnap::Header* g_snapHdr;
float g_snH[oceansnap::kGridFloats], g_snD[oceansnap::kGridFloats], g_cmpH[oceansnap::kGridFloats];
uint32_t g_snapExact, g_snapLocal, g_snapNoSkip, g_snapMiss[oceansnap::MISS_COUNT_], g_snapMissLogged[oceansnap::MISS_COUNT_];
uint32_t g_cmpN, g_cmpBitCalls, g_cmpLogged; uint64_t g_cmpBitFloats; float g_cmpMaxAbs; double g_cmpSq; uint64_t g_cmpSqN;
double g_newUs; uint32_t g_newN;
LARGE_INTEGER g_snapLast;
// ---- finish9_sea_1412 (14/12, CHUA THU): early requests. No guessing of the next time: the Advance time is
// t = f32(f32(T * 0.1) * field[+20h]) (0x78D180 Environment_ApplyToCamera, 0xBA00C8 OceanWaveField_Update, 0xB96C8A), T = the game
// clock: source 1 = [0xF876A4] (final after RunFixedSimulationSteps 0x875BB0), source 2 = [[0xE188A8]+64Ch]
// (final after Game_ScaleFrameDelta 0x4C6E30). DRAFT_2 (FLIGHT_1: 0x4C40A0 and 0x4E4A40 are replaced as a whole by C++, so a
// byte patch of their call sites never runs): the C++ Game_OnMove (game_world gw_world3.h) calls oceansnap::g_postHook
// (ocean_snap_post.h) right after its calls of 0x4C6E30 (src 2) and 0x4C40A0 (src 1, contains 0x875BB0); PostEarly then posts
// the time computed with the exe's x87 arithmetic to the host worker (req ring + event). No byte patch. Each Advance checks
// which source matched (learned mask; both are posted until one matches). If the slot is not
// written yet but the worker is on it, the main thread spins at most snap_wait_us (<= 50) and then computes locally (counted).
bool g_early;
int g_waitUs = 45;
oceansnap::Header* g_snapW;    // same view as g_snapHdr, writable (requests)
HANDLE g_snapEv;
double g_k01;                      // the exe's double at 0xD7A3A0 (0.1 as float widened)
constexpr uintptr_t kClock1 = 0xF876A4, kGamePtr = 0xE188A8;
uint32_t g_learn;                  // bit 1 = source 1 matched at the last Advance, bit 2 = source 2
struct EarlyPost { uint32_t simIdx, frame, timeBits, idx; LARGE_INTEGER at; };
EarlyPost g_posts[8]; uint32_t g_postN;   // requests of the current frame (reset when the frame number of a sim moves on)
uint32_t g_posted[3], g_postSkipLearn, g_postDedup, g_postFault, g_hookCalls[3];
uint32_t g_learnHit[3], g_learnNone, g_learnLogged;
uint32_t g_waits, g_waitHits; double g_waitUsSum, g_waitUsMax, g_leadUsSum, g_leadUsMin = 1e18; uint32_t g_leadN;
uint32_t g_totalExact, g_totalLocal;   // since start (COMP line / exact share)

const uint8_t kRefreshOrig[9] = {0x83, 0xEC, 0x48, 0x8B, 0x81, 0xB0, 0x02, 0x00, 0x00};   // sub esp,48h ; mov eax,[ecx+2B0h]
using RefreshFn = void(__thiscall*)(const void* field);
RefreshFn g_refreshTramp;

const volatile r4::R4Header* Hdr() { return static_cast<const volatile r4::R4Header*>(r4shadow::HeaderPtr()); }
bool B2HostOwns(uint32_t id) {
    const volatile r4::R4Header* h = Hdr();
    if (!h) return false;
    const volatile r4::OceanExtMailbox* m = r4::OceanExtOf(h);
    return h->nullDevice == 1 && h->hostReady == 1 && h->producerState == 1 && m->owned == 1 && m->oceanId == id;
}
bool B2ReadExt(uint32_t id, float out[4]) {   // seqlock reader (host = the only writer)
    const volatile r4::R4Header* h = Hdr();
    if (!h) { ++g_b2SeqFail; return false; }
    const volatile r4::OceanExtMailbox& m = *r4::OceanExtOf(h);
    const uint32_t s1 = m.seq;
    if (s1 & 1) { ++g_b2SeqFail; return false; }
    _ReadWriteBarrier();
    const uint32_t oid = m.oceanId;
    for (int k = 0; k < 4; ++k) out[k] = m.ext[k];
    _ReadWriteBarrier();
    const uint32_t s2 = m.seq;
    if (s1 != s2) { ++g_b2SeqFail; return false; }
    if (oid != id) { ++g_b2IdMismatch; return false; }
    return true;
}
void B2Log() {
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    if (!g_b2Last.QuadPart) { g_b2Last = now; return; }
    if (Us(g_b2Last, now) < 10e6) return;
    g_b2Last = now;
    const volatile r4::R4Header* h = Hdr();
    const volatile r4::OceanExtMailbox* m = h ? r4::OceanExtOf(h) : nullptr;
    Log("ocean: B2 10s: skipped %u self-upload %u ext merged %u seqlock fail %u oceanId mismatch %u time-send fail %u (mailbox owned %u id %u seq %u)",
        g_b2Skipped, g_b2Self, g_b2Merged, g_b2SeqFail, g_b2IdMismatch, g_b2SendFail, m ? m->owned : 0, m ? m->oceanId : 0, m ? m->seq : 0);
    g_b2Skipped = g_b2Self = g_b2Merged = g_b2SeqFail = g_b2IdMismatch = g_b2SendFail = 0;
}
bool MergeExt(const void* field, const float e[4]) {
    __try {
        float* f = reinterpret_cast<float*>(static_cast<uint8_t*>(const_cast<void*>(field)) + 0x104);
        for (int k = 0; k < 4; ++k) if (e[k] > f[k]) f[k] = e[k];   // max (NaN in ext never wins)
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
void __fastcall RefreshHook(const void* field, void*) {
    if (!g_skipField || field != g_skipField) {   // original: mip pyramid + maxima + upload
        ++g_b2Self;
        g_refreshTramp(field);
        B2Log();
        return;
    }
    g_skipField = nullptr;                        // one RefreshGridTiles per HostShadow decision
    ++g_b2Skipped;
    float e[4];
    if (B2ReadExt(g_skipId, e) && MergeExt(field, e)) ++g_b2Merged;
    B2Log();
}

SimTrack* SimFor(uint8_t* sim, bool create) {
    for (SimTrack& s : g_sims) if (s.sim == sim && !s.dropped) return &s;
    if (!create) return nullptr;
    for (SimTrack& s : g_sims) if (!s.sim || s.dropped) { s = SimTrack{}; s.sim = sim; s.id = g_nextOceanId++; return &s; }
    g_sims[0] = SimTrack{}; g_sims[0].sim = sim; g_sims[0].id = g_nextOceanId++;
    return &g_sims[0];
}
void __fastcall BuildHook(uint8_t* sim, void*) {
    BuildOrig(sim);
    if (SimTrack* s = SimFor(sim, false)) { ++s->gen; s->dirty = true; }
}
uint32_t TexId(const void* field, uint32_t off) {
    __try {
        const void* tex = *reinterpret_cast<void* const*>(static_cast<const uint8_t*>(field) + off);
        uint32_t at = 0;
        const uint32_t id = r4shadow::TexIdIn(tex, &at);
        if (id && g_texOffLogged < 2) { ++g_texOffLogged; Log("ocean: host_shadow: texture field+%Xh -> r4 id %u (D3D9 pointer at wrapper+%Xh)", off, id, at); }
        return id;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}
float FieldFloat(const void* field, uint32_t off) {
    __try { return *reinterpret_cast<const float*>(static_cast<const uint8_t*>(field) + off); } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}
void HostShadow(uint8_t* self, const Legacy32_FloatVec* v, float time, uint16_t cwRaw) {
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    for (SimTrack& s : g_sims) {   // a sim that stopped advancing for 5 s: dropped once another one advances
        if (s.sim && !s.dropped && s.sim != self && Us(s.last, now) > 5e6) {
            const r4::OceanDropRec d{s.id, 0};
            r4shadow::SendOp(r4::OP_OCEAN_DROP, &d, sizeof d);
            s.dropped = true;
            Log("ocean: host_shadow: ocean %u dropped (sim %p not advanced for 5 s)", s.id, static_cast<void*>(s.sim));
        }
    }
    SimTrack* s = SimFor(self, true);
    s->last = now;
    const void* field = *reinterpret_cast<void* const*>(self + 8);
    if (!s->sent || s->dirty) {
        r4::OceanSpectrumRec h{};
        h.oceanId = s->id; h.gen = s->gen;
        h.initialFloats = r4::kOceanInitFloats; h.freqFloats = r4::kOceanCellFloats; h.weightFloats = r4::kOceanCellFloats;
        h.heightScale = Ptr(field) ? FieldFloat(field, 0xB8) : 0.0f;
        h.texRes[0] = Ptr(field) ? TexId(field, 0x274) : 0;
        h.texRes[1] = Ptr(field) ? TexId(field, 0x278) : 0;
        static float body[r4::kOceanInitFloats + 2 * r4::kOceanCellFloats];
        memcpy(body, v[0].begin, 4 * r4::kOceanInitFloats);
        memcpy(body + r4::kOceanInitFloats, v[4].begin, 4 * r4::kOceanCellFloats);
        memcpy(body + r4::kOceanInitFloats + r4::kOceanCellFloats, v[5].begin, 4 * r4::kOceanCellFloats);
        const bool ok = r4shadow::SendOp(r4::OP_OCEAN_SPECTRUM, &h, sizeof h, body, sizeof body);
        if (ok) { s->sent = true; s->dirty = false; }
        Log("ocean: host_shadow: spectrum ocean %u gen %u sent=%d (sim %p field %p heightScale %g tex %u/%u)", s->id, s->gen, ok ? 1 : 0,
            static_cast<void*>(self), field, static_cast<double>(h.heightScale), h.texRes[0], h.texRes[1]);
    }
    r4::OceanTimeRec r{};
    r.oceanId = s->id; r.gen = s->gen; r.time = time; r.cwX87 = cwRaw; r.frame = ++s->frame;
    r.flags = (g_replace && g_heightOnly) ? r4::OCEAN_DLL_HEIGHT_ONLY : 0;
    r.texRes = Ptr(field) ? TexId(field, 0x274) : 0;
    if (Ptr(field)) { r.heightScale = FieldFloat(field, 0xB8); r.flags |= r4::OCEAN_TIME_HAS_SCALE; }   // v3
    const bool skip = g_b2 && g_refreshTramp && Ptr(field) && B2HostOwns(s->id);   // B2: decided before the record goes out
    if (skip) r.flags |= r4::OCEAN_DLL_SKIPPED_UPLOAD;
    const bool sent = r4shadow::SendOp(r4::OP_OCEAN_TIME, &r, sizeof r);
    if (skip && !sent) ++g_b2SendFail;
    g_skipField = (skip && sent) ? field : nullptr;   // the host fills the texture only if it got this record
    g_skipId = s->id;
}

// the exe's arithmetic for one clock value (x87, current control word, same stores as 0x78D180 / 0xBA00C8)
float ExeTime(float clock, float scale) {
    float mid, res; const double k = g_k01;
    __asm {
        fld clock
        fmul k
        fstp mid
        fld mid
        fmul scale
        fstp res
    }
    return res;
}
bool ClockOf(uint32_t src, float& c) {
    __try {
        if (src == 1) { c = *reinterpret_cast<const float*>(kClock1); return true; }
        const uint8_t* g = *reinterpret_cast<uint8_t* const*>(kGamePtr);
        if (!g) return false;
        c = *reinterpret_cast<const float*>(g + 0x64C); return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool ScaleOf(const uint8_t* sim, float& sc) {
    __try {
        const uint8_t* field = *reinterpret_cast<uint8_t* const*>(sim + 8);
        if (!field) return false;
        sc = *reinterpret_cast<const float*>(field + 0x20); return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
uint32_t FpuNow() { uint16_t cw; __asm { fnstcw cw } return (cw & 0x0300) == 0 ? 1u : 0u; }
void __cdecl PostEarly(uint32_t src) {
    if (src > 2) return;
    ++g_hookCalls[src];
    if (!g_early || !g_snapW) return;
    if (g_learn && !(g_learn & (1u << src))) { ++g_postSkipLearn; return; }
    float clock;
    if (!ClockOf(src, clock)) { ++g_postFault; return; }
    const uint32_t fpu = FpuNow();
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    bool any = false;
    for (uint32_t i = 0; i < 8; ++i) {
        SimTrack& s = g_sims[i];
        if (!s.sim || s.dropped || !s.sent) continue;
        float sc; if (!ScaleOf(s.sim, sc)) { ++g_postFault; continue; }
        const float t = ExeTime(clock, sc);
        const uint32_t tb = oceansnap::Bits(t), fr = s.frame + 1;
        bool dup = false;
        for (uint32_t k = 0; k < g_postN; ++k) if (g_posts[k].simIdx == i && g_posts[k].frame == fr && g_posts[k].timeBits == tb) dup = true;
        if (dup) { ++g_postDedup; continue; }
        const uint32_t idx = oceansnap::Post(g_snapW, s.id, s.gen, fpu, t, fr, src, static_cast<uint32_t>(Us(LARGE_INTEGER{}, now)));
        if (g_postN == 8) { memmove(g_posts, g_posts + 1, 7 * sizeof(EarlyPost)); g_postN = 7; }
        g_posts[g_postN++] = EarlyPost{i, fr, tb, idx, now};
        ++g_posted[src]; any = true;
    }
    if (any) SetEvent(g_snapEv);
}
// at Advance: which clock source gives exactly this time (the clocks do not change between their last write and Ocean_Update)
void Learn(uint8_t* self, float time) {
    float sc; if (!ScaleOf(self, sc)) { ++g_learnNone; return; }
    uint32_t m = 0; float c1 = 0, c2 = 0, t1 = 0, t2 = 0;
    if (ClockOf(1, c1)) { t1 = ExeTime(c1, sc); if (oceansnap::Bits(t1) == oceansnap::Bits(time)) m |= 2; }
    if (ClockOf(2, c2)) { t2 = ExeTime(c2, sc); if (oceansnap::Bits(t2) == oceansnap::Bits(time)) m |= 4; }
    if (m & 2) ++g_learnHit[1];
    if (m & 4) ++g_learnHit[2];
    if (!m) {
        ++g_learnNone;
        if (g_learnLogged < 40) { ++g_learnLogged; Log("ocean snap early: Advance time %.7f matches no clock: source 1 clock %.6f -> %.7f, source 2 clock %.6f -> %.7f, scale %g, fpu %u (learned mask %u kept)",
            double(time), double(c1), double(t1), double(c2), double(t2), double(sc), FpuNow(), g_learn); }
        return;
    }
    if (m != g_learn && g_learnLogged < 40) { ++g_learnLogged; Log("ocean snap early: clock source mask %u -> %u (1 = [F876A4] after 875BB0, 2 = game+64Ch after 4C6E30)", g_learn >> 1, m >> 1); }
    g_learn = m;
}
const EarlyPost* FindPost(uint32_t simIdx, uint32_t frame, uint32_t tb, bool& otherTime) {
    otherTime = false; const EarlyPost* hit = nullptr;
    for (uint32_t k = 0; k < g_postN; ++k) {
        if (g_posts[k].simIdx != simIdx || g_posts[k].frame != frame) continue;
        if (g_posts[k].timeBits == tb) hit = &g_posts[k]; else otherTime = true;
    }
    return hit;
}

void SnapLog() {
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    if (!g_snapLast.QuadPart) { g_snapLast = now; return; }
    if (Us(g_snapLast, now) < 10e6) return;
    g_snapLast = now;
    char miss[400]; int o = 0; miss[0] = 0;
    for (uint32_t m = 1; m < oceansnap::MISS_COUNT_; ++m)
        if (g_snapMiss[m]) o += snprintf(miss + o, sizeof miss - o > 0 ? sizeof miss - o : 0, " [%s %u]", oceansnap::MissName(m), g_snapMiss[m]);
    Log("ocean snap 10s: exact %u, local height-only %u, not skipped (full local) %u, new path %.1f us/call; misses:%s; compare %u hits: bit diff in %u (%llu floats), max abs %.4g m, rms %.4g m; host slots written %u",
        g_snapExact, g_snapLocal, g_snapNoSkip,
        g_newN ? g_newUs / g_newN : 0.0, o ? miss : " none", g_cmpN, g_cmpBitCalls, g_cmpBitFloats, double(g_cmpMaxAbs),
        g_cmpSqN ? sqrt(g_cmpSq / double(g_cmpSqN)) : 0.0, g_snapHdr ? g_snapHdr->written : 0u);
    if (g_early) {
        const uint32_t n = g_snapExact + g_snapLocal;
        Log("ocean snap early 10s: exact %u of %u (%.2f%%), posts src1 %u src2 %u (hook calls %u / %u, skipped by learned mask %u, dup %u, faults %u), learned mask %u (matches src1 %u src2 %u none %u), waits %u (hit after wait %u, mean %.1f us, max %.1f us), lead post->Advance mean %.0f us min %.0f us; host worker %s posted %u done %u dup %u refused %u",
            g_snapExact, n, n ? 100.0 * g_snapExact / n : 0.0, g_posted[1], g_posted[2], g_hookCalls[1], g_hookCalls[2], g_postSkipLearn, g_postDedup, g_postFault,
            g_learn >> 1, g_learnHit[1], g_learnHit[2], g_learnNone, g_waits, g_waitHits, g_waits ? g_waitUsSum / g_waits : 0.0, g_waitUsMax,
            g_leadN ? g_leadUsSum / g_leadN : 0.0, g_leadN ? g_leadUsMin : 0.0, g_snapHdr && g_snapHdr->workerUp ? "up" : "down",
            g_snapHdr ? g_snapHdr->reqWrite : 0u, g_snapHdr ? g_snapHdr->reqDone : 0u, g_snapHdr ? g_snapHdr->reqDup : 0u, g_snapHdr ? g_snapHdr->reqRefused : 0u);
        if (!g_hookCalls[1] && !g_hookCalls[2]) Log("ocean snap early: no post call in 10 s - the C++ Game_OnMove did not run ([game_world] replace=1 with row 102 Game_OnMove needed)");
        Log("COMP ocean.snap mode=%s calls=%u fallback=%u bad=%u", g_snapMode ? "remote64" : "off", g_totalExact, g_totalLocal, g_cmpBitCalls);
        g_posted[1] = g_posted[2] = g_hookCalls[1] = g_hookCalls[2] = g_postSkipLearn = g_postDedup = g_postFault = 0;
        g_learnHit[1] = g_learnHit[2] = g_learnNone = 0; g_waits = g_waitHits = 0; g_waitUsSum = g_waitUsMax = 0; g_leadUsSum = 0; g_leadUsMin = 1e18; g_leadN = 0;
    }
    g_snapExact = g_snapLocal = g_snapNoSkip = 0; memset(g_snapMiss, 0, sizeof g_snapMiss);
    g_cmpN = g_cmpBitCalls = 0; g_cmpBitFloats = 0; g_cmpMaxAbs = 0; g_cmpSq = 0; g_cmpSqN = 0; g_newUs = 0; g_newN = 0;
}
// new path: true = vectors 1 (and 2 on a hit) are filled; false = the caller runs the old full advance
bool SnapAdvance(uint8_t* self, Legacy32_FloatVec* v, float time, bspo::Fpu fpu, const bspo::SpectrumIn& in) {
    if (!g_skipField) { ++g_snapNoSkip; return false; }   // RefreshGridTiles runs this frame: it needs displacement + slope
    const SimTrack* st = SimFor(self, false);
    if (!st) { ++g_snapNoSkip; return false; }
    const uint32_t fpuId = fpu == bspo::Fpu::Pc24 ? 1u : 0u;
    oceansnap::Pick p = oceansnap::Read(g_snapHdr, st->id, st->gen, fpuId, time, g_snH, g_snD);
    if (g_early && p.miss != oceansnap::MISS_NONE && p.miss != oceansnap::MISS_NO_MAPPING) {   // finish9_sea_1412: was it posted? wait <= snap_wait_us
        bool other = false;
        const EarlyPost* ep = FindPost(static_cast<uint32_t>(st - g_sims), st->frame, oceansnap::Bits(time), other);
        if (!ep) p.miss = other ? oceansnap::MISS_POSTED_OTHER_TIME : oceansnap::MISS_NOT_POSTED;
        else if (!g_snapHdr->workerUp) p.miss = oceansnap::MISS_NO_WORKER;
        else {
            LARGE_INTEGER w0, w1; QueryPerformanceCounter(&w0); w1 = w0;
            while (g_snapHdr->reqRead <= ep->idx && Us(w0, w1) < g_waitUs) { _mm_pause(); QueryPerformanceCounter(&w1); }
            const double wu = Us(w0, w1);
            ++g_waits; g_waitUsSum += wu; if (wu > g_waitUsMax) g_waitUsMax = wu;
            p = oceansnap::Read(g_snapHdr, st->id, st->gen, fpuId, time, g_snH, g_snD);
            if (p.miss == oceansnap::MISS_NONE) ++g_waitHits;
            else if (p.miss == oceansnap::MISS_TIME) p.miss = oceansnap::MISS_LATE;
        }
    }
    if (g_early) {   // lead time of this frame's request (posted -> asked)
        bool other = false;
        if (const EarlyPost* ep = FindPost(static_cast<uint32_t>(st - g_sims), st->frame, oceansnap::Bits(time), other)) {
            LARGE_INTEGER n; QueryPerformanceCounter(&n); const double l = Us(ep->at, n);
            g_leadUsSum += l; ++g_leadN; if (l < g_leadUsMin) g_leadUsMin = l;
        }
    }
    if (p.miss != oceansnap::MISS_NONE) {
        ++g_snapMiss[p.miss < oceansnap::MISS_COUNT_ ? p.miss : 0];
        if (g_snapMissLogged[p.miss] < 40) {
            ++g_snapMissLogged[p.miss];
            Log("ocean snap: miss #%u '%s': ocean %u gen %u fpu %u time %.6f frame %u, nearest slot time %.6f, host slots written %u -> local height-only",
                g_snapMissLogged[p.miss], oceansnap::MissName(p.miss), st->id, st->gen, fpuId, double(time), st->frame, double(p.bestTime),
                g_snapHdr ? g_snapHdr->written : 0u);
        }
        bspo::advance(in, time, bspo::SpectrumOut{v[1].begin, nullptr, nullptr}, fpu, bspo::Impl::Best);
        ++g_snapLocal; ++g_totalLocal;
        return true;
    }
    memcpy(v[1].begin, g_snH, sizeof g_snH);
    memcpy(v[2].begin, g_snD, sizeof g_snD);
    ++g_snapExact; ++g_totalExact;
    if (g_snapCompare) {
        bspo::advance(in, time, bspo::SpectrumOut{g_cmpH, nullptr, nullptr}, fpu, bspo::Impl::Best);
        ++g_cmpN;
        uint32_t bits = 0;
        for (uint32_t i = 0; i < oceansnap::kGridFloats; i += 2) {   // heights = real parts
            if (memcmp(&g_cmpH[i], &g_snH[i], 4)) ++bits;
            const float d = fabsf(g_cmpH[i] - g_snH[i]);
            if (d > g_cmpMaxAbs) g_cmpMaxAbs = d;
            g_cmpSq += double(d) * d; ++g_cmpSqN;
        }
        if (bits) {
            ++g_cmpBitCalls; g_cmpBitFloats += bits;
            if (g_cmpLogged < 40) { ++g_cmpLogged; Log("ocean snap: COMPARE exact slot differs from local in %u heights (time %.6f frame %u)", bits, double(time), st->frame); }
        }
    }
    return true;
}

void __fastcall AdvanceHook(uint8_t* self, void*, float time) {    if (g_calls == 0) LogConsumer(self);
    Stats(time);
    if (!At<uint8_t>(kEnabledByte)) return;                          // like the original
    Legacy32_FloatVec* v = reinterpret_cast<Legacy32_FloatVec*>(self + 0x0C);
    for (int j = 0; j < 6; ++j) {
        if (!Ptr(v[j].begin) || static_cast<size_t>(v[j].end - v[j].begin) != kExpect[j]) {
            if (++g_badSize <= 10) Log("ocean: vector %d has %d floats (expected %u): original used", j, Ptr(v[j].begin) ? int(v[j].end - v[j].begin) : -1, unsigned(kExpect[j]));
            Original(self, time);
            return;
        }
    }
    uint16_t cwRaw = 0;
    __asm { fnstcw cwRaw }                                            // x87 CW as the exe code sees it (README 5.6)
    LARGE_INTEGER a0; QueryPerformanceCounter(&a0);                  // main-thread time of this Advance (new path us/call)
    if (g_early) Learn(self, time);                                  // finish9_sea_1412: which game clock gave this time
    if (g_hostShadow) HostShadow(self, v, time, cwRaw);              // R9 B1: before this frame's texture upload
    const bspo::Fpu fpu = (cwRaw & 0x0300) == 0 ? bspo::Fpu::Pc24 : bspo::Fpu::Pc53;   // PC bits 00 = 24; 10/11 = 53/64 -> Pc53 (ocean-64 checked)
    const bspo::SpectrumIn in{v[0].begin, v[4].begin, v[5].begin};
    LARGE_INTEGER t0, t1, t2;
    bspo::shadow::Diff dh, dd, ds;
    uint32_t real = 0;
    float usOrig = 0, usLib = 0;
    if (g_replace && g_snapHdr && SnapAdvance(self, v, time, fpu, in)) {   // B3 stage 9
        LARGE_INTEGER a1; QueryPerformanceCounter(&a1);
        g_newUs += Us(a0, a1); ++g_newN;
        SnapLog();
        return;
    }
    if (g_replace) {
        QueryPerformanceCounter(&t0);
        // height_only: displacement / slope are not computed (only OceanBeams and the sea drawing read them: the drawn sea stands
        // still until the DX11 host draws it itself); the height grid is bit-identical (ocean-64 test_height_only_bit_exact)
        bspo::advance(in, time, bspo::SpectrumOut{v[1].begin, g_heightOnly ? nullptr : v[2].begin, g_heightOnly ? nullptr : v[3].begin}, fpu,
                      bspo::Impl::Best);
        QueryPerformanceCounter(&t1);
        usLib = static_cast<float>(Us(t0, t1));
        g_usLib += usLib;
    } else {
        QueryPerformanceCounter(&t0);
        Original(self, time);                                         // the game keeps using the original result
        QueryPerformanceCounter(&t1);
        bspo::advance(in, time, bspo::SpectrumOut{g_sh, g_sd, g_ss}, fpu, bspo::Impl::Best);
        QueryPerformanceCounter(&t2);
        usOrig = static_cast<float>(Us(t0, t1)); usLib = static_cast<float>(Us(t1, t2));
        g_usOrig += usOrig; g_usLib += usLib;
        dh = bspo::shadow::diff(v[1].begin, g_sh, bspo::shadow::kGrid);
        dd = bspo::shadow::diff(v[2].begin, g_sd, bspo::shadow::kGrid);
        ds = bspo::shadow::diff(v[3].begin, g_ss, bspo::shadow::kGrid);
        ++g_comparedCalls;
        const uint32_t d = dh.count + dd.count + ds.count;
        if (d) { ++g_diffCalls; g_diffFloats += d; }
        real = d ? RealDiff(v[1].begin, g_sh, 8192) + RealDiff(v[2].begin, g_sd, 8192) + RealDiff(v[3].begin, g_ss, 8192) : 0;
        if (real) { ++g_realCalls; g_realFloats += real; }
        // dumps: the first compared call and up to 20 calls with REAL differences (ocean_shadow_<call>.bin in the game folder)
        if (g_comparedCalls == 1 || (real && g_logDiff < 20)) {
            if (real) ++g_logDiff;
            char path[64]; snprintf(path, sizeof path, "ocean_shadow_%u.bin", g_calls);
            const float* orig[3] = {v[1].begin, v[2].begin, v[3].begin};
            const float* lib[3] = {g_sh, g_sd, g_ss};
            bspo::shadow::write_dump(path, g_calls, cwRaw, _mm_getcsr(), time, At<uint8_t>(kEnabledByte), static_cast<uint32_t>(bspo::best_impl()),
                                     v[0].begin, v[4].begin, v[5].begin, orig, lib);
        }
    }
    if (g_snapHdr) SnapLog();
    // OCEANSH lines: every call during the first 2 minutes, then every 60th call, and every call with a REAL difference
    // (each line still carries the bit-level counts and maxabs, so tiny PC24 slope differences stay visible)
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    const bool early = Us(g_firstQpc, now) < 120e6;
    if (early || g_calls % 60 == 0 || real) {
        char line[320];
        bspo::shadow::format_line(line, sizeof line, g_calls, static_cast<uint64_t>(Us(LARGE_INTEGER{}, now)), GetCurrentThreadId(), time, cwRaw,
                                  At<uint8_t>(kEnabledByte), g_replace ? "replace" : "shadow", dh, dd, ds, usOrig, usLib);
        Log("%s", line);
    }
}
}  // namespace

void Install() {
    char mode[16] = {};
    IniString("ocean", "mode", "shadow", mode, sizeof mode);
    g_replace = _stricmp(mode, "replace") == 0;
    g_heightOnly = IniInt("ocean", "height_only", 0) != 0;
    g_hostShadow = IniInt("ocean", "host_shadow", 0) != 0;
    QueryPerformanceFrequency(&g_freq);
    auto* p = reinterpret_cast<uint8_t*>(kSiteCall);
    if (memcmp(p, kOrig, sizeof kOrig) != 0) { Log("ocean: bytes at %08X are not the original call - NOT installed", kSiteCall); return; }
    DWORD old;
    if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) { Log("ocean: VirtualProtect failed %lu", GetLastError()); return; }
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&AdvanceHook) - (kSiteCall + 5));
    p[0] = 0xE8; memcpy(p + 1, &rel, 4);
    VirtualProtect(p, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    Log("ocean: call %08X -> AdvanceHook %08X, mode %s%s, library impl %s", kSiteCall, reinterpret_cast<uintptr_t>(&AdvanceHook),
        g_replace ? "replace" : "shadow", g_replace && g_heightOnly ? " height_only" : "", bspo::impl_name(bspo::best_impl()));
    if (g_hostShadow) {   // BuildInitial call sites -> BuildHook (gen + 1 and a new spectrum record)
        int n = 0;
        for (uintptr_t a : kBuildCalls) {
            auto* c = reinterpret_cast<uint8_t*>(a);
            int32_t crel; memcpy(&crel, c + 1, 4);
            if (c[0] != 0xE8 || a + 5 + crel != kBuildInitial) { Log("ocean: host_shadow: call at %08X is not call %08X - not hooked", a, kBuildInitial); continue; }
            DWORD old2;
            if (!VirtualProtect(c, 5, PAGE_EXECUTE_READWRITE, &old2)) continue;
            const int32_t nrel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&BuildHook) - (a + 5));
            memcpy(c + 1, &nrel, 4);
            VirtualProtect(c, 5, old2, &old2);
            FlushInstructionCache(GetCurrentProcess(), c, 5);
            ++n;
        }
        Log("ocean: host_shadow=1 (R9 B1): ocean ops 0x180/0x181/0x182 on the r4 ring, BuildInitial call sites hooked %d/3", n);
    }
    const bool b2Ini = IniInt("ocean", "b2_skip_upload", 0) != 0;
    // B3 stage 9 (finish9_sea_1412 REMOVE_OLD, CHUA THU): no switch of its own any more; on whenever the host fills the texture (B2)
    if (g_replace && g_hostShadow && b2Ini) {
        g_snapCompare = IniInt("ocean", "snap_compare", 0) != 0;
        g_waitUs = std::clamp(IniInt("ocean", "snap_wait_us", 45), 0, 50);
        char name[64]; oceansnap::MapName(name, sizeof name, GetCurrentProcessId());
        HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, oceansnap::kMappingBytes, name);
        void* view = m ? MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, oceansnap::kMappingBytes) : nullptr;   // the DLL writes the header + requests
        char en[64]; oceansnap::EventName(en, sizeof en, GetCurrentProcessId());
        g_snapEv = view ? CreateEventA(nullptr, FALSE, FALSE, en) : nullptr;
        if (!view || !g_snapEv) Log("ocean snap: mapping %s / event %s failed %lu - local heights (counted)", name, en, GetLastError());
        else {
            g_snapW = static_cast<oceansnap::Header*>(view);
            if (g_snapW->magic != oceansnap::kMagic) {
                g_snapW->version = oceansnap::kVersion; g_snapW->slotBytes = sizeof(oceansnap::Slot); g_snapW->slots = oceansnap::kSlots;
                oceansnap::Barrier(); g_snapW->magic = oceansnap::kMagic;
            }
            memcpy(&g_k01, reinterpret_cast<const void*>(0xD7A3A0), 8);
            oceansnap::g_postHook = &PostEarly;   // called by the C++ Game_OnMove (game_world), no byte patch
            g_snapHdr = g_snapW; g_early = true; g_snapMode = 1;
            g_snapW->dllEarly = 1;
            Log("ocean snap: mapping %s (%u bytes), event %s, early requests from the C++ Game_OnMove, 0.1 const %.17g, wait <= %d us, compare %d (CHUA THU)", name, oceansnap::kMappingBytes, en,
                g_k01, g_waitUs, g_snapCompare ? 1 : 0);
        }
    }
    if (b2Ini && !g_hostShadow) Log("ocean: b2_skip_upload=1 needs host_shadow=1 - B2 off");
    if (b2Ini && g_hostShadow) {   // trampoline: the 9 prologue bytes have no relative operands
        auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!t) { Log("ocean: B2 trampoline alloc failed - B2 off"); return; }
        memcpy(t, kRefreshOrig, sizeof kRefreshOrig);
        t[sizeof kRefreshOrig] = 0xE9;
        const int32_t trel = static_cast<int32_t>((kRefresh + sizeof kRefreshOrig) - (reinterpret_cast<uintptr_t>(t) + sizeof kRefreshOrig + 5));
        memcpy(t + sizeof kRefreshOrig + 1, &trel, 4);
        FlushInstructionCache(GetCurrentProcess(), t, 32);
        g_refreshTramp = reinterpret_cast<RefreshFn>(t);   // before the jmp goes in
        if (HookJmp("ocean B2 RefreshGridTiles", kRefresh, kRefreshOrig, sizeof kRefreshOrig, reinterpret_cast<const void*>(&RefreshHook))) {
            g_b2 = true;
            Log("ocean: B2 b2_skip_upload=1 (CHUA THU): the DX11 host fills the height texture when R4Header.oceanExt.owned == 1; ext max-merged");
        } else {
            g_refreshTramp = nullptr;
            Log("ocean: B2 off (RefreshGridTiles not hooked)");
        }
    }
}

void SetReplace(bool on) { g_replace = on; }
namespace test { void* HookAddr() { return reinterpret_cast<void*>(&AdvanceHook); } }
}  // namespace ultra::ocean
