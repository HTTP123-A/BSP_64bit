// xships665cc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships665cc0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct LandingPoint;
struct Vector3f;
struct Matrix;
struct Object_7;
struct CameraPath;
struct Object_8;
struct EntityPose;
struct Object_11;
struct Object_12;
struct Manager21D0;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct LandingPoint {
    u8 unknown_0[0x1FC];
    Object_4 field_1FC;
};
static_assert(sizeof(LandingPoint) == 0x204);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x4];
    Ref<Ref<Object_8>> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct CameraPath {
    Ref<Object_11> knotsBegin08;
    u8 unknown_4[0x14];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(CameraPath) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_D0[0x3C];
    u8 field_10C;
    u8 unknown_10D[0xD7];
    u8 items_1E4[25];
    u8 unknown_1FD[0x3];
};
static_assert(sizeof(Object_8) == 0x200);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x21D0];
    Ref<Manager21D0> manager21D0_21D0;
};
static_assert(sizeof(Object_12) == 0x21D4);
struct Manager21D0 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Manager21D0) == 0x4);
#pragma pack(pop)
}
