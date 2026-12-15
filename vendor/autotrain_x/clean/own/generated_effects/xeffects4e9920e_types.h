// xeffects4e9920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects4e9920e {
#pragma pack(push, 1)
struct SceneCloud;
struct SceneProperty;
struct SceneEntity;
struct Object_5;
struct SceneRecord;
struct Color;
struct Object_9;
struct Object_7;
struct Object_10;
struct Object_11;
struct SceneUnit;
struct Object_13;
struct InputManager;
struct Object_15;
struct RetainedReference;
struct FreeCameraEffectEntry;
struct Effect;
struct HudFreeCameraScreen;
struct EffectHandle;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Length_error_std;
struct FreeCameraEffect;
struct Object_32;
struct Object_33;
struct PointEffect;
struct Matrix;
struct Object_36;
struct Object_37;
struct Object_38;
struct GuiText;

struct SceneCloud {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneCloud) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct SceneEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEntity) == 0x4);
struct Object_5 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
    u8 unknown_19D0[0x1C];
    s32 field_19EC;
    u8 unknown_19F0[0xC];
    s32 field_19FC;
};
static_assert(sizeof(Object_5) == 0x1A00);
struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct Color {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Color) == 0x10);
struct Object_9 {
    float field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_7 {
    u8 unknown_0[0x9F0];
    u8 field_9F0;
    u8 unknown_9F1[0x3];
    s32 field_9F4;
    float field_9F8;
    float field_9FC;
    float field_A00;
    u8 field_A04;
    u8 field_A05;
    u8 field_A06;
    u8 field_A07;
    float field_A08;
    float field_A0C;
    Color field_A10;
    u8 unknown_A20[0x8];
    Object_9 field_A28;
    u8 unknown_A2C[0x34];
    float field_A60;
    float field_A64;
    float field_A68;
    float field_A6C;
    float field_A70;
    float field_A74;
    float field_A78;
    float field_A7C;
    float field_A80;
    float field_A84;
    float field_A88;
    float field_A8C;
    u8 unknown_A90[0x15C];
    u8 field_BEC;
    u8 unknown_BED[0x427];
    Color field_1014;
    Color field_1024;
    Color field_1034;
};
static_assert(sizeof(Object_7) == 0x1044);
struct Object_10 {
    s32 items_0[4];
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct SceneUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneUnit) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<InputManager> inputManager_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_15 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    u8 unknown_10[0x14];
    Ref<Object_38> field_24;
};
static_assert(sizeof(Object_15) == 0x28);
struct RetainedReference {
    Ref<Effect> effect_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct FreeCameraEffectEntry {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    RetainedReference field_2C;
    s32 field_30;
};
static_assert(sizeof(FreeCameraEffectEntry) == 0x34);
struct Effect {
    u8 unknown_0[0x4];
    s32 users;
};
static_assert(sizeof(Effect) == 0x8);
struct HudFreeCameraScreen {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0xB];
    Ref<Object_21> field_24;
    Ref<Object_21> field_28;
};
static_assert(sizeof(HudFreeCameraScreen) == 0x2C);
struct EffectHandle {
    Ref<Object_22> field_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    Ref<Object_24> field_0;
    Ref<Object_24> field_4;
    FreeCameraEffectEntry field_8;
};
static_assert(sizeof(Object_24) == 0x3C);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
    FreeCameraEffectEntry field_8;
};
static_assert(sizeof(Object_25) == 0x3C);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    s32 field_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<Object_29> field_0;
    Ref<Ref<Object_29>> field_4;
    FreeCameraEffectEntry field_8;
};
static_assert(sizeof(Object_28) == 0x3C);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_29>> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct FreeCameraEffect {
    Ref<GuiText> guiText_0;
    Object_13 field_4;
    s32 field_C;
    u8 unknown_10[0x4];
    Length_error_std field_14;
    Ref<Object_25> field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(FreeCameraEffect) == 0x2C);
struct Object_32 {
    u8 unknown_0[0x10];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_32) == 0x3C);
struct Object_33 {
    Ref<Object_38> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct PointEffect {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(PointEffect) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_37) == 0x2C);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
#pragma pack(pop)
}
