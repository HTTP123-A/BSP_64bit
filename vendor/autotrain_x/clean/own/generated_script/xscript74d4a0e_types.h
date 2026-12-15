// xscript74d4a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript74d4a0e {
#pragma pack(push, 1)
struct VehicleClass;
struct EffectHandle;
struct Object_4;
struct SizedStoragePool;
struct MissionLuaVariant;

struct VehicleClass {
    u8 unknown_0[0x138];
    Ref<Object_4> field_138;
    s32 length;
    u8 unknown_140[0xC];
    Ref<Object_4> field_14C;
};
static_assert(sizeof(VehicleClass) == 0x150);
struct EffectHandle {
    Ref<char> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MissionLuaVariant {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(MissionLuaVariant) == 0x8);
#pragma pack(pop)
}
