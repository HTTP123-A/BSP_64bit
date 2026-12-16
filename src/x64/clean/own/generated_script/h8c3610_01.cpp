// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h8c3610_calls.h"

namespace game::h8c3610 {
namespace {
// 8C3610
s32 LuaBinding_GetDevice(LuaBinding* self) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 23, 1);
    auto* characters = string.characters.get();
    if (characters) {
        const s32 value = string.length + 1;
        std::memcpy(characters, pointer<void>(kText_luaMW_GetDevice_failed), u32(value));
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value, 1);
    }
    if (!(g_F886BC & 1)) {
        global<u32>(game::exe::var::data::data_F886BC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters2 = string.characters.get();
        g_F886B8 = 0;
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
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject2);
    auto* child_48 = fromLuaTable->field_48.get();
    String string2{};
    if (!child_48) {
        exe::LuaObject_PushNil(&luaObject);
    }
    else {
        bool leave = false;
        do {
            if (callVirtual<bool>(child_48, 23, {30}) && child_48->field_38C == integer) {
                leave = true;
                break;
            }
            child_48 = child_48->field_44.get();
        } while (child_48);
        if (!leave) {
            exe::LuaObject_PushNil(&luaObject);
        }
        else {
            const s32 fromInt = exe::NativeString_FromInt(&string2, child_48->field_174);
            exe::LuaObject_PushValue(exe::LuaObject_GetByNativeString(exe::LuaObject_GetByLiteral(&luaObject, &luaObject3, kText_thisTable), &luaObject2, fromInt));
            exe::LuaObject_Destruct(&luaObject2);
            exe::LuaObject_Destruct(&luaObject3);
            string2.destroy();
        }
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_GetDevice), "auto_script", "LuaBinding_GetDevice", GAME_MEMBER(LuaBinding_GetDevice)},
};
const bool installed = install(rows);
}  // namespace
}
