// xscript8d2340e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8d2340e_calls.h"

namespace game::xscript8d2340e {
namespace {
// 8D2340
char* LuaBinding_RemoveStoredHint(LuaBinding* self) {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_RemoveStoredHint_failed));
    string2.destroy();
    String string{};
    if (!(g_F88920 & 1)) {
        global<u32>(game::exe::var::data::data_F88920) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8891C = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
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
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    exe::AwardTracker_RemoveStoredHint(exe::AwardTracker_GetSingleton(0), &string);
    auto* characters2 = string.characters.get();
    if (characters2) {
        char* p2 = pointer<char>(string.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, characters2);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8D2BB0
char* LuaBinding_IsHintStored(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_IsHintStored_failed));
    string.destroy();
    if (!(g_F88940 & 1)) {
        global<u32>(game::exe::var::data::data_F88940) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8893C = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    String string2{};
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 assign = exe::NativeString_Assign(&string2, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    exe::LuaObject_PushBoolean(&luaObject, exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), assign));
    auto* characters2 = string2.characters.get();
    if (characters2) {
        char* p2 = pointer<char>(string2.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, characters2);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_RemoveStoredHint), "auto_script", "LuaBinding_RemoveStoredHint", GAME_MEMBER(LuaBinding_RemoveStoredHint)},
    {EXE_ROW(fn::script::LuaBinding_IsHintStored), "auto_script", "LuaBinding_IsHintStored", GAME_MEMBER(LuaBinding_IsHintStored)},
};
const bool installed = install(rows);
}  // namespace
}
