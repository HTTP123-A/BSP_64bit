// fast_lists.h (claude3 modern_algos_1312, 13/12/2026; CHUA THU in game). x86 only (pointers are 32 bit like the exe).
// The biggest list walks of the main thread. The exe's lists are singly linked and every node sits somewhere else in
// memory, so each step waits for memory: 0x875BB0 walks ~13000 nodes per frame, the world lists ~5 x all entities.
// What is different here: (1) the walk keeps the ORDER it saw last time in a plain array (Trail) and asks the CPU for the
// next nodes ahead of time, so several memory reads run at the same time; (2) the job list is filled directly instead of
// three calls through the exe per node. Every value that decides something is still read from the exe's own structure at
// the same moment as before: a stale Trail costs a useless prefetch, never a wrong result (a prefetch cannot fault).
// So no writer of these lists has to be hooked.
#pragma once
#include <cstdint>
#include <xmmintrin.h>

namespace fast_lists {
using u32 = uint32_t;
using u8 = uint8_t;

extern volatile long tick_on;    // [fast_lists] tick  : 0 off, 1 on, 2 on + count what a plain walk would take and compare
extern volatile long world_on;   // [fast_lists] world : 0 off, 1 on, 2 on + compare the node count with a plain walk
extern volatile long bad;        // mode 2: differences (must stay 0)

inline void Pf(u32 a) { _mm_prefetch(reinterpret_cast<const char*>(static_cast<uintptr_t>(a)), _MM_HINT_T0); }
template <class T> inline T Rd(u32 a) { return *reinterpret_cast<const volatile T*>(static_cast<uintptr_t>(a)); }
template <class T> inline void Wr(u32 a, T v) { *reinterpret_cast<volatile T*>(static_cast<uintptr_t>(a)) = v; }

// The nodes of one list in the order of the last walk, with one related address each (element / owner).
struct Trail {
    static constexpr u32 kCap = 8192, kAhead = 12;
    struct Ent { u32 node, rel; };
    Ent buf[2][kCap];
    u32 count[2];
    u32 cur;                        // buf[cur] = last finished walk (read), buf[cur ^ 1] = being written
    unsigned long long steps, hits;
};

// Follows a Trail while walking. at(n, rel) is called once per node, before anything else of the node is used.
template <class PfFn>
struct Follow {
    Trail& t;
    const Trail::Ent* old;
    Trail::Ent* now;
    u32 oldN, pos, w, hit;
    PfFn pf;
    Follow(Trail& tr, PfFn f) : t(tr), old(tr.buf[tr.cur]), now(tr.buf[tr.cur ^ 1]), oldN(tr.count[tr.cur]), pos(0), w(0), hit(0), pf(f) {
        for (u32 i = 0; i < Trail::kAhead && i < oldN; ++i) pf(old[i]);
    }
    void at(u32 n) {
        if (pos < oldN && old[pos].node != n) {            // nodes were added or removed: look for n a little further on
            const u32 lim = oldN - pos < 9 ? oldN - pos : 9;
            u32 k = 1;
            while (k < lim && old[pos + k].node != n) ++k;
            if (k < lim) pos += k;                         // removed nodes
            else { now_at(n); return; }                    // a new node: the old order continues at pos
        } else if (pos < oldN) ++hit;
        ++pos;
        if (pos + Trail::kAhead - 1 < oldN) pf(old[pos + Trail::kAhead - 1]);
        now_at(n);
    }
    void now_at(u32 n) { if (w < Trail::kCap) now[w].node = n; ++w; }
    void rel(u32 r) { if (w - 1 < Trail::kCap) now[w - 1].rel = r; }
    void done() {                                          // (a walk that never gets here = Lua error path: keeps the old one)
        t.count[t.cur ^ 1] = w < Trail::kCap ? w : Trail::kCap;
        t.cur ^= 1;
        t.steps += w;
        t.hits += hit;
    }
};
template <class PfFn> inline Follow<PfFn> follow(Trail& t, PfFn f) { return Follow<PfFn>(t, f); }

// ---------------------------------------------------------------------------------------------- tick groups (0x875BB0)
// group k (0..4): tail sentinel S = 0xF876F4 + 68h*k, first node [S-2Ch], next [n+8], entity [n+28h];
// taken when entity+5Eh == 0 (not disabled) and, for the 3 step waves, entity+BDh != 0 (active).
// Descriptor getters and the pool getter return the same static object for the whole walk: asked once per group.
struct TickEnv {
    u32 sent0, stride, flagAddr, enqueueVa;                 // 0xF876F4, 0x68, 0xE0B6CE, 0xBE3020
    x32::GuestFn<x32::CC_CDECL, u32()> pool;                                    // 0x4C1130
    u32 queueCap;                                            // 10000 entries in the exe's job list
};
using Getter = x32::GuestFn<x32::CC_CDECL, u32()>;
// bullets (world_projectiles, dll\features\world_flight.cpp): nodes of group 0 in step wave 1 that are done in a few jobs together instead of one job each.
struct Batch {
    void (*begin)();
    bool (*take)(u32 node, u32 entity);                      // true: the node belongs to the batch
    u32 (*jobs)(u32& desc);                                  // after the walk: jobs to add, numbers 1..n, with this descriptor
};
extern const Batch* volatile wave1Batch;                     // nullptr = off

// call(target, queue, args, n) runs an exe function (thiscall); returns the number of nodes taken in the last group.
struct NoAfter { void operator()(u32, u32) const {} };
// after(queue, run argument): called when the jobs of one group are done, before the next group is read
template <bool needActive, class Call, class After = NoAfter>
u32 tick_walk(const TickEnv& env, Getter desc, Trail& trail, bool verify, Call&& call, const Batch* batch = nullptr, After&& after = After{}) {
    auto f = follow(trail, [](const Trail::Ent& x) {
        Pf(x.node + 0x08);
        Pf(x.node + 0x28);
        Pf(x.rel + 0x5E);
        if (needActive) Pf(x.rel + 0xBD);
    });
    u32 taken = 0;
    for (u32 k = 0; k < 5; ++k) {
        const u32 s = env.sent0 + env.stride * k;
        u32 plain = 0, plainSum = 0, sum = 0;
        if (verify)
            for (u32 n = Rd<u32>(s - 0x2C); n != s; n = Rd<u32>(n + 8)) {
                const u32 e = Rd<u32>(n + 0x28);
                if (Rd<u8>(e + 0x5E) == 0 && (!needActive || Rd<u8>(e + 0xBD) != 0)) { ++plain; plainSum = plainSum * 31 + n; }
            }
        taken = 0;
        u32 q = 0, d = 0, enq = 0;
        const auto add = [&](u32 desc_, u32 item) {
            const u32 i = Rd<u32>(q + 0x20);
            if (enq == env.enqueueVa && i < env.queueCap) {  // what 0xBE3020 does: a plain append (owner thread only)
                Wr<u32>(q + i * 8 + 0x24, desc_);
                Wr<u32>(q + i * 8 + 0x28, item);
                Wr<u32>(q + 0x20, i + 1);
            } else {
                const u32 a[2] = {desc_, item};
                call(enq, q, a, 2);
            }
        };
        const Batch* const b = k == 0 ? batch : nullptr;
        if (b) b->begin();
        for (u32 n = Rd<u32>(s - 0x2C); n != s; n = Rd<u32>(n + 8)) {
            f.at(n);
            const u32 e = Rd<u32>(n + 0x28);
            f.rel(e);
#if defined(FAST_LISTS_PLANT)   // planted fault for the test: decides by the flags of the remembered next node
            if (f.pos < f.oldN && f.old[f.pos].rel) const_cast<u32&>(e) = f.old[f.pos].rel;
#endif
            if (Rd<u8>(e + 0x5E) != 0 || (needActive && Rd<u8>(e + 0xBD) == 0)) continue;
            if (!taken++) {
                q = env.pool() + 4;
                d = desc();
                enq = Rd<u32>(Rd<u32>(q) + 4);
            }
            if (verify) sum = sum * 31 + n;
            if (b && b->take(n, e)) continue;
            add(d, n);
        }
        if (b && taken) { u32 bd = 0; const u32 m = b->jobs(bd); for (u32 j = 1; j <= m; ++j) add(bd, j); }
        if (verify && (plain != taken || plainSum != sum)) ++bad;
        if (taken) {                                         // run this group's jobs (0xBE3150) before the next group is read
            q = env.pool() + 4;
            const u32 a[1] = {Rd<u8>(env.flagAddr)};
            call(Rd<u32>(Rd<u32>(q) + 8), q, a, 1);
            after(q, a[0]);
        }
    }
    f.done();
    return taken;
}

// ------------------------------------------------------------------------------------------ world lists (entity chain)
// [world+4] -> first node, next +38h; +5Ch update flag, +5Eh killed, +6Ch expiry counter, +3Ch parent. Env E = the port's
// Env (gw_env.h): r8/r32/w32 and calls exactly as in gw_world.h, only the order of memory reads changes.
template <class E>
u32 plain_count(E& e, u32 first, u32 next) {
    u32 c = 0;
    for (u32 n = first; n; n = e.r32(n + next)) ++c;
    return c;
}
inline void PfEntity(const Trail::Ent& x) { Pf(x.node + 0x38); Pf(x.node + 0x6C); }   // +38h..+6Fh: always both lines

// 0x904BF0 World_UpdateEntities
template <class E, class CallUpdate, class CallTail>
void world_update(E& e, u32 s, Trail& t, CallUpdate&& update, CallTail&& tail) {
    auto f = follow(t, PfEntity);
    for (u32 n = e.r32(e.r32(s + 4)); n; n = e.r32(n + 0x38)) {
        f.at(n);
        if (e.r8(n + 0x5C)) update(n);
    }
    f.done();
    tail();
}
// 0x903670 EntityWorld_FlushActivations: kill flagged nodes that have no expiry and whose parent is not flagged
template <class E, class Kill>
void world_flush(E& e, u32 s, Trail& t, bool verify, Kill&& kill) {
    const u32 plain = verify ? plain_count(e, e.r32(e.r32(s + 4)), 0x38) : 0;
    u32 kills = 0;
    auto f = follow(t, PfEntity);
    for (u32 n = e.r32(e.r32(s + 4)); n; n = e.r32(n + 0x38)) {
        f.at(n);
        if (!e.r8(n + 0x5E) || e.r32(n + 0x6C)) continue;
        const u32 p = e.r32(n + 0x3C);
        if (p && e.r8(p + 0x5E)) continue;
        kill(n);
        ++kills;
    }
    if (verify && !kills && f.w != plain) ++bad;
    f.done();
}
// 0x903610 World_ReleaseExpiredObjects: counters > 0 go up by one, at 3 the node is destroyed and the walk goes on from
// the last node that stayed in the count (or the head)
template <class E, class Destroy>
void world_release(E& e, u32 s, Trail& t, bool verify, Destroy&& destroy) {
    const u32 plain = verify ? plain_count(e, e.r32(e.r32(s + 4)), 0x38) : 0;
    u32 gone = 0, prev = 0;
    auto f = follow(t, PfEntity);
    u32 n = e.r32(e.r32(s + 4));
    while (n) {
        f.at(n);
        const int c = (int)e.r32(n + 0x6C);
        if (c > 0) {
            e.w32(n + 0x6C, (u32)c + 1u);
            if ((int)((u32)c + 1u) >= 3) {
                destroy(n);
                ++gone;
                n = prev ? e.r32(prev + 0x38) : e.r32(e.r32(s + 4));
                continue;
            }
            prev = n;
        }
        n = e.r32(n + 0x38);
    }
    if (verify && !gone && f.w != plain) ++bad;
    f.done();
}
// 0x98BDB0 SpatialIndex_RefreshMovedNodes: list [index+16014h], next +48h, +8 = suspended; refresh = 0x98BC70, which
// reads the owner's matrix +CCh and inverse +110h (flags +C8h / +10Ch) and writes the node's copies at +50h / +90h
template <class E, class Refresh>
void spatial_moved(E& e, u32 s, Trail& t, Refresh&& refresh) {
    auto f = follow(t, [](const Trail::Ent& x) {
        Pf(x.node + 0x08);
        Pf(x.node + 0x48);
        Pf(x.node + 0x88);
        Pf(x.node + 0xC8);
        Pf(x.node + 0x108);
        Pf(x.node + 0x140);
        Pf(x.rel + 0xC8);
        Pf(x.rel + 0x108);
        Pf(x.rel + 0x148);
    });
    for (u32 n = e.r32(s + 0x16014); n; n = e.r32(n + 0x48)) {
        f.at(n);
        f.rel(e.r32(n + 0x4C));
        if (!e.r8(n + 8)) refresh(n);
    }
    f.done();
}

// fast_lists.cpp
extern Trail tickTrail, worldTrail, movedTrail;
using CallFn = void (*)(void* ctx, u32 target, u32 self, const u32* args, int n);   // runs an exe function (thiscall)
// job wave 3 = the fixed step of every tick node (0x874FE0 calls its slot +8; planes: 0x7CE040). plane_law.cpp runs the planes' jobs in two
// rounds around one batch.
struct StepWave { void (*begin)(); void (*group)(u32 queue, u32 runArg, CallFn call, void* ctx); void (*end)(); };
extern const StepWave* stepWave;   // null = nothing
extern const StepWave* stepWave2;  // the ships ([world_motion] ships, ship_law.cpp), the same after the planes; null = nothing
// called on the game thread when a fixed step starts and again after wave 2; must not wait (wmotion::WakeHost: BSP.exe is awake when wave 3 and the
// physics step ask). nullptr = nothing
extern void(__cdecl* step_ahead)();
// called on the game thread when wave 1 (poses := step) / wave 2 (bots, guns) is over; nullptr = nothing (world_reader.cpp sets it)
extern void(__cdecl* after_wave)(int wave);
u32 TickWaves(CallFn call, void* ctx);
u32 TickInterp(CallFn call, void* ctx);
void Install();
}  // namespace fast_lists
