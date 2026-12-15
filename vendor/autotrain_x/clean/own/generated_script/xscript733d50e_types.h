// xscript733d50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript733d50e {
#pragma pack(push, 1)
struct LuaArgsHolder;
struct LuaVariantVector;
struct AppPointerVector;
struct ShaderCache;
struct LuaStateOwner;
struct LuaObject;
struct SizedStoragePool;
struct Object_9;

struct LuaArgsHolder {
    Ref<LuaVariantVector> luaVariantVector_0;
};
static_assert(sizeof(LuaArgsHolder) == 0x4);
struct LuaVariantVector {
    s32 data;
};
static_assert(sizeof(LuaVariantVector) == 0x4);
struct AppPointerVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(AppPointerVector) == 0xC);
struct ShaderCache {
    u8 unknown_0[0x8];
    AppPointerVector field_8;
};
static_assert(sizeof(ShaderCache) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
