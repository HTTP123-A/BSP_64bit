// xmenu5c0f20f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5c0f20f {
#pragma pack(push, 1)
struct HudMinimapIconMap;
struct Object_3;
struct HudMinimapScreen;
struct Object_4;
struct Vector3f;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct GuiWidget;
struct CommandBuilding;
struct GlobalConfig;
struct Object_14;
struct Object_16;
struct Object_17;
struct EntityPose;
struct Object_18;
struct Object_19;
struct Transform;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Vector4;
struct Object_27;
struct Object_28;
struct Object_29;
struct MapPingList;
struct Object_31;
struct HudMinimapIconEntry;
struct BSP;
struct Object_34;
struct Object_35;
struct Object_36;

struct HudMinimapIconMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMinimapIconMap) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    Ref<Object_31> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct HudMinimapScreen {
    u8 unknown_0[0x8];
    u32 observer;
    u8 unknown_C[0x14];
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x1C];
    Ref<Object_22> field_48;
    Ref<Object_21> field_4C;
    Ref<Object_34> field_50;
    Ref<Object_8> field_54;
    Ref<Object_9> field_58;
    Ref<Object_10> field_5C;
    Ref<Object_7> field_60;
    u8 unknown_64[0x90];
    Ref<CommandBuilding> nearbyCapturePoint;
    HudMinimapIconMap markers;
    s32 field_FC;
    u8 unknown_100[0x4];
    Object_3 pools;
    u8 unknown_114[0x40];
    s32 lastUsed;
    s32 field_158;
    s32 field_15C;
    s32 field_160;
    s32 field_164;
    u8 unknown_168[0x1];
    u8 field_169;
    u8 unknown_16A[0x2];
    float field_16C;
    u8 unknown_170[0x8];
    float field_178;
    float field_17C;
    u8 unknown_180[0x24];
    Ref<GuiWidget> guiWidget_1A4;
    Ref<GuiWidget> guiWidget_1A8;
    Ref<GuiWidget> guiWidget_1AC;
};
static_assert(sizeof(HudMinimapScreen) == 0x1B0);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u8 unknown_20[0x3];
    u8 field_23;
    s32 field_24;
};
static_assert(sizeof(Object_4) == 0x28);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_5 {
    float field_0;
    s32 field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    s32 field_24;
    float field_28;
    s32 field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    Vector3f field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    u32 field_AC;
};
static_assert(sizeof(Object_5) == 0xB0);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct CommandBuilding {
    u8 unknown_0[0x7AC];
    s32 field_7AC;
};
static_assert(sizeof(CommandBuilding) == 0x7B0);
struct GlobalConfig {
    float field_0;
    float lookSensitivity;
    float field_8;
    u8 unknown_C[0x18C0];
    Ref<Object_35> items_18CC[1];
    u8 unknown_18D0[0x1C];
    Ref<GlobalConfig> globalConfig_18EC;
    u8 unknown_18F0[0x10C];
    Ref<Transform> transform_19FC;
    u8 unknown_1A00[0x7A4];
    s32 items_21A4[1];
    u8 unknown_21A8[0x20];
    Ref<MapPingList> mapPingList_21C8;
};
static_assert(sizeof(GlobalConfig) == 0x21CC);
struct Object_14 {
    u8 unknown_0[0x6C];
    float field_6C;
    float field_70;
};
static_assert(sizeof(Object_14) == 0x74);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct EntityPose {
    u32 table;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    u8 unknown_1C[0x4];
    Object_16 field_20;
    u8 unknown_28[0x2C];
    s32 field_54;
    u8 unknown_58[0x4];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x67];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xE0];
    u8 items_1E8[1];
    u8 unknown_1E9[0xF];
    u8 items_1F8[1];
    u8 unknown_1F9[0x7DB];
    s32 field_9D4;
};
static_assert(sizeof(EntityPose) == 0x9D8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_19> field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xB3];
    float field_110;
    u8 unknown_114[0x4];
    float field_118;
    u8 unknown_11C[0x4];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(Object_25) == 0x5C);
struct Vector4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector4) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<GuiWidget> guiWidget_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x44];
    s32 field_44;
    u8 unknown_48[0x8];
    s32 field_50;
};
static_assert(sizeof(Object_29) == 0x54);
struct MapPingList {
    u8 unknown_0[0x4];
    EntityPose field_4;
};
static_assert(sizeof(MapPingList) == 0x9DC);
struct Object_31 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct HudMinimapIconEntry {
    u8 unknown_0[0x4];
    Ref<GuiWidget> entity;
};
static_assert(sizeof(HudMinimapIconEntry) == 0x8);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 unknown_2C[0x4];
    Ref<Object_36> field_30;
};
static_assert(sizeof(Object_35) == 0x34);
struct Object_36 {
    u8 unknown_0[0xE0C];
    s32 field_E0C;
};
static_assert(sizeof(Object_36) == 0xE10);
#pragma pack(pop)
}
