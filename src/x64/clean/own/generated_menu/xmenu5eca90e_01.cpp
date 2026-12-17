// xmenu5eca90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5eca90e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5eca90e {
namespace {
// 5ECA90
void MultiModeSelectorScreen_GoBack(MultiModeSelectorScreen* self, s32 extra) {
    if (self->field_E0 == 0) {
        auto* frontEnd = g_E188A8.get();
        if (frontEnd->field_218C == 0) {
            exe::MultiMenu_PopRequestInterface(g_E198B4);
            g_E19614 = 0;
            return;
        }
        frontEnd->field_218C = 0;
        exe::MultiMainMenu_RefreshOnlineState(g_E198B4->multiMainMenu_40, extra);
        g_E19614 = 0;
        return;
    }
    if (self->field_F8 != 3) return;
    callVirtual(self->field_1C.get(), 13, {0});
    self->field_E0 = 0;
    callVirtual(self->guiWidget_A8.get(), 24 /* SetActive */, {0});
    callVirtual(self->guiWidget_20.get(), 24 /* SetActive */, {1});
    exe::GuiWidget_SetListenerFields(self->guiWidget_20, &self->field_C, 0);
    exe::GuiListbox_SetListener(self->guiWidget_20, &self->field_8);
    exe::GuiWidget_SetListenerFields(self->guiWidget_A8, 0, 0);
    auto* guiWidget_A8 = self->guiWidget_A8.get();
    exe::GuiListbox_SetListener(guiWidget_A8, 0);
    exe::InputManager_Update(exe::InputManager_GetSingleton(guiWidget_A8), 0);
}

// 5ECB70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_5ECB70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    word8 = edi;
    edi = arg1;
    eax = esi + 0x14;
    wordC = eax;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::menu::MultiModeSelectorScreen_CollectChildren + 0x13);
    ecx = esi + 0x18;
    wordC = ecx;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::menu::MultiModeSelectorScreen_CollectChildren + 0x1E);
    esi += 0x1Cu;
    wordC = esi;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::menu::MultiModeSelectorScreen_CollectChildren + 0x29);
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}


// 5ECBA0
void MultiModeSelectorScreen_StepOption(MultiModeSelectorScreen* self, s32 arg1) {
    s32 local{};
    local = arg1;
    const s32 local2 = local;
    if (local2 != 0) {
        const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiWidget_A8);
        if (selectedIndex != -1) {
            switch (selectedIndex) {
            case 0: {
                self->field_E4 = self->field_E4 + (local2 > 0) * 2 - 1;
                const s32 value_E4 = self->field_E4;
                if (value_E4 <= 8) {
                    if (value_E4 < 2) self->field_E4 = 2;
                }
                else {
                    self->field_E4 = 8;
                }
                const s32 value_E42 = self->field_E4;
                if (self->field_E8 >= value_E42) {
                    self->field_E8 = value_E42 - 1;
                    exe::MultiModeSelectorScreen_RefreshServerInfo(self);
                    return;
                }
                break;
            }
            case 1: {
                self->field_E8 = self->field_E8 + (local2 > 0) * 2 - 1;
                const s32 value_E8 = self->field_E8;
                const s32 value_E43 = self->field_E4;
                if (value_E8 >= value_E43) {
                    self->field_E8 = value_E43 - 1;
                    exe::MultiModeSelectorScreen_RefreshServerInfo(self);
                    return;
                }
                if (value_E8 < 0) {
                    self->field_E8 = 0;
                    exe::MultiModeSelectorScreen_RefreshServerInfo(self);
                    return;
                }
                break;
            }
            case 2: {
                self->field_F0 = self->field_F0 + (local2 > 0) * 2 - 1;
                const s32 value = exe::SessionFilter_ReadRankSetting(&g_E188A8->field_650) - 1;
                const s32 value_EC = self->field_EC;
                auto* p = &self->field_EC;
                local = value;
                auto* p2 = value_EC < value ? p : &local;
                const s32 value_F0 = self->field_F0;
                if (value_F0 > *p2) {
                    const s32 value2 = exe::SessionFilter_ReadRankSetting(&g_E188A8->field_650) - 1;
                    const s32 p3 = *p;
                    local = value2;
                    if (p3 >= value2) p = &local;
                    self->field_F0 = *p;
                    exe::MultiModeSelectorScreen_RefreshServerInfo(self);
                    return;
                }
                if (value_F0 < 0) {
                    self->field_F0 = 0;
                    exe::MultiModeSelectorScreen_RefreshServerInfo(self);
                    return;
                }
                break;
            }
            case 3: {
                self->field_EC = self->field_EC + (local2 > 0) * 2 - 1;
                const s32 value_EC2 = self->field_EC;
                if (value_EC2 > 19) {
                    self->field_EC = 19;
                    exe::MultiModeSelectorScreen_RefreshServerInfo(self);
                    return;
                }
                const s32 value_F02 = self->field_F0;
                if (value_EC2 < value_F02) self->field_EC = value_F02;
                break;
            }
            }
            exe::MultiModeSelectorScreen_RefreshServerInfo(self);
        }
    }
}

// 5ECD80
// to polish: 51 places without a name
u8 MultiModeSelectorScreen_Update(MultiModeSelectorScreen* self, float x1) {
    s32 value_4 = g_E198AC->field_60->field_4;
    struct { String part; u8 rest[64]; } string_{};
    String& string = string_.part;
    if (u8(value_4) == 0) {
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75) && !exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) {
            return u8(addressOf(exe::MultiModeSelectorScreen_GoBack(self)));
        }
        if (self->field_E0 == 0) {
            exe::GuiScroller_Update(&self->field_3C, 1);
            exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 24), kText_globals_back);
            const s32 value = self->field_96 != 0 ? kText_globals_scroll_menu : s32(game::exe::var::strings::empty);
            exe::NativeString_Assign(advance(&string, 16), value);
            exe::NativeString_Assign(advance(&string, 8), kText_globals_navigate);
            const u32 assign = exe::NativeString_Assign(&string, kText_globals_select);
            const u32 value2 = (assign & 0xFFFFFF00u) | self->field_96;
            const u32 value3 = (((value2 & 0xFFFFFF00u) | u8(-u8(value2))) & 0xFFFFFF00u) | u8(u8(value2) != 0 ? -1 : 0);
            const s32 value4 = value3 & 0xFFFFFFB2u;
            auto* mainMenuCommandBar = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string, 0, -77, advance(&string, 8), 1, value4, advance(&string, 16), 1, -93, advance(&string, 24), 2, 0, advance(&string, 32), 1);
            string.destroy();
            advance(&string, 8)->destroy();
            advance(&string, 16)->destroy();
            advance(&string, 24)->destroy();
            advance(&string, 32)->destroy();
        }
        else {
            if (exe::GuiListbox_GetSelectedIndex(self->guiWidget_A8) == -1 && self->field_F8 == 3) {
                exe::GuiListbox_SelectIndex(self->guiWidget_A8, 0);
                callVirtual(self->guiWidget_A8.get(), 24 /* SetActive */, {1});
                self->guiWidget_A8->field_77 = 0;
                callVirtual(self->guiWidget_A8.get(), 13 /* SetVisible */, {1});
            }
            if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 76)) {
                if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77)) {
                    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) exe::MultiModeSelectorScreen_RefreshMapList(self);
                }
                else {
                    exe::MultiModeSelectorScreen_StepOption(self, 1);
                }
            }
            else {
                exe::MultiModeSelectorScreen_StepOption(self, -1);
            }
            if (self->field_F8 == 3) {
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 8), kText_globals_back);
                exe::NativeString_Assign(advance(&string, 16), kText_globals_change);
                exe::NativeString_Assign(advance(&string, 24), kText_globals_navigate);
                exe::NativeString_Assign(advance(&string, 32), kText_FE_create);
                auto* mainMenuCommandBar2 = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, -94, advance(&string, 32), 0, -77, advance(&string, 24), 1, -81, advance(&string, 16), 1, -93, advance(&string, 8), 2, 0, &string, 1);
                advance(&string, 32)->destroy();
                advance(&string, 24)->destroy();
                advance(&string, 16)->destroy();
                advance(&string, 8)->destroy();
                string.destroy();
            }
            const s32 value_F8 = self->field_F8;
            if (value_F8 == 0 || value_F8 == 1 || value_F8 == 2) self->field_FC -= x1;
            if (value_F8 == 1 && 0.0f > self->field_FC) {
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 8), kText_globals_back);
                exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
                auto* mainMenuCommandBar3 = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar3, 0, advance(&string, 32), 0, 0, advance(&string, 24), 1, 0, advance(&string, 16), 1, -93, advance(&string, 8), 2, 0, &string, 1);
                exe::NativeString_DestroyStorage(advance(&string, 32));
                exe::NativeString_DestroyStorage(advance(&string, 24));
                exe::NativeString_DestroyStorage(advance(&string, 16));
                exe::NativeString_DestroyStorage(advance(&string, 8));
                exe::NativeString_DestroyStorage(&string);
            }
            if (self->field_F8 == 0) exe::MultiModeSelector_BeginJoin(self);
            if (self->field_F8 == 1) {
                if (!callVirtual<bool>(g_F8A2FC.get(), 96)) {
                    value_4 = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75);
                    if (u8(value_4) == 0 || !(0.0f > self->field_FC)) return u8(value_4);
                    exe::MultiMenu_LeaveToMainInterface(g_E198B4);
                    callVirtual(g_F8A2FC.get(), 92, {0});
                    exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
                    self->field_F8 = 3;
                }
                else {
                    self->field_F8 = 2;
                }
            }
            if (self->field_F8 == 2) {
                const s32 result = exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 20);
                self->field_F8 = 3;
                return u8(result);
            }
            auto* guiWidget_B0 = self->guiWidget_B0.get();
            string.length = bitsOf(self->guiWidget_A8->firstPair);
            exe::GuiWidget_GetResolvedPosition(guiWidget_B0, advance(&string, 44));
            auto* guiWidget_B02 = self->guiWidget_B0.get();
            at<float>(&string, 32) = at<float>(&string, 44);
            at<float>(&string, 36) = floatOf(string.length);
            at<float>(&string, 40) = at<float>(&string, 52);
            exe::GuiWidget_SetResolvedPosition(guiWidget_B02, advance(&string, 32));
            auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->field_B4.guiWidget_0, advance(&string, 32));
            const float x = resolvedPosition->x;
            auto* guiWidget_0 = self->field_B4.guiWidget_0.get();
            at<float>(&string, 44) = x;
            at<float>(&string, 48) = resolvedPosition->y;
            const float z = resolvedPosition->z;
            at<float>(&string, 56) = x;
            at<float>(&string, 52) = z;
            at<float>(&string, 60) = floatOf(string.length);
            at<float>(&string, 64) = z;
            exe::GuiWidget_SetResolvedPosition(guiWidget_0, advance(&string, 56));
            exe::MultiModeSelectorScreen_RefreshServerInfo(self);
        }
        value_4 = exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 8);
    }
    return u8(value_4);
}

// 5ED450
// to polish: 7 places without a name
u8* MultiModeSelectorScreen_HandleGuiEvent(MultiModeSelectorScreen* self, GuiWidget* guiWidget) {
    auto* result = callVirtual<u8*>(guiWidget, 23 /* GetTypeId */);
    if (result != pointer<u8>(0x3)) {
        if (self->field_D4 == 0) {
            if (guiWidget == self->guiWidget_28.get()) {
                exe::GuiScroller_SetAutoScroll(&self->field_30, 2, s32(floatBits(0.004f)), 1);
            }
            else if (guiWidget == self->guiWidget_24.get()) {
                exe::GuiScroller_SetAutoScroll(&self->field_30, 1, s32(floatBits(0.004f)), 1);
            }
            else if (guiWidget == self->guiWidget_90.get()) exe::GuiScroller_BeginThumbDrag(&self->field_30);
        }
        else if (guiWidget == self->guiWidget_A4.get()) {
            exe::MultiModeSelectorScreen_StepOption(advance(self, -12), -1);
        }
        else {
            if (guiWidget != self->guiWidget_A8.get()) return result;
            exe::MultiModeSelectorScreen_StepOption(advance(self, -12), 1);
        }
        if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) == 6) return callVirtual<u8*>(guiWidget, 34, {2, 0, 1.0f});
        auto* result2 = callVirtual<u8*>(guiWidget, 23 /* GetTypeId */);
        if (result2 != pointer<u8>(0x12)) return result2;
        auto* result3 = callVirtual<u8*>(guiWidget, 33, {2});
        return result3;
    }
    auto* child_F0 = guiWidget->field_F0.get();
    if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E19618);
    if (*child_F0 == 162) {
        if (self->field_D4 == 0) {
            return call<u8*>(u32(at<s32>(pointer<u8>(at<s32>(self, -4)), 4)), advance(self, -4), {guiWidget, self->field_14});
        }
        return exe::MultiModeSelectorScreen_RefreshMapList(advance(self, -12));
    }
    auto* child_F02 = guiWidget->field_F0.get();
    if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E19618);
    if (*child_F02 == 163) return exe::MultiModeSelectorScreen_GoBack(advance(self, -12));
    auto* object = &self->field_B4;
    s32 value = 0;
    for (;;) {
        if (guiWidget == object->guiWidget_0.get()) child_F02 = exe::GuiListbox_SelectIndex(self->guiListbox_9C, value);
        ++value;
        object = advance(object, 4);
        if (value >= 4) return child_F02;
    }
}

// 5ED5D0
void HudObjectivesScreen_SetExpanded(HudObjectivesScreen* self, s32 expanded) {
    if (self->field_C == 0) {
        self->field_70 = u8(expanded);
        callVirtual(self->guiWidget_34.get(), 24 /* SetActive */, {expanded});
        if (self->field_70 == 0) {
            if (!exe::function_6529E0(g_E198C4->field_BC)) exe::InGameInterface_CollapseOverlays(g_E198C4, 0, 1);
        }
        else {
            exe::FrontEndScreens_SetLevel3Set(57, 0);
            exe::GameInputContexts_PushLevel(g_E188A8, 20, 14, 0);
            exe::HudCounters_HideAllA6(g_E198C4->hudCounters_C8);
        }
        if (u8(expanded) == 0) exe::HudCounters_RestoreHiddenA6(g_E198C4->hudCounters_C8);
    }
}

// 5EDF30
void HudObjectivesScreen_Destruct(HudObjectivesScreen* self) {
    self->vtable = kTable_HudObjectivesScreen;
    self->field_8 = kTable_HudObjectivesScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiWidget_10);
    const s32 value_54 = self->field_54;
    if (value_54 != 0) exe::free(value_54);
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    const s32 value_44 = self->field_44;
    if (value_44 != 0) exe::free(value_44);
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_8 = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 5EE010
void HudObjectivesScreen_Register(HudObjectivesScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_objectives));
    self->guiWidget_10.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    self->field_64 = 0;
    self->field_60 = 0;
    self->field_C = 0;
}

// 5EE120
void function_5EE120() {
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

// 5EEA00
void HudObjectivesScreen_Enter(HudObjectivesScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Open_Group));
    self->guiWidget_14.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_10, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_obj_main_Icon));
    self->guiWidget_18.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_obj_text_top_Icon));
    self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_obj_scale_Icon));
    self->guiWidget_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_obj_text_bottom_Icon));
    self->guiWidget_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PrimaryNumbers_Text));
    self->guiWidget_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_SecondaryNumbers_Text));
    self->guiWidget_30.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ObjectiveNumbers_Listbox));
    self->guiWidget_34.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1));
    string.destroy();
    auto* guiWidget_34 = self->guiWidget_34.get();
    guiWidget_34->field_12C = 0.0f;
    guiWidget_34->field_130 = 1e+03f;
    guiWidget_34->field_134 = 0.0f;
    exe::GuiListbox_SetInputFilter(self->guiWidget_34, kFunction_FrontEnd_ReadActions_F1_F2_4A);
    exe::GuiListbox_SetListener(self->guiWidget_34, &self->field_8);
    string.construct(pointer<char>(kText_ObjectiveNumbersTemplate_Text));
    self->guiWidget_38.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_KisPocset_Icon));
    self->guiWidget_3C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_34, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_SelectedObjective_Text));
    self->guiWidget_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string2, 1));
    string2.destroy();
    self->field_6C = 0;
    self->field_68 = 0;
    self->field_70 = 0;
    exe::HudObjectivesScreen_SetExpanded(self, 0);
    exe::HudObjectivesScreen_RefreshRows(self);
}

// 5EF600
s32 OptionsScreen_OnFocus(Object_20* object, s32 arg2) {
    const s32 result = callVirtual<s32>(object, 23);
    if (result == 2) return result;
    if (callVirtual<s32>(object, 23) == 3) {
        const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
        return callVirtual<s32>(object, 19, {x});
    }
    const s32 result2 = callVirtual<s32>(object, 23);
    if (result2 != 6) return result2;
    const s32 result3 = callVirtual<s32>(object, 34, {u8(arg2) != 0, 0, 1.0f});
    return result3;
}

// 5EF8D0
s32 OptionsScreen_RefreshFocus(Object_21* object) {
    const s32 result = callVirtual<s32>(object, 23);
    if (result == 2) return result;
    if (callVirtual<s32>(object, 23) == 3) {
        const float x = object->field_D4 == 0 ? 1.0f : 0.5f;
        return callVirtual<s32>(object, 19, {x});
    }
    const s32 result2 = callVirtual<s32>(object, 23);
    if (result2 != 6) return result2;
    const s32 result3 = callVirtual<s32>(object, 34, {object->field_D4 != 0, 0, 1.0f});
    return result3;
}

// ---- functions whose arguments come in registers
void enter_5ECA90(Cpu& c) { enterPrivate(c, 0, [&] { return MultiModeSelectorScreen_GoBack(incoming<MultiModeSelectorScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_MultiModeSelectorScreen_GoBack), "auto_menu", "MultiModeSelectorScreen_GoBack", enter_5ECA90},
    {EXE_ROW(fn::menu::MultiModeSelectorScreen_CollectChildren), "auto_menu", "MultiModeSelectorScreen_CollectChildren", enter_5ECB70},
    {EXE_ROW(fn::other::BSP_MultiModeSelectorScreen_StepOption), "auto_menu", "MultiModeSelectorScreen_StepOption", GAME_MEMBER(MultiModeSelectorScreen_StepOption)},
    {EXE_ROW(fn::menu::MultiModeSelectorScreen_Update), "auto_menu", "MultiModeSelectorScreen_Update", GAME_MEMBER(MultiModeSelectorScreen_Update)},
    {EXE_ROW(fn::menu::MultiModeSelectorScreen_HandleGuiEvent), "auto_menu", "MultiModeSelectorScreen_HandleGuiEvent", GAME_MEMBER(MultiModeSelectorScreen_HandleGuiEvent)},
    {EXE_ROW(fn::hudObjectivesScreen::setExpanded), "auto_menu", "HudObjectivesScreen_SetExpanded", GAME_MEMBER(HudObjectivesScreen_SetExpanded)},
    {EXE_ROW(fn::script::BSP_HudObjectivesScreen_Destruct), "auto_menu", "HudObjectivesScreen_Destruct", GAME_MEMBER(HudObjectivesScreen_Destruct)},
    {EXE_ROW(fn::menu::HudObjectivesScreen_Register), "auto_menu", "HudObjectivesScreen_Register", GAME_MEMBER(HudObjectivesScreen_Register)},
    {EXE_ROW(fn::menu::function_5EE120), "auto_menu", "function_5EE120", GAME_STDCALL(function_5EE120)},
    {EXE_ROW(fn::menu::HudObjectivesScreen_Enter), "auto_menu", "HudObjectivesScreen_Enter", GAME_MEMBER(HudObjectivesScreen_Enter)},
    {EXE_ROW(fn::menu::OptionsScreen_OnFocus), "auto_menu", "OptionsScreen_OnFocus", GAME_STDCALL(OptionsScreen_OnFocus)},
    {EXE_ROW(fn::menu::OptionsScreen_RefreshFocus), "auto_menu", "OptionsScreen_RefreshFocus", GAME_STDCALL(OptionsScreen_RefreshFocus)},
};
extern "C" const x32::Fn k3a_005ED5D0 = GAME_MEMBER(HudObjectivesScreen_SetExpanded); extern "C" void k3_005ED5D0(x32::Cpu& c) { k3a_005ED5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005ECBA0 = GAME_MEMBER(MultiModeSelectorScreen_StepOption); extern "C" void k3_005ECBA0(x32::Cpu& c) { k3a_005ECBA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005ECA90 = &::game::xmenu5eca90e::enter_5ECA90; extern "C" void k3_005ECA90(x32::Cpu& c) { k3a_005ECA90(c); }   // K3 direct target (batch 6: adapter of this module)
