// xships932840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships932840e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships932840e {
namespace {
// 932840
void UnitController_Destruct(UnitController* self) {
    self->velocity = kTable_UnitController;
    const s32 value_4 = self->field_360.field_4;
    auto* object = &self->field_360;
    if (value_4 != 0) {
        exe::function_9316F0(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_33C.field_4;
    auto* object2 = &self->field_33C;
    if (value_42 != 0) {
        exe::function_931760(value_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    const s32 value_43 = self->field_32C.field_4;
    auto* object3 = &self->field_32C;
    if (value_43 != 0) {
        exe::function_931760(value_43, object3->field_8, object3, self);
        exe::free(object3->field_4);
    }
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    const s32 value_44 = self->field_31C.field_4;
    auto* object4 = &self->field_31C;
    if (value_44 != 0) {
        exe::function_9316F0(value_44, object4->field_8, object4, self);
        exe::free(object4->field_4);
    }
    object4->field_4 = 0;
    object4->field_8 = 0;
    object4->field_C = 0;
    const s32 value_310 = self->field_310;
    if (value_310 != 0) exe::free(value_310);
    self->field_310 = 0;
    self->field_314 = 0;
    self->field_318 = 0;
    exe::destroyArray(&self->field_8C, 32, 20, kFunction_two_vector_element_destroy);
    const s32 value_34 = self->field_34;
    if (value_34 != 0) exe::free(value_34);
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    const s32 blk = self->blk;
    if (blk != 0) exe::free(blk);
    self->blk = 0;
    self->row2 = 0;
    self->torqueStaging = 0;
}

// 939CB0
UnitController* UnitController_Construct(UnitController* self, s32 arg1) {
    self->velocity = kTable_UnitController;
    self->blk = 0;
    self->row2 = 0;
    self->torqueStaging = 0;
    self->toTurn = kTable_UnitController_;
    self->hullMass.address = addressOf(self);
    self->torqueMul = 32761;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_5C = 0.0f;
    self->field_58 = 0.0f;
    self->field_4C = 0.0f;
    self->field_48 = 0.0f;
    self->field_44 = 0.0f;
    self->field_40 = 0.0f;
    self->field_54 = 0.0f;
    self->target = 0.0f;
    self->field_60 = 0;
    exe::function_BF7CD1(&self->field_8C, 32, 20, kFunction_two_vectors_clear, kFunction_two_vector_element_destroy);
    self->field_310 = 0;
    self->field_314 = 0;
    self->field_318 = 0;
    self->field_31C.field_4 = 0;
    self->field_31C.field_8 = 0;
    self->field_31C.field_C = 0;
    self->field_32C.field_4 = 0;
    self->field_32C.field_8 = 0;
    self->field_32C.field_C = 0;
    self->field_33C.field_4 = 0;
    self->field_33C.field_8 = 0;
    self->field_33C.field_C = 0;
    self->field_360.field_4 = 0;
    self->field_360.field_8 = 0;
    self->field_360.field_C = 0;
    self->poseRow0Y = arg1;
    self->field_14 = 0;
    self->field_64 = 1;
    self->field_80 = 0.0f;
    self->field_2C = 0;
    self->field_378 = g_F87574;
    self->field_37C = g_F87578;
    self->field_380 = g_F8757C;
    self->field_384 = g_F87574;
    self->field_388 = g_F87578;
    self->field_38C = g_F8757C;
    self->referenceSpeed = 0;
    exe::UnitController_BuildSubObjectsAndHullBody(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::UnitController_Destruct), "auto_ships", "UnitController_Destruct", GAME_MEMBER(UnitController_Destruct)},
    {EXE_ROW(fn::unitLife::shipBody), "auto_ships", "UnitController_Construct", GAME_MEMBER(UnitController_Construct)},
};
extern "C" const x32::Fn k3a_00939CB0 = GAME_MEMBER(UnitController_Construct); extern "C" void k3_00939CB0(x32::Cpu& c) { k3a_00939CB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
