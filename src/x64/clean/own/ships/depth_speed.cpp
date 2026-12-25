// depth_speed.cpp - see depth_speed.h
#include "ship_calls.h"
#include "depth_speed.h"
#include "own/weapons/realism.h"
#include "own/weapons/missile_kind.h"
#include <algorithm>
#include <cmath>

namespace ships {
namespace {
constexpr float kSubmerged = -3.0f;
int classIdOf(const Ship* ship) {                                            // Class.ID of its class (VehicleClass +70h, missile_kind.h kVehicleIdAt)
    const auto* cls = reinterpret_cast<const u8*>(ship->shipClass.get());
    return cls != nullptr ? *reinterpret_cast<const s32*>(cls + ::weapons::missile::kVehicleIdAt) : 0;
}
}  // namespace
// SubmarineDepthSpeedMul of the game; ours [realism] sub_speed: by class
float submergedShareOf(const void* unit) {
    const auto* ship = static_cast<const Ship*>(unit);
    const auto* type = ship->shipClass.get();
    return realism::submergedFactor(classIdOf(ship), type != nullptr ? type->topSpeed : 0.0f, settings().submergedSpeed);
}
bool isSubmerged(const void* unit) {
    auto* ship = const_cast<Ship*>(static_cast<const Ship*>(unit));          // place() brings the pose up to date first
    return ship->kind == static_cast<s32>(Kind::Submarine) && ship->place().y < kSubmerged;
}
float shareAtDepth(const void* ship) {
    if (!realism::settings().subSpeed || ship == nullptr || !isSubmerged(ship)) return 1.0f;
    const float share = submergedShareOf(ship);
    return share > 0.01f ? share : 1.0f;                                     // a mission table with 0: no division by nothing
}
float throttleForSpeed(const void* ship, float speed, float surfaced) {
    const float asked = speed / surfaced, share = shareAtDepth(ship);
    if (share == 1.0f) return asked;
    const float most = std::max(1.0f, std::fabs(asked));
    return std::clamp(asked / share, -most, most);
}
}  // namespace ships
