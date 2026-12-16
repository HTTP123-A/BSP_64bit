// xscript97d430e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript97d430e_calls.h"

namespace game::xscript97d430e {
namespace {
// 97D430
void HpEventSubscription_Destruct(HpEventSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* rawStringTree = &self->field_20;
    u32 local[2]{};
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, *child_4, rawStringTree, child_4);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    exe::function_971840(object, local, object, *child_42, object, child_42);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_KillSubscription;
    self->values.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::HpEventSubscription_Destruct), "auto_script", "HpEventSubscription_Destruct", GAME_MEMBER(HpEventSubscription_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
