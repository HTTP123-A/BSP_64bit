// xeffects74d780e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects74d780e {
#pragma pack(push, 1)
struct LiveEffectReferences;
struct Object_2;
struct LeakManager;
struct SessionMessage;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct GameWorld;
struct Matrix;
struct Object_13;
struct RandomThreads;
struct Object_14;
struct Plane;
struct LuaObject;
struct Object_18;
struct Object_19;
struct PlaneEngineEffectRecord;
struct Object_22;
struct Object_21;
struct Object_23;
struct PlaneEngineEffect;
struct Object_25;
struct Vector3;
struct EffectVector;
struct Object_28;
struct PointEffect;
struct Object_30;
struct Vector3f;
struct Object_31;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct EntityPose;
struct PlaneEngineEffectVector;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Session;

struct LiveEffectReferences {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LiveEffectReferences) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct LeakManager {
    u8 unknown_0[0x8];
    float field_8;
    u8 unknown_C[0x4];
    Ref<Session> session_10;
    s32 field_14;
    Ref<Object_8> field_18;
    Ref<Object_7> field_1C;
    u8 unknown_20[0x8];
    float field_28;
};
static_assert(sizeof(LeakManager) == 0x2C);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    s32 direction;
    float entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_4 {
    float items_0[1];
    SessionMessage field_4;
    u8 unknown_28[0xC4];
    u32 field_EC;
};
static_assert(sizeof(Object_4) == 0xF0);
struct Object_6 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
    u8 unknown_19F0[0x5F4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_6) == 0x1FE8);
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
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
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
struct Object_13 {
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
static_assert(sizeof(Object_13) == 0x40);
struct RandomThreads {
    u8 unknown_0[0x2];
    Ref<Object_34> field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(RandomThreads) == 0x8);
struct Object_14 {
    u8 unknown_0[0x2];
    u8 items_2[6];
    Ref<Object_34> field_8;
    u8 unknown_C[0x70];
    s32 field_7C;
    u8 unknown_80[0x4E4];
    Ref<Object_33> field_564;
    u8 unknown_568[0x38];
    s32 field_5A0;
    Ref<Object_33> field_5A4;
};
static_assert(sizeof(Object_14) == 0x5A8);
struct Plane {
    u8 unknown_0[0x3C];
    Ref<EntityPose> parent;
    u8 unknown_40[0x1D];
    u8 dead;
    u8 unknown_5E[0x3];
    u8 isInMovie;
    u8 unknown_62[0x12];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    Object_13 axisX;
    u8 inverseIsFresh;
    u8 unknown_10D[0x42B];
    Ref<Object_14> field_538;
    u8 unknown_53C[0x1F0];
    Ref<Object_18> wheels;
    s32 beforeLateralMotion;
    u8 unknown_734[0x1CC];
    s32 field_900;
    u8 unknown_904[0x66];
    u8 field_96A;
    u8 unknown_96B[0x7D];
    float field_9E8;
    u8 unknown_9EC[0x60];
    Object_14 fire;
};
static_assert(sizeof(Plane) == 0xFF4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_18 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_18) == 0x3C);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct PlaneEngineEffectRecord {
    Ref<Object_23> field_0;
    Matrix field_4;
};
static_assert(sizeof(PlaneEngineEffectRecord) == 0x44);
struct Object_22 {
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
static_assert(sizeof(Object_22) == 0x40);
struct Object_21 {
    Ref<Object_23> field_0;
    Object_22 field_4;
};
static_assert(sizeof(Object_21) == 0x44);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct PlaneEngineEffect {
    Ref<Object_25> field_0;
    Matrix field_4;
};
static_assert(sizeof(PlaneEngineEffect) == 0x44);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Vector3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3) == 0x4);
struct EffectVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Vector3 field_14;
    u8 unknown_18[0x8];
    Vector3 field_20;
};
static_assert(sizeof(EffectVector) == 0x24);
struct Object_28 {
    Ref<Object_33> field_0;
    Ref<float> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct PointEffect {
    float field_0;
    float field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_30 {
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
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
};
static_assert(sizeof(Object_30) == 0x5C);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_31 {
    Ref<PointEffect> pointEffect_0;
    Vector3f field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_31) == 0x14);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    Ref<PointEffect> pointEffect_0;
    Vector3f field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_35 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    s32 field_4;
    u8 unknown_8[0x14];
    Ref<Object_36> field_1C;
};
static_assert(sizeof(Object_35) == 0x20);
struct Object_36 {
    u8 unknown_0[0x19C];
    float field_19C;
};
static_assert(sizeof(Object_36) == 0x1A0);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct PlaneEngineEffectVector {
    Ref<Object_39> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PlaneEngineEffectVector) == 0xC);
struct Object_39 {
    u8 items_0[68];
};
static_assert(sizeof(Object_39) == 0x44);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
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
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
};
static_assert(sizeof(Object_41) == 0x44);
struct Object_42 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
#pragma pack(pop)
}
