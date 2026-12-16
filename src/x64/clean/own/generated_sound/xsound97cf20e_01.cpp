// xsound97cf20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound97cf20e_calls.h"

namespace game::xsound97cf20e {
namespace {
// 97CF20
MusicOverSubscription* MusicOverSubscription_Construct(MusicOverSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_MusicOverSubscription;
    self->conditions = kTable_HitSubscription;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    object->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::MusicOverSubscription_Construct), "auto_sound", "MusicOverSubscription_Construct", GAME_MEMBER(MusicOverSubscription_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
