// xships8434d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships8434d0e {
#pragma pack(push, 1)
struct SessionMessage;
struct Matrix;
struct Object_4;
struct Shipyard;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Observer;
struct Object_11;
struct Object_12;
struct Vector3f;
struct Object_14;
struct EntityPose;
struct Object_17;
struct Object_16;
struct Object_18;
struct Object_20;
struct Object_19;
struct Object_21;
struct Object_22;
struct Object_23;
struct Entity;
struct ScenePropertyBagRef;
struct Object_26;
struct GameWorld;

struct SessionMessage {
    u8 vtable;
    u8 unknown_1[0x1];
    u16 shipyardLaunch7a;
    s32 field_4;
    float mode;
    float source;
    float kind;
    u8 sender;
    u8 unknown_15[0x3];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessage) == 0x28);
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
    SessionMessage field_40;
    u16 field_68;
    u8 unknown_6A[0x2];
    float field_6C;
    float field_70;
    SessionMessage field_74;
};
static_assert(sizeof(Matrix) == 0x9C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Shipyard {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x28];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x14];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x18];
    Matrix field_74;
    Matrix field_110;
    u8 unknown_1AC[0x5C8];
    Ref<Object_16> field_774;
    Ref<Object_16> field_778;
    u8 unknown_77C[0x4];
    Object_4 field_780;
    u8 unknown_78C[0x8];
    Ref<Object_5> field_794;
    s32 field_798;
};
static_assert(sizeof(Shipyard) == 0x79C);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_18> field_8;
    s32 field_C;
    u8 unknown_10[0x1C];
    Ref<Object_9> field_2C;
    Ref<Observer> observer_30;
    u8 unknown_34[0x18];
};
static_assert(sizeof(Object_6) == 0x4C);
struct Object_5 {
    Object_6 items_0[1];
};
static_assert(sizeof(Object_5) == 0x4C);
struct Object_7 {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    u16 field_28;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_7) == 0x2C);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0xC];
    Ref<Observer> observer_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_14 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x1C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x13];
    Matrix field_74;
};
static_assert(sizeof(Object_14) == 0x110);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
    u8 unknown_C[0x14];
};
static_assert(sizeof(Object_17) == 0x20);
struct Object_16 {
    Object_17 items_0[1];
    u32 field_20;
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_18 {
    u8 unknown_0[0x134];
    s32 field_134;
};
static_assert(sizeof(Object_18) == 0x138);
struct Object_20 {
    Ref<Object_20> field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_23> field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    Object_20 field_14;
    u8 unknown_18[0x10];
    u32 field_28;
    Ref<Object_22> field_2C;
    Ref<Entity> entity_30;
};
static_assert(sizeof(Object_19) == 0x34);
struct Object_21 {
    u8 unknown_0[0x19F0];
    Ref<GameWorld> gameWorld_19F0;
    u8 unknown_19F4[0x5F0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_21) == 0x1FE8);
struct Object_22 {
    u8 unknown_0[0x8];
    s32 field_8;
    Ref<Entity> entity_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_23) == 0x74);
struct Entity {
    u8 unknown_0[0xC0];
    s32 scene;
    u8 unknown_C4[0xB0];
    u16 number;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Entity) == 0x178);
struct ScenePropertyBagRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBagRef) == 0x4);
struct Object_26 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_26) == 0x178);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
#pragma pack(pop)
}
