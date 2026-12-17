#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_drop_kamikaze_update {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotApproachDropKamikaze;
struct Object_3;
struct Object_4;
struct WeaponController;

struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachDropKamikaze {
    u8 unknown_0[0x4];
    Ref<WeaponController> roundsPending2c;
    u8 unknown_8[0x4];
    Ref<Object_4> field_C;
    u8 unknown_10[0x20];
    BotApproachTargetRef field_30;
    u8 unknown_34[0x14];
    s32 field_48;
    u8 unknown_4C[0x5C];
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    u8 unknown_BC[0x4];
    u8 field_C0;
    u8 field_C1;
    u8 unknown_C2[0x2];
};
static_assert(sizeof(BotApproachDropKamikaze) == 0xC4);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2E];
    float field_398;
    u8 unknown_39C[0x34];
    Ref<WeaponController> weaponController_3D0;
};
static_assert(sizeof(Object_4) == 0x3D4);
struct WeaponController {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(WeaponController) == 0x108);
#pragma pack(pop)
}
