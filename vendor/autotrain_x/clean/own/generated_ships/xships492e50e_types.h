// xships492e50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships492e50e {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct LandingLane;
struct LandingShip;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_1 {
    s32 field_0;
    Object_2 field_4;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct LandingLane {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x68];
    float field_84;
    u8 unknown_88[0xA8];
    float field_130;
    u8 unknown_134[0x18];
    Ref<LandingShip> landingShip_14C;
    u8 unknown_150[0x30];
    u8 field_180;
    u8 unknown_181[0xB];
    float field_18C;
    float field_190;
};
static_assert(sizeof(LandingLane) == 0x194);
struct LandingShip {
    u8 unknown_0[0x118B];
    u8 field_118B;
};
static_assert(sizeof(LandingShip) == 0x118C);
#pragma pack(pop)
}
