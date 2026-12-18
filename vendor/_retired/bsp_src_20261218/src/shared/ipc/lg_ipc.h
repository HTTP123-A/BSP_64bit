// lg_ipc.h - LOGIC64 IPC contract (v2 = framework of Codex task logic64_ipc, moved here 08/12, luong G) between the
// 32-bit adapters (bsp_ultra.dll, tests) and the 64-bit
// logic worker (bsp_logic64.exe, or later a thread of bsp_r4host.exe). Included by BOTH sides. Portable: no WinAPI.
// Rules (MIGRATE_MAP 11): no pointers / size_t / bool / enums in shared structs, fixed-width types only, same size in x86
// and x64 (static_assert), one publish per game tick per direction. Plan: MOD\LOGIC64_PLAN_2026-12-08.md section 3.
//
// Shared memory "Local\bsp_lg_<gamepid>": [LgHeader 256 B][request ring reqBytes][response ring respBytes].
// Events: "Local\bsp_lg_req_<pid>" (adapter -> worker: a tick was posted), "Local\bsp_lg_resp_<pid>" (worker -> adapter).
// Positions are free-running uint32 byte counters; ring sizes are powers of two (write - read = bytes in use).
//
// v3 (claude2 opt_one_worker, 09/12/2026, CHUA THU in game; refine_plan P1.1 + P3.1, KE_HOACH_SAU_100 1.1):
//  * header re-laid out by WRITER, one 64-byte cache line each: [0] constants + stop, [1] adapter-hot (reqWrite, respRead,
//    tickPosted, clientWaiting), [2] worker-hot (reqRead, respWrite, tickDone, workerSpinning, done stamp, counters),
//    [3] worker-cold (pid, ready, workerBeat, flags, faults, spin stats). workerBeat no longer shares the line the adapter
//    spins on (tickDone): no false sharing inside WaitDone. Field NAMES are unchanged (audio hosts, lh_ring.h, tests use
//    them by name), offsets are not: every module that includes this header must be rebuilt (version check: 2 != 3 ->
//    the worker exits with code 3, the adapter computes locally; nothing crashes).
//  * workerSpinning (worker: 1 while it polls the request ring): EndTick() skips SetEvent(evReq) then. Dekker pair: each
//    side stores its own flag/position, full fence, then reads the other's (lg::FullFence).
//  * clientWaiting (adapter: 1 while it sleeps on evResp): the worker signals evResp only then (v2 signalled after every
//    Serve() and nobody waited). Capability bits in workerFlags tell the adapter what this worker does.
//  * LGF_ACK on a request record: after its handler the worker publishes the answers so far plus one OP_REQ_DONE (tick =
//    the request's tick). The shared client (adapter32\lg_hub.h) uses the record tick as a per-request tag, so many
//    requests of many modules ride ONE tick and each caller is released as soon as its own answer is complete.
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace lg {

constexpr uint32_t kMagic = 0x3436474C;   // 'LG64'
#ifdef LG_BAD_VERSION
constexpr uint32_t kVersion = 4;
#else
constexpr uint32_t kVersion = 3;   // v3: header by writer cache line, spin / wait flags, LGF_ACK + OP_REQ_DONE (09/12)
#endif
constexpr uint32_t kCacheLine = 64;
constexpr uint32_t kHeaderBytes = 256;
constexpr uint32_t kAlign = 8;

struct LgHeader {
    // ---- line 0: written once by the adapter at Create (stop: rarely). Read-mostly for both sides.
    uint32_t magic, version, headerBytes, reqBytes, respBytes, _pad0;
    volatile uint32_t gamePid;
    volatile uint32_t stop;                  // adapter: 1 = worker should exit
    uint32_t _line0[8];
    // ---- line 1: adapter-hot (only the adapter writes)
    volatile uint32_t reqWrite;              // request ring: adapter writes
    volatile uint32_t respRead;              // response ring: adapter reads
    volatile uint32_t tickPosted;            // adapter: last tick whose records are all in the request ring
    volatile uint32_t clientWaiting;         // adapter: 1 = sleeping on evResp (worker must SetEvent), 0 = spinning / away
    uint32_t _line1[12];
    // ---- line 2: worker-hot (only the worker writes; the adapter polls tickDone / respWrite here)
    volatile uint32_t reqRead;               // request ring: worker reads
    volatile uint32_t respWrite;             // response ring: worker writes
    volatile uint32_t tickDone;              // worker: last tick whose results are all in the response ring
    volatile uint32_t workerSpinning;        // worker: 1 = polling the request ring (adapter may skip SetEvent(evReq))
    volatile uint32_t doneLo, doneHi;        // worker: QPC stamp of the last tickDone
    volatile uint32_t workerTicks, workerItems;
    uint32_t _line2[8];
    // ---- line 3: worker-cold (heartbeat, identity, statistics)
    volatile uint32_t workerPid;
    volatile uint32_t workerReady;           // worker: 1 = attached and serving
    volatile uint32_t workerBeat;            // worker: +1 every loop turn (adapter: stale -> treat as dead, compute locally)
    volatile uint32_t workerFlags;           // worker: kWf* bits below
    volatile uint32_t workerFaults, workerSlow, slowCount;
    volatile uint32_t spinUsNow;             // worker: current adaptive spin (us)
    volatile uint32_t spinHits, spinMiss;    // worker: request came during the spin / worker went to sleep
    volatile uint32_t sleeps, respSignals;   // worker: waits on evReq / SetEvent(evResp) done for a waiting adapter
    volatile uint32_t ackFails;              // worker: LGF_ACK requests whose answer did not fit (no OP_REQ_DONE sent)
    uint32_t _line3[3];
};
static_assert(offsetof(LgHeader, magic) == 0, "LgHeader.magic");
static_assert(offsetof(LgHeader, version) == 4, "LgHeader.version");
static_assert(offsetof(LgHeader, headerBytes) == 8, "LgHeader.headerBytes");
static_assert(offsetof(LgHeader, reqBytes) == 12, "LgHeader.reqBytes");
static_assert(offsetof(LgHeader, respBytes) == 16, "LgHeader.respBytes");
static_assert(offsetof(LgHeader, _pad0) == 20, "LgHeader._pad0");
static_assert(offsetof(LgHeader, gamePid) == 24, "LgHeader.gamePid");
static_assert(offsetof(LgHeader, stop) == 28, "LgHeader.stop");
static_assert(offsetof(LgHeader, _line0) == 32, "LgHeader._line0");
static_assert(offsetof(LgHeader, respRead) == 68, "LgHeader.respRead");
static_assert(offsetof(LgHeader, tickPosted) == 72, "LgHeader.tickPosted");
static_assert(offsetof(LgHeader, _line1) == 80, "LgHeader._line1");
static_assert(offsetof(LgHeader, respWrite) == 132, "LgHeader.respWrite");
static_assert(offsetof(LgHeader, doneLo) == 144, "LgHeader.doneLo");
static_assert(offsetof(LgHeader, doneHi) == 148, "LgHeader.doneHi");
static_assert(offsetof(LgHeader, workerTicks) == 152, "LgHeader.workerTicks");
static_assert(offsetof(LgHeader, workerItems) == 156, "LgHeader.workerItems");
static_assert(offsetof(LgHeader, _line2) == 160, "LgHeader._line2");
static_assert(offsetof(LgHeader, workerReady) == 196, "LgHeader.workerReady");
static_assert(offsetof(LgHeader, workerFlags) == 204, "LgHeader.workerFlags");
static_assert(offsetof(LgHeader, workerFaults) == 208, "LgHeader.workerFaults");
static_assert(offsetof(LgHeader, workerSlow) == 212, "LgHeader.workerSlow");
static_assert(offsetof(LgHeader, slowCount) == 216, "LgHeader.slowCount");
static_assert(offsetof(LgHeader, spinUsNow) == 220, "LgHeader.spinUsNow");
static_assert(offsetof(LgHeader, spinHits) == 224, "LgHeader.spinHits");
static_assert(offsetof(LgHeader, spinMiss) == 228, "LgHeader.spinMiss");
static_assert(offsetof(LgHeader, sleeps) == 232, "LgHeader.sleeps");
static_assert(offsetof(LgHeader, respSignals) == 236, "LgHeader.respSignals");
static_assert(offsetof(LgHeader, ackFails) == 240, "LgHeader.ackFails");
static_assert(offsetof(LgHeader, _line3) == 244, "LgHeader._line3");
static_assert(sizeof(LgHeader) == kHeaderBytes, "LgHeader layout");
static_assert(offsetof(LgHeader, reqWrite) == 64 && offsetof(LgHeader, clientWaiting) == 76, "LgHeader line 1");
static_assert(offsetof(LgHeader, reqRead) == 128 && offsetof(LgHeader, tickDone) == 136 && offsetof(LgHeader, workerSpinning) == 140,
              "LgHeader line 2");
static_assert(offsetof(LgHeader, workerPid) == 192 && offsetof(LgHeader, workerBeat) == 200, "LgHeader line 3");
// the point of v3: what one side spins on never shares a 64-byte line with what the other side writes every turn
static_assert(offsetof(LgHeader, workerBeat) / kCacheLine != offsetof(LgHeader, tickDone) / kCacheLine, "workerBeat vs tickDone");
static_assert(offsetof(LgHeader, reqWrite) / kCacheLine != offsetof(LgHeader, reqRead) / kCacheLine, "reqWrite vs reqRead");
static_assert(offsetof(LgHeader, respWrite) / kCacheLine != offsetof(LgHeader, respRead) / kCacheLine, "respWrite vs respRead");
static_assert(offsetof(LgHeader, clientWaiting) / kCacheLine != offsetof(LgHeader, workerSpinning) / kCacheLine, "wait flags");

// workerFlags bits
enum : uint32_t {
    kWfX64 = 1u,          // x64 build
    kWfGcc = 2u,          // gcc build
    kWfSignalResp = 4u,   // v3: SetEvent(evResp) when clientWaiting = 1 (adapter may sleep in WaitDone)
    kWfSpinFlag = 8u,     // v3: publishes workerSpinning (adapter may skip SetEvent(evReq))
    kWfAck = 16u,         // v3: LGF_ACK / OP_REQ_DONE supported
};
// request record flags (LgRec::flags); bit 0..7 belong to the module (dyn: bit0 = clear lib)
enum : uint16_t { LGF_ACK = 0x8000 };

// Record header (16 B). size = whole record incl. header, multiple of 8. tick = game tick the record belongs to.
#pragma pack(push, 1)
struct LgRec { uint16_t op; uint16_t flags; uint32_t size; uint32_t tick; uint32_t count; };
#pragma pack(pop)
static_assert(offsetof(LgRec, op) == 0, "LgRec.op");
static_assert(offsetof(LgRec, flags) == 2, "LgRec.flags");
static_assert(offsetof(LgRec, size) == 4, "LgRec.size");
static_assert(offsetof(LgRec, count) == 12, "LgRec.count");
static_assert(offsetof(LgRec, tick) == 8 && sizeof(LgRec) == 16, "LgRec");

// Op range 0x200.. (render ring uses < 0x40 and 0x100.. for R7), so the two could share a mapping later without clashes.
enum : uint16_t {
    OP_WRAP = 0x200,        // padding to the end of the ring; continue at offset 0
    OP_TICK_BEGIN,          // TickRec
    OP_TICK_END,            // no payload: everything of this tick was posted (worker answers with OP_TICK_END too)
    OP_RESET,               // new Lua state / new mission: forget every per-object state
    OP_REQ_DONE = 0x3FE,    // v3, worker -> adapter, no payload: every answer of the LGF_ACK request with this tick is published
    // 0x204..0x21F: MSL guidance (lg_msl.h). 0x2E0..0x2FF: framework tests (test\lg_testjob.h, LG_TEST builds only).
    OP_MSL_CFG = 0x204,     // count x MslCfgRec  (GuideCfg table, sent when it changes)
    OP_MSL_GUIDE,           // count x MslReq     (missiles of this tick / call)
    OP_MSL_GUIDE_RES,       // count x MslRes     (worker -> adapter)
    OP_MSL_SEED,            // count x MslSeedRec (adapter's state of a key: after a worker (re)start / a key new to it)
    // 0x220..0x23F: Dyn collision/contact (lg_dyn.h; collide-cpp B7, records in MOD\migrate\collide\include\dyn_cap.h)
    OP_DYN_LIB = 0x220,     // count chunks {Legacy32_DynCapChunk + bytes} DC_HULL / DC_TERRAIN; flags bit0 = clear first
    OP_DYN_STEP_IN,         // World + Body[n_body] + Shape[n_shape] + Manifold[n_manifold] (one DC_FRAME body, phase 0)
    OP_DYN_STEP_OUT,        // worker -> adapter: World + Manifold[n_manifold] + DynVel[n_body] (lg_dyn.h)
    OP_DYN_STATS,           // adapter -> worker: no payload; worker answers OP_DYN_STATS with one DynStatsRec
// 0x240..0x25F: reserved for the S2 VFS block ops (claude2 s2_vfs). 0x260..0x27F: reserved for the flight fast batch
// ([flight] fast_batch64=1: 0x260 STEP_IN / 0x261 STEP_OUT / 0x262 STATS in flight\fast\lg\lg_flight_batch.h, claude2
// fast_flight, registered in the worker 09/12).
// 0x280..0x28D: AUDIO64 (claude2 B18, migrate\audio64): its own 64-bit process bsp_au64.exe + au_inproc64.dll, not this worker. 0x28E..0x29F spare.
// 0x2A0..0x2BF: REMOTE64 (logic-64 09/12): 0x2A0 RX_START / 0x2A1 RX_RESUME / 0x2A2 RX_NEED / 0x2A3 RX_DONE in lg_remote.h
// (exe functions run in the worker against live 32-bit memory; guns-cpp B5 kernels, P4 bullet/bomb 0x101/0x102, win\lg_remote_ops.cpp).
// 0x2C0..0x2CF: ANIM64 (claude2 b9_anim_bit64, 09/12): 0x2C0 BLOCK_IN / 0x2C1 BLOCK_OUT / 0x2C2 POSE_IN / 0x2C3 POSE_OUT /
// 0x2C4 STATS in include\lg_anim64.h (B9 actuator block batch + pose shadow).
// 0x2D0..0x2DF: SENSOR64 (claude2 b14_sensor_bit64, 09/12): 0x2D0 SENSOR_PLAN / 0x2D1 SENSOR_RES in include\lg_sensor.h.
// 0x2E0..0x2FF: framework tests (above). Worker table goes to 0x3FF (lg_worker.h, 09/12):
// 0x300..0x31F: B8 AI (claude2 b8_ai_bit64). 0x320..0x33F: A1/A2 ship/sub drive (claude2 a1a2_ship_bit64).
// 0x340..0x35F: B15/B16 (claude2 b15b16_bit64). 0x360..0x363: MMOD64 (B11 .mmod parse, include\lg_mmod64.h).
// 0x364..0x365: VDC64 (B10 DeviceClass planner, include\lg_vdc64.h). 0x366..0x369: DATA64 B13 missionload (claude2 b10_b13_bit64, include\lg_dt64.h).
// 0x370..0x37F: DMGQ64 (collide-cpp B6, collide\include\lg_dmgq64.h). 0x380..0x383: LUASYS64 (lua-cpp B4, migrate\lua\sys64\luasys64_ring.h), 0x384..0x38F spare for it.
// 0x390..0x39F: VFS64 (ocean-64 B12, migrate\vfs64\lg_vfs64.h). 0x3A0..0x3A2: FRAME64 (claude2 B17, migrate\frame64\include\lg_frame64.h), 0x3A3..0x3BF spare. 0x3C0..0x3FD: free.
// 0x3FE: OP_REQ_DONE (v3 framework). 0x3FF: reserved for the framework.
};

struct TickRec { double gameTime; uint32_t tick, _pad; };
static_assert(offsetof(TickRec, gameTime) == 0, "TickRec.gameTime");
static_assert(offsetof(TickRec, _pad) == 12, "TickRec._pad");
static_assert(offsetof(TickRec, tick) == 8 && sizeof(TickRec) == 16, "TickRec");

inline uint32_t AlignUp(uint32_t n) { return (n + (kAlign - 1)) & ~(kAlign - 1); }

// ---- single-producer / single-consumer byte ring over shared memory (x86/x64 TSO; fences keep the compiler honest)
inline uint32_t LoadAcq(const volatile uint32_t& v) { const uint32_t x = v; std::atomic_thread_fence(std::memory_order_acquire); return x; }
inline void StoreRel(volatile uint32_t& v, uint32_t x) { std::atomic_thread_fence(std::memory_order_release); v = x; }
// store -> load ordering (x86 TSO lets a later load pass an earlier store): the Dekker pairs of v3 (spinning / waiting
// flags against ring positions) need a real fence (mfence / lock-prefixed op), not only a compiler barrier
inline void FullFence() { std::atomic_thread_fence(std::memory_order_seq_cst); }

struct RingW {   // producer side: records are written privately, then Publish() makes them visible at once
    uint8_t* data; uint32_t bytes; volatile uint32_t* wpos; const volatile uint32_t* rpos;
    uint32_t pending = 0;    // local write position (>= *wpos)
    bool failed = false;
    bool begun = false;
    void Begin() { if (!begun) { pending = *wpos; begun = true; } }
    // reserve a record of payload `payload` bytes; nullptr = ring full (caller drops this tick, falls back locally)
    LgRec* Reserve(uint16_t op, uint32_t payload, uint32_t tick, uint32_t count) {
        Begin();
        if (payload > bytes || bytes - payload < sizeof(LgRec)) { failed = true; return nullptr; }
        const uint32_t need = AlignUp(uint32_t(sizeof(LgRec)) + payload);
        uint32_t off = pending & (bytes - 1);
        const uint32_t tail = bytes - off;
        const uint32_t used = pending - LoadAcq(*rpos);
        if (tail < need) {   // wrap record fills the tail
            if (uint64_t(used) + tail + need > bytes) { failed = true; return nullptr; }
            if (tail >= sizeof(LgRec)) { LgRec w{OP_WRAP, 0, tail, tick, 0}; std::memcpy(data + off, &w, sizeof w); }
            pending += tail; off = 0;
        } else if (uint64_t(used) + need > bytes) { failed = true; return nullptr; }
        LgRec* r = reinterpret_cast<LgRec*>(data + off);
        r->op = op; r->flags = 0; r->size = need; r->tick = tick; r->count = count;
        pending += need;
        return r;
    }
    void Publish() { if (begun) { StoreRel(*wpos, pending); begun = false; } }
    void Abort() { begun = false; }   // records written since Begin() are dropped (never published)
};
static_assert(sizeof(uint32_t) == 4, "");

struct RingR {   // consumer side
    const uint8_t* data; uint32_t bytes; const volatile uint32_t* wpos; volatile uint32_t* rpos;
    uint32_t resyncs = 0;    // review_frame64_hang: times a corrupt cursor / record header made us drop everything up to wpos
    // next record or nullptr; Done(rec) after use. A tail smaller than a header is skipped like a wrap record.
    // A ring that is not in a valid state (cursor ahead of the writer, record size 0 / not a multiple of 8 / past the tail or
    // past the published bytes: e.g. two clients sharing one mapping, torn memory) is never followed: it is skipped to wpos and
    // counted, so a consumer loop cannot spin on a size-0 record (the au_inproc64 hang).
    const LgRec* Next() {
        for (;;) {
            const uint32_t r = *rpos, w = LoadAcq(*wpos);
            if (r == w) return nullptr;
            const uint32_t avail = w - r;
            if (avail > bytes) { StoreRel(*rpos, w); ++resyncs; return nullptr; }
            const uint32_t off = r & (bytes - 1), tail = bytes - off;
            if (tail < sizeof(LgRec)) {
                if (avail < tail) { StoreRel(*rpos, w); ++resyncs; return nullptr; }
                StoreRel(*rpos, r + tail); continue;
            }
            const LgRec* rec = reinterpret_cast<const LgRec*>(data + off);
            const uint32_t sz = rec->size;
            if (sz < sizeof(LgRec) || (sz & (kAlign - 1)) || sz > tail || sz > avail) { StoreRel(*rpos, w); ++resyncs; return nullptr; }
            if (rec->op == OP_WRAP) { StoreRel(*rpos, r + sz); continue; }
            return rec;
        }
    }
    void Done(const LgRec* rec) { StoreRel(*rpos, *rpos + rec->size); }
};

template <class T> inline T* Payload(LgRec* r) { return reinterpret_cast<T*>(r + 1); }
template <class T> inline const T* Payload(const LgRec* r) { return reinterpret_cast<const T*>(r + 1); }

}  // namespace lg


