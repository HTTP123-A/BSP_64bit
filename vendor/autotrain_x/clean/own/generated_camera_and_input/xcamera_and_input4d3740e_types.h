// xcamera_and_input4d3740e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input4d3740e {
#pragma pack(push, 1)
struct Object_1;
struct InputRepeat;
struct Object_3;
struct Object_4;
struct Object_6;
struct InputConfiguration;
struct CameraPathComponent;
struct CameraPath;
struct FreeCamera;
struct UnitList;
struct Object_11;
struct Object_13;
struct Object_14;
struct Bad_alloc_std;
struct Exception_std;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct InputRepeat {
    u8 unknown_0[0x5C8];
    u32 field_5C8;
    u8 unknown_5CC[0x80];
    float field_64C;
};
static_assert(sizeof(InputRepeat) == 0x650);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x7];
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_4) == 0x2C);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct InputConfiguration {
    u8 unknown_0[0x4D0];
    Object_6 field_4D0;
    u8 unknown_4E0[0x4];
    s32 field_4E4;
    s32 field_4E8;
    s32 field_4EC;
    u8 unknown_4F0[0x4];
    s32 field_4F4;
    s32 field_4F8;
    s32 field_4FC;
    u8 unknown_500[0x4];
    s32 field_504;
    s32 field_508;
    s32 field_50C;
    u8 unknown_510[0x4];
    s32 field_514;
    s32 field_518;
    s32 field_51C;
};
static_assert(sizeof(InputConfiguration) == 0x520);
struct CameraPathComponent {
    s32 field_0;
};
static_assert(sizeof(CameraPathComponent) == 0x4);
struct CameraPath {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x8];
    Ref<Object_11> field_30;
    u8 unknown_34[0x90];
    s32 field_C4;
    u8 unknown_C8[0x8C];
    String field_154;
    u8 unknown_15C[0x14];
    s32 field_170;
    u8 unknown_174[0x70];
    CameraPathComponent field_1E4;
};
static_assert(sizeof(CameraPath) == 0x1E8);
struct FreeCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FreeCamera) == 0x4);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_11 {
    u8 unknown_0[0x390];
    UnitList field_390;
    Ref<Object_13> field_394;
};
static_assert(sizeof(Object_11) == 0x398);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<CameraPath> cameraPath_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_14) == 0x19D0);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
#pragma pack(pop)
}
