// xsounda781c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda781c0e {
#pragma pack(push, 1)
struct StreamedDialogLogicalProfileB;
struct LogicalDialogRecord;
struct Object_4;

struct StreamedDialogLogicalProfileB {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    float field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    float field_44;
    s32 field_48;
    u8 field_4C;
    u8 field_4D;
    u8 field_4E;
    u8 unknown_4F[0x1];
    s32 field_50;
    float field_54;
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(StreamedDialogLogicalProfileB) == 0x5C);
struct LogicalDialogRecord {
    u8 unknown_0[0x8];
    String field_8;
    Ref<Object_4> field_10;
    float field_14;
};
static_assert(sizeof(LogicalDialogRecord) == 0x18);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
