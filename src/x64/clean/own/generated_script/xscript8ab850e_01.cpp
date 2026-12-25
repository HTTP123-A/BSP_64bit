// xscript8ab850e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8ab850e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xscript8ab850e {
namespace {
// 8AB850
// to polish: 6 places without a name
Session* LuaBinding_SetRoleAvailable(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SetRoleAvailable_failed));
    string.destroy();
    if (!(g_F8817C & 1)) {
        global<u32>(game::exe::var::data::data_F8817C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88178 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[20]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, advance(&luaObject, 40));
    LuaObject luaObject2{};
    auto* ptrField = exe::LuaTable_GetPtrField(exe::LuaObject_ArgumentAt(advance(&luaObject, 40), &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, ptrField);
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(advance(&luaObject, 40), &luaObject, 1));
    exe::LuaObject_Destruct(&luaObject, integer);
    auto* integer2 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(advance(&luaObject, 40), &luaObject, 2));
    exe::LuaObject_Destruct(&luaObject, integer2);
    auto* game2 = g_E188A8.get();
    if (::script::gone(ptrField, "SetRoleAvailable")) {}
    else if (game2->sessionMode == 0) {
        callVirtual(ptrField, 82, {integer, integer2});
    }
    else if (exe::Game_GetEffectiveGameMode(game2) > 3u) {
        callVirtual(ptrField, 82, {integer, integer2});
        if (s32(addressOf(integer2)) <= 7) exe::Game_AssignPartyPlayerSlots(g_E188A8, 0);
    }
    else {
        exe::SessionMessage_ConstructBase(&luaObject, 76);
        luaObject.accuracy50percentRange = 0;
        luaObject.field_1A = 0;
        luaObject.kind = 1;
        luaObject.accuracy60percentRange = 0;
        luaObject.words = kTable_SessionMessage76;
        luaObject.accuracy70percentRange.address = addressOf(integer);
        luaObject.accuracy80percentRange.address = addressOf(integer2);
        exe::Session_RouteMessage(ptrField, &luaObject, 5, 0);
        luaObject.words = kTable_SessionMessageRoot;
    }
    auto* resultCount = exe::LuaObject_ResultCount(advance(&luaObject, 40));
    exe::LuaObject_Destruct(advance(&luaObject, 40), resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8AC9D0
s32 LuaBinding_Save() {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Save_failed));
    string.destroy();
    return 0;
}

// 8AD540
Session* LuaBinding_FailureRepairEnable(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_FailureRepairEnable_failed));
    string.destroy();
    if (!(g_F881FC & 1)) {
        global<u32>(game::exe::var::data::data_F881FC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F881F8 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    LuaObject luaObject2{};
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    if (::script::gone(fromLuaTable, "FailureRepairEnable")) {
        auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
        exe::LuaObject_Destruct(&luaObject, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
    callVirtual(fromLuaTable, 23, {6});
    LuaObject luaObject3{};
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 1));
    part<u8>(string.length, 0) = boolean;
    exe::LuaObject_Destruct(&luaObject3, boolean);
    exe::RepairTask_SetFailureRepairEnabled(&fromLuaTable->field_A20, string.length);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_SetRoleAvailable), "auto_script", "LuaBinding_SetRoleAvailable", GAME_MEMBER(LuaBinding_SetRoleAvailable)},
    {EXE_ROW(fn::script::LuaBinding_Save), "auto_script", "LuaBinding_Save", GAME_STDCALL(LuaBinding_Save)},
    {EXE_ROW(fn::script::LuaBinding_FailureRepairEnable), "auto_script", "LuaBinding_FailureRepairEnable", GAME_MEMBER(LuaBinding_FailureRepairEnable)},
};
const bool installed = install(rows);
}  // namespace
}
