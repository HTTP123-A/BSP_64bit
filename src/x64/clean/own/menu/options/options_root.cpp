// options_root.cpp - the Options list (owner 22.12: easier menus). Two functions of the game moved here from the generated files (same bodies but
// the marked lines) with their rows:
//   5F54F0 OptionsScreen_BuildMainList (was generated_menu/xmenu5f4ad0e_01.cpp): the entries in our order, two of our own, Clan Tag gone (online only):
//          Game, Audio, Video, Graphics, Sea and weather, Realism, Controls, Control layout, Downloadable content (not in a mission, as before).
//          (Graphics row 3, Sea and weather 4, Realism 5.) Game, Audio and Video keep rows 0..2 (tools/win4060/flights/menu_steps.txt clicks rows 0 and 2). The help line of the list is read by the
//          row (gui pause_options onOptionsListActivate, gamePageHelp[row]): video_page::mainHelp puts the help of each entry on its row.
//          The remembered entry (field_A8 = the data of the row last opened) is found again by its data, not its row.
//   5F7C40 OptionsScreen_ActivateListRow (was generated_menu/xmenu5f7050e_01.cpp): entries 8 / 9 / 10 open our pages (video_page::build(..., selectedData)).
#include "own/auto/checked_iterators.h"
#include "own/generated_menu/xmenu5f4ad0e_calls.h"
#include "own/generated_menu/xmenu5f7050e_calls.h"
#include "own/shared/k3_direct.h"
#include "video_page.h"

namespace game::xmenu5f7050e {
namespace {
// 5F7C40 (by hand 22.12, was generated_menu/xmenu5f7050e_01.cpp: + the entries of our pages Graphics / Sea and weather / Realism)
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
// to polish: 18 places without a name, block left with break, long
void OptionsScreen_ActivateListRow(OptionsScreen* self, u32 extra, s32 extra2, u32, GuiListbox* guiListbox) {
    if (self->field_258 != 0.0f) return;
    const s32 global_E19650 = g_E19650;
    auto* children = self->children.get();
    String string2{};
    if (global_E19650 == 0) {
        const s32 selectedData = exe::GuiListbox_GetSelectedData(children);
        self->effectsTest = selectedData;
        self->field_254 = g_E188A8->field_61F;
        ::game::video_page::resetLayout(advance(self, -8));   // the game's row step; our pages set theirs in build()
        switch (selectedData) {
        case 0: {
            exe::OptionsScreen_BuildGamePage(advance(self, -8), extra);
            break;
        }
        case 1: {
            exe::OptionsScreen_BuildAudioPage(advance(self, -8));
            break;
        }
        case 2: {
            exe::OptionsScreen_BuildVideoPage(advance(self, -8), extra2);
            break;
        }
        case 3: {
            exe::FrontEndManager_PushInterfaceRequest(g_E198B8, 14, 0);
            break;
        }
        case 4: {
            const s32 value_111 = self->field_111;
            auto* controlLayoutScreen_44 = g_E198B8->controlLayoutScreen_44.get();
            exe::ControlLayoutScreen_SetPayload(controlLayoutScreen_44, value_111, self->field_112, self->field_113, self->field_110);
            exe::FrontEndManager_PushInterfaceRequest(g_E198B8, 13, 0);
            break;
        }
        case 5: {
            if (!exe::MainMenu_CheckConnectionGate(extra) || !exe::MainMenu_CheckAccountGate(0)) return;
            self->field_254 = 0;
            exe::OptionsScreen_ResetToDefaults(advance(self, -8));
            break;
        }
        case 6: {
            exe::OptionsScreen_BuildContentPage(advance(self, -8));
            break;
        }
        case ::game::video_page::kGraphics:
        case ::game::video_page::kRealism:
        case ::game::video_page::kSea: {   // 22.12: our pages (menu/options/video_page.h); the row's data is the page number
            ::game::video_page::build(advance(self, -8), selectedData);
            break;
        }
        }
        if (self->field_254 != 0) {
            exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
            exe::FrontEndFrame_Select(-1, -1, 0, &string2);
            string2.destroy();
        }
        return;
    }
    String string{};
    String string3{};
    String string4{};
    s32 length2{};
    char* characters{};
    OptionsScreen* optionsScreen{};
    do {
        if (guiListbox == children) {
            const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(children);
            const s32 global_E196502 = g_E19650;
            const s32 value = selectedIndex + self->speechTest;
            // not reached for the page Game: its buttons are in the bar below (OnActivate by icon), so 9 / 10 / 11 stay those of nine rows (flown 25.12)
            if (global_E196502 == 1) {
                if (value != 9) {
                    if (value != 10) {
                        if (value == 11) exe::OptionsScreen_ReturnToList(advance(self, -8), extra, extra2);
                        return;
                    }
                    self->field_248 = 1;
                    auto* settings = &self->field_D0;
                    exe::Settings_ResetGameDefaults(settings);
                    exe::Settings_ApplyAll(settings, extra);
                    return;
                }
                optionsScreen = advance(self, -8);
                if (g_F88A30 == 0 && optionsScreen->field_252 == 0) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                if (optionsScreen->field_252 != 0) {
                    exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_dlcchanged);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string4, 0, 0, string.length, string.characters, 1);
                    string3.destroy();
                    characters = string4.characters.get();
                    if (!characters) {
                        optionsScreen->field_260 = 0.1f;
                        return;
                    }
                    length2 = string4.length;
                    break;
                }
                if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_saveconfirm);
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton2, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
            }
            else if (global_E196502 == 4) {
                if (value != 6) {
                    if (value == 7) {
                        self->field_248 = 1;
                        auto* settings2 = &self->field_D0;
                        exe::Settings_ResetControlDefaults(settings2);
                        exe::Settings_ApplyAll(settings2, extra);
                    }
                    return;
                }
                optionsScreen = advance(self, -8);
                if (g_F88A30 == 0 && optionsScreen->field_252 == 0) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                if (optionsScreen->field_252 == 0) {
                    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                        exe::OptionsScreen_CommitSettings(optionsScreen);
                        optionsScreen->field_260 = 0.1f;
                        return;
                    }
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_saveconfirm);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton3, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
                else {
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_dlcchanged);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton4 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton4, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
            }
            else {
                if (global_E196502 != 2) {
                    if (global_E196502 != 3) return;
                    if (value != 13) {
                        if (value != 14) {
                            if (value == 15) exe::OptionsScreen_ReturnToList(advance(self, -8), extra, extra2);
                            return;
                        }
                        self->field_248 = 1;
                        auto* settings3 = &self->field_D0;
                        exe::Settings_ResetVideoDefaults(settings3, 0, 0);
                        exe::Settings_ApplyAll(settings3, extra);
                        return;
                    }
                    if (g_F889F8 == self->field_148) {
                        const s32 value_EE = self->field_EE;
                        part<u8>(string2.length, 0) = 0;
                        if (g_F8899E == value_EE) {
                            exe::Settings_ApplyAll(&self->field_D0, extra);
                            exe::OptionsScreen_ConfirmChanges(advance(self, -8), extra, string2.length);
                            return;
                        }
                    }
                    part<u8>(string2.length, 0) = 1;
                    exe::Settings_ApplyAll(&self->field_D0, extra);
                    exe::OptionsScreen_ConfirmChanges(advance(self, -8), extra, string2.length);
                    return;
                }
                if (value != 4) {
                    if (value != 5) {
                        if (value == 6) exe::OptionsScreen_ReturnToList(advance(self, -8), extra, extra2);
                        return;
                    }
                    self->field_248 = 1;
                    auto* settings4 = &self->field_D0;
                    exe::Settings_ResetAudioDefaults(settings4);
                    exe::Settings_ApplyAll(settings4, extra);
                    return;
                }
                optionsScreen = advance(self, -8);
                if (g_F88A30 == 0 && optionsScreen->field_252 == 0) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                if (optionsScreen->field_252 == 0) {
                    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                        exe::OptionsScreen_CommitSettings(optionsScreen);
                        optionsScreen->field_260 = 0.1f;
                        return;
                    }
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_saveconfirm);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton5 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton5, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
                else {
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_dlcchanged);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton6 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton6, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
            }
        }
        else if (global_E19650 == 1) {
            optionsScreen = advance(self, -8);
            if (g_F88A30 == 0 && optionsScreen->field_252 == 0) {
                exe::OptionsScreen_CommitSettings(optionsScreen);
                optionsScreen->field_260 = 0.1f;
                return;
            }
            if (optionsScreen->field_252 == 0) {
                if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_saveconfirm);
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton7 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton7, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
            }
            else {
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_dlcchanged);
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton8 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton8, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
            }
        }
        else if (global_E19650 == 2) {
            optionsScreen = advance(self, -8);
            if (g_F88A30 == 0 && optionsScreen->field_252 == 0) {
                exe::OptionsScreen_CommitSettings(optionsScreen);
                optionsScreen->field_260 = 0.1f;
                return;
            }
            if (optionsScreen->field_252 == 0) {
                if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_saveconfirm);
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton9 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton9, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
            }
            else {
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_dlcchanged);
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton10 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton10, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
            }
        }
        else {
            if (global_E19650 == 3) {
                do {
                    if (g_F889F8 == self->field_148) {
                        const s32 value_EE2 = self->field_EE;
                        part<u8>(string2.length, 0) = 0;
                        if (g_F8899E == value_EE2) break;
                    }
                    part<u8>(string2.length, 0) = 1;
                } while (false);
                exe::Settings_ApplyAll(&self->field_D0, extra);
                if (!g_E198C4) exe::function_A4D46A(g_F8D394 + 6696);
                exe::OptionsScreen_ConfirmChanges(advance(self, -8), extra, string2.length);
                return;
            }
            if (global_E19650 == 4) {
                optionsScreen = advance(self, -8);
                if (g_F88A30 == 0 && optionsScreen->field_252 == 0) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                if (optionsScreen->field_252 == 0) {
                    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                        exe::OptionsScreen_CommitSettings(optionsScreen);
                        optionsScreen->field_260 = 0.1f;
                        return;
                    }
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_saveconfirm);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton11 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton11, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
                else {
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_dlcchanged);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton12 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton12, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
            }
            else {
                if (global_E19650 != 7) return;
                self->field_24A = 1;
                optionsScreen = advance(self, -8);
                if (g_F88A30 == 0 && optionsScreen->field_252 == 0) {
                    exe::OptionsScreen_CommitSettings(optionsScreen);
                    optionsScreen->field_260 = 0.1f;
                    return;
                }
                if (optionsScreen->field_252 == 0) {
                    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                        exe::OptionsScreen_CommitSettings(optionsScreen);
                        optionsScreen->field_260 = 0.1f;
                        return;
                    }
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_saveconfirm);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton13 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton13, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
                else {
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_dlcchanged);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton14 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton14, 0, &string4, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, 1);
                }
            }
        }
        string4.destroy();
        characters = string3.characters.get();
        if (!characters) {
            optionsScreen->field_260 = 0.1f;
            return;
        }
        length2 = string3.length;
    } while (false);
    auto* singleton15 = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, characters, length2 + 1, 1);
    optionsScreen->field_260 = 0.1f;
}

// ---- functions whose arguments come in registers
void enter_5F7C40(Cpu& c) { enterPrivate(c, 2, [&] { return OptionsScreen_ActivateListRow(incoming<OptionsScreen*>(c.ecx), incoming<u32>(c.ebx), incoming<s32>(c.edi), incomingArgument<u32>(c, 0), incomingArgument<GuiListbox*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_OptionsScreen_ActivateListRow), "auto_menu", "OptionsScreen_ActivateListRow", enter_5F7C40},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::xmenu5f7050e

namespace game::xmenu5f4ad0e {
namespace {
// 5F54F0 (by hand 22.12, was generated_menu/xmenu5f4ad0e_01.cpp: the entries from kEntries instead of 0..6, Clan Tag gone, our two pages)
// the entries in their order: the game's 0 Game, 1 Audio, 2 Video, 3 Controls, 4 Control layout, 6 Downloadable content; ours 8 / 9 / 10 (5 Clan Tag: gone)
constexpr s32 kEntries[] = {0, 1, 2, ::game::video_page::kGraphics, ::game::video_page::kSea, ::game::video_page::kRealism, 3, 4, 6};
constexpr s32 kEntryCount = s32(sizeof kEntries / sizeof kEntries[0]);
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
    ::game::video_page::resetLayout(self);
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
    String string3{};
    String string4{};
    s32 shown[kEntryCount] = {};
    s32 rowsShown = 0;
    s32 selectRow = 0;
    for (s32 n = 0; n < kEntryCount; ++n) {
        const s32 value = kEntries[n];
        if (value == 6 && g_E188A8->hudOff != 0) continue;   // as before: no Downloadable content in a mission
        GuiText* const cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_8C, 0);
        string.construct(pointer<char>(kText_Text));
        string2.construct(pointer<char>(kText_Elem));
        char* const characters = string2.characters.get();
        callVirtual(cloneSubtree, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&string2, &string4, u16(value)), &string3, &string)});
        string3.destroy();
        string4.destroy();
        if (characters) {
            const s32 value2 = string2.length + 1;
            char* const singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
        string.destroy();
        cloneSubtree->field_D8 = value;
        exe::GuiListbox_InsertRow(self->listB, cloneSubtree, 0, 0);
        callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
        const u32 ours = ::game::video_page::rootLabel(value);
        exe::GuiText_SetLocalisedCString(cloneSubtree, value, ours ? s32(ours) : table_E08A48[value], 1);
        if (value == self->field_A8) selectRow = rowsShown;
        shown[rowsShown++] = value;
        s32 off = -1;                                         // the game greys Control layout without a pad and Downloadable content without content
        if (value == 6) {
            Object_13* const object_13 = g_F8A304.get();
            off = object_13 ? s32(object_13->field_8 == 0) : 1;
        }
        else if (value == 4) off = self->field_188 == 0;
        if (off >= 0) call(u32(at<s32>(pointer<u8>(cloneSubtree->table), 124)), cloneSubtree, {off});
    }
    ::game::video_page::mainHelp(shown, rowsShown);
    exe::GuiListbox_ResetHighlight(self->listB, 1, 1);
    exe::OptionsScreen_RefreshHelpLine();
    exe::GuiListbox_SetListener(self->listB, &self->listListener);
    exe::GuiListbox_SelectIndex(self->listB, selectRow);
    callVirtual(self->listB.get(), 32 /* RefreshSelection */, {1});
    callVirtual(self->speechTest.get(), 13, {0});
    callVirtual(self->effectsTest.get(), 13, {0});
    callVirtual(self->list.get(), 13, {0});
    callVirtual(self->field_254.get(), 13, {0});
    callVirtual(self->field_258.get(), 13, {0});
    auto* listB = self->listB.get();
    exe::GuiListbox_ClearOtherTwo(listB, listB, self->list);
}

// ---- functions whose arguments come in registers
void enter_5F54F0(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_BuildMainList(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::optionsScreen::buildMainList), "auto_menu", "OptionsScreen_BuildMainList", enter_5F54F0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::xmenu5f4ad0e
