// xsounda7f710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7f710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7f710e {
namespace {
// A7F710
s32 SoundManager_CreateSpatialSound(SoundSystem* self, SoundSample* soundSample, s32 arg2, s32 arg3, s32 arg4) {
    ++self->field_160;
    Object_4 local{};
    if (!exe::SoundSample_HasFmodSound(soundSample)) {
        auto* allocate2 = as<SpatialSoundEvent>(allocate(144u));
        if (allocate2) {
            local.field_C = 0.0f;
            local.field_10 = 0.0f;
            local.field_14 = 0.0f;
            auto* soundClassTable = &self->classes;
            local.field_0 = 0.0f;
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            if (arg2 >= soundClassTable->field_4) exe::SoundClassTable_Resize(soundClassTable, arg2 + 1);
            const s32 value_0 = bitsOf(local.field_0);
            const s32 value_4 = bitsOf(local.field_4);
            const s32 value_8 = bitsOf(local.field_8);
            const s32 value_C = bitsOf(local.field_C);
            const s32 value_10 = bitsOf(local.field_10);
            const s32 value_14 = bitsOf(local.field_14);
            return exe::SpatialSoundEvent_Construct(allocate2, soundSample, soundClassTable->field_0.get() + arg2, arg3, arg4, value_0, value_4, value_8, value_C, value_10, value_14);
        }
    }
    else {
        auto* allocate3 = as<SpatialSoundChannel>(allocate(132u));
        if (allocate3) {
            local.field_C = 0.0f;
            local.field_10 = 0.0f;
            local.field_14 = 0.0f;
            auto* soundClassTable2 = &self->classes;
            local.field_0 = 0.0f;
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            if (arg2 >= soundClassTable2->field_4) exe::SoundClassTable_Resize(soundClassTable2, arg2 + 1);
            const s32 value_02 = bitsOf(local.field_0);
            const s32 value_42 = bitsOf(local.field_4);
            const s32 value_82 = bitsOf(local.field_8);
            const s32 value_C2 = bitsOf(local.field_C);
            const s32 value_102 = bitsOf(local.field_10);
            const s32 value_142 = bitsOf(local.field_14);
            return exe::SpatialSoundChannel_Construct(allocate3, soundSample, soundClassTable2->field_0.get() + arg2, arg3, arg4, value_02, value_42, value_82, value_C2, value_102, value_142);
        }
    }
    return 0;
}

// A7F8E0
void SoundManager_SetClassLevel(SoundManager* self, s32 arg1, float x2) {
    auto* soundClassTable = &self->field_98;
    if (arg1 >= self->field_98.field_4) exe::SoundClassTable_Resize(soundClassTable, arg1 + 1);
    if (soundClassTable->field_0.get()[arg1]->field_10 != x2) {
        if (arg1 >= soundClassTable->field_4) exe::SoundClassTable_Resize(soundClassTable, arg1 + 1);
        soundClassTable->field_0.get()[arg1]->field_10 = x2;
        exe::SoundManager_DirtyClassEntries(self, 1u << s32(arg1 & 0x1Fu));
    }
}

// A7F9F0
void SoundListenerTable_AppendCopy(SoundListenerTable* self, SoundListener* soundListener) {
    Ref<SoundListener> local{};
    local.address = addressOf(soundListener);
    auto* local2 = local.get();
    auto* strings = self->strings.get();
    auto* soundListenerTable = as<SoundListenerTable>(&self->strings);
    auto* p = strings + self->field_C;
    for (; strings != p; ++strings) {
        auto* strings2 = (*strings).get();
        const s32 value_8 = strings2->field_8;
        const s32 value_82 = local2->field_8;
        if (value_8 == value_82 && value_8 != 0 && value_82 != 0) exe::stricmp(strings2->field_C, local2->field_C);
    }
    auto* allocate2 = as<SoundListener>(allocate(16u));
    local.address = addressOf(allocate2);
    SoundListener* constructCopy{};
    if (!allocate2) {
        constructCopy = nullptr;
    }
    else {
        constructCopy = exe::SoundListener_ConstructCopy(allocate2, local2);
    }
    local.address = addressOf(constructCopy);
    exe::SoundListenerTable_AppendRetained(soundListenerTable, &local);
    if (constructCopy && call<s32>(imported(kImport_InterlockedDecrement), 0, {&constructCopy->field_4}) == 0) {
        callVirtual(constructCopy, 0 /* InvokeDeletingDestructor */);
    }
}

// A7FB50
SoundConfiguredType* SoundConfiguredType_CopyConstruct(SoundConfiguredType* self, String* string) {
    self->name = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* soundSamplePointers = &self->listener;
    soundSamplePointers->field_0 = 0;
    soundSamplePointers->field_4 = 0;
    soundSamplePointers->field_8 = 0;
    exe::SoundSamplePointers_Assign(soundSamplePointers, 0, advance(string, 8));
    return self;
}

// A7FBD0
void SoundConfiguredTypes_Reserve(SoundConfiguredTypes* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 20);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 20;
        SoundConfiguredType* soundConfiguredType = pointer<SoundConfiguredType>(value + new_);
        if (soundConfiguredType) exe::SoundConfiguredType_CopyConstruct(soundConfiguredType, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::SoundConfiguredType_DestroyStorage(self->field_0 + j * 20, j * 20);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// A7FCC0
void SoundConfiguredTypes_Resize_Provisional(SoundConfiguredTypes* self, s32 arg1) {
    if (arg1 > self->field_8) exe::SoundConfiguredTypes_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 20;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_16* object = pointer<Object_16>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
            }
            value += 20;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        exe::SoundConfiguredType_DestroyStorage(self->field_0 + self->field_4 * 20, -1);
    }
    self->field_4 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundManager_CreateSpatialSound), "auto_sound", "SoundManager_CreateSpatialSound", GAME_MEMBER(SoundManager_CreateSpatialSound)},
    {EXE_ROW(fn::sound::SoundManager_SetClassLevel), "auto_sound", "SoundManager_SetClassLevel", GAME_MEMBER(SoundManager_SetClassLevel)},
    {EXE_ROW(fn::sound::BSP_SoundListenerTable_AppendCopy), "auto_sound", "SoundListenerTable_AppendCopy", GAME_MEMBER(SoundListenerTable_AppendCopy)},
    {EXE_ROW(fn::sound::BSP_SoundConfiguredType_CopyConstruct), "auto_sound", "SoundConfiguredType_CopyConstruct", GAME_MEMBER(SoundConfiguredType_CopyConstruct)},
    {EXE_ROW(fn::sound::BSP_SoundConfiguredTypes_Reserve), "auto_sound", "SoundConfiguredTypes_Reserve", GAME_MEMBER(SoundConfiguredTypes_Reserve)},
    {EXE_ROW(fn::sound::BSP_SoundConfiguredTypes_Resize_Provisional), "auto_sound", "SoundConfiguredTypes_Resize_Provisional", GAME_MEMBER(SoundConfiguredTypes_Resize_Provisional)},
};
extern "C" const x32::Fn k3a_00A7FB50 = GAME_MEMBER(SoundConfiguredType_CopyConstruct); extern "C" void k3_00A7FB50(x32::Cpu& c) { k3a_00A7FB50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7FBD0 = GAME_MEMBER(SoundConfiguredTypes_Reserve); extern "C" void k3_00A7FBD0(x32::Cpu& c) { k3a_00A7FBD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7FCC0 = GAME_MEMBER(SoundConfiguredTypes_Resize_Provisional); extern "C" void k3_00A7FCC0(x32::Cpu& c) { k3a_00A7FCC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
