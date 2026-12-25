// world_ground.h - the height of the ground at a place of the world (World_GroundHeightAt 903860), for missiles and shells.
#pragma once
#include "../shared/exe_fields.h"
#include "../shared/owners.h"
#include "game_calls.h"

namespace weapon_cpp::gun {
constexpr uint32_t kWorldAt = offsetof(exe_fields::Game, world);
// false: there is no ground (open sea)
inline bool worldGround(double x, double z, double& h) {
    const uint32_t world = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(static_cast<Game*>(owners::game<Ptr32<Game>>())) + kWorldAt);
    if (world == 0) return false;
    const Vec3 point{static_cast<float>(x), 0.0f, static_cast<float>(z)};
    float height = 0.0f;
    if (!thiscall<bool, exe::fn::planes::groundHeight>(ptr<void>(world), &point, &height)) return false;
    h = height;
    return true;
}
}  // namespace weapon_cpp::gun
