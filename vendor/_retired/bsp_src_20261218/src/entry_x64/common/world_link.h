// world_link.h - C1 piece 1 "MIRROR": the 32-bit worker publishes the battle world once per game frame, BSP.exe keeps a 64-bit copy.
// claude2 world64_1412 (14/12/2026). Shared by BOTH sides: x64 BSP.exe (host\world_mirror.cpp) and the x86 DLL
// (src\dll\features\world_publish.cpp). CHUA THU in game. See MOD\agents\claude2\world64_1412\WORLD.md.
//
// One mapping "Local\bsp_world_<launcherPid>", made by BSP.exe at every start; its name reaches the worker in the environment variable
// BSP_WORLD (kEnvName). The DLL publishes whenever that variable is set; started without BSP.exe it is not, and nothing is published.
// The rows are only READ from exe memory; BSP.exe never sees an exe address except as an opaque 32-bit key.
//
// Layout (WorldBlock, every offset static_asserted below, x86 == x64 checked by offset_dump):
//     0        WorldHeader   4096 B   constants, states, heartbeat, counters of both sides, check results BSP.exe -> worker
//     4096     Frame[0]      kFrameBytes
//     4096+F   Frame[1]      kFrameBytes
// Two frames, written alternately (frame n goes to Frame[n & 1]); each has its own seqlock word `seq` (odd while the worker writes,
// 2n+2 when frame n is complete). BSP.exe copies the newest complete frame and checks seq again after the copy: a frame overwritten
// while it was copied is dropped (counted), never half-applied. The worker NEVER waits for BSP.exe.
//
// A frame = full rows of ALL live entities (SoA, row i of every array belongs to the same entity) + the create / destroy events
// since the previous frame + a per-row change mask. Full rows every frame make the copy self-healing: a frame BSP.exe missed loses
// nothing but the events of that frame, and BSP.exe re-derives those by diffing keys (counted as "healed").
//
// Identity: key = the exe object's address (stable while the object lives, reused after it is freed), serial = the worker's spawn
// counter for that key (a new serial each time the key appears again), so (key, serial) never names two different objects.
//
// hp (v4): BSP.exe owns it. Every change the game wants (ApplyDamage 0x879070, setter 0x877B90) is a question in the mailbox at 512..575
// (world_owner_link.h); the exe's own setter then writes BSP.exe's value at the old place. WorldHeader.hpWrites counts the hp writes done;
// FrameHeader.hpWritesBefore = that counter BEFORE the rows were gathered, so BSP.exe knows which rows are older than an answer it gave.
//
// Rules of the 32/64 border (as entry_ipc.h): fixed-width integers / float only, no pointers / size_t / bool / enum members, capacities
// powers of two, store-release / load-acquire through volatile + _ReadWriteBarrier (x86 / x64 are TSO). No names that are windows.h
// macros (small, near, far, min, max, interface, IN, OUT, ERROR).
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "../../shared/ipc/ops.h"      // op range registry

#if !defined(_M_IX86) && !defined(_M_X64)
#error "world_link.h: x86 / x64 only (TSO memory order is assumed)"
#endif

namespace wlink {

constexpr uint32_t kMagic = 0x57505342;           // 'BSPW'
constexpr uint32_t kVersion = 5;                  // 3 = owner mailbox; 5 = spin, dive, map (wishes of the AI and weapon lanes); 4 = hp always owned by BSP.exe: damage ring and compare counters gone
constexpr const char* kEnvName = "BSP_WORLD";     // environment variable with the mapping name (set by BSP.exe, always)
constexpr uint32_t kHeaderBytes = 4096;
constexpr uint32_t kCap = 4096;                   // entity rows per frame (700 expected in a big battle; more rows = frame refused, counted)
constexpr uint32_t kEventCap = 1024;              // create / destroy events per frame (more = the rest are left to BSP.exe's key diff)
constexpr uint32_t kFrames = 2;

// Op block 0x410..0x41F of shared\ipc\ops.h (kWorldLinkFirst): not records on a ring (the frame is a fixed SoA layout), but the
// frame header carries kOpFrame so a dump of the section is self-describing, and later pieces (commands BSP.exe -> worker, piece 3
// step B) take their ops from this block.
constexpr uint16_t kOpFrame = 0x410;
constexpr uint16_t kOpFirst = 0x410, kOpLast = 0x41F;
static_assert(kOpFirst == bspops::kWorldLinkFirst && kOpLast == bspops::kWorldLinkLast, "ops.h registry");

// WorldHeader.hostState (BSP.exe)
constexpr uint32_t kHostStarting = 0, kHostRunning = 1, kHostStopping = 2, kHostFailed = 3;
// WorldHeader.workerState (DLL)
constexpr uint32_t kWorkerNone = 0, kWorkerAttached = 1, kWorkerPublishing = 2, kWorkerOff = 3;

// Entity kinds (Row kind byte). Append only.
constexpr uint8_t kKindShip = 0, kKindSub = 1, kKindPlane = 2, kKindGround = 3, kKindProjectile = 4, kKindOther = 5;

// Per-row flags (kindFlags bits 16..31)
constexpr uint32_t kFlagDead = 1u << 16;          // the exe says destroyed / sinking (row still published until the object is freed)
constexpr uint32_t kFlagPlayer = 1u << 17;        // the unit the player controls now
constexpr uint32_t kFlagNoVel = 1u << 19;         // velocity not read (neither ship, plane nor shot): vel, spin = 0
constexpr uint32_t kFlagPoseStale = 1u << 18;     // the exe's world pose cache was not refreshed (byte e+C8h == 0): pose may be one step old

// Change mask bits (chg[]): which field groups differ from the previous frame (create = all bits)
// FrameHeader.flags
constexpr uint16_t kFrameHashed = 1;              // hashLo/hashHi are valid (the worker hashes only every WorldHeader.checkEvery-th frame)

constexpr uint32_t kChgPose = 1, kChgVel = 2, kChgHp = 4, kChgInfo = 8, kChgParent = 16, kChgAll = 31;   // spin belongs to kChgVel, dive to kChgInfo

// hp mailbox
constexpr uint32_t kOwnAskApply = 1, kOwnAskSetter = 2;                       // qKind
constexpr uint32_t kOwnAnsPass = 0, kOwnAnsEarly = 1, kOwnAnsValue = 2;      // aStatus
constexpr uint32_t kOwnWriting = 0xFFFFFFFFu;                                 // reqSeq while the DLL writes a question

#pragma pack(push, 8)
struct WorldHeader {                      // 4096 B
    uint32_t magic;                       // 0    kMagic (written last by BSP.exe)
    uint32_t version;                     // 4    kVersion
    uint32_t headerBytes;                 // 8    kHeaderBytes
    uint32_t totalBytes;                  // 12   sizeof(WorldBlock)
    uint32_t cap;                         // 16   kCap
    uint32_t eventCap;                    // 20   kEventCap
    uint32_t frameOffset;                 // 24   offsetof(WorldBlock, frame)
    uint32_t frameBytes;                  // 28   sizeof(Frame)
    uint32_t hostPid;                     // 32
    volatile uint32_t workerPid;          // 36
    volatile uint32_t hostState;          // 40   kHost*
    volatile uint32_t hostBeatMs;         // 44   GetTickCount() of BSP.exe's mirror thread (<= 50 ms apart while it runs)
    volatile uint32_t workerState;        // 48   kWorker*
    volatile uint32_t latest;             // 52   worker: number of the newest COMPLETE frame (+1; 0 = none yet)
    uint32_t staleMs;                     // 56   hostBeatMs older than this = BSP.exe gone (the DLL stops publishing, no harm either way)
    uint32_t checkEvery;                  // 60   the worker hashes every Nth frame (frameNo % N == 0), BSP.exe checks those it copies (0 = none)
    // ---- worker counters (64..)
    volatile uint32_t published;          // 64   frames published
    volatile uint32_t overCap;            // 68   frames refused: more than kCap live entities (nothing published for that frame)
    volatile uint32_t eventsLost;         // 72   events beyond kEventCap (BSP.exe heals them by key diff)
    volatile uint32_t readFaults;         // 76   exe objects skipped because a read looked wrong (bad pointer / NaN pose), first reasons logged by the DLL
    volatile uint32_t publishQpcSum;      // 80   QPC ticks spent publishing (low 32 bits of the sum; cost check < 0.1 ms per frame)
    volatile uint32_t publishQpcMax;      // 84   worst single publish (QPC ticks)
    volatile uint32_t qpcFreqLo;          // 88   worker's QueryPerformanceFrequency (low 32 bits; enough for logs)
    volatile uint32_t maxRows;            // 92   most rows ever published in one frame
    // ---- BSP.exe counters / check results (128..), the worker logs them at the end
    uint8_t pad0[128 - 96];
    volatile uint32_t copied;             // 128  frames copied into the 64-bit world
    volatile uint32_t torn;               // 132  frames overwritten during the copy (dropped, the next one is taken)
    volatile uint32_t missed;             // 136  frame numbers never seen (BSP.exe slower than the worker: harmless, full rows heal)
    volatile uint32_t checked;            // 140  frames whose hash was recomputed from the 64-bit world
    volatile uint32_t wrong;              // 144  ... and did not match the worker's hash (MUST stay 0)
    volatile uint32_t healedCreates;      // 148  rows whose key was unknown without a create event (missed frame)
    volatile uint32_t healedDestroys;     // 152  keys gone without a destroy event
    volatile uint32_t badEvents;          // 156  events that contradict the rows (create of a known key, destroy of a key still in rows)
    volatile uint32_t liveEntities;       // 160  entities in the 64-bit world after the last copy
    volatile uint32_t lastChecked;        // 164  frame number of the last check
    volatile uint32_t lastHostHashLo;     // 168  hash BSP.exe computed for lastChecked (low / high)
    volatile uint32_t lastHostHashHi;     // 172
    volatile uint32_t applyUsMax;         // 176  worst copy + apply time in BSP.exe, microseconds (not on the game thread)
    volatile uint32_t applyUsSum;         // 180
    // ---- hp owner (world_owner_link.h)
    volatile uint32_t hpWrites;           // 184  hp writes done by the hooked setter so far (frame check: see FrameHeader.hpWritesBefore)
    volatile uint32_t hFrames;            // 188  frames whose rows were checked against the 64-bit hp
    uint8_t pad2[256 - 192];
    // worker side (256..), written by the DLL's hooks (0x879070 ApplyDamage, 0x877B90 setter)
    volatile uint32_t wOwnerOn;           // 256  1 = both hooks are in and ask BSP.exe
    volatile uint32_t wAsks;              // 260  questions sent through the mailbox (apply + setter)
    volatile uint32_t wAnswered;          // 264  ... answered in time
    volatile uint32_t wTimeouts;          // 268  ... not answered within owner_timeout_us: the DLL computed it (same formula)
    volatile uint32_t wPass;              // 272  answers "pass" (unit not in the 64-bit world): the DLL computed it
    uint32_t pad3;                        // 276
    volatile uint32_t wValue;             // 280  ApplyDamage calls whose hp would change
    volatile uint32_t wSetterAsks;        // 284  setter calls outside ApplyDamage (0x6F47F0, ...) whose hp would change
    volatile uint32_t wReqDiffer;         // 288  the exe's own requested bits != the decided ones (the decided value is written; expected 0)
    volatile uint32_t wForced;            // 292  decided value not taken by the exe body (it returned early): the setter called by the hook
    volatile uint32_t wCopied;            // 296  setter calls whose +370h after == the decided value
    volatile uint32_t wCopyWrong;         // 300  ... != the decided value (MUST stay 0)
    volatile uint32_t wComputedHere;      // 304  decisions the DLL computed itself (no BSP.exe, timeout, pass, unpublished object)
    volatile uint32_t wAskUsMax;          // 308  worst round trip, microseconds
    volatile uint32_t wAskUsSum;          // 312  sum of round trips, microseconds
    volatile uint32_t wNested;            // 316  apply calls nested inside another apply on the same thread
    // BSP.exe side (320..)
    volatile uint32_t hAsks;              // 320  questions handled
    volatile uint32_t hPass;              // 324  key not a published unit with hp (pass)
    volatile uint32_t hAdopted;           // 328  the exe's hp before != the 64-bit truth: the exe's value adopted first (outside write / missed copy)
    volatile uint32_t hEarly;             // 332  apply: early return decided in 64-bit
    volatile uint32_t hValue;             // 336  apply: value decided in 64-bit
    volatile uint32_t hSetter;            // 340  setter questions answered
    volatile uint32_t hFrameEqual;        // 344  owner frames: unit truth == row
    volatile uint32_t hFrameDiffer;       // 348  ... != row (row adopted, logged)
    volatile uint32_t hFrameNewer;        // 352  ... skipped: answered after the row was gathered
    volatile uint32_t hAnswerUsMax;       // 356  worst lock + compute time per question in BSP.exe, microseconds
    volatile uint32_t setterNoChange;     // 360  setter calls that leave +370h as it is: fast path, no question (plain count)
    volatile uint32_t wUnpublished;       // 364  ... of wComputedHere: hp change of an object that is not a published unit (no round trip)
    volatile uint32_t noVelKinds;         // 368  kinds whose objects have no Dyn controller at +1018h (learned / known): velocity 0, kFlagNoVel
    volatile uint32_t velFaults;          // 372  SEH faults while following +1018h (each teaches its kind; expected a handful per run)
    // FLIGHT_7 (DRAFT_7, worker side only; BSP.exe does not read them): where the publish time goes
    volatile uint32_t gatherQpcSum;       // 376  QPC ticks of the walk (game thread)
    volatile uint32_t finishQpcSum;       // 380  QPC ticks of serials / events / keys / hash / complete (helper thread with [world] finish_thread=1)
    volatile uint32_t finishQpcMax;       // 384
    volatile uint32_t walkedMax;          // 388  longest chain walked (entities, published or not)
    volatile uint32_t poseBad;            // 392  objects skipped for a non-finite pose (no exception; was counted in readFaults before DRAFT_7)
    volatile uint32_t sehFaults;          // 396  objects whose read raised an exception (the expensive kind; expected 0)
    volatile uint32_t shotsSkipped;       // 400  projectile entity-frames left out ([world] skip_shots=1: world_shots carries them)
    volatile uint32_t helperWaits;        // 404  walks that had to wait for the helper to finish the previous frame
    volatile uint32_t helperRefused;      // 408  frames not published because the helper was still busy after 100 ms
    uint8_t pad1[512 - 412];
    // the mailbox (512..575): one question at a time (the DLL serialises its askers). Seqlock: reqSeq = kOwnWriting while the DLL
    // fills the question, then n; BSP.exe copies it, checks reqSeq again, answers, then ansSeq = n. The DLL waits for ansSeq == n
    // (spin, then SwitchToThread) up to [world] owner_timeout_us; a late answer for n is ignored (ansSeq != the next n).
    volatile uint32_t reqSeq;             // 512
    volatile uint32_t ansSeq;             // 516
    uint32_t qKind;                       // 520  kOwnAsk*
    uint32_t qKey;                        // 524  unit key (exe address, opaque)
    uint32_t qValue;                      // 528  apply: damage bits; setter: requested bits
    uint32_t qHpBefore;                   // 532  +370h now
    uint32_t qHpMax;                      // 536  +36Ch now
    uint32_t qArmour;                     // 540  +150h (apply)
    uint32_t qNetMode;                    // 544  [Game+1FE4h] (apply; 0 when Game is null)
    uint32_t qDying;                      // 548  byte +5Eh (apply)
    uint32_t qFpuCw;                      // 552  caller's x87 control word (PC field: 0 = PC24 -> float, else double)
    uint32_t qCaller;                     // 556  return address in the exe
    uint32_t aStatus;                     // 560  kOwnAns*
    uint32_t aRequested;                  // 564  apply: the 64-bit nh (what the exe body should pass to the setter)
    uint32_t aResult;                     // 568  hp bits after the setter rule (the copy the exe must hold)
    uint32_t aFor;                        // 572  reqSeq this answer belongs to
    uint8_t tail[4096 - 576];
};
static_assert(sizeof(WorldHeader) == 4096, "WorldHeader size");

struct FrameHeader {                      // 128 B
    volatile uint32_t seq;                // 0    seqlock: 2n+1 while frame n is written, 2n+2 when it is complete
    uint16_t op;                          // 4    kOpFrame
    uint16_t flags;                       // 6    kFrameHashed
    uint32_t frameNo;                     // 8    n (0, 1, 2, ...) = worker frames published so far
    uint32_t gameFrame;                   // 12   the exe's frame counter when it was taken (informational)
    uint32_t count;                       // 16   rows (live entities)
    uint32_t createCount;                 // 20   create events (keys in created[])
    uint32_t destroyCount;                // 24   destroy events (key + serial in destroyed[] / destroyedSerial[])
    uint32_t hashLo;                      // 28   FNV-1a 64 of the rows as the worker wrote them (see RowHash)
    uint32_t hashHi;                      // 32
    uint32_t qpcLo;                       // 36   worker QPC when the frame was complete (low / high)
    uint32_t qpcHi;                       // 40
    float gameTime;                       // 44   seconds of game time (exe clock) when taken, informational
    uint32_t hpWritesBefore;              // 48   WorldHeader.hpWrites before the rows were gathered
    float map[4];                         // 52   the map's rectangle as the exe keeps it, Game +711Ch, +7130h, +7128h, +7124h (aic::MapRect's order)
    uint8_t tail[128 - 68];
};
static_assert(sizeof(FrameHeader) == 128, "FrameHeader size");

struct Frame {
    FrameHeader h;
    // ---- rows (SoA). Every array has kCap entries; only [0, count) is valid.
    uint32_t key[kCap];                   // exe object address (opaque 32-bit key)
    uint32_t serial[kCap];                // worker spawn counter of this key (identity = key + serial)
    uint32_t kindFlags[kCap];             // bits 0..7 kind (kKind*), 8..15 party (0 allied, 1 japanese, 2 neutral, 255 unknown), 16..31 kFlag*
    int32_t classId[kCap];                // the exe's kind id [e+C4h] (w64::IsKindOf takes it), -1 unknown
    uint32_t parent[kCap];                // key of the parent object (squadron's carrier, turret's ship), 0 = none
    float pose[kCap][12];                 // rows like the exe's matrix: right, up, forward, position (world, metres)
    float vel[kCap][3];                   // linear velocity, world m/s
    float hp[kCap];                       // hit points now
    float hpMax[kCap];                    // hit points at full health
    uint32_t chg[kCap];                   // kChg* bits versus the previous frame
    // ---- events since the previous frame
    uint32_t created[kEventCap];          // row index of each new entity
    uint32_t destroyed[kEventCap];        // key of each gone entity
    uint32_t destroyedSerial[kEventCap];  // its serial
    // ---- more of the rows (version 5)
    float spin[kCap][3];                  // angular velocity: ships of their Dyn body (world axes), planes [e+AF8h] (the rates the exe's lead 0x901C20 uses)
    float dive[kCap][2];                  // submarines: the dive lines [e+1200h], [e+1204h]; others 0
};

struct WorldBlock {
    WorldHeader h;
    Frame frame[kFrames];
};
#pragma pack(pop)

constexpr uint32_t kFrameBytes = static_cast<uint32_t>(sizeof(Frame));
static_assert(offsetof(WorldHeader, copied) == 128 && offsetof(WorldHeader, applyUsSum) == 180, "WorldHeader layout");
static_assert(offsetof(WorldHeader, hpWrites) == 184 && offsetof(FrameHeader, hpWritesBefore) == 48, "hp write counter layout");
static_assert(offsetof(WorldHeader, wOwnerOn) == 256 && offsetof(WorldHeader, hAsks) == 320 && offsetof(WorldHeader, reqSeq) == 512 &&
              offsetof(WorldHeader, aFor) == 572 && offsetof(WorldHeader, tail) == 576, "WorldHeader layout v3");
static_assert(offsetof(Frame, key) == 128 && offsetof(Frame, serial) == 128 + 4 * kCap, "Frame layout");
static_assert(offsetof(Frame, pose) == 128 + 20 * kCap && offsetof(Frame, vel) == 128 + 68 * kCap && offsetof(Frame, hp) == 128 + 80 * kCap,
              "Frame layout");
static_assert(offsetof(Frame, chg) == 128 + 88 * kCap && offsetof(Frame, created) == 128 + 92 * kCap, "Frame layout");
static_assert(offsetof(Frame, spin) == 128 + 92 * kCap + 12 * kEventCap && sizeof(Frame) == 128 + 112 * kCap + 12 * kEventCap, "Frame size");
static_assert(offsetof(FrameHeader, map) == 52, "FrameHeader map");
static_assert(offsetof(WorldBlock, frame) == 4096 && sizeof(WorldBlock) == 4096 + 2 * sizeof(Frame), "WorldBlock layout");
static_assert((kCap & (kCap - 1)) == 0 && (kEventCap & (kEventCap - 1)) == 0, "capacities are powers of two");

inline void MapName(char* out, size_t n, uint32_t launcherPid) {
    // "Local\bsp_world_<pid>" without printf (the DLL side keeps CRT use small)
    const char* p = "Local\\bsp_world_"; size_t i = 0;
    while (*p && i + 1 < n) out[i++] = *p++;
    char d[12]; int k = 0; uint32_t v = launcherPid; do { d[k++] = static_cast<char>('0' + v % 10); v /= 10; } while (v && k < 11);
    while (k && i + 1 < n) out[i++] = d[--k];
    out[i] = 0;
}

inline uint32_t LoadAcquire(const volatile uint32_t* p) { const uint32_t v = *p; _ReadWriteBarrier(); return v; }
inline void StoreRelease(volatile uint32_t* p, uint32_t v) { _ReadWriteBarrier(); *p = v; }

// ---- hash of the rows, computed the same way on both sides. Field by field (not the raw arrays) so that BSP.exe can compute it
// from its OWN structs: that is the check that the 64-bit world holds what the worker sent. Floats are hashed as bits: the copy
// must be exact (it is a copy, not a recomputation; threshold rules apply to ports, not to a memcpy).
// Two 32-bit lanes, one word per step (no 64-bit multiply: the worker is x86 and hashes ~16k words per tick on the game thread).
// An integrity check between our own two copies, not a defence against crafted input.
struct Fnv64 {
    uint32_t a = 2166136261u, b = 0x9E3779B9u;
    uint64_t h = 0;   // valid after Done()
    void U32(uint32_t v) { a = (a ^ v) * 16777619u; b = ((b + v) * 0x85EBCA6Bu); b ^= b >> 15; }
    void F32(float f) { uint32_t v; memcpy(&v, &f, 4); U32(v); }
    uint64_t Done() { h = (static_cast<uint64_t>(a) << 32) | b; return h; }
};
struct RowView {                          // one entity as both sides see it (the hash input)
    uint32_t key, serial, kindFlags; int32_t classId; uint32_t parent;
    float pose[12]; float vel[3]; float hp, hpMax; float spin[3], dive[2];
};
inline void HashRow(Fnv64& f, const RowView& r) {
    f.U32(r.key); f.U32(r.serial); f.U32(r.kindFlags); f.U32(static_cast<uint32_t>(r.classId)); f.U32(r.parent);
    for (int i = 0; i < 12; i++) f.F32(r.pose[i]);
    for (int i = 0; i < 3; i++) f.F32(r.vel[i]);
    f.F32(r.hp); f.F32(r.hpMax);
    for (float x : r.spin) f.F32(x);
    f.F32(r.dive[0]); f.F32(r.dive[1]);
}
inline RowView RowAt(const Frame& fr, uint32_t i) {
    RowView r;
    r.key = fr.key[i]; r.serial = fr.serial[i]; r.kindFlags = fr.kindFlags[i]; r.classId = fr.classId[i]; r.parent = fr.parent[i];
    memcpy(r.pose, fr.pose[i], sizeof r.pose); memcpy(r.vel, fr.vel[i], sizeof r.vel); r.hp = fr.hp[i]; r.hpMax = fr.hpMax[i];
    memcpy(r.spin, fr.spin[i], sizeof r.spin); memcpy(r.dive, fr.dive[i], sizeof r.dive);
    return r;
}
inline uint64_t FrameHash(const Frame& fr, uint32_t count) {
    Fnv64 f; f.U32(count);
    for (uint32_t i = 0; i < count; i++) {   // straight from the arrays (same order of words as HashRow on a RowView)
        f.U32(fr.key[i]); f.U32(fr.serial[i]); f.U32(fr.kindFlags[i]); f.U32(static_cast<uint32_t>(fr.classId[i])); f.U32(fr.parent[i]);
        for (int k = 0; k < 12; k++) f.F32(fr.pose[i][k]);
        for (int k = 0; k < 3; k++) f.F32(fr.vel[i][k]);
        f.F32(fr.hp[i]); f.F32(fr.hpMax[i]);
        for (int k = 0; k < 3; k++) f.F32(fr.spin[i][k]);
        f.F32(fr.dive[i][0]); f.F32(fr.dive[i][1]);
    }
    return f.Done();
}

}  // namespace wlink
