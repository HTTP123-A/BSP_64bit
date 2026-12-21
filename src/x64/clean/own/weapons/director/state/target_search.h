// target_search.h - when a ship that looks for targets by itself looks again, and how good the target is it goes for: native state, found by the shell of its automatic target.
#pragma once
#include <cstdint>

namespace weapons::director {
struct TargetSearch {
    float interval = 0.0f;                                                // seconds between two looks
    float timeLeft = 0.0f;                                                // until the next look
    float scoreNow = 0.0f;                                                // of the target it goes for
};

TargetSearch& targetSearchOf(std::uint32_t autoTarget);
TargetSearch& targetSearchOf(const void* autoTarget);
TargetSearch& beginTargetSearch(const void* autoTarget);
void endTargetSearch(const void* autoTarget);
}  // namespace weapons::director
