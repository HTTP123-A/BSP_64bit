// xscript6eb6b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6eb6b0e {
#pragma pack(push, 1)
struct BSP;
struct LuaObject;
struct LuaReference;
struct LuaVariantVector;
struct MissionLua;
struct MissionLuaVariantMap;
struct LuaVariantPair;

struct BSP {
    u8 unknown_0[0xDC];
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
};
static_assert(sizeof(BSP) == 0xEC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct MissionLuaVariantMap {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x4];
    MissionLua field_10;
};
static_assert(sizeof(MissionLuaVariantMap) == 0x14);
struct LuaVariantPair {
    u8 unknown_0[0x10];
    MissionLua field_10;
};
static_assert(sizeof(LuaVariantPair) == 0x14);
#pragma pack(pop)
}
