// xmenu58c010z_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu58c010z_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu58c010z {
namespace {
// 58C010
// to polish: 106 places without a name, long
void MainMenu_BuildMissionDetailPage(MainMenu* self) {
    exe::FrontEndFrame_Select(10, 0, 0, advance(exe::MainMenu_GetSelectedMission(), 8));
    callVirtual(pointer<void>(part<s32>(self->items_134, 504)), 34, {0, 0, 1.0f});
    auto* object_6 = g_E198AC.get();
    g_E194D8 = object_6->missionTreeScreen_5C->kind;
    const s32 selectedMission = exe::MissionTreeScreen_GetSelectedMission(object_6->missionTreeScreen_5C);
    g_E194DC = exe::MissionTreeScreen_MissionIndexOf(g_E198AC->missionTreeScreen_5C, selectedMission);
    const s32 value = g_E194D8 - 1;
    bool leave = false;
    GuiWidget* guiWidget{};
    s32 value2{};
    switch (value) {
    case 0: {
        self->guiWidget_110.address = part<s32>(self->items_134, 480);
        self->field_565 = 0;
        self->field_564 = 0;
        value2 = 0;
        leave = true;
        break;
    }
    case 1: {
        guiWidget = pointer<GuiWidget>(part<s32>(self->items_134, 476));
        self->field_565 = 0;
        value2 = 1;
        break;
    }
    case 2: {
        self->guiWidget_110.address = part<s32>(self->items_134, 488);
        self->field_565 = 1;
        self->field_564 = 0;
        value2 = 3;
        leave = true;
        break;
    }
    case 3: {
        guiWidget = pointer<GuiWidget>(part<s32>(self->items_134, 484));
        self->field_565 = 1;
        value2 = 4;
        break;
    }
    default: {
        return;
    }
    }
    if (!leave) {
        self->field_564 = 1;
        self->guiWidget_110.address = addressOf(guiWidget);
    }
    struct { String part; u8 rest[84]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(advance(&string, 20), kText_Icon);
    auto* assign = exe::NativeString_Assign(advance(&string, 68), kText_mission_mappoint);
    auto* concat = exe::NativeString_Concat(exe::NativeString_ConcatInt(assign, advance(&string, 52), g_E194DC + 1), advance(&string, 8), advance(&string, 20));
    part<s32>(self->items_134, 508) = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_110, concat, 0));
    advance(&string, 8)->destroy();
    advance(&string, 52)->destroy();
    advance(&string, 68)->destroy();
    advance(&string, 20)->destroy();
    const s32 value3 = value2 * 16;
    s32 value4 = at<s32>(self, value3 + 312);
    auto* msvc = as<MSVC>(&self->items_134[value3]);
    at<s32>(&string, 76) = 1;
    at<s32>(&string, 28) = addressOf(msvc);
    if (value4 != 0) {
        const s32 value5 = (msvc->field_8 - value4) / 12;
        value4 = value5;
    }
    at<u8>(&string, 19) = value4 == 0;
    auto* result = exe::function_580650();
    auto* missionRecord_28 = result->missionRecord_28.get();
    void* p = &result->field_24;
    at<s32>(&string, 44) = addressOf(p);
    at<s32>(&string, 24) = addressOf(missionRecord_28);
    String string2{};
    String string3{};
    String string4{};
    Vec3 place{};
    u32 local[3]{};
    for (;;) {
        auto* missionTreeScreen_5C = g_E198AC->missionTreeScreen_5C.get();
        const s32 groups = missionTreeScreen_5C->groups;
        const s32 global_E194D8 = g_E194D8;
        Object_11* object = pointer<Object_11>(global_E194D8 * 52 + missionTreeScreen_5C->groups);
        auto* missionRecord_2C = object->missionRecord_2C.get();
        MissionRecord* missionRecord = pointer<MissionRecord>(at<s32>(&string, 24));
        if (missionRecord == missionRecord_2C) break;
        at<u8>(&string, 60) = exe::MissionRecord_IsCompleted(at<s32>(&string, 24));
        advance(&string, 52)->construct(pointer<char>(kText_Icon));
        const s32 value6 = at<s32>(&string, 56);
        advance(&string, 68)->construct(pointer<char>(kText_mission_mapflag));
        const s32 value7 = at<s32>(&string, 72);
        auto* concat2 = exe::NativeString_Concat(exe::NativeString_ConcatInt(advance(&string, 68), &string2, at<s32>(&string, 76)), &string4, advance(&string, 52));
        auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_110, concat2, 1);
        string4.destroy();
        string2.destroy();
        if (value7 != 0) {
            const s32 value8 = at<s32>(&string, 68) + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value7, value8, 1);
        }
        if (value6 != 0) {
            const s32 value9 = at<s32>(&string, 52) + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value6, value9, 1);
        }
        callVirtual(childByName, 13 /* SetVisible */, {at<s32>(&string, 60)});
        const double value10 = g_E194DC + 1 != at<s32>(&string, 76) ? 0.4000000059604645 : 1.0;
        at<float>(&string, 36) = float(value10);
        callVirtual(childByName, 19 /* SetAlpha */, {at<s32>(&string, 36)});
        string.construct(pointer<char>(kText_Icon));
        advance(&string, 8)->construct(pointer<char>(kText_mission_mappoint));
        const s32 value11 = at<s32>(&string, 12);
        const s32 value12 = at<s32>(&string, 76);
        auto* concat3 = exe::NativeString_Concat(exe::NativeString_ConcatInt(advance(&string, 8), advance(&string, 80), value12), &string3, &string);
        auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_110, concat3, 1);
        string3.destroy();
        advance(&string, 80)->destroy();
        if (value11 != 0) {
            const s32 value13 = at<s32>(&string, 8) + 1;
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value11, value13, 1);
        }
        string.destroy();
        callVirtual(childByName2, 13 /* SetVisible */, {1});
        MissionRecord* missionRecord2 = pointer<MissionRecord>(at<s32>(&string, 24));
        s32 value14{};
        s32 value15{};
        if (value12 == g_E194DC + 1) {
            value14 = at<s32>(pointer<u8>(childByName2->table), 136);
            value15 = (missionRecord2->field_360 != 0) * 2 + 1;
        }
        else {
            value14 = at<s32>(pointer<u8>(childByName2->table), 136);
            value15 = missionRecord2->field_360 != 0 ? 2 : 0;
        }
        call(u32(value14), childByName2, {value15, 0, 1.0f});
        if (at<u8>(&string, 19) != 0) {
            auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(childByName2, local);
            place.x = float(double(resolvedPosition->x) - self->field_124);
            place.y = float(double(resolvedPosition->y) - self->field_128);
            place.z = float(double(resolvedPosition->z) - self->field_12C);
            exe::MSVC_Vector12_PushBack(at<s32>(&string, 28), &place);
        }
        at<s32>(&string, 76) = value12 + 1;
        p = pointer<void>(at<s32>(&string, 44));
        at<s32>(&string, 24) = addressOf(&missionRecord2->field_434);
    }
    callVirtual(pointer<void>(part<s32>(self->items_134, 444)), 13, {1});
    callVirtual(pointer<void>(part<s32>(self->items_134, 500)), 13, {1});
    const u32 result2 = callVirtual<u32>(pointer<void>(part<s32>(self->items_134, 504)), 13, {1});
    s32 value16{};
    if (self->field_564 == 0 && self->field_565 == 0) {
        value16 = (result2 & 0xFFFFFF00u) | 1;
    }
    else {
        value16 = result2 & 0xFFFFFF00u;
    }
    const u32 result3 = callVirtual<u32>(pointer<void>(part<s32>(self->items_134, 480)), 13, {value16});
    s32 value17{};
    if (self->field_564 != 0 && self->field_565 == 0) {
        value17 = (result3 & 0xFFFFFF00u) | 1;
    }
    else {
        value17 = result3 & 0xFFFFFF00u;
    }
    const u32 result4 = callVirtual<u32>(pointer<void>(part<s32>(self->items_134, 476)), 13, {value17});
    s32 value18{};
    if (self->field_564 == 0 && self->field_565 != 0) {
        value18 = (result4 & 0xFFFFFF00u) | 1;
    }
    else {
        value18 = result4 & 0xFFFFFF00u;
    }
    const u32 result5 = callVirtual<u32>(pointer<void>(part<s32>(self->items_134, 488)), 13, {value18});
    s32 value19{};
    if (self->field_564 != 0 && self->field_565 != 0) {
        value19 = (result5 & 0xFFFFFF00u) | 1;
    }
    else {
        value19 = result5 & 0xFFFFFF00u;
    }
    callVirtual(pointer<void>(part<s32>(self->items_134, 484)), 13, {value19});
    callVirtual(pointer<void>(part<s32>(self->items_134, 492)), 13, {0});
    callVirtual(pointer<void>(part<s32>(self->items_134, 496)), 13, {0});
    Object_13* object2 = pointer<Object_13>(part<s32>(self->items_134, 440));
    if (object2) callVirtual(object2, 13, {0});
    callVirtual(pointer<void>(part<s32>(self->items_134, 272)), 13, {0});
    callVirtual(pointer<void>(part<s32>(self->items_134, 276)), 13, {0});
    exe::MainMenu_ClearObjectiveRows(self);
    callVirtual(pointer<void>(part<s32>(self->items_134, 528)), 13, {1});
    auto* selectedMission2 = exe::MainMenu_GetSelectedMission();
    if (selectedMission2->field_30 == 0) {
        exe::GuiText_SetLocalisedCString(self->guiText_3B8, p, s32(game::exe::var::strings::empty), 1);
    }
    else {
        auto* selectedMission3 = exe::MainMenu_GetSelectedMission();
        exe::GuiText_SetLocalisedSource(self->guiText_3B8, p, &selectedMission3->field_30, 1);
    }
    auto* guiScroller = &self->field_354;
    exe::GuiScroller_AttachContent(guiScroller, 0);
    at<double>(&string, 80) = exe::TextContext_GetNormalizedTextHeight(self->guiText_3B8);
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_3B0);
    at<float>(&string, 28) = float(at<double>(&string, 80) - size->field_4 + 0.011111111111111112);
    exe::GuiScroller_SetScrollRange(guiScroller, at<s32>(&string, 28));
    auto* selectedMission4 = exe::MainMenu_GetSelectedMission();
    exe::GuiMovie_SetSource(part<s32>(self->items_134, 520), &selectedMission4->field_40, 1);
    exe::GuiMovie_Start(part<s32>(self->items_134, 520));
    if (self->field_570 == 0) {
        exe::NativeString_Assign(advance(&string, 20), exe::GameSettings_GetVoiceLanguageName(game::exe::var::settingsObject, p));
        string.construct(pointer<char>(kText_streamed_dialogs));
        advance(&string, 8)->construct(pointer<char>(kText_sound_messages));
        const s32 value20 = at<s32>(&string, 12);
        auto* concat4 = exe::NativeString_Concat(exe::NativeString_Concat(advance(&string, 8), &string2, advance(&string, 20)), &string3, &string);
        auto* concat5 = exe::NativeString_Concat(concat4, advance(&string, 80), &exe::MainMenu_GetSelectedMission()->field_48);
        exe::FileStore_RequestFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), concat5, kFunction_MainMenu_RemoveFileStoreFile);
        advance(&string, 80)->destroy();
        string3.destroy();
        string2.destroy();
        if (value20 != 0) {
            const s32 value21 = at<s32>(&string, 8) + 1;
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, value20, value21, 1);
        }
        string.destroy();
        advance(&string, 20)->destroy();
    }
    g_E08874 = 9;
    advance(&string, 36)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 44)->construct(pointer<char>(kText_globals_back));
    advance(&string, 60)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 28)->construct(pointer<char>(game::exe::var::strings::empty));
    string.construct(pointer<char>(kText_globals_continue));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string, 0, 0, advance(&string, 28), 1, 0, advance(&string, 60), 1, -93, advance(&string, 44), 2, 0, advance(&string, 36), 1);
    string.destroy();
    advance(&string, 28)->destroy();
    advance(&string, 60)->destroy();
    advance(&string, 44)->destroy();
    advance(&string, 36)->destroy();
    callVirtual(self->field_3DC.get(), 13, {0});
    callVirtual(pointer<void>(part<s32>(self->items_134, 132)), 13, {0});
    callVirtual(self->field_41C.get(), 13, {0});
    callVirtual(pointer<void>(part<s32>(self->items_134, 132)), 13, {0});
    exe::GuiListbox_ClearRows(part<s32>(self->items_134, 132));
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
    string.destroy();
    pointer<u8>(part<s32>(self->items_134, 132))[329] = 1;
    pointer<u8>(part<s32>(self->items_134, 132))[330] = 1;
    GuiListbox* guiListbox = pointer<GuiListbox>(part<s32>(self->items_134, 132));
    Vec3 place2{};
    place2.x = float(self->field_558 + 0.0);
    place2.y = float(self->field_55C + 0.0);
    place2.z = float(0.0 + self->field_560);
    exe::GuiWidget_SetResolvedPosition(guiListbox, &place2);
    exe::GuiWidget_SetListenerFields(part<s32>(self->items_134, 132), &self->field_40, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mainMenu::buildMissionDetailPage), "auto_menu", "MainMenu_BuildMissionDetailPage", GAME_MEMBER(MainMenu_BuildMissionDetailPage)},
};
extern "C" const x32::Fn k3a_0058C010 = GAME_MEMBER(MainMenu_BuildMissionDetailPage); extern "C" void k3_0058C010(x32::Cpu& c) { k3a_0058C010(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
