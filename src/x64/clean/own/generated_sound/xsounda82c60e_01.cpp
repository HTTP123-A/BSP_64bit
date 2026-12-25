// xsounda82c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda82c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda82c60e {
namespace {
// A83E80
s32 SoundSampleCache_EraseIterator(SoundAuxiliaryTree* self, Object_8* object) {
    u32 local[2]{};
    return exe::STL_SoundSampleTree_EraseIterator(&self->field_4, local, object->field_0, object->field_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundSampleCache_EraseIterator), "auto_sound", "SoundSampleCache_EraseIterator", GAME_MEMBER(SoundSampleCache_EraseIterator)},
};
const bool installed = install(rows);
}  // namespace
}
