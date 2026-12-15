// xmenu610070f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu610070f {
#pragma pack(push, 1)
struct Object_2;
struct HudScoringScreen;
struct GuiListbox;
struct Object_5;
struct SizedStoragePool;
struct Object_7;
struct Object_8;
struct GuiWidget;
struct GuiText;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<SizedStoragePool> sizedStoragePool_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct HudScoringScreen {
    u8 vtable[28];
    Object_2 field_1C;
    u8 unknown_28[0x8];
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0x4];
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
};
static_assert(sizeof(HudScoringScreen) == 0x44);
struct GuiListbox {
    u8 unknown_0[0x104];
    s32 rowCount;
    u8 unknown_108[0x24];
    float field_12C;
    float field_130;
    float field_134;
};
static_assert(sizeof(GuiListbox) == 0x138);
struct Object_5 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1A4];
    u8 field_218C;
    u8 unknown_218D[0x13];
    Ref<Object_8> field_21A0;
};
static_assert(sizeof(Object_5) == 0x21A4);
struct SizedStoragePool {
    u8 config[1];
    u8 unknown_1[0x7];
    u8 items_8[1];
    u8 unknown_9[0xB];
    u8 system[1];
    u8 unknown_15[0x3];
};
static_assert(sizeof(SizedStoragePool) == 0x18);
struct Object_7 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x28];
    u32 field_58;
    u8 unknown_5C[0x1C];
    u32 field_78;
};
static_assert(sizeof(Object_7) == 0x7C);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct GuiWidget {
    u8 unknown_0[0xD8];
    s32 field_D8;
};
static_assert(sizeof(GuiWidget) == 0xDC);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
#pragma pack(pop)
}
