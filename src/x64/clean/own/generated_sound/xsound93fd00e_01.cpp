// xsound93fd00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound93fd00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound93fd00e {
namespace {
// 93FD00
SoundSampleParameters* SoundSampleParameters_Assign(SoundSampleParameters* self, Object_2* source) {
    exe::SoundSampleParameters_Resize(self, 0);
    exe::SoundSampleParameters_Reserve(self, source->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < source->field_4; ++i) {
        const s32 value_8 = self->field_8;
        Object_3* object = pointer<Object_3>(source->field_0 + i * 16);
        if (self->field_4 == value_8) {
            s32 value2 = value_8 * 2;
            if (value2 <= 1) value2 = 1;
            exe::SoundSampleParameters_Reserve(self, value2);
        }
        Object_4* object2 = pointer<Object_4>(self->field_4 * 16 + self->field_0);
        if (object2) {
            object2->field_0 = object->field_0;
            object2->field_4 = object->field_4;
            object2->field_8 = object->field_8;
            object2->field_C = object->field_C;
        }
        ++self->field_4;
    }
    return self;
}

// 93FDB0
void SoundSampleOptions_Destruct(SoundSampleOptions* self) {
    auto* soundSampleParameters = &self->field_3C;
    exe::SoundSampleParameters_Resize(soundSampleParameters, 0);
    exe::free(soundSampleParameters->field_0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundSampleParameters_Assign), "auto_sound", "SoundSampleParameters_Assign", GAME_MEMBER(SoundSampleParameters_Assign)},
    {EXE_ROW(fn::sound::SoundSampleOptions_Destruct), "auto_sound", "SoundSampleOptions_Destruct", GAME_MEMBER(SoundSampleOptions_Destruct)},
};
extern "C" const x32::Fn k3a_0093FD00 = GAME_MEMBER(SoundSampleParameters_Assign); extern "C" void k3_0093FD00(x32::Cpu& c) { k3a_0093FD00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
