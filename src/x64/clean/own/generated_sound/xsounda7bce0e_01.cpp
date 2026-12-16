// xsounda7bce0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7bce0e_calls.h"

namespace game::xsounda7bce0e {
namespace {
// A7BCE0
void SoundListener_Destroy(SoundListener* self) {
    self->nativeVtable00 = kTable_SoundListener;
    self->field_8.destroy();
    exe::RefCounted_DestroyBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundListener_Destroy), "auto_sound", "SoundListener_Destroy", GAME_MEMBER(SoundListener_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
