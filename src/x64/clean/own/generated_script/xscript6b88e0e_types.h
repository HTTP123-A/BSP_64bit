// xscript6b88e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6b88e0e {
#pragma pack(push, 1)
struct LuaVariantVector;
struct MissionLuaVariant;
struct LuaVariantVectorHolder;
struct LuaMachine;

struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct MissionLuaVariant {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaVariant) == 0x4);
struct LuaVariantVectorHolder {
    u8 unknown_0[0x4];
    s32 field_4;
    LuaVariantVector field_8;
};
static_assert(sizeof(LuaVariantVectorHolder) == 0x14);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
