// xmenu5b9d40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5b9d40e {
#pragma pack(push, 1)
struct VoiceSlot;
struct OwnedObjectList;
struct Object_4;
struct EffectSoundSamples;
struct Unknown;
struct GuiManager;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct HudMinimapIconEntry;
struct Object_15;
struct HudMinimapMarker;
struct Object_17;
struct HudMinimapScreen;
struct GuiWidget;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct CharacterString;
struct Logic_error_std;
struct Length_error_std;
struct Object_29;
struct Object_30;
struct SoundSampleCache;

struct VoiceSlot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceSlot) == 0x4);
struct OwnedObjectList {
    s32 field_0;
};
static_assert(sizeof(OwnedObjectList) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct EffectSoundSamples {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(EffectSoundSamples) == 0xC);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x4];
    VoiceSlot field_8;
    u8 unknown_C[0x14];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x28];
    OwnedObjectList field_54;
    s32 field_58;
    s32 field_5C;
    u8 unknown_60[0x4];
    Object_4 field_64;
    u8 unknown_70[0x24];
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    EffectSoundSamples field_A0;
    u8 unknown_AC[0x20];
    String field_CC;
    u8 unknown_D4[0xC];
    String field_E0;
};
static_assert(sizeof(Unknown) == 0xE8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_9) == 0x34);
struct Object_10 {
    Ref<Object_11> field_0;
    Ref<Unknown> unknown_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_13> field_4;
    Ref<u32> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_13) == 0x18);
struct HudMinimapIconEntry {
    s32 vtable;
    u8 unknown_4[0x4];
    Ref<Object_15> widget;
};
static_assert(sizeof(HudMinimapIconEntry) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct HudMinimapMarker {
    s32 vtable;
    Ref<Object_17> widget;
};
static_assert(sizeof(HudMinimapMarker) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct HudMinimapScreen {
    u8 unknown_0[0x1C];
    Ref<GuiWidget> guiWidget_1C;
    u8 unknown_20[0x28];
    Ref<GuiWidget> guiWidget_48;
    Ref<GuiWidget> guiWidget_4C;
    u8 unknown_50[0x1C];
    Ref<GuiWidget> templateKind6;
    Ref<GuiWidget> templateKind15;
    Ref<GuiWidget> templateKind8;
    Ref<GuiWidget> templateOther;
    Ref<GuiWidget> templateNoUnit;
    s32 colourSide1;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 colourSide0;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    s32 colourSide2;
    s32 field_C4;
    s32 field_C8;
    s32 field_CC;
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    u8 unknown_E0[0x10];
    Ref<GuiWidget> iconLayer;
};
static_assert(sizeof(HudMinimapScreen) == 0xF4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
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
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_29 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_13> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
