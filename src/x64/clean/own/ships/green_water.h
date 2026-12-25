#pragma once
#include "sea_motion.h"

namespace ships::sea {
// Green water: a wave comes over the bow when the water at the stem stands higher than the deck there.
//   over = wave + bowWave - deck        wave     the sea of the picture at the stem (ship_calls.h openSeaHeight: its spectrum, Hs as the ships feel it)
//                                       bowWave  the ship's own wave at the stem, by speed (bowWaveOf: the height the picture draws)
//                                       deck     the deck at the stem in the world: pitch, heave, trim and flooding are in it
// It starts when over goes from below 0 to above 0 (once a wave), and how hard it hits is the speed of that rise. No Hs or hull size is needed for that: a
// Fubuki (deck 3.2 m, at 19 m/s own wave 1.2 m) into Hs 4.5 m ships it every few waves, a Yamato (7.4 m) hardly ever, nobody in Hs < 1.5 m.
// (24.12: the first model took the water under the hull elements for the wave. That water is damped by the coast masks, 0 in all of IJN23.)
// The rule still asks for a real sea (state 3 ends at Hs 1.25 m), a ship that runs, and a sea from ahead: a sinking or a stopped ship has its own effects.
struct GreenWaterRule {
    float leastHs = 1.25f, leastSpeed = 3.0f, mostHeadingCos = -0.15f;
    float leastGap = 3.0f;                                                   // s: the water of one wave runs off first
    float hardest = 5.0f;                                                    // m/s of rise that count as 1
};
// metres the ship's own wave stands at the stem: hBow of the ship wake in the renderer (bsp_r4host_wake.inl prepShip), so the numbers fit the picture
inline float bowWaveOf(float speed, float length, float beam, float mass) {
    const float l = std::fmax(length, 5.0f), b = std::fmax(beam, 1.0f), v = std::fmax(speed, 0.0f);
    const float draught = mass > 0.0f ? clampedTo(mass / (1.025f * l * b * 0.55f), 0.2f * b, 0.45f * b) : 0.33f * b;
    const float full = clampedTo((b / l) / 0.1f, 0.6f, 1.6f), t = clampedTo((v / std::sqrt(kGravity * l) - 0.45f) / 0.45f, 0.0f, 1.0f);
    return std::fmin(0.18f * full * v * v / (2.0f * kGravity), 0.5f * draught + 0.05f * b) * (1.0f - 0.5f * t * t * (3.0f - 2.0f * t));
}
struct GreenWater {
    float gap = 1000.0f, lastOver = 1.0f;                                    // 1: a new ship whose deck lies under the water starts nothing
    // 0 = nothing, else how hard the water comes over, 0.2 .. 1
    float step(float dt, float hs, float speed, float headingCos, float over, const GreenWaterRule& rule = {}) {
        gap = std::fmin(gap + dt, 1000.0f);
        const float before = lastOver;
        lastOver = isFinite(over) ? over : 1.0f;
        if (!(isFinite(over) && dt > 0 && lastOver > 0 && before <= 0)) return 0;
        if (!(hs > rule.leastHs && speed > rule.leastSpeed && headingCos < rule.mostHeadingCos && gap >= rule.leastGap)) return 0;
        gap = 0;
        return clampedTo((lastOver - before) / dt / rule.hardest, 0.2f, 1.0f);
    }
};
}
