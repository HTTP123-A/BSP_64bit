// xscript6eb6b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6eb6b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6eb6b0e {
namespace {
// 6EB6B0
s32 CatapultClass_ReadLuaFields(BSP* self, LuaObject* luaObject) {
    exe::GunClass_ReadLuaFields(self, luaObject);
    self->field_E0 = 8.0f;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->field_DC = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_VertRotAngle), 0);
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_E4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_PlaneStartPosZ), 0);
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_E8 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_PlaneStartPosY), 2.0f);
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 6ED890
u8 LuaVariantMap_KeyLess(s32 arg1, s32 arg2) {
    return exe::lua_key_less(arg1, arg2);
}

// 6EDF00
void LuaVariantVector_PushBack(LuaVariantVector* self, s32 arg1) {
    const s32 capacity = self->capacity;
    if (self->size == capacity) {
        s32 value = capacity * 2;
        if (value <= 1) value = 1;
        exe::LuaVariantVector_Reserve(self, value);
    }
    MissionLua* missionLua = pointer<MissionLua>(self->data + self->size * 20);
    if (missionLua) exe::variant_copy_construct(missionLua, arg1);
    ++self->size;
}

// 6EE040
void MissionLuaVariantMap_DestroyNode(MissionLuaVariantMap* self) {
    exe::variant_destruct(&self->field_10);
    self->field_4.destroy();
}

// 6EE150
LuaVariantPair* LuaVariantPair_CopyConstruct(LuaVariantPair* self, s32 arg1) {
    exe::lua_key_copy(self, arg1);
    exe::variant_copy_construct(&self->field_10, arg1 + 16);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::CatapultClass_ReadLuaFields), "auto_script", "CatapultClass_ReadLuaFields", GAME_MEMBER(CatapultClass_ReadLuaFields)},
    {EXE_ROW(fn::script::LuaVariantMap_KeyLess), "auto_script", "LuaVariantMap_KeyLess", GAME_STDCALL(LuaVariantMap_KeyLess)},
    {EXE_ROW(fn::luaVariantVector::pushBack), "auto_script", "LuaVariantVector_PushBack", GAME_MEMBER(LuaVariantVector_PushBack)},
    {EXE_ROW(fn::script::BSP_MissionLuaVariantMap_DestroyNode), "auto_script", "MissionLuaVariantMap_DestroyNode", GAME_MEMBER(MissionLuaVariantMap_DestroyNode)},
    {EXE_ROW(fn::script::LuaVariantPair_CopyConstruct), "auto_script", "LuaVariantPair_CopyConstruct", GAME_MEMBER(LuaVariantPair_CopyConstruct)},
};
extern "C" const x32::Fn k3a_006EDF00 = GAME_MEMBER(LuaVariantVector_PushBack); extern "C" void k3_006EDF00(x32::Cpu& c) { k3a_006EDF00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006EE040 = GAME_MEMBER(MissionLuaVariantMap_DestroyNode); extern "C" void k3_006EE040(x32::Cpu& c) { k3a_006EE040(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
