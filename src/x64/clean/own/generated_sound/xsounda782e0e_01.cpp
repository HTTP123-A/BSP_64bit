// xsounda782e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda782e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsounda782e0e {
namespace {
// A782E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_A782E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    esi = arg1;
    word8 = edi;
    edi = ecx;
    ecx = memory<u32>(edi + 4);
    wordC = esi;
    enter(c, entry - 0xC, game::exe::fn::files::BSP_SoundStream_SelectRow, game::exe::fn::sound::BSP_MusicDirector_SelectRowAndStoreName + 0x11);  // SoundStream_SelectRow
    edi += 8;
    if (edi == esi) goto atA7831C;
    eax = memory<u32>(esi);
    wordC = 1;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::sound::BSP_MusicDirector_SelectRowAndStoreName + 0x24);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atA7831C;
    ecx = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 4);
    wordC = ecx;
    word10 = edx;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::memcpy, game::exe::fn::sound::BSP_MusicDirector_SelectRowAndStoreName + 0x39);  // _memcpy
atA7831C:
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

// A782E0 typed name kept for callers in this unit
void MusicDirector_SelectRowAndStoreName(MusicDirector* self, String* string) { callVia<u32>(enter_A782E0, ::game::exe::fn::sound::BSP_MusicDirector_SelectRowAndStoreName, self, {string}); }   // lane F 17.12: forwards to the plain form at A782E0 (direct), one path; typed text in tools/_retired/laneF_gen

// A78330
// to polish: block left with break
void StreamedDialogManager_SetChannelVolumeByName(StreamedDialogManager* self, Object_3* object, float x2) {
    String string{};
    s32 value{};
    u32 value2{};
    do {
        string.length = 0;
        auto* soundStream_4 = self->soundStream_4.get();
        if (!soundStream_4) {
            value2 = 0u;
        }
        else {
            if (exe::NativeString_EqualsInsensitive(exe::SoundStream_CopyName(soundStream_4, &string), object)) {
                value2 = 1u;
                value = 1;
                break;
            }
            value2 = 1u;
        }
        value = 0;
    } while (false);
    if (value2 & 1) string.destroy();
    if (u8(value) != 0) {
        const float result = callVirtualFloat(self, 0 /* ScalarDelete */);
        exe::SoundStream_SetGain(self->soundStream_4, result * x2);
        return;
    }
    if (self->field_4C != 0 && exe::NativeString_EqualsInsensitive(&self->field_10, object)) self->field_24 = x2;
}

// A783F0
void LogicalDialog_Start(LogicalDialog* self) {
    if (self->field_4C == 0) {
        auto* soundStream_4 = self->soundStream_4.get();
        String string2{};
        s32 value_20{};
        if (soundStream_4) {
            value_20 = soundStream_4->field_20;
            if (value_20 == 0 || value_20 == 3) {
                auto* copyName = exe::SoundStream_CopyName(soundStream_4, &string2);
                auto* characters = copyName->characters.get();
                if (!characters) characters = pointer<char>(game::exe::var::data::data_F8BBD0);
                exe::function_4254B0(characters, kText_Restarting_s, characters);
                string2.destroy();
                exe::SoundStream_Start(self->soundStream_4, &self->field_8);
                return;
            }
        }
        exe::function_4254B0_1(value_20, kText_StartPending_nothing_to_do);
        return;
    }
    s32 value_14 = self->field_14;
    auto* logicalDialogConfiguration = &self->field_10;
    if (value_14 == 0) value_14 = game::exe::var::data::data_F8BBD0;
    exe::function_4254B0(value_14, kText_Start_pending_s, value_14);
    self->field_4C = 0;
    auto* soundStream_42 = self->soundStream_4.get();
    if (soundStream_42) {
        letGo(soundStream_42);
        self->soundStream_4.address = 0;
    }
    auto* allocate2 = as<SoundStream>(allocate(84u));
    String string{};
    Ref<Object_9> local{};
    SoundStream* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        local.address = 0;
        auto* child_28 = self->field_28.get();
        if (child_28) {
            local.address = addressOf(child_28);
            hold(child_28);
        }
        exe::NativeString_CopyConstruct(&string, logicalDialogConfiguration);
        construct = exe::SoundStream_Construct(allocate2, string.length, string.characters, local);
    }
    auto* string3 = &self->field_18;
    self->soundStream_4.address = addressOf(construct);
    exe::SoundStream_Start(construct, string3);
    auto* string4 = &self->field_8;
    string4->assign(*string3);
    s32 recordByName{};
    if (string3->length == 0) {
        recordByName = 0;
    }
    else {
        recordByName = exe::DialogTable_FindRecordByName(self->soundStream_4->dialogTable_3C, string3);
    }
    exe::SoundStream_SetRowGain(self->soundStream_4, recordByName, self->field_24);
    exe::LogicalDialogConfiguration_ClearReferences(logicalDialogConfiguration);
}

// A78620
// to be polished: plain form, because: plain form asked for
void enter_A78620(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    wordC = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0xC);
    if (memory<u32>(eax + 4) == 0) goto atA78684;
    ecx = entry - 8;
    word10 = ecx;
    ecx = memory<u32>(eax + 4);
    enter(c, entry - 0x10, game::exe::fn::files::BSP_SoundStream_CopyName, game::exe::fn::files::BSP_StreamedDialogManager_EndDialogStream + 0x1C);  // SoundStream_CopyName
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atA78648;
    eax = game::exe::var::data::data_F8BBD0;
atA78648:
    word10 = eax;
    word14 = game::exe::var::text::cMusicManager_EndDialogStream_s;  // "cMusicManager::EndDialogStream %s"
    enter(c, entry - 0x14, game::exe::fn::planes::complain, game::exe::fn::files::BSP_StreamedDialogManager_EndDialogStream + 0x33);
    ecx = word4;
    if (ecx == 0) goto atA78675;
    eax = word8;
    word10 = 1;
    eax += 1;
    word14 = eax;
    word18 = ecx;
    enter(c, entry - 0x18, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_StreamedDialogManager_EndDialogStream + 0x4E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_StreamedDialogManager_EndDialogStream + 0x55);  // SizedStoragePool_ReturnBlock
atA78675:
    edx = memory<u32>(esi + 0xC);
    ecx = memory<u32>(edx + 4);
    esi = wordC;
    { leaveTo(c, entry, game::exe::fn::files::BSP_SoundStream_RequestStop); return; }  // SoundStream_RequestStop
atA78684:
    esi = wordC;
    c.esp = entry + 4; return;
}

// A786F0
void StreamedDialogManager_RequestMusic(StreamedDialogManager* self, Object_3* object, Object_10* object2, float x3) {
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F8BBD0;
    exe::function_4254B0_3(value_4, kText_New_music_requested_s_at_d, value_4, self->field_50);
    s32 global_CE2220{};
    String* string{};
    if (x3 > 0.0f) {
        self->field_2C = x3;
        exe::LogicalDialogRecord_Assign(&self->field_30, object);
        auto* child_48 = self->field_48.get();
        global_CE2220 = g_CE2220;
        if (child_48 != object2) {
            self->field_48.address = addressOf(object2);
            hold(object2);
            if (child_48 && call<s32>(u32(global_CE2220), 0, {&child_48->field_4}) == 0) callVirtual(child_48, 0);
        }
        self->field_4D = 1;
        self->field_4C = 0;
        string = &self->field_10;
    }
    else {
        self->field_2C = 0.0f;
        exe::LogicalDialogRecord_Assign(&self->field_10, object);
        auto* child_28 = self->field_28.get();
        global_CE2220 = g_CE2220;
        if (child_28 != object2) {
            self->field_28.address = addressOf(object2);
            hold(object2);
            if (child_28 && call<s32>(u32(global_CE2220), 0, {&child_28->field_4}) == 0) callVirtual(child_28, 0);
        }
        self->field_4D = 0;
        self->field_4C = 1;
        string = as<String>(&self->field_30);
    }
    exe::LogicalDialogConfiguration_ClearReferences(string);
    if (object2 && call<s32>(u32(global_CE2220), 0, {&object2->field_4}) == 0) callVirtual(object2, 0);
}

// A788A0
// to polish: 6 places without a name, block left with break
void MusicDirector_SetLevel(MusicDirector* self, s32 arg1) {
    String string{};
    string.length = 0;
    if (self->field_208 == arg1) return;
    if (u32(arg1) > 8 || u32(self->field_210) > 1) {                      // memreview: 2 sides x 9 levels; the number comes from Music_Control_SetLevel as it is
        x32::glog("music: there is no level %d (side %d)", arg1, self->field_210);
        return;
    }
    const s32 value_210 = self->field_210;
    self->field_208 = arg1;
    SoundStream* soundStream = pointer<SoundStream>(at<s32>(pointer<u8>(self->field_8.length), 4));
    const s32 value = (arg1 + value_210 * 8 + value_210) * 3;
    auto* object = as<Object_3>(advance(self, value * 8 + 16));
    if (at<s32>(self, value * 8 + 16) == 0) {
        exe::function_4254B0_3(value, kText_MUSIC_NOT_FOUND_d_d, value_210, arg1);
        return;
    }
    u32 value2{};
    s32 value3{};
    do {
        if (!soundStream) {
            value2 = 0u;
        }
        else {
            if (exe::NativeString_EqualsInsensitive(exe::SoundStream_CopyName(soundStream, &string), object)) {
                value2 = 1u;
                value3 = 1;
                break;
            }
            value2 = 1u;
        }
        value3 = 0;
    } while (false);
    if (value2 & 1) string.destroy();
    if (u8(value3) != 0) {
        exe::MusicDirector_SelectRowAndStoreName(self->field_8.length, &object->field_8);
        return;
    }
    const s32 value4 = self->field_210 * 9 + self->field_208;
    Object_11 local{};
    local.field_4 = 0.0f;
    local.field_0.address = 0;
    Object_10* object2 = pointer<Object_10>(at<s32>(self, value4 * 4 + 448));
    if (object2) {
        local.field_0.address = addressOf(object2);
        hold(object2);
    }
    exe::StreamedDialogManager_RequestMusic(self->field_8.length, object, local.field_0, local.field_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_MusicDirector_SelectRowAndStoreName), "auto_sound", "MusicDirector_SelectRowAndStoreName", enter_A782E0},
    {EXE_ROW(fn::files::BSP_StreamedDialogManager_SetChannelVolumeByName), "auto_sound", "StreamedDialogManager_SetChannelVolumeByName", GAME_MEMBER(StreamedDialogManager_SetChannelVolumeByName)},
    {EXE_ROW(fn::sound::LogicalDialog_Start), "auto_sound", "LogicalDialog_Start", GAME_MEMBER(LogicalDialog_Start)},
    {s32(game::exe::fn::files::BSP_StreamedDialogManager_EndDialogStream), "auto_sound", "StreamedDialogManager_EndDialogStream", enter_A78620},
    {EXE_ROW(fn::files::BSP_StreamedDialogManager_RequestMusic), "auto_sound", "StreamedDialogManager_RequestMusic", GAME_MEMBER(StreamedDialogManager_RequestMusic)},
    {EXE_ROW(fn::sound::BSP_MusicDirector_SetLevel), "auto_sound", "MusicDirector_SetLevel", GAME_MEMBER(MusicDirector_SetLevel)},
};
extern "C" const x32::Fn k3a_00A782E0 = enter_A782E0; extern "C" void k3_00A782E0(x32::Cpu& c) { k3a_00A782E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A78330 = GAME_MEMBER(StreamedDialogManager_SetChannelVolumeByName); extern "C" void k3_00A78330(x32::Cpu& c) { k3a_00A78330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A786F0 = GAME_MEMBER(StreamedDialogManager_RequestMusic); extern "C" void k3_00A786F0(x32::Cpu& c) { k3a_00A786F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A788A0 = GAME_MEMBER(MusicDirector_SetLevel); extern "C" void k3_00A788A0(x32::Cpu& c) { k3a_00A788A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A78620 = &::game::xsounda782e0e::enter_A78620; extern "C" void k3_00A78620(x32::Cpu& c) { k3a_00A78620(c); }   // K3 direct target (batch 6: adapter of this module)
