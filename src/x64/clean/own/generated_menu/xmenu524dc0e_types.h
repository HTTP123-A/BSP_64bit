// xmenu524dc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu524dc0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct ObserverHandleDerived;
struct ObserverHandle;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct Matrix;
struct HudUnitPickScreen;
struct InputManager;
struct Bad_alloc_std;
struct UnitPickSelection;
struct GunBot;
struct Object_17;
struct EntityPose;
struct Object_18;
struct HitRecord;
struct Object_20;
struct Object_21;
struct Transform;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct SzurkeNyil;
struct HudMapScreen;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    Ref<Object_1> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct ObserverHandleDerived {
    u8 unknown_0[0x4];
    Ref<ObserverHandleDerived> observerHandleDerived_4;
    Ref<ObserverHandleDerived> observerHandleDerived_8;
    Ref<ObserverHandleDerived> observerHandleDerived_C;
};
static_assert(sizeof(ObserverHandleDerived) == 0x10);
struct ObserverHandle {
    s32 vtable;
    u8 unknown_4[0x14];
    u8 field_18;
    u8 unknown_19[0x3];
    Ref<ObserverHandleDerived> observerHandleDerived_1C;
};
static_assert(sizeof(ObserverHandle) == 0x20);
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
struct Object_9 {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct HudUnitPickScreen {
    u8 unknown_0[0x30];
    s32 refresh;
    u8 unknown_34[0x1C];
    Ref<EntityPose> entityPose_50;
    s32 field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    Matrix field_70;
    u8 unknown_74[0x4C];
    s32 field_C0;
    Object_1 field_C4;
    s32 field_D4;
};
static_assert(sizeof(HudUnitPickScreen) == 0xD8);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct UnitPickSelection {
    s32 field_0;
    Object_1 field_4;
    s32 field_14;
};
static_assert(sizeof(UnitPickSelection) == 0x18);
struct GunBot {
    float field_0;
};
static_assert(sizeof(GunBot) == 0x4);
struct Object_17 {
    Ref<EntityPose> entityPose_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct EntityPose {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x67];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    GunBot field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xAC];
    s32 field_1B4;
    u8 unknown_1B8[0x214];
    s32 field_3CC;
    Object_17 field_3D0;
    u8 unknown_3D8[0xC0];
    s32 field_498;
};
static_assert(sizeof(EntityPose) == 0x49C);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
    float field_10;
    float field_14;
    float field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_18) == 0x20);
struct HitRecord {
    Ref<EntityPose> unit;
    u8 unknown_4[0x34];
    Ref<Object_23> element;
};
static_assert(sizeof(HitRecord) == 0x3C);
struct Object_20 {
    u8 unknown_0[0x40];
    Ref<float> field_40;
    u8 unknown_44[0x18];
    float field_5C;
};
static_assert(sizeof(Object_20) == 0x60);
struct Object_21 {
    u8 unknown_0[0x6AC];
    s32 field_6AC;
    u8 unknown_6B0[0x123C];
    s32 field_18EC;
    u8 unknown_18F0[0x84];
    Ref<Object_24> field_1974;
    u8 unknown_1978[0x44];
    Ref<Object_25> field_19BC;
    u8 unknown_19C0[0x4];
    u8 field_19C4;
    u8 unknown_19C5[0x37];
    Ref<Transform> transform_19FC;
    u8 unknown_1A00[0x5E4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1BC];
    Ref<SzurkeNyil> szurkeNyil_21A4[1];
};
static_assert(sizeof(Object_21) == 0x21A8);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xB3];
    float field_110;
    float field_114;
    float field_118;
    u8 unknown_11C[0x4];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x18];
    Ref<Vec3> field_20;
    Ref<Vec3> field_24;
};
static_assert(sizeof(Object_23) == 0x28);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x54];
    Ref<HudMapScreen> hudMapScreen_54;
};
static_assert(sizeof(Object_26) == 0x58);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
struct HudMapScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMapScreen) == 0x4);
#pragma pack(pop)
}
