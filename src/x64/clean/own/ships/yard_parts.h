// yard_parts.h - the hangars of a shipyard as a scene names them ("Hangar n" { Object, Path }): shipped scenes name paths that are not there and a landscape as hangar
// (ijn_5_adamans, ijn_20_fiji), and only luck (an empty Hangar 1, no stock) kept the game from reading through them.
#pragma once
#include "own/hot.h"
#include "own/shared/game.h"

namespace ships {
constexpr x32::s32 kLandFort = 27;                                         // anim_cpp/kind_of.h
// what is wrong with a hangar; null = it can be used. path = the answer of Entity_PathInterfaceForKind; a ship leaves from point 0 towards point 1
inline const char* faultOfHangar(const void* object, x32::u32 path) {
    if (!object) return "its Object is not in the scene";
    if (!::game::callVirtual<bool>(object, 23 /* IsKindOf */, {kLandFort})) return "its Object is no hangar";
    if (!path) return "its Path is not in the scene";
    if (::game::call<x32::s32>(::game::exe::fn::script::pathPointCountCall, path) < 2) return "its Path has fewer than 2 points";
    return nullptr;
}
}  // namespace ships
