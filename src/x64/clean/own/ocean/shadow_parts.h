// shadow_parts.h - the shadow of the sea for exe-layout code (generated_ocean B9F0A0): the owner (ocean_life.h) has the picture, its camera and its targets, the shell's
// words +498, +49C and +60C are 0. Addresses of objects of the game, as that code passes them on.
#pragma once
#include <cstdint>

namespace game::ocean {
struct ShadowParts { std::uint32_t picture, camera, targets; };
ShadowParts shadowPartsOf(void* sea);                                     // sea: the shell (Legacy32_OceanLife)
}  // namespace game::ocean
