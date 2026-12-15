// xmenu65a550e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu65a550e {
#pragma pack(push, 1)
struct Object_2;
struct HudSupportManager;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct TargetObserver;
struct UnitSlotEntry;
struct Object_19;
struct Object_20;
struct HudSupportManagerScreen;
struct GuiText;
struct GuiWidget;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Observer;
struct Object_30;
struct Object_31;
struct Object_32;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct HudSupportManager {
    u8 unknown_0[0x74];
    float field_74;
    u8 unknown_78[0xE4];
    Object_2 field_15C;
    u8 unknown_168[0x8];
    Ref<GuiText> guiText_170;
    u8 unknown_174[0x18];
    Ref<GuiWidget> guiWidget_18C;
    u8 unknown_190[0x4];
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
    float field_1A4;
    u8 unknown_1A8[0xF8];
    s32 field_2A0;
    u8 unknown_2A4[0x44];
    Ref<Ref<Object_13>> field_2E8;
    u8 unknown_2EC[0x18];
    Ref<Object_6> field_304;
    u8 unknown_308[0x8];
    s32 field_310;
    u8 unknown_314[0x6C];
    Ref<Ref<Object_3>> field_380;
    u8 unknown_384[0x20];
    s32 field_3A4;
};
static_assert(sizeof(HudSupportManager) == 0x3A8);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x8];
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_8 {
    u8 unknown_0[0x44];
    Ref<Object_9> field_44;
};
static_assert(sizeof(Object_8) == 0x48);
struct Object_7 {
    u8 unknown_0[0x72C];
    Object_8 field_72C;
    u8 unknown_774[0xA14];
    Object_8 field_1188;
};
static_assert(sizeof(Object_7) == 0x11D0);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Ref<Object_15>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct UnitSlotEntry {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
    u8 unknown_18[0xC];
    s32 field_24;
    u32 field_28;
    u8 unknown_2C[0x8];
    TargetObserver field_34;
};
static_assert(sizeof(UnitSlotEntry) == 0x38);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct HudSupportManagerScreen {
    u8 unknown_0[0x50];
    Object_19 field_50;
    s32 field_58;
    u8 unknown_5C[0x18];
    float field_74;
    Ref<GuiWidget> guiWidget_78;
    u8 unknown_7C[0xF4];
    Ref<Object_26> field_170;
    u8 unknown_174[0x18];
    Ref<Object_27> field_18C;
    u8 unknown_190[0x8];
    float field_198;
    u8 unknown_19C[0x48];
    u8 field_1E4;
    u8 unknown_1E5[0x3];
    float field_1E8;
    u8 unknown_1EC[0xC];
    Object_14 knownUnits;
    u8 unknown_204[0x4];
    Object_20 field_208;
    u8 unknown_220[0x114];
    s32 field_334;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x338);
struct GuiText {
    u8 unknown_0[0xF0];
    s32 field_F0;
    u8 unknown_F4[0x20];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_24 {
    u8 unknown_0[0x620];
    u8 field_620;
    u8 unknown_621[0x3];
};
static_assert(sizeof(Object_24) == 0x624);
struct Object_25 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x114];
    float field_114;
};
static_assert(sizeof(Object_26) == 0x118);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_30 {
    u8 unknown_0[0x134];
    s32 field_134;
};
static_assert(sizeof(Object_30) == 0x138);
struct Object_31 {
    Ref<Object_19> field_0;
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    Ref<Object_32> field_0;
    u8 unknown_4[0x8];
    Ref<Object_30> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_32) == 0x14);
#pragma pack(pop)
}
