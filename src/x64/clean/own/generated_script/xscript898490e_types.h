// xscript898490e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript898490e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct ObjectHandle;
struct Object_6;
struct GameEntity;
struct Object_8;
struct CommandRegistry;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u16 words;
    u16 field_2;
    s32 kind;
    float index;
    float accuracy20percentRange;
    float tracked;
    float owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    LuaObject field_40;
};
static_assert(sizeof(Object_6) == 0x58);
struct GameEntity {
    u8 unknown_0[0x1];
    char field_1;
    u8 unknown_2[0x1DE];
};
static_assert(sizeof(GameEntity) == 0x1E0);
struct Object_8 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_8) == 0x19D0);
struct CommandRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandRegistry) == 0x4);
#pragma pack(pop)
}
