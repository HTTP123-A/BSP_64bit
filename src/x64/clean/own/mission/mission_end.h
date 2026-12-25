// mission_end.h - what our own tables keep by the ADDRESS of an object of the mission ends with the object: the heap gives the place to another one
// of the next mission (the same mission again after a restart: often the same place). Called by the game's own teardown, so every way out of a
// mission (won, lost, EXIT, restart, a save loaded) passes here. A new table by class address: give it a forgetClasses() and a line here.
#pragma once
#include "worlds_ended.h"
#include "own/fx/flak_splash.h"
#include "own/weapons/aa/ciws_state.h"
#include "own/weapons/aa/aa_layers_shots.h"
#include "own/weapons/aa/aa_settings.h"
#include "own/weapons/missiles/player_shot.h"
#include "own/ships/damage_model.h"
#include "own/ships/sub_realism.h"
#include "own/weapons/realism.h"
#include "own/weapons/shell_kinds.h"
#include "own/weapons/shell_trails.h"
#include "own/weapons/torpedo_sight.h"

namespace mission_end {
// 4D2B10: the bullet classes and the vehicle classes are gone
inline void forgetClasses() {
    ::aafire::forgetClasses();
    ::aa_layers::known().count.store(0);   // all shot class addresses are gone
    ::damage_model::forgetClasses();
    ::realism::forgetClasses();
    ::shell_kinds::forgetClasses();
    ::shell_trails::forgetClasses();
    ::flak_splash::forgetClasses();
    ::torpedo_sight::forgetClasses();
    classesEnded.fetch_add(1);
}
// 4DA780: the world and every unit in it are gone. Tables inside a .cpp look at worldsEnded
inline void forgetUnits() {
    ::aafire::state().reset();
    ::aafire::ciws::forgetUnits();
    ::shell_kinds::forgetUnits();
    ::realism::forgetUnits();
    ::sub_realism::forgetUnits();
    ::weapons::missile::releaseHold();
    worldsEnded.fetch_add(1);
}
}  // namespace mission_end
