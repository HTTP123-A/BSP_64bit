// xsounda7f050e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7f050e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7f050e {
namespace {
// A7F050
void SoundListenerTable_AppendRetained(SoundListenerTable* self, Ref<Object_2>* to) {
    const s32 strings = self->strings;
    if (self->count == strings) {
        s32 value = strings * 2;
        if (value <= 1) value = 1;
        exe::SoundListenerTable_Reserve(self, value);
    }
    Ref<Object_2>* p = pointer<Ref<Object_2>>(self->data + self->count * 4);
    if (p) {
        (*p).address = 0;
        auto* to2 = (*to).get();
        if (to2) {
            (*p).address = addressOf(to2);
            hold(to2);
        }
    }
    ++self->count;
}

// A7F0F0
s32 SoundClassArray_GetGrowingSlot(SoundClassArray* self, s32 arg1) {
    if (arg1 >= self->field_4) exe::SoundClassTable_Resize(self, arg1 + 1);
    return self->field_0 + arg1 * 4;
}

// A7F160
void SoundConfiguredGroups_Reserve(SoundConfiguredGroups* self, s32 arg1) {
    if (arg1 < 16) arg1 = 16;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 24);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 24;
        SoundConfiguredGroup* soundConfiguredGroup = pointer<SoundConfiguredGroup>(value + new_);
        if (soundConfiguredGroup) exe::SoundConfiguredGroup_CopyConstruct(soundConfiguredGroup, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::SoundConfiguredGroup_DestroyStorage(self->field_0 + j * 24, j * 24);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundListenerTable_AppendRetained), "auto_sound", "SoundListenerTable_AppendRetained", GAME_MEMBER(SoundListenerTable_AppendRetained)},
    {EXE_ROW(fn::sound::SoundClassArray_GetGrowingSlot), "auto_sound", "SoundClassArray_GetGrowingSlot", GAME_MEMBER(SoundClassArray_GetGrowingSlot)},
    {EXE_ROW(fn::sound::BSP_SoundConfiguredGroups_Reserve), "auto_sound", "SoundConfiguredGroups_Reserve", GAME_MEMBER(SoundConfiguredGroups_Reserve)},
};
extern "C" const x32::Fn k3a_00A7F050 = GAME_MEMBER(SoundListenerTable_AppendRetained); extern "C" void k3_00A7F050(x32::Cpu& c) { k3a_00A7F050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7F160 = GAME_MEMBER(SoundConfiguredGroups_Reserve); extern "C" void k3_00A7F160(x32::Cpu& c) { k3a_00A7F160(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
