// xships97a9d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships97a9d0e_calls.h"

namespace game::xships97a9d0e {
namespace {
// 97A9D0
LeakSubscription* LeakSubscription_Construct(LeakSubscription* self) {
    self->max.length = 0;
    self->max.characters.address = 0;
    auto* object = &self->field_10;
    self->min = kTable_LeakSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->duration = kTable_LeakSubscription_;
    return self;
}

// 97AA50
void LeakSubscription_Destruct(LeakSubscription* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::function_971840(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->min = kTable_KillSubscription_;
    self->max.destroy();
}

// 97AC10
RepairSubscription* RepairSubscription_Construct(RepairSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_RepairSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_20;
    self->repairSetting = kTable_KillSubscription__;
    auto* result2 = exe::function_96BA50();
    object2->field_4.address = addressOf(result2);
    result2->field_11 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    return self;
}

// 97ACC0
void RepairSubscription_Destruct(RepairSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* object = &self->field_20;
    u32 local[2]{};
    exe::function_971910(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object2 = &self->field_10;
    exe::function_971840(object2, local, object2, child_42->field_0, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    self->vtable = kTable_KillSubscription_;
    self->values.destroy();
}

// 97B230
ShipLandedSubscription* ShipLandedSubscription_Construct(ShipLandedSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_ShipLandedSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 97B2B0
void ShipLandedSubscription_Destruct(ShipLandedSubscription* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::function_971840(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_KillSubscription_;
    self->values.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LeakSubscription_Construct), "auto_ships", "LeakSubscription_Construct", GAME_MEMBER(LeakSubscription_Construct)},
    {EXE_ROW(fn::ships::LeakSubscription_Destruct), "auto_ships", "LeakSubscription_Destruct", GAME_MEMBER(LeakSubscription_Destruct)},
    {EXE_ROW(fn::ships::RepairSubscription_Construct), "auto_ships", "RepairSubscription_Construct", GAME_MEMBER(RepairSubscription_Construct)},
    {EXE_ROW(fn::ships::RepairSubscription_Destruct), "auto_ships", "RepairSubscription_Destruct", GAME_MEMBER(RepairSubscription_Destruct)},
    {EXE_ROW(fn::ships::ShipLandedSubscription_Construct), "auto_ships", "ShipLandedSubscription_Construct", GAME_MEMBER(ShipLandedSubscription_Construct)},
    {EXE_ROW(fn::ships::ShipLandedSubscription_Destruct), "auto_ships", "ShipLandedSubscription_Destruct", GAME_MEMBER(ShipLandedSubscription_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
