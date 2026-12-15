// xphysicsc3cc30f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc3cc30f {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Vec3d;

struct Object_2 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_1 {
    u8 unknown_0[0x80];
    Object_2 field_80;
    double field_98;
    double field_A0;
    double field_A8;
    double field_B0;
    double field_B8;
    double field_C0;
    double field_C8;
    double field_D0;
    double field_D8;
    double field_E0;
    double field_E8;
    double field_F0;
    double field_F8;
    double field_100;
    double field_108;
    double field_110;
    double field_118;
    double field_120;
    double field_128;
    double field_130;
    double field_138;
    double field_140;
    double field_148;
    double field_150;
    double field_158;
    double field_160;
    double field_168;
    double field_170;
    double field_178;
    double field_180;
    double field_188;
    double field_190;
    double field_198;
    double field_1A0;
    double field_1A8;
    double field_1B0;
    s32 field_1B8;
};
static_assert(sizeof(Object_1) == 0x1BC);
struct Vec3d {
    double x;
    double y;
    double z;
};
static_assert(sizeof(Vec3d) == 0x18);
#pragma pack(pop)
}
