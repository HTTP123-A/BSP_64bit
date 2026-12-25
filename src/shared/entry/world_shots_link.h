// world_shots_link.h - the section in which the 32-bit worker publishes PROJECTILES and GUN STATE, once per game tick
// (claude_sub world_projectiles, 14/12/2026). CHUA THU in game. Shared by x64 BSP.exe (host\world_shots_mirror.cpp) and the x86 DLL
// (dll\features\world_shots_publish.cpp). Its own section, next to world_link.h (units); nothing there is touched.
//
// One frame = every live projectile (full rows) + one slice of the guns (full rows of that slice: a gun belongs to slice GunSlice(key)).
// All values travel as 32-bit words, floats as bits: copies, never recomputed. Two frame slots, seqlock each; the worker never waits.
// A shot's cls is an index into the frame's own class table (+1; 0 = none), so a frame explains itself.
// Border rules: fixed-width integers only, no pointers / bool / size_t / enum members, x86 / x64 only (TSO).
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "acq_rel.h"            // entry_x64/common in the build layout
#include <emmintrin.h>
#if !defined(_M_IX86) && !defined(_M_X64)
#error "world_shots_link.h: x86 / x64 only (TSO memory order is assumed)"
#endif

namespace wshots {

constexpr uint32_t kMagic = 0x53505342;              // 'BSPS'
constexpr uint32_t kVersion = 7;                    // 7: more kinds of them; 6: weapon calculations; 2: reload events + table ; 3: table in walk order, flight of the bullets; 4, 5: no mode switch for it, for the guns
constexpr const char* kEnvName = "BSP_WORLD_SHOTS";  // mapping name, set by BSP.exe
constexpr uint32_t kShotCap = 4096, kGunCap = 4096, kBarrelCap = 8192, kClassCap = 128;
// words from one column to the next: 5 cache lines more than the cap. With exactly 16 KB the 14 columns of a row would all fall on one cache set.
constexpr uint32_t kShotStride = kShotCap + 80, kGunStride = kGunCap + 80, kBarrelStride = kBarrelCap + 80;

// info word of a shot and of a gun: bits 0..7 the exe's class id ([e+C4h]), 8..15 side, 16..31 flags
constexpr uint32_t kShotWater = 1u << 16;            // runs in water (byte S+44h)
constexpr uint32_t kShotCarried = 1u << 17;          // still has a parent ([e+3Ch]): on its rack / in its tube; link = that parent
constexpr uint32_t kShotArmed = 1u << 18;            // bomb family: byte +458h (tick runs); bullets: always set
constexpr uint32_t kShotDead = 1u << 19;             // byte [e+5Dh]
constexpr uint32_t kGunDestroyed = 1u << 16;         // byte +3B8h
constexpr uint32_t kGunDead = 1u << 17;              // byte +5Dh
constexpr uint32_t kGunTrigger = 1u << 18;           // byte +454h trigger held
constexpr uint32_t kGunBlocked = 1u << 19;           // byte +490h (turning guns)
constexpr uint32_t kGunTurning = 1u << 20;           // the angle columns are valid

enum ShotCol : uint32_t {
    kSKey, kSGunId, kSInfo, kSCls, kSAttacker, kSLink,      // link: parent while carried, else homing target (torpedo +510h), else 0
    kSPx, kSPy, kSPz, kSVx, kSVy, kSVz, kSFlight,           // position of the last fixed step, velocity, flight time
    kSExtra,                                                // torpedo: ordered depth +47Ch; other bombs: fuse +45Ch; bullets 0
    kShotCols
};
enum GunCol : uint32_t {
    kGKey, kGId, kGInfo, kGOwner, kGCls, kGModeRec, kGAmmo, kGBarrels,   // ammo: mode index | fireModeAmmo << 16; barrels: count | next << 16
    kGDelay, kGLastShot, kGYaw, kGPitch, kGWantYaw, kGWantPitch, kGAim,  // aim: subject of the observer link +46Ch (meaning = guess)
    kGFirstBarrel,                                          // first row in the barrel columns; the rows of a gun are consecutive
    kGunCols
};
enum BarrelCol : uint32_t { kBLeft, kBFull, kBRounds, kBarrelCols };   // seconds left (FLT_MAX = no ammo), full time, rounds before the next load
enum ClassCol : uint32_t { kCKey, kCKind, kCTimeScale, kCLife, kCSpeed, kClassCols };   // kind: subtype | NoGravity << 16

constexpr uint32_t kReloadRing = 8192;                              // power of two
constexpr uint32_t kNoGuns = 0xFFFFFFFFu;            // FrameHeader.slice: the frame says nothing about guns
constexpr uint32_t kHostRunning = 1, kHostStopping = 2;
constexpr uint32_t kWorkerAttached = 1, kWorkerPublishing = 2, kWorkerOff = 3;

#pragma pack(push, 8)
struct Header {                           // 4096 B
    uint32_t magic, version, totalBytes, frameBytes;                      // 0..12 (magic is written last)
    uint32_t shotCap, gunCap, barrelCap, classCap;                        // 16..28
    uint32_t hostPid, staleMs, checkEvery, gunSlices;                     // 32..44 host settings
    volatile uint32_t hostState, hostBeatMs, workerPid, workerState;      // 48..60
    volatile uint32_t latest;                                             // 64  newest complete frame + 1 (worker)
    uint32_t pad0[15];
    // ---- worker counters (128..)
    volatile uint32_t published, failedFrames, refused, faults;           // 128..140 refused = objects left out (faults = those by exception)
    volatile uint32_t overCap, maxShots, maxGuns, maxNodes;               // 144..156
    volatile uint32_t qpcFreqLo, publishQpcMax;                           // 160..164
    uint32_t pad1[22];
    // ---- BSP.exe results (256..)
    volatile uint32_t copied, torn, missed, checked;                      // 256..268
    volatile uint32_t wrong, rowsChecked, gunRowsChecked, liveShots;      // 272..284 wrong MUST stay 0, and rowsChecked > 0
    volatile uint32_t liveGuns, spawned, gone, reused;                    // 288..300 reused = same address, other shot
    volatile uint32_t predictOk, predictOff, applyUsMax, applyUsSum;      // 304..316 predict: free flight of a bullet recomputed in 64-bit
    // ---- gun reload owner (320..): worker, then BSP.exe
    volatile uint32_t rlPad0, reloadHead;                                 // 320..324 events written so far (ticket counter)
    volatile uint32_t rlHit, rlMiss, rlPower, rlPad1;                     // 328..336 countdowns: value taken from the table / no answer / power-up (computed by the worker)
    uint32_t pad2[10];
    volatile uint32_t rlEvents, rlLost, rlBarrels, rlActive;              // 384..396 events applied, lost (ring overrun), barrels known, counting now
    volatile uint32_t rlRowEqual, rlRowOff, rlRowHeld, rlSeeded;          // 400..412 our timer against the exe's row; off = adopted from the row
    volatile uint32_t rlNoRow, rlSet, rlOrders, pad3[5];                  // 416..424 counting without a row; set in use + 1 (0 none); orders laid out
    // ---- flight of the bullets (448..): worker, then BSP.exe
    volatile uint32_t flHit, flHere, flExe, flPad[2];                     // 448..456 bullets placed: with BSP.exe's position / computed by the worker / by the exe's job
    uint32_t pad4[11];
    volatile uint32_t flRows, flUsSum, flUsMax, flExactOk, flExactOff;    // 512..528 rows answered, time; velocity + flight time of the step recomputed: same bits as the exe / not
    uint8_t tail[4096 - 532];
};
struct FrameHeader {                      // 64 B
    volatile uint32_t seq;                // 0   2n+1 while frame n is written, 2n+2 when complete
    uint32_t frameNo, gameStep, gameTimeBits;                             // 4..12
    uint32_t shots, guns, barrels, classes;                               // 16..28
    uint32_t slice, slices;                                               // 32..36 which guns this frame holds
    uint32_t hashLo, hashHi, hashed;                                      // 40..48
    uint32_t pad[3];
};
struct Frame {
    FrameHeader h;
    uint32_t shot[kShotCols][kShotStride];
    uint32_t gun[kGunCols][kGunStride];
    uint32_t barrel[kBarrelCols][kBarrelStride];
    uint32_t cls[kClassCols][kClassCap];
};

// ---- gun reload timers, owned by BSP.exe. The worker writes one EVENT per call of the exe's only setter 0x72CF00 that is not the
// countdown (and one per countdown it had to compute itself). BSP.exe keeps the timers, counts them down and puts the next values of every
// counting barrel into the TABLE. The countdown in the worker looks its barrel up: the old value must be there bit for bit, the answer is the
// value after it. No question, no waiting; an old or missing answer only means that the worker computes this one step itself.
struct ReloadEvent {                      // 32 B
    volatile uint32_t seq;                // number of the event + 1 when complete, 0 while written
    uint32_t key, index, why;             // gun, barrel, kRl*
    uint32_t addr, left, unused, step;      // address of the timer (opaque key of the table), values as bits after the call, fixed step
};
enum : uint32_t { kRlSet = 0, kRlMiss = 1, kRlPower = 2 };
// The table lies in the order in which the exe walks its guns (tick group 3), so one thread after the other guns reads line after line. v[n+1] = v[n]
// counted down. The answer depends on nothing but the old value: a row of another barrel can only miss, never be wrong. Rows move as one 16-byte word.
struct ReloadRow { uint32_t v[4]; };
struct ReloadSet {                        // BSP.exe fills the set not in use, then sets Header.rlSet
    volatile uint32_t n; uint32_t pad[15];
    uint32_t gun[kGunCap], first[kGunCap];    // gun in walk order, its first row
    ReloadRow row[kBarrelCap];
};
struct GunOrder { volatile uint32_t seq; uint32_t n, pad[14]; uint32_t gun[kGunCap]; };   // the worker's last walk; seq odd while written

// ---- free flight of the bullets (class id 29h / 32h), decided by BSP.exe. From the rows of frame T BSP.exe computes where every bullet is
// after the next fixed step. The worker places all bullets of that step in one go (wave 1 of 0x875BB0) with these positions. A row repeats what it was
// computed from: it counts only if the bullet in the exe still has exactly these values.
struct FlightRow {                        // 64 B = one cache line
    uint32_t key, from[3], vel[3], how, scale;    // how: 1 = in water, 2 = class without gravity
    uint32_t x, y, z, y24;                // y: as a PC53 thread computes it, y24: as a PC24 thread does (x and z have one rounding only)
    uint32_t pad[3];
};
struct FlightSet { volatile uint32_t seq; uint32_t step, n, pad[13]; uint32_t key[kShotCap]; FlightRow row[kShotCap]; };   // seq odd while written; bullets in walk order
// ---- weapon calculations (modules\weapon64): the worker writes real ones down with their result, BSP.exe does them again in 64-bit and compares the bits.
// A sample is a weapon64::Sample (modules\weapon64\weapon_sample.h); this file only moves it.
constexpr uint32_t kWeaponRing = 4096;
struct WeaponSample { volatile uint32_t seq; uint32_t w[79]; };      // seq = number + 1 when complete, 0 while written
struct WeaponRing {
    volatile uint32_t head; uint32_t pad0[15];                        // worker: tickets given out
    volatile uint32_t checked, wrong, lost, perKind[29];              // BSP.exe; lost = overwritten before it was read
    WeaponSample s[kWeaponRing];
};
struct Block { Header h; Frame frame[2]; ReloadEvent ev[kReloadRing]; GunOrder order; ReloadSet set[2]; FlightSet flight[2]; WeaponRing weapon; };
#pragma pack(pop)
static_assert(sizeof(Header) == 4096 && offsetof(Header, published) == 128 && offsetof(Header, copied) == 256 && offsetof(Header, reloadHead) == 324 && offsetof(Header, rlEvents) == 384 &&
              offsetof(Header, flHit) == 448 &&
              offsetof(Header, flRows) == 512 && offsetof(Header, tail) == 532, "Header");
static_assert(sizeof(ReloadEvent) == 32 && sizeof(ReloadSet) % 64 == 0 && offsetof(ReloadSet, row) % 64 == 0 && sizeof(GunOrder) % 64 == 0 && offsetof(GunOrder, gun) == 64 &&
              sizeof(Frame) % 64 == 0, "reload");
static_assert(sizeof(FlightRow) == 64 && sizeof(FlightSet) % 64 == 0 && offsetof(FlightSet, row) % 64 == 0, "flight");
static_assert(sizeof(FrameHeader) == 64 && offsetof(FrameHeader, hashLo) == 40, "FrameHeader");
static_assert(sizeof(Frame) == 64 + 4 * (kShotCols * kShotStride + kGunCols * kGunStride + kBarrelCols * kBarrelStride + kClassCols * kClassCap), "Frame");
static_assert(sizeof(Block) == 4096 + 2 * sizeof(Frame) + 32 * kReloadRing + sizeof(GunOrder) + 2 * sizeof(ReloadSet) + 2 * sizeof(FlightSet) + sizeof(WeaponRing), "Block");
static_assert(sizeof(WeaponSample) == 320 && sizeof(WeaponRing) == 192 + 320 * kWeaponRing, "weapon");

using ::bspsync::LoadAcquire;    // acq_rel.h (StoreRelease below stays: it has a second barrier)
inline void StoreRelease(volatile uint32_t* p, uint32_t v) { _ReadWriteBarrier(); *p = v; _ReadWriteBarrier(); }
inline uint32_t GunSlice(uint32_t key, uint32_t slices) { return slices > 1 ? (((key >> 4) * 0x9E3779B1u) >> 16) % slices : 0; }
// place of a gun in a list in walk order, looked for outwards from `from` (the caller's last place); n = not there
inline uint32_t FindNear(const uint32_t* list, uint32_t n, uint32_t key, uint32_t from) {
    const uint32_t blocks = (n + 3) / 4; const __m128i k = _mm_set1_epi32(static_cast<int>(key));
    if (!n) return n;
    uint32_t b = from / 4; if (b >= blocks) b = blocks - 1;
    for (uint32_t d = 0; d < blocks; d++) for (int side = 0; side < (d ? 2 : 1); side++) {
        const uint32_t at = side ? b + d : b - d;
        if (at >= blocks) continue;                                         // also below 0
        const int m = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(k, _mm_load_si128(reinterpret_cast<const __m128i*>(list + 4 * at)))));
        if (m) { const uint32_t i = 4 * at + (m & 1 ? 0 : m & 2 ? 1 : m & 4 ? 2 : 3); return i < n ? i : n; }
    }
    return n;
}
// the value after `old`; false = no answer
inline bool ReloadNext(const ReloadRow& r, uint32_t old, uint32_t& next) {
    alignas(16) uint32_t q[4];
    _mm_store_si128(reinterpret_cast<__m128i*>(q), _mm_load_si128(reinterpret_cast<const __m128i*>(r.v)));
    for (int i = 0; i < 3; i++) if (q[i] == old) { next = q[i + 1]; return true; }
    return false;
}
inline void MapName(char* out, size_t n, uint32_t pid) {
    const char* p = "Local\\bsp_wshots_"; size_t i = 0;
    while (*p && i + 1 < n) out[i++] = *p++;
    char d[12]; int k = 0; do { d[k++] = static_cast<char>('0' + pid % 10); pid /= 10; } while (pid && k < 11);
    while (k && i + 1 < n) out[i++] = d[--k];
    out[i] = 0;
}

// Copy check: 4 independent lanes, (lane ^ word) * odd is a bijection, so one wrong word always changes the result. Word i of a column goes
// to lane i & 3. BSP.exe feeds it from its OWN structs, column by column.
struct Hash {
    uint32_t l[4] = {2166136261u, 0x9E3779B9u, 0x85EBCA6Bu, ::game::exe::floatBits(-89.34025f)};
    void Add(uint32_t i, uint32_t v) { l[i & 3] = (l[i & 3] ^ v) * 16777619u; }
    void Col(const uint32_t* p, uint32_t n) {
        uint32_t a = l[0], b = l[1], c = l[2], d = l[3], i = 0;
        for (; i + 4 <= n; i += 4) {
            a = (a ^ p[i]) * 16777619u; b = (b ^ p[i + 1]) * 16777619u; c = (c ^ p[i + 2]) * 16777619u; d = (d ^ p[i + 3]) * 16777619u;
        }
        l[0] = a; l[1] = b; l[2] = c; l[3] = d;
        for (; i < n; i++) Add(i, p[i]);
    }
    void Done(uint32_t& lo, uint32_t& hi) const {
        lo = ((l[0] ^ (l[1] >> 15 | l[1] << 17)) * 0x85EBCA6Bu) ^ l[1]; hi = ((l[2] ^ (l[3] >> 13 | l[3] << 19)) * 0xC2B2AE35u) ^ l[3];
    }
};
// kSCls and kGFirstBarrel are places inside this frame, not state: the class is hashed as its key, the first barrel not at all
inline void HashFrame(const Frame& f, uint32_t& lo, uint32_t& hi) {
    Hash h; const FrameHeader& x = f.h;
    h.Add(0, x.shots); h.Add(1, x.guns); h.Add(2, x.barrels);
    for (uint32_t c = 0; c < kShotCols; c++) {
        if (c != kSCls) { h.Col(f.shot[c], x.shots); continue; }
        for (uint32_t i = 0; i < x.shots; i++) { const uint32_t k = f.shot[c][i]; h.Add(i, k && k <= x.classes ? f.cls[kCKey][k - 1] : 0); }
    }
    for (uint32_t c = 0; c < kGunCols; c++) if (c != kGFirstBarrel) h.Col(f.gun[c], x.guns);
    for (uint32_t c = 0; c < kBarrelCols; c++) h.Col(f.barrel[c], x.barrels);
    h.Done(lo, hi);
}

}  // namespace wshots
