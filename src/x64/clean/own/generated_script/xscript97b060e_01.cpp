// xscript97b060e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript97b060e_calls.h"

namespace game::xscript97b060e {
namespace {
// 97B060
StockSubscription* StockSubscription_Construct(StockSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_StockSubscription;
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
    self->vehicleClass = kTable_KillSubscription_;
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
    auto* object3 = &self->field_30;
    self->stock = kTable_KillSubscription_;
    auto* result3 = as<Object_7>(exe::function_96BA50());
    object3->field_4.address = addressOf(result3);
    result3->field_11 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    return self;
}

// 97C2C0
HitSubscription* HitSubscription_Construct(HitSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_HitSubscription;
    self->target = kTable_KillSubscription;
    auto* result = as<Object_13>(exe::function_96BA00());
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
    self->targetDevice = kTable_KillSubscription;
    auto* result2 = as<Object_13>(exe::function_96BA00());
    object2->field_4.address = addressOf(result2);
    result2->field_F = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_30;
    self->attacker = kTable_KillSubscription;
    auto* result3 = as<Object_13>(exe::function_96BA00());
    object3->field_4.address = addressOf(result3);
    result3->field_F = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    auto* rawStringTree = &self->field_40;
    self->attackType = kTable_HitSubscription_;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    rawStringTree->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_410 = rawStringTree->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = rawStringTree->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = rawStringTree->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    rawStringTree->field_8 = 0;
    auto* object4 = &self->field_50;
    self->attackerPlayerIndex = kTable_KillSubscription_;
    auto* result4 = as<Object_15>(exe::function_96BA50());
    object4->field_4.address = addressOf(result4);
    result4->field_11 = 1;
    auto* child_413 = object4->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object4->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object4->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object4->field_8 = 0;
    self->damageCaused = kTable_LeakSubscription;
    self->fireCaused = kTable_LeakSubscription;
    self->leakCaused = kTable_LeakSubscription;
    return self;
}

// 97C410
void HitSubscription_Destruct(HitSubscription* self) {
    auto* child_4 = self->field_50.field_4.get();
    auto* object = &self->field_50;
    u32 local[2]{};
    exe::function_971910(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_40.field_4.get();
    auto* rawStringTree = &self->field_40;
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, child_42->field_0, rawStringTree, child_42);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* child_43 = self->field_30.field_4.get();
    auto* object2 = &self->field_30;
    exe::function_971840(object2, local, object2, child_43->field_0, object2, child_43);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_44 = self->field_20.field_4.get();
    auto* object3 = &self->field_20;
    exe::function_971840(object3, local, object3, child_44->field_0, object3, child_44);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    auto* child_45 = self->field_10.field_4.get();
    auto* object4 = &self->field_10;
    exe::function_971840(object4, local, object4, child_45->field_0, object4, child_45);
    exe::free(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    self->vtable = kTable_KillSubscription__;
    self->values.destroy();
}

// 97C560
FailureSubscription* FailureSubscription_Construct(FailureSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_FailureSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = as<Object_13>(exe::function_96BA00());
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* rawStringTree = &self->field_20;
    self->failureType = kTable_HitSubscription_;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    rawStringTree->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_44 = rawStringTree->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = rawStringTree->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = rawStringTree->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    rawStringTree->field_8 = 0;
    self->duration = kTable_LeakSubscription;
    return self;
}

// 97C610
void FailureSubscription_Destruct(FailureSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* rawStringTree = &self->field_20;
    u32 local[2]{};
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, child_4->field_0, rawStringTree, child_4);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    exe::function_971840(object, local, object, child_42->field_0, object, child_42);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_KillSubscription__;
    self->values.destroy();
}

// 97C7B0
void ZoneSubscription_Destruct(ZoneSubscription* self) {
    auto* child_4 = self->field_30.field_4.get();
    auto* object = &self->field_30;
    u32 local[2]{};
    exe::function_9719E0(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_20.field_4.get();
    auto* rawStringTree = &self->field_20;
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, child_42->field_0, rawStringTree, child_42);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* child_43 = self->high.field_4.get();
    auto* object2 = &self->high;
    exe::function_971840(object2, local, object2, child_43->field_0, object2, child_43);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    self->corners = kTable_KillSubscription__;
    self->count.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::StockSubscription_Construct), "auto_script", "StockSubscription_Construct", GAME_MEMBER(StockSubscription_Construct)},
    {EXE_ROW(fn::script::HitSubscription_Construct), "auto_script", "HitSubscription_Construct", GAME_MEMBER(HitSubscription_Construct)},
    {EXE_ROW(fn::script::HitSubscription_Destruct), "auto_script", "HitSubscription_Destruct", GAME_MEMBER(HitSubscription_Destruct)},
    {EXE_ROW(fn::script::FailureSubscription_Construct), "auto_script", "FailureSubscription_Construct", GAME_MEMBER(FailureSubscription_Construct)},
    {EXE_ROW(fn::script::FailureSubscription_Destruct), "auto_script", "FailureSubscription_Destruct", GAME_MEMBER(FailureSubscription_Destruct)},
    {EXE_ROW(fn::script::ZoneSubscription_Destruct), "auto_script", "ZoneSubscription_Destruct", GAME_MEMBER(ZoneSubscription_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
