// xscript928920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript928920e {
#pragma pack(push, 1)
struct ScriptEntity;
struct LuaObject;

struct ScriptEntity {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x4];
    u32 field_178;
};
static_assert(sizeof(ScriptEntity) == 0x17C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
#pragma pack(pop)
}
