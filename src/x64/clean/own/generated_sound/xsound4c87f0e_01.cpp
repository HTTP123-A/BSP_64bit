// xsound4c87f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound4c87f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound4c87f0e {
namespace {
// 4C87F0
void StreamedDialogRecord_Destroy(StreamedDialogRecord* self) {
    auto* child_10 = self->field_10.get();
    if (child_10) {
        letGo(child_10);
        self->field_10.address = 0;
    }
    self->field_8.destroy();
    as<String>(self)->destroy();
}

// 4CD610
void Game_PrepareSoundTransition(Game* self, s32 arg1) {
    self->field_7184 = 1;
    auto* frontEndScreen = g_E18D48.get();
    frontEndScreen->field_4 = 1;
    frontEndScreen->field_5 = 1;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    callVirtual(frontEndScreen, 6 /* BaseEnter */);
    if (u8(arg1) != 0) exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 16, 5);
    exe::Game_SetCinematicMode(self, 1, 0, 1);
    const s32 global_CE2230 = g_CE2230;
    s32 value = 5;
    Object_5 local{};
    u32 local2[16]{};
    for (;;) {
        exe::Interface_GetSoundListener(g_E198C4, local2, &local);
        callVirtual(g_F8BBD8.get(), 1, {local2, local.field_0, local.field_4, local.field_8});
        call(u32(global_CE2230), 0, {10});
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 4ED2D0
// to polish: 10 places without a name
void SceneMusicTrack_Read(SceneMusicTrack* self, s32 extra, s32 arg1, s32 arg2) {
    const s32 value = extra + arg1 + extra * 8;
    RefCountedPointerSlot refCountedPointerSlot{};
    refCountedPointerSlot.field_4 = extra;
    String* string3 = pointer<String>(arg2 + (value * 3 + 435) * 8);
    exe::NativeString_Resize(string3, 0, 0);
    auto* characters = string3->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string3->length));
    const s32 value2 = arg2 + value * 24;
    String* string4 = pointer<String>(value2 + 3488);
    exe::NativeString_Resize(string4, 0, 0);
    auto* characters2 = string4->characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::strings::empty), u32(string4->length));
    if (self && self->field_4 == 6) {
        auto* find = exe::ScenePropertyBag_Find(self->scenePropertyBag_C, kText_FileName);
        struct { String part; u8 rest[16]; } string2_{};
        String& string2 = string2_.part;
        if (find && find->type == 2) {
            auto* stringValue = exe::SceneProperty_GetStringValue(find);
            auto* object = advance(stringValue, 1);
            Object_11* object2{};
            for (;;) {
                object2 = advance(stringValue, 1);
                if (stringValue->field_0 == 0) break;
                stringValue = object2;
            }
            if (object2 != object) {
                String string{};
                exe::NativeString_Assign(&string, exe::SceneProperty_GetStringValue(find));
                exe::NativeString_AssignHeader(string3, exe::NativeString_Concat(exe::NativeString_Assign(advance(&string2, 16), kText_sound_music), advance(&string2, 8), &string));
                exe::NativeString_DestroyStorage(advance(&string2, 8));
                exe::NativeString_DestroyStorage(advance(&string2, 16));
                exe::NativeString_DestroyStorage(&string);
            }
        }
        auto* find2 = exe::ScenePropertyBag_Find(self->scenePropertyBag_C, kText_Channel);
        if (find2 && find2->type == 2) {
            auto* stringValue2 = exe::SceneProperty_GetStringValue(find2);
            auto* object3 = advance(stringValue2, 1);
            Object_11* object4{};
            for (;;) {
                object4 = advance(stringValue2, 1);
                if (stringValue2->field_0 == 0) break;
                stringValue2 = object4;
            }
            if (object4 != object3) exe::NativeString_AssignCString(string4, exe::SceneProperty_GetStringValue(find2));
        }
        auto* find3 = exe::ScenePropertyBag_Find(self->scenePropertyBag_C, kText_SoundEffect);
        if (find3 && find3->type == 2) {
            auto* stringValue3 = exe::SceneProperty_GetStringValue(find3);
            auto* object5 = advance(stringValue3, 1);
            Object_11* object6{};
            for (;;) {
                object6 = advance(stringValue3, 1);
                if (stringValue3->field_0 == 0) break;
                stringValue3 = object6;
            }
            if (object6 != object5) {
                exe::NativeString_Assign(&string2, exe::SceneProperty_GetStringValue(find3));
                exe::SoundSampleReference_Assign(value2 + 3496, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &refCountedPointerSlot, &string2));
                exe::RefCountedPointerSlot_Destroy(&refCountedPointerSlot);
                exe::NativeString_DestroyStorage(&string2);
            }
        }
    }
    exe::StreamedDialogManager_SetSlotRecord(g_F8BBCC, string3, refCountedPointerSlot.field_4, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogRecord_Destroy), "auto_sound", "StreamedDialogRecord_Destroy", GAME_MEMBER(StreamedDialogRecord_Destroy)},
    {EXE_ROW(fn::mission::changeSounds), "auto_sound", "Game_PrepareSoundTransition", GAME_MEMBER(Game_PrepareSoundTransition)},
    {EXE_ROW(fn::sound::BSP_SceneMusicTrack_Read), "auto_sound", "SceneMusicTrack_Read", GAME_REGISTERS(SceneMusicTrack_Read)},
};
extern "C" const x32::Fn k3a_004C87F0 = GAME_MEMBER(StreamedDialogRecord_Destroy); extern "C" void k3_004C87F0(x32::Cpu& c) { k3a_004C87F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004ED2D0 = GAME_REGISTERS(SceneMusicTrack_Read); extern "C" void k3_004ED2D0(x32::Cpu& c) { k3a_004ED2D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
