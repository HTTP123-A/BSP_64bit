// xships4060e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4060e0e {
#pragma pack(push, 1)
struct DYN;
struct Object_2;
struct Object_3;
struct Object_4;

struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Object_2 {
    s32 field_0;
    Ref<DYN> dyn_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    float field_20;
};
static_assert(sizeof(Object_2) == 0x24);
struct Object_3 {
    u8 unknown_0[0x24];
    u32 field_24;
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_4 {
    u8 unknown_0[0x1400];
    u16 items_1400[1];
    u8 unknown_1402[0xFE];
    u16 field_1500;
    u8 unknown_1502[0x2];
};
static_assert(sizeof(Object_4) == 0x1504);
#pragma pack(pop)
}
