// xrenderb39880f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb39880f {
#pragma pack(push, 1)
struct ShaderSource;
struct ShaderBuilder;
struct Object_4;
struct Object_5;

struct ShaderSource {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(ShaderSource) == 0x8);
struct ShaderBuilder {
    u8 unknown_0[0x34];
    u32 field_34;
    u8 unknown_38[0x14];
    ShaderSource field_4C;
    u8 unknown_54[0x18];
    u8 field_6C;
    u8 unknown_6D[0x3];
    Ref<Object_5> field_70;
    Ref<Object_4> field_74;
    u8 unknown_78[0x20];
    u8 field_98;
    u8 unknown_99[0xB];
    u32 field_A4;
    u8 field_A8;
    u8 field_A9;
    u8 unknown_AA[0x2];
};
static_assert(sizeof(ShaderBuilder) == 0xAC);
struct Object_4 {
    u8 unknown_0[0x15];
    u8 field_15;
    u8 unknown_16[0x1B];
    u8 field_31;
    u8 unknown_32[0xBA];
    s32 field_EC;
    u8 unknown_F0[0x8];
    String field_F8;
    u8 unknown_100[0xC];
    s32 field_10C;
};
static_assert(sizeof(Object_4) == 0x110);
struct Object_5 {
    u8 unknown_0[0x1D];
    u8 field_1D;
    u8 unknown_1E[0x14];
    u8 field_32;
    u8 unknown_33[0xB9];
    s32 field_EC;
    u8 unknown_F0[0x8];
    String field_F8;
};
static_assert(sizeof(Object_5) == 0x100);
#pragma pack(pop)
}
