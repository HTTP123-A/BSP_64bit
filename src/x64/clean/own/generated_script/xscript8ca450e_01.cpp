// xscript8ca450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8ca450e_calls.h"

namespace game::xscript8ca450e {
namespace {
// 8CA450
s32 LuaBinding_GetRawText(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_GetRawText_failed));
    string.destroy();
    if (!(g_F88830 & 1)) {
        global<u32>(game::exe::var::data::data_F88830) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8882C = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 widgetFromStringArg = exe::LuaGui_FindWidgetFromStringArg(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0), (addressOf(self) & 0xFFFFFF00u) | 2);
    exe::LuaObject_Destruct(&luaObject2, widgetFromStringArg);
    exe::LuaObject_PushNativeString(&luaObject, widgetFromStringArg + 244);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_GetRawText), "auto_script", "LuaBinding_GetRawText", GAME_MEMBER(LuaBinding_GetRawText)},
};
const bool installed = install(rows);
}  // namespace
}
