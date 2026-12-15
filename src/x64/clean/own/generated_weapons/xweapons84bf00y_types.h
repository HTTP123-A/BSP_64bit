// xweapons84bf00y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons84bf00y {
#pragma pack(push, 1)
struct Projectile;
struct ProjectileTrace;
struct Object_3;
struct Object_4;
struct Object_5;
struct Vector3f;
struct HitRecord;
struct Object_6;
struct Plane;
struct Object_10;
struct SpatialIndex;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct RegisteredType4Effect;
struct Object_18;
struct Object_19;
struct Object_20;
struct Node;
struct RegisteredType4Tracer;
struct Object_23;
struct Object_24;
struct Transform;

struct Projectile {
    u8 unknown_0[0x9D4];
    s32 field_9D4;
};
static_assert(sizeof(Projectile) == 0x9D8);
struct ProjectileTrace {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(ProjectileTrace) == 0x18);
struct Object_3 {
    u32 table;
    u8 unknown_4[0xC8];
    Ref<Plane> plane_CC;
};
static_assert(sizeof(Object_3) == 0xD0);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x68];
    u8 field_74;
    u8 unknown_75[0x37];
    s32 field_AC;
    s32 field_B0;
};
static_assert(sizeof(Object_5) == 0xB4);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct HitRecord {
    Ref<Projectile> unit;
};
static_assert(sizeof(HitRecord) == 0x4);
struct Object_6 {
    float field_0;
    Ref<Plane> plane_4;
    Vector3f field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    float field_1C;
    s32 field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    Ref<Object_3> field_38;
    Ref<Object_4> field_3C;
    Ref<Object_5> field_40;
    u8 unknown_44[0x4];
    float field_48;
    float field_4C;
    float field_50;
    HitRecord field_54;
    u8 unknown_58[0x4];
    float field_5C;
    float field_60;
    float field_64;
};
static_assert(sizeof(Object_6) == 0x68);
struct Plane {
    u8 unknown_0[0x5D];
    u8 dead;
    u8 unknown_5E[0x2];
    u8 dying;
    u8 unknown_61[0x6CB];
    Ref<Object_14> wheels;
    u8 unknown_730[0x1D8];
    float flightTime;
    u8 unknown_90C[0xC8];
    s32 squadron;
    u8 unknown_9D8[0x21C];
    Ref<Object_12> base;
    u8 unknown_BF8[0x20];
    s32 launchSteps;
};
static_assert(sizeof(Plane) == 0xC1C);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_10) == 0x10);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x7C];
    Ref<Projectile> projectile_7C;
};
static_assert(sizeof(Object_13) == 0x80);
struct Object_14 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct Object_15 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
    Ref<Object_23> field_19F0;
    u8 unknown_19F4[0x5F0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_15) == 0x1FE8);
struct Object_16 {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_16) == 0x2C);
struct RegisteredType4Effect {
    u8 unknown_0[0xC];
    u8 running;
    u8 unknown_D[0x3];
    Ref<Object_19> owner;
    Ref<Object_20> definition;
    u8 unknown_18[0x4];
    s32 waiting;
    s32 forwards;
    float time;
    float idle;
    float startTime;
    float stopTime;
    Ref<RegisteredType4Tracer> trail;
};
static_assert(sizeof(RegisteredType4Effect) == 0x38);
struct Object_18 {
    u8 unknown_0[0x30];
    u32 field_30;
};
static_assert(sizeof(Object_18) == 0x34);
struct Object_19 {
    u8 unknown_0[0x50];
    float field_50;
    float field_54;
    s32 field_58;
    u8 unknown_5C[0xC];
    float field_68;
    float field_6C;
    float field_70;
    u8 unknown_74[0x9C];
    Ref<Transform> transform_110;
};
static_assert(sizeof(Object_19) == 0x114);
struct Object_20 {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x1C];
    s32 field_44;
    u8 unknown_48[0x10];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    u8 unknown_64[0x10];
    s32 field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    u8 unknown_88[0x4];
    Ref<Object_24> field_8C;
    u8 unknown_90[0x8];
    s32 field_98;
    s32 field_9C;
    u8 field_A0;
    u8 unknown_A1[0x3];
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    u8 unknown_B4[0x4];
    float field_B8;
};
static_assert(sizeof(Object_20) == 0xBC);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct RegisteredType4Tracer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RegisteredType4Tracer) == 0x4);
struct Object_23 {
    u8 unknown_0[0xA8];
    s32 field_A8;
};
static_assert(sizeof(Object_23) == 0xAC);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
#pragma pack(pop)
}
