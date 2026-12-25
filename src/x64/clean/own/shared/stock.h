// stock.h - the game's own part of a function that an extension of ours goes round. The extension owns the address and does its extra case; for all the
// rest it calls the C++ of the stock function here, by name (a call by address would come back to the extension).
// Each one is defined beside its C++ and compared with the exe's code in tests/core_twin/cases_named_battle.cpp.
#pragma once
#include "own/shared/game.h"

extern "C" {
extern const x32::Fn stock_00443090;                                       // DeviceClass_ResolveFromLua: vdclass builds the usual ones by a plan
extern const x32::Fn stock_005484F0;                                       // HudWeaponGroupScreen_Update: weapon_groups reads its keys first
extern const x32::Fn stock_007DE1E0;                                       // PlaneActuatorChannel_Step: actuator does the usual numbers
extern const x32::Fn stock_00954210;                                       // Unit_GunAimMessageAcceptsDevice: weapon_groups answers for missile launchers
extern const x32::Fn stock_00959C20;                                       // Unit_ApplyGunAimMessage: weapon_groups fires the missile groups
extern const x32::Fn stock_00A8EA20;                                       // DirectionalShadowOwner_SubmitCascades: less_draws lets the far pictures take turns
}
