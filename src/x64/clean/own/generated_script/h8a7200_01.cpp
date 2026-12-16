// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h8a7200_calls.h"

namespace game::h8a7200 {
namespace {
// 8A7200
s32 LuaBinding_NavigatorForceTorpedo(LuaBinding* self) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 35, 1);
    auto* characters = string.characters.get();
    if (characters) {
        const s32 value = string.length + 1;
        std::memcpy(characters, pointer<void>(kText_luaMW_NavigatorForceTorpedo_failed), u32(value));
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value, 1);
    }
    if (!(g_F8806C & 1)) {
        global<u32>(game::exe::var::data::data_F8806C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters2 = string.characters.get();
        g_F88068 = 0;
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
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0));
    exe::LuaObject_Destruct(&luaObject3);
    exe::NativeTaggedB6_ReadDword0C(&luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    u32 value3{};
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) <= 1) {
        value3 = 0u;
    }
    else {
        value3 = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1)) * 0x1000000;
        exe::LuaObject_Destruct(&luaObject2);
    }
    auto* child_48 = fromLuaTable->field_48.get();
    while (child_48) {
        if (callVirtual<bool>(child_48, 23, {32}) && child_48->field_3F4->field_80 == 7) {
            callVirtual(child_48, 118, {0, 0, 0});
            if (value3 >> 24 != 0u) break;
        }
        child_48 = child_48->field_44.get();
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_NavigatorForceTorpedo), "auto_script", "LuaBinding_NavigatorForceTorpedo", GAME_MEMBER(LuaBinding_NavigatorForceTorpedo)},
};
const bool installed = install(rows);
}  // namespace
}
