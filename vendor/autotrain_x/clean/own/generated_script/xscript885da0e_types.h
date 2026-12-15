// xscript885da0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript885da0e {
#pragma pack(push, 1)
struct MissionLua;
struct LuaMachine;
struct MissionLuaVariant;
struct MissionScript;
struct SizedStoragePool;

struct MissionLua {
    u8 unknown_0[0x4];
    s32 tag;
    Ref<MissionLuaVariant> numVal;
};
static_assert(sizeof(MissionLua) == 0xC);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct MissionLuaVariant {
    Ref<MissionLuaVariant> missionLuaVariant_0;
    Ref<MissionLuaVariant> missionLuaVariant_4;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0xC];
    u32 field_1C;
};
static_assert(sizeof(MissionLuaVariant) == 0x20);
struct MissionScript {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScript) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
