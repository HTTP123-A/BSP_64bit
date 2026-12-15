// xscripta38a50m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta38a50m {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct Object_2;
struct LuaStateOwner;
struct Object_6;
struct AiGroup;
struct Object_8;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_6>> field_4;
    Ref<Object_8> field_8;
    s32 field_C;
    String field_10;
    LuaObject field_18;
    u8 unknown_1C[0x10];
    LuaObject field_2C;
};
static_assert(sizeof(Object_2) == 0x30);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_6 {
    u8 unknown_0[0x16C];
    Ref<AiGroup> aiGroup_16C;
};
static_assert(sizeof(Object_6) == 0x170);
struct AiGroup {
    u8 unknown_0[0x5648];
    u8 field_5648;
    u8 unknown_5649[0x3];
};
static_assert(sizeof(AiGroup) == 0x564C);
struct Object_8 {
    Ref<AiGroup> aiGroup_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
