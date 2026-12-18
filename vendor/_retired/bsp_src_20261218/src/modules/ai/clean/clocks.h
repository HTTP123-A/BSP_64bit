// clocks.h - clocks of the AI: the pace of a unit on its path, how often an attack looks at its distance.
#pragma once
#include "geometry.h"

namespace ai {
// a clock that rings every `period` seconds; what is over counts for the next time
inline bool rings(float& left, float period, float seconds) {
    left -= seconds;
    if (left > 0.0f) return false;
    left += period;
    return true;
}
// Somebody was near in the last 42 s: the pace grows by 1 per second up to 3, else it falls back to 1
struct PathClock { float pace, time; };
inline PathClock runPathClock(const PathClock& c, float lastSeen, float now, float seconds) {
    const float pace = lastSeen > now - 42.0f ? std::min(c.pace + seconds, 3.0f) : std::max(c.pace - seconds, 1.0f);
    return {pace, c.time + seconds * pace};
}
// Near enough to begin a strafing run? It starts the sooner the higher the plane is
inline bool strafeInRange(const Vec3& plane, const Vec3& aim, float diveSlope, float cruiseSpeed, float leastRange, bool needsRoom) {
    const float range = std::max((plane.y - aim.y) / diveSlope + 2.0f * cruiseSpeed, leastRange * (needsRoom ? 1.4f : 1.0f));
    return distance(Vec2{plane.x, plane.z}, Vec2{aim.x, aim.z}) < range;
}
}  // namespace ai
