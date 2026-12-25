// xsounda894e0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda894e0y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda894e0y {
namespace {
// A894E0
void SoundEvent_CreateAndStart(SoundEvent* self) {
    auto* eventGroups = g_F8BBD8->eventGroups.get();
    s32 value_64 = self->sample->field_64;
    if (value_64 == 0) value_64 = game::exe::var::data::data_F8BBEF;
    auto* p = &self->handle;
    if (callVirtual<s32>(eventGroups, 18, {eventGroups, value_64, 2, p}) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    const s32 result = exe::function_C2DFA4(*p);
    auto* soundSystem = g_F8BBD8.get();
    if (result != 43) {
        self->field_68 = soundSystem->field_140;
        return;
    }
    exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    self->field_68 = g_F8BBD8->field_140;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundEvent_CreateAndStart), "auto_sound", "SoundEvent_CreateAndStart", GAME_MEMBER(SoundEvent_CreateAndStart)},
};
extern "C" const x32::Fn k3a_00A894E0 = GAME_MEMBER(SoundEvent_CreateAndStart); extern "C" void k3_00A894E0(x32::Cpu& c) { k3a_00A894E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
