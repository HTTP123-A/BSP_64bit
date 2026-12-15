// xsave994eb0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave994eb0 {
#pragma pack(push, 1)
struct DownloadManager;
struct Object_3;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct BotCondition;
struct BotTargetCondition;
struct Object_10;
struct Observer;
struct PilotBot;
struct Object_13;
struct ObserverLink;
struct PilotPlan;
struct Plane;
struct Object_17;
struct Bot;
struct EntityPose;
struct Object_20;
struct BotTaskCloseToShip;
struct Object_22;
struct Object_23;
struct VFS;

struct DownloadManager {
    u8 unknown_0[0x4];
    Ref<Object_5> directories20;
    s32 packages2c;
    u8 unknown_C[0x10];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u32 field_20;
    u8 unknown_24[0x8];
    u32 field_2C;
    u8 unknown_30[0x8];
    u8 items_38[32];
};
static_assert(sizeof(DownloadManager) == 0x58);
struct Object_3 {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
    String field_14;
    s32 field_1C;
    String field_20;
    String field_28;
    String field_30;
    u32 field_38;
    s32 field_3C;
    String field_40;
    String field_48;
    String field_50;
};
static_assert(sizeof(Object_3) == 0x58);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 field_12;
    u8 unknown_13[0x1];
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_5 {
    u8 items_0[1];
    u8 unknown_1[0x7];
    u8 items_8[1];
    u8 unknown_9[0x7];
    u8 items_10[1];
    u8 items_11[1];
    u8 items_12[1];
    u8 unknown_13[0x1];
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct BotCondition {
    s32 field_0;
};
static_assert(sizeof(BotCondition) == 0x4);
struct BotTargetCondition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTargetCondition) == 0x4);
struct Object_10 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct PilotBot {
    s32 field_0;
    u8 unknown_4[0x30];
    s32 field_34;
};
static_assert(sizeof(PilotBot) == 0x38);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct PilotPlan {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotPlan) == 0x4);
struct Plane {
    u8 unknown_0[0x72C];
    Ref<Object_17> wheels;
    u8 unknown_730[0x380];
    PilotPlan field_AB0;
};
static_assert(sizeof(Plane) == 0xAB4);
struct Object_17 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_17) == 0x3C);
struct Bot {
    Ref<EntityPose> entityPose_0;
    float field_4;
    u8 field_8;
    u8 unknown_9[0x3];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Bot) == 0x1C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct BotTaskCloseToShip {
    u8 unknown_0[0x310];
    Ref<Object_22> field_310;
    u8 unknown_314[0xE4];
    Ref<s32> field_3F8;
};
static_assert(sizeof(BotTaskCloseToShip) == 0x3FC);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_23) == 0x10);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
