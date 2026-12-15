// xweapons81d0c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons81d0c0e {
#pragma pack(push, 1)
struct Object_1;
struct Bad_alloc_std;
struct WeaponDirector;
struct Object_4;
struct WeaponDirectorBase;
struct ShipWeaponDirector;
struct RapidTurningGun;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct TorpedoCreateMessage;
struct TorpedoProjectile;
struct Object_14;
struct Object_15;

struct Object_1 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x240];
    u8 field_240;
    u8 field_241;
    u8 field_242;
    u8 field_243;
    s32 field_244;
    s32 field_248;
};
static_assert(sizeof(WeaponDirector) == 0x24C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct WeaponDirectorBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirectorBase) == 0x4);
struct ShipWeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipWeaponDirector) == 0x4);
struct RapidTurningGun {
    u8 unknown_0[0x3B4];
    Ref<Object_11> field_3B4;
    u8 unknown_3B8[0x3C];
    Ref<Object_9> field_3F4;
    u8 unknown_3F8[0x24];
    Ref<Object_10> field_41C;
    u8 unknown_420[0xB0];
    s32 field_4D0;
};
static_assert(sizeof(RapidTurningGun) == 0x4D4);
struct Object_8 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    u16 field_38;
    u8 field_3A;
    u8 unknown_3B[0x1];
    float field_3C;
};
static_assert(sizeof(Object_8) == 0x40);
struct Object_9 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_9) == 0x84);
struct Object_10 {
    u32 table;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_11) == 0x8);
struct TorpedoCreateMessage {
    s32 heading120;
    u8 unknown_4[0x11C];
    float field_120;
    float field_124;
    u16 field_128;
    u8 unknown_12A[0x2];
};
static_assert(sizeof(TorpedoCreateMessage) == 0x12C);
struct TorpedoProjectile {
    u8 unknown_0[0x314];
    Ref<Object_15> field_314;
    u8 unknown_318[0x154];
    float field_46C;
    u8 unknown_470[0xC];
    float field_47C;
    u8 unknown_480[0x78];
    Ref<Object_14> field_4F8;
};
static_assert(sizeof(TorpedoProjectile) == 0x4FC);
struct Object_14 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_14) == 0x178);
struct Object_15 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
#pragma pack(pop)
}
