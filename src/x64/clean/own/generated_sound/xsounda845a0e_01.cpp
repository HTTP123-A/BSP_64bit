// xsounda845a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda845a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda845a0e {
namespace {
// A845A0
void SoundResourceCache_ResizeRecords_Provisional(SoundResourceCache* self, SoundResourceCacheRecord* soundResourceCacheRecord) {
    if (s32(addressOf(soundResourceCacheRecord)) > self->field_8) {
        exe::SoundResourceCacheRecords_Reserve(self, soundResourceCacheRecord);
    }
    for (auto* soundResourceCacheRecord_4 = self->soundResourceCacheRecord_4.get(); s32(addressOf(soundResourceCacheRecord_4)) < s32(addressOf(soundResourceCacheRecord)); soundResourceCacheRecord_4 = advance(soundResourceCacheRecord_4, 1)) {
        Object_4* object = pointer<Object_4>(s32(addressOf(soundResourceCacheRecord_4)) * 44 + s32(self->table));
        if (object) {
            object->field_0 = 0;
            object->field_4 = 0;
            auto* object2 = &object->field_8;
            object2->field_4 = exe::PooledStringList_AllocateSentinel();
            object2->field_8 = 0;
            object->field_24 = 0;
            object->field_20 = 0;
            object->field_1C = 0;
            object->field_18 = 0;
            object->field_14 = 0;
        }
    }
    while (s32(addressOf(soundResourceCacheRecord)) < s32(self->soundResourceCacheRecord_4.address)) {
        self->soundResourceCacheRecord_4.address = addressOf(advance(self->soundResourceCacheRecord_4.get(), -1));
        exe::SoundResourceCacheRecord_DestroyStorage_Provisional(s32(self->soundResourceCacheRecord_4.address) * 44 + s32(self->table));
    }
    self->soundResourceCacheRecord_4.address = addressOf(soundResourceCacheRecord);
}

// A84C90
// to polish: 5 places without a name
void SoundResourceCache_ClearResources(SoundResourceCache* self) {
    while (self->field_8 != 0) {
        Object_6* object = pointer<Object_6>(at<s32>(self->soundResourceCacheRecord_4, self->field_8 * 44 + -4));
        const s32 result = callVirtual<s32>(object, 3);
        self->field_10 -= result;
        Object_6* object2 = pointer<Object_6>(at<s32>(self->soundResourceCacheRecord_4, self->field_8 * 44 + -4));
        callVirtual(self, 4, {object2});
        const s32 value_8 = self->field_8;
        if (value_8 != 0) {
            exe::SoundResourceCacheRecord_DestroyStorage_Provisional(advance(self->soundResourceCacheRecord_4.get(), value_8 * 44 + -44));
            --self->field_8;
        }
    }
    exe::SoundResourceCache_ResizeRecords_Provisional(&self->soundResourceCacheRecord_4, 0);
}

// A858F0
SoundResourceOwner* SoundResourceOwner_Construct_Provisional(SoundResourceOwner* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    Object_12 local{};
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1e+01f;
    local.field_10 = 1e+09f;
    self->nativeVtable00 = kTable_SoundResourceOwner;
    SoundSampleParameters soundSampleParameters{};
    soundSampleParameters.field_0 = 0;
    soundSampleParameters.field_4 = 0;
    soundSampleParameters.field_8 = 0;
    local.field_0 = 0;
    local.field_15 = 0;
    local.field_16 = 0;
    local.field_14 = 0;
    local.field_1C = 0.0f;
    local.field_18 = 0.0f;
    local.field_24 = -1;
    local.field_38 = 0;
    local.field_21 = 0;
    local.field_22 = 0;
    local.field_20 = 0;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 19, 1);
    auto* characters = string.characters.get();
    SoundResourceCacheRecord* length2 = pointer<SoundResourceCacheRecord>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(kText_sound_gui_error_fsb), addressOf(&length2->field_1));
    self->field_14.address = addressOf(exe::SoundResourceCache_LoadOrClone_Provisional(self, &string, &local, 1, 1));
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
    }
    exe::SoundSampleParameters_Resize(&soundSampleParameters, 0);
    exe::free(soundSampleParameters.field_0);
    return self;
}

// A85A50
void SoundResourceOwner_Destroy(SoundResourceOwner* self) {
    self->nativeVtable00 = kTable_SoundResourceOwner;
    auto* child_14 = self->field_14.get();
    if (child_14) {
        letGo(child_14);
        self->field_14.address = 0;
    }
    exe::SoundResourceOwner_DestroyBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundResourceCache_ResizeRecords_Provisional), "auto_sound", "SoundResourceCache_ResizeRecords_Provisional", GAME_MEMBER(SoundResourceCache_ResizeRecords_Provisional)},
    {EXE_ROW(fn::sound::SoundResourceCache_ClearResources), "auto_sound", "SoundResourceCache_ClearResources", GAME_MEMBER(SoundResourceCache_ClearResources)},
    {EXE_ROW(fn::files::BSP_SoundResourceOwner_Construct_Provisional), "auto_sound", "SoundResourceOwner_Construct_Provisional", GAME_MEMBER(SoundResourceOwner_Construct_Provisional)},
    {EXE_ROW(fn::sound::SoundResourceOwner_Destroy), "auto_sound", "SoundResourceOwner_Destroy", GAME_MEMBER(SoundResourceOwner_Destroy)},
};
extern "C" const x32::Fn k3a_00A845A0 = GAME_MEMBER(SoundResourceCache_ResizeRecords_Provisional); extern "C" void k3_00A845A0(x32::Cpu& c) { k3a_00A845A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A858F0 = GAME_MEMBER(SoundResourceOwner_Construct_Provisional); extern "C" void k3_00A858F0(x32::Cpu& c) { k3a_00A858F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
