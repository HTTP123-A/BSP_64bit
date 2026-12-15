// xscripta37eb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta37eb0e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct VehicleClass;
struct Object_7;
struct Ai;
struct Object_9;
struct AiGroup;
struct Object_11;
struct Object_12;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0x3];
    float field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_5) == 0x8);
struct VehicleClass {
    u8 unknown_0[0x1];
    u8 items_1[7];
    float field_8;
};
static_assert(sizeof(VehicleClass) == 0xC);
struct Object_7 {
    u8 unknown_0[0xF8A8D4];
    u8 field_F8A8D4;
    u8 unknown_F8A8D5[0x3];
    float field_F8A8D8;
    float field_F8A8DC;
    float field_F8A8E0;
};
static_assert(sizeof(Object_7) == 0xF8A8E4);
struct Ai {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 field_1D;
    u8 field_1E;
    u8 unknown_1F[0x1];
};
static_assert(sizeof(Ai) == 0x20);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_11> field_8;
    s32 field_C;
    String field_10;
    LuaObject field_18;
    u8 unknown_1C[0x10];
    LuaObject field_2C;
};
static_assert(sizeof(Object_9) == 0x30);
struct AiGroup {
    u8 unknown_0[0x5648];
    u8 field_5648;
    u8 unknown_5649[0x3];
};
static_assert(sizeof(AiGroup) == 0x564C);
struct Object_11 {
    Ref<AiGroup> aiGroup_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x16C];
    Ref<AiGroup> aiGroup_16C;
};
static_assert(sizeof(Object_12) == 0x170);
#pragma pack(pop)
}
