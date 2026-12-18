// world_exe.h - where the C1 mirror READS the exe's battle world (claude2 world64_1412, 14/12/2026). CHUA THU in game.
// Only reads, never writes, never calls exe code. Every offset below is the one our own ports already use (proof = file:line in
// MOD\agents\claude2\world64_1412\notes\ENTITY_FACTS.md and WORLD.md). Used only by world_publish.cpp (x86, game thread).
//
// What is published (draft 1): the entities of the world update chain that are
//   * live:        byte[e+5Ch] != 0 && byte[e+5Eh] == 0 && byte[e+60h] == 0   (byte[e+5Dh] = dead/wreck is published as a flag)
//   * and either a projectile (kind id [e+C4h] 29h bullet/shell/flak, 2Ah bomb/torpedo/rocket/depth charge)
//     or unit-like: vehicle class [e+538h], controller [e+1018h] look like pointers and max hp [e+36Ch] is a finite float > 0.
//     (SUSPECT: no single "is unit" field is proven yet; the census line in bsp_ultra.log lists every kind id seen, published or not,
//      so the first flight tells which kinds to add / drop.)
#pragma once
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <xmmintrin.h>
#include "../../entry_x64/common/world_link.h"

namespace ultra::world::exe {

constexpr uint32_t kGame = 0xE188A8;          // Game* singleton (gw_world.h:20)
constexpr uint32_t kPlayerUnit = 0xE188D8;    // unit the player controls
constexpr uint32_t kGameWorld = 0x19CC;       // Game+19CCh = World* (gw_world.h:37)
constexpr uint32_t kWorldChain = 0x4;         // [World+4] -> {first, last, count}; entities linked by +38h next (0x904BF0, gw_world.h:22-30)
constexpr uint32_t kStepCounter = 0xF876B0;   // fixed-step counter, u32 (frame_clock.h:6)
constexpr uint32_t kSimClock = 0xF876A4;      // sim clock, float seconds (frame_clock.h:5)
constexpr uint32_t kMaxWalk = 65536;          // a longer chain = a loop / garbage: the frame is refused

// common entity header
constexpr uint32_t kNext = 0x38, kParent = 0x3C, kSide = 0x54, kId = 0x58;
constexpr uint32_t kActive = 0x5C, kDead = 0x5D, kDying = 0x5E, kOut = 0x60;
constexpr uint32_t kKind = 0xC4, kPoseValid = 0xC8, kWorldMatrix = 0xCC;   // world matrix rows R +CC, U +DC, F +EC, T +FC (16 B stride)
// units
constexpr uint32_t kHpMax = 0x36C, kHp = 0x370, kClass = 0x538, kCtrl = 0x1018, kCtrlBody = 0x2C;   // Dyn body velocity [[body+4]+0..8]
constexpr uint32_t kPlaneVel = 0xAC8, kPlaneSpin = 0xAF8;                    // planes 0Fh..17h: 0x7BBB70 (GetVelocity) | the rates of the exe's lead 0x901C20
constexpr uint32_t kDiveLines = 0x1200, kKindSub = 8;                        // submarines: two floats
constexpr uint32_t kMapRect[4] = {0x711C, 0x7130, 0x7128, 0x7124};           // Game: the map's rectangle (0x71C4F0)
// projectiles
constexpr uint32_t kKindBullet = 0x29, kKindBomb = 0x2A;
constexpr uint32_t kBulletVel = 0x178, kBombVel = 0x318;

inline uint32_t R32(uint32_t a) { return *reinterpret_cast<const volatile uint32_t*>(a); }
inline uint8_t R8(uint32_t a) { return *reinterpret_cast<const volatile uint8_t*>(a); }
inline float RF(uint32_t a) { return *reinterpret_cast<const volatile float*>(a); }
inline bool LooksPtr(uint32_t p) { return p >= 0x10000 && p < 0xFFFF0000u && !(p & 3); }   // the worker is large address aware: objects above 2 GB are normal in big battles
inline bool Finite(float f) { uint32_t b; memcpy(&b, &f, 4); return (b & 0x7F800000u) != 0x7F800000u; }

inline uint32_t StepCounter() { return R32(kStepCounter); }
inline void MapRect(float (&m)[4]) {
    const uint32_t game = R32(kGame);
    for (int i = 0; i < 4; i++) m[i] = LooksPtr(game) ? RF(game + kMapRect[i]) : 0.f;
}
inline float GameTime() { return RF(kSimClock); }

// census of kind ids, logged by world_publish every report period. DRAFT_7: indexed by kind (was a linear search of 64 per entity);
// ids above FFh share the last slot (logged as "other").
struct Census { uint32_t seen[257], published[257]; };
inline Census g_census;
inline void Count(uint32_t kind, bool pub) {
    const uint32_t k = kind < 256 ? kind : 256;
    g_census.seen[k]++; if (pub) g_census.published[k]++;
}
// DRAFT_7 (FLIGHT_7): [world] skip_shots=1 leaves every projectile class out of the mirror (world_shots publishes them all, WRONG 0 in
// FLIGHT_7): its class id is read first, nothing else of it. Ids: world_projectiles FACTS.md 1.
inline bool g_skipShots;
inline uint32_t g_shotsSkipped, g_poseBad, g_sehFaults, g_walked;
inline bool ShotKind(uint32_t k) { return (k >= 0x29 && k <= 0x2C) || (k >= 0x31 && k <= 0x34); }

// FLIGHT_3: kinds 1Bh, 23h, 24h faulted at "ctrl [+1018h]+2Ch" / "body [ctrl+2Ch]+4" on every frame (76 exceptions per frame,
// publish 1.06 ms): their objects have hp + class but no Dyn controller at +1018h (23h / 24h are the sub-objects repaired by
// RepairTask_RepairSubObjects 0x93C860: the 24,000 setter calls/s). Velocity is read through +1018h only for kinds not in this table;
// An object that faults there is read again without velocity (still published, kFlagNoVel; counted in faults + velFaults); a kind
// with kNoVelLearn such faults joins the table (logged), so a kind without controllers costs a few exceptions per run, not per frame,
// while one bad ship (dying) does not switch off the velocity of every ship.
constexpr uint32_t kNoVelLearn = 8;
inline uint8_t g_noVel[256] = {};
inline uint32_t g_velFaultsKind[256] = {};
inline uint32_t g_noVelKinds, g_velFaults;
// Class ids (world_projectiles FACTS.md 1, names from the exe's table E0CD80h, object sizes from operator new): only 06h..17h, 19h, 1Bh,
// 1Ch, 36h are units (the +538h / +1018h unit test reads beyond the end of anything else, e.g. guns 480h..4DCh, bullets 284h);
// 20h..28h are guns / launchers / platforms (Gun base, size >= 480h, hp at +36Ch / +370h inside it: the sub-objects the hp setter is
// called on): published as hp holders without velocity and without the unit test.
// world_readers FLIGHT_2 (14/12): the sizes passed to operator new say who has a controller at +1018h: only the ships 06h..0Eh (1188h..12C8h).
// Planes 0Fh..17h are E94h, LANDVEHICLE 19h / DUMMYTARGET_VEHICLE 35h 740h, LANDFORT 1Bh 758h, COMMANDBUILDING 1Ch 7E8h, AIRFIELD 45h 8E4h,
// SHIPYARD 46h 7A4h: for those [e+1018h] is the NEIGHBOUR on the heap (published or not by luck). They all derive from the unit base
// 0x95CC90 (hp +36Ch / +370h, class +538h are their own). STATIONARY 36h is only 1ACh: not even +36Ch is its own, so it is not published.
// 35h, 45h, 46h are here because the recon rebuild 0x8073C0 scans them (class list 0x805F60): sensor targets and observers.
inline bool ShipKind(uint32_t k) { return k >= 0x06 && k <= 0x0E; }
inline bool PlaneKind(uint32_t k) { return k >= 0x0F && k <= 0x17; }
inline bool UnitKind(uint32_t k) { return (k >= 0x06 && k <= 0x17) || k == 0x19 || k == 0x1B || k == 0x1C || k == 0x35 || k == 0x45 || k == 0x46; }
// TORPEDO 2Bh (51Ch) and WATERMINE 34h (470h): also scanned as sensor targets; bomb family (velocity +318h), no hp
inline bool ShotTargetKind(uint32_t k) { return k == 0x2B || k == 0x34; }
inline bool GunKind(uint32_t k) { return k >= 0x20 && k <= 0x28; }
inline void NoVelInit() {
    if (g_noVelKinds) return;
    for (uint32_t k = 0x20; k <= 0x28; k++) g_noVel[k] = 1;
    for (uint32_t k = 0x06; k <= 0x46; k++) if (UnitKind(k) && !ShipKind(k)) g_noVel[k] = 1;   // smaller than 1018h: no controller pointer
    for (uint32_t k = 0; k < 256; k++) g_noVelKinds += g_noVel[k];
}
inline bool NoVel(uint32_t kind) { return kind > 0xFF || g_noVel[kind]; }

// Where a read faulted (FLIGHT_1: "walk faulted (access violation)" every tick, nothing published, no detail). Each entity is read
// under its own SEH guard, so one bad object costs that object, not the frame; the stage says which field it was.
enum Stage : uint32_t {
    kStNone = 0, kStFlags, kStKind, kStUnitTest, kStPose, kStHeader, kStParent, kStShotVel, kStCtrl, kStBody, kStBodyVel, kStHp, kStNext,
    kStCount
};
inline const char* StageName(uint32_t s) {
    static const char* const n[kStCount] = {"-", "live flags +5Ch..+60h", "kind +C4h", "unit test (+36Ch hpMax, +538h class, +1018h ctrl)",
                                            "world matrix +CCh..+108h", "+5Dh/+C8h/+54h", "parent +3Ch", "projectile velocity +178h/+318h, plane +AC8h/+AF8h",
                                            "ctrl [+1018h]+2Ch", "body [ctrl+2Ch]+4", "body velocity [[body+4]]..+8", "hp +370h/+36Ch",
                                            "next +38h"};
    return s < kStCount ? n[s] : "?";
}
struct FaultInfo { uint32_t entity, index, stage, kind; };
constexpr uint32_t kFaultLog = 40;
struct FaultLog { FaultInfo item[kFaultLog]; uint32_t n; };   // first 40 per frame (the DLL logs the first 40 frames that have any)

// One entity -> row i. Returns 1 row written, 0 skipped (not live / not published), -1 bad pose (counted), -2 faulted (stage set).
// Plain C (no objects with destructors): it carries its own __try.
inline int ReadEntity(uint32_t e, uint32_t player, wlink::Frame& f, uint32_t i, bool room, uint32_t& kindOut, volatile uint32_t& stage,
                      bool skipVel = false) {
    __try {
        stage = kStKind;
        const uint32_t kind = R32(e + kKind); kindOut = kind;
        if (g_skipShots && ShotKind(kind) && !ShotTargetKind(kind)) { g_shotsSkipped++; return 0; }   // world_shots carries it; shots the sensor looks at stay
        stage = kStFlags;
        if (!R8(e + kActive) || R8(e + kDying) || R8(e + kOut)) return 0;
        uint8_t ukind;
        const bool shot = kind == kKindBullet || kind == kKindBomb || ShotTargetKind(kind);
        bool hpOk = true;
        if (shot) ukind = wlink::kKindProjectile;
        else if (GunKind(kind)) {
            stage = kStUnitTest;
            const float hm = RF(e + kHpMax);
            if (!(Finite(hm) && hm > 0.f)) { Count(kind, false); return 0; }
            ukind = wlink::kKindOther;                          // gun / device: hp only (piece 3 of world_projectiles publishes their state)
        } else {
            if (!UnitKind(kind)) { Count(kind, false); return 0; }   // not a unit class: nothing beyond the common header is read
            stage = kStUnitTest;
            const float hm = RF(e + kHpMax);
            hpOk = Finite(hm) && hm > 0.f;
            if (ShipKind(kind)) {
                if (!(hpOk && LooksPtr(R32(e + kClass)) && LooksPtr(R32(e + kCtrl)))) { Count(kind, false); return 0; }
            }   // the others: always a row (the sensor reader needs the position); hp / hpMax 0 when there is no sane max hp
            ukind = wlink::kKindOther;                          // ship / plane / sub split: next draft, from the census + class desc
        }
        if (!room) { Count(kind, true); return 1; }             // over cap: counted for the log, nothing written
        stage = kStPose;
        float* p = f.pose[i];                                   // world matrix rows (16 B stride) -> 12 floats
        for (int r = 0; r < 4; r++) for (int c = 0; c < 3; c++) p[r * 3 + c] = RF(e + kWorldMatrix + 16 * r + 4 * c);
        for (int k = 0; k < 12; k++) if (!Finite(p[k])) return -1;
        stage = kStHeader;
        uint32_t flags = 0;
        if (R8(e + kDead)) flags |= wlink::kFlagDead;
        if (e == player) flags |= wlink::kFlagPlayer;
        if (!R8(e + kPoseValid)) flags |= wlink::kFlagPoseStale;
        const uint32_t side = R32(e + kSide);
        stage = kStParent;
        const uint32_t par = R32(e + kParent);
        float* v = f.vel[i]; v[0] = v[1] = v[2] = 0.f;
        float *w = f.spin[i], *dive = f.dive[i]; w[0] = w[1] = w[2] = dive[0] = dive[1] = 0.f;
        float hp = 0.f, hpMax = 0.f;
        if (shot) {
            stage = kStShotVel;
            const uint32_t o = kind == kKindBullet ? kBulletVel : kBombVel;
            v[0] = RF(e + o); v[1] = RF(e + o + 4); v[2] = RF(e + o + 8);
        } else if (PlaneKind(kind)) {
            stage = kStShotVel;
            for (int k = 0; k < 3; k++) { v[k] = RF(e + kPlaneVel + 4 * k); w[k] = RF(e + kPlaneSpin + 4 * k); }
            stage = kStHp;
            if (hpOk) { hp = RF(e + kHp); hpMax = RF(e + kHpMax); }
        } else if (skipVel || !ShipKind(kind) || NoVel(kind)) {
            flags |= wlink::kFlagNoVel;
            stage = kStHp;
            if (hpOk) { hp = RF(e + kHp); hpMax = RF(e + kHpMax); }
        } else {
            stage = kStCtrl;
            const uint32_t body = R32(R32(e + kCtrl) + kCtrlBody);
            stage = kStBody;
            const uint32_t bv = LooksPtr(body) ? R32(body + 4) : 0;
            stage = kStBodyVel;
            if (LooksPtr(bv)) { v[0] = RF(bv); v[1] = RF(bv + 4); v[2] = RF(bv + 8); w[0] = RF(bv + 0xC); w[1] = RF(bv + 0x10); w[2] = RF(bv + 0x14); }
            if (kind == kKindSub) { dive[0] = RF(e + kDiveLines); dive[1] = RF(e + kDiveLines + 4); }
            stage = kStHp;
            hp = RF(e + kHp); hpMax = RF(e + kHpMax);
        }
        f.key[i] = e;
        f.kindFlags[i] = ukind | ((side < 255 ? side : 255) << 8) | flags;
        f.classId[i] = static_cast<int32_t>(kind);              // draft 1: the exe's kind id; VehicleClass id later
        f.parent[i] = LooksPtr(par) ? par : 0;
        f.hp[i] = hp; f.hpMax[i] = hpMax;
        Count(kind, true);
        stage = kStNone;
        return 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -2;
    }
}
inline bool ReadNext(uint32_t e, uint32_t& next) {
    __try { next = R32(e + kNext); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// Fills rows [0, count) of f (key, kindFlags, classId, parent, pose, vel, hp, hpMax, spin, dive; serial / chg are the caller's).
// Returns 0 ok, 1 more than kCap rows (count = rows wanted), -1 walk refused (why says it). faults = objects skipped (bad pose or a
// faulting read), the first 40 of them in log with entity / index / stage / kind.
// GatherChain walks from `first` (tests call it on fake entities laid out with the same offsets); Gather starts at the exe's globals.
inline int GatherChain(uint32_t first, uint32_t player, wlink::Frame& f, uint32_t& count, uint32_t& faults, char* why, size_t whyN,
                       FaultLog* log = nullptr) {
    count = 0; faults = 0;
    if (log) log->n = 0;
    uint32_t walked = 0;
    for (uint32_t e = first; e;) {
        if (!LooksPtr(e)) { snprintf(why, whyN, "chain link %08X after %u entities", e, walked); return -1; }
        if (++walked > kMaxWalk) { snprintf(why, whyN, "chain longer than %u (loop?)", kMaxWalk); return -1; }
        uint32_t next = 0;                                       // DRAFT_7: next first, so its lines load while e is read
        if (!ReadNext(e, next)) { snprintf(why, whyN, "next +38h of entity #%u at %08X faulted", walked - 1, e); return -1; }
        if (next) {                                              // prefetch never faults, also on a bad address
            const char* n = reinterpret_cast<const char*>(static_cast<uintptr_t>(next));
            _mm_prefetch(n + kNext, _MM_HINT_T0); _mm_prefetch(n + kActive, _MM_HINT_T0); _mm_prefetch(n + kKind, _MM_HINT_T0);
            _mm_prefetch(n + kWorldMatrix + 0x20, _MM_HINT_T0); _mm_prefetch(n + kWorldMatrix + 0x3C, _MM_HINT_T0);
        }
        volatile uint32_t stage = kStNone; uint32_t kind = 0xFFFFFFFFu;
        int r = ReadEntity(e, player, f, count, count < wlink::kCap, kind, stage);
        if (r == -2 && (stage == kStCtrl || stage == kStBody || stage == kStBodyVel)) {   // velocity path faulted: read it again without
            faults++; g_velFaults++; g_sehFaults++;
            if (log && log->n < kFaultLog) log->item[log->n++] = FaultInfo{e, walked - 1, stage, kind};
            if (!why[0]) snprintf(why, whyN, "entity #%u at %08X kind %X: fault at %s (published without velocity)", walked - 1, e, kind, StageName(stage));
            if (kind <= 0xFF && !g_noVel[kind] && ++g_velFaultsKind[kind] >= kNoVelLearn) { g_noVel[kind] = 1; g_noVelKinds++; }
            stage = kStNone;
            r = ReadEntity(e, player, f, count, count < wlink::kCap, kind, stage, true);
        }
        if (r == 1) count++;
        else if (r < 0) {
            faults++;
            if (r == -1) g_poseBad++; else g_sehFaults++;           // DRAFT_7: a NaN pose is no exception (FLIGHT_7: 1 per frame, kind 10?)
            if (log && log->n < kFaultLog) log->item[log->n++] = FaultInfo{e, walked - 1, r == -1 ? kStPose : stage, kind};
            if (!why[0]) snprintf(why, whyN, "entity #%u at %08X kind %X: %s %s", walked - 1, e, kind, r == -1 ? "pose not finite" : "fault at",
                                  r == -1 ? "" : StageName(stage));
        }
        e = next;
    }
    g_walked = walked;
    return count > wlink::kCap ? 1 : 0;
}

inline int Gather(wlink::Frame& f, uint32_t& count, uint32_t& faults, char* why, size_t whyN, FaultLog* log = nullptr) {
    count = 0; faults = 0;
    const uint32_t game = R32(kGame);
    NoVelInit();
    if (!LooksPtr(game)) return 0;                              // no game yet: empty world
    const uint32_t w = R32(game + kGameWorld);
    if (!LooksPtr(w)) return 0;
    const uint32_t chain = R32(w + kWorldChain);
    if (!LooksPtr(chain)) return 0;
    return GatherChain(R32(chain), R32(kPlayerUnit), f, count, faults, why, whyN, log);
}

}  // namespace ultra::world::exe
