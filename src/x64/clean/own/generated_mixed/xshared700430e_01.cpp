// xshared700430e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared700430e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared700430e {
namespace {
// 700430
UnitGameObject* function_700430(DummyTargetVehicle* self, u32 arg1) {
    auto* unitGameObject = as<UnitGameObject>(advance(self, -16));
    unitGameObject->field_0 = kTable_DummyTargetVehicle;
    unitGameObject->field_10 = kTable_DummyTargetVehicle_;
    unitGameObject->field_24 = kTable_DummyTargetVehicle__;
    unitGameObject->field_170 = kTable_DummyTargetVehicle___;
    unitGameObject->field_1E4 = kTable_DummyTargetVehicle____;
    unitGameObject->field_310 = kTable_DummyTargetVehicle_____;
    unitGameObject->field_38C = kTable_DummyTargetVehicle______;
    exe::UnitGameObject_Destruct(unitGameObject);
    if (arg1 & 1) exe::free(unitGameObject);
    return unitGameObject;
}

// 700440
UnitGameObject* function_700440(DummyTargetVehicle* self, u32 arg1) {
    auto* unitGameObject = as<UnitGameObject>(advance(self, -36));
    unitGameObject->field_0 = kTable_DummyTargetVehicle;
    unitGameObject->field_10 = kTable_DummyTargetVehicle_;
    unitGameObject->field_24 = kTable_DummyTargetVehicle__;
    unitGameObject->field_170 = kTable_DummyTargetVehicle___;
    unitGameObject->field_1E4 = kTable_DummyTargetVehicle____;
    unitGameObject->field_310 = kTable_DummyTargetVehicle_____;
    unitGameObject->field_38C = kTable_DummyTargetVehicle______;
    exe::UnitGameObject_Destruct(unitGameObject);
    if (arg1 & 1) exe::free(unitGameObject);
    return unitGameObject;
}

// 700450
UnitGameObject* function_700450(DummyTargetVehicle* self, u32 arg1) {
    auto* unitGameObject = as<UnitGameObject>(advance(self, -784));
    unitGameObject->field_0 = kTable_DummyTargetVehicle;
    unitGameObject->field_10 = kTable_DummyTargetVehicle_;
    unitGameObject->field_24 = kTable_DummyTargetVehicle__;
    unitGameObject->field_170 = kTable_DummyTargetVehicle___;
    unitGameObject->field_1E4 = kTable_DummyTargetVehicle____;
    unitGameObject->field_310 = kTable_DummyTargetVehicle_____;
    unitGameObject->field_38C = kTable_DummyTargetVehicle______;
    exe::UnitGameObject_Destruct(unitGameObject);
    if (arg1 & 1) exe::free(unitGameObject);
    return unitGameObject;
}

// 700600
// to polish: 6 places without a name
DummyTargetVehicle* function_700600(DummyTargetVehicle* self, u32 arg1) {
    at<s32>(self, 0) = kTable_DummyTargetVehicle;
    at<s32>(self, 16) = kTable_DummyTargetVehicle_;
    at<s32>(self, 36) = kTable_DummyTargetVehicle__;
    at<s32>(self, 368) = kTable_DummyTargetVehicle___;
    at<s32>(self, 484) = kTable_DummyTargetVehicle____;
    at<s32>(self, 784) = kTable_DummyTargetVehicle_____;
    self->field_38C = kTable_DummyTargetVehicle______;
    exe::UnitGameObject_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 70CBE0
FlakProjectile* function_70CBE0(FlakProjectile* self, s32 extra, u32 arg1) {
    self->field_0 = kTable_FlakProjectile;
    self->field_10 = kTable_FlakProjectile_;
    self->field_24 = kTable_FlakProjectile__;
    self->field_170 = kTable_FlakProjectile___;
    self->field_244 = kTable_FlakProjectile____;
    exe::Bullet_Destruct(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 711C30
LegacySboString* PartNamedRecord_CopyLegacyName(PartNamedRecord* self, LegacySboString* outString) {
    outString->field_18 = 15;
    outString->field_14 = 0;
    outString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(outString, &self->field_8, 0, -1);
    return outString;
}

// 7265E0
Object_7* function_7265E0(Object_6* self, u16* value) {
    const s32 value_4 = self->field_4;
    const u32 value2 = value_4 != 0 ? u32(s32(self->field_8.address) - value_4 >> 1) : 0u;
    if (value_4 == 0 || value2 >= u32(self->field_C - value_4 >> 1)) {
        auto* child_8 = self->field_8.get();
        checked::checkIteratorRange(value_4, addressOf(child_8));
        u32 local[2]{};
        return exe::STL_CheckedWordVector_InsertOne(self, local, self, child_8, value);
    }
    auto* child_82 = self->field_8.get();
    child_82->field_0 = *value;
    auto* object = advance(child_82, 2);
    self->field_8.address = addressOf(object);
    return object;
}

// 727B60
Object_8* function_727B60(Object_8* self, u32 arg1) {
    self->field_0 = kText_r;
    exe::HitRecord_Destroy(&self->field_4);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7294E0
UnitTickableEntity* function_7294E0(GunBase* self, u32 arg1) {
    auto* unitTickableEntity = as<UnitTickableEntity>(advance(self, -36));
    exe::UnitTickableEntity_Destruct(unitTickableEntity);
    if (arg1 & 1) exe::free(unitTickableEntity);
    return unitTickableEntity;
}

// 7294F0
UnitTickableEntity* function_7294F0(GunBase* self, u32 arg1) {
    auto* unitTickableEntity = as<UnitTickableEntity>(advance(self, -784));
    exe::UnitTickableEntity_Destruct(unitTickableEntity);
    if (arg1 & 1) exe::free(unitTickableEntity);
    return unitTickableEntity;
}

// 729500
UnitTickableEntity* function_729500(GunBase* self, u32 arg1) {
    auto* unitTickableEntity = as<UnitTickableEntity>(advance(self, -16));
    exe::UnitTickableEntity_Destruct(unitTickableEntity);
    if (arg1 & 1) exe::free(unitTickableEntity);
    return unitTickableEntity;
}

// 729FD0
bool function_729FD0(TurningGunBase* self, Object_13* object, u32) {
    const s32 value_4 = object->field_4;
    if (value_4 == 0 || exe::stricmp(value_4, kText_destroyed) != 0) return false;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 104);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.entries = 256.0f;
    sessionMessage.vtable = kTable_SessionMessage104;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
    return true;
}

// ---- functions whose arguments come in registers
void enter_70CBE0(Cpu& c) { enterPrivate(c, 1, [&] { return function_70CBE0(incoming<FlakProjectile*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_700430), "auto_mixed", "function_700430", GAME_MEMBER(function_700430)},
    {EXE_ROW(fn::mixed::function_700440), "auto_mixed", "function_700440", GAME_MEMBER(function_700440)},
    {EXE_ROW(fn::mixed::function_700450), "auto_mixed", "function_700450", GAME_MEMBER(function_700450)},
    {EXE_ROW(fn::mixed::function_700600), "auto_mixed", "function_700600", GAME_MEMBER(function_700600)},
    {s32(game::exe::fn::shared::fn_70CBE0), "auto_mixed", "function_70CBE0", enter_70CBE0},
    {EXE_ROW(fn::other::BSP_PartNamedRecord_CopyLegacyName), "auto_mixed", "PartNamedRecord_CopyLegacyName", GAME_MEMBER(PartNamedRecord_CopyLegacyName)},
    {EXE_ROW(fn::u16Vector::pushBack), "auto_mixed", "function_7265E0", GAME_MEMBER(function_7265E0)},
    {EXE_ROW(fn::mixed::function_727B60), "auto_mixed", "function_727B60", GAME_MEMBER(function_727B60)},
    {EXE_ROW(fn::mixed::function_7294E0), "auto_mixed", "function_7294E0", GAME_MEMBER(function_7294E0)},
    {EXE_ROW(fn::mixed::function_7294F0), "auto_mixed", "function_7294F0", GAME_MEMBER(function_7294F0)},
    {EXE_ROW(fn::mixed::function_729500), "auto_mixed", "function_729500", GAME_MEMBER(function_729500)},
    {EXE_ROW(fn::mixed::function_729FD0), "auto_mixed", "function_729FD0", GAME_MEMBER(function_729FD0)},
};
extern "C" const x32::Fn k3a_00711C30 = GAME_MEMBER(PartNamedRecord_CopyLegacyName); extern "C" void k3_00711C30(x32::Cpu& c) { k3a_00711C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007265E0 = GAME_MEMBER(function_7265E0); extern "C" void k3_007265E0(x32::Cpu& c) { k3a_007265E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
