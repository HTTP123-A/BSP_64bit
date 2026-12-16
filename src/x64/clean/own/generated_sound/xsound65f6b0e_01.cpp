// xsound65f6b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound65f6b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound65f6b0e {
namespace {
// 65F6B0
void SupportManager_PlayUnitToUnitSound(SupportManager* self) {
    String string{};
    if (!(g_E1985C & 1)) {
        global<u32>(game::exe::var::data::data_E1985C) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E19858 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_1C = self->field_1C;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    Ref<Object_3> local{};
    exe::SoundManager_CreateTrackedSound(soundManager, &local, value_1C, g_E19858, typeByName, 1);
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

// 65F800
void SupportManager_PlayLeftRightSound(SupportManager* self) {
    String string{};
    if (!(g_E19864 & 1)) {
        global<u32>(game::exe::var::data::data_E19864) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E19860 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_24 = self->field_24;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    Ref<Object_3> local{};
    exe::SoundManager_CreateTrackedSound(soundManager, &local, value_24, g_E19860, typeByName, 1);
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

// 65F950
void SupportManager_PlayOpenSound(SupportManager* self) {
    String string{};
    if (!(g_E1986C & 1)) {
        global<u32>(game::exe::var::data::data_E1986C) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E19868 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_28 = self->field_28;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    Ref<Object_3> local{};
    exe::SoundManager_CreateTrackedSound(soundManager, &local, value_28, g_E19868, typeByName, 1);
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SupportManager_PlayUnitToUnitSound), "auto_sound", "SupportManager_PlayUnitToUnitSound", GAME_MEMBER(SupportManager_PlayUnitToUnitSound)},
    {EXE_ROW(fn::sound::BSP_SupportManager_PlayLeftRightSound), "auto_sound", "SupportManager_PlayLeftRightSound", GAME_MEMBER(SupportManager_PlayLeftRightSound)},
    {EXE_ROW(fn::sound::BSP_SupportManager_PlayOpenSound), "auto_sound", "SupportManager_PlayOpenSound", GAME_MEMBER(SupportManager_PlayOpenSound)},
};
extern "C" const x32::Fn k3a_0065F6B0 = GAME_MEMBER(SupportManager_PlayUnitToUnitSound); extern "C" void k3_0065F6B0(x32::Cpu& c) { k3a_0065F6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065F800 = GAME_MEMBER(SupportManager_PlayLeftRightSound); extern "C" void k3_0065F800(x32::Cpu& c) { k3a_0065F800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065F950 = GAME_MEMBER(SupportManager_PlayOpenSound); extern "C" void k3_0065F950(x32::Cpu& c) { k3a_0065F950(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
