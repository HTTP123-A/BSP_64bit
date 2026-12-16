// xweapons6e4950e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e4950e_calls.h"

namespace game::xweapons6e4950e {
namespace {
// 6E4950
void bomb_platform_fire_message_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadWordBits(bitCursor, &self->entries, 12);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_30, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_3C, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_48, 3, 0, 1, 0x7f7fffff, 32);
}

// 6E7DA0
float CompilerGlue_BulletShot_Adjust_Scale(ProjectileTickableEntity* self) {
    return exe::bullet_weapon_scale(advance(self, -368));
}

// 6E7DB0
float CompilerGlue_BulletShot_Adjust_Speed(ProjectileTickableEntity* self) {
    return exe::Bullet_GetSpeed(advance(self, -368));
}

// 6E7DC0
float CompilerGlue_BulletShot_Adjust_Damage(ProjectileTickableEntity* self) {
    return exe::Bullet_RandomDamageRoll(advance(self, -368));
}

// 6E7DD0
s32 CompilerGlue_BulletShot_Adjust_Velocity(ProjectileTickableEntity* self, s32 arg1) {
    return exe::bullet_velocity(advance(self, -368), arg1);
}

// 6E9B10
void BulletClassCacheSingleton_Destruct(BulletClassCacheSingleton* self) {
    auto* bulletClassCache = &self->field_4;
    exe::BulletClassCache_Resize(bulletClassCache, 0);
    exe::free(bulletClassCache->field_0);
    g_E199A8 = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::bomb_platform_fire_message_read), "auto_weapons", "bomb_platform_fire_message_read", GAME_MEMBER(bomb_platform_fire_message_read)},
    {EXE_ROW(fn::weapons::CompilerGlue_BulletShot_Adjust_Scale), "auto_weapons", "CompilerGlue_BulletShot_Adjust_Scale", GAME_MEMBER(CompilerGlue_BulletShot_Adjust_Scale)},
    {EXE_ROW(fn::weapons::CompilerGlue_BulletShot_Adjust_Speed), "auto_weapons", "CompilerGlue_BulletShot_Adjust_Speed", GAME_MEMBER(CompilerGlue_BulletShot_Adjust_Speed)},
    {EXE_ROW(fn::weapons::CompilerGlue_BulletShot_Adjust_Damage), "auto_weapons", "CompilerGlue_BulletShot_Adjust_Damage", GAME_MEMBER(CompilerGlue_BulletShot_Adjust_Damage)},
    {EXE_ROW(fn::weapons::CompilerGlue_BulletShot_Adjust_Velocity), "auto_weapons", "CompilerGlue_BulletShot_Adjust_Velocity", GAME_MEMBER(CompilerGlue_BulletShot_Adjust_Velocity)},
    {EXE_ROW(fn::weapons::BulletClassCacheSingleton_Destruct), "auto_weapons", "BulletClassCacheSingleton_Destruct", GAME_MEMBER(BulletClassCacheSingleton_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
