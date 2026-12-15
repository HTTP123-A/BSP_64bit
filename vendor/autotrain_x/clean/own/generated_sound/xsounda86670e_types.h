// xsounda86670e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda86670e {
#pragma pack(push, 1)
struct SoundStream;
struct Object_2;
struct Object_3;
struct DialogTable;

struct SoundStream {
    u8 unknown_0[0x3C];
    Ref<DialogTable> dialogTable_3C;
    u8 unknown_40[0x8];
    Ref<Object_2> field_48;
};
static_assert(sizeof(SoundStream) == 0x4C);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct DialogTable {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(DialogTable) == 0x10);
#pragma pack(pop)
}
