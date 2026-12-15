// xscript6e02c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6e02c0e {
#pragma pack(push, 1)
struct BSP;
struct LuaObject;
struct BombClass;
struct EffectHandle;
struct Object_5;
struct Skill;
struct Object_7;

struct BSP {
    u8 unknown_0[0xE8];
    Ref<LuaObject> luaObject_E8[1];
    u8 unknown_EC[0x9C];
    s32 field_188;
};
static_assert(sizeof(BSP) == 0x18C);
struct LuaObject {
    u8 unknown_0[0x4];
    u32 kind;
};
static_assert(sizeof(LuaObject) == 0x8);
struct BombClass {
    u8 unknown_0[0xD4];
    Ref<Object_5> field_D4;
};
static_assert(sizeof(BombClass) == 0xD8);
struct EffectHandle {
    Ref<LuaObject> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Skill {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Skill) == 0x4);
struct Object_7 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_7) == 0x1FE8);
#pragma pack(pop)
}
