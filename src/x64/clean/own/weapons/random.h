// random.h - a number of the game's own number stream, so that a game goes the same way.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace weapons {
inline float randomBetween(float low, float high) { return game::callFloat(game::exe::fn::random::between, 1, {low, high}); }   // 1 = the number stream of the simulation
}  // namespace weapons
