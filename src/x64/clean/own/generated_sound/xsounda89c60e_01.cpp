// xsounda89c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda89c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda89c60e {
namespace {
// A89C60
float SoundEvent_GetProgressConstant() {
    return 0.333f;
}

// A89D00
float SoundEvent_GetAudibility(SoundEvent* self) {
    if (self->handle == 0) return 0.0f;
    auto* get = exe::SoundEventQueryLock_Get(self);
    auto* child_4 = get->field_4.get();
    Object_2 local{};
    local.field_4 = 1.8938196e-38f;
    local.field_8.address = addressOf(child_4);
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    const s32 handle = self->handle;
    local.field_0 = 0;
    exe::function_C2DFC2(handle, &local);
    const s32 value_0 = local.field_0;
    if (value_0 == 0) {
        local.field_4 = 0.0f;
    }
    else {
        local.field_4 = exe::SoundEvent_MaxGroupAudibility(self, value_0);
    }
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    return local.field_4;
}

// A89DC0
SpatialSoundEvent* SpatialSoundEvent_Construct(SpatialSoundEvent* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, float x5, float x6, float x7, float x8, float x9, float x10) {
    exe::SoundInstance_Construct(self, arg1, arg2, arg3, arg4);
    self->enabled38 = kTable_SoundEvent;
    self->field_58 = 0;
    self->parametersDirty64 = 0;
    self->channelGroup68 = 0;
    self->position6c = 0;
    self->field_68 = 0;
    self->handle = 0;
    self->distanceBand88 = 0.0f;
    self->spatialDirty84 = 0.0f;
    self->field_78 = 0.0f;
    self->field_6C = 0.0f;
    self->velocity78 = 0.0f;
    self->field_74 = 0.0f;
    self->field_88 = 0;
    self->field_8C = 0;
    self->enabled38 = kTable_SpatialSoundEvent;
    self->field_78 = x8;
    self->spatialDirty84 = x9;
    self->distanceBand88 = x10;
    self->field_6C = x5;
    self->velocity78 = x6;
    self->field_74 = x7;
    self->ended8c = 1;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundEvent_GetProgressConstant), "auto_sound", "SoundEvent_GetProgressConstant", GAME_STDCALL(SoundEvent_GetProgressConstant)},
    {EXE_ROW(fn::sound::SoundEvent_GetAudibility), "auto_sound", "SoundEvent_GetAudibility", GAME_MEMBER(SoundEvent_GetAudibility)},
    {EXE_ROW(fn::sound::BSP_SpatialSoundEvent_Construct), "auto_sound", "SpatialSoundEvent_Construct", GAME_MEMBER(SpatialSoundEvent_Construct)},
};
extern "C" const x32::Fn k3a_00A89DC0 = GAME_MEMBER(SpatialSoundEvent_Construct); extern "C" void k3_00A89DC0(x32::Cpu& c) { k3a_00A89DC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
