// xscript700e40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript700e40e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xscript700e40e {
namespace {
// 700E40
void DummyTargetVehicleClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(luaObject);
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    exe::VehicleClass_ReadLuaFields(self, luaObject_0);
    LuaObject luaObject3{};
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_ExplosionEfx)), 1);
    auto* acquire2 = (*acquire).get();
    auto* child_140 = self->field_140.get();
    if (child_140 != acquire2) {
        self->field_140.address = addressOf(acquire2);
        hold(acquire2);
        if (child_140 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_140->field_4}) == 0) callVirtual(child_140, 0);
    }
    auto* luaObject_02 = effectHandle.luaObject_0.get();
    LuaObject* result{};
    if (!luaObject_02) {
        result = luaObject_02;
    }
    else {
        result = call<LuaObject*>(imported(kImport_InterlockedDecrement), 0, {&luaObject_02->kind});
        if (!result) result = callVirtual<LuaObject*>(luaObject_02, 0);
        effectHandle.luaObject_0.address = 0;
    }
    exe::LuaObject_Destruct(&luaObject3, result);
    OnGameStack<LuaObject, 20> luaObject2_;
    LuaObject& luaObject2 = *luaObject2_.get();
    exe::LuaObject_CopyConstruct(&luaObject2, luaObject_0);
    exe::LuaObject_ReadNumberField_placed(kText_OpenTime, &self->field_138, &luaObject2);
    exe::LuaObject_CopyConstruct(&luaObject2, luaObject_0);
    exe::LuaObject_ReadNumberField_placed_7003B0(kText_SlowingFactor, &self->length, &luaObject2);
}

// 700F70
// to polish: 8 places without a name
s32 DummyTargetVehicle_CommitPose(DummyTargetVehicle* self, float x1) {
    auto* matrix = as<Matrix>(advance(self, -668));
    exe::Matrix_Copy4x4X87(matrix, &self->field_364);
    matrix->up = g_F8758C;
    matrix->field_14 = g_F87590;
    matrix->field_18 = g_F87594;
    exe::Matrix_OrthonormalizeFromRowYThenZ(matrix);
    auto* object = as<Object_7>(advance(self, -784));
    at<float>(self, -620) = at<float>(self, -620) + self->field_424 * x1;
    at<float>(self, -616) = at<float>(self, -616) + self->field_428 * x1;
    at<float>(self, -612) = at<float>(self, -612) + x1 * self->field_42C;
    auto* sceneNode_48 = object->sceneNode_48.get();
    object->field_C8 = 0;
    object->field_10C = 0;
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    return callVirtual<s32>(object, 54);
}

// 701060
void DummyTargetBulletClass_ReadLuaFields(DummyTargetClass* self, LuaObject* luaObject) {
    exe::BombClass_ReadLuaFields(self, luaObject);
    OnGameStack<LuaObject, 24> luaObject2_;
    LuaObject& luaObject2 = *luaObject2_.get();
    luaObject2.owned = 0.0f;
    exe::LuaObject_CopyConstruct(&luaObject2, luaObject);
    exe::LuaObject_ReadNumberFieldOr_placed(kText_OpenAtFallingSpeed, &self->field_D8, &luaObject2);
    luaObject2.owned = 2.0f;
    void* p = &self->field_DC;
    exe::LuaObject_CopyConstruct(&luaObject2, luaObject);
    exe::LuaTable_ReadNumberOrDefault_placed(kText_OpenAfterTime, p, &luaObject2);
    LuaObject luaObject3{};
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_DummyTargetVehicleClass));
    exe::LuaObject_Destruct(&luaObject3, integer);
    const s32 orCreate = exe::VehicleClass_GetOrCreate(integer, 1, p);
    self->field_E0 = orCreate;
    if (::script::gone(pointer<void>(orCreate), "device classes", "DummyTargetVehicleClass is no class")) return;
    String* string = pointer<String>(orCreate + 56);
    auto* string2 = &self->field_A0;
    string2->assign(*string);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::DummyTargetVehicleClass_ReadLuaFields), "auto_script", "DummyTargetVehicleClass_ReadLuaFields", GAME_MEMBER(DummyTargetVehicleClass_ReadLuaFields)},
    {EXE_ROW(fn::script::DummyTargetVehicle_CommitPose), "auto_script", "DummyTargetVehicle_CommitPose", GAME_MEMBER(DummyTargetVehicle_CommitPose)},
    {EXE_ROW(fn::script::DummyTargetBulletClass_ReadLuaFields), "auto_script", "DummyTargetBulletClass_ReadLuaFields", GAME_MEMBER(DummyTargetBulletClass_ReadLuaFields)},
};
const bool installed = install(rows);
}  // namespace
}
