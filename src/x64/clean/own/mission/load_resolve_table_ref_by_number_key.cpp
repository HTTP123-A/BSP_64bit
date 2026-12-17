// by hand: fix_menu, 15.12.2026; the judge: proven
#include "load_resolve_table_ref_by_number_key_calls.h"

namespace game::mission_load_resolve_table_ref_by_number_key {
namespace {
// 6AE400
void MissionLoad_ResolveTableRefByNumberKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject5 = argumentObject<LuaObject>(1);
    const s32 value = s32(luaObject5.owned);
    LuaObject luaObject2{};
    exe::LuaObject_GetByIndex(&luaObject5, &luaObject2, value);
    String string{};
    String string3{};
    exe::NativeString_Substring(exe::NativeString_Assign(&string3, exe::LuaObject_GetString(&luaObject2)), &string, 3, 0x7fffffff);
    string3.destroy();
    LuaObject luaObject{};
    exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject);
    String string2{};
    String string4{};
    String string5{};
    LuaObject luaObject3{};
    LuaObject luaObject4{};
    while (string.length != 0) {
        auto* substring = exe::NativeString_Substring(&string, &string4, 1, 1);
        auto* characters = substring->characters.get();
        bool yes{};
        if (!characters) {
            yes = false;
        }
        else {
            yes = exe::stricmp(characters, s32(game::exe::var::rdata::rdata_CF828C)) == 0;
        }
        string4.destroy();
        auto* characters2 = string.characters.get();
        const s32 value2 = yes + 1;
        s32 length2 = string.length;
        if (characters2 && length2 != 0) {
            const s32 strcspn = exe::strcspn(characters2 + 1, s32(game::exe::var::rdata::rdata_CF100C));
            length2 = string.length;
            const s32 value3 = strcspn + 1;
            if (value3 != length2 && value3 != -1) length2 = value3;
        }
        exe::NativeString_Substring(&string, &string2, value2, length2 - value2);
        auto* substring2 = exe::NativeString_Substring(&string, &string5, length2, 0x7fffffff);
        string.assign(*substring2);
        string5.destroy();
        LuaObject* luaObject6{};
        if (!yes) {
            exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByNativeString(&luaObject, &luaObject4, &string2));
            luaObject6 = &luaObject4;
        }
        else {
            auto* characters3 = string2.characters.get();
            if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_E198FC);
            exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByIndex(&luaObject, &luaObject3, s32(exe::function_BFA66C(characters3))));
            luaObject6 = &luaObject3;
        }
        exe::LuaObject_Destruct(luaObject6);
        string2.destroy();
    }
    exe::LuaObject_SetObjectAtIndex(&luaObject5, value, &luaObject);
    exe::LuaObject_Destruct(&luaObject);
    string.destroy();
    exe::LuaObject_Destruct(&luaObject2);
    exe::LuaObject_Destruct(&luaObject5);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveTableRefByNumberKey), "mission_load_resolve_table_ref_by_number_key", "MissionLoad_ResolveTableRefByNumberKey", GAME_STDCALL(MissionLoad_ResolveTableRefByNumberKey)},
};
const bool installed = install(rows);
}  // namespace
}
