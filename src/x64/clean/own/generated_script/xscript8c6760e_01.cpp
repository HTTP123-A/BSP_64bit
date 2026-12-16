// xscript8c6760e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8c6760e_calls.h"

namespace game::xscript8c6760e {
namespace {
// 8C6760
char* LuaBinding_AddListener(LuaBinding* self) {
    String string2{};
    string2.construct(pointer<char>(kText_luaMW_AddListener_failed));
    string2.destroy();
    String string{};
    if (!(g_F88794 & 1)) {
        global<u32>(game::exe::var::data::data_F88794) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88790 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject2{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject2);
    LuaObject luaObject3{};
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject3, 1)));
    String string3{};
    LuaObject luaObject4{};
    exe::NativeString_Assign(&string3, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject4, 0)));
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 2);
    exe::WarningManager_AddListener_placed(g_F8A0C4, &string3, &string, &luaObject);
    auto* characters2 = string3.characters.get();
    if (characters2) {
        char* p2 = pointer<char>(string3.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
    }
    auto* destruct = exe::LuaObject_Destruct(&luaObject4, characters2);
    string.destroy();
    exe::LuaObject_Destruct(&luaObject3, destruct);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject2);
    exe::LuaObject_Destruct(&luaObject2, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AddListener), "auto_script", "LuaBinding_AddListener", GAME_MEMBER(LuaBinding_AddListener)},
};
const bool installed = install(rows);
}  // namespace
}
