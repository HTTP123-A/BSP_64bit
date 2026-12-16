// xsounda7f240e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7f240e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7f240e {
namespace {
// A7F240
void SoundConfiguredGroups_Resize_Provisional(SoundConfiguredGroups* self, s32 arg1) {
    if (arg1 > self->field_8) exe::SoundConfiguredGroups_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 24;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_2* object = pointer<Object_2>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_14 = 0;
            }
            value += 24;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        exe::SoundConfiguredGroup_DestroyStorage(self->field_0 + self->field_4 * 24, -1);
    }
    self->field_4 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundConfiguredGroups_Resize_Provisional), "auto_sound", "SoundConfiguredGroups_Resize_Provisional", GAME_MEMBER(SoundConfiguredGroups_Resize_Provisional)},
};
extern "C" const x32::Fn k3a_00A7F240 = GAME_MEMBER(SoundConfiguredGroups_Resize_Provisional); extern "C" void k3_00A7F240(x32::Cpu& c) { k3a_00A7F240(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
