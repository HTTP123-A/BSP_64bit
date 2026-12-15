// xai9d31b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9d31b0e {
#pragma pack(push, 1)
struct BotStateTorpedoAim;
struct Object_2;
struct BotApproachTorpedo;
struct BotStateRegistry;
struct BotStateFollow;
struct BotTaskTorpedo;
struct Object_7;
struct WeaponDirector;
struct EntityPose;
struct CommandTarget;
struct Object_11;
struct DebugDraw;
struct Unit;
struct Object_14;
struct Object_15;

struct BotStateTorpedoAim {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    u8 unknown_8[0x24];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(BotStateTorpedoAim) == 0x30);
struct Object_2 {
    u8 unknown_0[0x132];
    u8 field_132;
    u8 unknown_133[0x1];
};
static_assert(sizeof(Object_2) == 0x134);
struct BotApproachTorpedo {
    Ref<s32> field_0;
};
static_assert(sizeof(BotApproachTorpedo) == 0x4);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotTaskTorpedo {
    u8 unknown_0[0x310];
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE4];
    BotApproachTorpedo field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<Object_7> field_404;
    u8 unknown_408[0x20];
    u8 items_428[264];
    BotStateRegistry field_530;
    u8 unknown_534[0x4C];
    BotStateFollow field_580;
    u8 unknown_584[0x94];
    BotStateFollow field_618;
    u8 unknown_61C[0x98];
    BotStateFollow field_6B4;
    u8 unknown_6B8[0x20];
    BotStateFollow field_6D8;
    u8 unknown_6DC[0x34];
    BotStateFollow field_710;
    u8 unknown_714[0x2C];
    BotStateFollow field_740;
    u8 unknown_744[0x94];
    float field_7D8;
};
static_assert(sizeof(BotTaskTorpedo) == 0x7DC);
struct Object_7 {
    u8 unknown_0[0x370];
    s32 field_370;
};
static_assert(sizeof(Object_7) == 0x374);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
};
static_assert(sizeof(DebugDraw) == 0x34);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
};
static_assert(sizeof(Unit) == 0x108);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    u8 field_0;
};
static_assert(sizeof(Object_15) == 0x1);
#pragma pack(pop)
}
