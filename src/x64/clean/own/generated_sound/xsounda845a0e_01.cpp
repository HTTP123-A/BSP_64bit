// xsounda845a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda845a0e_calls.h"
#include "own/auto/checked_iterators.h"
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

// A85560
// to polish: 6 places without a name, block left with break
void SoundResourceCache_RemoveByAlias_Provisional(SoundResourceCache* self, String* string) {
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    string3.assign(*string);
    String string2{};
    exe::NativeResourcePath_CopyConstructNormalized(&string2, &string3);
    string2.destroy();
    char* characters{};
    char* characters2{};
    char* singleton{};
    char* characters3{};
    char* p{};
    do {
        auto* soundResourceCacheRecord_4 = self->soundResourceCacheRecord_4.get();
        auto* soundResourceCacheRecord = advance(soundResourceCacheRecord_4, self->field_8 * 44);
        string2.length = addressOf(soundResourceCacheRecord);
        if (soundResourceCacheRecord_4 == soundResourceCacheRecord) {
            characters = string->characters.get();
            if (characters) break;
        }
        else {
            auto* object = as<decltype(soundResourceCacheRecord_4->field_C)>(advance(soundResourceCacheRecord_4, 12));
            bool leave = false;
            char* stricmp{};
            SoundResourceCacheRecord* soundResourceCacheRecord_8{};
            bool leave2{};
            SoundResourceCacheRecord* length2{};
            do {
                auto* child_0 = object->field_0.get();
                auto* child_02 = child_0->field_0.get();
                for (;;) {
                    leave2 = false;
                    checked::checkIterator(addressOf(advance(object, -4)) == addressOf(advance(object, -4)));
                    if (child_02 == child_0) break;
                    checked::checkIterator(child_02 != object->field_0.get());
                    soundResourceCacheRecord_8 = child_02->soundResourceCacheRecord_8.get();
                    length2 = pointer<SoundResourceCacheRecord>(string3.length);
                    if (soundResourceCacheRecord_8 == length2) {
                        if (!soundResourceCacheRecord_8) {
                            stricmp = pointer<char>(length2 ? -1 : 0);
                        }
                        else if (!length2) {
                            stricmp = &length2->field_1;
                        }
                        else {
                            stricmp = exe::stricmp(child_02->field_C, string3.characters);
                        }
                        if (!stricmp) {
                            leave2 = true;
                            break;
                        }
                    }
                    checked::checkIterator(child_02 != object->field_0.get());
                    child_02 = child_02->field_0.get();
                }
                if (leave2) {
                    leave = true;
                    break;
                }
                soundResourceCacheRecord_4 = advance(soundResourceCacheRecord_4, 44);
                object = advance(object, 44);
            } while (addressOf(soundResourceCacheRecord_4) != u32(string2.length));
            if (leave) {
                const s32 result = callVirtual<s32>(soundResourceCacheRecord_4->field_C.field_1C.get(), 3);
                self->field_10 -= result;
                s32 value = at<s32>(&soundResourceCacheRecord_4->field_1, 3);
                if (value == 0) value = game::exe::var::data::data_F8BBEC;
                auto* characters4 = string3.characters.get();
                if (!characters4) characters4 = pointer<char>(game::exe::var::data::data_F8BBEC);
                exe::function_4254B0(value, kText_removing_s, characters4, value);
                const s32 value_8 = self->field_8;
                auto* soundResourceCacheRecord_42 = self->soundResourceCacheRecord_4.get();
                if (soundResourceCacheRecord_4 != advance(soundResourceCacheRecord_42, (value_8 - 1) * 44)) {
                    exe::SoundResourceCacheRecord_Assign_Provisional(soundResourceCacheRecord_4, advance(soundResourceCacheRecord_42, value_8 * 44 + -44));
                }
                auto* soundResourceCacheRecord2 = advance(self->soundResourceCacheRecord_4.get(), self->field_8 * 44 + -44);
                exe::SoundResourceCacheRecord_DestroyStorage_Provisional(soundResourceCacheRecord2);
                --self->field_8;
                characters3 = string3.characters.get();
                if (characters3) {
                    characters2 = pointer<char>(string3.length + 1);
                    p = characters2;
                    singleton = exe::SizedStoragePool_GetSingleton(characters2);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, p, 1);
                }
                return;
            }
            characters = string->characters.get();
            if (characters) break;
        }
        characters = pointer<char>(game::exe::var::data::data_F8BBEC);
    } while (false);
    exe::function_4254B0_2(characters, kText_WARNING_Resource_not_in_container_s, characters);
    characters2 = string3.characters.get();
    if (characters2) {
        p = pointer<char>(string3.length + 1);
        characters3 = characters2;
        singleton = exe::SizedStoragePool_GetSingleton(characters2);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, p, 1);
    }
}

// A85790
void SoundResource_Destroy(SoundResource* self) {
    Object_10 local{};
    local.soundResource_8.address = addressOf(self);
    self->nativeVtable00 = kTable_SoundResource;
    if (self->field_C != 0) {
        exe::function_C2DDEE(&local.field_4, 0);
        if (exe::function_C2DEC6(self->field_C) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
        exe::function_C2DDEE(&local, 0);
        auto* characters = self->field_14.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_F8BBEC);
        exe::function_4254B0(characters, kText_SOUND_s_mem_d, characters, local.field_0 - local.field_4);
    }
    if (self->field_8) {
        exe::function_C2DDEE(&local, 0);
        if (callInterface<s32>(self->field_8.get(), 0, {}) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
        exe::function_C2DDEE(&local.field_4, 0);
        auto* characters2 = self->field_14.characters.get();
        if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_F8BBEC);
        exe::function_4254B0(characters2, kText_SOUND_s_mem_d, characters2, local.field_4 - local.field_0);
    }
    auto* string = &self->field_14;
    exe::SoundResourceCache_RemoveByAlias_Provisional(exe::SoundSystem_GetResourceOwner(g_F8BBD8), string);
    self->field_8.address = 0;
    self->field_C = 0;
    self->field_10 = 0;
    g_F8BBE4 -= self->field_28;
    string->destroy();
    exe::RefCounted_DestroyBase(self);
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
    {EXE_ROW(fn::files::BSP_SoundResourceCache_RemoveByAlias_Provisional), "auto_sound", "SoundResourceCache_RemoveByAlias_Provisional", GAME_MEMBER(SoundResourceCache_RemoveByAlias_Provisional)},
    {EXE_ROW(fn::sound::SoundResource_Destroy), "auto_sound", "SoundResource_Destroy", GAME_MEMBER(SoundResource_Destroy)},
    {EXE_ROW(fn::files::BSP_SoundResourceOwner_Construct_Provisional), "auto_sound", "SoundResourceOwner_Construct_Provisional", GAME_MEMBER(SoundResourceOwner_Construct_Provisional)},
    {EXE_ROW(fn::sound::SoundResourceOwner_Destroy), "auto_sound", "SoundResourceOwner_Destroy", GAME_MEMBER(SoundResourceOwner_Destroy)},
};
extern "C" const x32::Fn k3a_00A845A0 = GAME_MEMBER(SoundResourceCache_ResizeRecords_Provisional); extern "C" void k3_00A845A0(x32::Cpu& c) { k3a_00A845A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A85560 = GAME_MEMBER(SoundResourceCache_RemoveByAlias_Provisional); extern "C" void k3_00A85560(x32::Cpu& c) { k3a_00A85560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A858F0 = GAME_MEMBER(SoundResourceOwner_Construct_Provisional); extern "C" void k3_00A858F0(x32::Cpu& c) { k3a_00A858F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
