// xscriptbd47b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptbd47b0e {
#pragma pack(push, 1)
struct LuaStateOwner;
struct LuaObjectVector;
struct LuaObject;
struct LuaReader;
struct Object_6;
struct LuaObjectHolder;

struct LuaStateOwner {
    s32 ownsState;
    s32 state;
    s32 stackTop;
    u8 placeShift;
    u8 unknown_D[0x3];
    u8 field_10;
    u8 unknown_11[0x3];
    s32 places;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    u8 unknown_34[0x4CC];
    s32 field_500;
    s32 field_504;
    u8 unknown_508[0xC];
    s32 field_514;
    s32 field_518;
    s32 field_51C;
    u8 unknown_520[0x4];
    s32 field_524;
    s32 field_528;
    s32 field_52C;
};
static_assert(sizeof(LuaStateOwner) == 0x530);
struct LuaObjectVector {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<LuaObject> luaObject_8;
};
static_assert(sizeof(LuaObjectVector) == 0xC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaReader {
    u8 unknown_0[0x4];
    LuaObjectVector field_4;
};
static_assert(sizeof(LuaReader) == 0x10);
struct Object_6 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct LuaObjectHolder {
    u8 unknown_0[0x4];
    Object_6 field_4;
};
static_assert(sizeof(LuaObjectHolder) == 0x10);
#pragma pack(pop)
}
