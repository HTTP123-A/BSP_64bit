// water_rounds.h - gun rounds that meet the water (module "water_rounds", clean\own\fx\water_rounds.cpp). Off unless clean\replace.ini says water_rounds=1.
// Three replacements, each can be switched alone by its address line in clean\replace.ini (00AF2630=0, 006E65F0=0, 0084B8C0=0):
//   00AF2630 NativeTraceline_SetPoint   a trace line that goes from above the sea to below it gets its last point on the surface and takes no more points
//                                       (the frozen flag +194h, as when the owner of a trace is released): no straight streaks under the water.
//   006E65F0 Projectile_ApplyWaterDrag  a shell that swims (only classes with ExplWaterHit = false) stops within a few metres instead of ~300-500 m.
//   0084B8C0 Weapon_ShowImpact          the exe's choice of impact effect, unchanged; after a splash on the water it also starts a small bubble puff
//                                       where a trace line was cut (effect number water_rounds_bubbles=N in clean\replace.ini, default 63, 0 = none).
// Numbers that may be tuned after the test on the Lenovo:
#pragma once
#include <algorithm>
namespace fx::water_rounds {
float seaHeight(float x, float z);
constexpr float kStopSmall = 8.0f;          // metres a straight-flying round (NoGravity: MG, AA, flak) still goes under water
constexpr float kStopShellLeast = 15.0f;    // a falling shell (artillery): 10 m + DamageMax / 20, held between these two
constexpr float kStopShellMost = 40.0f;
// metres a falling shell goes under the water (DamageMax = class +B0h), as slowDownInWater takes it; [realism] sub_shells looks no farther below
// its splash (weapons/shots/impact.cpp finishBelow)
inline float shellStopMetres(float damageMax) {
    const float stop = 10.0f + damageMax / 20.0f;
    return stop < kStopShellMost ? std::max(stop, kStopShellLeast) : kStopShellMost;   // NaN: the most
}
constexpr float kSurfaceMargin = 0.25f;     // a point must be this far below the waves to count as under water: traces that skim the crests stay whole
constexpr float kNearSurface = 40.0f;       // above this height no wave is asked
constexpr float kBubbleDepth = 1.5f;        // the bubble puff starts this far along the way, below the surface
constexpr int kBubblesPerSecond = 24;       // at most this many puffs a second; the rest are left out
constexpr int kDefaultBubbleEffect = 63;    // Effects[63] "BigBubbles" = particles\prop_bubbles.pes (emitter 0.1 s, bubbles rise 1-3 s); loaded by bullet class 197
}  // namespace fx::water_rounds
