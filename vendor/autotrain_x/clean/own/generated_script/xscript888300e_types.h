// xscript888300e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript888300e {
#pragma pack(push, 1)
struct MissionLuaCallQueue;
struct MissionLuaHost;
struct Object_3;
struct LuaObject;

struct MissionLuaCallQueue {
    u8 unknown_0[0x4];
    s32 prev;
};
static_assert(sizeof(MissionLuaCallQueue) == 0x8);
struct MissionLuaHost {
    s32 vptr;
    Ref<Object_3> luaMachine;
    MissionLuaCallQueue deferredCalls;
};
static_assert(sizeof(MissionLuaHost) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct LuaObject {
    float words;
    float kind;
    float index;
};
static_assert(sizeof(LuaObject) == 0xC);
#pragma pack(pop)
}
