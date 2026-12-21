// view_kind.h - which view the player looks through (the index of its field of view in the settings). One for the game object.
#pragma once
#include <cstdint>

namespace view {
struct Kind { std::int32_t index; };
std::int32_t& kindOf(const void* game);
void startKind(void* game);                                                  // in the game's constructor and destructor
void endKind(void* game);
}
