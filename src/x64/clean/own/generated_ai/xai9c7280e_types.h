// xai9c7280e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9c7280e {
#pragma pack(push, 1)
struct FollowObserverMember;
struct DebugDraw;
struct BotTaskDiveBomb;
struct BotStateDiveBombTurnDown;
struct BotStateDiveBombAimGlide;
struct Object_6;
struct Object_7;
struct Object_8;
struct BotStateDiveBombGoAway;
struct Object_10;
struct Object_11;
struct EntityPose;
struct Object_13;
struct WeaponDirector;
struct CommandTarget;
struct WeaponController;

struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct DebugDraw {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DebugDraw) == 0x4);
struct BotTaskDiveBomb {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
    u8 unknown_1C[0x3DC];
    Ref<s32> field_3F8;
    u8 unknown_3FC[0x8];
    Ref<Object_13> field_404;
    u8 unknown_408[0x38];
    s32 field_440;
    u8 unknown_444[0x78];
    float field_4BC;
    u8 unknown_4C0[0x10];
    DebugDraw field_4D0;
    u8 unknown_4D4[0xF0];
    u32 field_5C4;
    u8 unknown_5C8[0x9C];
    u32 field_664;
    u8 unknown_668[0x9C];
    u32 field_704;
    u8 unknown_708[0x2C];
    u32 field_734;
    u8 unknown_738[0x1C];
    u32 field_754;
    u8 unknown_758[0x20];
    u32 field_778;
    u8 unknown_77C[0x20];
    u32 field_79C;
    u8 unknown_7A0[0x1C];
    u32 field_7BC;
};
static_assert(sizeof(BotTaskDiveBomb) == 0x7C0);
struct BotStateDiveBombTurnDown {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    u8 unknown_8[0x10];
    float field_18;
};
static_assert(sizeof(BotStateDiveBombTurnDown) == 0x1C);
struct BotStateDiveBombAimGlide {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(BotStateDiveBombAimGlide) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<WeaponController> weaponController_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0xC64];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(Object_8) == 0xC6C);
struct BotStateDiveBombGoAway {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    u8 unknown_8[0x18];
    float field_20;
};
static_assert(sizeof(BotStateDiveBombGoAway) == 0x24);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Object_11> field_C;
    u8 unknown_10[0x40];
    float field_50;
    u8 unknown_54[0x58];
    float field_AC;
    u8 unknown_B0[0xC];
    float field_BC;
    u8 unknown_C0[0x11];
    u8 field_D1;
    u8 unknown_D2[0x2];
};
static_assert(sizeof(Object_10) == 0xD4);
struct Object_11 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2E];
    float field_398;
};
static_assert(sizeof(Object_11) == 0x39C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
};
static_assert(sizeof(EntityPose) == 0x104);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct WeaponController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponController) == 0x4);
#pragma pack(pop)
}
