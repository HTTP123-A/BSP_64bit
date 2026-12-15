// xmenu58d9e0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu58d9e0f {
#pragma pack(push, 1)
struct Object_2;
struct MainMenuScreen;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_7;
struct GuiWidget;
struct SizedStoragePool;
struct Object_12;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_16;
struct Object_15;
struct Object_18;
struct Object_17;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_13> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct MainMenuScreen {
    u8 unknown_0[0x70];
    u32 field_70;
    u8 unknown_74[0x1C];
    Object_2 field_90;
    u8 unknown_A0[0x10];
    Object_2 field_B0;
    u8 unknown_C0[0x10];
    Object_2 field_D0;
    u8 unknown_E0[0x10];
    Object_2 field_F0;
    u8 unknown_100[0x14];
    Ref<GuiWidget> guiWidget_114;
    Ref<GuiWidget> guiWidget_118;
    u8 unknown_11C[0x1F4];
    s32 field_310;
    s32 field_314;
    s32 field_318;
    s32 field_31C;
    s32 field_320;
    u8 unknown_324[0xC];
    s32 mapFrame;
};
static_assert(sizeof(MainMenuScreen) == 0x334);
struct Object_3 {
    Ref<GuiWidget> guiWidget_0;
    String field_4;
    String field_C;
    String field_14;
    String field_1C;
    u8 unknown_24[0x4];
    s32 field_28;
    String field_2C;
    String field_34;
    String field_3C;
    String field_44;
    String field_4C;
    String field_54;
    u32 field_5C;
};
static_assert(sizeof(Object_3) == 0x60);
struct Object_5 {
    u8 unknown_0[0x5C];
    Ref<Object_6> field_5C;
};
static_assert(sizeof(Object_5) == 0x60);
struct Object_6 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_7 {
    u8 unknown_0[0x24];
    Object_8 field_24;
};
static_assert(sizeof(Object_7) == 0x30);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_11 {
    u8 unknown_0[0x24];
    Object_12 field_24;
};
static_assert(sizeof(Object_11) == 0x30);
struct Object_13 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_15 {
    u8 unknown_0[0x24];
    Object_16 field_24;
};
static_assert(sizeof(Object_15) == 0x30);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_17 {
    u8 unknown_0[0x24];
    Object_18 field_24;
};
static_assert(sizeof(Object_17) == 0x30);
#pragma pack(pop)
}
