// lg_anim64.h - LOGIC64 ANIM64 (claude2 b9_anim_bit64, 09/12/2026): B9 animation / actuator in the 64-bit worker
// (bsp_logic64.exe). Port = MOD\migrate\anim\drive\anim_drive.cpp (bit-exact to the exe in Unicorn at PC24 and PC53),
// built x64 in the worker and x86 in the DLL; both sides call the SAME solve functions below on the SAME record bytes.
// CHUA THU trong game.
//
// Ops 0x2C0..0x2C7 (NOT yet reserved in lg_ipc.h: logic-64 adds the line, see HOOK_NOTES.md):
//   OP_ANIM_BLOCK_IN   0x2C0  adapter -> worker, count = n, payload n x AnimBlockIn
//                             = every ActuatorBlock_Step 0x7DE3A0 of ONE phase-B list walk (0x8759B0), one tick
//   OP_ANIM_BLOCK_OUT  0x2C1  worker -> adapter, count = n, payload n x AnimBlockOut (same order)
//   OP_ANIM_POSE_IN    0x2C2  adapter -> worker, count = n items, payload = n self-sized pose items (AnimPoseHdr +
//                             AnimTrackRec[ntrack] each followed by its key bytes), SHADOW: the SamplePose 0xB77220
//                             calls sampled in one frame
//   OP_ANIM_POSE_OUT   0x2C3  worker -> adapter, count = n, payload n x AnimPoseOut (same order)
//   OP_ANIM_STATS      0x2C4  adapter: no payload; worker answers OP_ANIM_STATS count 1, one AnimStatsRec
// Rules of lg_ipc.h / bsp-64bit-ipc-rules: fixed-width types only, pack(4), same size x86 / x64 (static_assert), no
// pointers: every "address" is a 32-bit game address used as an id and as the address the port sees inside its own
// region table (never dereferenced in the worker). The worker keeps NO per-object state (OP_RESET loses nothing).
// x87: pc = (fnstcw >> 8) & 3 of the CALLING game thread (0 = PC24 -> float core, 2 = PC53 -> double core; job threads
// run PC53, the device thread PC24: bsp-x87-worker-threads). Any other pc -> the item is not computed (flag).
#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "anim_drive.h"   // MOD\migrate\anim\drive (ad::Region, ad_block_step[_pc53], ad_sample_pose[_pc53])

namespace lg {

enum : uint16_t {
    OP_ANIM_BLOCK_IN = 0x2C0,
    OP_ANIM_BLOCK_OUT = 0x2C1,
    OP_ANIM_POSE_IN = 0x2C2,
    OP_ANIM_POSE_OUT = 0x2C3,
    OP_ANIM_STATS = 0x2C4,
};
constexpr uint32_t kAnimBlockBytes = 0x80;      // the actuator block object [0, 80h): 0x7DE3A0 reads / writes only here
constexpr uint32_t kAnimClockAddr = 0xF876A4;   // simulation clock (float) read by 0x7DE1E0
constexpr uint32_t kAnimMaxPerRec = 256;        // 256 x 148 B = 37 KB per BLOCK_IN record
constexpr uint32_t kAnimMaxKeys = 4096;         // per track; more -> the item is not posted
constexpr uint32_t kAnimGuard = 0x50;           // key bytes copied before / after the key array (2 keys each side)
enum : uint32_t {
    ANIM_F_BADPC = 1,      // pc not 0 / 2: nothing computed, state / outputs echoed
    ANIM_F_BADREC = 2,     // malformed item (sizes): nothing computed
    ANIM_F_UNSAFE = 4,     // AnimPoseSafe() said no: nothing computed (the adapter never posts such an item)
};

#pragma pack(push, 4)
struct AnimBlockIn {            // 148 B
    uint32_t key;               // 32-bit address of the actuator block (id + region address)
    uint32_t pc;
    float dt;
    float clock;                // [0xF876A4] at the moment the exe would have called the step
    uint32_t seq;               // adapter: index in its batch (echo)
    uint8_t blk[kAnimBlockBytes];
};
static_assert(offsetof(AnimBlockIn, key) == 0, "AnimBlockIn.key");
static_assert(offsetof(AnimBlockIn, pc) == 4, "AnimBlockIn.pc");
static_assert(offsetof(AnimBlockIn, dt) == 8, "AnimBlockIn.dt");
static_assert(offsetof(AnimBlockIn, clock) == 12, "AnimBlockIn.clock");
static_assert(offsetof(AnimBlockIn, seq) == 16, "AnimBlockIn.seq");
struct AnimBlockOut {           // 144 B
    uint32_t key, pc, seq, flags;
    uint8_t blk[kAnimBlockBytes];   // after the step
};
static_assert(offsetof(AnimBlockOut, key) == 0, "AnimBlockOut.key");
static_assert(offsetof(AnimBlockOut, pc) == 4, "AnimBlockOut.pc");
static_assert(offsetof(AnimBlockOut, seq) == 8, "AnimBlockOut.seq");
static_assert(offsetof(AnimBlockOut, flags) == 12, "AnimBlockOut.flags");
struct AnimPoseHdr {            // 112 B, then ntrack x (AnimTrackRec + keyBytes rounded up to 8)
    uint32_t bytes;             // whole item incl. this header, multiple of 8
    uint32_t key;               // group address (ecx of 0xB77220)
    uint32_t pc;
    float t;
    uint32_t seq;               // adapter id (echo)
    uint32_t arr;               // [group+10h]: the 9 track pointers
    uint32_t out[3];            // pos, rot, scale vectors (12 B each)
    uint32_t trk[9];            // [arr + 4i]
    uint32_t ntrack;            // distinct non-zero tracks that follow
    float before[9];            // the 3 output vectors before the call (the exe leaves a slot alone when its track is 0)
};
static_assert(offsetof(AnimPoseHdr, bytes) == 0, "AnimPoseHdr.bytes");
static_assert(offsetof(AnimPoseHdr, key) == 4, "AnimPoseHdr.key");
static_assert(offsetof(AnimPoseHdr, pc) == 8, "AnimPoseHdr.pc");
static_assert(offsetof(AnimPoseHdr, t) == 12, "AnimPoseHdr.t");
static_assert(offsetof(AnimPoseHdr, seq) == 16, "AnimPoseHdr.seq");
static_assert(offsetof(AnimPoseHdr, arr) == 20, "AnimPoseHdr.arr");
static_assert(offsetof(AnimPoseHdr, out) == 24, "AnimPoseHdr.out");
static_assert(offsetof(AnimPoseHdr, ntrack) == 72, "AnimPoseHdr.ntrack");
struct AnimTrackRec {           // 32 B
    uint32_t trk;               // track address; the port reads [trk+14h .. trk+24h)
    int32_t pre, post;          // +14h, +18h
    uint32_t keys;              // +1Ch
    int32_t n;                  // +20h
    uint32_t lo;                // first address of the copied key bytes (keys - guard before)
    uint32_t keyBytes;          // bytes copied from lo (guards included)
    uint32_t _pad;
};
static_assert(offsetof(AnimTrackRec, trk) == 0, "AnimTrackRec.trk");
static_assert(offsetof(AnimTrackRec, pre) == 4, "AnimTrackRec.pre");
static_assert(offsetof(AnimTrackRec, post) == 8, "AnimTrackRec.post");
static_assert(offsetof(AnimTrackRec, keys) == 12, "AnimTrackRec.keys");
static_assert(offsetof(AnimTrackRec, n) == 16, "AnimTrackRec.n");
static_assert(offsetof(AnimTrackRec, lo) == 20, "AnimTrackRec.lo");
static_assert(offsetof(AnimTrackRec, keyBytes) == 24, "AnimTrackRec.keyBytes");
static_assert(offsetof(AnimTrackRec, _pad) == 28, "AnimTrackRec._pad");
struct AnimPoseOut {            // 52 B
    uint32_t key, pc, seq, flags;
    float v[9];                 // pos xyz, rot xyz, scale xyz after the call
};
static_assert(offsetof(AnimPoseOut, key) == 0, "AnimPoseOut.key");
static_assert(offsetof(AnimPoseOut, pc) == 4, "AnimPoseOut.pc");
static_assert(offsetof(AnimPoseOut, seq) == 8, "AnimPoseOut.seq");
static_assert(offsetof(AnimPoseOut, flags) == 12, "AnimPoseOut.flags");
static_assert(offsetof(AnimPoseOut, v) == 16, "AnimPoseOut.v");
struct AnimStatsRec {           // 32 B, totals since OP_RESET
    uint32_t blockRecs, blocks, poseRecs, poses, bad, badPc, unsafe, _pad;
};
static_assert(offsetof(AnimStatsRec, blockRecs) == 0, "AnimStatsRec.blockRecs");
static_assert(offsetof(AnimStatsRec, blocks) == 4, "AnimStatsRec.blocks");
static_assert(offsetof(AnimStatsRec, poseRecs) == 8, "AnimStatsRec.poseRecs");
static_assert(offsetof(AnimStatsRec, poses) == 12, "AnimStatsRec.poses");
static_assert(offsetof(AnimStatsRec, bad) == 16, "AnimStatsRec.bad");
static_assert(offsetof(AnimStatsRec, badPc) == 20, "AnimStatsRec.badPc");
static_assert(offsetof(AnimStatsRec, unsafe) == 24, "AnimStatsRec.unsafe");
static_assert(offsetof(AnimStatsRec, _pad) == 28, "AnimStatsRec._pad");
#pragma pack(pop)
static_assert(sizeof(AnimBlockIn) == 148 && offsetof(AnimBlockIn, blk) == 20, "lg_anim64 AnimBlockIn");
static_assert(sizeof(AnimBlockOut) == 144 && offsetof(AnimBlockOut, blk) == 16, "lg_anim64 AnimBlockOut");
static_assert(sizeof(AnimPoseHdr) == 112 && offsetof(AnimPoseHdr, trk) == 36 && offsetof(AnimPoseHdr, before) == 76, "lg_anim64 AnimPoseHdr");
static_assert(sizeof(AnimTrackRec) == 32 && sizeof(AnimPoseOut) == 52 && sizeof(AnimStatsRec) == 32, "lg_anim64 records");

inline uint32_t AnimPad8(uint32_t n) { return (n + 7u) & ~7u; }

// Fields 0x7DE3A0 may write (block +11h; channels 28h/44h/60h: +4 pos, +8 moving, +18h stamp). The adapter writes back
// only these bytes and only where the answer differs from its snapshot: the list links (+8 / +0Ch) and every other
// byte stay as the game has them.
inline bool AnimBlockWritable(uint32_t off) {
    if (off == 0x11) return true;
    for (uint32_t c : {0x28u, 0x44u, 0x60u}) {
        if (off >= c + 4 && off < c + 9) return true;          // +4..+7 pos, +8 moving
        if (off >= c + 0x18 && off < c + 0x1C) return true;    // stamp
    }
    return false;
}

// ---------------------------------------------------------------------------------------------- solve (both sides)
inline void AnimBlockSolve(const AnimBlockIn& in, AnimBlockOut& out) {
    out.key = in.key; out.pc = in.pc; out.seq = in.seq; out.flags = 0;
    std::memcpy(out.blk, in.blk, kAnimBlockBytes);
    if (in.pc != 0 && in.pc != 2) { out.flags = ANIM_F_BADPC; return; }
    float clock = in.clock;
    ad::Region r[2] = {{in.key, in.key + kAnimBlockBytes, out.blk},
                       {kAnimClockAddr, kAnimClockAddr + 4, reinterpret_cast<uint8_t*>(&clock)}};
    if (in.pc == 2) ad_block_step_pc53(r, 2, in.key, in.dt);
    else ad_block_step(r, 2, in.key, in.dt);
}

// ---- AnimPoseSafe: may the port run on this item's copy? The key search 0xB75C10 is an interpolation search with no
// round limit: with key times it did not copy (out of the array) it can loop for ever (seen in the golden: exe faults in
// Unicorn, port on the copy never returns). It terminates, and reads keys only in [0, n], when the key times are finite
// and strictly increasing and the time it searches lies in [t0, tl]. That time is computed here exactly as
// track_sample<R> does before the search (inside: t; modes 2/3/4: the wrap 0xB75450 at the same precision; 0/1/5: no
// search). Anything else (NaN / inf t, mode 3 with t0 != 0, mode >= 6, unsorted keys, keys outside the copy) = unsafe.
namespace anim_safe {
inline float f(double v) { return static_cast<float>(v); }
inline float f(float v) { return v; }
inline int32_t ftol(double v) { return (v > -2147483649.0 && v < 2147483648.0) ? static_cast<int32_t>(v) : INT32_MIN; }
template <class R> float wrap(float t, float start, float end, int32_t* cyc) {   // = anim_drive.cpp wrap<R> (0xB75450)
    const float len = f(R(end) - start);
    if (len == 0.0f) { if (cyc) *cyc = 0; return start; }
    const double L = static_cast<double>(R(start) + t);
    const double x = static_cast<double>(R(t) / len);
    const float nturn = f(std::floor(x));
    const float res = f(R(L) - R(nturn) * len);
    if (cyc) {
        const R half = res > t ? R(0.5) : R(-0.5);
        const R w = (R(res) - t) / len + half;
        *cyc = static_cast<int32_t>(0u - static_cast<uint32_t>(ftol(static_cast<double>(w))));
    }
    return res;
}
template <class R> bool track(const uint8_t* keyCopy, int32_t n, int32_t pre, int32_t post, float t) {
    if (n <= 1) return n >= 0;
    auto T = [&](int32_t i) { float v; std::memcpy(&v, keyCopy + uint32_t(i) * 0x28u + 8u, 4); return v; };
    for (int32_t i = 0; i < n; ++i) {
        const float v = T(i);
        if (!(v - v == 0.0f)) return false;                     // NaN / inf
        if (i && !(v > T(i - 1))) return false;                 // strictly increasing
    }
    const float t0 = T(0), tl = T(n - 1);
    uint32_t mode;
    if (t0 > t) mode = uint32_t(pre);
    else if (t > tl) mode = uint32_t(post);
    else return true;                                            // inside (t is not NaN here: the compares above)
    float s;
    switch (mode) {
    case 0: case 1: case 5: return true;                         // no search
    case 2: s = wrap<R>(t, t0, tl, nullptr); break;
    case 3: {
        if (t0 != 0.0f) return false;
        int32_t cyc = 0;
        const float res = wrap<R>(t, t0, tl, &cyc);
        s = (cyc % 2) ? f((R(tl) - t0) - res) : res;
        break;
    }
    case 4: { int32_t cyc = 0; s = wrap<R>(t, t0, tl, &cyc); break; }
    default: return false;
    }
    return s >= t0 && s <= tl;
}
}  // namespace anim_safe

inline bool AnimPoseSafe(const uint8_t* p, uint32_t avail) {
    AnimPoseHdr h;
    if (avail < sizeof h) return false;
    std::memcpy(&h, p, sizeof h);
    if (h.bytes < sizeof h || h.bytes > avail || h.ntrack > 9 || (h.pc != 0 && h.pc != 2)) return false;
    uint32_t off = sizeof h;
    for (uint32_t i = 0; i < h.ntrack; ++i) {
        AnimTrackRec t;
        if (off + sizeof t > h.bytes) return false;
        std::memcpy(&t, p + off, sizeof t);
        off += sizeof t;
        if (t.keyBytes > h.bytes - off || t.n < 0 || uint32_t(t.n) > kAnimMaxKeys) return false;
        const uint32_t need = uint32_t(t.n) * 0x28u;
        if (t.n > 1 && (t.keys - t.lo > t.keyBytes || t.keyBytes - (t.keys - t.lo) < need)) return false;   // array inside the copy
        const uint8_t* kc = p + off + (t.keys - t.lo);
        if (t.n > 1 && !(h.pc == 2 ? anim_safe::track<double>(kc, t.n, t.pre, t.post, h.t) : anim_safe::track<float>(kc, t.n, t.pre, t.post, h.t)))
            return false;
        off += AnimPad8(t.keyBytes);
    }
    return true;
}

// One pose item at p (avail bytes readable). Region table: outputs first (what the call writes is what it reads back),
// group +10h, the pointer array, each track header, each key copy. An address outside every region reads the port's
// zero scratch (ad::Mem::trap): the adapter judges such an answer with the same function run x86 (see anim64.cpp).
inline bool AnimPoseSolve(const uint8_t* p, uint32_t avail, AnimPoseOut& out) {
    AnimPoseHdr h;
    if (avail < sizeof h) { std::memset(&out, 0, sizeof out); out.flags = ANIM_F_BADREC; return false; }
    std::memcpy(&h, p, sizeof h);
    out.key = h.key; out.pc = h.pc; out.seq = h.seq; out.flags = 0;
    std::memcpy(out.v, h.before, sizeof out.v);
    if (h.bytes < sizeof h || h.bytes > avail || (h.bytes & 7u) || h.ntrack > 9) { out.flags = ANIM_F_BADREC; return false; }
    if (h.pc != 0 && h.pc != 2) { out.flags = ANIM_F_BADPC; return false; }
    if (!AnimPoseSafe(p, avail)) { out.flags = ANIM_F_UNSAFE; return false; }
    struct TrkHead { int32_t pre, post; uint32_t keys; int32_t n; } th[9];
    ad::Region r[5 + 2 * 9];
    int nr = 0;
    float outv[9];
    std::memcpy(outv, h.before, sizeof outv);
    for (int i = 0; i < 3; ++i) r[nr++] = {h.out[i], h.out[i] + 12, reinterpret_cast<uint8_t*>(outv + 3 * i)};
    uint32_t arr = h.arr;
    r[nr++] = {h.key + 0x10, h.key + 0x14, reinterpret_cast<uint8_t*>(&arr)};
    uint32_t trk[9];
    std::memcpy(trk, h.trk, sizeof trk);
    r[nr++] = {h.arr, h.arr + 36, reinterpret_cast<uint8_t*>(trk)};
    uint32_t off = sizeof h;
    for (uint32_t i = 0; i < h.ntrack; ++i) {
        AnimTrackRec t;
        if (off + sizeof t > h.bytes) { out.flags = ANIM_F_BADREC; return false; }
        std::memcpy(&t, p + off, sizeof t);
        off += sizeof t;
        if (t.keyBytes > h.bytes - off) { out.flags = ANIM_F_BADREC; return false; }
        th[i] = {t.pre, t.post, t.keys, t.n};
        r[nr++] = {t.trk + 0x14, t.trk + 0x24, reinterpret_cast<uint8_t*>(&th[i])};
        // key bytes are read in place (const; the port never writes keys); Region::host is non-const by type only
        if (t.keyBytes) r[nr++] = {t.lo, t.lo + t.keyBytes, const_cast<uint8_t*>(p + off)};
        off += AnimPad8(t.keyBytes);
    }
    if (h.pc == 2) ad_sample_pose_pc53(r, nr, h.key, h.out[0], h.out[1], h.out[2], h.t);
    else ad_sample_pose(r, nr, h.key, h.out[0], h.out[1], h.out[2], h.t);
    std::memcpy(out.v, outv, sizeof out.v);
    return true;
}

}  // namespace lg

// ---------------------------------------------------------------------------------------------- worker module
#ifdef LG_ANIM64_WORKER
#include "lg_worker.h"
namespace lg {
struct AnimModule {
    AnimStatsRec st{};
};

inline void RegisterAnim(Worker& w, AnimModule& m) {
    w.OnReset([](void* p) { static_cast<AnimModule*>(p)->st = AnimStatsRec{}; }, &m);
    w.RegisterOp(OP_ANIM_BLOCK_IN, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<AnimModule*>(p);
        const uint64_t have = r->size - sizeof(LgRec);
        if (r->count == 0 || r->count > 4096 || uint64_t(r->count) * sizeof(AnimBlockIn) > have) { ++m.st.bad; return; }
        LgRec* res = out.Reserve(OP_ANIM_BLOCK_OUT, r->count * uint32_t(sizeof(AnimBlockOut)), r->tick, r->count);
        if (!res) return;   // ring full: the tick ends failed, the adapter computes locally
        const AnimBlockIn* in = Payload<AnimBlockIn>(r);
        AnimBlockOut* o = Payload<AnimBlockOut>(res);
        for (uint32_t i = 0; i < r->count; ++i) {
            AnimBlockIn q;
            AnimBlockOut a;
            std::memcpy(&q, in + i, sizeof q);   // ring payload is 8-aligned, records pack(4): copy, no aliasing games
            AnimBlockSolve(q, a);
            if (a.flags & ANIM_F_BADPC) ++m.st.badPc;
            std::memcpy(o + i, &a, sizeof a);
        }
        ++m.st.blockRecs;
        m.st.blocks += r->count;
    }, &m);
    w.RegisterOp(OP_ANIM_POSE_IN, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<AnimModule*>(p);
        const uint32_t have = r->size - uint32_t(sizeof(LgRec));
        if (r->count == 0 || r->count > 65536) { ++m.st.bad; return; }
        LgRec* res = out.Reserve(OP_ANIM_POSE_OUT, r->count * uint32_t(sizeof(AnimPoseOut)), r->tick, r->count);
        if (!res) return;
        const uint8_t* q = reinterpret_cast<const uint8_t*>(r + 1);
        AnimPoseOut* o = Payload<AnimPoseOut>(res);
        uint32_t off = 0;
        for (uint32_t i = 0; i < r->count; ++i) {
            AnimPoseOut a{};
            const bool ok = off < have && AnimPoseSolve(q + off, have - off, a);
            if (!ok && (a.flags & ANIM_F_BADPC)) ++m.st.badPc;
            if (!ok && (a.flags & ANIM_F_UNSAFE)) ++m.st.unsafe;
            if (!ok && !(a.flags & (ANIM_F_BADPC | ANIM_F_UNSAFE))) {
                ++m.st.bad;
                if (off >= have) { std::memset(&a, 0, sizeof a); a.flags = ANIM_F_BADREC; }
            }
            std::memcpy(o + i, &a, sizeof a);
            uint32_t bytes = 0;
            if (off + 4 <= have) std::memcpy(&bytes, q + off, 4);
            if (bytes < sizeof(AnimPoseHdr) || (bytes & 7u)) bytes = have;   // malformed: the rest of the record is lost
            off += bytes;
        }
        ++m.st.poseRecs;
        m.st.poses += r->count;
    }, &m);
    w.RegisterOp(OP_ANIM_STATS, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<AnimModule*>(p);
        if (LgRec* res = out.Reserve(OP_ANIM_STATS, sizeof(AnimStatsRec), r->tick, 1)) std::memcpy(res + 1, &m.st, sizeof m.st);
    }, &m);
}
}  // namespace lg
#endif
