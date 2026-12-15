// xweapons442840e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons442840e {
#pragma pack(push, 1)
struct GunRecord;
struct Object_2;
struct GunRecordArray;
struct Object_4;

struct GunRecord {
    u32 table;
    float field_4;
    float field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    s32 field_34;
    s32 field_38;
    u32 field_3C;
};
static_assert(sizeof(GunRecord) == 0x40);
struct Object_2 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    s32 field_34;
    s32 field_38;
    u32 field_3C;
};
static_assert(sizeof(Object_2) == 0x40);
struct GunRecordArray {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(GunRecordArray) == 0xC);
struct Object_4 {
    u8 items_0[72];
};
static_assert(sizeof(Object_4) == 0x48);
#pragma pack(pop)
}
