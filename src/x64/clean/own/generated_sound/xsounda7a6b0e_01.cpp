// xsounda7a6b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7a6b0e_calls.h"

namespace game::xsounda7a6b0e {
namespace {
// A7A6B0
float SoundChannel_GetPcmProgress(SoundChannel* self) {
    const s32 handle = self->handle;
    Object_2 local{};
    local.field_0 = 0;
    if (handle == 0) return float(0.0);
    exe::function_C2DE18(handle, &local, 2);
    double value = double(local.field_0);
    if (local.field_0 < 0) value += 4294967296.0;
    auto* sample = self->sample.get();
    local.field_4 = value;
    local.field_0 = exe::SoundSample_GetPcmLength(sample);
    local.field_0 = bitsOf(float(local.field_4 / double(local.field_0)));
    return floatOf(local.field_0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundChannel_GetPcmProgress), "auto_sound", "SoundChannel_GetPcmProgress", GAME_MEMBER(SoundChannel_GetPcmProgress)},
};
const bool installed = install(rows);
}  // namespace
}
