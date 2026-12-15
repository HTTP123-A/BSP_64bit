// xmenu651800f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu651800f {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct PointEffect;
struct SessionMessage161;
struct RetainedReference;
struct Math;
struct HudBinoculars;
struct HudUnitView;
struct UnitInstance;
struct InputAction;
struct Object_13;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct EntityPose;
struct Game;
struct Object_20;
struct HudWeaponGroupScreen;
struct Object_22;
struct Object_23;

struct Object_1 {
    u32 table;
    u32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_16> field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct PointEffect {
    float field_0;
    u8 unknown_4[0x5];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct SessionMessage161 {
    float field_0;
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
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(SessionMessage161) == 0x40);
struct RetainedReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct HudBinoculars {
    float zoom;
};
static_assert(sizeof(HudBinoculars) == 0x4);
struct HudUnitView {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    Ref<Object_22> field_20;
    Ref<UnitInstance> unitInstance_24;
    u8 unknown_28[0x4];
    Ref<EntityPose> entityPose_2C;
    u32 field_30;
    float field_34;
    Ref<SessionMessage161> sessionMessage161_38;
    u32 field_3C;
    RetainedReference field_40;
    float field_44;
    float field_48;
    u32 field_4C;
    RetainedReference field_50;
    Math field_54;
    Math field_58;
    HudBinoculars field_5C;
    float field_60;
    float field_64;
    u32 field_68;
    u8 unknown_6C[0x4];
    Ref<Object_23> field_70;
    s32 field_74;
};
static_assert(sizeof(HudUnitView) == 0x78);
struct UnitInstance {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x3A0];
    Ref<Object_16> field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_14> field_538;
    u8 unknown_53C[0xF4];
    s32 field_630;
    u8 unknown_634[0x94];
    u8 field_6C8;
    u8 unknown_6C9[0xB37];
    float field_1200;
    float field_1204;
    float field_1208;
    u8 unknown_120C[0x8];
    s32 field_1214;
    u8 unknown_1218[0x14];
    s32 field_122C;
    u8 unknown_1230[0x38];
    s32 field_1268;
};
static_assert(sizeof(UnitInstance) == 0x126C);
struct InputAction {
    u8 unknown_0[0x4];
    Ref<Object_12> holdTime24;
    u8 unknown_8[0x14];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float value;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(InputAction) == 0x2C);
struct Object_13 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_13) == 0x2C);
struct Object_12 {
    u8 unknown_0[0x15E4];
    float field_15E4;
    u8 unknown_15E8[0x5CC];
    float field_1BB4;
    u8 unknown_1BB8[0x2C];
    float field_1BE4;
    u8 unknown_1BE8[0x98];
    u8 items_1C80[41];
    u8 unknown_1CA9[0xD57];
    u8 items_2A00[41];
    u8 unknown_2A29[0x3];
};
static_assert(sizeof(Object_12) == 0x2A2C);
struct Object_14 {
    u8 unknown_0[0xA8];
    float field_A8;
};
static_assert(sizeof(Object_14) == 0xAC);
struct Object_15 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0xA4];
    s32 field_A4;
};
static_assert(sizeof(Object_16) == 0xA8);
struct Object_17 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_17) == 0xC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x280];
    float field_384;
    float field_388;
    u8 unknown_38C[0x80];
    s32 field_40C;
};
static_assert(sizeof(EntityPose) == 0x410);
struct Game {
    u8 unknown_0[0x19C4];
    u8 field_19C4;
    u8 unknown_19C5[0x37];
    s32 camera;
};
static_assert(sizeof(Game) == 0x1A00);
struct Object_20 {
    u8 unknown_0[0x50];
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(Object_20) == 0x54);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x44];
    s32 field_44;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x48);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
