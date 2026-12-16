// fast_lists.cpp (claude3 modern_algos_1312, 13/12/2026; CHUA THU in game). Switches, counters and the 0x875BB0 walks of
// fast_lists.h. [fast_lists] tick=0|1|2, world=0|1|2 (default 0 = the code paths of before, one test of a global).
// tick  : used inside the lifted 0x875BB0 (rest_lift3, rl3_lifted.h), so it needs [rest_lift3] replace=1. Where the exe's
//         own 0x875BB0 runs, use claude2's [many_loops] tick_walk instead (that one patches the exe body).
// world : used by the game_world entries 0x904BF0 / 0x903670 / 0x903610 / 0x98BDB0, so it needs [game_world] replace=1.
#include "ultra.h"
#include "fast_lists.h"

namespace fast_lists {
volatile long tick_on = 0, world_on = 0, bad = 0;
const StepWave* stepWave = nullptr;
const StepWave* stepWave2 = nullptr;
void(__cdecl* step_ahead)() = nullptr;
void(__cdecl* after_wave)(int wave) = nullptr;
Trail tickTrail, worldTrail, movedTrail;
const Batch* volatile wave1Batch = nullptr;
namespace {
volatile long g_steps, g_frames;
const TickEnv kEnv{int(::game::exe::var::data::data_F876F4), 0x68, int(::game::exe::var::data::data_E0B6CE), int(::game::exe::fn::app::BSP_FrameJobPool_Enqueue), reinterpret_cast<u32(__cdecl*)()>(0x4C1130), 10000};
inline Getter G(u32 va) { return reinterpret_cast<Getter>(static_cast<uintptr_t>(va)); }
void Flush() {
    const auto pct = [](const Trail& t) { return t.steps ? 100.0 * double(t.hits) / double(t.steps) : 0.0; };
    ultra::Log("FASTLISTS steps=%ld frames=%ld tick nodes=%llu (order known %.1f%%) world nodes=%llu (%.1f%%) moved nodes=%llu (%.1f%%) bad=%ld",
               g_steps, g_frames, tickTrail.steps, pct(tickTrail), worldTrail.steps, pct(worldTrail), movedTrail.steps, pct(movedTrail), bad);
    if (tick_on > 1 || world_on > 1) ultra::Log("BSPCHECK fast_lists_bad=%ld", bad);
}
}  // namespace

// The 3 job waves of one fixed step (0x875CB7..0x875DF9); returns the node count of the last group.
u32 TickWaves(CallFn call, void* ctx) {
    ++g_steps;
    const bool v = tick_on > 1;
    const auto c = [&](u32 target, u32 self, const u32* a, int n) { call(ctx, target, self, a, n); };
    if (step_ahead) step_ahead();
    tick_walk<true>(kEnv, G(int(::game::exe::fn::script::BSP_StepJobWave1_GetDescriptor)), tickTrail, v, c, wave1Batch);
    if (after_wave) after_wave(1);
    tick_walk<true>(kEnv, G(int(::game::exe::fn::script::BSP_StepJobWave2_GetDescriptor)), tickTrail, v, c);
    if (after_wave) after_wave(2);
    if (step_ahead) step_ahead();
    const StepWave* const ws[2] = {stepWave, stepWave2};
    if (ws[0] || ws[1]) {
        for (const StepWave* w : ws) if (w) w->begin();
        const u32 n = tick_walk<true>(kEnv, G(int(::game::exe::fn::script::BSP_StepJobWave3_GetDescriptor)), tickTrail, v, c, nullptr, [&](u32 queue, u32 arg) { for (const StepWave* w : ws) if (w) w->group(queue, arg, call, ctx); });
        for (const StepWave* w : ws) if (w) w->end();
        return n;
    }
    return tick_walk<true>(kEnv, G(int(::game::exe::fn::script::BSP_StepJobWave3_GetDescriptor)), tickTrail, v, c);
}
// The interpolation walk of one frame (0x875F62..0x875FC0).
u32 TickInterp(CallFn call, void* ctx) {
    ++g_frames;
    return tick_walk<false>(kEnv, G(int(::game::exe::fn::script::BSP_StepJobInterpolation_GetDescriptor)), tickTrail, tick_on > 1,
                            [&](u32 target, u32 self, const u32* a, int n) { call(ctx, target, self, a, n); });
}

void Install() {
    tick_on = ultra::IniInt("fast_lists", "tick", 0);
    world_on = ultra::IniInt("fast_lists", "world", 0);
    if (!tick_on && !world_on) return;
    ultra::AddFlush(&Flush);
    const bool lifted = *reinterpret_cast<const volatile u8*>(0x875BB0) == 0xE9;
    const bool ported = *reinterpret_cast<const volatile u8*>(0x903670) == 0xE9;
    ultra::Log("FASTLISTS: [fast_lists] tick=%ld%s world=%ld%s (CHUA THU)", tick_on,
               tick_on && !lifted ? " (no effect: 0x875BB0 is the exe's own)" : "", world_on,
               world_on && !ported ? " (no effect: 0x903670 is the exe's own)" : "");
}
}  // namespace fast_lists
