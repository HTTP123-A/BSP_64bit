// xplanes666dc0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes666dc0f {
#pragma pack(push, 1)
struct SizedStoragePool;
struct Length_error_std;
struct HudSupportManager;
struct Object_5;
struct GuiIcon;
struct GuiWidget;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct DeviceClass;

struct SizedStoragePool {
    u8 unknown_0[0x3];
    Ref<char> field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(SizedStoragePool) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x1];
    u8 items_1[7];
};
static_assert(sizeof(Length_error_std) == 0x8);
struct HudSupportManager {
    u8 unknown_0[0x108];
    Ref<GuiWidget> guiWidget_108[21];
    Length_error_std field_15C;
    u8 unknown_164[0x12C];
    float field_290;
    float field_294;
    u8 unknown_298[0x8];
    Ref<Object_8> field_2A0;
    u8 unknown_2A4[0x70];
    s32 field_314;
    u8 unknown_318[0x1C];
    s32 field_334;
};
static_assert(sizeof(HudSupportManager) == 0x338);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct GuiIcon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiIcon) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x74];
    Ref<Object_13> field_74;
};
static_assert(sizeof(Object_10) == 0x78);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x34];
    Ref<Object_14> field_34;
};
static_assert(sizeof(Object_13) == 0x38);
struct Object_14 {
    u8 unknown_0[0x78];
    s32 field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
};
static_assert(sizeof(Object_14) == 0x90);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x8];
    Ref<Object_17> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x8];
    Ref<Object_20> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x8];
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct DeviceClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClass) == 0x4);
#pragma pack(pop)
}
