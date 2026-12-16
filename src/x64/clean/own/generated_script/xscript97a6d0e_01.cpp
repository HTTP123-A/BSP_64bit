// xscript97a6d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript97a6d0e_calls.h"

namespace game::xscript97a6d0e {
namespace {
// 97A6D0
void ExitZoneSubscription_Destruct(ExitZoneSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* object = &self->field_20;
    u32 local[2]{};
    exe::function_9719E0(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object2 = &self->field_10;
    exe::function_971840(object2, local, object2, *child_42, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    self->vtable = kTable_KillSubscription;
    self->values.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::ExitZoneSubscription_Destruct), "auto_script", "ExitZoneSubscription_Destruct", GAME_MEMBER(ExitZoneSubscription_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
