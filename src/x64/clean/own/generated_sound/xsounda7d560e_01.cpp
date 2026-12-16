// xsounda7d560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7d560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7d560e {
namespace {
// A7D560
SoundChannel* SoundChannel_Construct(SoundChannel* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    exe::SoundInstance_Construct(self, arg1, arg2, arg3, arg4);
    self->ended = 0;
    self->handle = 0;
    self->silent = 1;
    self->wasSilent = 1;
    self->vtable = kTable_SoundChannel;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundChannel_Construct), "auto_sound", "SoundChannel_Construct", GAME_MEMBER(SoundChannel_Construct)},
};
extern "C" const x32::Fn k3a_00A7D560 = GAME_MEMBER(SoundChannel_Construct); extern "C" void k3_00A7D560(x32::Cpu& c) { k3a_00A7D560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
