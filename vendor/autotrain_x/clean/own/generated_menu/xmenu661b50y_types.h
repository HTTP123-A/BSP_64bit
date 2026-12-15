// xmenu661b50y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu661b50y {
#pragma pack(push, 1)
struct Object_2;
struct HudSupportManager;
struct GuiWidget;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct SizedStoragePool;
struct Object_11;
struct InputSettings;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct TaggedValue;
struct BSP;
struct Object_19;
struct Object_20;
struct Object_22;
struct Object_21;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;

struct Object_2 {
    Ref<Object_6> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct HudSupportManager {
    u8 unknown_0[0xAC];
    Ref<GuiWidget> guiWidget_AC;
    u8 unknown_B0[0x8];
    Ref<GuiWidget> guiWidget_B8;
    Object_2 field_BC;
    u8 unknown_C4[0x34];
    Ref<Object_27> field_F8;
    Ref<Object_28> field_FC;
    u8 unknown_100[0x48];
    Ref<GuiWidget> guiWidget_148;
    Ref<Object_29> field_14C;
    u8 unknown_150[0x4];
    u8 field_154;
    u8 unknown_155[0x14F];
    float field_2A4;
    float field_2A8;
    u8 unknown_2AC[0x10];
    float field_2BC;
    u8 unknown_2C0[0x1];
    u8 field_2C1;
    u8 unknown_2C2[0x2];
    s32 field_2C4;
    u8 unknown_2C8[0x11C];
    Ref<Ref<Object_7>> field_3E4;
};
static_assert(sizeof(HudSupportManager) == 0x3E8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x10];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct InputSettings {
    u8 unknown_0[0x8];
    Object_11 field_8;
};
static_assert(sizeof(InputSettings) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<void> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_11> field_0;
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct TaggedValue {
    s32 tag;
    u8 value;
    u8 unknown_5[0x3];
};
static_assert(sizeof(TaggedValue) == 0x8);
struct BSP {
    Ref<Object_22> model;
    Ref<Object_26> order;
};
static_assert(sizeof(BSP) == 0x8);
struct Object_19 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0xB];
    Ref<Object_21> field_10;
    u8 unknown_14[0x4];
    Ref<Object_23> field_18;
    u8 unknown_1C[0x4];
    Ref<Object_26> field_20;
};
static_assert(sizeof(Object_19) == 0x24);
struct Object_20 {
    Ref<Object_24> field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_21 {
    Ref<Object_21> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    u32 field_20;
    Ref<Object_23> field_24;
    u8 unknown_28[0x10];
    Object_22 field_38;
    u8 unknown_40[0x40];
    u32 field_80;
};
static_assert(sizeof(Object_21) == 0x84);
struct Object_23 {
    Ref<Object_23> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct Object_24 {
    u8 unknown_0[0x8];
    Ref<u32> field_8;
    u32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    float field_14;
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
#pragma pack(pop)
}
