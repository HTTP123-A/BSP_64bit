// xships6f8e70_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6f8e70 {
#pragma pack(push, 1)
struct Object_1;
struct CommandClass;
struct Object_3;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct CommandClass {
    s32 field_0;
};
static_assert(sizeof(CommandClass) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<CommandClass> commandClass_8;
};
static_assert(sizeof(Object_3) == 0xC);
#pragma pack(pop)
}
