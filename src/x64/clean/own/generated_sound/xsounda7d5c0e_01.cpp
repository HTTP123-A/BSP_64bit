// xsounda7d5c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7d5c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7d5c0e {
namespace {
// A7D5C0
void SoundEntryArray_Append(SoundEntryArray* self, Ref<Object_2>* to) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::SoundEntryArray_Reserve(self, value);
    }
    Ref<Object_2>* p = pointer<Ref<Object_2>>(self->field_0 + self->field_4 * 4);
    if (p) {
        (*p).address = 0;
        auto* to2 = (*to).get();
        if (to2) {
            (*p).address = addressOf(to2);
            hold(to2);
        }
    }
    ++self->field_4;
}

// A7D880
// to polish: 2 places without a name
SoundConfiguredGroup* SoundConfiguredGroup_CopyConstruct(SoundConfiguredGroup* self, String* string) {
    self->name = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* soundGroupEffectPointers = &self->field_C;
    self->field_8 = at<s32>(string, 8);
    soundGroupEffectPointers->field_0 = 0;
    soundGroupEffectPointers->field_4 = 0;
    soundGroupEffectPointers->field_8 = 0;
    exe::SoundGroupEffectPointers_Assign(soundGroupEffectPointers, 0, advance(string, 12));
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundEntryArray_Append), "auto_sound", "SoundEntryArray_Append", GAME_MEMBER(SoundEntryArray_Append)},
    {EXE_ROW(fn::sound::BSP_SoundConfiguredGroup_CopyConstruct), "auto_sound", "SoundConfiguredGroup_CopyConstruct", GAME_MEMBER(SoundConfiguredGroup_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00A7D880 = GAME_MEMBER(SoundConfiguredGroup_CopyConstruct); extern "C" void k3_00A7D880(x32::Cpu& c) { k3a_00A7D880(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
