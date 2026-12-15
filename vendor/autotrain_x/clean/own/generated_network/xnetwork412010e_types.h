// xnetwork412010e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork412010e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Grid;
struct CharacterString;
struct Logic_error_std;
struct SurfaceProbe;
struct HitRecord;
struct Object_9;
struct Object_11;
struct SpatialIndex;
struct Object_14;
struct Object_15;
struct Object_16;
struct WeatherConfig;
struct Object_17;
struct Object_18;
struct Object_19;
struct ScenePropertyBag;
struct BulletClass;
struct SceneProperty;
struct Object_23;
struct Object_24;
struct SceneRecord;
struct Object_27;
struct Color;
struct Object_28;
struct Object_30;
struct HudWarningScreen;
struct Object_32;
struct GameWorld;
struct GuiText;
struct Object_35;
struct Object_36;
struct Object_37;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Grid {
    s32 field_0;
};
static_assert(sizeof(Grid) == 0x4);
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
struct SurfaceProbe {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(SurfaceProbe) == 0xC);
struct HitRecord {
    Ref<Object_32> unit;
};
static_assert(sizeof(HitRecord) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    HitRecord field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_11 {
    u8 unknown_0[0x19F0];
    Ref<GameWorld> gameWorld_19F0;
};
static_assert(sizeof(Object_11) == 0x19F4);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct WeatherConfig {
    s32 nativeVtable00;
    u8 unknown_4[0x28];
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    Object_14 field_38;
    u8 unknown_44[0x18];
    Object_15 field_5C;
    Object_16 field_68;
};
static_assert(sizeof(WeatherConfig) == 0x74);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_19) == 0x1C);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ScenePropertyBag) == 0x8);
struct BulletClass {
    Ref<ScenePropertyBag> scenePropertyBag_0;
    s32 field_4;
};
static_assert(sizeof(BulletClass) == 0x8);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0xCC];
    s32 field_CC;
};
static_assert(sizeof(Object_24) == 0xD0);
struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct Object_27 {
    u8 unknown_0[0xC1C];
    Ref<Object_28> field_C1C;
};
static_assert(sizeof(Object_27) == 0xC20);
struct Color {
    float field_0;
};
static_assert(sizeof(Color) == 0x4);
struct Object_28 {
    s32 field_0;
    float field_4;
    String field_8;
    Color field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_28) == 0x60);
struct Object_30 {
    u8 unknown_0[0xC];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct HudWarningScreen {
    u8 unknown_0[0x20];
    float field_20;
    u8 unknown_24[0x2C];
    Ref<GuiText> guiText_50;
    Ref<Object_35> field_54;
    Ref<Object_36> field_58;
    u8 unknown_5C[0xC];
    Ref<Object_37> sign;
    u8 unknown_6C[0xC];
    float frameSeconds;
};
static_assert(sizeof(HudWarningScreen) == 0x7C);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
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
#pragma pack(pop)
}
