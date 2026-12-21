#pragma once
#include "../auto/auto_support.h"

namespace game::h53a8e0 {
#pragma pack(push, 1)
struct Vec2f;
struct Object_3;
struct HudFormationScreen;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Math;
struct Matrix;
struct Vector3f;
struct CommandTarget;
struct Object_14;
struct AwardTracker;
struct SizedStoragePool;
struct Object_17;
struct UnitGroup;
struct Object_19;
struct InputManager;
struct Object_21;
struct Object_23;
struct EntityPose;
struct GuiManager;
struct Object_25;
struct Object_26;
struct SceneNode;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct GuiCurve;
struct Camera;
struct GuiListbox;
struct Object_35;
struct Material;

struct Vec2f {
    float x;
    float y;
};
static_assert(sizeof(Vec2f) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Ref<GuiCurve>> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct HudFormationScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xB];
    Ref<Camera> camera_10;
    u8 unknown_14[0x1C];
    float field_30;
    float field_34;
    u8 unknown_38[0x44];
    u8 field_7C;
    u8 field_7D;
    u8 unknown_7E[0x2];
    float field_80;
    Vec2f field_84;
    s32 field_8C;
    float field_90;
    u8 field_94;
    u8 field_95;
    u8 unknown_96[0x16];
    Ref<GuiListbox> guiListbox_AC;
    u8 unknown_B0[0x60];
    u32 field_110;
    u8 unknown_114[0x8];
    u32 field_11C;
    u8 unknown_120[0x8];
    Object_3 field_128;
    u8 unknown_130[0x8];
    Ref<UnitGroup> unitGroup_138;
    u8 unknown_13C[0x18];
    float field_154;
    u8 field_158;
    u8 unknown_159[0x3];
    float field_15C;
    u8 field_160;
    u8 unknown_161[0xB];
    s32 field_16C;
    s32 field_170;
    u8 unknown_174[0x1C];
    float field_190;
};
static_assert(sizeof(HudFormationScreen) == 0x194);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    Ref<UnitGroup> unitGroup_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_6) == 0x24);
struct Object_7 {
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
static_assert(sizeof(Object_7) == 0x40);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0xC];
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct CommandTarget {
    float isUnit;
    float unit;
    float place;
    float field_C;
    u8 unknown_10[0x20];
    Matrix field_30;
    u8 unknown_34[0x2C];
    float field_60;
    float field_64;
    float field_68;
    u8 unknown_6C[0x4];
    Matrix field_70;
    u8 unknown_74[0x2C];
    float field_A0;
    float field_A4;
    float field_A8;
    u8 unknown_AC[0x4];
    Vector3f field_B0;
    u8 unknown_B4[0x8];
    Matrix field_BC;
    u8 unknown_C0[0x3C];
    u32 field_FC;
    u8 unknown_100[0x3C];
    Matrix field_13C;
};
static_assert(sizeof(CommandTarget) == 0x140);
struct Object_14 {
    u8 unknown_0[0x61F];
    u8 field_61F;
    u8 unknown_620[0x12AC];
    Ref<Object_35> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_14) == 0x18F0);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_17 {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Object_17) == 0x288);
struct UnitGroup {
    u8 unknown_0[0x14];
    s32 field_14;
    u8 unknown_18[0x4E0];
    s32 memberCount;
};
static_assert(sizeof(UnitGroup) == 0x4FC);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<InputManager> inputManager_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct InputManager {
    u8 unknown_0[0x2994];
    float field_2994;
    u8 unknown_2998[0x2C];
    float field_29C4;
};
static_assert(sizeof(InputManager) == 0x29C8);
struct Object_21 {
    s32 field_0;
    u8 unknown_4[0xC];
    float field_10;
    u8 unknown_14[0xC];
    float field_20;
};
static_assert(sizeof(Object_21) == 0x24);
struct Object_23 {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_23) == 0x3C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_23 world;
};
static_assert(sizeof(EntityPose) == 0x108);
struct GuiManager {
    u8 unknown_0[0x5C];
    float pointer;
    float field_60;
};
static_assert(sizeof(GuiManager) == 0x64);
struct Object_25 {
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
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x10];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(Object_25) == 0x60);
struct Object_26 {
    u8 unknown_0[0x10];
    float field_10;
    u8 unknown_14[0xC];
    float field_20;
};
static_assert(sizeof(Object_26) == 0x24);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct Object_28 {
    u8 unknown_0[0xC];
    Ref<Object_29> field_C;
    u8 unknown_10[0x124];
    Ref<Material> material_134;
};
static_assert(sizeof(Object_28) == 0x138);
struct Object_29 {
    u8 unknown_0[0xC];
    Ref<SceneNode> sceneNode_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct GuiCurve {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiCurve) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_35 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_35) == 0x2C);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
#pragma pack(pop)
}
