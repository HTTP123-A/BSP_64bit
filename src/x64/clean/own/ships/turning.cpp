// turning.cpp - how fast a class of ships turns: the radius grows with the speed along a curve of three points from the settings;
// and the speed it turns with: how fast its physics body goes along its own front axis.
#include "ship_calls.h"
#include "../hot_node.h"
#include "../shared/geometry.h"
#include "../physics/physics_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
float between(float x, float x0, float y0, float x1, float y1) {             // the straight line through two points, never beyond them
    return ::game::interpolateClamped(x0, y0, x1, y1, x);                            // the exe calls 419010
}
float turnRadius(const BuildingClass* kind) {
    constexpr s32 kOtherClass = 14;                                          // ? a kind behind all classes of ships
    const bool isOther = vcall<bool, exe::slot::unitClass::is>(kind, kOtherClass);
    return isOther ? kind->turnRadius : kind->turnRadius * settings().turnFastFactor;
}
float radiusFactor(const BuildingClass*, float speedShare) {                 // speedShare: 1 = top speed
    const Settings& s = settings();
    return speedShare <= s.turnMiddleSpeed ? between(speedShare, s.turnSlowSpeed, s.turnSlowFactor, s.turnMiddleSpeed, s.turnMiddleFactor)
                                           : between(speedShare, s.turnMiddleSpeed, s.turnMiddleFactor, s.turnFastSpeed, s.turnFastFactor);
}
float yawRateOf(const BuildingClass* kind, float rudder, float speed, float factor) {                  // radians per second
    const float share = speed / kind->topSpeed;
    const float base = static_cast<float>(static_cast<double>(kind->turnRate) / radiusFactor(kind, std::fabs(share)));     // 82ECED: fdivr qword, stored as float
    return static_cast<float>(static_cast<double>(base) * share * rudder * factor);   // one x87 chain, rounded once at the end (82ECF4..82ED03)
}
struct UnitController { u8 unknown00[0x2C]; game::Ref<game::physics::Body> body; };   // the controller of a unit: its physics body at 2Ch
float speedAhead(const UnitController* controller) {                          // metres per second along the body's front, below 0 = astern
    const game::physics::Body& body = *controller->body.get();
    const game::Vec3 &speed = body.motion->speed, &front = body.pose.turn.front;
    return speed.y * front.y + speed.x * front.x + speed.z * front.z;         // the exe's order
}
struct ProfilePoint { float unknown00, height, distance; };                  // of the keel, ordered along the ship
float heightOfKeel(const void*, const ProfilePoint* first, const void*, const ProfilePoint* end, float distance) {
    if (first == end) return 0.0f;
    if (first->distance > distance) return first->height;
    for (const ProfilePoint* next = first + 1; next != end; ++next) {
        if (!(next->distance > distance)) continue;
        const bool single = (game::cpu().cw & 0x300) == 0;
        const auto rounded = [single](double v) { return single ? hot::roundTo24Bits(v) : v; };
        const ProfilePoint& prev = next[-1];
        // Only the fraction and the final height spill to floats.
        const double span = rounded(double(next->distance) - prev.distance);
        const float t = float(rounded(rounded(double(distance) - prev.distance) / span));
        return float(rounded(rounded(rounded(1.0 - t) * prev.height) + rounded(double(t) * next->height)));
    }
    return end[-1].height;
}

x32::Rep rows[] = {
    {0x82E850, "ship_turning", "turnRadius", GAME_MEMBER(turnRadius)},
    {0x82E890, "ship_turning", "radiusFactor", GAME_MEMBER(radiusFactor)},
    {0x82ECB0, "ship_turning", "yawRateOf", GAME_MEMBER(yawRateOf)},
    {0x82A920, "ship_turning", "heightOfKeel", GAME_STDCALL(heightOfKeel)},
    {0x92D730, "ship_turning", "speedAhead", GAME_MEMBER(speedAhead)},
};
extern "C" const x32::Fn k3a_0082A920 = GAME_STDCALL(heightOfKeel); extern "C" void k3_0082A920(x32::Cpu& c) { k3a_0082A920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E890 = GAME_MEMBER(radiusFactor); extern "C" void k3_0082E890(x32::Cpu& c) { k3a_0082E890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092D730 = GAME_MEMBER(speedAhead); extern "C" void k3_0092D730(x32::Cpu& c) { k3a_0092D730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E850 = GAME_MEMBER(turnRadius); extern "C" void k3_0082E850(x32::Cpu& c) { k3a_0082E850(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
