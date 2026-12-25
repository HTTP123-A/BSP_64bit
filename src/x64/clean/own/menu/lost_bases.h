// lost_bases.h - the support manager keeps raw pointers to the player's bases (carriers, airfields, yards): the list +1ECh for the ring and the map of markers +3FCh. The game made them anew only
// when the CHOSEN base was lost; one that went down beside it stayed in both, and three steps later its memory was somebody else's.
#pragma once
#include "own/hot.h"
#include "own/shared/game.h"

namespace menu {
// HudSupportManagerScreen. list: head +1F0h, size +1F4h, node = next, previous, unit; cursor +300h list, +304h node, +308h index; markers: head +400h, node = left, parent, right, unit, marker, black, isHead
namespace support { constexpr x32::u32 kHead = 496, kSize = 500, kCursorNode = 772, kCursorIndex = 776, kMarkerHead = 1024, kGone = 93, kSlotLights = 4, kNodeUnit = 12, kNodeIsHead = 21; }
inline bool isGoneMarked(x32::u32 node) {                                    // any unit of this part of the map is gone
    return !x32::m8(node + support::kNodeIsHead) && (x32::m8(x32::m32(node + support::kNodeUnit) + support::kGone) || isGoneMarked(x32::m32(node)) || isGoneMarked(x32::m32(node + 8)));
}
// a base that is not the chosen one is gone: lists and markers anew; the chosen one stays the chosen one. Asked in every frame of the page
inline bool dropLostBases(x32::u32 screen) {
    using namespace support;
    if (!isGoneMarked(x32::m32(x32::m32(screen + kMarkerHead) + 4))) return false;
    const x32::u32 chosen = x32::m32(x32::m32(screen + kCursorNode) + 8), head = x32::m32(screen + kHead);
    x32::u32 before = 0;                                                     // living ones in front of it: its new number
    for (x32::u32 node = x32::m32(head); node != head && x32::m32(node + 8) != chosen; node = x32::m32(node)) before += !x32::m8(x32::m32(node + 8) + kGone);
    x32::m32(screen + kCursorIndex) = before;
    ::game::call(::game::exe::fn::hud::BSP_HudSupportManagerScreen_RebuildUnitMarkers, screen);   // sets the cursor, too
    x32::u32 place = 0, node = x32::m32(head);
    while (node != head && x32::m32(node + 8) != chosen) node = x32::m32(node), ++place;
    if (node == head || place == x32::m32(screen + kCursorIndex)) return true;
    x32::m32(screen + kCursorIndex) = place;                                 // somebody joined in front of it at the same time
    ::game::call(::game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, screen);
    return true;
}
inline x32::u32 slotsShown(x32::u32 slots) { return slots < support::kSlotLights ? slots : support::kSlotLights; }   // the page has 4 lights; an airfield of a scene may have more slots (Iwo Jima: 5)
inline x32::u32 firstLoadout(x32::u32 cls) { return ::game::call<x32::u32>(::game::exe::fn::rack::loadoutOf, cls, {1}) != 0 ? 1u : 0u; }   // of a level bomber, which never flies without; 0 = its class has no Equipments
}  // namespace menu
