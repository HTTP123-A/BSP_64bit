// xsounda7fd40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7fd40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7fd40e {
namespace {
// A7FD40
SoundListenerOwner* SoundListenerOwner_Construct_Provisional(SoundListenerOwner* self) {
    self->nativeVtableA4 = kTable_LogicalTextureBase;
    self->referencesA8 = 1;
    self->nativeVtableA4 = kTable_SoundListenerOwner;
    self->field_8.data = 0;
    self->field_C = 0;
    self->field_10 = 0;
    Object_4 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_20, &local);
    self->transformC4 = 0.0f;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->field_60 = 0;
    self->field_64 = 0;
    return self;
}

// A7FE00
void SoundListenerOwner_Destroy(SoundListenerOwner* self) {
    auto* soundListenerTable = &self->field_8;
    exe::SoundListenerTable_Resize(soundListenerTable, 0);
    exe::free(soundListenerTable->data);
    exe::RefCounted_DestroyBase(self);
}

// A81480
SoundSystem* SoundSystem_Construct_Provisional(SoundSystem* self) {
    exe::SoundSystem_RegisterSingletonBase_Provisional(self);
    self->field_8 = 1.8e+02f;
    self->minFrequency = 3.6e+02f;
    self->maxFrequency = 5e+03f;
    self->speakerLayout = 2e+03f;
    self->field_18 = 0.5f;
    self->driverCount = 2.0f;
    self->distanceBands = 8e+02f;
    self->queriedOutput = 1.2e+03f;
    self->queriedSpeakerMode = 1.8e+03f;
    self->requestedSpeakerMode = 2.2e+03f;
    self->field_30 = 2e+02f;
    self->vtable = kTable_SoundSystem;
    self->field_4 = 1.0f;
    self->memoryFailures = 3.0f;
    self->types = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    auto* object = &self->field_74;
    self->field_4C = 1.0f;
    self->silent = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    self->field_69 = 0;
    self->field_6C = 1.0f;
    self->field_70 = 1;
    exe::function_BF7CD1(object, 4, 3, kFunction_PointerSlot_ConstructNull, kFunction_RefCountedPointerSlot_Destroy);
    exe::function_BF7CD1(&self->field_80, 4, 3, kFunction_PointerSlot_ConstructNull_, kFunction_RefCountedPointerSlot_Destroy_);
    self->field_8C = 0;
    self->field_90 = 0;
    self->field_94 = 0;
    self->classes = 0;
    self->field_9C = 0;
    self->field_A0 = 0;
    exe::SoundListenerOwner_Construct_Provisional(&self->listeners);
    self->environment = -1;
    self->field_118 = 0;
    self->field_11C = 0;
    self->field_120 = 1;
    self->field_124 = 0;
    self->field_128 = 0;
    self->field_12C = 0;
    self->field_130 = 0;
    self->field_134 = 0;
    self->field_138 = 0;
    self->field_13C = 0;
    self->field_140 = 0;
    self->field_144 = 0;
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    self->field_154 = 0;
    self->field_160 = 0;
    self->field_164 = 0;
    self->field_168 = 0;
    self->field_16C = 0;
    self->field_158 = 100;
    self->field_15C = kFunction_FourVectorRecord_Construct;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundListenerOwner_Construct_Provisional), "auto_sound", "SoundListenerOwner_Construct_Provisional", GAME_MEMBER(SoundListenerOwner_Construct_Provisional)},
    {EXE_ROW(fn::sound::BSP_SoundListenerOwner_Destroy), "auto_sound", "SoundListenerOwner_Destroy", GAME_MEMBER(SoundListenerOwner_Destroy)},
    {EXE_ROW(fn::sound::BSP_SoundSystem_Construct_Provisional), "auto_sound", "SoundSystem_Construct_Provisional", GAME_MEMBER(SoundSystem_Construct_Provisional)},
};
extern "C" const x32::Fn k3a_00A7FD40 = GAME_MEMBER(SoundListenerOwner_Construct_Provisional); extern "C" void k3_00A7FD40(x32::Cpu& c) { k3a_00A7FD40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A81480 = GAME_MEMBER(SoundSystem_Construct_Provisional); extern "C" void k3_00A81480(x32::Cpu& c) { k3a_00A81480(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
