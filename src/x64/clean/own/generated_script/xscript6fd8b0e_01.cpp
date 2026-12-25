// xscript6fd8b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6fd8b0e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xscript6fd8b0e {
namespace {
// 6FE6A0
Object_9* DestroyerClass_ReadLuaFields(VehicleClass* self, s32 arg1) {
    exe::ShipClass_ReadLuaFields(self, arg1);
    auto* singleton = exe::GameSettings_GetSingleton(0);
    auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton);
    const s32 value_C = shipTuningBlock->field_C;
    self->field_56C = value_C;
    self->field_568 = value_C;
    self->field_564 = value_C;
    self->field_560 = value_C;
    auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton));
    self->field_570 = shipTuningBlock2->field_8;
    return shipTuningBlock2;
}

// 6FE780
void LuaTable_ReadNumberOrDefault(LuaTable* self, float* to, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    exe::LuaObject_GetByName(&luaObject2, &luaObject, self);
    const bool isNil = exe::LuaObject_IsNil(&luaObject);
    float owned{};
    if (!isNil) {
        luaObject2.owned = exe::LuaObject_GetNumber(&luaObject);
        owned = luaObject2.owned;
    }
    else {
        owned = luaObject2.owned;
    }
    *to = owned;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isNil));
}

// 6FF170
void DummyKamikazePlaneClass_ReadLuaFields(DummyKamikazePlaneClass* self, LuaObject* luaObject) {
    exe::BombClass_ReadLuaFields(self, luaObject);
    OnGameStack<LuaObject, 24> luaObject2_;
    LuaObject& luaObject2 = *luaObject2_.get();
    luaObject2.owned = 1.0f;
    auto* p = &self->field_D8;
    exe::LuaObject_CopyConstruct(&luaObject2, luaObject);
    exe::LuaTable_ReadNumberOrDefault_placed(kText_OpenAfterTime, p, &luaObject2);
    LuaObject luaObject3{};
    const s32 orCreate = exe::VehicleClass_GetOrCreate(exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_KamikazePlaneClass)), 1, p);
    self->field_DC = orCreate;
    exe::LuaObject_Destruct(&luaObject3, orCreate);
    if (::script::gone(pointer<void>(orCreate), "device classes", "KamikazePlaneClass is no class")) return;
    String* string = pointer<String>(self->field_DC + 56);
    auto* string2 = &self->field_A0;
    string2->assign(*string);
}

// 700290
void LuaObject_ReadNumberFieldOr(LuaObject* self, float* to, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    exe::LuaObject_GetByName(&luaObject2, &luaObject, self);
    const bool isNil = exe::LuaObject_IsNil(&luaObject);
    float owned{};
    if (!isNil) {
        luaObject2.owned = exe::LuaObject_GetNumber(&luaObject);
        owned = luaObject2.owned;
    }
    else {
        owned = luaObject2.owned;
    }
    *to = owned;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isNil));
}

// 7003B0
void LuaObject_ReadNumberField(LuaObject* self, float* to, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    *to = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, &luaObject, self));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, 0));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::DestroyerClass_ReadLuaFields), "auto_script", "DestroyerClass_ReadLuaFields", GAME_MEMBER(DestroyerClass_ReadLuaFields)},
    {EXE_ROW(fn::script::BSP_LuaTable_ReadNumberOrDefault), "auto_script", "LuaTable_ReadNumberOrDefault", GAME_REGISTERS(LuaTable_ReadNumberOrDefault)},
    {EXE_ROW(fn::script::DummyKamikazePlaneClass_ReadLuaFields), "auto_script", "DummyKamikazePlaneClass_ReadLuaFields", GAME_MEMBER(DummyKamikazePlaneClass_ReadLuaFields)},
    {EXE_ROW(fn::script::BSP_LuaObject_ReadNumberFieldOr_00700290), "auto_script", "LuaObject_ReadNumberFieldOr", GAME_REGISTERS(LuaObject_ReadNumberFieldOr)},
    {EXE_ROW(fn::script::BSP_LuaObject_ReadNumberField_007003b0), "auto_script", "LuaObject_ReadNumberField", GAME_REGISTERS(LuaObject_ReadNumberField)},
};
const bool installed = install(rows);
}  // namespace
}
