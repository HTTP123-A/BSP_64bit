// xsounda7d910e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7d910e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7d910e {
namespace {
// A7D910
void SoundListenerTable_Resize(SoundListenerTable* self, s32 arg1) {
    if (arg1 > self->strings) exe::SoundListenerTable_Reserve(self, arg1);
    for (s32 i = self->count; i < arg1; ++i) {
        auto* p = as<s32>(self->data.get() + i);
        if (p) *p = 0;
    }
    while (arg1 < self->count) {
        --self->count;
        const s32 count = self->count;
        auto* data = self->data.get();
        auto* data2 = data[count].get();
        auto* p2 = as<s32>(data + count);
        if (data2) {
            letGo(data2);
            *p2 = 0;
        }
    }
    self->count = arg1;
}

// A7DA40
RetainedSoundChannel* RetainedSoundChannel_ConstructAir(RetainedSoundChannel* self, s32* to, s32 arg2) {
    const s32 indexOrZero = exe::SoundListenerTable_FindIndexOrZero(g_F8BBD8 + 164, kText_Air);
    exe::SoundInstance_Construct(self, *to, arg2, indexOrZero, 1);
    self->ended = 0;
    self->handle = 0;
    self->silent = 1;
    self->wasSilent = 1;
    self->vtable = kTable_RetainedSoundChannel;
    exe::SoundRetainedSourceRecord_CopyConstruct(&self->source, to);
    self->paused = 0;
    return self;
}

// A7DB20
RetainedSoundChannel* RetainedSoundChannel_ScalarDeleteAir(RetainedSoundChannel* self, u32 arg1) {
    exe::SoundRetainedSourceRecord_Destruct(&self->source);
    exe::SoundChannel_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A7DB80
RetainedSoundChannel* RetainedSoundChannel_ConstructScaledAir(RetainedSoundChannel* self, s32* to, s32 arg2) {
    const s32 indexOrZero = exe::SoundListenerTable_FindIndexOrZero(g_F8BBD8 + 164, kText_Air);
    exe::SoundInstance_Construct(self, *to, arg2, indexOrZero, 1);
    self->ended = 0;
    self->handle = 0;
    self->silent = 1;
    self->wasSilent = 1;
    self->vtable = kTable_RetainedSoundChannel_;
    exe::SoundRetainedSourceRecord_CopyConstruct(&self->source, to);
    self->paused = 0;
    self->scale = 1.0f;
    return self;
}

// A7DCD0
RetainedSoundChannel* RetainedSoundChannel_ConstructUnderwater(RetainedSoundChannel* self, s32* to, s32 arg2) {
    const s32 indexOrZero = exe::SoundListenerTable_FindIndexOrZero(g_F8BBD8 + 164, kText_Underwater);
    exe::SoundInstance_Construct(self, *to, arg2, indexOrZero, 1);
    self->ended = 0;
    self->handle = 0;
    self->silent = 1;
    self->wasSilent = 1;
    self->vtable = kTable_RetainedSoundChannel__;
    exe::SoundRetainedSourceRecord_CopyConstruct(&self->source, to);
    self->paused = 0;
    return self;
}

// A7DDB0
RetainedSoundChannel* RetainedSoundChannel_ScalarDeleteUnderwater(RetainedSoundChannel* self, u32 arg1) {
    exe::SoundRetainedSourceRecord_Destruct(&self->source);
    exe::SoundChannel_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundListenerTable_Resize), "auto_sound", "SoundListenerTable_Resize", GAME_MEMBER(SoundListenerTable_Resize)},
    {EXE_ROW(fn::sound::RetainedSoundChannel_ConstructAir), "auto_sound", "RetainedSoundChannel_ConstructAir", GAME_MEMBER(RetainedSoundChannel_ConstructAir)},
    {EXE_ROW(fn::sound::RetainedSoundChannel_ScalarDeleteAir), "auto_sound", "RetainedSoundChannel_ScalarDeleteAir", GAME_MEMBER(RetainedSoundChannel_ScalarDeleteAir)},
    {EXE_ROW(fn::sound::RetainedSoundChannel_ConstructScaledAir), "auto_sound", "RetainedSoundChannel_ConstructScaledAir", GAME_MEMBER(RetainedSoundChannel_ConstructScaledAir)},
    {EXE_ROW(fn::sound::RetainedSoundChannel_ConstructUnderwater), "auto_sound", "RetainedSoundChannel_ConstructUnderwater", GAME_MEMBER(RetainedSoundChannel_ConstructUnderwater)},
    {EXE_ROW(fn::sound::RetainedSoundChannel_ScalarDeleteUnderwater), "auto_sound", "RetainedSoundChannel_ScalarDeleteUnderwater", GAME_MEMBER(RetainedSoundChannel_ScalarDeleteUnderwater)},
};
extern "C" const x32::Fn k3a_00A7D910 = GAME_MEMBER(SoundListenerTable_Resize); extern "C" void k3_00A7D910(x32::Cpu& c) { k3a_00A7D910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
