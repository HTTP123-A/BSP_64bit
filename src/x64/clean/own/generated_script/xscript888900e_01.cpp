// xscript888900e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript888900e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript888900e {
namespace {
// 888960
Object_2* lua_object_ptr_field_888960(LuaObject* self) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(self, &luaObject, kText_Ptr));
    exe::LuaObject_Destruct(&luaObject, toUserdata);
    return toUserdata;
}

// 8889C0
bool LuaValue_IsEntityHandle(LuaValue* self) {
    if (exe::LuaObject_IsTable(self)) {
        struct { LuaObject part; u8 rest[16]; } luaObject_{};
        LuaObject& luaObject = luaObject_.part;
        const bool isLightUserdata = exe::LuaObject_IsLightUserdata(exe::LuaObject_GetByName(self, &luaObject, kText_Ptr));
        exe::LuaObject_Destruct(&luaObject, isLightUserdata);
        if (isLightUserdata) {
            struct { LuaObject part; u8 rest[16]; } luaObject2_{};
            LuaObject& luaObject2 = luaObject2_.part;
            auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(self, &luaObject2, kText_Ptr));
            exe::LuaObject_Destruct(&luaObject2, toUserdata);
            if (toUserdata && callVirtual<bool>(toUserdata, 23, {1})) return true;
        }
    }
    return false;
}

// 888AA0
Object_2* ObjectHandle_FromLuaTable(ObjectHandle* self) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(self, &luaObject, kText_Ptr));
    exe::LuaObject_Destruct(&luaObject, toUserdata);
    return toUserdata;
}

// 888BE0
Object_2* lua_object_ptr_field_888BE0(LuaObject* self) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(self, &luaObject, kText_Ptr));
    exe::LuaObject_Destruct(&luaObject, toUserdata);
    return toUserdata;
}

// 888C40
bool lua_object_is_kind2_entity(LuaObject* self) {
    if (exe::LuaObject_IsTable(self)) {
        struct { LuaObject part; u8 rest[16]; } luaObject_{};
        LuaObject& luaObject = luaObject_.part;
        const bool isLightUserdata = exe::LuaObject_IsLightUserdata(exe::LuaObject_GetByName(self, &luaObject, kText_Ptr));
        exe::LuaObject_Destruct(&luaObject, isLightUserdata);
        if (isLightUserdata) {
            struct { LuaObject part; u8 rest[16]; } luaObject2_{};
            LuaObject& luaObject2 = luaObject2_.part;
            auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(self, &luaObject2, kText_Ptr));
            exe::LuaObject_Destruct(&luaObject2, toUserdata);
            if (toUserdata && callVirtual<bool>(toUserdata, 23, {2})) return true;
        }
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::lua_object_ptr_field_888960), "auto_script", "lua_object_ptr_field_888960", GAME_MEMBER(lua_object_ptr_field_888960)},
    {EXE_ROW(fn::script::BSP_LuaValue_IsEntityHandle), "auto_script", "LuaValue_IsEntityHandle", GAME_MEMBER(LuaValue_IsEntityHandle)},
    {EXE_ROW(fn::script::BSP_ObjectHandle_FromLuaTable), "auto_script", "ObjectHandle_FromLuaTable", GAME_MEMBER(ObjectHandle_FromLuaTable)},
    {EXE_ROW(fn::script::lua_object_ptr_field_888BE0), "auto_script", "lua_object_ptr_field_888BE0", GAME_MEMBER(lua_object_ptr_field_888BE0)},
    {EXE_ROW(fn::script::lua_object_is_kind2_entity_00888c40), "auto_script", "lua_object_is_kind2_entity", GAME_MEMBER(lua_object_is_kind2_entity)},
};
extern "C" const x32::Fn k3a_008889C0 = GAME_MEMBER(LuaValue_IsEntityHandle); extern "C" void k3_008889C0(x32::Cpu& c) { k3a_008889C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00888AA0 = GAME_MEMBER(ObjectHandle_FromLuaTable); extern "C" void k3_00888AA0(x32::Cpu& c) { k3a_00888AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00888C40 = GAME_MEMBER(lua_object_is_kind2_entity); extern "C" void k3_00888C40(x32::Cpu& c) { k3a_00888C40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
