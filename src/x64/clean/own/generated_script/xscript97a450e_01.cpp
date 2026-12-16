// xscript97a450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript97a450e_calls.h"

namespace game::xscript97a450e {
namespace {
// 97A450
KillSubscription* KillSubscription_Construct(KillSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_KillSubscription;
    self->conditions = kTable_KillSubscription_;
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
    self->lastAttacker = kTable_KillSubscription_;
    auto* result2 = exe::function_96BA00();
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
    self->lastAttackerPlayerIndex = kTable_KillSubscription__;
    auto* result3 = exe::function_96BA50();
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

// 97A530
void KillSubscription_Destruct(KillSubscription* self) {
    auto* child_4 = self->field_30.field_4.get();
    auto* object = &self->field_30;
    u32 local[2]{};
    exe::function_971910(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_20.field_4.get();
    auto* object2 = &self->field_20;
    exe::function_971840(object2, local, object2, child_42->field_0, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_43 = self->field_10.field_4.get();
    auto* object3 = &self->field_10;
    exe::function_971840(object3, local, object3, child_43->field_0, object3, child_43);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    self->vtable = kTable_KillSubscription___;
    self->values.destroy();
}

// 97A620
ExitZoneSubscription* ExitZoneSubscription_Construct(ExitZoneSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_ExitZoneSubscription;
    self->entity = kTable_KillSubscription_;
    auto* result = as<Object_10>(exe::function_96BA00());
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
    self->exited = kTable_ExitZoneSubscription_;
    auto* result2 = exe::function_96BAA0();
    object2->field_4.address = addressOf(result2);
    result2->field_E = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::KillSubscription_Construct), "auto_script", "KillSubscription_Construct", GAME_MEMBER(KillSubscription_Construct)},
    {EXE_ROW(fn::script::KillSubscription_Destruct), "auto_script", "KillSubscription_Destruct", GAME_MEMBER(KillSubscription_Destruct)},
    {EXE_ROW(fn::script::ExitZoneSubscription_Construct), "auto_script", "ExitZoneSubscription_Construct", GAME_MEMBER(ExitZoneSubscription_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
