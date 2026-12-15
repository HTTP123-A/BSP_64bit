// xships491860e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships491860e {
#pragma pack(push, 1)
struct ShipIdleActors;
struct Object_2;
struct Object_3;
struct Out_of_range_std;
struct LandingTroopManager;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct LandingTroop;

struct ShipIdleActors {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x8];
    s32 field_24;
    u8 unknown_28[0x4C];
    Ref<Ref<Object_2>> field_74;
    u8 unknown_78[0x8];
    u32 field_80;
};
static_assert(sizeof(ShipIdleActors) == 0x84);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Out_of_range_std) == 0x8);
struct LandingTroopManager {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    u8 unknown_8[0x20];
    Out_of_range_std field_28;
};
static_assert(sizeof(LandingTroopManager) == 0x30);
struct Object_6 {
    s32 field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x10];
    Ref<LandingTroop> landingTroop_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct LandingTroop {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandingTroop) == 0x4);
#pragma pack(pop)
}
