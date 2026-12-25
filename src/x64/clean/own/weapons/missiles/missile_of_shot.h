// missile_of_shot.h - which missile a gun fires: the vehicle class of its Missile shot (missile_kind.h). Read by gun.h and rail_arm_nodes.h.
#pragma once
#include "../game_types.h"
#include "../missile_kind.h"

namespace weapon_cpp {
inline bool isMissile(const ShotClass* shot) { return shot != nullptr && shot->kind == weapons::missile::kMissileShot; }
// the SmartMissile / SmartSamProfiles key of a Missile shot class (missile_kind.h: its vehicle class, Class.ID at +70h)
inline int32_t missileVehicleOf(const ShotClass* shot) {
    const uint32_t vehicle = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(shot) + weapons::missile::kVehicleAt);
    return vehicle != 0 ? *reinterpret_cast<const int32_t*>(static_cast<uintptr_t>(vehicle) + weapons::missile::kVehicleIdAt) : 0;
}
}  // namespace weapon_cpp
