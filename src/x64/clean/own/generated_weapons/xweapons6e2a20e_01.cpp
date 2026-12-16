// xweapons6e2a20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e2a20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons6e2a20e {
namespace {
// 6E2A20
void BombProjectile_Destruct(BombProjectile* self) {
    auto* projectileShot = &self->field_310;
    auto* unitTickElement = &self->field_3E4;
    self->field_0 = kTable_BombProjectile;
    self->field_10 = kTable_BombProjectile_;
    self->field_24 = kTable_BombProjectile__;
    self->field_170 = kTable_BombProjectile___;
    self->field_1E4 = kTable_BombProjectile____;
    projectileShot->field_0 = kText_p_n;
    unitTickElement->field_0 = kText_P_n;
    exe::UnitTickElement_Destruct(unitTickElement);
    exe::ProjectileShot_Destruct(projectileShot);
    exe::UnitOwnerEntity_Destruct(self);
}

// 6E35A0
void Gun_SetupFromDescriptor(MMultipleBombPlatform* self) {
    exe::Gun_SetupFromDescriptor(self);
}

// 6E3AD0
void bomb_platform_reload_message_write(GunFireMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_20, 6);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BombProjectile_Destruct), "auto_weapons", "BombProjectile_Destruct", GAME_MEMBER(BombProjectile_Destruct)},
    {EXE_ROW(fn::weapons::Gun_SetupFromDescriptor), "auto_weapons", "Gun_SetupFromDescriptor", GAME_MEMBER(Gun_SetupFromDescriptor)},
    {EXE_ROW(fn::weapons::bomb_platform_reload_message_write), "auto_weapons", "bomb_platform_reload_message_write", GAME_MEMBER(bomb_platform_reload_message_write)},
};
extern "C" const x32::Fn k3a_006E2A20 = GAME_MEMBER(BombProjectile_Destruct); extern "C" void k3_006E2A20(x32::Cpu& c) { k3a_006E2A20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
