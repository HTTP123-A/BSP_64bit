// xmenu5f7050e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5f7050e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5f7050e {
namespace {
// 5F7C40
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

// 5F8960
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
// to polish: 31 places without a name, block left with break, long
void OptionsScreen_HandleListEvent(OptionsScreen* self, u32 extra, s32 arg1) {
    if (callVirtual<s32>(pointer<void>(arg1), 23) == 2) {
        auto* children = self->children.get();
        if (children->field_85 != 0 && pointer<GuiText>(arg1)->field_77 == 0) exe::GuiListbox_SelectRow(children, arg1);
        return;
    }
    if (callVirtual<s32>(pointer<void>(arg1), 23) != 3) {
        if (callVirtual<s32>(pointer<void>(arg1), 23) == 6) {
            auto* children2 = self->children.get();
            if (children2->field_85 != 0) {
                exe::GuiListbox_SelectRow(children2, pointer<GuiText>(arg1)->parent);
                exe::OptionsScreen_AdjustFocusedValue(advance(self, -12), (exe::NativeString_EqualsCStringInsensitive(callVirtual<String*>(pointer<void>(arg1), 10), kText_arrow_left_Icon) ? -2 : 0) + 1);
            }
            callVirtual(pointer<void>(arg1), 34, {2, 0, 1.0f});
        }
        return;
    }
    if (at<float>(self, 596) != 0.0f) return;
    callVirtual(pointer<void>(arg1), 19, {1.0f});
    auto* child_F0 = pointer<GuiText>(arg1)->field_F0.get();
    if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E19658);
    if (*child_F0 == 167) {
        const s32 global_E19650 = g_E19650;
        if (global_E19650 == 1) {
            self->field_244 = u8(global_E19650);
            self->field_245 = u8(global_E19650);
            self->field_D0.mode = g_F88984;
            auto* settings = &self->field_CC;
            exe::Settings_ResetGameDefaults(settings);
            exe::Settings_ApplyAll(settings, extra);
            return;
        }
        if (global_E19650 == 4) {
            self->field_244 = 1;
            self->field_245 = 1;
            auto* settings2 = &self->field_CC;
            exe::Settings_ResetControlDefaults(settings2);
            exe::Settings_ApplyAll(settings2, extra);
            return;
        }
        if (global_E19650 == 7) {
            self->field_244 = 1;
            self->field_245 = 1;
            exe::NativeStringVector_Resize(&self->field_164, 0);
            exe::Settings_ApplyAll(&self->field_CC, extra);
            return;
        }
        if (global_E19650 == 2) {
            self->field_244 = 1;
            self->field_245 = 1;
            auto* settings3 = &self->field_CC;
            exe::Settings_ResetAudioDefaults(settings3);
            exe::Settings_ApplyAll(settings3, extra);
            return;
        }
        if (global_E19650 != 3) return;
        self->field_244 = 1;
        self->field_245 = 1;
        auto* settings4 = &self->field_CC;
        exe::Settings_ResetVideoDefaults(settings4, 0, 0);
        exe::Settings_ApplyAll(settings4, extra);
        if (!g_E198C4) exe::function_A4D46A(g_F8D394 + 6696);
        return;
    }
    auto* child_F02 = pointer<GuiText>(arg1)->field_F0.get();
    if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E19658);
    if (*child_F02 != 162) {
        auto* child_F03 = pointer<GuiText>(arg1)->field_F0.get();
        if (!child_F03) child_F03 = pointer<u8>(game::exe::var::data::data_E19658);
        if (*child_F03 == 163) {
            auto* optionsScreen = advance(self, -12);
            if (g_E19650 != 0) {
                exe::OptionsScreen_ReturnToList(optionsScreen, extra, arg1);
                return;
            }
            exe::OptionsScreen_LeaveToMainMenu(optionsScreen);
            return;
        }
        auto* child_F04 = pointer<GuiText>(arg1)->field_F0.get();
        if (!child_F04) child_F04 = pointer<u8>(game::exe::var::data::data_E19658);
        if (*child_F04 == 165 && g_E19650 == 4) {
            const s32 value_10D = self->field_10D;
            auto* controlLayoutScreen_44 = g_E198B8->controlLayoutScreen_44.get();
            exe::ControlLayoutScreen_SetPayload(controlLayoutScreen_44, value_10D, self->field_10E, self->field_10F, self->field_10C);
            exe::FrontEndManager_PushInterfaceRequest(g_E198B8, 13, 0);
        }
        return;
    }
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    String string2{};
    String string3{};
    s32 length2{};
    OptionsScreen* optionsScreen2{};
    char* characters{};
    do {
        const s32 global_E196502 = g_E19650;
        if (global_E196502 == 1) {
            optionsScreen2 = advance(self, -12);
            if (g_F88A30 == 0 && optionsScreen2->field_252 == 0) {
                exe::OptionsScreen_CommitSettings(optionsScreen2);
                optionsScreen2->field_260 = 0.1f;
                return;
            }
            if (optionsScreen2->field_252 != 0) {
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string2, kText_FE_xbox_xsm_dlcchanged);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton, 0, &string2, 1, kFunction_PromptResult_OptionsApply, 0, &string3, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                string2.destroy();
                characters = string3.characters.get();
                if (!characters) {
                    optionsScreen2->field_260 = 0.1f;
                    return;
                }
                length2 = string3.length;
                break;
            }
            if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                exe::OptionsScreen_CommitSettings(optionsScreen2);
                optionsScreen2->field_260 = 0.1f;
                return;
            }
            exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_saveconfirm);
            at<s32>(&string, 8) = 1;
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
            exe::MenuPromptScreen_Raise(singleton2, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
        }
        else if (global_E196502 == 2) {
            optionsScreen2 = advance(self, -12);
            if (g_F88A30 == 0 && optionsScreen2->field_252 == 0) {
                exe::OptionsScreen_CommitSettings(optionsScreen2);
                optionsScreen2->field_260 = 0.1f;
                return;
            }
            if (optionsScreen2->field_252 == 0) {
                if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                    exe::OptionsScreen_CommitSettings(optionsScreen2);
                    optionsScreen2->field_260 = 0.1f;
                    return;
                }
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_saveconfirm);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton3, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
            else {
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_dlcchanged);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton4 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton4, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
        }
        else if (global_E196502 == 3) {
            exe::Settings_ApplyAll(&self->field_CC, extra);
            if (!g_E198C4) exe::function_A4D46A(g_F8D394 + 6696);
            optionsScreen2 = advance(self, -12);
            if (g_F88A30 == 0 && optionsScreen2->field_252 == 0) {
                exe::OptionsScreen_CommitSettings(optionsScreen2);
                optionsScreen2->field_260 = 0.1f;
                return;
            }
            if (optionsScreen2->field_252 == 0) {
                if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                    exe::OptionsScreen_CommitSettings(optionsScreen2);
                    optionsScreen2->field_260 = 0.1f;
                    return;
                }
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_saveconfirm);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton5 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton5, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
            else {
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_dlcchanged);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton6 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton6, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
        }
        else if (global_E196502 == 4) {
            optionsScreen2 = advance(self, -12);
            if (g_F88A30 == 0 && optionsScreen2->field_252 == 0) {
                exe::OptionsScreen_CommitSettings(optionsScreen2);
                optionsScreen2->field_260 = 0.1f;
                return;
            }
            if (optionsScreen2->field_252 == 0) {
                if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                    exe::OptionsScreen_CommitSettings(optionsScreen2);
                    optionsScreen2->field_260 = 0.1f;
                    return;
                }
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_saveconfirm);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton7 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton7, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
            else {
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_dlcchanged);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton8 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton8, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
        }
        else {
            if (global_E196502 != 7) {
                if (global_E196502 == 0) {
                    const s32 value_78 = self->field_78;
                    Object_17* object = pointer<Object_17>(at<s32>(self, -4));
                    const s32 inst = exe::STL_inst(value_78);
                    call(u32(object->field_4), advance(self, -4), {inst, value_78});
                }
                return;
            }
            self->field_246 = 1;
            optionsScreen2 = advance(self, -12);
            if (g_F88A30 == 0 && optionsScreen2->field_252 == 0) {
                exe::OptionsScreen_CommitSettings(optionsScreen2);
                optionsScreen2->field_260 = 0.1f;
                return;
            }
            if (optionsScreen2->field_252 == 0) {
                if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
                    exe::OptionsScreen_CommitSettings(optionsScreen2);
                    optionsScreen2->field_260 = 0.1f;
                    return;
                }
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_saveconfirm);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton9 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton9, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
            else {
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_dlcchanged);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton10 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton10, 0, &string3, 1, kFunction_PromptResult_OptionsApply, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
            }
        }
        string3.destroy();
        characters = string2.characters.get();
        if (!characters) {
            optionsScreen2->field_260 = 0.1f;
            return;
        }
        length2 = string2.length;
    } while (false);
    auto* singleton11 = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters, length2 + 1, 1);
    optionsScreen2->field_260 = 0.1f;
}

// 5F9490
void HudOrderScreen_HideAll(HudOrderScreen* self) {
    callVirtual(self->field_C.get(), 13, {0});
    callVirtual(self->field_10.get(), 13, {0});
    callVirtual(self->field_14.get(), 13, {0});
    callVirtual(self->field_18.get(), 13, {0});
    callVirtual(self->field_1C.get(), 13, {0});
    callVirtual(self->field_20.get(), 13, {0});
    callVirtual(self->field_24.get(), 13, {0});
    callVirtual(self->field_28.get(), 13, {0});
    callVirtual(self->field_2C.get(), 13, {0});
    callVirtual(self->field_30.get(), 13, {0});
    callVirtual(self->field_34.get(), 13, {0});
}

// 5F9580
void HudOrderScreen_TogglePermanentOrder(HudOrderScreen* self) {
    self->permanent = self->permanent == 0;
    const bool result = callVirtual<bool>(g_E188D8.get(), 23 /* IsKindOf */, {6});
    auto* planeSquadron = g_E188D8.get();
    if (result) {
        auto* child_738 = planeSquadron->field_738.get();
        if (self->permanent == 0) {
            callVirtual(child_738, 21, {0});
            return;
        }
        callVirtual(child_738, 21, {1});
        return;
    }
    if (!callVirtual<bool>(planeSquadron, 23 /* IsKindOf */, {24})) return;
    auto* planeSquadron2 = g_E188D8.get();
    auto* child_348 = planeSquadron2->field_348.get();
    if (exe::PlaneSquadron_LeaderIsUncommittedKamikaze(planeSquadron2)) self->permanent = 0;
    if (self->permanent == 0) {
        callVirtual(child_348, 21, {0});
        return;
    }
    callVirtual(child_348, 21, {1});
}

// 5F9820
bool Clock_F88C28AheadOfFixedStep() {
    if (!(g_F88C28 > g_F876A4)) return false;
    return true;
}

// 5F9840
bool HudOrder_CanAttackMove() {
    auto* planeSquadron = g_E188D8.get();
    if (planeSquadron && callVirtual<bool>(planeSquadron, 23 /* IsKindOf */, {6})) {
        const s32 result = callVirtual<s32>(g_E188D8->field_738.get(), 11);
        if (result != 0 && exe::Unit_DirectorFlagsAllow(1, g_E188D8) && callVirtual<bool>(g_E188D8.get(), 91, {kText_attackmove, result})) {
            return true;
        }
    }
    return false;
}

// 5F98F0
bool Unit_WithinFriendlyCaptureRadius(Unit* self) {
    if (callVirtual<bool>(self, 23, {6}) && !callVirtual<bool>(self, 23, {9})) {
        auto* frontEnd = g_E188A8.get();
        const s32 side = self->side;
        auto* child_16C = frontEnd->field_19CC->field_16C.get();
        while (child_16C) {
            auto* entityPose_8 = child_16C->entityPose_8.get();
            if (entityPose_8->field_54 == side) {
                if (entityPose_8->worldValid == 0) frontEnd = exe::EntityPose_RefreshWorld(entityPose_8, frontEnd);
                if (self->poseIsFresh == 0) frontEnd = exe::EntityPose_RefreshWorld(self, frontEnd);
                const float x = self->worldPosition - entityPose_8->field_FC;
                const float x2 = self->field_104 - entityPose_8->field_104;
                const float x3 = float(entityPose_8->field_7A0);
                if (!(x * x + x2 * x2 > x3 * x3)) return true;
            }
            child_16C = child_16C->field_4.get();
        }
    }
    return false;
}

// 5F9B20
void HudOrder_IssueMoveToEntity(FrontEnd* entity, EntityPose* host) {
    if (host->worldValid == 0) exe::EntityPose_RefreshWorld(host, entity);
    Object_26 local{};
    local.field_8 = host->field_FC;
    local.field_C = host->field_100;
    const float x_104 = host->field_104;
    local.field_0 = 0;
    local.field_10 = x_104;
    part<u8>(local.field_0, 1) = 1;
    local.field_4 = 0;
    part<u8>(local.field_0, 0) = 0;
    local.field_2 = 0;
    local.field_14 = 0.0f;
    exe::Entity_IssueCommand(g_E188D8, game::exe::var::ai::moveOrder, &local, 1);
}

// 5F9BB0
void HudOrder_ReleaseAndReturnToBase() {
    exe::UnitInstance_SendRoleTransfer(g_E188D8, 511, 0);
    Object_26 local{};
    local.field_8 = g_F87574;
    local.field_C = g_F87578;
    local.field_10 = g_F8757C;
    local.field_0 = 0;
    local.field_4 = 0;
    part<u8>(local.field_0, 0) = 0;
    local.field_2 = 0;
    local.field_14 = 0.0f;
    exe::Entity_IssueCommand(g_E188D8, game::exe::var::returnToBaseOrder, &local, 1);
    g_E198C4->field_68->field_190 = 1;
}

// 5F9C40
void HudOrder_LeaveOrDisband() {
    const bool isFormationFollower = exe::Unit_IsFormationFollower(g_E188D8);
    auto* planeSquadron = g_E188D8.get();
    Object_26 local{};
    s32 value{};
    if (!isFormationFollower) {
        if (!exe::UnitInstance_IsOccupantOwner(planeSquadron)) return;
        planeSquadron = g_E188D8.get();
        local.field_0 = 0;
        local.field_4 = 0;
        part<u8>(local.field_0, 0) = 0;
        local.field_2 = 0;
        value = game::exe::var::data::data_E08FB8;
    }
    else {
        local.field_0 = 0;
        local.field_4 = 0;
        part<u8>(local.field_0, 0) = 0;
        local.field_2 = 0;
        value = game::exe::var::data::data_E08FB0;
    }
    local.field_8 = g_F87574;
    local.field_C = g_F87578;
    local.field_10 = g_F8757C;
    local.field_14 = 0.0f;
    exe::Entity_IssueCommand(planeSquadron, value, &local, 1);
}

// ---- functions whose arguments come in registers
void enter_5F7C40(Cpu& c) { enterPrivate(c, 2, [&] { return OptionsScreen_ActivateListRow(incoming<OptionsScreen*>(c.ecx), incoming<u32>(c.ebx), incoming<s32>(c.edi), incomingArgument<u32>(c, 0), incomingArgument<GuiListbox*>(c, 1)); }); }
void enter_5F8960(Cpu& c) { enterPrivate(c, 1, [&] { return OptionsScreen_HandleListEvent(incoming<OptionsScreen*>(c.ecx), incoming<u32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_5F9B20(Cpu& c) { enterPrivate(c, 1, [&] { return HudOrder_IssueMoveToEntity(incoming<FrontEnd*>(c.eax), incomingArgument<EntityPose*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_OptionsScreen_ActivateListRow), "auto_menu", "OptionsScreen_ActivateListRow", enter_5F7C40},
    {s32(game::exe::fn::other::BSP_OptionsScreen_HandleListEvent), "auto_menu", "OptionsScreen_HandleListEvent", enter_5F8960},
    {EXE_ROW(fn::hud::BSP_HudOrderScreen_HideAll), "auto_menu", "HudOrderScreen_HideAll", GAME_MEMBER(HudOrderScreen_HideAll)},
    {EXE_ROW(fn::hud::BSP_HudOrderScreen_TogglePermanentOrder), "auto_menu", "HudOrderScreen_TogglePermanentOrder", GAME_MEMBER(HudOrderScreen_TogglePermanentOrder)},
    {EXE_ROW(fn::app::BSP_Clock_F88C28AheadOfFixedStep), "auto_menu", "Clock_F88C28AheadOfFixedStep", GAME_STDCALL(Clock_F88C28AheadOfFixedStep)},
    {EXE_ROW(fn::ai::BSP_HudOrder_CanAttackMove), "auto_menu", "HudOrder_CanAttackMove", GAME_STDCALL(HudOrder_CanAttackMove)},
    {EXE_ROW(fn::unit::withinFriendlyCaptureRadius), "auto_menu", "Unit_WithinFriendlyCaptureRadius", GAME_MEMBER(Unit_WithinFriendlyCaptureRadius)},
    {s32(game::exe::fn::hud::BSP_HudOrder_IssueMoveToEntity), "auto_menu", "HudOrder_IssueMoveToEntity", enter_5F9B20},
    {EXE_ROW(fn::hud::BSP_HudOrder_ReleaseAndReturnToBase), "auto_menu", "HudOrder_ReleaseAndReturnToBase", GAME_STDCALL(HudOrder_ReleaseAndReturnToBase)},
    {EXE_ROW(fn::hud::BSP_HudOrder_LeaveOrDisband), "auto_menu", "HudOrder_LeaveOrDisband", GAME_STDCALL(HudOrder_LeaveOrDisband)},
};
extern "C" const x32::Fn k3a_005F9490 = GAME_MEMBER(HudOrderScreen_HideAll); extern "C" void k3_005F9490(x32::Cpu& c) { k3a_005F9490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F9580 = GAME_MEMBER(HudOrderScreen_TogglePermanentOrder); extern "C" void k3_005F9580(x32::Cpu& c) { k3a_005F9580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F9840 = GAME_STDCALL(HudOrder_CanAttackMove); extern "C" void k3_005F9840(x32::Cpu& c) { k3a_005F9840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F98F0 = GAME_MEMBER(Unit_WithinFriendlyCaptureRadius); extern "C" void k3_005F98F0(x32::Cpu& c) { k3a_005F98F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F9BB0 = GAME_STDCALL(HudOrder_ReleaseAndReturnToBase); extern "C" void k3_005F9BB0(x32::Cpu& c) { k3a_005F9BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F9C40 = GAME_STDCALL(HudOrder_LeaveOrDisband); extern "C" void k3_005F9C40(x32::Cpu& c) { k3a_005F9C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F9820 = GAME_STDCALL(Clock_F88C28AheadOfFixedStep); extern "C" void k3_005F9820(x32::Cpu& c) { k3a_005F9820(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005F9B20 = &::game::xmenu5f7050e::enter_5F9B20; extern "C" void k3_005F9B20(x32::Cpu& c) { k3a_005F9B20(c); }   // K3 direct target (batch 6: adapter of this module)
