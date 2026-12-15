// xscripta70000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta70000e {
#pragma pack(push, 1)
struct Length_error_std;
struct FontRegistry;
struct LuaObject;
struct Object_5;
struct LuaStateOwner;
struct LuaReference;
struct Object_8;
struct Object_9;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct FontRegistry {
    u8 unknown_0[0x4];
    Length_error_std field_4;
};
static_assert(sizeof(FontRegistry) == 0xC);
struct LuaObject {
    u8 unknown_0[0x14];
    s32 owned;
    u8 accuracy50percentRange;
    u8 unknown_19[0x3];
};
static_assert(sizeof(LuaObject) == 0x1C);
struct Object_5 {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_9>> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
#pragma pack(pop)
}
