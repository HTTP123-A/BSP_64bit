// mission_end.h - the one place that says "this mission is over". A list of ours that holds objects of the running mission (a counted user on an
// effect, an address that is read later) registers here and lets go of them; nobody finds out by the mission clock going back any more: the first
// frame of the next mission has read the old objects by then (crash of 25.12, BSM 6 -> BSM 7: 27 smoke puffs of fire_fx in the effects' job list).
// Called by Game_DestroyWorld (4D2BB0, src/game/world/game_world/src/gw_game32.cpp), the exe's one way out of a mission: next mission, menu, restart, a loaded save.
//   worldStands   before anything is taken apart: every object can still be used (users are let go here)
//   worldIsGone   (may be null) after it: only addresses are forgotten here, the game is through with them
// The job threads are idle then and only the main thread runs the game. Register from a static initializer: the calls are in no particular order.
#pragma once
namespace game::mission_end {
void add(const char* name, void (*worldStands)(), void (*worldIsGone)() = nullptr);
struct Registered {
    Registered(const char* name, void (*worldStands)(), void (*worldIsGone)() = nullptr) { add(name, worldStands, worldIsGone); }
};
}  // namespace game::mission_end
