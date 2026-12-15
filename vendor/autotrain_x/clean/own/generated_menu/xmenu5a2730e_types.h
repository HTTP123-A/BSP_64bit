// xmenu5a2730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5a2730e {
#pragma pack(push, 1)
struct GeneratedModel;
struct Geometry;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct DrawSection;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct HudMapScreen;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct InputManager;
struct HudMapIcon;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_29;
struct Object_30;
struct HudMapObject;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct GuiWidget;
struct CharacterString;
struct Logic_error_std;
struct Object_44;

struct GeneratedModel {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(GeneratedModel) == 0x8);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_9> field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x20];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
};
static_assert(sizeof(Object_5) == 0x48);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x1AA];
    u16 field_1AA;
    u16 field_1AC;
    u16 field_1AE;
};
static_assert(sizeof(Object_7) == 0x1B0);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_9 {
    u8 items_0[1];
};
static_assert(sizeof(Object_9) == 0x1);
struct Object_11 {
    u16 field_0;
    u16 field_2;
    u8 unknown_4[0x2];
    u32 field_6;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    Ref<s32> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    Ref<s32> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct HudMapScreen {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x26];
    s32 field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0xAC];
    Ref<GuiWidget> guiWidget_E4;
    Ref<GuiWidget> guiWidget_E8;
    u8 unknown_EC[0x408];
    Object_14 field_4F4;
    u8 unknown_4FC[0x4];
    Object_15 field_500;
    u8 unknown_50C[0x4];
    Object_16 field_510;
    u8 unknown_51C[0x4];
    Ref<Object_25> field_520;
    Ref<Object_25> field_524;
    u8 field_528;
    u8 unknown_529[0x3];
    Ref<Object_39> field_52C;
    Ref<Object_39> field_530;
    u8 unknown_534[0x18];
    float field_54C;
    float field_550;
    float field_554;
    float field_558;
    u8 unknown_55C[0x24];
    Ref<Object_26> field_580;
    Ref<Object_26> field_584;
};
static_assert(sizeof(HudMapScreen) == 0x588);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0xC];
    Ref<HudMapIcon> hudMapIcon_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    s32 field_0;
    Ref<Object_18> field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    u8 unknown_0[0x60];
    Ref<Object_21> field_60;
};
static_assert(sizeof(Object_20) == 0x64);
struct Object_21 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x6A];
    u8 field_70;
    u8 unknown_71[0x3];
};
static_assert(sizeof(Object_21) == 0x74);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<InputManager> inputManager_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct InputManager {
    u8 unknown_0[0x35C4];
    float field_35C4;
    u8 unknown_35C8[0x2C];
    float field_35F4;
};
static_assert(sizeof(InputManager) == 0x35F8);
struct HudMapIcon {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    u8 field_8;
    u8 unknown_9[0x17];
    Ref<Object_40> field_20;
    u8 unknown_24[0x4];
    u8 field_28;
    u8 unknown_29[0xE7];
    float field_110;
    u8 unknown_114[0x4];
    s32 field_118;
    s32 field_11C;
};
static_assert(sizeof(HudMapIcon) == 0x120);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    s32 items_0[1];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_29 {
    Ref<Object_35> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    Ref<Object_36> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct HudMapObject {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_31> field_C;
    Ref<Object_32> field_10;
    u8 unknown_14[0x4];
    Ref<Object_33> field_18;
    Ref<Object_34> field_1C;
    Ref<Object_37> field_20;
    Ref<Object_38> field_24;
    u8 unknown_28[0x20];
    Object_29 field_48;
    u8 unknown_50[0x14];
    Object_30 field_64;
    u8 unknown_6C[0x10];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    u8 unknown_88[0x4];
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    u8 unknown_98[0x4];
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    u8 unknown_A8[0x4];
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    u8 unknown_B8[0x4];
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    u8 unknown_C8[0x4];
    s32 field_CC;
    s32 field_D0;
    s32 field_D4;
    u8 unknown_D8[0x4];
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    u8 unknown_E8[0x4];
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    u8 unknown_F8[0x5C];
    s32 field_154;
    s32 field_158;
    s32 field_15C;
    u8 unknown_160[0x4];
    s32 field_164;
    s32 field_168;
    s32 field_16C;
    u8 unknown_170[0x4];
    s32 field_174;
    s32 field_178;
    s32 field_17C;
    u8 unknown_180[0x4];
    s32 field_184;
    s32 field_188;
    s32 field_18C;
    u8 unknown_190[0x4];
    s32 field_194;
    s32 field_198;
    s32 field_19C;
};
static_assert(sizeof(HudMapObject) == 0x1A0);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x3D0];
    Ref<Object_39> field_3D0;
};
static_assert(sizeof(Object_39) == 0x3D4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
#pragma pack(pop)
}
