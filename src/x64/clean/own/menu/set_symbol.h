// set_symbol.h - the support manager asks for the symbol of a weapon set: the shot class whose pictures (+78h small, +7Ch big, areas +80h / +90h) stand
// for set `number` (from 1) of a plane class. The rule: own/planes/loadout_symbol.h. The game took the first platform of the set at each of these places.
#pragma once
#include "own/shared/game.h"
#include "own/planes/loadout_symbol.h"

namespace menu {
inline x32::u32 setSymbol(x32::u32 planeClass, x32::u32 number) {
    const x32::u32 record = ::game::call<x32::u32>(::game::exe::fn::rack::loadoutOf, planeClass, {number});
    return ::planes_loadout::symbolShot(record, [](x32::u32 platform) { return ::game::callRegisters<x32::u32>(::game::exe::fn::gun::loadedClass, platform, 0); });
}
}  // namespace menu
