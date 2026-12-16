// xsounda7be80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7be80e_calls.h"

namespace game::xsounda7be80e {
namespace {
// A7BE80
void SoundInstance_DefaultSlot34NoOp(u32, u32, u32, u32, u32, u32) {

}

// A7BEA0
Object_1* SoundInstance_DefaultFindParameter(Object_1* object, u32) {
    object->field_0 = 0;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 0;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundInstance_DefaultSlot34NoOp), "auto_sound", "SoundInstance_DefaultSlot34NoOp", GAME_STDCALL(SoundInstance_DefaultSlot34NoOp)},
    {EXE_ROW(fn::sound::SoundInstance_DefaultFindParameter), "auto_sound", "SoundInstance_DefaultFindParameter", GAME_STDCALL(SoundInstance_DefaultFindParameter)},
};
const bool installed = install(rows);
}  // namespace
}
