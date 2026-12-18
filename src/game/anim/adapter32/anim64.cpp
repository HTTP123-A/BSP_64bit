// [anim64] ANIM64 (claude2 b9_anim_bit64, 09/12/2026; MIXED-LIST FIX claude2 as1_fix 09/12): B9 actuator / animation on
// the 64-bit worker bsp_logic64.exe (ops 0x2C0..0x2C4, lg_anim64.h, worker side unchanged). For native-logic / logic-64
// to merge (as1_fix\HOOK_NOTES.md). CHUA THU trong game (the mixed-list version).
// GROUP COMMIT (claude2 anim64_threads, 09/12/2026; CHUA THU trong game): BIT64_AS2 on LG fell back 88% because the
// phase-B walks run on several job threads and shared ONE channel behind a TryLock: the losing thread computed locally
// (steps 78,888 = worker 9,577 + DLL 68,078, "busy" ~ "no answer", only 67 real timeouts) and every round trip carried
// 1 step (the real list shape is [A s, foreign s, ...]: each segment is 1 step). Now a segment that is ready is QUEUED;
// the thread that gets the channel lock (leader) posts EVERY queued segment of every thread in one tick, waits, hands
// each owner its answers and marks them done. A thread that loses the lock waits (spin, bounded by join_us) for a
// leader to take its segment, or takes the lock itself when it frees; its own Apply() still runs on its own thread,
// inside its own step call, before its walk reaches the barrier (ordering rules below unchanged). One worker, worker
// side unchanged (each item carries its own pc / key / seq; the worker solves item by item).
//   join_us=500      ; NEW: longest wait in the queue before a leader takes the segment; later -> DLL port (counted
//                    ; "queue timeout"). Once taken, the owner waits for the leader (bounded by budget_us).
//   bsp_ultra.ini
//   [anim64]
//   enabled=0        ; 1 = install (main.cpp, AFTER ultra::animdrive::Install: we chain to whatever it left in the slots)
//   block64=1        ; ActuatorBlock_Step 0x7DE3A0: each SEGMENT of consecutive actuator steps of a phase-B walk -> ONE
//                    ; worker round trip (see below); every other node of the list runs where and when the exe runs it
//   min_batch=1      ; a segment with fewer actuator steps than this is stepped at once on the old path (no round trip)
//   check_every=64   ; walk 1, N+1, 2N+1 ... that has actuator steps: the old path runs them, the worker gets the same
//                    ; snapshots, its answer is compared with what the game wrote (diff -> fallback); 0 = never
//   fallback=1       ; a difference -> block64 off for the rest of the process (old path)
//   budget_us=500    ; wait for the worker; later -> the DLL computes the segment with the same port (same bits)
//   spin_us=200      ; worker spin before it sleeps on its event
//   shape_log=8      ; log the node shape of the first N walks that have actuator steps (vtables, stepped / dying)
//   pose64=0         ; SHADOW: sampled SamplePose 0xB77220 calls (inputs + the result the game used) go to a second
//                    ; worker once per frame, answers are compared on later frames; the game never waits or uses them
//   pose_every=16    ; sample 1 call in N
//   worker=          ; default bsp_logic64.exe next to the exe
//   report_s=60      ; capped by [ultra] report_s (settings.cpp); one more summary at exit (AddFlush)
//
// The list (evidence: disassembly of bsp_vanilla.exe MD5 06154A80..., 09/12, as1_fix):
//   * The only caller of 0x7DE3A0 is [vtable 0xD0862C + 0Ch] (= slot 0xD08638) from BSP_FixedList_Step 0x8759B0
//     (phase-B job run 0x875B90, job slot 0xD0DEC4): for node esi = [list+1Ch], next = [esi+0Ch] read BEFORE the step:
//       if [esi+11h]: call [[esi]+0Ch](dt)       ; 0x8759C4..0x8759DF
//       if [esi+10h]: unlink, destroy ([esi]+0)  ; 0x8759E1..0x875A5A
//   * The list is the owner's fixed list (owner+310h, 0x7E1E4A), nodes inserted by 0x876020 sorted by [node+18h]. The
//     BIT64_AS1 run (laptop, 09/12 13:16) showed that the lists are NOT actuator-only: 5.53M walks, 4.03M with a stepped
//     node of another class, 1.50M with no step at all, 0 actuator-only. Node classes put on such lists (0x876020 callers,
//     all priority 2): CommandControllerBase 0xCFDA40 (step 0x71F290), SquadOrdnanceTrigger 0xD005C0 (0x7504F0),
//     PlaneNeighbours 0xD06B88 (0x7E2010), PlaneActuatorBlock 0xD0862C (0x7DE3A0), SquadronLaunchTask 0xD08AE4 (0x7F1F00),
//     ShipSectionFailure 0xD094A4 (0x81B630), base 0xCFD99C. A foreign step may read or write actuator blocks (the plane
//     controller drives the actuator targets: set_target writes +1 / +8 / +11h, 0x7C6820), may destroy nodes, may link
//     new ones.
//   * 0x7DE3A0 reads only its own block [0, 80h) and the clock [0xF876A4], writes only +11h and channel +4/+8/+18h
//     (anim_drive.cpp block_step). The walk itself reads only +10h / +11h / links, never what a step writes.
//   * SEGMENT: from an actuator step the walk is about to make, the run of following nodes up to (not including) the first
//     BARRIER: a stepped node of another class, a node with +10h (it is destroyed right there: its destructor is foreign
//     code), the end of the list. Nodes with +11h = 0 and +10h = 0 are transparent (the walk only reads them). Between
//     the first and the last actuator step of a segment the exe runs NO code but the walk and those steps, so the steps
//     of one segment can be deferred and done together: each sees the input it would have seen (snapshot taken at the
//     moment the exe calls it, clock included), and the segment is written back INSIDE the call of its last step, before
//     the walk goes on to the barrier. Every foreign step, every destructor and the code after the walk see exactly the
//     memory of the exe's in-order walk. The segment is computed when its first step arrives (the list as it is then,
//     after any foreign code before it); each later step of the segment must be the expected node, else the pending
//     steps are written at once and that step starts a new segment (counted "segment broken", never seen offline).
//   * A dying actuator block (+10h) is stepped at once on the old path (its destructor follows).
//   * Write-back: only the writable fields (lg::AnimBlockWritable), field by field, only where the answer differs from
//     the snapshot. Links and other bytes are never written.
// Registers (BSPSH contract): the call site 0x8759DF reads after the call only EBX/ESI/EDI/EBP (callee-saved: kept by a
// C++ __fastcall), not EAX/ECX/EDX/XMM/x87; x87 stack empty at the call (fld/fstp dt); job slot callers are generic
// compiled code (ABI). SamplePose's caller 0xB773F5 reads nothing after the call (replace_phys callsite_regs.txt). Our
// functions use no x87 (SSE2 build) and keep no state between calls except thread_local pointers (no TLS constructor:
// the per-thread state is allocated on first use) and Interlocked counters.
#define _CRT_SECURE_NO_WARNINGS
#include "ultra.h"
#include "safe_probe.h"   // ultra::t_safeProbe
#include "lg_client.h"
#include "lg_anim64.h"
#include <windows.h>
#include <intrin.h>
#include <cstdio>
#include <cstring>
#include <deque>
#include <vector>

namespace ultra::anim64 {
namespace {
using u32 = uint32_t;
constexpr u32 kJobSlotB = 0xD0DEC4;    // phase-B job run (0x875B90: 8759B0(el, [0xD0DE84]))
constexpr u32 kBlockSlot = 0xD08638;   // vtable 0xD0862C + 0Ch -> 0x7DE3A0
constexpr u32 kBlockVt = 0xD0862C;
constexpr u32 kPoseFn = 0xB77220;
const uint8_t kOrigPose[6] = {0x56, 0x8B, 0x71, 0x10, 0x8B, 0x0E};   // push esi / mov esi,[ecx+10h] / mov ecx,[esi]

using JobFn = void(__thiscall*)(void* job, void* el);
using BlockFn = void(__thiscall*)(u32 blk, float dt);
using PoseFn = void(__thiscall*)(u32 grp, u32 pos, u32 rot, u32 scl, float t);
JobFn g_prevJob;
BlockFn g_prevBlock;
PoseFn g_prevPose;

// config
bool g_block = true, g_pose = false, g_fallback = true;
long g_checkEvery = 64, g_poseEvery = 16;
int g_minBatch = 1;
double g_budget = 500;
double g_joinUs = 500;                  // [anim64] join_us (group commit)
volatile LONG g_off, g_poseOff;
volatile LONG g_shapeLeft = 8;          // [anim64] shape_log
#ifdef ANIM64_TEST_HOOKS
bool g_testNoBarrier;                   // offline negative control: one segment for the whole walk (the old, wrong rule)
#endif

// counters (Interlocked; logged by Summary)
volatile LONG64 c_walks, c_batched, c_checkWalks, c_mixed, c_noAct, c_empty, c_fault, c_otherPc, c_items, c_remote, c_local, c_dying,
    c_busy, c_noAns, c_checkCmp, c_checkDiff, c_checkNoAns, c_applied, c_segs, c_segSmall, c_smallSteps, c_segBroken, c_tail, c_late, c_flush,
    c_trips, c_tripItems, c_tripSegs, c_tripMax, c_joined, c_qTimeout, c_qFull, c_tripFail;
volatile LONG64 p_cnt, p_calls, p_sampled, p_skipped, p_unsafe, p_posted, p_notPosted, p_answered, p_same, p_nanSame, p_incomplete, p_diff, p_lost;

inline int Pc() {
    unsigned short cw;
    __asm fnstcw cw
    return (cw >> 8) & 3;
}
inline void Inc(volatile LONG64& v, LONG64 d = 1) { InterlockedExchangeAdd64(&v, d); }
template <class T> inline T Rd(u32 a) { T v; std::memcpy(&v, reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), sizeof v); return v; }

// SEH-guarded copy (no C++ objects in this frame)
bool SafeCopy(void* dst, u32 src, u32 n) {
    __try {
        std::memcpy(dst, reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), n);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// ================================================================================================ block batch
lg::Client g_cl;            // block channel: synchronous, one tick per segment
bool g_clOk;
uint32_t g_tick;
SRWLOCK g_clLock = SRWLOCK_INIT;

// foreign classes seen stepped in lists that also step actuator blocks (sampled; for the report and the next tuning)
constexpr int kVtSlots = 16;
volatile LONG g_vt[kVtSlots];
volatile LONG64 g_vtN[kVtSlots];
void NoteVt(u32 vt) {
    for (int i = 0; i < kVtSlots; ++i) {
        const LONG cur = g_vt[i];
        if (cur == LONG(vt) || (cur == 0 && (InterlockedCompareExchange(&g_vt[i], LONG(vt), 0) == 0 || g_vt[i] == LONG(vt)))) {
            InterlockedIncrement64(&g_vtN[i]);
            return;
        }
    }
}

constexpr u32 kMaxSeg = 4096;           // a longer run is cut: ending a segment early is always exact
struct Walk {
    u32 pc = 0;
    bool check = false;                       // check walk: the old path steps, we keep its result to compare
    std::vector<lg::AnimBlockIn> in;          // snapshots of the pending segment (check walk: of the whole walk)
    std::vector<lg::AnimBlockOut> live;       // check walk: block after the old path's step
    std::vector<lg::AnimBlockOut> res;        // answers
    u32 seg[kMaxSeg];                         // the open segment: actuator steps the walk will make, in order
    u32 segN = 0, segPos = 0;
    bool segLocal = false;                    // segment below min_batch: its steps go to the old path at once
};
thread_local Walk* t_walk;                    // the walk in progress on this thread (null: no batching)
thread_local Walk* t_store[2];               // reused per depth (allocated on first use: no TLS constructor)
thread_local int t_depth;

struct Pre { int act, foreign; };
// what the exe walk 0x8759B0 will step in list `el` (as the list is now): actuator steps / steps of other classes.
// act < 0: unreadable or longer than 65536 nodes.
Pre PreScanRaw(u32 el, bool note) {
    __try {
        u32 node = Rd<u32>(el + 0x1C);
        int n = 0, act = 0, foreign = 0;
        while (node && n < 65536) {
            if (Rd<uint8_t>(node + 0x11)) {
                const u32 vt = Rd<u32>(node);
                if (vt == kBlockVt) ++act;
                else { ++foreign; if (note) NoteVt(vt); }
            }
            node = Rd<u32>(node + 0xC);
            ++n;
        }
        return node ? Pre{-1, 0} : Pre{act, foreign};
    } __except (EXCEPTION_EXECUTE_HANDLER) { return Pre{-1, 0}; }
}
// 11/12: the walk faults by design on a list torn down under it (quit); mark it a safe probe so the first-chance
// crash logger does not report these handled AVs as CRASH lines (HEAPNH_S_MAIN run 3).
Pre PreScan(u32 el, bool note) { ++ultra::t_safeProbe; const Pre r = PreScanRaw(el, note); --ultra::t_safeProbe; return r; }

// one line: the node shape of a list (first 24 nodes): vtable, s = stepped, d = dying
void LogShape(u32 el, const Pre& p) {
    char buf[600];
    int at = std::snprintf(buf, sizeof buf, "anim64 shape: list %08X, %d actuator / %d other steps:", el, p.act, p.foreign);
    __try {
        u32 node = Rd<u32>(el + 0x1C);
        for (int i = 0; node && i < 24 && at > 0 && at < int(sizeof buf) - 24; ++i) {
            const u32 vt = Rd<u32>(node);
            at += std::snprintf(buf + at, sizeof buf - at, " %s%s%s", vt == kBlockVt ? "A" : "", Rd<uint8_t>(node + 0x11) ? "s" : "-",
                                Rd<uint8_t>(node + 0x10) ? "d" : "");
            if (vt != kBlockVt && at > 0 && at < int(sizeof buf) - 12) at += std::snprintf(buf + at, sizeof buf - at, ":%06X", vt);
            node = Rd<u32>(node + 0xC);
        }
        if (node && at > 0 && at < int(sizeof buf) - 6) std::snprintf(buf + at, sizeof buf - at, " ...");
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    Log("%s", buf);
}

// the segment that starts at the stepped actuator `blk`: actuator steps up to the first barrier (stepped foreign node,
// dying node, end of list), at most kMaxSeg. 0 = unreadable (blk itself is then stepped on the old path).
u32 ScanSeg(u32 blk, u32* out) {
    __try {
        u32 n = 0;
        for (u32 node = blk; node && n < kMaxSeg; node = Rd<u32>(node + 0xC)) {
            if (Rd<uint8_t>(node + 0x10)) break;                       // destroyed when the walk reaches it: barrier
            if (!Rd<uint8_t>(node + 0x11)) continue;                   // not stepped: the walk only reads it
            if (Rd<u32>(node) != kBlockVt) break;                      // a step of another class: barrier
            out[n++] = node;
        }
        return n;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

// ------------------------------------------------------------------------------------------------ group commit
// A request = one segment (or one check walk) of one thread: its snapshots and the buffer for its answers. It lives on
// the owner's stack; the owner does not return before state == kDone or before it removed it from the queue itself
// (a leader only touches requests it took out of the queue under g_qLock).
enum : LONG { kQueued = 0, kTaken = 1, kDone = 2 };
struct Req {
    const lg::AnimBlockIn* in;
    lg::AnimBlockOut* out;
    uint32_t n;
    volatile LONG state;
    bool ok;
};
constexpr int kQueueMax = 64;                  // requests waiting (more threads than this: the extra ones compute locally)
constexpr uint32_t kTripItems = 384;           // items per tick: 384 x 148 B = 57 KB of the 128 KB request ring
SRWLOCK g_qLock = SRWLOCK_INIT;                // g_q / g_qN only (held for a few instructions)
Req* g_q[kQueueMax];
int g_qN;
std::vector<lg::AnimBlockOut> g_tripOut;       // leader only (under g_clLock)

void MaxTo(volatile LONG64& m, LONG64 v) {
    LONG64 cur = m;
    while (v > cur) {
        const LONG64 was = InterlockedCompareExchange64(&m, v, cur);
        if (was == cur) break;
        cur = was;
    }
}

// one tick for the taken requests (caller holds g_clLock); answers -> g_tripOut in posting order. false = none usable.
bool Trip(Req* const* take, int nt, uint32_t items) {
    g_cl.Drain([](const lg::LgRec*) { Inc(c_late); });    // late answers of an earlier timed-out tick: dropped
    const uint32_t tick = ++g_tick;
    bool ok = g_cl.BeginTick(tick, 0.0);
    for (int j = 0; ok && j < nt; ++j)                     // records never straddle two requests (simple bookkeeping)
        for (uint32_t i = 0; ok && i < take[j]->n; i += lg::kAnimMaxPerRec) {
            const uint32_t n = take[j]->n, k = n - i < lg::kAnimMaxPerRec ? n - i : lg::kAnimMaxPerRec;
            ok = g_cl.Post(lg::OP_ANIM_BLOCK_IN, take[j]->in + i, k * uint32_t(sizeof(lg::AnimBlockIn)), k) != nullptr;
        }
    ok = ok && g_cl.EndTick();
    if (ok) { Inc(c_trips); Inc(c_tripItems, items); Inc(c_tripSegs, nt); MaxTo(c_tripMax, items); }
    ok = ok && g_cl.WaitDone(tick, g_budget);
    if (!ok) return false;
    g_tripOut.resize(items);
    uint32_t got = 0;
    bool bad = false;
    g_cl.Drain([&](const lg::LgRec* r) {
        if (r->op != lg::OP_ANIM_BLOCK_OUT || r->tick != tick) return;
        if (got + r->count > items) { bad = true; return; }
        std::memcpy(g_tripOut.data() + got, r + 1, r->count * sizeof(lg::AnimBlockOut));
        got += r->count;
    });
    return !bad && got == items && g_cl.TickOk(tick);
}

// caller holds g_clLock: take every queued request that fits one tick (at least the first), post, hand out the answers.
// true = `self` was in this tick.
bool Lead(const Req* self) {
    Req* take[kQueueMax];
    int nt = 0;
    uint32_t items = 0;
    AcquireSRWLockExclusive(&g_qLock);
    int keep = 0;
    for (int i = 0; i < g_qN; ++i) {
        Req* r = g_q[i];
        if (nt == 0 || items + r->n <= kTripItems) {
            take[nt++] = r;
            items += r->n;
            InterlockedExchange(&r->state, kTaken);
        } else g_q[keep++] = r;                            // next leader (order kept)
    }
    g_qN = keep;
    ReleaseSRWLockExclusive(&g_qLock);
    if (!nt) return false;
    bool mine = false;
    for (int j = 0; j < nt; ++j) mine = mine || take[j] == self;
    const bool ok = Trip(take, nt, items);
    if (!ok) Inc(c_tripFail);
    uint32_t at = 0;
    for (int j = 0; j < nt; ++j) {
        Req* r = take[j];
        bool rok = ok;
        if (rok) {
            std::memcpy(r->out, g_tripOut.data() + at, r->n * sizeof(lg::AnimBlockOut));
            for (uint32_t i = 0; rok && i < r->n; ++i)
                rok = r->out[i].key == r->in[i].key && r->out[i].seq == r->in[i].seq && r->out[i].pc == r->in[i].pc && !r->out[i].flags;
        }
        at += r->n;
        r->ok = rok;
        InterlockedExchange(&r->state, kDone);             // full barrier: out / ok are visible before kDone
    }
    return mine;
}

// spin a little; the waiting thread is a game job thread blocked inside its own step call
inline void Pause32() { for (int i = 0; i < 32; ++i) _mm_pause(); }
LARGE_INTEGER g_qpfB;                              // set on first use (Install also sets it)
inline double UsSince(const LARGE_INTEGER& t0) {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    if (!g_qpfB.QuadPart) QueryPerformanceFrequency(&g_qpfB);
    return double(t.QuadPart - t0.QuadPart) * 1e6 / double(g_qpfB.QuadPart);
}

// the segment -> worker, in the next tick of whichever thread leads; res[i] matches in[i]. false = no usable answer
// (nothing written; the caller computes with the same port).
bool Remote(const std::vector<lg::AnimBlockIn>& in, std::vector<lg::AnimBlockOut>& res) {
    if (!g_clOk) return false;
    const uint32_t n = uint32_t(in.size());
    res.resize(n);
    Req q{in.data(), res.data(), n, kQueued, false};
    AcquireSRWLockExclusive(&g_qLock);
    const bool queued = g_qN < kQueueMax;
    if (queued) g_q[g_qN++] = &q;
    ReleaseSRWLockExclusive(&g_qLock);
    if (!queued) { Inc(c_qFull); return false; }
    LARGE_INTEGER t0;
    QueryPerformanceCounter(&t0);
    bool led = false, waited = false;
    for (unsigned spin = 0;; ++spin) {
        const LONG s = q.state;                            // volatile read (x86: acquire)
        if (s == kDone) break;
        if (s == kQueued && TryAcquireSRWLockExclusive(&g_clLock)) {
            if (Lead(&q)) led = true;                      // our own request was in the tick we posted
            ReleaseSRWLockExclusive(&g_clLock);
            continue;
        }
        if (!waited) { waited = true; Inc(c_busy); }       // the channel was busy: we wait for a leader
        Pause32();
        if ((spin & 7) != 7) continue;
        const double us = UsSince(t0);
        if (s == kQueued && us >= g_joinUs) {              // nobody took it in time: leave the queue, compute locally
            bool removed = false;
            AcquireSRWLockExclusive(&g_qLock);
            for (int i = 0; i < g_qN; ++i)
                if (g_q[i] == &q) {
                    for (int k = i + 1; k < g_qN; ++k) g_q[k - 1] = g_q[k];
                    --g_qN;
                    removed = true;
                    break;
                }
            ReleaseSRWLockExclusive(&g_qLock);
            if (removed) { Inc(c_qTimeout); return false; }
            // taken meanwhile: the leader writes into q / res, so wait for it (its WaitDone is bounded by budget_us)
        }
        if (us >= g_joinUs + 2 * g_budget) SwitchToThread();   // a preempted leader: do not burn the core
    }
    if (!led) Inc(c_joined, n);
    return q.ok;
}

// write the step's fields of `a` that differ from the snapshot `s` into the live block
void Apply(const lg::AnimBlockIn& s, const lg::AnimBlockOut& a) {
    uint8_t* live = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(s.key));
    auto put = [&](u32 off, u32 size) {
        if (std::memcmp(a.blk + off, s.blk + off, size)) std::memcpy(live + off, a.blk + off, size);
    };
    put(0x11, 1);
    for (u32 c : {0x28u, 0x44u, 0x60u}) { put(c + 4, 4); put(c + 8, 1); put(c + 0x18, 4); }
}

// the step fields of two blocks equal?
bool SameStepFields(const uint8_t* x, const uint8_t* y) {
    for (u32 off = 0; off < lg::kAnimBlockBytes; ++off)
        if (lg::AnimBlockWritable(off) && x[off] != y[off]) return false;
    return true;
}

// pending steps -> worker (or the same port in the DLL) -> live blocks. Check walk: compare with the old path's result.
void Flush(Walk& w) {
    const size_t n = w.in.size();
    if (!n) return;
    Inc(c_items, LONG64(n));
    const bool got = Remote(w.in, w.res);
    if (w.check) {   // the game already has the old path's result: compare only
        if (!got) { Inc(c_checkNoAns); w.in.clear(); w.live.clear(); return; }
        Inc(c_checkCmp);
        for (size_t i = 0; i < n; ++i) {
            if (SameStepFields(w.res[i].blk, w.live[i].blk)) continue;
            Inc(c_checkDiff);
            if (g_fallback && InterlockedExchange(&g_off, 1) == 0)
                Log("anim64 block: checked walk, block %08X pc %u: worker answer differs from the game's step, block64 off for the rest of the process",
                    w.in[i].key, w.in[i].pc);
            break;
        }
        w.in.clear(); w.live.clear();
        return;
    }
    Inc(c_flush);
    if (got) Inc(c_remote, LONG64(n));
    else {
        Inc(c_local, LONG64(n));
        if (g_clOk) Inc(c_noAns, LONG64(n));
        w.res.resize(n);
        for (size_t i = 0; i < n; ++i) lg::AnimBlockSolve(w.in[i], w.res[i]);   // same port, same record: same bits
    }
    for (size_t i = 0; i < n; ++i) Apply(w.in[i], w.res[i]);
    Inc(c_applied, LONG64(n));
    w.in.clear();
}

void Snapshot(Walk& w, u32 blk, float dt) {
    lg::AnimBlockIn q;
    q.key = blk;
    q.pc = w.pc;
    q.dt = dt;
    q.clock = Rd<float>(lg::kAnimClockAddr);
    q.seq = uint32_t(w.in.size());
    std::memcpy(q.blk, reinterpret_cast<const void*>(static_cast<uintptr_t>(blk)), lg::kAnimBlockBytes);
    w.in.push_back(q);
}

volatile LONG64 g_walkSeq;

// phase-B job run slot: thiscall(job, el), RET 4
void __fastcall JobB(void* job, void*, void* el) {
    Inc(c_walks);
    if (!g_block || g_off || t_depth >= 2) { g_prevJob(job, el); return; }
    const int pc = Pc();
    if (pc != 0 && pc != 2) { Inc(c_otherPc); g_prevJob(job, el); return; }
    const u32 e = u32(reinterpret_cast<uintptr_t>(el));
    const LONG64 wn = c_walks;
    const Pre p = PreScan(e, (wn & 255) == 0 || wn < 4096);
    if (p.act < 0) { Inc(c_fault); g_prevJob(job, el); return; }
    if (p.act == 0) { Inc(p.foreign ? c_noAct : c_empty); g_prevJob(job, el); return; }   // nothing to batch (as the list is now)
    if (p.foreign) Inc(c_mixed);
    if (g_shapeLeft > 0 && InterlockedDecrement(&g_shapeLeft) >= 0) LogShape(e, p);
    Walk*& slot = t_store[t_depth];
    if (!slot) slot = new Walk();
    Walk& w = *slot;
    w.pc = u32(pc);
    w.in.clear(); w.live.clear();
    w.segN = w.segPos = 0; w.segLocal = false;
    const LONG64 seq = InterlockedIncrement64(&g_walkSeq);
    w.check = g_checkEvery > 0 && (seq % g_checkEvery) == (1 % g_checkEvery);
    Inc(w.check ? c_checkWalks : c_batched);
    Walk* saved = t_walk;
    ++t_depth;
    t_walk = &w;
    g_prevJob(job, el);
    t_walk = saved;
    --t_depth;
    if (!w.check && !w.in.empty()) Inc(c_tail);   // a segment the walk left before its last step (never offline)
    Flush(w);
}

// vtable slot 0xD08638: thiscall(block, float dt), RET 4
void __fastcall BlockHook(u32 blk, void*, float dt) {
    Walk* wp = t_walk;
    if (!wp || Rd<u32>(blk) != kBlockVt) { g_prevBlock(blk, dt); return; }
    Walk& w = *wp;
    if (w.check) {   // the old path steps now (exe / animdrive with its own checks); keep what it wrote, compare at the end
        Snapshot(w, blk, dt);
        g_prevBlock(blk, dt);
        lg::AnimBlockOut o{};
        o.key = blk; o.pc = w.pc; o.seq = w.in.back().seq;
        std::memcpy(o.blk, reinterpret_cast<const void*>(static_cast<uintptr_t>(blk)), lg::kAnimBlockBytes);
        w.live.push_back(o);
        return;
    }
    if (w.segPos < w.segN) {                       // inside the open segment
        if (w.seg[w.segPos] == blk) {
            ++w.segPos;
            if (w.segLocal) { g_prevBlock(blk, dt); return; }
            Snapshot(w, blk, dt);
            if (w.segPos == w.segN) Flush(w);      // last step before the barrier: written back before the walk goes on
            return;
        }
        Inc(c_segBroken);                          // not the node the segment expected: write what is pending, start anew
        Flush(w);
        w.segN = w.segPos = 0;
    }
    if (Rd<uint8_t>(blk + 0x10)) { Inc(c_dying); g_prevBlock(blk, dt); return; }   // destroyed right after: step now
#ifdef ANIM64_TEST_HOOKS
    if (g_testNoBarrier) {                         // negative control: defer every step to the end of the walk
        Snapshot(w, blk, dt);
        return;
    }
#endif
    w.segN = ScanSeg(blk, w.seg);
    w.segPos = 0;
    if (w.segN == 0 || w.seg[0] != blk) { w.segN = 0; g_prevBlock(blk, dt); return; }
    Inc(c_segs);
    w.segLocal = int(w.segN) < g_minBatch;
    if (w.segLocal) { Inc(c_segSmall); Inc(c_smallSteps, LONG64(w.segN)); }
    ++w.segPos;
    if (w.segLocal) { g_prevBlock(blk, dt); return; }
    Snapshot(w, blk, dt);
    if (w.segPos == w.segN) Flush(w);
}

// ================================================================================================ pose shadow
lg::Client g_clP;          // second worker: async, never waited for
bool g_clPOk;
uint32_t g_tickP;
SRWLOCK g_pLock = SRWLOCK_INIT;      // g_pBuf / g_pExp
SRWLOCK g_postLock = SRWLOCK_INIT;   // one poster
struct PoseExp { uint32_t seq; float after[9]; uint32_t at; };   // at = offset of the item in the posted bytes
std::vector<uint8_t> g_pBuf;          // items of the current frame
std::vector<PoseExp> g_pExp;
struct Posted { uint32_t tick = 0; size_t next = 0; std::vector<uint8_t> bytes; std::vector<PoseExp> exp; };   // next = first unanswered
std::deque<Posted> g_posted;          // under g_postLock
LARGE_INTEGER g_qpf, g_lastPost;
volatile LONG g_pSeq;
constexpr uint32_t kPoseBufMax = 192 * 1024;
constexpr double kFrameUs = 16666.0;

bool SameF(const float* a, const float* b, bool& nanOnly) {
    nanOnly = false;
    bool same = true;
    for (int i = 0; i < 9; ++i) {
        if (std::memcmp(a + i, b + i, 4) == 0) continue;
        if (a[i] != a[i] && b[i] != b[i]) { nanOnly = true; continue; }   // x87 exe vs SSE port NaN payload
        same = false;
    }
    return same;
}

// serialize one call (inputs as the call will see them) into out; false = unreadable / too big
bool BuildPose(std::vector<uint8_t>& out, u32 grp, u32 pos, u32 rot, u32 scl, float t, u32 pc, u32 seq, const float* before) {
    lg::AnimPoseHdr h{};
    h.key = grp; h.pc = pc; h.t = t; h.seq = seq;
    h.out[0] = pos; h.out[1] = rot; h.out[2] = scl;
    std::memcpy(h.before, before, sizeof h.before);
    if (!SafeCopy(&h.arr, grp + 0x10, 4) || !SafeCopy(h.trk, h.arr, 36)) return false;
    const size_t base = out.size();
    out.resize(base + sizeof h);
    for (int i = 0; i < 9; ++i) {
        const u32 trk = h.trk[i];
        if (!trk) continue;
        bool dup = false;
        for (int j = 0; j < i; ++j) dup = dup || h.trk[j] == trk;
        if (dup) continue;
        lg::AnimTrackRec r{};
        r.trk = trk;
        uint32_t f[4];
        if (!SafeCopy(f, trk + 0x14, 16)) { out.resize(base); return false; }
        r.pre = int32_t(f[0]); r.post = int32_t(f[1]); r.keys = f[2]; r.n = int32_t(f[3]);
        if (r.n < 0 || uint32_t(r.n) > lg::kAnimMaxKeys) { out.resize(base); return false; }
        const uint32_t body = uint32_t(r.n) * 0x28u;
        // guards: what the exe would read just outside the array (wrap / search edge cases), when readable
        uint32_t lo = r.keys - lg::kAnimGuard, bytes = body + 2 * lg::kAnimGuard;
        const size_t at = out.size() + sizeof r;
        out.resize(at + lg::AnimPad8(bytes));
        if (!SafeCopy(out.data() + at, lo, bytes)) {
            lo = r.keys; bytes = body;
            out.resize(at + lg::AnimPad8(bytes));
            if (bytes && !SafeCopy(out.data() + at, lo, bytes)) { out.resize(base); return false; }
        }
        r.lo = lo; r.keyBytes = bytes;
        std::memcpy(out.data() + at - sizeof r, &r, sizeof r);
        ++h.ntrack;
    }
    h.bytes = uint32_t(out.size() - base);
    std::memcpy(out.data() + base, &h, sizeof h);
    return true;
}

// answers of earlier frames (under g_postLock)
void DrainPose() {
    g_clP.Drain([](const lg::LgRec* r) {
        if (r->op != lg::OP_ANIM_POSE_OUT) return;
        while (!g_posted.empty() && g_posted.front().tick < r->tick) {
            Inc(p_lost, LONG64(g_posted.front().exp.size() - g_posted.front().next));
            g_posted.pop_front();
        }
        if (g_posted.empty() || g_posted.front().tick != r->tick) return;
        Posted& P = g_posted.front();   // a tick may come back in several records (one per posted record), in order
        const lg::AnimPoseOut* a = reinterpret_cast<const lg::AnimPoseOut*>(r + 1);
        for (uint32_t i = 0; i < r->count && P.next < P.exp.size(); ++i) {
            lg::AnimPoseOut w;
            std::memcpy(&w, a + i, sizeof w);
            const PoseExp& e = P.exp[P.next++];
            Inc(p_answered);
            bool nan = false;
            if (w.seq == e.seq && !w.flags && SameF(w.v, e.after, nan)) { Inc(nan ? p_nanSame : p_same); continue; }
            // not the game's result: the same function on the same bytes in the DLL (x86) tells which side it is
            lg::AnimPoseOut x;
            const bool ok = lg::AnimPoseSolve(P.bytes.data() + e.at, uint32_t(P.bytes.size() - e.at), x);
            if (ok && w.seq == e.seq && std::memcmp(x.v, w.v, sizeof x.v) == 0) { Inc(p_incomplete); continue; }   // read outside the copy
            Inc(p_diff);
            if (InterlockedExchange(&g_poseOff, 1) == 0)
                Log("anim64 pose: group %08X pc %u t %g: x64 worker and x86 DLL give different bits on the same record (32/64 DIFF), pose64 off",
                    w.key, w.pc, double(reinterpret_cast<const lg::AnimPoseHdr*>(P.bytes.data() + e.at)->t));
        }
        if (P.next >= P.exp.size()) g_posted.pop_front();
    });
}

void PostPose(bool force) {
    if (!g_clPOk || !TryAcquireSRWLockExclusive(&g_postLock)) return;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    const double us = double(now.QuadPart - g_lastPost.QuadPart) * 1e6 / double(g_qpf.QuadPart);
    Posted P;
    AcquireSRWLockExclusive(&g_pLock);
    if ((force || us >= kFrameUs || g_pBuf.size() >= kPoseBufMax) && !g_pExp.empty()) {
        P.bytes.swap(g_pBuf);
        P.exp.swap(g_pExp);
    }
    ReleaseSRWLockExclusive(&g_pLock);
    if (!P.exp.empty()) {
        g_lastPost = now;
        DrainPose();
        const uint32_t tick = ++g_tickP;
        // records of <= 64 KB: split at item boundaries
        bool ok = g_clP.BeginTick(tick, 0.0);
        size_t i = 0;
        while (ok && i < P.exp.size()) {
            size_t j = i;
            const size_t start = P.exp[i].at;
            size_t end = start;
            while (j < P.exp.size()) {
                const size_t next = j + 1 < P.exp.size() ? P.exp[j + 1].at : P.bytes.size();
                if (j > i && next - start > 60000) break;
                end = next;
                ++j;
            }
            ok = g_clP.Post(lg::OP_ANIM_POSE_IN, P.bytes.data() + start, uint32_t(end - start), uint32_t(j - i)) != nullptr;
            i = j;
        }
        ok = ok && g_clP.EndTick();
        if (ok) { P.tick = tick; Inc(p_posted, LONG64(P.exp.size())); g_posted.push_back(std::move(P)); }
        else Inc(p_notPosted, LONG64(P.exp.size()));
        while (g_posted.size() > 64) { Inc(p_lost, LONG64(g_posted.front().exp.size() - g_posted.front().next)); g_posted.pop_front(); }
    }
    ReleaseSRWLockExclusive(&g_postLock);
}

// 0xB77220 thiscall(group, pos*, rot*, scale*, float t), RET 10h
void __fastcall PoseHook(u32 grp, void*, u32 pos, u32 rot, u32 scl, float t) {
    Inc(p_calls);
    if (!g_pose || g_poseOff || g_poseEvery <= 0 || (InterlockedIncrement64(&p_cnt) % g_poseEvery) != 0) {
        g_prevPose(grp, pos, rot, scl, t);
        return;
    }
    Inc(p_sampled);
    const int pc = Pc();
    float before[9];
    thread_local std::vector<uint8_t> item;
    item.clear();
    const uint32_t seq = uint32_t(InterlockedIncrement(&g_pSeq));
    const bool rec = (pc == 0 || pc == 2) && SafeCopy(before, pos, 12) && SafeCopy(before + 3, rot, 12) && SafeCopy(before + 6, scl, 12) &&
                     BuildPose(item, grp, pos, rot, scl, t, u32(pc), seq, before);
    g_prevPose(grp, pos, rot, scl, t);
    if (!rec) { Inc(p_skipped); return; }
    if (!lg::AnimPoseSafe(item.data(), uint32_t(item.size()))) { Inc(p_unsafe); return; }   // the port could loop on the copy
    PoseExp e;
    e.seq = seq;
    if (!SafeCopy(e.after, pos, 12) || !SafeCopy(e.after + 3, rot, 12) || !SafeCopy(e.after + 6, scl, 12)) { Inc(p_skipped); return; }
    AcquireSRWLockExclusive(&g_pLock);
    e.at = uint32_t(g_pBuf.size());
    g_pBuf.insert(g_pBuf.end(), item.begin(), item.end());
    g_pExp.push_back(e);
    ReleaseSRWLockExclusive(&g_pLock);
    PostPose(false);
}

// ================================================================================================ install / report
void Summary(const char* why) {
    Log("anim64 block %s: walks %lld: with actuator steps %lld (batched %lld, check %lld; of them with other steps %lld), only other steps %lld, "
        "no step %lld, unreadable %lld, other cw %lld; segments %lld (below min_batch %lld = %lld steps; broken %lld, left at walk end %lld), "
        "round trips %lld (avg %.2f steps); steps %lld: worker %lld, DLL %lld (no answer %lld, busy %lld), dying %lld; checks compared %lld differ %lld no answer %lld%s",
        why, c_walks, c_batched + c_checkWalks, c_batched, c_checkWalks, c_mixed, c_noAct, c_empty, c_fault, c_otherPc, c_segs, c_segSmall, c_smallSteps,
        c_segBroken, c_tail, c_trips, c_trips ? double(c_tripItems) / double(c_trips) : 0.0, c_items, c_remote, c_local, c_noAns, c_busy, c_dying, c_checkCmp, c_checkDiff, c_checkNoAns, g_off ? ", BLOCK64 OFF" : "");
    // group commit (anim64_threads): busy above = segments that found the channel taken and WAITED (no longer a fallback)
    Log("anim64 block %s: group commit: segments sent %lld, round trips %lld: avg %.2f steps / %.2f segments, max %lld steps, failed trips %lld; "
        "steps answered in another thread's trip %lld; DLL fallback: queue timeout %lld segments (join_us %.0f), queue full %lld; fallback %.2f%%",
        why, c_flush + c_checkCmp + c_checkNoAns, c_trips, c_trips ? double(c_tripItems) / double(c_trips) : 0.0,
        c_trips ? double(c_tripSegs) / double(c_trips) : 0.0, c_tripMax, c_tripFail, c_joined, c_qTimeout, g_joinUs, c_qFull,
        c_remote + c_local ? 100.0 * double(c_local) / double(c_remote + c_local) : 0.0);
    Log("anim64 block %s: channel posted %u timeouts %u unhealthy %u ring-full %u launches %u bad ticks %u late answers %lld, wait avg %.1f max %.1f us, "
        "worker pid %u",
        why, g_cl.posted, g_cl.timeouts, g_cl.unhealthy, g_cl.ringFull, g_cl.launches, g_cl.badTicks, c_late, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0,
        g_cl.maxWaitUs, g_cl.WorkerPid());
    char vts[400];
    int at = 0;
    vts[0] = 0;
    for (int i = 0; i < kVtSlots && at >= 0 && at < int(sizeof vts) - 32; ++i)
        if (g_vt[i]) at += std::snprintf(vts + at, sizeof vts - at, " %06X x%lld", unsigned(g_vt[i]), g_vtN[i]);
    if (vts[0]) Log("anim64 block %s: other classes stepped in the walked lists (sampled):%s", why, vts);
    if (g_pose)
        Log("anim64 pose %s: calls %lld, sampled %lld (skipped %lld, unsafe for the copy %lld), posted %lld (not posted %lld), answered %lld: same %lld (+NaN payload "
            "%lld), incomplete copy %lld, 32/64 DIFF %lld, lost %lld%s; worker pid %u",
            why, p_calls, p_sampled, p_skipped, p_unsafe, p_posted, p_notPosted, p_answered, p_same, p_nanSame,
            p_incomplete, p_diff, p_lost, g_poseOff ? ", POSE64 OFF" : "", g_clP.WorkerPid());
}
int g_reportS = 60;
DWORD WINAPI ReportThread(void*) {
    for (;;) { Sleep(DWORD(g_reportS) * 1000u); Summary("report"); }
}
void ExitFlush() {
    Summary("exit");
}

bool SwapSlot(const char* what, u32 slot, const void* to, u32* prev) {
    u32* p = reinterpret_cast<u32*>(static_cast<uintptr_t>(slot));
    DWORD old;
    if (!VirtualProtect(p, 4, PAGE_READWRITE, &old)) { Log("anim64: %s: VirtualProtect failed", what); return false; }
    *prev = *p;
    *p = u32(reinterpret_cast<uintptr_t>(to));
    VirtualProtect(p, 4, old, &old);
    Log("anim64: %s: slot %08X %08X -> %08X (chained)", what, slot, *prev, *p);
    return true;
}
// pose entry: a "jmp rel32" (animdrive installed) is re-pointed, the original bytes get a trampoline
bool HookPose() {
    uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(kPoseFn));
    if (p[0] == 0xE9) {
        int32_t rel;
        std::memcpy(&rel, p + 1, 4);
        g_prevPose = reinterpret_cast<PoseFn>(static_cast<uintptr_t>(kPoseFn + 5 + u32(rel)));
        const int32_t nrel = int32_t(reinterpret_cast<uintptr_t>(&PoseHook) - (kPoseFn + 5));
        DWORD old;
        if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
        std::memcpy(p + 1, &nrel, 4);
        VirtualProtect(p, 5, old, &old);
        FlushInstructionCache(GetCurrentProcess(), p, 5);
        Log("anim64: pose 0xB77220 jmp re-pointed (was -> %08X, chained)", unsigned(reinterpret_cast<uintptr_t>(g_prevPose)));
        return true;
    }
    uint8_t* tr = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!tr) return false;
    std::memcpy(tr, kOrigPose, 6);
    tr[6] = 0xE9;
    const int32_t back = int32_t((kPoseFn + 6) - (reinterpret_cast<uintptr_t>(tr) + 11));
    std::memcpy(tr + 7, &back, 4);
    g_prevPose = reinterpret_cast<PoseFn>(tr);
    return HookJmp("anim64 pose", kPoseFn, kOrigPose, 6, reinterpret_cast<const void*>(&PoseHook));
}
bool StartClient(lg::Client& cl, uint32_t req, uint32_t resp, const char* worker, int spin, bool below) {
    cl.module = "anim";   // S5: BSP.exe may serve this ring
    bool ok = cl.Create(req, resp, worker, unsigned(spin < 0 ? 0 : spin), below);
    if (!ok && cl.h) ok = true;   // mapping there, worker late: Recover() retries, DLL port until then
    return ok;
}
}  // namespace

// COMP line (MOD\native\COMP_LINE.md, 09/12): counters only. block64: steps run by the worker, fallback = steps the DLL ran
// (no answer / busy; dying nodes and mixed lists are exe order, not counted), bad = checked walk differs + pose 32/64 DIFF.
// pose64 alone: shadow, calls = answered samples.
void Comp(CompStats& s) {
    s.bad = c_checkDiff + p_diff;
    if (g_block) { s.calls = c_remote; s.fallback = c_local; s.mode = g_off ? "off" : "remote64"; }
    else { s.calls = p_answered; s.mode = g_poseOff ? "off" : "shadow"; }
}

void Install() {
    g_block = IniInt("anim64", "block64", 1) != 0;
    g_pose = IniInt("anim64", "pose64", 0) != 0;
    g_minBatch = IniInt("anim64", "min_batch", 1);
    g_checkEvery = IniInt("anim64", "check_every", 64);
    g_fallback = IniInt("anim64", "fallback", 1) != 0;
    g_poseEvery = IniInt("anim64", "pose_every", 16);
    g_budget = double(IniInt("anim64", "budget_us", 500));
    g_joinUs = double(IniInt("anim64", "join_us", 500));
    if (g_joinUs < 0) g_joinUs = 0;
    g_reportS = IniInt("anim64", "report_s", 60);
    if (g_reportS <= 0) g_reportS = 60;
    g_shapeLeft = IniInt("anim64", "shape_log", 8);
    const int spin = IniInt("anim64", "spin_us", 200);
    char worker[MAX_PATH] = {};
    IniString("anim64", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = std::strrchr(worker, '\\')) std::strcpy(s + 1, "bsp_logic64.exe");
    }
    QueryPerformanceFrequency(&g_qpf);
    QueryPerformanceCounter(&g_lastPost);
    bool any = false;
    if (g_block) {
        g_clOk = StartClient(g_cl, 1u << 17, 1u << 17, worker, spin, false);
        u32 prevB = 0, prevJ = 0;
        if (SwapSlot("block 0x7DE3A0", kBlockSlot, reinterpret_cast<const void*>(&BlockHook), &prevB)) {
            g_prevBlock = reinterpret_cast<BlockFn>(static_cast<uintptr_t>(prevB));
            if (SwapSlot("phase-B job 0x875B90", kJobSlotB, reinterpret_cast<const void*>(&JobB), &prevJ)) {
                g_prevJob = reinterpret_cast<JobFn>(static_cast<uintptr_t>(prevJ));
                any = true;
            } else {   // the block slot alone would never batch: put it back
                u32 x;
                SwapSlot("block 0x7DE3A0 (undo)", kBlockSlot, reinterpret_cast<const void*>(static_cast<uintptr_t>(prevB)), &x);
                g_block = false;
            }
        } else g_block = false;
        Log("anim64: block64 %s (mixed lists: segments of actuator steps between foreign steps, as1_fix; group commit join %.0f us, anim64_threads), worker %s %s (rings 2 x 128 KB, spin %d us, "
            "budget %.0f us), ops 0x2C0/0x2C1, min_batch %d, check every %ld walks, fallback %d, report every %d s",
            g_block ? "ON" : "OFF", g_joinUs, worker, g_clOk ? "started" : "NOT started (DLL port only)", spin, g_budget, g_minBatch, g_checkEvery, int(g_fallback),
            g_reportS);
    }
    if (g_pose) {
        g_clPOk = StartClient(g_clP, 1u << 20, 1u << 18, worker, 0, true);
        if (!HookPose()) g_pose = false;
        Log("anim64: pose64 shadow %s (1 call in %ld, posted once per frame, worker %s), ops 0x2C2/0x2C3", g_pose ? "ON" : "OFF", g_poseEvery,
            g_clPOk ? "started" : "NOT started");
        any = any || g_pose;
    }
    if (!any) return;
    CompRegister("anim64", g_block ? "remote64" : "shadow", &Comp);
    AddFlush(&ExitFlush);
    CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
}
}  // namespace ultra::anim64
