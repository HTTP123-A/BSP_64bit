#pragma once
#include "../auto/auto_support.h"

namespace game::h65bf00 {
#pragma pack(push, 1)
struct Object_2;
struct HudSupportManagerScreen;
struct Object_3;
struct Object_4;
struct UnitSlotEntry;
struct GuiWidget;
struct Object_8;
struct Object_7;
struct Object_9;
struct AirOpsSlotRecord;
struct Object_10;
struct EntityPose;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct Object_18;
struct Object_20;
struct Game;

struct Object_2 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x64];
    Ref<GuiWidget> guiWidget_6C;
    u8 unknown_70[0xB4];
    float field_124;
    u8 unknown_128[0x10];
    s32 field_138;
    u8 unknown_13C[0xA0];
    u32 field_1DC;
    u8 unknown_1E0[0x28];
    s32 field_208;
    u8 unknown_20C[0x14];
    u8 field_220;
    u8 field_221;
    u8 unknown_222[0x15A];
    s32 field_37C;
};
static_assert(sizeof(Object_2) == 0x380);
struct HudSupportManagerScreen {
    u8 unknown_0[0x5C];
    s32 field_5C;
    u8 unknown_60[0x8];
    Ref<Object_10> field_68;
    u8 items_6C[80];
    Object_2 icon;
    s32 field_43C;
    s32 field_440;
    s32 field_444;
    s32 field_448;
    s32 field_44C;
    s32 field_450;
    s32 field_454;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x458);
struct Object_3 {
    float field_0;
    float field_4;
    s32 field_8;
    Ref<Object_20> field_C;
    u8 unknown_10[0x3C];
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(Object_3) == 0x54);
struct Object_4 {
    s32 items_0[2];
    u8 unknown_8[0x8];
    Ref<Object_10> field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct UnitSlotEntry {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x28];
    Ref<EntityPose> entityPose_30;
};
static_assert(sizeof(UnitSlotEntry) == 0x34);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<EntityPose> entityPose_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_7 {
    float field_0;
    float field_4;
    Object_8 field_8;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_9 {
    u32 table;
};
static_assert(sizeof(Object_9) == 0x4);
struct AirOpsSlotRecord {
    u8 unknown_0[0x28];
    Ref<EntityPose> entityPose_28;
    s32 field_2C;
};
static_assert(sizeof(AirOpsSlotRecord) == 0x30);
struct Object_10 {
    u8 items_0[1];
    u8 unknown_1[0x33];
    s32 field_34;
    u8 unknown_38[0x14];
    s32 field_4C;
    u8 unknown_50[0x38];
    s32 field_88;
};
static_assert(sizeof(Object_10) == 0x8C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x6C];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(EntityPose) == 0x178);
struct Object_13 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x8];
    Ref<Object_18> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x72C];
    Object_3 field_72C;
    u8 unknown_780[0xA08];
    Object_3 field_1188;
};
static_assert(sizeof(Object_17) == 0x11DC);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_18 {
    u8 unknown_0[0x790];
    Object_19 field_790;
};
static_assert(sizeof(Object_18) == 0x79C);
struct Object_20 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_20) == 0x1C);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
