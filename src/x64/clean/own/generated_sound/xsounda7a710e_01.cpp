// xsounda7a710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7a710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7a710e {
namespace {
// A7A710
float SoundChannel_GetAudibility(SoundChannel* self) {
    const s32 handle = self->handle;
    float local{};
    local = 1.0f;
    exe::function_C2DE1E(handle, &local);
    return local;
}

// A7AAF0
// to polish: 4 places without a name
void SoundConfiguredGroup_ReleaseEffects(SoundConfiguredGroup* self) {
    u32 local{};
    u32 local2{};
    u32 local3{};
    u32 local4{};
    while (self->field_10 != 0) {
        const s32 value = at<s32>(self->field_C, self->field_10 * 4 + -4);
        if (exe::function_C2DE30(value) == 43) exe::function_C2DDEE(&local2, &local);
        const s32 value2 = at<s32>(self->field_C, self->field_10 * 4 + -4);
        if (exe::function_C2DE2A(value2) == 43) exe::function_C2DDEE(&local4, &local3);
        const s32 value_10 = self->field_10;
        if (value_10 != 0) self->field_10 = value_10 - 1;
    }
    if (exe::function_C2DE24(self->field_8) == 43) exe::function_C2DDEE(&local3, &local4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundChannel_GetAudibility), "auto_sound", "SoundChannel_GetAudibility", GAME_MEMBER(SoundChannel_GetAudibility)},
    {EXE_ROW(fn::sound::BSP_SoundConfiguredGroup_ReleaseEffects), "auto_sound", "SoundConfiguredGroup_ReleaseEffects", GAME_MEMBER(SoundConfiguredGroup_ReleaseEffects)},
};
extern "C" const x32::Fn k3a_00A7AAF0 = GAME_MEMBER(SoundConfiguredGroup_ReleaseEffects); extern "C" void k3_00A7AAF0(x32::Cpu& c) { k3a_00A7AAF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
