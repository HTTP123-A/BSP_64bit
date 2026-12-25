// xscript8ae760e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8ae760e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xscript8ae760e {
namespace {
// 8AE760
AirOpsBlock* LuaBinding_GetAirbaseOrders(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_GetAirbaseOrders_failed));
    string.destroy();
    if (!(g_F8824C & 1)) {
        global<u32>(game::exe::var::data::data_F8824C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88248 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* unit = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    auto* block = unit ? exe::AirOps_GetBlock(unit, 0) : nullptr;
    exe::LuaObject_Destruct(&luaObject2, block);
    if (!::script::gone(block, "GetAirbaseOrders", "that is no living air base")) {
        exe::LuaObject_PushBoolean(&luaObject, block->field_E0);
        exe::LuaObject_PushBoolean(&luaObject, block->field_E1);
        exe::LuaObject_PushInteger(&luaObject, block->field_E4);
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8AE900
AirOpsBlock* LuaBinding_SetAirbaseOrders(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SetAirbaseOrders_failed));
    string.destroy();
    if (!(g_F88254 & 1)) {
        global<u32>(game::exe::var::data::data_F88254) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88250 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    auto* unit = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject5, 0));
    auto* block = unit ? exe::AirOps_GetBlock(unit, 0) : nullptr;
    exe::LuaObject_Destruct(&luaObject5, block);
    if (::script::gone(block, "SetAirbaseOrders", "that is no living air base")) {
        auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
        exe::LuaObject_Destruct(&luaObject, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject4, 3);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* argumentAt2 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 2);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* argumentAt3 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1);
    const s32 integer = exe::LuaObject_GetInteger(argumentAt);
    const bool boolean = exe::LuaObject_GetBoolean(argumentAt2);
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::AirOpsBlock_SetOrders(block, exe::LuaObject_GetBoolean(argumentAt3), boolean, integer))));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_GetAirbaseOrders), "auto_script", "LuaBinding_GetAirbaseOrders", GAME_MEMBER(LuaBinding_GetAirbaseOrders)},
    {EXE_ROW(fn::script::LuaBinding_SetAirbaseOrders), "auto_script", "LuaBinding_SetAirbaseOrders", GAME_MEMBER(LuaBinding_SetAirbaseOrders)},
};
const bool installed = install(rows);
}  // namespace
}
