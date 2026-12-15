// xmenu65d220e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu65d220e {
#pragma pack(push, 1)
struct Object_2;
struct HudSupportManager;
struct GuiWidget;
struct SizedStoragePool;
struct Object_7;
struct HudSupportManagerScreen;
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
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;

struct Object_2 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
    u8 unknown_8[0x8];
    Ref<GuiWidget> guiWidget_10;
    u8 unknown_14[0xC];
    Ref<GuiWidget> guiWidget_20;
    u8 unknown_24[0xC];
    Ref<GuiWidget> guiWidget_30;
    u8 unknown_34[0xC];
    Ref<GuiWidget> guiWidget_40;
    u8 unknown_44[0x28];
    Ref<GuiWidget> guiWidget_6C;
    u8 unknown_70[0xC];
    Ref<GuiWidget> guiWidget_7C;
};
static_assert(sizeof(Object_2) == 0x80);
struct HudSupportManager {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
    u8 unknown_C[0x90];
    Object_2 field_9C;
    u8 unknown_11C[0x1C];
    Ref<GuiWidget> guiWidget_138;
    u8 unknown_13C[0xC];
    float field_148;
    float field_14C;
    u8 unknown_150[0x4];
    u8 field_154;
    u8 unknown_155[0xB];
    float field_160;
    u32 field_164;
    u8 unknown_168[0x14];
    s32 field_17C;
    u8 field_180;
    u8 field_181;
    u8 unknown_182[0x2];
    float field_184;
    u8 unknown_188[0x2C];
    s32 field_1B4;
    s32 field_1B8;
    u8 unknown_1BC[0xC];
    s32 field_1C8;
    u8 unknown_1CC[0xD8];
    float field_2A4;
    float field_2A8;
    u8 unknown_2AC[0x88];
    u32 field_334;
    u8 unknown_338[0x6C];
    Ref<Object_32> field_3A4;
};
static_assert(sizeof(HudSupportManager) == 0x3A8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_7 {
    Ref<Object_33> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct HudSupportManagerScreen {
    u8 unknown_0[0x4C];
    s32 field_4C;
    u8 unknown_50[0x8];
    s32 field_58;
    s32 field_5C;
    u8 unknown_60[0x4C];
    Ref<GuiWidget> section;
    Ref<GuiWidget> guiWidget_B0;
    Ref<GuiWidget> guiWidget_B4;
    Ref<GuiWidget> guiWidget_B8;
    u8 icon[160];
    HudSupportManager field_15C;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x504);
struct Object_8 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    float field_0;
    Ref<Object_11> field_4;
    u8 unknown_8[0x8];
    u32 field_10;
    u8 unknown_14[0xC];
    u32 field_20;
    u8 unknown_24[0xC];
    u32 field_30;
};
static_assert(sizeof(Object_10) == 0x34);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_12> field_4;
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x8];
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0x4];
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    Ref<Object_26> field_0;
    Ref<Object_26> field_4;
    Ref<Object_26> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_27 {
    Ref<Object_24> field_0;
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    Ref<Object_30> field_0;
    Ref<Object_30> field_4;
    Ref<Object_30> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_30) == 0x18);
struct Object_31 {
    Ref<Object_28> field_0;
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
#pragma pack(pop)
}
