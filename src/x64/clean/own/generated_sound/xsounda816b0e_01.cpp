// xsounda816b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda816b0e_calls.h"

namespace game::xsounda816b0e {
namespace {
// A816B0
void SoundSystem_DestructBase(SoundSystem* self, s32 extra) {
    self->vtable = kTable_SoundSystem;
    auto* soundSystemDsps = &self->field_134;
    exe::SoundSystemDsps_Resize_Provisional(soundSystemDsps, 0);
    exe::free(soundSystemDsps->field_0);
    auto* soundConfiguredGroups = &self->field_128;
    exe::SoundConfiguredGroups_Resize_Provisional(soundConfiguredGroups, 0);
    exe::free(soundConfiguredGroups->field_0);
    exe::SoundListenerOwner_Destroy(&self->listeners, extra);
    auto* soundClassTable = &self->classes;
    exe::SoundClassTable_Resize(soundClassTable, 0);
    exe::free(soundClassTable->field_0);
    auto* soundEntryArray = &self->field_8C;
    exe::SoundEntryArray_Resize(soundEntryArray, 0);
    exe::free(soundEntryArray->field_0);
    exe::destroyArray(&self->field_80, 4, 3, kFunction_RefCountedPointerSlot_Destroy);
    exe::destroyArray(&self->field_74, 4, 3, kFunction_RefCountedPointerSlot_Destroy_);
    auto* soundConfiguredTypes = &self->types;
    exe::SoundConfiguredTypes_Resize_Provisional(soundConfiguredTypes, 0);
    exe::free(soundConfiguredTypes->field_0);
    exe::SoundManager_UnregisterSingletonDestructor(self);
}

// ---- functions whose arguments come in registers
void enter_A816B0(Cpu& c) { enterPrivate(c, 0, [&] { return SoundSystem_DestructBase(incoming<SoundSystem*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::sound::BSP_SoundSystem_DestructBase), "auto_sound", "SoundSystem_DestructBase", enter_A816B0},
};
const bool installed = install(rows);
}  // namespace
}
