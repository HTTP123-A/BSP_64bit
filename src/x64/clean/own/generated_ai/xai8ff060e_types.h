// xai8ff060e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai8ff060e {
#pragma pack(push, 1)
struct GunBot;
struct Object_2;
struct Object_3;
struct Gun;
struct Object_5;

struct GunBot {
    s32 field_0;
    u8 unknown_4[0x18];
    s32 field_1C;
    u8 unknown_20[0x30];
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    float field_5C;
    float field_60;
    s32 field_64;
    s32 field_68;
    u8 field_6C;
    u8 unknown_6D[0x3];
};
static_assert(sizeof(GunBot) == 0x70);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Gun {
    u8 unknown_0[0x1AC];
    s32 controllingPlayer;
    u8 unknown_1B0[0x244];
    Ref<Object_5> gunClass;
};
static_assert(sizeof(Gun) == 0x3F8);
struct Object_5 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_5) == 0x84);
#pragma pack(pop)
}
