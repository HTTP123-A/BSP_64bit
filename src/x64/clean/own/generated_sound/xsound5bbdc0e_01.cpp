// xsound5bbdc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5bbdc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5bbdc0e {
namespace {
// 5BBDC0
void VoiceManager_PlayPositionalLine(VoiceManager* self, s32 arg1, Object_2* object, s32 arg3, s32 arg4) {
    Object_5& local2 = argumentObject<Object_5>(1);
    auto* child_4 = local2.field_4.get();
    Vector3 vector3{};
    Object_4 local{};
    if (child_4->field_8 >= 0) {
        auto* transform_19FC = g_E188A8->transform_19FC.get();
        if (!(transform_19FC->flags & 2)) child_4 = exe::Transform_RefreshWorldMatrix(transform_19FC);
        vector3.field_0 = transform_19FC->field_120;
        vector3.field_4 = transform_19FC->field_124;
        const s32 value_C = bitsOf(local2.field_C);
        const s32 worldValid = pointer<EntityPose>(value_C)->worldValid;
        vector3.field_8 = transform_19FC->field_128;
        if (worldValid == 0) exe::EntityPose_RefreshWorld(value_C, child_4);
        local2.field_C = pointer<EntityPose>(value_C)->field_FC - vector3.field_0;
        const float x = pointer<EntityPose>(value_C)->field_100 - vector3.field_4;
        const float x2 = pointer<EntityPose>(value_C)->field_104 - vector3.field_8;
        vector3.field_0 = local2.field_C;
        vector3.field_4 = x;
        vector3.field_8 = x2;
        local2.field_C = (2e+03f - exe::Vector3_LengthFloatThreshold(&vector3)) / 2e+03f;
        if (!(0.25f > local2.field_C) && !(0.0f >= local2.field_C)) {
            local.field_4 = 0;
            local.field_8 = 0;
            local.field_C = 0;
            exe::function_5BB020(&local, &local2);
            exe::VoiceManager_PlayLine(self, &local, 0, 0);
            const s32 value_4 = local.field_4;
            if (value_4 != 0) exe::free(value_4);
        }
    }
}

// 61EC00
void RewardsScreen_ReleaseSoundHandles(RewardsScreen* self) {
    auto* child_14 = self->field_14.get();
    if (child_14) callVirtual(child_14, 2, {0});
    auto* child_142 = self->field_14.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_142) {
        if (call<s32>(u32(global_CE2220), 0, {&child_142->field_4}) == 0) callVirtual(child_142, 0);
        self->field_14.address = 0;
    }
    self->field_14.address = 0;
    auto* child_10 = self->field_10.get();
    if (child_10 && call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
    self->field_10.address = 0;
}

// 65F170
void SupportManager_PlayUnavailableSound(SupportManager* self) {
    String string{};
    if (!(g_E1983C & 1)) {
        global<u32>(game::exe::var::data::data_E1983C) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E19838 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_10 = self->field_10;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    Ref<Object_14> local{};
    exe::SoundManager_CreateTrackedSound(soundManager, &local, value_10, g_E19838, typeByName, 1);
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

// 65F2C0
void SupportManager_PlaySpToUnitSound(SupportManager* self) {
    String string{};
    if (!(g_E19844 & 1)) {
        global<u32>(game::exe::var::data::data_E19844) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E19840 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_14 = self->field_14;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    Ref<Object_14> local{};
    exe::SoundManager_CreateTrackedSound(soundManager, &local, value_14, g_E19840, typeByName, 1);
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

// 65F410
void SupportManager_PlayChangeWeaponSound(SupportManager* self) {
    String string{};
    if (!(g_E1984C & 1)) {
        global<u32>(game::exe::var::data::data_E1984C) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E19848 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_18 = self->field_18;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    Ref<Object_14> local{};
    exe::SoundManager_CreateTrackedSound(soundManager, &local, value_18, g_E19848, typeByName, 1);
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

// 65F560
void HudSupportManager_PlaySound(HudSupportManager* self) {
    String string{};
    if (!(g_E19854 & 1)) {
        global<u32>(game::exe::var::data::data_E19854) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_E19850 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    string.construct(pointer<char>(kText_Normal));
    auto* soundManager = g_F8BBD8.get();
    const s32 value_20 = self->field_20;
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
    Ref<Object_14> local{};
    exe::SoundManager_CreateTrackedSound(soundManager, &local, value_20, g_E19850, typeByName, 1);
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::playVoiceAt), "auto_sound", "VoiceManager_PlayPositionalLine", GAME_MEMBER(VoiceManager_PlayPositionalLine)},
    {EXE_ROW(fn::sound::BSP_RewardsScreen_ReleaseSoundHandles), "auto_sound", "RewardsScreen_ReleaseSoundHandles", GAME_MEMBER(RewardsScreen_ReleaseSoundHandles)},
    {EXE_ROW(fn::sound::BSP_SupportManager_PlayUnavailableSound), "auto_sound", "SupportManager_PlayUnavailableSound", GAME_MEMBER(SupportManager_PlayUnavailableSound)},
    {EXE_ROW(fn::sound::BSP_SupportManager_PlaySpToUnitSound), "auto_sound", "SupportManager_PlaySpToUnitSound", GAME_MEMBER(SupportManager_PlaySpToUnitSound)},
    {EXE_ROW(fn::weapons::BSP_SupportManager_PlayChangeWeaponSound), "auto_sound", "SupportManager_PlayChangeWeaponSound", GAME_MEMBER(SupportManager_PlayChangeWeaponSound)},
    {EXE_ROW(fn::hud::BSP_HudSupportManager_PlaySound), "auto_sound", "HudSupportManager_PlaySound", GAME_MEMBER(HudSupportManager_PlaySound)},
};
extern "C" const x32::Fn k3a_0061EC00 = GAME_MEMBER(RewardsScreen_ReleaseSoundHandles); extern "C" void k3_0061EC00(x32::Cpu& c) { k3a_0061EC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065F170 = GAME_MEMBER(SupportManager_PlayUnavailableSound); extern "C" void k3_0065F170(x32::Cpu& c) { k3a_0065F170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065F560 = GAME_MEMBER(HudSupportManager_PlaySound); extern "C" void k3_0065F560(x32::Cpu& c) { k3a_0065F560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
