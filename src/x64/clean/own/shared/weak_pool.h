#pragma once
#include "own/shared/place_pool.h"

namespace shared_weak_owner {
namespace bridge {
void* makeSlab();
void numberSlab(void*, std::uint32_t);
std::uint32_t blockNumberOf(const void*);
}
struct WeakPool : game::PlacePool {
    WeakPool() : PlacePool({"weak handle pool", bridge::makeSlab, bridge::numberSlab, bridge::blockNumberOf}) {}
};
struct WeakHandleOwner : game::PoolOwner<WeakHandleOwner> { WeakPool pool; };
std::uint32_t weakPoolShell();
}  // namespace shared_weak_owner
