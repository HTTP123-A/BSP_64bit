// xscript88b6d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript88b6d0e {
#pragma pack(push, 1)
struct SessionMessage;
struct LuaObject;
struct SizedStoragePool;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    String name;
    s32 entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
