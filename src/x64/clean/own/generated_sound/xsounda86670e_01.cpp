// xsounda86670e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda86670e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda86670e {
namespace {
// A86670
void SoundStream_SetRowGain(SoundStream* self, s32 row, float gain) {
    auto* object = as<Object_3>(advance(self->field_48.get(), row * 12));
    object->field_0 = gain;
    object->field_4 = gain;
}

// A86710
void SoundStream_SelectRow(SoundStream* self, s32 arg1) {
    const s32 recordByName = exe::DialogTable_FindRecordByName(self->dialogTable_3C, arg1);
    auto* dialogTable_3C = self->dialogTable_3C.get();
    if (dialogTable_3C->field_C > 0) {
        auto* child_48 = self->field_48.get();
        s32 value = 0;
        do {
            const float x_4 = child_48->field_4;
            float x{};
            if (value == recordByName) {
                child_48->field_0 = 1.0f;
                x = x_4 - 1.0f;
            }
            else {
                child_48->field_0 = 0.0f;
                x = x_4 - 0.0f;
            }
            float x2 = x / 3.0f;
            if (!(x2 > 0.0f)) x2 = -0.0f - x2;
            child_48->field_8 = x2;
            ++value;
            child_48 = advance(child_48, 12);
        } while (value < dialogTable_3C->field_C);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundStream_SetRowGain), "auto_sound", "SoundStream_SetRowGain", GAME_MEMBER(SoundStream_SetRowGain)},
    {EXE_ROW(fn::files::BSP_SoundStream_SelectRow), "auto_sound", "SoundStream_SelectRow", GAME_MEMBER(SoundStream_SelectRow)},
};
extern "C" const x32::Fn k3a_00A86710 = GAME_MEMBER(SoundStream_SelectRow); extern "C" void k3_00A86710(x32::Cpu& c) { k3a_00A86710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A86670 = GAME_MEMBER(SoundStream_SetRowGain); extern "C" void k3_00A86670(x32::Cpu& c) { k3a_00A86670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
