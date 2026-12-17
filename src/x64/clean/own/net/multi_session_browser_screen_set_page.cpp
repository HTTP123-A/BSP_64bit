// by hand: fix_network, 15.12.2026; the judge: proven
#include "multi_session_browser_screen_set_page_calls.h"

namespace game::net_multi_session_browser_screen_set_page {
namespace {
// 57A0F0
// to polish: 27 places without a name, block left with break
void MultiSessionBrowserScreen_SetPage(MultiSessionBrowserScreen* self, s32 arg1) {
    exe::InputManager_Update(exe::InputManager_GetSingleton(self), 0);
    self->field_28C = arg1;
    if (self->field_5 == 0 || self->animation == 0) return;
    exe::GuiListbox_SetListener(self->sessionTab, 0);
    callVirtual(self->sessionTab.get(), 24 /* SetActive */, {0});
    callVirtual(self->sessionTab.get(), 13 /* SetVisible */, {0});
    callVirtual(self->field_88.get(), 13, {0});
    g_E19698->field_4 = 0;
    const s32 value_28C = self->field_28C;
    struct { String part; u8 rest[76]; } string_{};
    String& string = string_.part;
    String* string2{};
    if (value_28C == 0) {
        bool leave{};
        u32 value{};
        do {
            callVirtual(g_F8A2FC.get(), 35);
            self->field_268 = 1e+01f;
            leave = false;
            if (self->field_265 == 0) {
                g_E08702 = 0;
                g_E08730 = 0u;
                if (self->field_14 != 0) g_E08730 = 64u;
                if (self->field_10 != 0) g_E08730 |= 1;
                if (self->field_11 != 0) g_E08730 |= 0x10u;
                if (self->field_13 != 0) g_E08730 |= 0x80u;
                if (self->field_12 != 0) g_E08730 |= 0x20u;
            }
            else {
                const s32 selectedSessionIndex = exe::MultiSessionBrowserScreen_GetSelectedSessionIndex(self->sessionTab);
                if (g_E188A8->field_1FE4 != 0) {
                    void* p = &self->field_2A0;
                    if (exe::function_566310(p) != 0u && selectedSessionIndex >= 0 && u32(selectedSessionIndex) < exe::function_566310(p)) {
                        auto* result = exe::function_5663B0(p, selectedSessionIndex);
                        if (result->field_4 == 255) {
                            auto* result2 = exe::function_5663B0(p, selectedSessionIndex);
                            if (result2->field_0) {
                                g_E08702 = 1;
                                auto* result3 = exe::function_5663B0(p, selectedSessionIndex);
                                auto* child_0 = result3->field_0.get();
                                g_E08710 = child_0->field_4;
                                g_E08714 = child_0->field_8;
                                break;
                            }
                        }
                        g_E08702 = 1;
                        break;
                    }
                }
                value = 0u;
                leave = true;
            }
        } while (false);
        if (!leave) {
            callVirtual(g_F8A2FC.get(), 34, {game::exe::var::data::data_E08700});
            value = (1u << 24);
        }
        self->field_270 = 2.5f;
        self->field_274 = -1;
        exe::function_56AC40(&self->field_278);
        if (value >> 24 == 0u || self->field_265 != 0) return;
        exe::FrontEndScreen_MarkVisibleAndRefresh(g_E19698);
        exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* mainMenuCommandBar = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, &string, 1, 0, advance(&string, 8), 1, 0, advance(&string, 16), 1, 0, advance(&string, 24), 1, 0, advance(&string, 32), 1);
        exe::NativeString_DestroyStorage(&string);
        exe::NativeString_DestroyStorage(advance(&string, 8));
        exe::NativeString_DestroyStorage(advance(&string, 16));
        exe::NativeString_DestroyStorage(advance(&string, 24));
        string2 = advance(&string, 32);
    }
    else {
        if (value_28C == 1) {
            do {
                callVirtual(g_F8A2FC.get(), 37);
                if (self->field_265 != 0) {
                    self->field_265 = 0;
                    if (!callVirtual<bool>(g_F8A2FC.get(), 103)) {
                        exe::MultiSessionBrowserScreen_UpdateSelectedRow(self);
                        break;
                    }
                }
                exe::MultiSessionBrowserScreen_BuildRows(self, 6);
            } while (false);
            callVirtual(self->sessionTab.get(), 13 /* SetVisible */, {1});
            exe::GuiListbox_SetListener(self->sessionTab, &self->field_8);
            exe::MultiSessionBrowserScreen_RefreshRowDetails(self);
            callVirtual(self->sessionTab.get(), 24 /* SetActive */, {1});
            callVirtual(self->sessionTab.get(), 16 /* UpdateFrame */, {0});
            callVirtual(self->sessionTab.get(), 24 /* SetActive */, {0});
            if (self->field_50 != 0) {
                callVirtual(self->field_3C.get(), 33, {1});
                return;
            }
            if (self->field_51 != 0) {
                callVirtual(self->field_40.get(), 33, {1});
                return;
            }
            auto* result4 = exe::function_A9AC50(self->sessionTab);
            if (result4->field_8 != 0) {
                exe::MultiSessionBrowserScreen_FocusList(self, self->sessionTab);
                callVirtual(self->field_4C.get(), 13, {0});
                callVirtual(self->sessionTab.get(), 13 /* SetVisible */, {1});
                return;
            }
            callVirtual(self->field_40.get(), 33, {1});
            self->field_51 = 1;
            callVirtual(self->field_4C.get(), 13, {1});
            callVirtual(self->sessionTab.get(), 13 /* SetVisible */, {0});
            return;
        }
        if (value_28C != 2) return;
        self->field_284 = 0.0f;
        exe::MultiSessionBrowserScreen_RefreshRowDetails(self);
        exe::FrontEndScreen_MarkVisibleAndRefresh(g_E19698);
        exe::NativeString_Assign(advance(&string, 72), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 64), game::exe::var::text::globals_back);
        exe::NativeString_Assign(advance(&string, 56), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 48), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 40), s32(game::exe::var::strings::empty));
        auto* mainMenuCommandBar2 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, 0, advance(&string, 40), 1, 0, advance(&string, 48), 1, 0, advance(&string, 56), 1, -93, advance(&string, 64), 2, 0, advance(&string, 72), 1);
        exe::NativeString_DestroyStorage(advance(&string, 40));
        exe::NativeString_DestroyStorage(advance(&string, 48));
        exe::NativeString_DestroyStorage(advance(&string, 56));
        exe::NativeString_DestroyStorage(advance(&string, 64));
        string2 = advance(&string, 72);
    }
    exe::NativeString_DestroyStorage(string2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_SetPage), "net_multi_session_browser_screen_set_page", "MultiSessionBrowserScreen_SetPage", GAME_MEMBER(MultiSessionBrowserScreen_SetPage)},
};
const bool installed = install(rows);
}  // namespace
}
