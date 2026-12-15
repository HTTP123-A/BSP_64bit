// xcamera_and_input428800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input428800e {
#pragma pack(push, 1)
struct CameraParser;
struct Object_2;
struct Camera;
struct TrackItem;
struct DestroyNativeCameraItem_2;
struct ResourceItem;
struct Object_9;
struct Object_10;
struct InputBackend;
struct Object_11;
struct InputManager;
struct InputActions;
struct Explosion;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_20;
struct Object_19;
struct Object_21;
struct Object_22;
struct Matrix;
struct SceneEntity;
struct EntityPose;

struct CameraParser {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(CameraParser) == 0x8);
struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct TrackItem {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
};
static_assert(sizeof(TrackItem) == 0xC);
struct DestroyNativeCameraItem_2 {
    u8 unknown_0[0x10];
    String field_10;
};
static_assert(sizeof(DestroyNativeCameraItem_2) == 0x18);
struct ResourceItem {
    s32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(ResourceItem) == 0x18);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    Ref<Object_11> field_0;
    u32 field_4;
    u8 unknown_8[0x18];
};
static_assert(sizeof(Object_10) == 0x20);
struct InputBackend {
    u8 unknown_0[0x4];
    Object_10 items_4[4];
    u8 unknown_84[0xC];
    Object_9 pointers;
};
static_assert(sizeof(InputBackend) == 0x9C);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct InputActions {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputActions) == 0x4);
struct Explosion {
    float field_0;
    float field_4;
    float ignoreFalloff;
};
static_assert(sizeof(Explosion) == 0xC);
struct Object_15 {
    Ref<Object_17> field_0;
    Ref<Object_18> field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x21D0];
    s32 field_21D0;
};
static_assert(sizeof(Object_16) == 0x21D4);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0xC];
    Ref<SceneEntity> sceneEntity_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_19 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x19];
    u8 field_39;
    u8 unknown_3A[0x22];
    Object_20 field_5C;
};
static_assert(sizeof(Object_19) == 0x68);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x4];
    Ref<Object_19> field_8;
    Ref<SceneEntity> sceneEntity_C;
    u8 unknown_10[0x24];
    s32 field_34;
    float field_38;
};
static_assert(sizeof(Object_22) == 0x3C);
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
struct SceneEntity {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(SceneEntity) == 0x110);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
#pragma pack(pop)
}
