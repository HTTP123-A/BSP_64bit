// xsounda7f560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7f560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7f560e {
namespace {
// A7F560
void SoundConfigurationEffects_Shutdown(SoundConfigurationEffects* self, s32 extra) {
    while (self->field_12C != 0) {
        SoundConfiguredGroup* soundConfiguredGroup = pointer<SoundConfiguredGroup>(self->field_128 + self->field_12C * 24 - 24);
        exe::SoundConfiguredGroup_ReleaseEffects(soundConfiguredGroup);
        const s32 value_12C = self->field_12C;
        if (value_12C != 0) {
            exe::SoundConfiguredGroup_DestroyStorage(self->field_128 + value_12C * 24 - 24, extra);
            --self->field_12C;
        }
    }
    const s32 value_14C = self->field_14C;
    if (value_14C != 0) {
        exe::function_C2DE30(value_14C);
        exe::function_C2DE2A(self->field_14C);
    }
    const s32 value_144 = self->field_144;
    if (value_144 != 0) {
        exe::function_C2DE24(value_144);
        self->field_144 = 0;
    }
    const s32 value_148 = self->field_148;
    if (value_148 != 0) {
        exe::function_C2DE24(value_148);
        self->field_148 = 0;
    }
    const s32 value_150 = self->field_150;
    if (value_150 != 0) {
        exe::function_C2DE30(value_150);
        exe::function_C2DE2A(self->field_150);
    }
    const s32 value_154 = self->field_154;
    if (value_154 != 0) {
        exe::function_C2DE30(value_154);
        exe::function_C2DE2A(self->field_154);
    }
}

// A7F640
SoundInstance* SoundSystem_CreateNonspatialChannel(SoundSystem* self, SoundSample* soundSample, s32 arg2, s32 arg3, s32 arg4) {
    ++self->field_160;
    if (exe::SoundSample_HasFmodSound(soundSample)) {
        auto* allocate2 = as<SoundInstance>(allocate(92u));
        if (allocate2) {
            auto* soundClassTable = &self->classes;
            if (arg2 >= soundClassTable->field_4) exe::SoundClassTable_Resize(soundClassTable, arg2 + 1);
            exe::SoundInstance_Construct(allocate2, soundSample, soundClassTable->field_0 + arg2 * 4, arg3, arg4);
            allocate2->vtable = kTable_SoundChannel;
            allocate2->field_5A = 0;
            allocate2->handle = 0;
            allocate2->field_59 = 1;
            allocate2->field_58 = 1;
            return allocate2;
        }
    }
    return nullptr;
}

// ---- functions whose arguments come in registers
void enter_A7F560(Cpu& c) { enterPrivate(c, 0, [&] { return SoundConfigurationEffects_Shutdown(incoming<SoundConfigurationEffects*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::sound::BSP_SoundConfigurationEffects_Shutdown), "auto_sound", "SoundConfigurationEffects_Shutdown", enter_A7F560},
    {EXE_ROW(fn::sound::SoundSystem_CreateNonspatialChannel), "auto_sound", "SoundSystem_CreateNonspatialChannel", GAME_MEMBER(SoundSystem_CreateNonspatialChannel)},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A7F560 = &::game::xsounda7f560e::enter_A7F560; extern "C" void k3_00A7F560(x32::Cpu& c) { k3a_00A7F560(c); }   // K3 direct target (batch 6: adapter of this module)
