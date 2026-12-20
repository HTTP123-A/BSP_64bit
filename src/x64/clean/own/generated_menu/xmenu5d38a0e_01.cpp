// xmenu5d38a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5d38a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5d38a0e {
namespace {
// 5D38A0
void HudPauseMultiScreen_Register(HudPauseMultiScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_pause_multi));
    self->page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0);
    string.destroy();
}

// 5D4A00
void function_5D4A00(s32 value) {
    g_E1956C = value;
}

// 5D7070
u32 MenuRecords_FindForEntryKind(MenuRecords* self) {
    LinkedList* linkedList = pointer<LinkedList>(g_E188A8 + 1520);
    if (linkedList->field_0 > s32(addressOf(self))) {
        auto* nthNode = exe::LinkedList_NthNode(linkedList, self);
        s32 value_1098 = nthNode->field_1098;
        if (value_1098 == 41) {
            value_1098 = 38;
        }
        else if (value_1098 == 42) value_1098 = 39;
        u32 value = 0u;
        s32 value2 = 0;
        String string{};
        for (;;) {
            auto* child_5C = g_E198AC->field_5C.get();
            const s32 value_28 = child_5C->field_28;
            if (value_28 == 0) break;
            const u32 value3 = (child_5C->field_2C - value_28) / 1076;
            if (value >= value3) break;
            checked::checkIndex<1076>(advance(child_5C, 36), value);
            Object_9* object = pointer<Object_9>(child_5C->field_28 + value2);
            auto* fromInt = exe::NativeString_FromInt(&string, value_1098);
            const s32 value_0 = object->field_0;
            const s32 value_02 = fromInt->field_0;
            bool yes{};
            if (value_0 == value_02) {
                s32 stricmp{};
                if (value_0 == 0) {
                    stricmp = value_02 != 0 ? -1 : 0;
                }
                else if (value_02 == 0) {
                    stricmp = value_02 + 1;
                }
                else {
                    stricmp = exe::stricmp(object->field_4, fromInt->field_4);
                }
                yes = stricmp == 0;
            }
            else {
                yes = false;
            }
            string.destroy();
            if (yes) return value;
            ++value;
            value2 += 1076;
        }
    }
    return 0u;
}

// 5DA450
void function_5DA450() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 5E6B10
void MultiMainMenuScreen_SetButtonsVisible(MultiMainMenuScreen* self, s32 arg1) {
    callVirtual(self->field_38.get(), 13, {arg1});
    callVirtual(self->field_3C.get(), 13, {arg1});
    callVirtual(self->selectionF4.get(), 13, {arg1});
    callVirtual(self->field_58.get(), 13, {arg1});
    callVirtual(self->field_5C.get(), 13, {arg1});
}

// 5E6B80
void MultiMainMenuWidgetListener_Current18(MultiMainMenuScreen* self, Object_15* object, s32 arg2) {
    if (object != self->field_C0.get() || self->field_A8 == 0) {
        if (callVirtual<s32>(object, 23) == 3) {
            const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
            callVirtual(object, 19, {x});
        }
        else if (callVirtual<s32>(object, 23) == 6) {
            callVirtual(object, 34, {u8(arg2) != 0, 0, 1.0f});
        }
        else if (callVirtual<s32>(object, 23) == 18) callVirtual(object, 33, {u8(arg2) != 0});
    }
}

// 5E6C70
void MultiMainMenu_OpenFriends() {
    callVirtual(g_F8A2FC.get(), 85);
    g_E19610 = 1;
    exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 16);
}

// 5E6E20
s32 MultiMainMenuWidgetListener_Current0C(MultiMainMenuScreen* self, Object_15* object) {
    if (object != self->field_58.get() && object != self->selectionF4.get()) {
        if (object == self->field_C0.get()) exe::GuiScroller_EndThumbDrag(&self->field_60);
    }
    else {
        exe::GuiScroller_SetAutoScroll(&self->field_60, 0, 0, 0);
    }
    if (callVirtual<s32>(object, 23) == 3) {
        const float x = object->field_D4 == 0 ? 1.0f : 0.5f;
        return callVirtual<s32>(object, 19, {x});
    }
    if (callVirtual<s32>(object, 23) == 6) return callVirtual<s32>(object, 34, {object->field_D4 != 0, 0, 1.0f});
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 18) return result;
    const s32 result2 = callVirtual<s32>(object, 33, {object->field_D4 != 0});
    return result2;
}

// 5E6F00
void MultiMainMenu_StartHosting() {
    g_E08700 = 1;
    g_E08701 = 0;
    g_E08718 = 0;
    g_E08720 = 0;
    exe::Session_SetMode(g_E188A8 + 7920, 2);
    exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 26);
    const s32 value_4D = g_F8A2FC->field_4D;
    Object_17* object = pointer<Object_17>(g_E188A8 + 8176);
    object->field_29 = 0;
    object->field_69 = u8(value_4D);
    object->field_27 = 8;
    object->field_2D = 1;
    object->field_2C = 20;
}

// 5E70B0
void MultiMainMenuScreen_Destruct(MultiMainMenuScreen* self) {
    self->base = kTable_MultiMainMenuScreen;
    self->field_8 = kTable_MultiMainMenuScreen_;
    self->field_C = kTable_MultiMainMenuScreen__;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiListbox_18);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->guiListbox_1C);
    self->field_8 = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 5E7160
// to polish: block left with break
void MultiMainMenuScreen_OnListboxActivate(MultiMainMenuScreen* self, s32 extra, u32, GuiListbox* guiListbox) {
    const s32 selectedData = exe::GuiListbox_GetSelectedData(guiListbox);
    if (guiListbox == self->guiListbox_1C.get()) {
        self->field_EC = exe::GuiListbox_GetSelectedIndex(guiListbox);
        if (selectedData == 0) {
            exe::MultiMainMenu_StartHosting();
        }
        else if (selectedData == 1) {
            g_E08701 = 0;
            g_E08700 = 0;
            g_E19610 = 2;
            exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 16);
        }
        else if (selectedData == 2) exe::MultiMainMenu_OpenFriends();
    }
    else if (guiListbox == self->guiListbox_18.get()) {
        String string{};
        do {
            s32 value{};
            if (selectedData == 0) {
                g_F8A2FC->field_4D = 1;
                exe::NativeString_Assign(&string, kText_FE_multi_ranked_title);
                exe::FrontEndFrame_SetTitle(&string, extra);
                string.destroy();
                value = 1;
            }
            else {
                if (selectedData != 1) break;
                g_F8A2FC->field_4D = 0;
                exe::NativeString_Assign(&string, kText_FE_multi_player_title);
                exe::FrontEndFrame_SetTitle(&string, extra);
                auto* characters = string.characters.get();
                if (characters) {
                    const s32 value2 = string.length + selectedData;
                    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, selectedData);
                }
                value = 0;
            }
            exe::MultiMainMenuScreen_SetButtonsVisible(advance(self, -8), value);
        } while (false);
        callVirtual(self->guiListbox_18.get(), 24 /* SetActive */, {0});
        callVirtual(self->guiListbox_18.get(), 13 /* SetVisible */, {0});
        self->guiListbox_18->field_77 = 1;
        callVirtual(self->guiListbox_1C.get(), 24 /* SetActive */, {1});
        callVirtual(self->guiListbox_1C.get(), 13 /* SetVisible */, {1});
        self->guiListbox_1C->field_77 = 0;
        const s32 selectedData2 = exe::GuiListbox_GetSelectedData(guiListbox);
        String string2{};
        exe::NativeString_Assign(&string2, table_E08980[selectedData2]);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string2);
        string2.destroy();
        exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
    }
}

// 5E73A0
// to polish: 4 places without a name
void MultiMainMenuScreen_OnListboxSelectionChanged(MultiMainMenuScreen* self, u32, GuiListbox* host) {
    auto* guiListbox_1C = self->guiListbox_1C.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    s32 length2{};
    char* characters{};
    if (host == guiListbox_1C && guiListbox_1C->field_85 != 0) {
        callVirtual(host, 24 /* SetActive */, {1});
        const s32 selectedData = exe::GuiListbox_GetSelectedData(host);
        exe::NativeString_Assign(&string, table_E08980[selectedData]);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
        characters = string.characters.get();
        if (!characters) return;
        length2 = string.length;
    }
    else {
        auto* guiListbox_18 = self->guiListbox_18.get();
        if (host != guiListbox_18 || guiListbox_18->field_85 == 0) return;
        callVirtual(host, 24 /* SetActive */, {1});
        const s32 selectedData2 = exe::GuiListbox_GetSelectedData(host);
        exe::NativeString_Assign(advance(&string, 8), table_E0896C[selectedData2]);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 8));
        characters = pointer<char>(at<s32>(&string, 12));
        if (!characters) return;
        length2 = at<s32>(&string, 8);
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
}

// ---- functions whose arguments come in registers
void enter_5D38A0(Cpu& c) { enterPrivate(c, 0, [&] { return HudPauseMultiScreen_Register(incoming<HudPauseMultiScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_5E7160(Cpu& c) { enterPrivate(c, 2, [&] { return MultiMainMenuScreen_OnListboxActivate(incoming<MultiMainMenuScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0), incomingArgument<GuiListbox*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudPauseMultiScreen_Register), "auto_menu", "HudPauseMultiScreen_Register", enter_5D38A0},
    {EXE_ROW(fn::menu::function_5D4A00), "auto_menu", "function_5D4A00", GAME_MEMBER(function_5D4A00)},
    {EXE_ROW(fn::hud::BSP_MenuRecords_FindForEntryKind), "auto_menu", "MenuRecords_FindForEntryKind", GAME_MEMBER(MenuRecords_FindForEntryKind)},
    {EXE_ROW(fn::menu::function_5DA450), "auto_menu", "function_5DA450", GAME_STDCALL(function_5DA450)},
    {EXE_ROW(fn::hud::BSP_MultiMainMenuScreen_SetButtonsVisible), "auto_menu", "MultiMainMenuScreen_SetButtonsVisible", GAME_MEMBER(MultiMainMenuScreen_SetButtonsVisible)},
    {EXE_ROW(fn::menu::MultiMainMenuWidgetListener_Current18), "auto_menu", "MultiMainMenuWidgetListener_Current18", GAME_MEMBER(MultiMainMenuWidgetListener_Current18)},
    {EXE_ROW(fn::hud::BSP_MultiMainMenu_OpenFriends), "auto_menu", "MultiMainMenu_OpenFriends", GAME_STDCALL(MultiMainMenu_OpenFriends)},
    {EXE_ROW(fn::menu::MultiMainMenuWidgetListener_Current0C), "auto_menu", "MultiMainMenuWidgetListener_Current0C", GAME_MEMBER(MultiMainMenuWidgetListener_Current0C)},
    {EXE_ROW(fn::hud::BSP_MultiMainMenu_StartHosting), "auto_menu", "MultiMainMenu_StartHosting", GAME_STDCALL(MultiMainMenu_StartHosting)},
    {EXE_ROW(fn::hud::BSP_MultiMainMenuScreen_Destruct), "auto_menu", "MultiMainMenuScreen_Destruct", GAME_MEMBER(MultiMainMenuScreen_Destruct)},
    {s32(game::exe::fn::hud::BSP_MultiMainMenuScreen_OnListboxActivate), "auto_menu", "MultiMainMenuScreen_OnListboxActivate", enter_5E7160},
    {EXE_ROW(fn::menu::MultiMainMenuScreen_OnListboxSelectionChanged), "auto_menu", "MultiMainMenuScreen_OnListboxSelectionChanged", GAME_MEMBER(MultiMainMenuScreen_OnListboxSelectionChanged)},
};
extern "C" const x32::Fn k3a_005D7070 = GAME_MEMBER(MenuRecords_FindForEntryKind); extern "C" void k3_005D7070(x32::Cpu& c) { k3a_005D7070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E6B10 = GAME_MEMBER(MultiMainMenuScreen_SetButtonsVisible); extern "C" void k3_005E6B10(x32::Cpu& c) { k3a_005E6B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E6C70 = GAME_STDCALL(MultiMainMenu_OpenFriends); extern "C" void k3_005E6C70(x32::Cpu& c) { k3a_005E6C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E6F00 = GAME_STDCALL(MultiMainMenu_StartHosting); extern "C" void k3_005E6F00(x32::Cpu& c) { k3a_005E6F00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
