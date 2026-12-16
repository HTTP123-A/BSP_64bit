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

// A7AF10
void SoundChannel_Update(SoundChannel* self, s32 arg1, s32 arg2) {
    Object_4& local2 = argumentObject<Object_4>(1);
    if (self->stopped != 0) return;
    exe::SoundInstance_AdvanceFade(self, local2.field_0);
    const float holdTime = self->holdTime;
    Object_3 local{};
    local.field_0 = holdTime;
    if (holdTime > 0.0f) {
        local2.field_0 = local.field_0 - local2.field_0;
        const float x_0 = local2.field_0;
        self->holdTime = x_0;
        if (0.0f >= x_0) self->held = 0;
    }
    if (self->handle == 0) exe::SoundChannel_CreatePaused(self);
    ++self->updates;
    if (self->changed != 0) {
        const s32 handle = self->handle;
        const float x = self->sample->data->field_20 * self->pitch;
        local2.field_0 = x;
        exe::function_C2DE48(handle, local2.field_0);
        const float mixedVolume = exe::SoundInstance_GetMixedVolume(self);
        exe::function_C2DE42(self->handle, mixedVolume);
        auto* options = exe::SoundSample_GetOptions(self->sample);
        if (options->field_0 == 1) {
            if (exe::function_C2DE3C(self->handle, self->level) == 43) exe::function_C2DDEE(&local, &local2);
            if (self->level != 1.0f) {
                local2.field_0 = exe::SoundInstance_GetMixedVolume(self);
                const float x_02 = local2.field_0;
                if (exe::function_C2DDF4(self->handle, x_02, x_02, x_02, x_02, 0, 0, 0, 0) == 43) {
                    exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
                }
            }
        }
        self->changed = 0;
    }
    const bool yes = self->paused != 0 || self->soundClass->field_C != 0;
    const u32 held = self->held;
    exe::function_C2DE36(self->handle, (held & 0xFFFFFF00u) | (u8(held) | yes));
    exe::function_C2DE1E(self->handle, &local.field_4);
    self->wasSilent = self->silent;
    self->silent = !callVirtual<bool>(self, 5 /* IsNonvirtual */);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundChannel_RequestStop), "auto_sound", "SoundChannel_RequestStop", GAME_MEMBER(SoundChannel_RequestStop)},
    {EXE_ROW(fn::sound::SoundChannel_Update), "auto_sound", "SoundChannel_Update", GAME_MEMBER(SoundChannel_Update)},
};
const bool installed = install(rows);
}  // namespace
}
