// xscript73f9c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript73f9c0e {
#pragma pack(push, 1)
struct NamedKeyArray;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct LandConvoy;
struct Object_8;
struct Object_9;
struct SizedStoragePool;

struct NamedKeyArray {
    u8 unknown_0[0x10];
    Ref<Ref<Object_3>> field_10;
    u32 field_14;
};
static_assert(sizeof(NamedKeyArray) == 0x18);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x3A8];
    u8 field_3A8;
    u8 unknown_3A9[0x3];
};
static_assert(sizeof(Object_4) == 0x3AC);
struct Object_5 {
    u8 unknown_0[0x3A8];
    u8 field_3A8;
    u8 unknown_3A9[0x3];
};
static_assert(sizeof(Object_5) == 0x3AC);
struct LandConvoy {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x33C];
    s32 field_344;
    u8 unknown_348[0x20];
    float field_368;
};
static_assert(sizeof(LandConvoy) == 0x36C);
struct Object_8 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
