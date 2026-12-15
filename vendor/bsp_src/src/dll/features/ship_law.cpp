// ship_law.cpp - [world_motion] ships: forces, buoyancy, flooding, dive law, engine (speed) and steering of every ship, boat and submarine as
// gather / compute / apply (stage 11 lane C, 14/12/2026). CHUA THU in game. compute = entry_x64\common\ship_kernel.h, the same source in BSP.exe.
//   0 = off (default): [shipphys], [subai], the lifts of [physics_port] / [unit_entity] as before
//   1 = compare: the EXE'S OWN instructions run and keep their result, from a copy of its code that our hooks do not reach (exe_copy.h);
//       every word is compared with the kernel here, and BSP.exe's with the kernel's.
//       [heel] model=1 is our own law: the exe's heel term is compared, then the difference to HEEL2 is added, as [shipphys] mode=shadow does.
//   2 = own: the game gets the kernel's result, by BSP.exe where it was asked in time. Every ships_check-th ship (default 64, 0 = never) runs as 1.
//       What changes against ships=0: [shipphys] computes with 24 bits on every thread; the kernel follows the thread's x87 mode like the exe.
//   ships_batch=1 (default): BSP.exe computes all ships of one job group in one batch. The ship tick 0x825F20 runs in wave 3 (0x874FE0, node slot +8);
//   round 1 = the tick up to the force function, gather, stop (cuts in physics_port phy_04.cpp / phy_05.cpp and Carrier / Landing below); then the
//   game thread sends the batch and waits; round 2 = the ticks go on and take the answer. The inputs are gathered again there, all but the water
//   heights (same body position, same step): an answer is used only for exactly these inputs, else the same kernel computes here (counted: changed).
//   Needs [fast_lists] tick=1, [physics_port] lift and BSP.exe [entry] world_motion=1; without them: computed in place.
#include <stdio.h>
#include "ultra.h"
#include "ship_law.h"
#include "ship_exe_copy_table.h"
#include "world_motion.h"
#include "../../modules/fast_lists/src/fast_lists.h"
#include "../../modules/physics/hook/shipphys.h"

namespace x32::physics { extern "C" { extern volatile long x32_ship_phase; extern uint32_t x32_ship_force; extern int(__cdecl* x32_ship_second)(uint32_t, uint32_t*, uint32_t*, uint32_t*); extern int(__cdecl* x32_ship_stopped)(uint32_t); } }   // phy_04.cpp
using x32::physics::x32_ship_phase;

namespace ultra::shiplaw {
extern const wchar_t* exeFile;
const wchar_t* exeFile;                         // the test's: the exe is not its own program file there
namespace {
using plaw::M; using ExeCopy = execopy::Copy<execopy::ShipCode>;
constexpr uint32_t kPoolMax = shk::kElem * shk::kElemF + shk::kLeak * shk::kLeakF;
int g_mode; uint32_t g_check; double g_us; bool g_batch, g_heel, g_subFade, g_carrier, g_landing; shk::Tuning g_const;
struct Counters { volatile long ships, kind[4], boats, pc24, pc64, own, oldWay, compared, equal, wrong, wrong24, words, byHost, changed, noAnswer, hostEqual, hostWrong, otherPc, notStopped, place; } g;
volatile long g_logs, g_logs24, g_whyLogs; volatile long long g_tGather, g_tCompute, g_tApply, g_tExe, g_tSecond; ExeCopy g_exe;   // g_exe: the first copy, the threads take theirs from it
// ---- the batch
struct Slot { uint32_t node, ctrl; float dt, target; uint32_t move; volatile long taken; };
Slot g_slot[wmot::kShipCap]; shk::Rec g_in[wmot::kShipCap]; float g_pool[wmot::kShipPool]; wmot::ShipOut g_out; bool g_have;
volatile long g_count, g_used;
uint32_t g_groups, g_batches, g_maxShips; int64_t g_tRound2;
__declspec(thread) uint32_t t_running;           // round 2: slot + 1 of the ship whose tick goes on
__declspec(thread) uint32_t t_stopped;           // round 1: the node whose tick just stopped, for the tick around it
inline float F(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
int64_t Now() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }

const char* GatherShip(shk::Rec& r, float* pool, shk::Tuning& t, uint32_t ctrl, float dt, float target, bool move, uint32_t pc, bool heel, const float* water) {
    slaw::Heel h{};
    if (heel && g_heel) { h.on = true; h.subFade = g_subFade; h.state = shipphys::HeelOf(&M<uint8_t>(ctrl), &M<uint8_t>(M<uint32_t>(ctrl + 0x1C)), h.unitType); h.step = M<uint32_t>(0xF876B0); }
    slaw::GatherTuning(t);
    return slaw::Gather(r, pool, ctrl, dt, target, move, pc, t, h, water);
}
void TuningConst(shk::Tuning& t) { memcpy(&t.patch, &g_const.patch, sizeof t.patch); t.lagK = g_const.lagK; memcpy(&t.heel, &g_const.heel, sizeof t.heel); }

// the exe's own step, as 0x825F20 calls it, from the copy
ExeCopy* ExeOfThread() {
    static __declspec(thread) ExeCopy* t;                            // a handful of job threads, 20 KB each, kept until the process ends
    if (!t) { t = new ExeCopy; if (const char* no = t->Make(g_exe)) Log("SHIPS: no copy of the exe's code for this thread: %s", no); }
    return t->Ready() ? t : nullptr;
}
void RunExe(ExeCopy& exe, uint64_t clock, uint32_t ctrl, float dt, float target, bool move) {
    const uint32_t unit = M<uint32_t>(ctrl + 0x1C);
    exe.SetClock(clock);
    plaw::This<void>(exe.At(slaw::ForceOf(ctrl)), ctrl, dt);
    if (!move) return;
    plaw::This<void>(exe.At(0x92D300), ctrl, target, dt);
    if (!M<uint8_t>(unit + 0x9E4)) plaw::This<void>(exe.At(0x92E8C0), ctrl, M<float>(unit + 0x984), dt);
}
// mode 1 and the spot checks: exe against kernel, the exe's result stays (+ HEEL2 - HEEL)
bool CompareShip(ExeCopy& exe, uint32_t ctrl, float dt, float target, bool move, uint32_t pc, const shk::Tuning& t) {
    shk::Tuning t2; TuningConst(t2);
    shk::Rec in, r; float pin[kPoolMax], p[kPoolMax], p2[kPoolMax];
    if (GatherShip(in, pin, t2, ctrl, dt, target, move, pc, false, nullptr)) return false;
    uint64_t clock; memcpy(&clock, in.clock, 8);
    float heel[3] = {};
    if (g_heel && !(in.flags & shk::U_DISABLED)) {                         // both results from the same inputs: the difference is the heel law
        shk::Rec h; TuningConst(t2);
        if (!GatherShip(h, p2, t2, ctrl, dt, target, false, pc, true, pin)) {
            BspsHeelState* st; uint32_t type; st = shipphys::HeelOf(&M<uint8_t>(ctrl), &M<uint8_t>(in.key), type);
            shk::Rec o = in; memcpy(p, pin, sizeof p); o.flags &= ~static_cast<uint32_t>(shk::S_MOVE | shk::S_STEER); memcpy(h.clock, in.clock, 8);
            h.s.torque[0] = h.s.torque[1] = h.s.torque[2] = 0.0f; memcpy(o.s.torque, h.s.torque, 12);
            shk::Compute(h, t2, p2); shk::Compute(o, t2, p);
            for (int k = 0; k < 3; ++k) heel[k] = h.s.torque[k] - o.s.torque[k];
            *st = h.s.heel;
        }
    }
    const int64_t a = Now();
    RunExe(exe, clock, ctrl, dt, target, move);
    InterlockedExchangeAdd64(&g_tExe, Now() - a);
    InterlockedIncrement(&g.compared);
    char what[400]; int at = 0; uint32_t shown = 0, bad = 0;
    r = in; memcpy(p, pin, sizeof p);
    shk::Compute(r, t, p);
    bad = slaw::Compare(r, r.s, p + shk::kElemF * r.n, ctrl, [&](const char* name, uint32_t game, uint32_t ours) {
        if (shown++ < 4) at += sprintf_s(what + at, sizeof what - at, " %s exe %08X (%g) ours %08X (%g);", name, game, F(game), ours, F(ours)); });
    InterlockedIncrement(bad ? &g.wrong : &g.equal);
    if (g_heel) { float* q = &M<float>(M<uint32_t>(M<uint32_t>(ctrl + 0x2C) + 4) + 0x44); for (int k = 0; k < 3; ++k) q[k] = q[k] + heel[k]; }
    if (!bad) return true;
    if (pc) InterlockedIncrement(&g.wrong24);
    InterlockedExchangeAdd(&g.words, static_cast<long>(bad));
    if (InterlockedIncrement(pc ? &g_logs24 : &g_logs) > 40) return true;
    Log("SHIPS DIFF unit=%08X x87=%d words=%u:%s | in: flags=%05X n=%u leaks=%u dt=%g want=%g rudder=%g -> %g v=%.9g,%.9g,%.9g w=%.9g,%.9g,%.9g pos=%.9g,%.9g,%.9g mass=%g leak=%g", in.key, pc ? 24 : 53, bad, what, in.flags,
        in.n, in.leaks, in.dt, in.target, in.s.rudder, in.toTurn, in.s.v[0], in.s.v[1], in.s.v[2], in.s.w[0], in.s.w[1], in.s.w[2], in.body[9], in.body[10], in.body[11], in.mass, in.s.leakTotal);
    return true;
}

// ticks that can stop: 0x825F20 itself, the submarine's around it (phy_05.cpp), the carrier's and the landing ship's when they are ours
bool CanStop(uint32_t node) {
    const uint32_t fn = M<uint32_t>(M<uint32_t>(node) + 8);
    return fn == 0x825F20 || (fn == 0x855420 && M<uint8_t>(fn) == 0xE9) || (fn == 0x758270 && g_carrier) || (fn == 0x749B20 && g_landing);
}
bool Suspend(uint32_t node, uint32_t ctrl, float dt, float target, bool move, uint32_t pc) {
    if (!CanStop(node) || g_count >= static_cast<long>(wmot::kShipCap)) { InterlockedIncrement(&g.notStopped); return false; }
    shk::Rec r; float pool[kPoolMax]; shk::Tuning t;
    const int64_t a = Now();
    if (GatherShip(r, pool, t, ctrl, dt, target, move, pc, true, nullptr)) return false;   // the place below counts and logs it
    InterlockedExchangeAdd64(&g_tGather, Now() - a);
    const long need = static_cast<long>(shk::PoolNeed(r)), p = InterlockedExchangeAdd(&g_used, need);
    if (p + need > static_cast<long>(wmot::kShipPool)) { InterlockedIncrement(&g.notStopped); return false; }
    const long i = InterlockedIncrement(&g_count) - 1;
    if (i >= static_cast<long>(wmot::kShipCap)) { InterlockedIncrement(&g.notStopped); return false; }
    r.at = static_cast<uint32_t>(p);
    g_in[i] = r; memcpy(g_pool + p, pool, need * sizeof(float));
    Slot& s = g_slot[i];
    s.node = node; s.ctrl = ctrl; s.dt = dt; s.target = target; s.move = move; s.taken = 0;
    t_stopped = node;
    return true;
}
int __cdecl Stopped(uint32_t node) { const bool y = t_stopped == node; t_stopped = 0; return y; }
int __cdecl Second(uint32_t node, uint32_t* step, uint32_t* target, uint32_t* move) {
    for (long i = 0; i < g_count && i < static_cast<long>(wmot::kShipCap); ++i) {
        Slot& s = g_slot[i];
        if (s.node != node || InterlockedExchange(&s.taken, 1)) continue;
        memcpy(step, &s.dt, 4); memcpy(target, &s.target, 4); *move = s.move;
        t_running = static_cast<uint32_t>(i) + 1;
        return 1;
    }
    return 0;
}

// in place of the three calls in our 0x825F20: 0 = the old way, 1 = done, 2 = stop the tick here
uint32_t __fastcall Force(uint32_t node, uint32_t, float dt, float target, uint32_t move) {
    const uint32_t ctrl = M<uint32_t>(node + 0xD08), pcf = plaw::PcFlag(), pc = pcf ? shk::F_PC24 : 0u;
    if (pcf == ~0u) {
        InterlockedIncrement(&g.pc64);
        if (InterlockedIncrement(&g_whyLogs) <= 40) Log("SHIPS: old way: x87 is neither at 24 nor at 53 bits");
        return 0;
    }
    t_stopped = 0;
    if (x32_ship_phase == 1 && Suspend(node, ctrl, dt, target, move != 0, pc)) return 2;
    const long i = x32_ship_phase == 2 && t_running ? static_cast<long>(t_running) - 1 : -1;
    t_running = 0;
    const struct Timer { int64_t t = Now(); bool on = x32_ship_phase == 2; ~Timer() { if (on) InterlockedExchangeAdd64(&g_tSecond, Now() - t); } } timer;
    const bool slot = i >= 0 && g_slot[i].ctrl == ctrl;
    const long n = InterlockedIncrement(&g.ships);
    const int64_t t0 = Now();
    shk::Tuning t; TuningConst(t);
    shk::Rec r; float pool[kPoolMax];
    const char* no = GatherShip(r, pool, t, ctrl, dt, target, move != 0, pc, true, slot ? g_pool + g_in[i].at : nullptr);
    if (no) {
        InterlockedIncrement(&g.oldWay);
        if (InterlockedIncrement(&g_whyLogs) <= 40) Log("SHIPS: unit=%08X by the old way: %s", M<uint32_t>(ctrl + 0x1C), no);
        return 0;
    }
    const int64_t t1 = Now(); InterlockedExchangeAdd64(&g_tGather, t1 - t0);
    InterlockedIncrement(&g.kind[r.flags & shk::K_SHIP ? 1 : r.flags & shk::K_DIVE ? 2 : slaw::ForceOf(ctrl) == slaw::kFrozen ? 3 : 0]);
    if (r.flags & shk::U_BOAT) InterlockedIncrement(&g.boats);
    if (pc) InterlockedIncrement(&g.pc24);
    const shk::State* host = nullptr; const float* hostLeak = nullptr;
    if (slot && !g_have) InterlockedIncrement(&g.noAnswer);
    else if (slot) {
        const shk::Rec& q = g_in[i];
        r.at = q.at; memcpy(r.clock, q.clock, 8);                          // the wave clock of the batch counts
        const auto *a = reinterpret_cast<const uint32_t*>(&q), *b = reinterpret_cast<const uint32_t*>(&r); size_t k = 0;
        while (k < sizeof(shk::Rec) / 4 && (a[k] == b[k] || (&b[k] == &r.flags && ((a[k] ^ b[k]) & ~static_cast<uint32_t>(shk::F_PC24)) == 0))) ++k;
        const bool same = k == sizeof(shk::Rec) / 4 && !memcmp(g_pool + q.at, pool, shk::PoolNeed(r) * sizeof(float));
        if (same) { host = &g_out.s[i]; hostLeak = g_out.pool + q.at + shk::kElemF * r.n; if ((q.flags ^ r.flags) & shk::F_PC24) InterlockedIncrement(&g.otherPc); }
        else {
            InterlockedIncrement(&g.changed);
            if (InterlockedIncrement(&g_whyLogs) <= 40) Log("SHIPS: unit=%08X computed here: input word %u changed between the rounds", r.key, static_cast<uint32_t>(k));
        }
        r.at = 0;
    } else InterlockedIncrement(&g.place);
    const bool compare = g_exe.Ready() && (g_mode == 1 || (g_check && n % g_check == 0));
    const shk::Rec in = r;
    float* leak = pool + shk::kElemF * r.n;
    if (!host || compare) {
        const int64_t a = Now();
        shk::Compute(r, t, pool);
        InterlockedExchangeAdd64(&g_tCompute, Now() - a);
        if (host && !((g_in[i].flags ^ r.flags) & shk::F_PC24)) {
            const bool same = !memcmp(&r.s, host, sizeof r.s) && !memcmp(leak, hostLeak, r.leaks * shk::kLeakF * sizeof(float));
            InterlockedIncrement(same ? &g.hostEqual : &g.hostWrong);
            if (!same && InterlockedIncrement(&g_logs) <= 40) Log("SHIPS DIFF unit=%08X: BSP.exe's answer is not the kernel's result here", r.key);
        }
    }
    if (compare) if (ExeCopy* exe = ExeOfThread(); exe && CompareShip(*exe, ctrl, dt, target, move != 0, pc, t)) return 1;
    uint32_t type; BspsHeelState* st = g_heel ? shipphys::HeelOf(&M<uint8_t>(ctrl), &M<uint8_t>(r.key), type) : nullptr;
    const int64_t t2 = Now();
    if (host) { slaw::Apply(in, *host, hostLeak, ctrl, st); InterlockedIncrement(&g.byHost); } else slaw::Apply(in, r.s, leak, ctrl, st);
    InterlockedExchangeAdd64(&g_tApply, Now() - t2);
    InterlockedIncrement(&g.own);
    return 1;
}

void WaveBegin() { g_count = g_used = 0; x32_ship_phase = 1; }
void Flush();
void WaveEnd() {                                  // game thread
    x32_ship_phase = 0;
    static DWORD last; static bool first;
    const DWORD now = GetTickCount();
    if (!last) last = now;
    if (g.ships && now - last > (first ? 60000u : 20000u)) { first = true; last = now; Flush(); }
}
void WaveGroup(uint32_t queue, uint32_t arg, fast_lists::CallFn call, void* ctx) {   // game thread; round 1 of the group is done, the workers rest
    ++g_groups;
    const uint32_t n = static_cast<uint32_t>(g_count < static_cast<long>(wmot::kShipCap) ? g_count : static_cast<long>(wmot::kShipCap));
    const uint32_t used = static_cast<uint32_t>(g_used < static_cast<long>(wmot::kShipPool) ? g_used : static_cast<long>(wmot::kShipPool));
    g_have = false;
    if (n) {
        x32_ship_phase = 0;
        if (wmotion::PlanesIdle()) {                                       // else BSP.exe is still in a batch it was too late for: leave its input alone
            wmot::ShipIn* b = wmotion::ShipBuffer();
            TuningConst(b->tune); slaw::GatherTuning(b->tune);
            memcpy(b->rec, g_in, n * sizeof(shk::Rec)); memcpy(b->pool, g_pool, used * sizeof(float));
        }
        const wmot::ShipOut* out = nullptr;
        g_have = wmotion::AskShips(n, out, g_mode == 1);
        if (g_have) {
            memcpy(g_out.s, out->s, n * sizeof(shk::State));
            for (uint32_t i = 0; i < n; ++i) if (const uint32_t k = g_in[i].leaks) { const uint32_t at = g_in[i].at + shk::kElemF * g_in[i].n; memcpy(g_out.pool + at, out->pool + at, k * shk::kLeakF * sizeof(float)); }
        }
        ++g_batches; if (n > g_maxShips) g_maxShips = n;
        const int64_t t = Now();
        x32_ship_phase = 2;
        const uint32_t job = plaw::Cdecl<uint32_t>(0x8754D0);              // wave 3's own job object: 0x874FE0 runs again for the stopped nodes
        for (uint32_t i = 0; i < n; ++i) {
            const uint32_t a[2] = {job, g_slot[i].node};
            call(ctx, M<uint32_t>(M<uint32_t>(queue) + 4), queue, a, 2);
        }
        call(ctx, M<uint32_t>(M<uint32_t>(queue) + 8), queue, &arg, 1);
        g_tRound2 += Now() - t;
    }
    g_count = g_used = 0;
    x32_ship_phase = 1;
}
const fast_lists::StepWave kWave{&WaveBegin, &WaveGroup, &WaveEnd};

// 0x758270 MotherShipUnit_UpdateMotion and 0x749B20 LandingShipUnit_UpdateMotion: the ship tick, then their own work; a stopped tick stops them too
void __fastcall Carrier(uint32_t node, uint32_t, float dt) {
    plaw::This<void>(0x825F20, node, dt);
    if (x32_ship_phase == 1 && Stopped(node)) return;
    plaw::This<void>(0x6CDC70, node + 0xE78, dt);
    if (const uint32_t ops = M<uint32_t>(node + 0xEF8)) plaw::This<void>(0x758090, ops, dt);
}
void __fastcall Landing(uint32_t node, uint32_t, float dt) {
    plaw::This<void>(0x825F20, node, dt);
    if (x32_ship_phase == 1 && Stopped(node)) return;
    if (M<uint32_t>(M<uint32_t>(0xE188A8) + 0x1FE4) == 2) return;
    if (M<uint8_t>(node - 0x2B3)) {
        if (M<uint8_t>(node + 0xE7C)) plaw::This<void>(0x926D90, node - 0x310, 2u);
        return;
    }
    const uint32_t site = M<uint32_t>(node + 0xEF4);
    if (!site) return;
    const uint32_t side = M<uint32_t>(node - 0x2BC);
    if (M<uint32_t>(site + 0x54) == side) { plaw::This<void>(0x926D90, node - 0x310, 2u); return; }
    if (!M<uint8_t>(node + 0xE78) || reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(0x803CE0)(side, site) != 1) return;
    const float rate = static_cast<float>(static_cast<double>(M<int>(M<uint32_t>(node + 0x228) + 0x80C)) - M<float>(site + 0x368));
    if (rate > 0.0f) plaw::VCall<void>(site, 0x1AC, rate * dt);
}

void Flush() {
    if (!g.ships) { Log("BSPCHECK ships mode=%d: NO ship seen yet", g_mode); return; }
    const double n = g.ships, c = g.compared ? g.compared : 1, o = g.own ? g.own : 1;
    const long here = g.ships - g.oldWay - (g_mode == 1 ? 0 : g.byHost);
    Log("BSPCHECK ships mode=%d ships=%ld surface=%ld torpedo_boats=%ld submarines=%ld landing=%ld (kind 0Eh=%ld) x87_24=%ld own=%ld old_way=%ld old_way_x87_64=%ld compared=%ld equal=%ld ships_bad=%ld (at x87 24: %ld) words=%ld | "
        "avg us: gather %.2f (both rounds) compute here %.2f apply %.2f exe %.2f", g_mode, g.ships, g.kind[0], g.kind[1], g.kind[2], g.kind[3], g.boats, g.pc24, g.own, g.oldWay, g.pc64, g.compared, g.equal, g.wrong, g.wrong24, g.words,
        g_tGather * g_us / n, g_tCompute * g_us / (here > 0 ? here : 1), g_tApply * g_us / o, g_tExe * g_us / c);
    if (!g_batch) return;
    if (!g_batches) Log("ERROR SHIPS: batch on, %ld ships, but none was ever batched: groups of wave 3 seen=%u, ticks not stopped=%ld%s", g.ships, g_groups, g.notStopped,
                        !g_groups ? " -> fast_lists::TickWaves does not run ([rest_lift3], [many_loops])" : !g.notStopped ? " -> our 0x825F20 does not run in wave 3" : "");
    const wmotion::PlaneAsks a = wmotion::AskedShips();
    const wmotion::HostShips h = wmotion::ShipsOfHost();
    Log("BSPCHECK ships_batch groups=%u batches=%u max_ships=%u asked=%u answered=%u asleep=%u busy=%u late=%u | ships by_host=%ld changed=%ld no_answer=%ld in_place=%ld not_stopped=%ld other_x87=%ld | HOST equal=%ld "
        "ships_host_bad=%ld | avg us: wait %.1f (max %u) round 2 %.1f, in it the ship law %.1f summed over all threads, the rest is the ticks' other work | BSP.exe ships=%u compute %.1f us per batch (max %u); its own body table: kept=%u outside=%u new=%u", g_groups, g_batches, g_maxShips, a.asked, a.answered,
        a.asleep, a.busy, a.late, g.byHost, g.changed, g.noAnswer, g.place, g.notStopped, g.otherPc, g.hostEqual, g.hostWrong, a.waitAvgUs, a.waitMaxUs, g_batches ? g_tRound2 * g_us / g_batches : 0.0, g_batches ? g_tSecond * g_us / g_batches : 0.0,
        h.ships, h.batches ? static_cast<double>(h.us) / h.batches : 0.0, h.usMax, h.kept, h.outside, h.fresh);
}
}  // namespace

void Install() {                                  // after physport, shipphys, subai, fast_lists
    const int m = IniInt("world_motion", "ships", 0);
    if (m != 1 && m != 2) return;
    const auto Ours = [](uint32_t va) { return *reinterpret_cast<const volatile uint8_t*>(va) == 0xE9; };
    if (!Ours(0x825F20)) { Log("SHIPS: off, the ship tick 0x825F20 is not our C++ ([physics_port] replace=1 needed)"); return; }
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); g_us = 1e6 / double(f.QuadPart);
    if (const char* no = execopy::FromFile(g_exe, exeFile)) {
        if (m == 1) { Log("ERROR SHIPS: off, ships=1 has nothing to compare with: %s", no); return; }
        Log("SHIPS: no spot checks: %s", no);
    } else {
        const int n = g_exe.Changed([](uint32_t va, int bytes) { Log("SHIPS: the running game has %d changed bytes from %08X on (a hook or patch); the compare does not see them", bytes, va); });
        Log("SHIPS: reference = the exe's own ship law from its file, linked to itself; %d parts of it are hooked in the running game", n);
    }
    slaw::GatherConstants(g_const);
    g_heel = shipphys::HeelLaw(g_const.heel, g_subFade);
    g_mode = m;
    g_check = static_cast<uint32_t>(IniInt("world_motion", "ships_check", 64));
    AddFlush(&Flush);
    x32::physics::x32_ship_second = &Second; x32::physics::x32_ship_stopped = &Stopped;
    x32::physics::x32_ship_force = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&Force));
    if (IniInt("world_motion", "ships_batch", 1)) {
        const char* no = !wmotion::PlanesReady() ? "BSP.exe's section is not there ([entry] world_motion=1, see the world_motion lines)" : !fast_lists::tick_on || !Ours(0x875BB0) ? "[fast_lists] tick=1 and the C++ 0x875BB0 are needed" : nullptr;
        if (no) Log("SHIPS: no batch, every ship is computed in this DLL: %s", no);
        else {
            static const uint8_t kCarrier[9] = {0xD9, 0x44, 0x24, 0x04, 0x56, 0x51, 0xD9, 0x1C, 0x24}, kLanding[5] = {0x51, 0xD9, 0x44, 0x24, 0x08};
            g_carrier = HookJmp("world_motion ships, carrier tick", 0x758270, kCarrier, sizeof kCarrier, reinterpret_cast<const void*>(&Carrier));
            g_landing = HookJmp("world_motion ships, landing ship tick", 0x749B20, kLanding, sizeof kLanding, reinterpret_cast<const void*>(&Landing));
            fast_lists::stepWave2 = &kWave;
            g_batch = true;
        }
    }
    static const uint32_t kCallees[] = {0x937440, 0x936DC0, 0x937630, 0x9329C0, 0x92D300, 0x92E8C0, 0x811890, 0x82ECB0, 0x82E890, 0x825DE0, 0x825EC0, 0x92D730, 0x80FC30, 0x8E6430, 0x74F930, 0x74F2E0, 0x78CF20, 0x923BE0, 0x8522C0, 0x927F10,
        0x42AC60, 0x42CF10, 0x4142E0, 0x4F9B30, 0x42B260, 0x419010, 0x424C40, 0x414DB0, 0xC33650, 0xC35330, 0xC35360, 0xC37E20, 0xC37E50};
    char hooked[400]; int at = 0; hooked[0] = 0;
    for (uint32_t va : kCallees) if (Ours(va)) at += sprintf_s(hooked + at, sizeof hooked - at, " %X", va);
    Log("SHIPS: the exe's step calls these functions through hooks of ours:%s (the compare does not use them, except for settings, water height, health, pose)", at ? hooked : " none");
    Log("SHIPS: [world_motion] ships=%d ships_check=%u batch=%d heel=%s waves=%d (CHUA THU)", m, g_check, g_batch, g_heel ? "HEEL2" : g_const.patch.heel ? "exe patch" : "none", g_const.patch.waveroll);
}
}  // namespace ultra::shiplaw
