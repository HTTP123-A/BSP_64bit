// xsounda82c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda82c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda82c60e {
namespace {
// A82C60
void SoundSample_Destruct(SoundSample* self) {
    Object_5 local{};
    local.soundSample_8.address = addressOf(self);
    self->vtable = kTable_SoundSample;
    if (self->field_68) {
        exe::function_C2DDEE(&local.field_4, 0);
        if (callInterface<s32>(self->field_68.get(), 2, {0, 1}) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
        if (callInterface<s32>(self->field_68.get(), 2, {0, 1}) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
        exe::function_C2DDEE(&local, 0);
        auto* data = self->data.get();
        data->field_28 = data->field_28 + local.field_0 - local.field_4;
        auto* characters = self->name.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_F8BBEC);
        exe::function_4254B0(characters, kText_SOUND_s_mem_d, characters, local.field_0 - local.field_4);
    }
    exe::SoundSampleCache_RemoveByPointer(g_F8BBE8, self);
    auto* data2 = self->data.get();
    if (data2) {
        letGo(data2);
        self->data.address = 0;
    }
    auto* soundSamplePointers = &self->field_6C;
    exe::SoundSamplePointers_Resize(soundSamplePointers, 0);
    exe::free(soundSamplePointers->field_0);
    self->eventPath.destroy();
    self->field_58.destroy();
    self->name.destroy();
    auto* soundSampleParameters = &self->field_44;
    exe::SoundSampleParameters_Resize(soundSampleParameters, 0);
    exe::free(soundSampleParameters->field_0);
    exe::RefCounted_DestroyBase(self);
}

// A83E80
s32 SoundSampleCache_EraseIterator(SoundAuxiliaryTree* self, Object_8* object) {
    u32 local[2]{};
    return exe::STL_SoundSampleTree_EraseIterator(&self->field_4, local, object->field_0, object->field_4);
}

// A842E0
s32 SoundResourceCacheRecord_DestroyStorage_Provisional(SoundResourceCacheRecord* self) {
    auto* pooledStringList = &self->field_8;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free_BF65AC(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_0 + 1;
    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
    const s32 returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, value, 1);
    return returnBlock;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundSample_Destruct), "auto_sound", "SoundSample_Destruct", GAME_MEMBER(SoundSample_Destruct)},
    {EXE_ROW(fn::sound::SoundSampleCache_EraseIterator), "auto_sound", "SoundSampleCache_EraseIterator", GAME_MEMBER(SoundSampleCache_EraseIterator)},
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecord_DestroyStorage_Prov), "auto_sound", "SoundResourceCacheRecord_DestroyStorage_Provisional", GAME_MEMBER(SoundResourceCacheRecord_DestroyStorage_Provisional)},
};
extern "C" const x32::Fn k3a_00A842E0 = GAME_MEMBER(SoundResourceCacheRecord_DestroyStorage_Provisional); extern "C" void k3_00A842E0(x32::Cpu& c) { k3a_00A842E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
