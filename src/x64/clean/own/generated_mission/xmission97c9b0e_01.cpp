// xmission97c9b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission97c9b0e_calls.h"

namespace game::xmission97c9b0e {
namespace {
// 97C9B0
void CommandEventSubscription_Destruct(CommandEventSubscription* self) {
    auto* child_4 = self->field_40.field_4.get();
    auto* rawStringTree = &self->field_40;
    u32 local[2]{};
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, *child_4, rawStringTree, child_4);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* child_42 = self->field_30.field_4.get();
    auto* rawStringTree2 = &self->field_30;
    exe::RawStringTree_EraseRange(rawStringTree2, local, rawStringTree2, *child_42, rawStringTree2, child_42);
    exe::free(rawStringTree2->field_4);
    rawStringTree2->field_4.address = 0;
    rawStringTree2->field_8 = 0;
    auto* child_43 = self->field_20.field_4.get();
    auto* object = &self->field_20;
    exe::function_971840(object, local, object, *child_43, object, child_43);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_44 = self->field_10.field_4.get();
    auto* object2 = &self->field_10;
    exe::function_971840(object2, local, object2, *child_44, object2, child_44);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    self->vtable = kTable_KillSubscription;
    self->values.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::CommandEventSubscription_Destruct), "auto_mission", "CommandEventSubscription_Destruct", GAME_MEMBER(CommandEventSubscription_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
