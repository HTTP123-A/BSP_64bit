// xsounda84450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda84450e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda84450e {
namespace {
// A84450
void SoundResourceCacheRecords_Reserve(SoundResourceCacheRecords* self, s32 requested) {
    if (requested < 64) requested = 64;
    if (self->field_8 >= requested) return;
    const s32 new_ = exe::operator_new(requested * 44);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 44;
        SoundResourceCacheRecord* soundResourceCacheRecord = pointer<SoundResourceCacheRecord>(value + new_);
        if (soundResourceCacheRecord) exe::SoundResourceCacheRecord_CopyConstruct(soundResourceCacheRecord, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::SoundResourceCacheRecord_DestroyStorage_Provisional(self->field_0 + j * 44);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = requested;
}

// A84530
void SoundResourceCacheRecord_Append_Provisional(SoundResourceCacheRecord* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 64) value = 64;
        exe::SoundResourceCacheRecords_Reserve(self, value);
    }
    SoundResourceCacheRecord* soundResourceCacheRecord = pointer<SoundResourceCacheRecord>(self->field_4 * 44 + self->field_0);
    if (soundResourceCacheRecord) exe::SoundResourceCacheRecord_CopyConstruct(soundResourceCacheRecord, arg1);
    ++self->field_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecords_Reserve), "auto_sound", "SoundResourceCacheRecords_Reserve", GAME_MEMBER(SoundResourceCacheRecords_Reserve)},
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecord_Append_Provisional), "auto_sound", "SoundResourceCacheRecord_Append_Provisional", GAME_MEMBER(SoundResourceCacheRecord_Append_Provisional)},
};
extern "C" const x32::Fn k3a_00A84450 = GAME_MEMBER(SoundResourceCacheRecords_Reserve); extern "C" void k3_00A84450(x32::Cpu& c) { k3a_00A84450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A84530 = GAME_MEMBER(SoundResourceCacheRecord_Append_Provisional); extern "C" void k3_00A84530(x32::Cpu& c) { k3a_00A84530(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
