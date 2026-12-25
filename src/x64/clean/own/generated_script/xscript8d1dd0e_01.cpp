// xscript8d1dd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8d1dd0e_calls.h"

namespace game::xscript8d1dd0e {
namespace {
// 8D1DD0
s32 LuaBinding_PerfTimingEnd(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_PerfTimingEnd_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0))));
    auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(exe::PerfTimingRegistry_GetSingleton(0) + 16, &string);
    const s32 value = *index - 1;
    *index = value;
    if (value == 0) {
        auto* result = exe::function_8CFB20(exe::PerfTimingRegistry_GetSingleton(0) + 4, &string);
        const s32 result2 = *result;
        if (result2 != 0) {
            exe::free(result2);
            *result = 0;
        }
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    auto* characters = string.characters.get();
    s32 returnBlock{};
    if (!characters) {
        returnBlock = resultCount;
    }
    else {
        const s32 value2 = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
    }
    exe::LuaObject_Destruct(&luaObject, returnBlock);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_PerfTimingEnd), "auto_script", "LuaBinding_PerfTimingEnd", GAME_MEMBER(LuaBinding_PerfTimingEnd)},
};
const bool installed = install(rows);
}  // namespace
}
