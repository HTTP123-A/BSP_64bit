// ocean_snap_ipc.h - ocean64_1412 (B3 stage 9, CHUA THU): the 64-bit side computes the sea, the 32-bit main thread reads heights.
// Mapping "Local\bsp_ocean_snap_<game pid>", made by the DLL ([ocean] snap=1|2), opened by the host (bsp_r4host / BSP.exe s2 /
// in-process lib) when it gets an ocean spectrum (retried). Only the host writes slots, only the DLL reads them; nobody waits.
//
// REMOVE_OLD (finish9_sea_1412): the ring-thread EXACT / PREDICTED slots (guess t + (t - t_prev)) and the lag mode are gone; only
// the host worker writes KIND_EARLY slots for times the DLL posted (KIND_EXACT / KIND_PREDICTED / MISS_TOO_OLD stay as numbers).
// Each slot: height (64x64 complex, = vector j=1 of the sim) + displacement (j=2). Slope is not sent (only RefreshGridTiles /
// UploadHeightTexture read it, and with B2 the host fills the texture itself).
// Seqlock per slot: seq odd while the host writes; the reader copies and re-reads seq, a torn copy is thrown away (local fallback).
// finish9_sea_1412 (v2, CHUA THU): early requests. As soon as the game clock of the frame is final (after Game_ScaleFrameDelta /
// RunFixedSimulationSteps) the DLL computes the exact Advance time with the exe's own x87 arithmetic and posts it in req[]
// (+ SetEvent "Local\bsp_ocean_snap_ev_<pid>"); a host worker thread computes that grid (~45 us) and writes a KIND_EARLY slot
// before Ocean_Update asks for it. No guessing. dllEarly = 1: the host ring thread stops writing EXACT/PREDICTED slots.
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#if defined(_MSC_VER)
#include <intrin.h>
#include <emmintrin.h>
#endif

namespace oceansnap {
constexpr uint32_t kMagic = 0x50534E4F;   // 'ONSP'
constexpr uint32_t kVersion = 2;   // v2 (finish9_sea_1412): request ring + KIND_EARLY
constexpr uint32_t kGridFloats = 8192;    // 64x64 complex
constexpr uint32_t kSlots = 8;   // 2 writes per frame -> ~4 frames of history
enum : uint32_t { KIND_EXACT = 1, KIND_PREDICTED = 2, KIND_EARLY = 3 };
constexpr uint32_t kReqs = 16;   // early requests in flight (DLL posts 1..2 per frame)
struct Req {                     // written by the DLL only (seqlock), read by the host worker
    volatile uint32_t seq;
    uint32_t oceanId, gen, fpu, timeBits, frame, source;   // frame = the Advance frame this time is for (SimTrack.frame + 1)
    uint32_t postUs;                                       // DLL: low 32 bits of the post time in us (log)
};
static_assert(sizeof(Req) == 32, "oceansnap req");

struct Slot {                      // 64 + 2*32768 bytes
    volatile uint32_t seq;         // odd = being written
    uint32_t oceanId, gen;
    uint32_t fpu;                  // 1 = PC24, 0 = PC53 (bspo_host_advance)
    uint32_t timeBits;             // float time the grid is for (bit pattern: exact match)
    uint32_t frame;                // OceanTimeRec.frame this slot came from (EXACT: same frame, PREDICTED: frame + 1)
    uint32_t kind;                 // KIND_*
    uint32_t hostUs;               // host us for this advance (log)
    uint32_t _pad[8];
    float height[kGridFloats];
    float disp[kGridFloats];
};
struct Header {
    uint32_t magic, version, slotBytes, slots;
    volatile uint32_t hostAttached;   // host: 1 once mapped (0 again when it exits cleanly)
    volatile uint32_t writeIndex;     // host: next slot to write (round robin)
    volatile uint32_t written;        // host: slots written in total
    uint32_t hostPid;
    volatile uint32_t reqWrite;       // DLL: requests posted in total (req[reqWrite % kReqs] is the next one)
    volatile uint32_t reqRead;        // host worker: requests finished (computed or refused)
    volatile uint32_t reqBusy;        // host worker: index + 1 of the request being computed now (0 = idle)
    volatile uint32_t dllEarly;       // DLL: 1 = early mode (host ring thread writes no EXACT / PREDICTED slots)
    volatile uint32_t workerUp;       // host: 1 while the worker thread runs
    volatile uint32_t reqDone, reqRefused, reqDup;   // host worker counters (log)
    Req req[kReqs];
    Slot slot[kSlots];
};
static_assert(sizeof(Slot) == 64 + 8 * kGridFloats, "oceansnap slot");
static_assert(sizeof(Header) % 64 == 0, "oceansnap header");
constexpr uint32_t kMappingBytes = static_cast<uint32_t>(sizeof(Header));

inline void MapName(char* out, size_t n, unsigned long pid) {
#if defined(_MSC_VER)
    sprintf_s(out, n, "Local\\bsp_ocean_snap_%lu", pid);
#else
    snprintf(out, n, "Local\\bsp_ocean_snap_%lu", pid);
#endif
}
inline void EventName(char* out, size_t n, unsigned long pid) {
#if defined(_MSC_VER)
    sprintf_s(out, n, "Local\\bsp_ocean_snap_ev_%lu", pid);
#else
    snprintf(out, n, "Local\\bsp_ocean_snap_ev_%lu", pid);
#endif
}
inline uint32_t Bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
inline float FromBits(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

inline void Barrier() {
#if defined(_MSC_VER)
    _ReadWriteBarrier();
#if defined(_M_X64) || defined(_M_IX86)
    _mm_mfence();
#endif
#else
    __sync_synchronize();
#endif
}

// ---- host (only writer)
inline void Init(Header* h, uint32_t hostPid) {
    if (h->magic == kMagic && h->version == kVersion) { h->hostPid = hostPid; Barrier(); h->hostAttached = 1; return; }
    memset(h, 0, sizeof(Header));
    h->magic = kMagic; h->version = kVersion; h->slotBytes = sizeof(Slot); h->slots = kSlots; h->hostPid = hostPid;
    Barrier(); h->hostAttached = 1;
}
inline void Write(Header* h, uint32_t oceanId, uint32_t gen, uint32_t fpu, float time, uint32_t frame, uint32_t kind,
                  const float* height, const float* disp, uint32_t hostUs) {
    Slot& s = h->slot[h->writeIndex % kSlots];
    s.seq = s.seq + 1; Barrier();   // odd
    s.oceanId = oceanId; s.gen = gen; s.fpu = fpu; s.timeBits = Bits(time); s.frame = frame; s.kind = kind; s.hostUs = hostUs;
    memcpy(s.height, height, 4 * kGridFloats);
    if (disp) memcpy(s.disp, disp, 4 * kGridFloats); else memset(s.disp, 0, 4 * kGridFloats);
    Barrier(); s.seq = s.seq + 1;   // even
    h->writeIndex = h->writeIndex + 1; h->written = h->written + 1;
}

// ---- early requests: DLL posts (single writer), host worker takes (single reader); returns the request index
inline uint32_t Post(Header* h, uint32_t oceanId, uint32_t gen, uint32_t fpu, float time, uint32_t frame, uint32_t source, uint32_t postUs) {
    const uint32_t w = h->reqWrite;
    Req& q = h->req[w % kReqs];
    q.seq = q.seq + 1; Barrier();
    q.oceanId = oceanId; q.gen = gen; q.fpu = fpu; q.timeBits = Bits(time); q.frame = frame; q.source = source; q.postUs = postUs;
    Barrier(); q.seq = q.seq + 1; Barrier();
    h->reqWrite = w + 1;
    return w;
}
// host: copy request i (false = torn / overwritten: refused)
inline bool Take(const Header* h, uint32_t i, Req& out) {
    const Req& q = h->req[i % kReqs];
    const uint32_t s1 = q.seq; Barrier();
    out.oceanId = q.oceanId; out.gen = q.gen; out.fpu = q.fpu; out.timeBits = q.timeBits; out.frame = q.frame; out.source = q.source; out.postUs = q.postUs;
    Barrier();
    return !(s1 & 1) && q.seq == s1 && h->reqWrite - i <= kReqs;
}

// ---- DLL (reader, never waits)
enum Miss : uint32_t {   // why no slot was taken (the DLL logs the first 40 of each)
    MISS_NONE = 0, MISS_NO_MAPPING, MISS_NO_HOST, MISS_NO_OCEAN, MISS_GEN, MISS_FPU, MISS_TIME, MISS_TOO_OLD, MISS_TORN,
    MISS_NOT_POSTED, MISS_POSTED_OTHER_TIME, MISS_LATE, MISS_NO_WORKER, MISS_COUNT_   // v2 early mode (DLL side)
};
inline const char* MissName(uint32_t m) {
    static const char* k[] = {"none", "no mapping", "host not attached", "no slot of this ocean", "spectrum gen differs",
                              "x87 precision differs", "no slot at this time", "newest slot too old (lag)", "slot changed while copied",
                              "early: no request posted this frame", "early: posted time differs from the Advance time",
                              "early: host not done within the wait", "early: host worker not running"};
    return m < MISS_COUNT_ ? k[m] : "?";
}
struct Pick {
    uint32_t miss = MISS_NONE;
    uint32_t kind = 0, frame = 0, timeBits = 0, hostUs = 0;
    bool exact = false;             // the grid is for exactly the asked time (bit-identical to a local advance)
    float bestTime = 0;             // nearest time seen (log)
};
// exact time only (REMOVE_OLD: the lag mode is gone). height (and disp when not null) are written only when a slot is taken.
inline Pick Read(const Header* h, uint32_t oceanId, uint32_t gen, uint32_t fpu, float time, float* height, float* disp) {
    Pick p;
    if (!h || h->magic != kMagic || h->version != kVersion) { p.miss = MISS_NO_MAPPING; return p; }
    if (!h->hostAttached) { p.miss = MISS_NO_HOST; return p; }
    const uint32_t tb = Bits(time);
    int exact = -1; bool anyOcean = false, anyGen = false, anyFpu = false;
    for (uint32_t i = 0; i < kSlots; ++i) {
        const Slot& s = h->slot[i];
        if (s.seq & 1) continue;
        if (s.oceanId != oceanId) continue;
        anyOcean = true;
        if (s.gen != gen) continue;
        anyGen = true;
        if (s.fpu != fpu) continue;
        anyFpu = true;
        if (s.timeBits == tb) { exact = static_cast<int>(i); break; }
        if (p.bestTime == 0 || (FromBits(s.timeBits) - time) * (FromBits(s.timeBits) - time) < (p.bestTime - time) * (p.bestTime - time)) p.bestTime = FromBits(s.timeBits);
    }
    if (exact < 0) {
        p.miss = !anyOcean ? MISS_NO_OCEAN : !anyGen ? MISS_GEN : !anyFpu ? MISS_FPU : MISS_TIME;
        return p;
    }
    const Slot& s = h->slot[exact];
    const uint32_t s1 = s.seq;
    Barrier();
    p.kind = s.kind; p.frame = s.frame; p.timeBits = s.timeBits; p.hostUs = s.hostUs;
    const bool idOk = s.oceanId == oceanId && s.gen == gen && s.fpu == fpu;
    memcpy(height, s.height, 4 * kGridFloats);
    if (disp) memcpy(disp, s.disp, 4 * kGridFloats);
    Barrier();
    if ((s1 & 1) || s.seq != s1 || !idOk || s.timeBits != tb) { p.miss = MISS_TORN; return p; }   // slot rewritten after the scan
    p.exact = true;
    return p;
}
}  // namespace oceansnap
