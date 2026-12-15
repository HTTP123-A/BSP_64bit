// xcamera_and_input7af150e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input7af150e {
#pragma pack(push, 1)
struct CameraPath;
struct Object_2;
struct Object_3;
struct Vector3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Vector3f;
struct Vector4f;
struct Object_10;
struct EntityPose;
struct Object_12;
struct Object_13;
struct CameraPathComponent;
struct Object_15;
struct SceneProperty;
struct Object_17;
struct PlayerRecord;
struct GamepadForce;
struct EntityRegistry;

struct CameraPath {
    u8 unknown_0[0x8];
    Ref<Ref<Object_5>> parent14;
    s32 wrapByte24;
    u8 unknown_10[0x4];
    Ref<EntityPose> entityPose_14;
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    u8 unknown_20[0x4];
    u8 field_24;
    u8 unknown_25[0x3];
    float field_28;
    u8 unknown_2C[0x94];
    Ref<Object_15> field_C0;
};
static_assert(sizeof(CameraPath) == 0xC4);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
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
};
static_assert(sizeof(Object_3) == 0x30);
struct Vector3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3) == 0x4);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    float field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_5) == 0x48);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_6) == 0x20);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Vector4f) == 0x20);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct EntityPose {
    u8 unknown_0[0x74];
    u32 local;
    u8 unknown_78[0x50];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_12 {
    u8 unknown_0[0x8];
    Ref<Ref<Object_13>> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x18];
    float field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct CameraPathComponent {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    s32 field_20;
};
static_assert(sizeof(CameraPathComponent) == 0x24);
struct Object_15 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
    float text;
    float field_14;
};
static_assert(sizeof(SceneProperty) == 0x18);
struct Object_17 {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
};
static_assert(sizeof(Object_17) == 0x19D0);
struct PlayerRecord {
    u8 unknown_0[0xA8];
    s32 field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    u8 field_C8;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(PlayerRecord) == 0xCC);
struct GamepadForce {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(GamepadForce) == 0x10);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
#pragma pack(pop)
}
