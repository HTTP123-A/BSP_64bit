// unit_calls.h - every address of the game that this folder uses, besides the tables of what it replaces. A line goes away when its function gets its own C++.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace units::calls {
using game::u32;
// ---- things in the world
// ---- classes
// ---- effects and sounds
// ---- bombs and shots
// ---- paratroopers
// ---- vehicles, convoys, buildings
// ---- roles
// ---- the player and his screen
// ---- power-ups
// ---- support points, supply
// ---- things that only show an effect, and other small things of a mission
constexpr u32 kMarkTables[] = {::game::exe::vtable::NavPoint, ::game::exe::vtable::TextFN, ::game::exe::vtable::NavPoint2, ::game::exe::vtable::NavPoint3}, kEffectTables[] = {::game::exe::vtable::Entity5B, ::game::exe::vtable::Entity5B2, ::game::exe::vtable::Entity5B3, ::game::exe::vtable::Entity5B4};
// ---- soldiers
constexpr u32 kSoldierTables[] = {::game::exe::vtable::UnitsTable, ::game::exe::vtable::UnitsTable2, ::game::exe::vtable::UnitsTable3};
// ---- events of the scripts
// ---- messages
}  // namespace units::calls
