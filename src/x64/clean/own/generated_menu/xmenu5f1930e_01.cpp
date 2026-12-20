// xmenu5f1930e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5f1930e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5f1930e {
namespace {
// 5F1930
// to polish: 5 places without a name
void NativeStringPairArray_RemoveSwapLast(Object_1* self, s32 arg1) {
    if (arg1 == -1) return;
    const s32 value_4 = self->field_4;
    if (arg1 != value_4 - 1) {
        auto* child_0 = self->field_0.get();
        auto* string = as<String>(advance(child_0, value_4 * 8 + -8));
        auto* string2 = as<String>(advance(child_0, arg1 * 8));
        string2->assign(*string);
    }
    const s32 value_42 = self->field_4;
    auto* child_02 = self->field_0.get();
    char* p = pointer<char>(at<s32>(child_02, value_42 * 8 + -4));
    auto* p2 = as<s32>(advance(child_02, value_42 * 8 + -8));
    if (p) {
        const s32 value = *p2 + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, value, 1);
    }
    --self->field_4;
}

// 5F1BB0
void OptionsScreen_Destruct(OptionsScreen* self, s32 extra) {
    self->vtable = kTable_OptionsScreen;
    self->listListener.table = kTable_OptionsScreen_;
    self->widgetListener = kTable_OptionsScreen__;
    release(pointer<void>(self->field_26C));
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->children);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->guiWidget_80);
    exe::GameSettings_Destroy(&self->field_194, extra);
    exe::GameSettings_Destroy(&self->field_D8, extra);
    self->field_C4 = 0;
    const s32 value_CC = self->field_CC;
    if (value_CC != 0) exe::free(value_CC);
    self->field_CC = 0;
    self->field_D0 = 0;
    self->field_D4 = 0;
    self->listListener.table = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 5F1CB0
s32 function_5F1CB0(OptionsScreen* self, s32 arg1) {
    return exe::OptionsScreen_Destroy(advance(self, -8), arg1);
}

// 5F1CC0
void OptionsScreen_BindWidgets(OptionsScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Main_Listbox));
    self->listB.address = addressOf(exe::GuiWidget_FindChildByName(self->children, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MainListbox_Text));
    self->guiWidget_8C.address = addressOf(exe::GuiWidget_FindChildByName(self->listB, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Settings_Listbox));
    self->list.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_80, &string, 1));
    string.destroy();
    exe::GuiListbox_SetField124(self->list, 0.5f, 0);
    self->list->field_128 = 0.0055555557f;
    string.construct(pointer<char>(kText_New_FrameBox));
    self->guiWidget_254.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_80, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_254.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_New_Text));
    self->guiWidget_258.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_80, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_258.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_text_Group));
    self->guiWidget_90.address = addressOf(exe::GuiWidget_FindChildByName(self->list, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_slider_Group));
    self->guiWidget_94.address = addressOf(exe::GuiWidget_FindChildByName(self->list, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_toggle_chkbox_Group));
    self->guiWidget_98.address = addressOf(exe::GuiWidget_FindChildByName(self->list, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_toggle_text_Group));
    self->guiWidget_9C.address = addressOf(exe::GuiWidget_FindChildByName(self->list, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_90.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_94.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_98.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_9C.get(), 13 /* SetVisible */, {0});
    exe::OptionsScreen_FindAutoControlGroup(self->guiWidget_94, &self->widgetListener);
    string.construct(pointer<char>(kText_SfxVolume_Sound));
    self->effectsTest.address = addressOf(exe::GuiWidget_FindChildByName(self->children, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_SpeechVolume_Sound));
    self->speechTest.address = addressOf(exe::GuiWidget_FindChildByName(self->children, &string2, 1));
    string2.destroy();
}

// 5F24D0
// to polish: 25 places without a name, block left with break
void OptionsScreen_BuildSettingsPage(OptionsScreen* self, s32 extra, FrontEndFrame* frontEndFrame, s32 arg2, s32 arg3, s32 arg4, s32* to, s32 arg6) {
    exe::GuiListbox_SetListener(self->listB, 0);
    exe::GuiListbox_ClearRows(self->listB);
    exe::GuiListbox_ResetHighlight(self->listB, 0, 1);
    exe::GuiListbox_SetListener(self->list, 0);
    exe::GuiListbox_ClearRows(self->list);
    exe::MainMenuCommandOwner_SetHelpVariant(g_E1930C, 1);
    exe::FrontEndFrame_SetTitle(frontEndFrame, extra);
    self->field_AC = arg4;
    struct { String part; u8 rest[40]; } string_{};
    String& string = string_.part;
    for (s32 i = 0; i < arg4; ++i) {
        const s32 to2 = to[i];
        auto* guiWidget_90 = self->guiWidget_90.get();
        if (to2 == 1) {
            guiWidget_90 = self->guiWidget_9C.get();
        }
        else if (to2 == 2) {
            guiWidget_90 = self->guiWidget_98.get();
        }
        else if (to2 == 3) guiWidget_90 = self->guiWidget_94.get();
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(guiWidget_90, 0);
        exe::GuiWidget_SetListenerFields(cloneSubtree, &self->widgetListener, 0);
        cloneSubtree->field_D8 = 1;
        const s32 to3 = to[i];
        if (to3 == 3 || to3 == 1) {
            string.construct(pointer<char>(kText_arrow_left_Icon));
            exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(cloneSubtree, &string, 1), &self->widgetListener, 0);
            string.destroy();
            advance(&string, 8)->construct(pointer<char>(kText_arrow_right_Icon));
            exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(cloneSubtree, advance(&string, 8), 1), &self->widgetListener, 0);
            advance(&string, 8)->destroy();
        }
        advance(&string, 16)->construct(pointer<char>(kText_main_Text));
        const s32 rowLabelAt = exe::OptionsScreen_RowLabelAt(advance(&string, 32), arg2, 0, i);
        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, advance(&string, 16), 1), 0, rowLabelAt, 1);
        advance(&string, 32)->destroy();
        advance(&string, 16)->destroy();
        if (i != 0 && to == pointer<s32>(game::exe::var::rdata::rdata_CF385C) && self->field_188 == 0) {
            cloneSubtree->field_77 = 1;
            exe::GuiWidget_SetListenerFields(cloneSubtree, 0, 0);
        }
        exe::GuiListbox_InsertRow(self->list, cloneSubtree, 0, 0);
        callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
    }
    if (u8(arg6) != 0 && arg4 < arg3) {
        do {
            auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(self->guiWidget_8C, 0);
            exe::GuiText_SetLocalisedSource(cloneSubtree2, arg3, exe::OptionsScreen_RowLabelAt(advance(&string, 32), arg2, arg3, arg4), 1);
            advance(&string, 32)->destroy();
            exe::GuiListbox_InsertRow(self->listB, cloneSubtree2, 0, 0);
            callVirtual(cloneSubtree2, 13 /* SetVisible */, {1});
            ++arg4;
        } while (arg4 < arg3);
    }
    do {
        if (g_E198C4 != 0) {
            const s32 global_E19650 = g_E19650;
            s32 value{};
            if (global_E19650 == 1) {
                value = 0;
            }
            else {
                if (global_E19650 != 3) break;
                exe::OptionsScreen_ShowValueArrows(exe::STL_inst(self->list, 0));
                exe::OptionsScreen_ShowValueArrows(exe::STL_inst(self->list, 1));
                value = 5;
            }
            exe::OptionsScreen_ShowValueArrows(exe::STL_inst(self->list, value));
        }
    } while (false);
    if (u8(arg6) != 0) {
        exe::GuiListbox_SetListener(self->listB, &self->listListener);
        exe::GuiListbox_SelectIndex(self->listB, table_E19630[self->field_A8]);
        callVirtual(self->listB.get(), 32, {1});
    }
    auto* object = &self->listListener;
    exe::GuiListbox_SetListener(self->list, object);
    callVirtual(self->list.get(), 13 /* SetVisible */, {1});
    self->list->field_14A = 0;
    auto* listB = self->listB.get();
    if (u8(arg6) == 0) {
        exe::GuiListbox_Clear(listB);
        callVirtual(self->list.get(), 24 /* SetActive */, {1});
        exe::GuiListbox_SelectIndexSilently(self->list, 0);
        auto* list = self->list.get();
        list->field_12C = 0.003125f;
        list->field_130 = 0.0027777778f;
        list->field_134 = 0.0f;
        exe::OptionsScreen_RefreshHelpLine();
        advance(&string, 40)->construct(pointer<char>(game::exe::var::strings::empty));
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 40));
        advance(&string, 40)->destroy();
        callVirtual(self->guiWidget_254.get(), 13 /* SetVisible */, {1});
        callVirtual(self->guiWidget_254.get(), 33, {g_E188A8->field_61F != 0});
        callVirtual(self->guiWidget_258.get(), 13 /* SetVisible */, {g_E188A8->field_61F});
        auto* list2 = self->list.get();
        auto* secondPair = list2->secondPair.get();
        checked::checkIteratorOwner(at<u32>(list2, 264), addressOf(advance(list2, 252)));
        if (list2->field_10C.get() != secondPair)
            checked::checkIteratorNode(at<u32>(list2, 264), list2->field_10C.address);
        const s32 value2 = list2->field_10C.get() == secondPair ? 0 : list2->field_10C->field_8;
        callVirtual(object, 2, {value2, self->list});
    }
    else {
        exe::GuiListbox_ClearOtherTwo(listB, listB, self->list);
        advance(&string, 32)->construct(pointer<char>(game::exe::var::strings::empty));
        advance(&string, 24)->construct(pointer<char>(kText_globals_back));
        string.construct(pointer<char>(game::exe::var::strings::empty));
        advance(&string, 8)->construct(pointer<char>(game::exe::var::strings::empty));
        advance(&string, 16)->construct(pointer<char>(kText_globals_select));
        auto* mainMenuCommandOwner = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandOwner, -94, advance(&string, 16), 0, 0, advance(&string, 8), 1, 0, &string, 1, -93, advance(&string, 24), 2, 0, advance(&string, 32), 1);
        advance(&string, 16)->destroy();
        advance(&string, 8)->destroy();
        string.destroy();
        advance(&string, 24)->destroy();
        advance(&string, 32)->destroy();
        callVirtual(self->guiWidget_254.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_258.get(), 13 /* SetVisible */, {0});
    }
    if (self->field_251 == 0) {
        self->field_250 = 0;
        return;
    }
    self->field_251 = 0;
}

// 5F2F20
// to polish: 12 places without a name
void OptionsScreen_RefreshVideoRows(OptionsScreen* self) {
    auto* object_15 = g_F8895C.get();
    const s32 value_150 = self->field_150;
    struct { String part; u8 rest[136]; } string_{};
    String& string = string_.part;
    exe::FormatString128(advance(&string, 16), kText_dx_d, at<s32>(object_15, value_150 * 8), at<s32>(object_15, value_150 * 8 + 4));
    string.construct(as<char>(advance(&string, 16)));
    exe::OptionsScreen_SetRowValueText(self, 0, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089FC[self->field_F6]);
    exe::OptionsScreen_SetRowValueText(self, 1, &string, 0, 0);
    string.destroy();
    const s32 value_130 = self->field_130;
    if (value_130 == 0) {
        exe::NativeString_Assign(&string, g_E089F4);
    }
    else {
        struct { String part; u8 rest[172]; } string2_{};
        String& string2 = string2_.part;
        exe::FormatString128(&string2, kText_d_X, value_130);
        exe::NativeString_Assign(&string, &string2);
    }
    exe::OptionsScreen_SetRowValueText(self, 2, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_138]);
    exe::OptionsScreen_SetRowValueText(self, 3, &string, 0, 0);
    string.destroy();
    Object_14 local{};
    at<double>(&local, 0) = self->field_13C;
    exe::FormatString128(advance(&string, 16), kText__01_2f, local.field_0, local.field_4);
    string.construct(as<char>(advance(&string, 16)));
    exe::OptionsScreen_SetRowValueText(self, 4, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E08A20[self->field_12C]);
    exe::OptionsScreen_SetRowValueText(self, 6, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E08A20[self->field_140]);
    exe::OptionsScreen_SetRowValueText(self, 5, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_15C]);
    exe::OptionsScreen_SetRowValueText(self, 7, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_144]);
    exe::OptionsScreen_SetRowValueText(self, 8, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_14C]);
    exe::OptionsScreen_SetRowValueText(self, 9, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_15E]);
    exe::OptionsScreen_SetRowValueText(self, 10, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_165]);
    exe::OptionsScreen_SetRowValueText(self, 11, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(advance(&string, 8), table_E08A38[self->field_168]);
    exe::OptionsScreen_SetRowValueText(self, 12, advance(&string, 8), 0, 0);
    advance(&string, 8)->destroy();
    const s32 global_F8D394 = g_F8D394;
    const double value_13C = self->field_13C;
    local.field_4 = global_F8D394;
    local.field_4 = bitsOf(float(value_13C));
    callVirtual(pointer<void>(global_F8D394), 60, {local.field_4});
}

// 5F34D0
// to polish: 3 places without a name
void OptionsScreen_RefreshControlRows(OptionsScreen* self) {
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, table_E089F4[self->field_188]);
    exe::OptionsScreen_SetRowValueText(self, 0, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_118 == 0]);
    exe::OptionsScreen_SetRowValueText(self, 1, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E08A04[self->field_11A]);
    exe::OptionsScreen_SetRowValueText(self, 2, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E08A04[self->field_11B.field_0]);
    exe::OptionsScreen_SetRowValueText(self, 3, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E08A0C[self->field_119]);
    exe::OptionsScreen_SetRowValueText(self, 4, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(advance(&string, 8), table_E08A0C[self->field_11B.field_1]);
    exe::OptionsScreen_SetRowValueText(self, 5, advance(&string, 8), 0, 0);
    advance(&string, 8)->destroy();
    pointer<u8>(exe::STL_inst(self->list, 1))[119] = 0;
    auto* list = self->list.get();
    for (s32 i = 2; i < list->field_104; ++i) {
        const bool yes = self->field_188 == 0;
        pointer<u8>(exe::STL_inst(list, i))[119] = yes;
        list = self->list.get();
    }
}

// 5F3750
void ControlBindingScreen_SetSliderRow(ControlBindingScreen* self, s32 extra) {
    String string{};
    string.construct(pointer<char>(kText_dodgeListboxAutoControl_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(self, &string, 1);
    string.destroy();
    s32 value = 1;
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    for (;;) {
        string2.construct(pointer<char>(kText_Icon));
        string3.construct(pointer<char>(kText_slider0));
        auto* characters = string3.characters.get();
        auto* childByName2 = exe::GuiWidget_FindChildByName(childByName, exe::NativeString_Concat(exe::NativeString_ConcatInt(&string3, &string5, value), &string4, &string2), 1);
        string4.destroy();
        string5.destroy();
        if (characters) {
            const s32 value2 = string3.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
        string2.destroy();
        const s32 value3 = value >= extra ? (value != extra ? 0 : 2) : 1;
        callVirtual(childByName2, 34, {value3, 0, 1.0f});
        ++value;
        if (value > 9) return;
    }
}

// 5F40F0
void OptionsScreen_BuildControlPage(OptionsScreen* self, s32 extra) {
    g_E19650 = 4;
    String string{};
    string.construct(pointer<char>(kText_FE_opt_title_control));
    exe::OptionsScreen_BuildSettingsPage(self, &string, game::exe::var::data::data_E08B78, 8, 6, s32(game::exe::var::rdata::rdata_CF385C), 0);
    string.destroy();
    auto* p = &self->field_119;
    exe::ControlLayout_GetButtonFlags(g_E198B8->controlLayout_44, p, &self->field_11A, &self->field_11B, &self->field_118);
    exe::OptionsScreen_RefreshControlRows(self, extra);
}

// 5F41E0
void OptionsScreen_BuildVideoPage(OptionsScreen* self) {
    g_E19650 = 3;
    String string{};
    string.construct(pointer<char>(kText_FE_opt_title_video));
    exe::OptionsScreen_BuildSettingsPage(self, &string, game::exe::var::data::data_E08AF8, 16, 13, s32(game::exe::var::rdata::rdata_CF3820), 0);
    string.destroy();
    exe::OptionsScreen_RefreshVideoRows(self);
}

// 5F4A20
void OptionPage_Tidy(OptionPage* self) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 5F4A60
void function_5F4A60() {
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

// ---- functions whose arguments come in registers
void enter_5F1BB0(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_Destruct(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_5F24D0(Cpu& c) { enterPrivate(c, 6, [&] { return OptionsScreen_BuildSettingsPage(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<FrontEndFrame*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3), incomingArgument<s32*>(c, 4), incomingArgument<s32>(c, 5)); }); }
void enter_5F40F0(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_BuildControlPage(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NativeStringPairArray_RemoveSwapLast), "auto_menu", "NativeStringPairArray_RemoveSwapLast", GAME_MEMBER(NativeStringPairArray_RemoveSwapLast)},
    {s32(game::exe::fn::other::BSP_OptionsScreen_Destruct), "auto_menu", "OptionsScreen_Destruct", enter_5F1BB0},
    {EXE_ROW(fn::menu::function_5F1CB0), "auto_menu", "function_5F1CB0", GAME_MEMBER(function_5F1CB0)},
    {EXE_ROW(fn::menu::OptionsScreen_BindWidgets), "auto_menu", "OptionsScreen_BindWidgets", GAME_MEMBER(OptionsScreen_BindWidgets)},
    {s32(game::exe::fn::other::BSP_OptionsScreen_BuildSettingsPage), "auto_menu", "OptionsScreen_BuildSettingsPage", enter_5F24D0},
    {EXE_ROW(fn::other::BSP_OptionsScreen_RefreshVideoRows), "auto_menu", "OptionsScreen_RefreshVideoRows", GAME_MEMBER(OptionsScreen_RefreshVideoRows)},
    {EXE_ROW(fn::other::BSP_OptionsScreen_RefreshControlRows), "auto_menu", "OptionsScreen_RefreshControlRows", GAME_MEMBER(OptionsScreen_RefreshControlRows)},
    {EXE_ROW(fn::camera::BSP_ControlBindingScreen_SetSliderRow), "auto_menu", "ControlBindingScreen_SetSliderRow", GAME_REGISTERS(ControlBindingScreen_SetSliderRow)},
    {s32(game::exe::fn::other::BSP_OptionsScreen_BuildControlPage), "auto_menu", "OptionsScreen_BuildControlPage", enter_5F40F0},
    {EXE_ROW(fn::other::BSP_OptionsScreen_BuildVideoPage), "auto_menu", "OptionsScreen_BuildVideoPage", GAME_MEMBER(OptionsScreen_BuildVideoPage)},
    {EXE_ROW(fn::menu::OptionPage_Tidy), "auto_menu", "OptionPage_Tidy", GAME_MEMBER(OptionPage_Tidy)},
    {EXE_ROW(fn::menu::function_5F4A60), "auto_menu", "function_5F4A60", GAME_STDCALL(function_5F4A60)},
};
extern "C" const x32::Fn k3a_005F2F20 = GAME_MEMBER(OptionsScreen_RefreshVideoRows); extern "C" void k3_005F2F20(x32::Cpu& c) { k3a_005F2F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F1930 = GAME_MEMBER(NativeStringPairArray_RemoveSwapLast); extern "C" void k3_005F1930(x32::Cpu& c) { k3a_005F1930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F3750 = GAME_REGISTERS(ControlBindingScreen_SetSliderRow); extern "C" void k3_005F3750(x32::Cpu& c) { k3a_005F3750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005F24D0 = &::game::xmenu5f1930e::enter_5F24D0; extern "C" void k3_005F24D0(x32::Cpu& c) { k3a_005F24D0(c); }   // K3 direct target (batch 6: adapter of this module)
