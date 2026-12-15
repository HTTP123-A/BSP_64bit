// xships6dfd40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6dfd40e {
#pragma pack(push, 1)
struct SubmarineUnit;
struct MParatrooper;
struct Object_3;
struct PointEffect;

struct SubmarineUnit {
    u8 unknown_0[0x109C];
    u8 field_109C;
    u8 unknown_109D[0x3];
};
static_assert(sizeof(SubmarineUnit) == 0x10A0);
struct MParatrooper {
    u8 unknown_0[0x334];
    Ref<PointEffect> pointEffect_334;
    Ref<PointEffect> pointEffect_338;
    u8 unknown_33C[0x128];
    Ref<Object_3> field_464;
};
static_assert(sizeof(MParatrooper) == 0x468);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
#pragma pack(pop)
}
