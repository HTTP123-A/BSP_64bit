// xmenu6d1f50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu6d1f50e {
#pragma pack(push, 1)
struct Object_1;
struct Out_of_range_std;
struct MarkerManager;
struct Object_4;
struct Object_5;
struct GuiElement;
struct Object_7;
struct Object_8;
struct UnitDebugInspector;
struct Object_10;
struct Vtable_CFB978;
struct Unit;
struct Object_13;
struct Object_14;
struct MissionNarrative;

struct Object_1 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Out_of_range_std) == 0x8);
struct MarkerManager {
    u8 unknown_0[0x2C];
    Out_of_range_std guiHighlights;
    u8 unknown_34[0x4];
    Out_of_range_std recursiveGuiHighlights;
    u8 unknown_40[0x4];
    Out_of_range_std tintedHighlights;
};
static_assert(sizeof(MarkerManager) == 0x4C);
struct Object_4 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x64C];
    float field_64C;
};
static_assert(sizeof(Object_5) == 0x650);
struct GuiElement {
    u8 unknown_0[0x94];
    float field_94;
};
static_assert(sizeof(GuiElement) == 0x98);
struct Object_7 {
    Ref<Out_of_range_std> out_of_range_std_0;
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    Ref<Out_of_range_std> out_of_range_std_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct UnitDebugInspector {
    float field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    Ref<s32> field_20;
};
static_assert(sizeof(UnitDebugInspector) == 0x24);
struct Object_10 {
    u8 unknown_0[0x44];
    Ref<Object_10> field_44;
    Ref<Object_10> field_48;
    u8 unknown_4C[0x2FC];
    s32 field_348;
    s32 field_34C;
};
static_assert(sizeof(Object_10) == 0x350);
struct Vtable_CFB978 {
    s32 field_0;
};
static_assert(sizeof(Vtable_CFB978) == 0x4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x1CC];
    u32 field_1CC;
};
static_assert(sizeof(Object_14) == 0x1D0);
struct MissionNarrative {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x4];
    u8 field_14;
    u8 unknown_15[0x27];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(MissionNarrative) == 0x40);
#pragma pack(pop)
}
