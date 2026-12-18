// plane_law.cpp - [world_motion] planes: the flight law 0x7DB680 of every plane as gather / compute / apply (claude_sub world_motion, 14/12/2026).
// CHUA THU in game. compute = entry_x64\common\plane_kernel.h (pure C++, same source in BSP.exe), gather / apply = plane_law.h.
//   0 = off: the body of [last3] flight_law as before
//   1 = compare: gather + compute, then the EXE'S OWN instructions of 0x7DB680 run and keep their result; every word of both results is compared.
//       (not the [last3] body: that one is exact at x87 53 bits only, the kernel follows the exe at 24 bits too). Its integrator 0x7D8470 is then
//       the exe's too: [flight] fast=1 replaces it by a step that always rounds like 24 bits, which differs from the exe on every 53-bit thread.
//   2 = own: the game gets the kernel's result; every planes_check-th plane (default 64, 0 = never) runs as mode 1
//   planes_batch=1 (default): BSP.exe computes all free flying planes of one job group in ONE batch. The planes' jobs (wave 3: 0x874FE0 calls slot +8 =
//   0x7CE040) run in two rounds: round 1 = the tick up to the call of the free flight arm 0x7CC2F0, then gather into the queue and stop (two cuts
//   in our C++ of 0x7CE040, physics_port phy_03.cpp); the game thread sends the batch to BSP.exe and waits; round 2 = the ticks go on: the arm runs,
//   and where it calls the law the answer is written. The inputs are gathered AGAIN there: BSP.exe's answer is taken only if every input word is
//   still the same, else the same kernel computes here (counted: changed). So the law's result is always the one for the state the exe would use.
//   What does change: the order between planes. Round 1 of all planes of a group is done before round 2 of any. The exe runs these jobs on several
//   threads in no fixed order, this is one of the possible orders.
//   Planes on the ground, on water, in modes 2 and up: not in the batch, the kernel computes them in place. BSP.exe asleep / late: the same.
//   Needs [fast_lists] tick=1, [physics_port] (0x7CE040) and BSP.exe [entry] world_motion=1; without them: in place.
// Needs [last3] flight_law=1 (its entry calls us); hooks nothing itself. The player's plane is a plane like the others.
#include <stdio.h>
#include "ultra.h"
#include "plane_arm.h"
#include "plane_law.h"
#include "world_motion.h"
#include "../../modules/fast_lists/src/fast_lists.h"

extern "C" int(__cdecl* l3_plane_hook)(uint32_t ctl, float dt, float a1, float a2, uint32_t a3);   // last3_flight.h
extern "C" uint32_t l3_ceiljet;
namespace x32::physics { extern "C" { extern volatile long x32_plane_phase; extern uint32_t x32_plane_suspend, x32_plane_resume; extern int(__cdecl* x32_plane_second)(uint32_t element, uint32_t* step); } }   // phy_03.cpp
using x32::physics::x32_plane_phase;


namespace ultra::planelaw {
namespace {
uint32_t g_exeLaw;   // the exe's own code of 0x7DB680 (trampoline of [last3])
int g_mode; uint32_t g_check; double g_us;
struct Counters { volatile long planes, mode[4], pc24, own, compared, equal, wrong, wrong24, words, pc64, byHost, changed, noAnswer, hostEqual, hostWrong, otherPc, notStopped; } g;
// ---- the batch
struct Slot { uint32_t unit, ctl, node; float step; volatile long taken; };   // step = the tick's own at the stop (dt x the unit's time factor)
Slot g_slot[wmot::kPlaneCap]; plk::Rec g_in[wmot::kPlaneCap]; wmot::PlaneOut g_out[wmot::kPlaneCap]; bool g_have;   // own copies: the section is shared with the bodies' batches
volatile long g_count; bool g_batch;
uint32_t g_groups, g_batches, g_maxPlanes; int64_t g_tRound2;
__declspec(thread) uint32_t t_running;           // round 2: slot + 1 of the plane whose tick goes on, until its law
volatile long g_logs, g_whyLogs; volatile long long g_tGather, g_tCompute, g_tApply, g_tOld;
inline float F(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
int64_t Now() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }

// in = the inputs as gathered. One line per plane that differs (first 40): its first wrong words and the inputs.
void Compare(const plk::Rec& r, const plk::Rec& in, uint32_t ctl, uint32_t mode) {
    InterlockedIncrement(&g.compared);
    char what[400]; int at = 0; uint32_t shown = 0; what[0] = 0;
    const uint32_t bad = plaw::Compare(r, ctl, [&](char w, uint32_t off, uint32_t game, uint32_t ours) {
        if (shown++ < 4) at += sprintf_s(what + at, sizeof what - at, " %s+%03X exe %08X (%g) ours %08X (%g);", w == 'c' ? "ctl" : w == 'd' ? "dyn" : "unit", off, game, F(game), ours, F(ours));
    });
    InterlockedIncrement(bad ? &g.wrong : &g.equal);
    if (!bad) return;
    const bool p24 = (r.flags & plk::F_PC24) != 0;
    if (p24) InterlockedIncrement(&g.wrong24);
    InterlockedExchangeAdd(&g.words, static_cast<long>(bad));
    if (InterlockedIncrement(&g_logs) > 40) return;
    Log("PLANES DIFF unit=%08X mode=%u x87=%d words=%u:%s | in: flags=%08X dt=%g a=%g,%g v=%.9g,%.9g,%.9g w=%.9g,%.9g,%.9g pos=%.9g,%.9g,%.9g stick=%g,%g,%g throttle=%g time=%g",
        plaw::M<uint32_t>(ctl + 8), mode, p24 ? 24 : 53, bad, what, in.flags, in.dt, in.a1, in.a2, in.ctl[6], in.ctl[7], in.ctl[8], in.ctl[9], in.ctl[10], in.ctl[11],
        in.wDC, in.w100, in.wE4, in.ubb0, in.ubb4, in.ubb8, in.ubbc, in.u908);
}

// round 1, called by our 0x7CE040 in place of the arm: thiscall(plane, float step); 1 = stop the tick here
uint32_t __fastcall Suspend(uint32_t unit, uint32_t, float dt) {
    const uint32_t pc = plaw::PcFlag();
    const long i = pc == ~0u || g_count >= static_cast<long>(wmot::kPlaneCap) ? static_cast<long>(wmot::kPlaneCap) : InterlockedIncrement(&g_count) - 1;
    if (i >= static_cast<long>(wmot::kPlaneCap)) { InterlockedIncrement(&g.notStopped); return 0; }   // the whole tick runs now, the law in place
    const uint32_t ctl = unit + 0xAB0;
    // what the exe does between here and the law: 7CC322, 7DC841, 7DC85D, 7DC86B (round 2 does the last three again: same values)
    plaw::VCall<void>(unit, 0x1EC, dt);
    plaw::M<uint32_t>(ctl + 0xFC) = 0;
    plaw::M<uint8_t>(ctl + 4) = plaw::M<uint8_t>(unit + 0x9F9); plaw::M<uint8_t>(ctl + 5) = plaw::M<uint8_t>(unit + 0x9F8);
    plaw::Gather(g_in[i], ctl, dt, 0.0f, 0.0f, 0, l3_ceiljet != 0, pc);
    Slot& q = g_slot[i];
    q.unit = unit; q.ctl = ctl; q.node = unit + 0x310; q.step = dt; q.taken = 0;
    return 1;
}
// round 2, at the start of our 0x7CE040: the tick of this node stopped in round 1 -> go on behind the arm, with the step as it was there
int __cdecl Second(uint32_t node, uint32_t* step) {
    for (long i = 0; i < g_count && i < static_cast<long>(wmot::kPlaneCap); ++i) {
        Slot& q = g_slot[i];
        if (q.node != node || InterlockedExchange(&q.taken, 1)) continue;
        memcpy(step, &q.step, 4);
        t_running = static_cast<uint32_t>(i) + 1;
        return 1;
    }
    return 0;
}
void WaveBegin() { g_count = 0; x32_plane_phase = 1; }
void WaveEnd() { x32_plane_phase = 0; }
void WaveGroup(uint32_t queue, uint32_t arg, fast_lists::CallFn call, void* ctx) {   // game thread; round 1 of the group is done, the workers rest
    ++g_groups;
    const uint32_t n = static_cast<uint32_t>(g_count < static_cast<long>(wmot::kPlaneCap) ? g_count : static_cast<long>(wmot::kPlaneCap));
    if (!n) return;
    x32_plane_phase = 0;
    const bool idle = wmotion::PlanesIdle();                                   // false: BSP.exe is still in a batch it was too late for, leave its input alone
    if (idle) plaw::GatherTuning(wmotion::PlaneBuffer()->tune);
    if (idle) memcpy(wmotion::PlaneBuffer()->rec, g_in, n * sizeof(plk::Rec));
    const wmot::PlaneOut* out = nullptr;
    g_have = wmotion::AskPlanes(n, out, g_mode == 1);
    if (g_have) memcpy(g_out, out, n * sizeof(wmot::PlaneOut));
    ++g_batches; if (n > g_maxPlanes) g_maxPlanes = n;
    const int64_t t = Now();
    x32_plane_phase = 2;
    const uint32_t job = plaw::Cdecl<uint32_t>(0x8754D0);                      // wave 3's own job object: 0x874FE0 runs again for the stopped nodes
    for (uint32_t i = 0; i < n; ++i) {
        const uint32_t a[2] = {job, g_slot[i].node};
        call(ctx, plaw::M<uint32_t>(plaw::M<uint32_t>(queue) + 4), queue, a, 2);
    }
    call(ctx, plaw::M<uint32_t>(plaw::M<uint32_t>(queue) + 8), queue, &arg, 1);
    g_tRound2 += Now() - t;
    g_count = 0;
    x32_plane_phase = 1;
}
const fast_lists::StepWave kWave{&WaveBegin, &WaveGroup, &WaveEnd};

// the plane of this job was in the batch: BSP.exe's answer for exactly these inputs? r = the inputs gathered now
const wmot::PlaneOut* Answer(const plk::Rec& r, uint32_t ctl) {
    if (!t_running || x32_plane_phase != 2) return nullptr;
    const uint32_t i = t_running - 1;
    if (g_slot[i].ctl != ctl) return nullptr;
    t_running = 0;                                                               // one law per tick; a second one computes here
    if (!g_have) { InterlockedIncrement(&g.noAnswer); return nullptr; }
    const plk::Rec& q = g_in[i];
    const auto *a = reinterpret_cast<const uint32_t*>(&q), *b = reinterpret_cast<const uint32_t*>(&r);
    for (size_t k = 0; k < sizeof(plk::Rec) / 4; ++k) {
        if (a[k] == b[k] || (&b[k] == &r.flags && ((a[k] ^ b[k]) & ~static_cast<uint32_t>(plk::F_PC24)) == 0)) continue;
        InterlockedIncrement(&g.changed);
        if (InterlockedIncrement(&g_whyLogs) <= 40) Log("PLANES: unit=%08X computed here: input word %u (%s) changed between the rounds, %08X -> %08X", g_slot[i].unit,
            static_cast<uint32_t>(k), k < 64 ? "ctl" : k < 116 ? "dyn" : "plane", a[k], b[k]);
        return nullptr;
    }
    if ((q.flags ^ r.flags) & plk::F_PC24) InterlockedIncrement(&g.otherPc);       // the other job thread runs at another x87 precision: both are the exe's
    return &g_out[i];
}

// the entry of the [last3] body; 1 = done
int __cdecl Law(uint32_t ctl, float dt, float a1, float a2, uint32_t a3) {
    const uint32_t pc = plaw::PcFlag();
    const long n = InterlockedIncrement(&g.planes);
    if (pc == ~0u) {
        InterlockedIncrement(&g.pc64);
        if (InterlockedIncrement(&g_whyLogs) <= 40) Log("PLANES: plane %ld by the old code: x87 is neither at 24 nor at 53 bits", n);
        return 0;
    }
    const uint32_t mode = plaw::M<uint32_t>(ctl + 0xFC);
    InterlockedIncrement(&g.mode[mode < 3 ? mode : 3]);
    if (pc) InterlockedIncrement(&g.pc24);
    plk::Tuning t; plk::Rec r;
    const int64_t t0 = Now();
    plaw::GatherTuning(t);
    plaw::Gather(r, ctl, dt, a1, a2, a3, l3_ceiljet != 0, pc);
    const plk::Rec before = r;
    const int64_t t1 = Now();
    const wmot::PlaneOut* host = g_batch ? Answer(r, ctl) : nullptr;
    const bool compare = g_mode == 1 || (g_check && n % g_check == 0);
    if (host && !compare) {
        memcpy(r.ctl, host->ctl, sizeof r.ctl); memcpy(r.dyn, host->dyn, sizeof r.dyn); r.bc4 = host->bc4;
        InterlockedIncrement(&g.byHost);
    } else {
        plk::Compute(r, t);
        if (host && !((g_in[host - g_out].flags ^ r.flags) & plk::F_PC24)) {
            const bool same = !memcmp(r.ctl, host->ctl, sizeof r.ctl) && !memcmp(r.dyn, host->dyn, sizeof r.dyn) && !memcmp(&r.bc4, &host->bc4, 4);
            InterlockedIncrement(same ? &g.hostEqual : &g.hostWrong);
            if (!same && InterlockedIncrement(&g_logs) <= 40) Log("PLANES DIFF unit=%08X: BSP.exe's answer is not the kernel's result here", plaw::M<uint32_t>(ctl + 8));
        }
    }
    const int64_t t2 = Now();
    InterlockedExchangeAdd64(&g_tGather, t1 - t0); InterlockedExchangeAdd64(&g_tCompute, t2 - t1);
    if (compare) {
        flightfast::ExeBody(true);
        plaw::This<void>(g_exeLaw, ctl, dt, a1, a2, a3);
        flightfast::ExeBody(false);
        InterlockedExchangeAdd64(&g_tOld, Now() - t2);
        Compare(r, before, ctl, mode);
        return 1;
    }
    plaw::Apply(r, before, ctl);
    InterlockedExchangeAdd64(&g_tApply, Now() - t2);
    InterlockedIncrement(&g.own);
    return 1;
}
void Flush() {
    if (!g.planes) { Log("BSPCHECK planes mode=%d: NO plane seen yet", g_mode); return; }
    const double n = g.planes, c = g.compared ? g.compared : 1, o = g.own ? g.own : 1;
    Log("BSPCHECK planes mode=%d planes=%ld free=%ld ground=%ld water=%ld other=%ld x87_24=%ld old_way_x87_64=%ld own=%ld compared=%ld equal=%ld planes_bad=%ld (at x87 24: %ld) words=%ld | "
        "avg us: gather %.2f compute %.2f apply %.2f old code %.2f", g_mode, g.planes, g.mode[0], g.mode[1], g.mode[2], g.mode[3], g.pc24, g.pc64, g.own, g.compared, g.equal,
        g.wrong, g.wrong24, g.words, g_tGather * g_us / n, g_tCompute * g_us / n, g_tApply * g_us / o, g_tOld * g_us / c);
    if (!g_batch) return;
    if (!g_batches && g.mode[0]) Log("ERROR PLANES: batch on, %ld free flying planes, but none was ever batched: groups of wave 3 seen=%u, ticks not stopped (x87 or cap)=%ld%s", g.mode[0], g_groups,
                                     g.notStopped, !g_groups ? " -> fast_lists::TickWaves does not run ([rest_lift3], [many_loops])" : !g.notStopped ? " -> our 0x7CE040 does not run in wave 3" : "");
    const wmotion::PlaneAsks a = wmotion::AskedPlanes();
    Log("BSPCHECK planes_batch groups=%u batches=%u max_planes=%u asked=%u answered=%u asleep=%u busy=%u late=%u | planes by_host=%ld changed=%ld no_answer=%ld not_stopped=%ld other_x87=%ld | HOST equal=%ld "
        "planes_host_bad=%ld | avg us: wait %.1f (max %u) round 2 %.1f", g_groups, g_batches, g_maxPlanes, a.asked, a.answered, a.asleep, a.busy, a.late, g.byHost, g.changed, g.noAnswer, g.notStopped,
        g.otherPc, g.hostEqual, g.hostWrong, a.waitAvgUs, a.waitMaxUs, g_batches ? g_tRound2 * g_us / g_batches : 0.0);
}
}  // namespace

void Install() {                                  // after last3::Install
    const int m = IniInt("world_motion", "planes", 0);
    if (m != 1 && m != 2) return;
    g_exeLaw = last3::FlightLawExe();
    if (!g_exeLaw) {
        Log("PLANES: off, 0x7DB680 is not our C++ body ([last3] flight_law=1 needed, see the last3 lines)"); return;
    }
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); g_us = 1e6 / double(f.QuadPart);
    g_mode = m;
    g_check = static_cast<uint32_t>(IniInt("world_motion", "planes_check", 64));
    AddFlush(&Flush);
    l3_plane_hook = &Law;
    if (IniInt("world_motion", "planes_batch", 1)) {
        static const uint8_t kArm[7] = {0xD9, 0x44, 0x24, 0x44, 0x51, 0x8D, 0x8E};   // 7CC324: where ArmRest enters
        const auto Ours = [](uint32_t va) { return *reinterpret_cast<const volatile uint8_t*>(va) == 0xE9; };
        const char* no = !wmotion::PlanesReady() ? "BSP.exe's section is not there ([entry] world_motion=1, see the world_motion lines)"
                       : !fast_lists::tick_on || !Ours(0x875BB0) ? "[fast_lists] tick=1 and the C++ 0x875BB0 are needed"
                       : plaw::M<uint32_t>(0xD05EE4) != 0x7CE040 ? "the planes' vtable slot 0xD05EE4 is not 0x7CE040" : !Ours(0x7CE040) ? "0x7CE040 is the exe's own ([physics_port])"
                       : memcmp(reinterpret_cast<const void*>(0x7CC324), kArm, sizeof kArm) ? "0x7CC324 is patched" : nullptr;
        if (no) Log("PLANES: no batch, every plane is computed in this DLL: %s", no);
        else {
            x32::physics::x32_plane_suspend = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&Suspend));
            x32::physics::x32_plane_resume = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&ArmRest));
            x32::physics::x32_plane_second = &Second;
            fast_lists::stepWave = &kWave;
            g_batch = true;
        }
    }
    static const uint32_t kCallees[] = {0x7D81B0, 0x7D9C10, 0x7DA710, 0x7D7C00, 0x7D99C0, 0x7D9050, 0x8E6430, 0x7BBC50, 0x419010, 0x7D9140, 0x414DB0, 0x415510, 0x7D92B0, 0x6049F0, 0x438B10,
        0x414C60, 0x42E740, 0x415620, 0x414E10, 0x42D0D0, 0x415550, 0x415690, 0x7D8470, 0x7D9C80, 0x7D80C0, 0x7DA380, 0x413920, 0x419510, 0x419440, 0x4142E0, 0x427E30, 0x7D9A70, 0x7C0F40};
    char hooked[400]; int at = 0; hooked[0] = 0;
    for (uint32_t va : kCallees) if (*reinterpret_cast<const volatile uint8_t*>(va) == 0xE9) at += sprintf_s(hooked + at, sizeof hooked - at, " %X", va);
    Log("PLANES: the exe's law calls these functions through hooks of ours:%s (7D8470: the compare asks for the exe's own)", at ? hooked : " none");
    Log("PLANES: [world_motion] planes=%d planes_check=%u batch=%d (CHUA THU)", m, g_check, g_batch);
}
}  // namespace ultra::planelaw
