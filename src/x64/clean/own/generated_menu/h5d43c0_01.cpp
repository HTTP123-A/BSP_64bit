// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h5d43c0_calls.h"

namespace game::h5d43c0 {
namespace {
// 5D43C0
// to polish: block left with break
u8 HudPauseMultiScreen_OnConfirm(HudPauseMultiScreen* self, Object_2* object, HudPauseMultiScreen* hudPauseMultiScreen) {
    String* string6{};
    do {
        auto* characters = object->field_F4.characters.get();
        string6 = &object->field_F4;
        if (!characters) {
            auto* global_E0889C = g_E0889C.get();
            if (global_E0889C) {
                auto* p = global_E0889C + 1;
                u8* p2{};
                for (;;) {
                    p2 = global_E0889C + 1;
                    if (*global_E0889C == 0) break;
                    global_E0889C = p2;
                }
                if (p2 != p) break;
            }
        }
        else {
            auto* global_E0889C2 = g_E0889C.get();
            if (!global_E0889C2) {
                if (string6->length != s32(addressOf(global_E0889C2))) break;
            }
            else if (exe::stricmp(characters, global_E0889C2) != 0) break;
        }
        const s32 togglePauseMenu = exe::Game_TogglePauseMenu(g_E188A8);
        g_E19550 = 0;
        return u8(togglePauseMenu);
    } while (false);
    if (exe::NativeString_EqualsCStringInsensitive(string6, g_E088A8)) {
        return u8(exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 31));
    }
    if (exe::NativeString_EqualsCStringInsensitive(string6, g_E088AC)) {
        g_E19650 = 0;
        return u8(callVirtual<s32>(g_E198B8.get(), 2));
    }
    if (exe::NativeString_EqualsCStringInsensitive(string6, g_E088A4)) {
        exe::HudPauseScreen_BuildHintList(g_E198C4->hudPauseScreen_D8);
        g_E198C4->hudPauseScreen_D8->field_10 = 1;
        exe::HudPauseScreen_ShowPage(g_E198C4->hudPauseScreen_D8, 1, 1);
        callVirtual(self->field_C.get(), 13, {0});
        return u8(callVirtual<s32>(self->page.get(), 13, {0}));
    }
    if (exe::NativeString_EqualsCStringInsensitive(string6, g_E088A0)) {
        return u8(exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 22));
    }
    String string{};
    String string2{};
    String string4{};
    if (exe::NativeString_EqualsCStringInsensitive(string6, g_E088B0)) {
        exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string2, kText_ingame_pause_surrender_yesno);
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton, 4, &string2, 1, kFunction_PromptResult_Surrender, 0, &string4, 0, 0, string.length, string.characters, 1);
        exe::NativeString_DestroyStorage(&string2);
        exe::NativeString_DestroyStorage(&string4);
        return u8(exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0)));
    }
    if (exe::NativeString_EqualsCStringInsensitive(string6, g_E088B4)) {
        auto* game2 = g_E188A8.get();
        exe::Session_RequestPlayerSurrender(&game2->session, game2->localSlot, 0);
        g_E1954A = 0;
        g_E19549 = 1;
        return u8(exe::HudPauseMultiScreen_BuildMenuRows(hudPauseMultiScreen, 5));
    }
    String string3{};
    String string5{};
    s32 result{};
    String* string7{};
    if (!exe::NativeString_EqualsCStringInsensitive(string6, g_E088B8)) {
        result = exe::NativeString_EqualsCStringInsensitive(string6, g_E088BC);
        if (u8(result) == 0) return u8(result);
        exe::NativeString_Assign(&string3, kText_globals_exitprogram);
        if (exe::Game_SessionLocalSideCheck(g_E188A8) && g_E188A8->paused == 0) {
            exe::NativeString_Assign(&string4, kText_globals_willendsession);
            exe::NativeString_Append(&string3, &string4);
            exe::NativeString_DestroyStorage(&string4);
        }
        exe::NativeString_Assign(&string4, kText_globals_areyousureexit);
        exe::NativeString_Append(&string3, &string4);
        exe::NativeString_DestroyStorage(&string4);
        exe::NativeString_Assign(&string5, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton2, 6, &string3, 1, kFunction_PromptResult_SetQuitFlag, 0, &string5, 0, 0, string.length, string.characters, 1);
        exe::NativeString_DestroyStorage(&string5);
        exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
        string7 = &string3;
    }
    else {
        exe::NativeString_Assign(&string2, kText_globals_quit);
        if (exe::Game_SessionLocalSideCheck(g_E188A8) && g_E188A8->paused == 0) {
            exe::NativeString_Assign(&string4, kText_globals_willendsession_);
            exe::NativeString_Append(&string2, &string4);
            exe::NativeString_DestroyStorage(&string4);
        }
        exe::NativeString_Assign(&string4, kText_globals_areyousurequit);
        exe::NativeString_Append(&string2, &string4);
        exe::NativeString_DestroyStorage(&string4);
        exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton3, 4, &string2, 1, kFunction_PromptResult_LeaveMultiMenu, 0, &string4, 0, 0, string.length, string.characters, 1);
        exe::NativeString_DestroyStorage(&string4);
        exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
        string7 = &string2;
    }
    result = exe::NativeString_DestroyStorage(string7);
    return u8(result);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseMultiScreen_OnConfirm), "auto_menu", "HudPauseMultiScreen_OnConfirm", GAME_MEMBER(HudPauseMultiScreen_OnConfirm)},
};
const bool installed = install(rows);
}  // namespace
}
