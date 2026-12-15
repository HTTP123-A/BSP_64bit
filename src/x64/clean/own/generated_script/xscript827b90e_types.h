// xscript827b90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript827b90e {
#pragma pack(push, 1)
struct SubmarineUnit;
struct Object_3;
struct UnitMessage;
struct SessionMessage;
struct Object_6;

struct SubmarineUnit {
    u8 unknown_0[0x36C];
    float field_36C;
};
static_assert(sizeof(SubmarineUnit) == 0x370);
struct Object_3 {
    u8 unknown_0[0x30];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_3) == 0x38);
struct UnitMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitMessage) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
    s32 field_24;
    s32 field_28;
    float position;
    float field_30;
    s32 field_34;
    UnitMessage field_38;
};
static_assert(sizeof(SessionMessage) == 0x3C);
struct Object_6 {
    u8 unknown_0[0x3C0];
    s32 field_3C0;
    float field_3C4;
};
static_assert(sizeof(Object_6) == 0x3C8);
#pragma pack(pop)
}
