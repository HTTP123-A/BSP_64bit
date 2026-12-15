// xmixedbf3a80r_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmixedbf3a80r {
#pragma pack(push, 1)
struct PhysicalDirectory;
struct Object_2;
struct Object_4;
struct SizedStoragePool;

struct PhysicalDirectory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PhysicalDirectory) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_4 {
    u8 unknown_0[0x78];
    u8 field_78;
    u8 unknown_79[0x3];
};
static_assert(sizeof(Object_4) == 0x7C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
