// xscript7a0eb0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript7a0eb0f {
#pragma pack(push, 1)
struct Object_2;
struct MovieCameraKeyframe;
struct Object_4;
struct LuaObject;
struct EntityHandleTable;
struct Object_7;
struct Object_8;
struct Observer;
struct EntityPose;
struct Object_11;
struct VehicleCameraArray;
struct KeyframeEventSunk;
struct KeyframeEventKilled;
struct KeyframeEventNoEntity;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct MovieCameraKeyframe {
    u8 unknown_0[0x8];
    Object_2 startF0;
    u8 unknown_20[0x4];
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x18];
    float field_58;
    float field_5C;
    float field_60;
    u8 unknown_64[0x60];
    float field_C4;
    u8 unknown_C8[0x4];
    float field_CC;
    u8 unknown_D0[0x4];
    float field_D4;
    u8 field_D8;
    u8 field_D9;
    u8 unknown_DA[0x2];
    u8 field_DC;
    u8 unknown_DD[0x3];
    float field_E0;
    u8 unknown_E4[0x4];
    u8 field_E8;
    u8 unknown_E9[0x3];
    s32 field_EC;
    float field_F0;
    float field_F4;
    u8 unknown_F8[0x4];
    String field_FC;
};
static_assert(sizeof(MovieCameraKeyframe) == 0x104);
struct Object_4 {
    u8 unknown_0[0x480];
    Ref<char> sizedStoragePool_480;
    s32 field_484;
    u8 unknown_488[0x7C];
    Ref<char> sizedStoragePool_504;
    s32 field_508;
};
static_assert(sizeof(Object_4) == 0x50C);
struct LuaObject {
    u8 unknown_0[0x28];
    float accuracy90percentRange;
    u8 unknown_2C[0x14];
    float field_40;
    String field_44;
    u8 unknown_4C[0xC];
    String field_58;
    float field_60;
    u32 field_64;
    u8 unknown_68[0xC];
    float field_74;
    float field_78;
    float field_7C;
    u8 unknown_80[0x4];
    float field_84;
    float field_88;
    float field_8C;
    u8 unknown_90[0x4];
    float unique;
    float field_98;
    float field_9C;
};
static_assert(sizeof(LuaObject) == 0xA0);
struct EntityHandleTable {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(EntityHandleTable) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x26];
    u8 field_26;
    u8 unknown_27[0x1];
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 unknown_30[0x94];
    float field_C4;
    u8 unknown_C8[0x4];
    float field_CC;
};
static_assert(sizeof(Object_8) == 0xD0);
struct Observer {
    u8 unknown_0[0x538];
    Ref<Object_11> field_538;
};
static_assert(sizeof(Observer) == 0x53C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_11 {
    u8 unknown_0[0xBC];
    Ref<VehicleCameraArray> vehicleCameraArray_BC;
};
static_assert(sizeof(Object_11) == 0xC0);
struct VehicleCameraArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(VehicleCameraArray) == 0x8);
struct KeyframeEventSunk {
    u32 table;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    Object_2 field_10;
    float field_28;
};
static_assert(sizeof(KeyframeEventSunk) == 0x2C);
struct KeyframeEventKilled {
    u8 unknown_0[0x4];
};
static_assert(sizeof(KeyframeEventKilled) == 0x4);
struct KeyframeEventNoEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(KeyframeEventNoEntity) == 0x4);
#pragma pack(pop)
}
