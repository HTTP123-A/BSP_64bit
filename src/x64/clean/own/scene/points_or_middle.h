// points_or_middle.h - a point group a model must have ("groundpoint", "wave1", "deckline" ...) that its file has not, or has with too few points: the reader gets three points close
// to the middle of the model, and the log says so. The exe read address 48h. Shipped class tables also name 125 model files that are missing (their stand-in has no points at all).
#pragma once
#include "own/hot.h"
#include "own/shared/memory.h"

namespace scene {
namespace point_group { constexpr x32::u32 kFirst = 72, kLast = 76, kLimit = 80, kGroupBytes = 96; }   // its std::vector of points at +44h
// a group: points from +48h to +4Ch, 12 bytes each. most = the points the reader takes; first = which of the three it finds as its point 0
template <class G> G* pointsOrMiddle(G* found, const char* name, x32::s32 most = 1, x32::s32 first = 0) {
    using namespace point_group;
    const x32::u32 group = x32::u32(reinterpret_cast<uintptr_t>(found));
    if (found && x32::m32(group + kFirst) && x32::m32(group + kLast) - x32::m32(group + kFirst) >= 12u * x32::u32(most)) return found;
    x32::glog("model points: \"%s\" is missing or has fewer than %d points, the middle of the model is used", name, most);
    static const x32::u32 standIns = [] {                                    // three groups for the life of the game: their points begin at the 1st, 2nd and 3rd
        const x32::u32 at = x32::u32(reinterpret_cast<uintptr_t>(::game::allocate(3 * kGroupBytes + 5 * 12)));
        std::memset(x32::gp<char>(at), 0, 3 * kGroupBytes + 5 * 12);
        const float points[5][3] = {{0, 0, -1}, {0, 0, 1}, {1, 0, 0}, {0, 0, -1}, {0, 0, 1}};
        std::memcpy(x32::gp<char>(at + 3 * kGroupBytes), points, sizeof points);
        for (x32::u32 i = 0; i < 3; ++i) { x32::m32(at + i * kGroupBytes + kFirst) = at + 3 * kGroupBytes + 12 * i; x32::m32(at + i * kGroupBytes + kLast) = x32::m32(at + i * kGroupBytes + kLimit) = at + 3 * kGroupBytes + 12 * i + 36; }
        return at;
    }();
    return x32::gp<G>(standIns + kGroupBytes * x32::u32(first % 3));
}
inline x32::s32 pointsOrMiddle(x32::s32 found, const char* name, x32::s32 most = 1) { return x32::s32(uintptr_t(pointsOrMiddle(x32::gp<char>(x32::u32(found)), name, most))); }
}  // namespace scene
