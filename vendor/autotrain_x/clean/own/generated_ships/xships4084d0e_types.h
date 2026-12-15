// xships4084d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4084d0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_1;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;
struct ShipCamera;
struct SubmarineCamera;
struct EntityPose;

struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x24];
    u32 field_28;
};
static_assert(sizeof(Object_2) == 0x2C);
struct Object_3 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_1 {
    u8 unknown_0[0x24];
    Object_2 field_24;
    u8 unknown_50[0x13B0];
    u8 items_1400[6];
    u8 unknown_1406[0xFA];
    u16 field_1500;
    u8 unknown_1502[0x2];
};
static_assert(sizeof(Object_1) == 0x1504);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_5 {
    u8 items_0[48];
    u32 field_30;
};
static_assert(sizeof(Object_5) == 0x34);
struct Object_7 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_8 {
    u8 items_0[12];
    u32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct ShipCamera {
    u8 unknown_0[0x39C];
    s32 field_39C;
    u8 unknown_3A0[0x28];
    float field_3C8;
    float field_3CC;
    float field_3D0;
    float field_3D4;
    u8 field_3D8;
    u8 unknown_3D9[0x3];
    float field_3DC;
    float field_3E0;
    float field_3E4;
};
static_assert(sizeof(ShipCamera) == 0x3E8);
struct SubmarineCamera {
    u8 unknown_0[0x3AC];
    Ref<EntityPose> entityPose_3AC;
    u8 unknown_3B0[0x54];
    u8 field_404;
    u8 unknown_405[0x7];
    s32 field_40C;
};
static_assert(sizeof(SubmarineCamera) == 0x410);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
};
static_assert(sizeof(EntityPose) == 0x104);
#pragma pack(pop)
}
