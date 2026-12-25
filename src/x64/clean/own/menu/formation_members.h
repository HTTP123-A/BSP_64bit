// formation_members.h - the formation screen makes one marker and one line for every ship when it opens (53A4D0). A ship that joins while it is open (script JoinFormation, the fleet
// keeper of own/ai/tactics.cpp) has none: the game read address 0Ch in the next frame. A formation that ends stayed in the screen as a dead pointer.
#pragma once
#include "own/hot.h"
#include "own/shared/game.h"

namespace menu {
namespace formation_screen { constexpr x32::u32 kNodeKey = 12, kNodeValue = 16, kNodeIsHead = 21, kMarkers = 276, kLines = 300, kLinesEnd = 304, kGroup = 312, kGroupSize = 1272; }
// HudFormationScreen. markers: std::map at +110h (head +114h, node = left, parent, right, unit, marker, black, isHead); lines: vector at +128h; group +138h. UnitGroup: size +4F8h
inline bool hasMarker(x32::u32 head, x32::u32 unit) {
    using namespace formation_screen;
    x32::u32 node = x32::m32(head + 4);
    while (!x32::m8(node + kNodeIsHead)) {
        const x32::u32 key = x32::m32(node + kNodeKey);
        if (key == unit) return x32::m32(node + kNodeValue) != 0;
        node = x32::m32(node + (key < unit ? 8 : 0));
    }
    return false;
}
// the screen still shows this formation and exactly its ships
inline bool showsFormation(x32::u32 screen, x32::u32 group) {
    using namespace formation_screen;
    if (x32::m32(screen + kGroup) != group) return false;
    const x32::u32 lines = x32::m32(screen + kLines) ? (x32::m32(screen + kLinesEnd) - x32::m32(screen + kLines)) / 4 : 0;
    x32::u32 ships = 0;
    for (x32::s32 i = 0; i < x32::s32(x32::m32(group + kGroupSize)); ++i) {
        const x32::u32 unit = ::game::call(::game::exe::fn::unitGroup::memberAt, group, {i});
        if (unit == 0) continue;
        if (!hasMarker(x32::m32(screen + kMarkers), unit)) return false;
        ++ships;
    }
    return ships == lines;
}
// true: the screen was opened anew, or closed because the player's ship is in no formation any more; this frame is over
inline bool openFormationAnew(x32::u32 screen, x32::u32 group) {
    using namespace formation_screen;
    if (x32::m32(screen + kGroup) == 0 || showsFormation(screen, group)) return false;
    if (group == 0) {
        x32::m32(screen + kGroup) = 0;
        ::game::call(::game::exe::fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts, 0);
        return true;
    }
    ::game::callVirtual(x32::gp<void>(screen), 7);                           // leave, enter: as 534BC0 does when a ship of the formation sinks
    ::game::callVirtual(x32::gp<void>(screen), 6);
    return true;
}
}  // namespace menu
