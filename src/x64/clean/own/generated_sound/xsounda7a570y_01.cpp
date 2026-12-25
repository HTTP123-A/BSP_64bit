// xsounda7a570y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7a570y_calls.h"

namespace game::xsounda7a570y {
namespace {
// A7A570
void SoundChannel_RequestStop(SoundChannel* self, s32 arg1) {
    self->stopRequested = 1;
    if (self->handle != 0) {
        if (!callVirtual<bool>(self, 5 /* IsNonvirtual */)) {
            exe::function_C2DE0C(self->handle);
        }
        else if (u8(arg1) == 0) {
            auto* options = exe::SoundSample_GetOptions(self->sample);
            if (options->field_21 != 0) {
                exe::function_C2DDFA(self->handle, 0);
                return;
            }
            auto* options2 = exe::SoundSample_GetOptions(self->sample);
            if (options2->field_22 != 0) {
                exe::function_C2DDFA(self->handle, 0);
                const s32 pcmLength = exe::SoundSample_GetPcmLength(self->sample);
                exe::function_C2DE06(self->handle, 0, 2, pcmLength - 1, 2);
                return;
            }
            exe::function_C2DE0C(self->handle);
        }
        else {
            exe::function_C2DE0C(self->handle);
        }
    }
    self->stopped = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundChannel_RequestStop), "auto_sound", "SoundChannel_RequestStop", GAME_MEMBER(SoundChannel_RequestStop)},
};
const bool installed = install(rows);
}  // namespace
}
