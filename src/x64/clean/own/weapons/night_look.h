// night_look.h - ours [realism] night_fire: what the rule of night_fire.h answered last for a ship and its target. The state lies with the ship's director
// (director/state/settings.h).
#pragma once
#include <algorithm>
#include <cstdint>

namespace night_fire {
struct Opening {                                                            // of one ship at one target, now
    float sight = 0.0f, radar = 0.0f;                                       // metres
    float most() const { return std::max(sight, radar); }
};
// what a ship made out last, kept for a moment: every gun asks in every step
struct Look {
    static constexpr float kKeep = 0.25f;
    std::uint32_t target = 0;
    float since = -1.0e9f;
    Opening opening;
    float allowed = -1.0f;                                                  // metres of the last yes to a gun (for the log), and whether it was given beyond the opening
    std::uint32_t allowedAt = 0;
    bool beyond = false;
    bool yes(std::uint32_t id, float metres, bool isBeyond) { allowed = metres, allowedAt = id, beyond = isBeyond; return true; }
    bool holds(std::uint32_t id, float now) const { return id == target && now >= since && now - since < kKeep; }
};
}  // namespace night_fire
