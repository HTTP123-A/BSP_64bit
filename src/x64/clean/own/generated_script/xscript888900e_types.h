// xscript888900e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript888900e {
#pragma pack(push, 1)
struct LuaObject;
struct Object_2;
struct LuaValue;
struct ObjectHandle;

struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct LuaValue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaValue) == 0x4);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
#pragma pack(pop)
}
