// xsounda891f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda891f0e_calls.h"

namespace game::xsounda891f0e {
namespace {
// A891F0
s32 SoundEvent_SetPaused(SoundEvent* self, s32 arg1) {
    const s32 handle = self->handle;
    if (handle == 0) return handle;
    const s32 result = exe::function_C2DF98(handle, arg1);
    return result;
}

// A89210
u8 SoundEvent_IsCompleted(SoundEvent* self) {
    if (self->stopped != 0) return 1;
    const s32 handle = self->handle;
    if (handle == 0) return 0;
    u32 local{};
    local = 0u;
    exe::function_C2DF9E(handle, &local);
    return u8(~s32(local >> 3) & 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundEvent_SetPaused), "auto_sound", "SoundEvent_SetPaused", GAME_MEMBER(SoundEvent_SetPaused)},
    {EXE_ROW(fn::sound::SoundEvent_IsCompleted), "auto_sound", "SoundEvent_IsCompleted", GAME_MEMBER(SoundEvent_IsCompleted)},
};
const bool installed = install(rows);
}  // namespace
}
