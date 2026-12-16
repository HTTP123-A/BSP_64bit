// turning.cpp - how fast a class of ships turns: the radius grows with the speed along a curve of three points from the settings.
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
float between(float x, float x0, float y0, float x1, float y1) {             // the straight line through two points, never beyond them
    return x0 == x1 ? y0 : y0 + (y1 - y0) * std::clamp((x - x0) / (x1 - x0), 0.0f, 1.0f);
}
float turnRadius(const BuildingClass* kind) {
    constexpr u32 kIs = 0x18;
    constexpr s32 kOtherClass = 14;                                          // ? a kind behind all classes of ships
    const bool isOther = vcall<bool, kIs>(kind, kOtherClass);
    return isOther ? kind->turnRadius : kind->turnRadius * settings().turnFastFactor;
}
float radiusFactor(const BuildingClass*, float speedShare) {                 // speedShare: 1 = top speed
    const Settings& s = settings();
    return speedShare <= s.turnMiddleSpeed ? between(speedShare, s.turnSlowSpeed, s.turnSlowFactor, s.turnMiddleSpeed, s.turnMiddleFactor)
                                           : between(speedShare, s.turnMiddleSpeed, s.turnMiddleFactor, s.turnFastSpeed, s.turnFastFactor);
}
float yawRateOf(const BuildingClass* kind, float rudder, float speed, float factor) {                  // radians per second
    const float share = speed / kind->topSpeed;
    return kind->turnRate / radiusFactor(kind, std::fabs(share)) * share * rudder * factor;
}
struct ProfilePoint { float unknown00, height, distance; };                  // of the keel, ordered along the ship
float heightOfKeel(const void*, const ProfilePoint* first, const void*, const ProfilePoint* end, float distance) {
    if (first == end) return 0.0f;
    if (first->distance > distance) return first->height;
    for (const ProfilePoint* next = first + 1; next != end; ++next)
        if (next->distance > distance) return std::lerp(next[-1].height, next->height, (distance - next[-1].distance) / (next->distance - next[-1].distance));
    return end[-1].height;
}

x32::Rep rows[] = {
    {0x82E850, "ship_turning", "turnRadius", GAME_MEMBER(turnRadius)},
    {0x82E890, "ship_turning", "radiusFactor", GAME_MEMBER(radiusFactor)},
    {0x82ECB0, "ship_turning", "yawRateOf", GAME_MEMBER(yawRateOf)},
    {0x82A920, "ship_turning", "heightOfKeel", GAME_STDCALL(heightOfKeel)},
};
extern "C" const x32::Fn k3a_0082E850 = GAME_MEMBER(turnRadius); extern "C" void k3_0082E850(x32::Cpu& c) { k3a_0082E850(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
