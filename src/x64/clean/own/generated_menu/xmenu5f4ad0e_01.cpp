// xmenu5f4ad0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5f4ad0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5f4ad0e {
namespace {
// 5F4AD0
void function_5F4AD0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_5EFF10(arg1, arg2, arg3);
}

// 5F5070
// to polish: 3 places without a name
void OptionsScreen_RefreshGamePageRows(OptionsScreen* self) {
    const s32 value = s32(self->field_100 * 1e+01f + 0.5f);
    exe::ControlBindingScreen_SetSliderRow(exe::STL_inst(self->list, 0), value);
    const s32 value2 = s32(self->field_108 * 1e+01f + 0.5f);
    exe::ControlBindingScreen_SetSliderRow(exe::STL_inst(self->list, 1), value2);
    const s32 value3 = s32(self->field_104 * 1e+01f + 0.5f);
    exe::ControlBindingScreen_SetSliderRow(exe::STL_inst(self->list, 2), value3);
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, table_E089F4[self->field_165]);
    exe::OptionsScreen_SetRowValueText(self, 3, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(advance(&string, 8), table_E08A38[self->field_168]);
    exe::OptionsScreen_SetRowValueText(self, 4, advance(&string, 8), 0, 0);
    advance(&string, 8)->destroy();
}

// 5F54F0
// to polish: 7 places without a name, block left with break
void OptionsScreen_BuildMainList(OptionsScreen* self, s32 extra) {
    self->field_252 = 0;
    String string{};
    part<u8>(string.length, 0) = g_E188A8->hudOff;
    exe::MainMenuCommandOwner_SetHelpVariant(g_E1930C, string.length);
    if (self->field_78 != 0) {
        self->field_78 = 0;
        exe::FrontEndManager_PushInterfaceRequest(g_E198B8, 14, 0);
        return;
    }
    exe::OptionsSettings_CopyAssign(&self->field_D8, game::exe::var::settingsObject);
    g_E19650 = 0;
    auto* controlLayout_44 = g_E198B8->controlLayout_44.get();
    exe::ControlLayout_GetButtonFlags(controlLayout_44, advance(&self->field_118, 1), advance(&self->field_118, 2), advance(&self->field_118, 3), &self->field_118);
    exe::GuiListbox_SetListener(self->listB, 0);
    exe::GuiListbox_ClearRows(self->listB);
    String string2{};
    if (g_E188A8->hudOff == 0) {
        exe::NativeString_Assign(&string2, kText_FE_opt_title_main);
        exe::FrontEndFrame_SetTitle(&string2, extra);
    }
    else {
        exe::NativeString_Assign(&string2, kText_FE_opt_title_main);
        exe::FrontEndFrame_Select(0, 0, 0, &string2);
    }
    string2.destroy();
    u32 value = 0u;
    String string3{};
    String string4{};
    s32 value2{};
    GuiText* cloneSubtree{};
    s32 value3{};
    char* singleton{};
    Object_12* object_12{};
    char* characters{};
    s32 value4{};
    Object_13* object_13{};
    do {
        do {
            if (value != 6u || g_E188A8->hudOff == 0) {
                cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_8C, 0);
                string.construct(pointer<char>(kText_Text));
                string2.construct(pointer<char>(kText_Elem));
                characters = string2.characters.get();
                callVirtual(cloneSubtree, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&string2, &string4, u16(value)), &string3, &string)});
                string3.destroy();
                string4.destroy();
                if (characters) {
                    value2 = string2.length + 1;
                    singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
                }
                string.destroy();
                cloneSubtree->field_D8 = value;
                exe::GuiListbox_InsertRow(self->listB, cloneSubtree, 0, 0);
                callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
                exe::GuiText_SetLocalisedCString(cloneSubtree, value, table_E08A48[s32(value)], 1);
                if (value == 5u) {
                    object_12 = g_E198AC.get();
                    if (object_12 && object_12->field_74 != 0) callVirtual(cloneSubtree, 31 /* SetFlag77 */, {1});
                }
                else {
                    if (value == 6u) {
                        object_13 = g_F8A304.get();
                        if (object_13) {
                            value4 = at<s32>(pointer<u8>(cloneSubtree->table), 124);
                            value3 = (addressOf(object_13) & 0xFFFFFF00u) | (object_13->field_8 == 0);
                            call(u32(value4), cloneSubtree, {value3});
                            break;
                        }
                        value3 = 1;
                    }
                    else {
                        if (value != 4u) break;
                        value3 = self->field_188 == 0;
                    }
                    value4 = at<s32>(pointer<u8>(cloneSubtree->table), 124);
                    call(u32(value4), cloneSubtree, {value3});
                }
            }
        } while (false);
        ++value;
    } while (value < 7u);
    exe::GuiListbox_ResetHighlight(self->listB, 1, 1);
    exe::OptionsScreen_RefreshHelpLine();
    exe::GuiListbox_SetListener(self->listB, &self->listListener);
    exe::GuiListbox_SelectIndex(self->listB, self->field_A8);
    callVirtual(self->listB.get(), 32 /* RefreshSelection */, {1});
    callVirtual(self->speechTest.get(), 13, {0});
    callVirtual(self->effectsTest.get(), 13, {0});
    callVirtual(self->list.get(), 13, {0});
    callVirtual(self->field_254.get(), 13, {0});
    callVirtual(self->field_258.get(), 13, {0});
    auto* listB = self->listB.get();
    exe::GuiListbox_ClearOtherTwo(listB, listB, self->list);
}

// 5F58F0 OptionsScreen_BuildGamePage: by hand in menu/options/perf_overlay_option.cpp (17/12, the row of the performance overlay)

// 5F5AF0
s32 function_5F5AF0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_5F4B20(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 5F5B30
void function_5F5B30(OptionRow* optionRow, OptionRow* optionRow2) {
    for (; optionRow != optionRow2; optionRow = advance(optionRow, 16)) exe::OptionRow_Destruct(optionRow);
}

// 5F5BD0
s32 OptionsScreen_Enter(OptionsScreen* self) {
    String string2{};
    if (self->field_25C == 0) {
        exe::NativeString_Assign(&string2, kText_FE_opt_title_main);
        exe::FrontEndFrame_Select(6, 0, 0, &string2);
        string2.destroy();
    }
    exe::OptionsSettings_CopyAssign(&self->field_D8, game::exe::var::settingsObject);
    if (g_E188A8->hudOff == 0) {
        exe::NativeString_Assign(&string2, kText_Main_Listbox);
        self->listB.address = addressOf(exe::GuiWidget_FindChildByName(self->children, &string2, 1));
        string2.destroy();
        exe::NativeString_Assign(&string2, kText_Ingame_Main_Listbox);
    }
    else {
        exe::NativeString_Assign(&string2, kText_Ingame_Main_Listbox);
        self->listB.address = addressOf(exe::GuiWidget_FindChildByName(self->children, &string2, 1));
        string2.destroy();
        exe::NativeString_Assign(&string2, kText_Main_Listbox);
    }
    callVirtual(exe::GuiWidget_FindChildByName(self->children, &string2, 1), 13 /* SetVisible */, {0});
    string2.destroy();
    String string{};
    string.construct(pointer<char>(kText_MainListbox_Text));
    self->guiWidget_8C.address = addressOf(exe::GuiWidget_FindChildByName(self->listB, &string, 1));
    string.destroy();
    callVirtual(self->listB.get(), 13 /* SetVisible */, {1});
    callVirtual(self->listB.get(), 24 /* SetActive */, {1});
    const s32 global_E19650 = g_E19650;
    if (global_E19650 == 1) {
        exe::OptionsScreen_BuildGamePage(self, 0);
    }
    else if (global_E19650 == 4) {
        exe::OptionsScreen_BuildControlPage(self, 0);
    }
    else {
        exe::OptionsScreen_BuildMainList(self, 0, -1);
    }
    self->field_260 = 0.1f;
    self->field_251 = 0;
    return callVirtual<s32>(g_F8BBF4.get(), 3);
}

// 5F5E60
void OptionsScreen_ReturnToList(OptionsScreen* self, s32 extra, s32 extra2) {
    if (self->field_250 == 0) {
        exe::Settings_ApplyAll(game::exe::var::settingsObject, extra);
        exe::OptionsScreen_BuildMainList(self, extra, extra2);
        return;
    }
    String string3{};
    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
    String string2{};
    exe::NativeString_Assign(&string2, kText_FE_opt_discardchanges);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 0, &string2, 1, kFunction_PromptResult_ApplyOptions, 0, &string3, 0, 0, string.length, string.characters, 1);
    string2.destroy();
    string3.destroy();
}

// 5F5F80
void function_5F5F80(Object_17* self) {
    auto* optionRow_4 = self->optionRow_4.get();
    if (optionRow_4) {
        auto* optionRow_8 = self->optionRow_8.get();
        for (; optionRow_4 != optionRow_8; optionRow_4 = advance(optionRow_4, 16)) exe::OptionRow_Destruct(optionRow_4);
        exe::free(self->optionRow_4);
    }
    self->optionRow_4.address = 0;
    self->optionRow_8.address = 0;
    self->field_C = 0;
}

// 5F6030
OptionsScreen* OptionsScreen_Construct(OptionsScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->listListener = kTable_BriefingScreen;
    self->widgetListener = kTable_BriefingScreen_;
    self->vtable = kTable_OptionsScreen;
    self->listListener = kTable_OptionsScreen_;
    self->widgetListener = kTable_OptionsScreen__;
    self->field_C4.field_0 = 0;
    self->field_C4.field_8 = 0;
    self->field_D0 = 0;
    self->field_D4 = 0;
    exe::GameSettings_Construct(&self->field_D8);
    exe::GameSettings_Construct(&self->field_194);
    self->field_264 = 0;
    self->field_265 = 0;
    self->field_70 = 10;
    self->field_26C = exe::malloc(10);
    return self;
}

// 5F6EF0
// to polish: block left with break
void OptionsScreen_SyncProfileValues(OptionsScreen* self) {
    auto* object = &self->field_C4;
    exe::STL_BitVector_Clear(object);
    s32 value = 0;
    Object_23 local{};
    u32 local2[3]{};
    bool actionsShareBinding{};
    u32 value2{};
    for (;;) {
        do {
            value2 &= 0xFFFFFF00u;
            if (value == 0) {
                if (!exe::InputManager_ActionsShareBinding(exe::InputManager_GetSingleton(0), 164, 280)) {
                    actionsShareBinding = exe::InputManager_ActionsShareBinding(exe::InputManager_GetSingleton(0), 164, 281);
                    value2 = (value2 & 0xFFFFFF00u) | u8(value);
                    if (!actionsShareBinding) break;
                }
                value2 = (value2 & 0xFFFFFF00u) | 1;
            }
        } while (false);
        const s32 value_8 = object->field_8;
        checked::checkIteratorRange(value_8, at<u32>(object, 12));
        local.field_0.address = 0;
        local.field_4 = value_8;
        local.field_8 = 0;
        checked::checkIterator(addressOf(object) != 0);
        local.field_0.address = addressOf(object);
        const s32 value_0 = object->field_0;
        if (value_0 != 0) exe::STL_BitIterator_Advance(&local, value_0);
        exe::function_49E150(object, local2, local.field_0, local.field_4, local.field_8, value2);
        ++value;
        if (value >= 1) return;
    }
}

// ---- functions whose arguments come in registers
void enter_5F54F0(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_BuildMainList(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_5F5E60(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_ReturnToList(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_5F4AD0), "auto_menu", "function_5F4AD0", GAME_CDECL(function_5F4AD0)},
    {EXE_ROW(fn::menu::OptionsScreen_RefreshGamePageRows), "auto_menu", "OptionsScreen_RefreshGamePageRows", GAME_MEMBER(OptionsScreen_RefreshGamePageRows)},
    {s32(game::exe::fn::optionsScreen::buildMainList), "auto_menu", "OptionsScreen_BuildMainList", enter_5F54F0},
    {EXE_ROW(fn::menu::function_5F5AF0), "auto_menu", "function_5F5AF0", GAME_MEMBER(function_5F5AF0)},
    {EXE_ROW(fn::menu::function_5F5B30), "auto_menu", "function_5F5B30", GAME_STDCALL(function_5F5B30)},
    {EXE_ROW(fn::menu::OptionsScreen_Enter), "auto_menu", "OptionsScreen_Enter", GAME_MEMBER(OptionsScreen_Enter)},
    {s32(game::exe::fn::other::BSP_OptionsScreen_ReturnToList), "auto_menu", "OptionsScreen_ReturnToList", enter_5F5E60},
    {EXE_ROW(fn::menu::fn_5F5F80), "auto_menu", "function_5F5F80", GAME_MEMBER(function_5F5F80)},
    {EXE_ROW(fn::menu::OptionsScreen_Construct), "auto_menu", "OptionsScreen_Construct", GAME_MEMBER(OptionsScreen_Construct)},
    {EXE_ROW(fn::optionsScreen::syncProfileValues), "auto_menu", "OptionsScreen_SyncProfileValues", GAME_MEMBER(OptionsScreen_SyncProfileValues)},
};
extern "C" const x32::Fn k3a_005F5F80 = GAME_MEMBER(function_5F5F80); extern "C" void k3_005F5F80(x32::Cpu& c) { k3a_005F5F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F6EF0 = GAME_MEMBER(OptionsScreen_SyncProfileValues); extern "C" void k3_005F6EF0(x32::Cpu& c) { k3a_005F6EF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
