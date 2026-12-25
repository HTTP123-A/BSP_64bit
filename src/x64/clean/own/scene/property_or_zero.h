// property_or_zero.h - a key that a group of a scene file ("Stock 3" { ... }, "Point07" { ... }) need not have, because no template stands behind the group:
// where ScenePropertyBag_Find (8F2260) has none, the reader finds the number 0 and the log gets a line. The exe read address 0Ch.
#pragma once
#include "own/hot.h"

namespace scene {
template <class P> P* orZero(P* found, const char* key) {
    if (found) return found;
    x32::glog("scene: a group without its \"%s\", it counts as 0", key);
    alignas(8) static constinit unsigned char none[0x40] = {};
    static_assert(sizeof(P) <= sizeof none);
    return reinterpret_cast<P*>(none);
}
// a number of a scene file that counts or chooses something: outside low..high the nearest of the two, with a line in the log
inline x32::s32 numberWithin(x32::s32 number, x32::s32 low, x32::s32 high, const char* key) {
    if (number >= low && number <= high) return number;
    const x32::s32 used = number < low ? low : high;
    x32::glog("scene: \"%s\" is %d, it has to be %d to %d: %d is used", key, number, low, high, used);
    return used;
}
}  // namespace scene
