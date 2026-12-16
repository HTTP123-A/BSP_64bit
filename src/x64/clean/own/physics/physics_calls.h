// physics_calls.h - addresses of the engine that the C++ still calls or reads.
#pragma once
#include "../exe/addresses.h"
#include "../shared/game.h"

namespace game::physics::calls {
constexpr int kBoxOfPart = 0x4C / 4;                                      // function of its table: Box* (Box* room)
}  // namespace game::physics::calls
