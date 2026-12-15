// xmenu638b20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu638b20e {
#pragma pack(push, 1)
struct HudMarker;
struct Object_2;
struct Object_3;
struct Object_4;
struct HudColourIconSet;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct EntityPose;
struct Vector3;
struct UnitInstance;
struct HudNameMarker;
struct Object_15;
struct HudBefogoMarker;
struct Object_17;
struct GuiWidget;
struct HudMarkersScreen;
struct GuiManager;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct CharacterString;
struct Logic_error_std;
struct Camera;

struct HudMarker {
    u8 unknown_0[0x20];
    Ref<Vec3> field_20;
    Ref<Vec3> field_24;
};
static_assert(sizeof(HudMarker) == 0x28);
struct Object_2 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    float field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x19FC];
    Ref<Camera> camera_19FC;
};
static_assert(sizeof(Object_3) == 0x1A00);
struct Object_4 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_4) == 0x10);
struct HudColourIconSet {
    s32 vtable;
    Ref<Object_6> yellow;
    Ref<Object_7> white;
    Ref<Object_8> coffee;
    Ref<Object_10> blue;
    Ref<Object_9> red;
};
static_assert(sizeof(HudColourIconSet) == 0x18);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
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
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct UnitInstance {
    u8 unknown_0[0x44C];
    float field_44C;
    u8 unknown_450[0x40];
    float field_490;
    u8 unknown_494[0x8];
    float field_49C;
};
static_assert(sizeof(UnitInstance) == 0x4A0);
struct HudNameMarker {
    s32 field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(HudNameMarker) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct HudBefogoMarker {
    s32 field_0;
    Ref<Object_17> field_4;
};
static_assert(sizeof(HudBefogoMarker) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct HudMarkersScreen {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    float heading;
    float field_30;
    u8 unknown_34[0x1C];
    Ref<Object_22> field_50;
    Ref<Object_22> field_54;
    u8 unknown_58[0x8];
    s32 field_60;
    s32 field_64;
    u8 unknown_68[0x8];
    s32 field_70;
    s32 field_74;
    u8 unknown_78[0x4];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    u8 unknown_88[0x4];
    s32 field_8C;
    u8 unknown_90[0x4];
    s32 field_94;
    s32 field_98;
};
static_assert(sizeof(HudMarkersScreen) == 0x9C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_22 {
    s32 items_0[1];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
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
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
#pragma pack(pop)
}
