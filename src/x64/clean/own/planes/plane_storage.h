#pragma once
#include "own/shared/memory.h"

namespace game::planes {
// Low storage for objects released by the game.
template<class T> T* planeStorage() {
    static_assert(std::is_trivially_destructible_v<T>);
    return static_cast<T*>(allocate(sizeof(T)));
}
}
