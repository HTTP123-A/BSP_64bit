// xsound4ed690e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound4ed690e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound4ed690e {
namespace {
// 4ED690
void SceneRecord_ReadMusicAndAmbience(SceneRecord* self, s32 extra) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_Ambient);
    if (find && find->field_4 == 6) {
        exe::SceneEnvironmentSound_Read(find, kText_Ocean, self, 0, extra);
        exe::SceneEnvironmentSound_Read(find, kText_Air, self, 1, extra);
        exe::SceneEnvironmentSound_Read(find, kText_Underwater, self, 2, extra);
    }
    auto* find2 = exe::ScenePropertyBag_Find(self, kText_Music);
    if (find2 && find2->field_4 == 6) {
        auto* find3 = exe::ScenePropertyBag_Find(find2->scenePropertyBag_C, kText_Party0);
        if (find3 && find3->field_4 == 6) {
            auto* scenePropertyBag_C = find3->scenePropertyBag_C.get();
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Default), 0, 0, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Tension), 0, 1, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Action), 0, 2, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Victory), 0, 3, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Defeat), 0, 4, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Calm), 0, 5, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Custom1), 0, 6, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Custom2), 0, 7, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Custom3), 0, 8, extra);
        }
        auto* find4 = exe::ScenePropertyBag_Find(find2->scenePropertyBag_C, kText_Party1);
        if (find4 && find4->field_4 == 6) {
            auto* scenePropertyBag_C2 = find4->scenePropertyBag_C.get();
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Default), 1, 0, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Tension), 1, 1, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Action), 1, 2, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Victory), 1, 3, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Defeat), 1, 4, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Calm), 1, 5, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Custom1), 1, 6, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Custom2), 1, 7, extra);
            exe::SceneMusicTrack_Read(exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Custom3), 1, 8, extra);
        }
    }
}

// 5884A0
// to polish: 3 places without a name
void MainMenu_StartTitleMusic() {
    if (exe::FrontEnd_IsIntroMovieActive() || g_E198AC->soundStream_50) return;
    auto* allocate2 = as<SoundStream>(allocate(84u));
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    String string2{};
    SoundStream* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        at<s32>(&string, 8) = 0;
        at<s32>(&string, 8) = 0;
        string2.length = addressOf(&string);
        exe::NativeString_CopyConstruct(&string, &g_E198AC->field_40);
        construct = exe::SoundStream_Construct(allocate2, string.length, string.characters, at<s32>(&string, 8));
    }
    g_E198AC->soundStream_50.address = addressOf(construct);
    exe::NativeString_Assign(&string2, game::exe::var::data::data_E19504);
    exe::SoundStream_Start(g_E198AC->soundStream_50, &string2);
    string2.destroy();
    exe::SoundStream_SetGain(g_E198AC->soundStream_50, g_F889A8);
    exe::SoundStream_RequestFadeIn(g_E198AC->soundStream_50);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SceneRecord_ReadMusicAndAmbience), "auto_sound", "SceneRecord_ReadMusicAndAmbience", GAME_REGISTERS(SceneRecord_ReadMusicAndAmbience)},
    {EXE_ROW(fn::mainMenu::startTitleMusic), "auto_sound", "MainMenu_StartTitleMusic", GAME_STDCALL(MainMenu_StartTitleMusic)},
};
extern "C" const x32::Fn k3a_004ED690 = GAME_REGISTERS(SceneRecord_ReadMusicAndAmbience); extern "C" void k3_004ED690(x32::Cpu& c) { k3a_004ED690(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
