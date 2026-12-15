// xcamera_and_input7a6b90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input7a6b90e {
#pragma pack(push, 1)
struct CameraRef;
struct Object_3;
struct MovCam;
struct Object_5;
struct LuaVariantVector;
struct Vector3;
struct Object_8;
struct Object_9;
struct PathObject;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct LuaObject;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_21;
struct Object_25;
struct Recon;
struct Object_28;
struct Object_27;
struct Object_29;
struct Object_30;
struct VehicleCameraArray;
struct Object_32;
struct Object_33;
struct Vector3f;

struct CameraRef {
    s32 vtable;
    s32 callbacks;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 entity;
    float offset;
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
static_assert(sizeof(CameraRef) == 0x4C);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct MovCam {
    u8 unknown_0[0x384];
    s32 field_384;
    s32 field_388;
    Ref<Object_5> field_38C;
    s32 field_390;
    float field_394;
    float field_398;
    float field_39C;
    u8 unknown_3A0[0x50];
    CameraRef field_3F0;
    u8 unknown_43C[0x3C];
    Object_3 field_478;
    u8 unknown_484[0x4];
    float field_488;
    float field_48C;
    u8 unknown_490[0xC];
    String field_49C;
    u8 unknown_4A4[0x8];
    Ref<LuaVariantVector> luaVariantVector_4AC;
    u8 unknown_4B0[0x20];
    Ref<MovCam> movCam_4D0;
    u8 unknown_4D4[0x30];
    float field_504;
    float field_508;
    u8 unknown_50C[0xC];
    u8 field_518;
    u8 unknown_519[0x3];
};
static_assert(sizeof(MovCam) == 0x51C);
struct Object_5 {
    u8 unknown_0[0x538];
    Ref<Object_30> field_538;
};
static_assert(sizeof(Object_5) == 0x53C);
struct LuaVariantVector {
    s32 data;
};
static_assert(sizeof(LuaVariantVector) == 0x4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_8 {
    u8 unknown_0[0x14];
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_8) == 0x28);
struct Object_9 {
    u8 unknown_0[0x14];
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_9) == 0x28);
struct PathObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PathObject) == 0x4);
struct Object_11 {
    u8 unknown_0[0x20];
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
static_assert(sizeof(Object_11) == 0x48);
struct Object_12 {
    u8 unknown_0[0x3C];
    s32 field_3C;
    u8 unknown_40[0x1A4];
    u8 items_1E4[1305];
    u8 unknown_6FD[0x3];
};
static_assert(sizeof(Object_12) == 0x700);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<CameraRef> cameraRef_0[1];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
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
static_assert(sizeof(Object_15) == 0x4C);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    float owned;
    float accuracy50percentRange;
    s32 accuracy60percentRange;
    s32 accuracy70percentRange;
    s32 accuracy80percentRange;
    u8 unknown_28[0x8];
    Ref<MovCam> accuracy10percentRange;
    u8 unknown_34[0x14];
    float field_48;
};
static_assert(sizeof(LuaObject) == 0x4C);
struct Object_17 {
    u8 unknown_0[0x18CC];
    Ref<Object_18> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_17) == 0x18F0);
struct Object_18 {
    u8 unknown_0[0x30];
    Ref<Recon> recon_30;
};
static_assert(sizeof(Object_18) == 0x34);
struct Object_19 {
    u8 unknown_0[0x30];
    Ref<Object_21> field_30;
};
static_assert(sizeof(Object_19) == 0x34);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_22 {
    s32 field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_21 {
    u8 unknown_0[0xDD8];
    Object_22 field_DD8;
    u8 unknown_DE0[0x4];
    Object_23 field_DE4;
    u8 unknown_DEC[0x4];
    Object_24 field_DF0;
};
static_assert(sizeof(Object_21) == 0xDF8);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct Object_28 {
    u8 field_0;
    s32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_27 {
    u8 unknown_0[0x3];
    u8 items_3[5];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_27) == 0x24);
struct Object_29 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    u8 unknown_18[0x4];
    float field_1C;
};
static_assert(sizeof(Object_29) == 0x20);
struct Object_30 {
    u8 unknown_0[0xA4];
    float field_A4;
    u8 unknown_A8[0x14];
    Ref<VehicleCameraArray> vehicleCameraArray_BC;
};
static_assert(sizeof(Object_30) == 0xC0);
struct VehicleCameraArray {
    Ref<Object_32> field_0;
    s32 field_4;
};
static_assert(sizeof(VehicleCameraArray) == 0x8);
struct Object_32 {
    u8 unknown_0[0x58];
    u8 items_58[1];
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_32) == 0x5C);
struct Object_33 {
    u8 unknown_0[0x38];
    float field_38;
    u8 unknown_3C[0x4];
    float field_40;
};
static_assert(sizeof(Object_33) == 0x44);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
#pragma pack(pop)
}
