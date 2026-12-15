// xmission6f8830e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission6f8830e {
#pragma pack(push, 1)
struct CommandClass;
struct CommandRegistry;
struct CommandList;
struct Object_4;

struct CommandClass {
    u32 table;
    s32 field_4;
};
static_assert(sizeof(CommandClass) == 0x8);
struct CommandRegistry {
    u32 table;
};
static_assert(sizeof(CommandRegistry) == 0x4);
struct CommandList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandList) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<CommandClass> commandClass_8;
};
static_assert(sizeof(Object_4) == 0xC);
#pragma pack(pop)
}
