// xships90f1a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships90f1a0e {
#pragma pack(push, 1)
struct Object_2;
struct MissionScoring;
struct Object_3;
struct Object_4;
struct UnitInstance;
struct Object_7;

struct Object_2 {
    u8 unknown_0[0x144];
    Ref<u16> field_144;
    s32 field_148;
    u8 unknown_14C[0x4];
    u32 field_150;
    u8 unknown_154[0x130];
};
static_assert(sizeof(Object_2) == 0x284);
struct MissionScoring {
    Object_2 vtable[1];
};
static_assert(sizeof(MissionScoring) == 0x284);
struct Object_3 {
    u8 unknown_0[0xB8];
    Ref<Object_4> field_B8;
};
static_assert(sizeof(Object_3) == 0xBC);
struct Object_4 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_4) == 0x18);
struct UnitInstance {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0xA];
    u32 field_180;
    u8 unknown_184[0x1EC];
    float field_370;
};
static_assert(sizeof(UnitInstance) == 0x374);
struct Object_7 {
    u8 unknown_0[0x48];
    Ref<s32> field_48;
};
static_assert(sizeof(Object_7) == 0x4C);
#pragma pack(pop)
}
