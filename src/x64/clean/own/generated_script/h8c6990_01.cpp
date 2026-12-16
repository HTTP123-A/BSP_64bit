// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h8c6990_calls.h"

namespace game::h8c6990 {
namespace {
// 8C6990
s32 LuaBinding_RemoveListener(LuaBinding* self) {
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 28, 1);
    auto* characters = string2.characters.get();
    if (characters) {
        const s32 value = string2.length + 1;
        std::memcpy(characters, pointer<void>(kText_luaMW_RemoveListener_failed), u32(value));
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value, 1);
    }
    String string{};
    if (!(g_F8879C & 1)) {
        global<u32>(game::exe::var::data::data_F8879C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters2 = string.characters.get();
        g_F88798 = 0;
        if (characters2) {
            const s32 value2 = string.length + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters2), characters2, value2, 1);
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
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1)));
    String string3{};
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::NativeString_Assign(&string3, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0)));
    exe::function_1252BB6(g_F8A0C4, &string3, &string);
    string3.destroy();
    exe::LuaObject_Destruct(&luaObject3);
    string.destroy();
    exe::LuaObject_Destruct(&luaObject2);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_RemoveListener), "auto_script", "LuaBinding_RemoveListener", GAME_MEMBER(LuaBinding_RemoveListener)},
};
const bool installed = install(rows);
}  // namespace
}
