// world_shots_exe.h - where world_shots READS the exe's projectiles and guns (claude_sub world_projectiles, 14/12/2026). CHUA THU in game.
// Only reads, never writes, never calls exe code. Proof of every offset: MOD\agents\claude_sub\world_projectiles\FACTS.md. x86, game thread.
// Lists: the exe's own tick registry (walk 0x875CB7): group 0 holds the projectiles, group 3 the guns. The place of the tick node inside
// its object (n - e) tells the family without touching the object: 244h bullets, 3E4h bomb family, 310h guns / devices.
// The lists keep their order from tick to tick, so the last walk's nodes are used as PREFETCH hints (never to decide anything): the cost of
// such a walk is cache misses, and this lets them overlap.
#pragma once
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include <xmmintrin.h>
#include "../../entry_x64/common/world_shots_link.h"

namespace ultra::wshots_exe {
using namespace ::wshots;

constexpr uint32_t kStepCounter = 0xF876B0, kSimClock = 0xF876A4;
constexpr uint32_t kSentinel = 0xF876F4, kGroupStride = 0x68, kGroups = 5;   // tail sentinel of group k; first node = [sentinel - 2Ch]
constexpr uint32_t kShotGroup = 0, kGunGroup = 3;
constexpr uint32_t kMaxWalk = 65536, kHintCap = 16384;
constexpr uint32_t kAhead = 4;                                  // objects prefetched ahead; their nodes twice as far

inline uint32_t R32(uint32_t a) { return *reinterpret_cast<const volatile uint32_t*>(a); }
inline uint32_t R16(uint32_t a) { return *reinterpret_cast<const volatile uint16_t*>(a); }
inline uint32_t R8(uint32_t a) { return *reinterpret_cast<const volatile uint8_t*>(a); }
inline bool LooksPtr(uint32_t p) { return p >= 0x10000 && !(p & 3); }       // no upper limit: the exe may use addresses above 2 GB
inline bool Finite(uint32_t bits) { return (bits & 0x7F800000u) != 0x7F800000u; }
inline void Pf(uint32_t a) { _mm_prefetch(reinterpret_cast<const char*>(a), _MM_HINT_T0); }

enum Family : uint32_t { kOther = 0, kBullet = 1, kBomb = 2, kGun = 3 };
inline uint32_t FamilyOf(uint32_t nodeOffset) { return nodeOffset == 0x244 ? kBullet : nodeOffset == 0x3E4 ? kBomb : nodeOffset == 0x310 ? kGun : kOther; }
inline uint32_t NodeOffset(uint32_t fam) { return fam == kBullet ? 0x244 : fam == kBomb ? 0x3E4 : 0x310; }

// where / why an object was left out (the DLL logs the first 40)
enum Stage : uint32_t {
    kStNone = 0, kStLive, kStKind, kStSelf, kStHead, kStClass, kStPos, kStVel, kStFlight, kStAttacker, kStBomb, kStGunHead, kStGunMode, kStGunAngles,
    kStReload, kStRounds, kStNodeElem, kStNodeNext, kStageCount
};
inline const char* StageName(uint32_t s) {
    static const char* const n[kStageCount] = {"-", "live flags +5Dh/+5Eh/+BDh", "class id +C4h", "self word S+CCh", "side/gun id/parent +54h/+58h/+3Ch",
        "class desc S+4", "position S+60h", "velocity S+8", "flight time / water S+54h/S+44h", "attacker S+ACh", "bomb part +458h..+510h",
        "gun part +3B8h..+474h", "fire mode [+3B4h]+4", "gun angles +480h..+498h", "reload [+414h]/[+418h]", "rounds [[+3B4h]+Ch]", "node element +28h", "node next +8"};
    return s < kStageCount ? n[s] : "?";
}
enum Why : uint32_t { kFault = 0, kBadKind, kBadSelf, kNotFinite, kBadPointer, kBadCount, kWhyCount };
inline const char* WhyName(uint32_t w) {
    static const char* const n[kWhyCount] = {"ACCESS FAULT", "unexpected class id", "self word is not the object", "not finite", "not a pointer", "count out of range"};
    return w < kWhyCount ? n[w] : "?";
}
struct Refusal { uint32_t entity, kind, family, stage, why, addr, value; };

// what a walk leaves behind; static in the DLL, ~140 KB
struct Gather {
    uint32_t hint[2][kHintCap], hints[2];              // last walk: node | family, per walked group (shots, guns)
    uint32_t fresh[kHintCap];                          // the walk in progress
    uint32_t bad[64], badUntil[64], bads;              // refused objects are not tried again for a while (an exception per tick costs more than the rest)
    uint32_t clsKey[256], clsIdx[256], clsStamp[256], stamp;
    uint32_t seenKind[2][64];                          // rows per class id: [0] shots, [1] guns (census)
    uint32_t groupNodes[kGroups][4];                   // census of all groups: nodes per family
    uint32_t dying, left, nodes, candidates;           // this frame: skipped as the exe skips them / over the cap / nodes walked / objects that should give a row
    Refusal log[40]; uint32_t logs;                    // this frame
    uint32_t refused, faults;                          // this frame
};

inline bool IsBad(Gather& g, uint32_t e, uint32_t frame) {
    for (uint32_t i = 0; i < g.bads; i++) if (g.bad[i] == e) {
        if (static_cast<int32_t>(g.badUntil[i] - frame) > 0) return true;
        g.bads--; g.bad[i] = g.bad[g.bads]; g.badUntil[i] = g.badUntil[g.bads]; return false;
    }
    return false;
}
inline void Refuse(Gather& g, const Refusal& r, uint32_t frame) {
    g.refused++; if (r.why == kFault) g.faults++;
    if (g.logs < 40) g.log[g.logs++] = r;
    if (g.bads == 64) {                                // full: drop the outdated ones, else the oldest entry
        uint32_t k = 0;
        for (uint32_t i = 0; i < 64; i++) if (static_cast<int32_t>(g.badUntil[i] - frame) > 0) { g.bad[k] = g.bad[i]; g.badUntil[k++] = g.badUntil[i]; }
        if (k == 64) { k = 63; memmove(g.bad, g.bad + 1, 63 * 4); memmove(g.badUntil, g.badUntil + 1, 63 * 4); }
        g.bads = k;
    }
    g.bad[g.bads] = r.entity; g.badUntil[g.bads++] = frame + 200;
}
inline int FaultFilter(EXCEPTION_POINTERS* p, uint32_t& addr) {
    const EXCEPTION_RECORD& x = *p->ExceptionRecord;
    if (x.ExceptionCode != static_cast<DWORD>(EXCEPTION_ACCESS_VIOLATION)) return EXCEPTION_CONTINUE_SEARCH;
    addr = x.NumberParameters >= 2 ? static_cast<uint32_t>(x.ExceptionInformation[1]) : 0;
    return EXCEPTION_EXECUTE_HANDLER;
}
inline bool ShotKind(uint32_t fam, uint32_t k) { return fam == kBullet ? (k == 0x29 || k == 0x32) : (k >= 0x2A && k <= 0x2C) || k == 0x31 || k == 0x33 || k == 0x34; }
inline bool GunKind(uint32_t k) { return k >= 0x20 && k <= 0x28; }
inline bool Decoy(uint32_t k) { return k >= 0x2D && k <= 0x30; }            // dummies share the bomb layout: not ours, no complaint

// class desc -> index + 1 in the frame's table (read once per frame and class)
inline uint32_t ClassIndex(Gather& g, Frame& f, uint32_t c) {
    uint32_t s = ((c >> 4) * 0x9E3779B1u) >> 24;
    while (g.clsStamp[s] == g.stamp) {                 // ends: at most kClassCap = 128 of the 256 places are used per frame
        if (g.clsKey[s] == c) return g.clsIdx[s];
        s = (s + 1) & 255;
    }
    const uint32_t i = f.h.classes;
    if (i >= kClassCap) return 0;
    f.cls[kCKind][i] = (R32(c + 8) & 0xFFFF) | (R8(c + 0x20) ? 0x10000u : 0);
    f.cls[kCTimeScale][i] = R32(c + 0x5C); f.cls[kCLife][i] = R32(c + 0x54); f.cls[kCSpeed][i] = R32(c + 0x50); f.cls[kCKey][i] = c;
    g.clsStamp[s] = g.stamp; g.clsKey[s] = c; g.clsIdx[s] = i + 1; f.h.classes = i + 1;
    return i + 1;
}

// One object under its own guard -> 1 row written, 0 skipped as the exe skips it, -1 refused (r filled). No objects with destructors here.
#define WSHOTS_NO(reason, at, v) do { r = Refusal{e, kind, fam, stage, reason, at, v}; return -1; } while (0)
inline int ReadShot(Gather& g, Frame& f, uint32_t e, uint32_t fam, Refusal& r) {
    volatile uint32_t stage = kStLive; uint32_t kind = 0xFFFFFFFFu, addr = 0;
    __try {
        if (R8(e + 0x5E) || !R8(e + 0xBD)) return 0;
        stage = kStKind; kind = R32(e + 0xC4);
        if (!ShotKind(fam, kind)) { if (Decoy(kind)) return 0; WSHOTS_NO(kBadKind, e + 0xC4, kind); }
        const uint32_t S = e + (fam == kBullet ? 0x170 : 0x310), i = f.h.shots;
        stage = kStSelf; const uint32_t self = R32(S + 0xCC); if (self != e) WSHOTS_NO(kBadSelf, S + 0xCC, self);
        stage = kStHead; const uint32_t side = R32(e + 0x54), parent = R32(e + 0x3C);
        f.shot[kSGunId][i] = R32(e + 0x58);
        uint32_t info = kind | (side < 255 ? side : 255) << 8 | (R8(e + 0x5D) ? kShotDead : 0) | (parent ? kShotCarried : 0);
        stage = kStClass; const uint32_t c = R32(S + 4); if (!LooksPtr(c)) WSHOTS_NO(kBadPointer, S + 4, c);
        f.shot[kSCls][i] = ClassIndex(g, f, c);
        for (uint32_t k = 0; k < 3; k++) {
            stage = kStPos; const uint32_t p = R32(S + 0x60 + 4 * k); if (!Finite(p)) WSHOTS_NO(kNotFinite, S + 0x60 + 4 * k, p);
            stage = kStVel; const uint32_t v = R32(S + 8 + 4 * k); if (!Finite(v)) WSHOTS_NO(kNotFinite, S + 8 + 4 * k, v);
            f.shot[kSPx + k][i] = p; f.shot[kSVx + k][i] = v;
        }
        stage = kStFlight; f.shot[kSFlight][i] = R32(S + 0x54); if (R8(S + 0x44)) info |= kShotWater;
        stage = kStAttacker; f.shot[kSAttacker][i] = R32(S + 0xAC);
        uint32_t link = parent, extra = 0;
        if (fam == kBomb) {
            stage = kStBomb; if (R8(e + 0x458)) info |= kShotArmed;
            if (kind == 0x2B) { extra = R32(e + 0x47C); if (!parent) link = R32(e + 0x510); } else extra = R32(e + 0x45C);
        } else info |= kShotArmed;
        f.shot[kSLink][i] = link; f.shot[kSExtra][i] = extra; f.shot[kSInfo][i] = info; f.shot[kSKey][i] = e;
        f.h.shots = i + 1; g.seenKind[0][kind]++;
        return 1;
    } __except (FaultFilter(GetExceptionInformation(), addr)) { r = Refusal{e, kind, fam, stage, kFault, addr, 0}; return -1; }
}

inline int ReadGun(Gather& g, Frame& f, uint32_t e, Refusal& r) {
    volatile uint32_t stage = kStLive; uint32_t kind = 0xFFFFFFFFu, addr = 0; constexpr uint32_t fam = kGun;
    __try {
        if (R8(e + 0x5E) || !R8(e + 0xBD)) return 0;
        stage = kStKind; kind = R32(e + 0xC4);
        if (!GunKind(kind)) return 0;                                                          // other devices share the node place
        const uint32_t i = f.h.guns, b0 = f.h.barrels;
        stage = kStHead; const uint32_t side = R32(e + 0x54); f.gun[kGId][i] = R32(e + 0x58);
        const bool turning = (kind >= 0x22 && kind <= 0x24) || kind == 0x27;
        uint32_t info = kind | (side < 255 ? side : 255) << 8 | (R8(e + 0x5D) ? kGunDead : 0) | (turning ? kGunTurning : 0);
        stage = kStGunHead;
        if (R8(e + 0x3B8)) info |= kGunDestroyed;
        if (R8(e + 0x454)) info |= kGunTrigger;
        f.gun[kGOwner][i] = R32(e + 0x3F0); f.gun[kGCls][i] = R32(e + 0x3F4); f.gun[kGModeRec][i] = R32(e + 0x3F8);
        const uint32_t mode = R32(e + 0x3FC), mag = R32(e + 0x3B4), left = R32(e + 0x414), full = R32(e + 0x418), n = R32(e + 0x448);
        f.gun[kGDelay][i] = R32(e + 0x450); f.gun[kGLastShot][i] = R32(e + 0x474); f.gun[kGAim][i] = R32(e + 0x46C);
        if (n > 1024 || b0 + n > kBarrelCap) WSHOTS_NO(kBadCount, e + 0x448, n);
        f.gun[kGBarrels][i] = n | R32(e + 0x44C) << 16;
        stage = kStGunMode; f.gun[kGAmmo][i] = (mode & 0xFFFF) | (LooksPtr(mag) ? R16(mag + 4) << 16 : 0);
        for (uint32_t k = 0; k < 4; k++) f.gun[kGYaw + k][i] = 0;
        if (turning) {
            stage = kStGunAngles; if (R8(e + 0x490)) info |= kGunBlocked;
            f.gun[kGYaw][i] = R32(e + 0x488); f.gun[kGPitch][i] = R32(e + 0x48C);               // committed by the last fixed step
            f.gun[kGWantYaw][i] = R32(e + 0x494); f.gun[kGWantPitch][i] = R32(e + 0x498);
        }
        stage = kStReload;
        if (n && !LooksPtr(left)) WSHOTS_NO(kBadPointer, e + 0x414, left);
        if (n && !LooksPtr(full)) WSHOTS_NO(kBadPointer, e + 0x418, full);
        for (uint32_t k = 0; k < n; k++) { f.barrel[kBLeft][b0 + k] = R32(left + 4 * k); f.barrel[kBFull][b0 + k] = R32(full + 4 * k); }
        stage = kStRounds; const uint32_t rounds = LooksPtr(mag) ? R32(mag + 0xC) : 0;
        for (uint32_t k = 0; k < n; k++) f.barrel[kBRounds][b0 + k] = LooksPtr(rounds) ? R32(rounds + 4 * k) : 0;
        f.gun[kGInfo][i] = info; f.gun[kGKey][i] = e; f.gun[kGFirstBarrel][i] = b0;
        f.h.barrels = b0 + n; f.h.guns = i + 1; g.seenKind[1][kind]++;
        return 1;
    } __except (FaultFilter(GetExceptionInformation(), addr)) { r = Refusal{e, kind, kGun, stage, kFault, addr, 0}; return -1; }
}
#undef WSHOTS_NO

inline bool ReadNode(uint32_t n, uint32_t& e, uint32_t& next, uint32_t& addr) {
    __try { e = R32(n + 0x28); next = R32(n + 8); return true; } __except (FaultFilter(GetExceptionInformation(), addr)) { return false; }
}
inline void PrefetchObject(uint32_t h, const Frame& f) {
    const uint32_t fam = h & 3, n = h & ~3u;
    if (!fam) return;
    const uint32_t e = n - NodeOffset(fam);
    if (fam == kGun) {
        if (GunSlice(e, f.h.slices) != f.h.slice) return;
        Pf(e + 0x5D); Pf(e + 0xC4); Pf(e + 0x3B8); Pf(e + 0x3F0); Pf(e + 0x418); Pf(e + 0x454); Pf(e + 0x490);
        return;
    }
    const uint32_t S = e + (fam == kBullet ? 0x170 : 0x310);
    Pf(e + 0x3C); Pf(e + 0x5E); Pf(e + 0xC4); Pf(S + 4); Pf(S + 0x54); Pf(S + 0x68); Pf(S + 0xAC); Pf(S + 0xCC);
    if (fam == kBomb) { Pf(e + 0x458); Pf(e + 0x47C); Pf(e + 0x510); }
}

// One registry group. which: 0 = shots, 1 = guns. false = the list itself is broken (r says where): the frame is refused.
inline bool WalkGroup(Gather& g, Frame& f, uint32_t sentinel, uint32_t which, uint32_t frame, Refusal& r) {
    uint32_t* const hint = g.hint[which]; const uint32_t hn = g.hints[which];
    for (uint32_t j = 0; j < 2 * kAhead && j < hn; j++) Pf((hint[j] & ~3u) + 8);
    uint32_t count = 0, at = 0, n = R32(sentinel - 0x2C), prev = sentinel;
    if (!n) return true;                                                                     // registry not set up yet
    while (n != sentinel) {
        uint32_t e = 0, next = 0, addr = 0;
        if (!LooksPtr(n)) { r = Refusal{prev, 0xFFFFFFFFu, kOther, kStNodeNext, kBadPointer, prev + 8, n}; return false; }
        if (count >= kMaxWalk) { r = Refusal{n, 0xFFFFFFFFu, kOther, kStNodeNext, kBadCount, sentinel, count}; return false; }
        // follow the hints: the same node, or a few removed ones in between
        if (at < hn && (hint[at] & ~3u) != n) for (uint32_t k = 1; k < 64 && at + k < hn; k++) if ((hint[at + k] & ~3u) == n) { at += k; break; }
        if (at < hn) {
            if (at + 2 * kAhead < hn) { const uint32_t h = hint[at + 2 * kAhead] & ~3u; Pf(h + 8); Pf(h + 0x28); }
            if (at + kAhead < hn) PrefetchObject(hint[at + kAhead], f);
        }
        if (!ReadNode(n, e, next, addr)) { r = Refusal{n, 0xFFFFFFFFu, kOther, kStNodeElem, kFault, addr, prev}; return false; }
        const uint32_t fam = FamilyOf(n - e);
        if (count < kHintCap) g.fresh[count] = n | fam;
        const bool mine = which ? fam == kGun && GunSlice(e, f.h.slices) == f.h.slice : fam == kBullet || fam == kBomb;
        if (mine) {
            if (g.bads && IsBad(g, e, frame)) g.candidates++;
            else if (which ? f.h.guns >= kGunCap : f.h.shots >= kShotCap) g.left++;
            else {
                Refusal x{};
                const int got = which ? ReadGun(g, f, e, x) : ReadShot(g, f, e, fam, x);
                if (got) g.candidates++; else g.dying++;
                if (got < 0) Refuse(g, x, frame);
            }
        }
        if (at < hn) at++;
        count++; prev = n; n = next;
    }
    g.hints[which] = count < kHintCap ? count : kHintCap;
    memcpy(hint, g.fresh, 4 * g.hints[which]);
    g.nodes += count;
    return true;
}

// rows of this frame. sentinel0: kSentinel in the game, fake lists in the tests. f.h.slice / slices are set by the caller.
inline bool GatherFrame(Gather& g, Frame& f, uint32_t sentinel0, uint32_t frame, bool guns, Refusal& r) {
    f.h.shots = f.h.guns = f.h.barrels = f.h.classes = 0;
    g.stamp++; g.logs = g.refused = g.faults = g.dying = g.left = g.nodes = g.candidates = 0;
    if (!WalkGroup(g, f, sentinel0 + kGroupStride * kShotGroup, 0, frame, r)) return false;
    return !guns || WalkGroup(g, f, sentinel0 + kGroupStride * kGunGroup, 1, frame, r);
}

// census: nodes per family in all five groups (now and then only): do shots / guns live in a group we do not walk?
inline void GroupCensus(Gather& g, uint32_t sentinel0) {
    memset(g.groupNodes, 0, sizeof g.groupNodes);
    for (uint32_t k = 0; k < kGroups; k++) {
        const uint32_t s = sentinel0 + kGroupStride * k; uint32_t n = R32(s - 0x2C), e = 0, next = 0, a = 0;
        for (uint32_t c = 0; n != s && LooksPtr(n) && c < kMaxWalk && ReadNode(n, e, next, a); c++, n = next) g.groupNodes[k][FamilyOf(n - e)]++;
    }
}

}  // namespace ultra::wshots_exe
