// xscript97aaf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript97aaf0e_calls.h"

namespace game::xscript97aaf0e {
namespace {
// 97AAF0
FireSubscription* FireSubscription_Construct(FireSubscription* self) {
    self->field_4.length = 0;
    self->field_4.characters.address = 0;
    auto* object = &self->field_10;
    self->field_0 = kTable_FireSubscription;
    self->field_C = kTable_KillSubscription;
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
    self->field_1C = kTable_LeakSubscription;
    return self;
}

// 97AB70
void FireSubscription_Destruct(FireSubscription* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::function_971840(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->field_0 = kTable_KillSubscription_;
    self->field_4.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::FireSubscription_Construct), "auto_script", "FireSubscription_Construct", GAME_MEMBER(FireSubscription_Construct)},
    {EXE_ROW(fn::script::FireSubscription_Destruct), "auto_script", "FireSubscription_Destruct", GAME_MEMBER(FireSubscription_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
