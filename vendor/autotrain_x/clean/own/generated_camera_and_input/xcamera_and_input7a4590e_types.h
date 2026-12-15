// xcamera_and_input7a4590e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input7a4590e {
#pragma pack(push, 1)
struct Object_1;
struct PodPointerArray;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_10;
struct Vector3;
struct Vector3f;
struct Length_error_std;
struct MovCam;
struct Matrix;
struct Object_16;
struct LuaVariantVector;
struct Object_18;
struct Object_19;
struct Object_20;
struct PathObject;
struct Object_22;
struct Object_23;
struct EntityPose;
struct Object_25;
struct Object_26;
struct Object_27;
struct CallbackOwner;
struct Observer;
struct BSP;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct PodPointerArray {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(PodPointerArray) == 0xC);
struct Object_3 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u32 field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0xD];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_7) == 0x24);
struct Object_8 {
    Ref<Object_4> field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_10 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_10) == 0x28);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct MovCam {
    u8 unknown_0[0x10];
    Object_10 currentPos394;
    u8 unknown_38[0xC];
    float field_44;
    u8 unknown_48[0x1C];
    u32 field_64;
    u8 unknown_68[0x2C];
    float field_94;
    float field_98;
    float field_9C;
    u8 unknown_A0[0xD0];
    Ref<Object_27> field_170;
    u8 unknown_174[0x200];
    s32 field_374;
    u8 unknown_378[0x4];
    Ref<EntityPose> entityPose_37C;
    Ref<EntityPose> entityPose_380;
    s32 field_384;
    s32 field_388;
    Ref<Observer> field_38C;
    Ref<Observer> observer_390;
    float field_394;
    float field_398;
    float field_39C;
    Vector3 field_3A0;
    u8 unknown_3AC[0x18];
    float field_3C4;
    float field_3C8;
    u8 unknown_3CC[0x8];
    Ref<EntityPose> entityPose_3D4;
    u8 unknown_3D8[0x18];
    Object_10 field_3F0;
    u8 unknown_418[0x4C];
    Ref<PathObject> pathObject_464;
    float field_468;
    float field_46C;
    float field_470;
    Ref<PathObject> pathObject_474;
    u8 unknown_478[0x4];
    Ref<Object_19> field_47C;
    s32 field_480;
    u8 unknown_484[0x18];
    String field_49C;
    u8 unknown_4A4[0x4];
    Vector3f field_4A8;
    Vec3 field_4B4;
    u8 unknown_4C0[0x10];
    Ref<MovCam> movCam_4D0;
    Length_error_std field_4D4;
    Ref<Object_25> field_4D8;
};
static_assert(sizeof(MovCam) == 0x4DC);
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
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct LuaVariantVector {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(LuaVariantVector) == 0x8);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    s32 field_48;
};
static_assert(sizeof(Object_18) == 0x4C);
struct Object_19 {
    Ref<Object_23> items_0[3];
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    s32 field_48;
};
static_assert(sizeof(Object_20) == 0x4C);
struct PathObject {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(PathObject) == 0x1C);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x14];
    Ref<EntityPose> entityPose_14;
    Vector3f field_18;
    u8 unknown_24[0x20];
    float field_44;
};
static_assert(sizeof(Object_23) == 0x48);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
};
static_assert(sizeof(EntityPose) == 0x10C);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_26>> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct CallbackOwner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(CallbackOwner) == 0x28);
struct Observer {
    u8 unknown_0[0x3D0];
    Ref<Observer> observer_3D0;
};
static_assert(sizeof(Observer) == 0x3D4);
struct BSP {
    u8 unknown_0[0x384];
    s32 field_384;
};
static_assert(sizeof(BSP) == 0x388);
#pragma pack(pop)
}
