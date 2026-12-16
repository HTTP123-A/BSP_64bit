// xsounda88770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda88770e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda88770e {
namespace {
// A88770
SoundSystem* SoundSystem_Initialize(SoundSystem* self, SoundAuxiliaryTree* soundAuxiliaryTree, s32 arg2, s32 arg3) {
    Object_4& local4 = argumentObject<Object_4>(1);
    Object_3 local{};
    local.soundSystem_8.address = addressOf(self);
    exe::SoundSystem_Construct_Provisional(self);
    const bool yes = part<u8>(local4.soundAuxiliaryTree_0, 0) == 0;
    self->vtable = kTable_SoundSystem;
    self->field_174 = 0;
    self->field_70 = yes;
    auto* allocate2 = as<SoundAuxiliaryTree>(allocate(16u));
    local4.soundAuxiliaryTree_0.address = addressOf(allocate2);
    if (allocate2) exe::SoundAuxiliaryTree_Construct_Provisional(allocate2);
    const s32 global_F8BBE8 = g_F8BBE8;
    exe::SingletonLifetime_MoveObjectAfter(exe::SingletonLifetime_GetManager(), self, global_F8BBE8);
    auto* result = callVirtual<Object_6*>(g_1090AB0.get(), 5);
    self->field_118 = result->field_0;
    self->field_11C = result->field_4;
    self->field_120 = result->field_8;
    auto* p = &self->eventGroups;
    self->field_124 = result->field_C;
    if (exe::function_C2DF80(p) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    auto* p2 = &self->fmodSystem;
    if (callInterface<s32>((*p).get(), 7, {p2}) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    if (self->field_70 != 0) {
        if (exe::function_C2DF20(*p2, &local) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
        s32 value = local.field_0 - 1;
        local4.soundAuxiliaryTree_0.address = addressOf(pointer<SoundAuxiliaryTree>(0x1));
        if (value >= 0) {
            auto* p3 = &self->field_15C;
            for (;;) {
                exe::function_C2DF1A(*p2, value, &local.field_C, &self->field_158, p3, &local4);
                const s32 value2 = value - 1;
                if (value - 1 < 0) break;
                value = value2;
            }
        }
        if (exe::function_C2DF14(*p2, local4.soundAuxiliaryTree_0) == 43) {
            exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
        }
    }
    self->field_158 = 1;
    self->field_15C = 0x6b6c0;
    if (self->field_70 == 0 && exe::function_C2DF0E(*p2, 2) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    if (callInterface<s32>(self->eventGroups.get(), 0, {512, 16, 0, 0}) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    if (exe::function_C2DF08(*p2, kFunction_SoundFile_FmodOpen, kFunction_SoundFile_FmodClose, kFunction_SoundFile_FmodRead, kFunction_SoundFile_FmodSeek, 0) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    if (exe::function_C2DF02(*p2, s32(floatBits(0.3f)), 1.0f, 1.0f) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    u32 local2{};
    if (exe::function_C2DEFC(*p2, &local2) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    u32 local3{};
    if (exe::function_C2DEF6(*p2, &local3) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    if (exe::function_C2DEF0(*p2, &local.field_4) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    const s32 value_4 = local.field_4;
    switch (value_4) {
    case 1: {
        self->field_170 = 1;
        break;
    }
    case 2: {
        self->field_170 = 2;
        break;
    }
    case 3: {
        self->field_170 = 3;
        break;
    }
    case 4: {
        self->field_170 = 4;
        break;
    }
    case 5: case 7: {
        self->field_170 = 5;
        break;
    }
    case 6: {
        self->field_170 = 6;
        break;
    }
    }
    auto* allocate3 = as<SoundAuxiliaryTree>(allocate(24u));
    local4.soundAuxiliaryTree_0.address = addressOf(allocate3);
    s32 provisional{};
    if (!allocate3) {
        provisional = 0;
    }
    else {
        provisional = exe::SoundResourceOwner_Construct_Provisional(allocate3);
    }
    self->field_54 = provisional;
    exe::SoundSystem_InitializeLuaConfiguration(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundSystem_Initialize), "auto_sound", "SoundSystem_Initialize", GAME_MEMBER(SoundSystem_Initialize)},
};
extern "C" const x32::Fn k3a_00A88770 = GAME_MEMBER(SoundSystem_Initialize); extern "C" void k3_00A88770(x32::Cpu& c) { k3a_00A88770(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
