// xsounda77d10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda77d10e {
#pragma pack(push, 1)
struct StreamedDialogPhysicalPair;
struct Object_2;
struct Object_3;
struct StreamedDialogConfiguration;
struct Object_5;
struct StreamedDialogLogical;
struct Object_8;

struct StreamedDialogPhysicalPair {
    Ref<Object_2> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(StreamedDialogPhysicalPair) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct StreamedDialogConfiguration {
    u8 unknown_0[0x18];
    Ref<Object_5> field_18;
};
static_assert(sizeof(StreamedDialogConfiguration) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct StreamedDialogLogical {
    s32 field_0;
    Ref<Object_8> field_4;
    String field_8;
    StreamedDialogConfiguration field_10;
    u8 unknown_2C[0x4];
    StreamedDialogConfiguration field_30;
};
static_assert(sizeof(StreamedDialogLogical) == 0x4C);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
