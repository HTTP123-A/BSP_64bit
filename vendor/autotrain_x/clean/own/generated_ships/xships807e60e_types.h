// xships807e60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships807e60e {
#pragma pack(push, 1)
struct SensorGuiRangeList;
struct Object_2;
struct SensorTableRow;
struct Object_4;
struct Object_5;

struct SensorGuiRangeList {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(SensorGuiRangeList) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
struct SensorTableRow {
    u8 unknown_0[0x54];
    SensorGuiRangeList field_54;
};
static_assert(sizeof(SensorTableRow) == 0x60);
struct Object_4 {
    Ref<Ref<Object_5>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
