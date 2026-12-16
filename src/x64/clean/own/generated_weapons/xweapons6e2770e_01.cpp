// xweapons6e2770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e2770e_calls.h"

namespace game::xweapons6e2770e {
namespace {
// 6E2770
BombProjectile* function_6E2770(BombProjectile* self, u32 arg1) {
    auto* bombProjectile = advance(self, -784);
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 6E2780
BombProjectile* function_6E2780(BombProjectile* self, u32 arg1) {
    auto* bombProjectile = advance(self, -16);
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 6E2950
float CompilerGlue_BombShot_Adjust_Damage(DepthChargeProjectile* self) {
    return exe::WeaponEntity_HullDamageBase(advance(self, -784));
}

// 6E2960
s32 CompilerGlue_BombShot_Adjust_Velocity(DepthChargeProjectile* self, s32 arg1) {
    return exe::BombProjectile_GetVelocity(advance(self, -784), arg1);
}

// 6E2970
float CompilerGlue_BombShot_Adjust_Scale(DepthChargeProjectile* self) {
    return exe::WeaponEntity_WeaponScale(advance(self, -784));
}

// 6E2980
float CompilerGlue_BombShot_Adjust_Speed(DepthChargeProjectile* self) {
    return exe::BombProjectile_GetSpeed(advance(self, -784));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_6E2770), "auto_weapons", "function_6E2770", GAME_MEMBER(function_6E2770)},
    {EXE_ROW(fn::weapons::function_6E2780), "auto_weapons", "function_6E2780", GAME_MEMBER(function_6E2780)},
    {EXE_ROW(fn::weapons::CompilerGlue_BombShot_Adjust_Damage), "auto_weapons", "CompilerGlue_BombShot_Adjust_Damage", GAME_MEMBER(CompilerGlue_BombShot_Adjust_Damage)},
    {EXE_ROW(fn::weapons::CompilerGlue_BombShot_Adjust_Velocity), "auto_weapons", "CompilerGlue_BombShot_Adjust_Velocity", GAME_MEMBER(CompilerGlue_BombShot_Adjust_Velocity)},
    {EXE_ROW(fn::weapons::CompilerGlue_BombShot_Adjust_Scale), "auto_weapons", "CompilerGlue_BombShot_Adjust_Scale", GAME_MEMBER(CompilerGlue_BombShot_Adjust_Scale)},
    {EXE_ROW(fn::weapons::CompilerGlue_BombShot_Adjust_Speed), "auto_weapons", "CompilerGlue_BombShot_Adjust_Speed", GAME_MEMBER(CompilerGlue_BombShot_Adjust_Speed)},
};
const bool installed = install(rows);
}  // namespace
}
