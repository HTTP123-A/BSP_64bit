// xships74bc50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74bc50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships74bc50e {
namespace {
// 74BC50
UnitVehicleBase* function_74BC50(LandingShip* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -16));
    const s32 value_1198 = unitVehicleBase->field_1198;
    if (value_1198 != 0) exe::free(value_1198);
    unitVehicleBase->field_1198 = 0;
    unitVehicleBase->field_119C = 0;
    unitVehicleBase->field_11A0 = 0;
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 74CD30
void UnitInstance_AddDamageParentAware(LandVehicle* self, float x1) {
    auto* landConvoy_738 = self->landConvoy_738.get();
    if (!landConvoy_738 || landConvoy_738->field_390 != 0 || landConvoy_738->field_364 == 0.0f) exe::UnitInstance_AddDamage(self, x1);
    auto* landConvoy_7382 = self->landConvoy_738.get();
    if (landConvoy_7382 && landConvoy_7382->field_390 == 0) exe::LandConvoy_OnMemberDamaged(landConvoy_7382, x1);
}

// 74D190
void PointsArray_ReserveCapacity(PointsArray* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    auto* new_ = exe::operator_new(capacity * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* p = &child_0->items_0[i];
            object->items_0[i].x = child_0->items_0[i].x;
            object->items_0[i].y = p->y;
            object->items_0[i].z = p->z;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = capacity;
}

// 74D450
void PointsArray_PushBack(PointsArray* self, Vec3* to) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::PointsArray_ReserveCapacity(self, value);
    }
    auto* p = &self->field_0->items_0[self->field_4];
    if (p) {
        p->x = to->x;
        p->y = to->y;
        p->z = to->z;
    }
    ++self->field_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_74BC50), "auto_ships", "function_74BC50", GAME_MEMBER(function_74BC50)},
    {EXE_ROW(fn::ships::UnitInstance_AddDamageParentAware), "auto_ships", "UnitInstance_AddDamageParentAware", GAME_MEMBER(UnitInstance_AddDamageParentAware)},
    {EXE_ROW(fn::other::BSP_PointsArray_ReserveCapacity), "auto_ships", "PointsArray_ReserveCapacity", GAME_MEMBER(PointsArray_ReserveCapacity)},
    {EXE_ROW(fn::other::BSP_PointsArray_PushBack_0074d450), "auto_ships", "PointsArray_PushBack", GAME_MEMBER(PointsArray_PushBack)},
};
extern "C" const x32::Fn k3a_0074D190 = GAME_MEMBER(PointsArray_ReserveCapacity); extern "C" void k3_0074D190(x32::Cpu& c) { k3a_0074D190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074D450 = GAME_MEMBER(PointsArray_PushBack); extern "C" void k3_0074D450(x32::Cpu& c) { k3a_0074D450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
