// clock.h - the time of the mission in seconds.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace weapons {
inline float gameTime() { return game::global<float>(game::exe::var::gameTime); }
inline int32_t missionStep() { return game::global<int32_t>(game::exe::var::stepNumber); }   // the game's step counter (20 per second)
}  // namespace weapons
