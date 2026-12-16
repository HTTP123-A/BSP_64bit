// xscript8c3610e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8c3610e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8c3610e {
namespace {
// 8C5CD0
// to polish: 2 places without a name
s32 LuaBinding_TempAddAnim(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_TempAddAnim_failed));
    string.destroy();
    if (!(g_F8876C & 1)) {
        global<u32>(game::exe::var::data::data_F8876C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88768 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, at<s32>(&string, 8));
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    OnGameStack<Object_2, 20> local_;
    Object_2& local = *local_.get();
    exe::LuaObject_ArgumentAt(&luaObject, &local, 0);
    exe::TrafficManager_TempAddAnim_placed(g_E188A8->trafficManager_21D0, 1, &local);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_TempAddAnim), "auto_script", "LuaBinding_TempAddAnim", GAME_MEMBER(LuaBinding_TempAddAnim)},
};
const bool installed = install(rows);
}  // namespace
}
