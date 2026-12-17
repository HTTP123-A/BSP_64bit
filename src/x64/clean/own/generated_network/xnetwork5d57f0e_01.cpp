// xnetwork5d57f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d57f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5d57f0e {
namespace {
// 5D57F0
void PromptResult_AcceptSlotSwap(PromptResult* self, s32 extra) {
    const s32 global_E08960 = g_E08960;
    const s32 global_E0895C = g_E0895C;
    auto* game2 = g_E188A8.get();
    if (self == pointer<PromptResult>(0x1)) {
        exe::Session_SwapSlotAccept(&game2->session, global_E0895C, global_E08960);
        if (g_E198AC) {
            auto* menuManager = g_E198B4.get();
            if (menuManager && exe::MenuManager_HasScreen(menuManager, 11, 0)) {
                exe::TacticalLibraryScreen_Leave(g_E198AC->tacticalLibraryScreen_70, extra);
            }
        }
    }
    else {
        exe::Session_SwapSlotRefuse(&game2->session, global_E0895C, global_E08960);
    }
    g_E0895C = -1;
}

// 5D5870
// to polish: 3 places without a name
void MultiGameLobbyScreen_SetEditable(MultiGameLobbyScreen* self, u32 arg1) {
    if (g_E188A8->sessionMode != 1) arg1 &= 0xFFFFFF00u;
    callVirtual(pointer<void>(at<s32>(self, 24)), 13, {arg1});
    callVirtual(self->field_228.get(), 24, {arg1});
    if (u8(arg1) == 0) return;
    callVirtual(self->field_94.get(), 24, {0});
    callVirtual(self->field_A8.get(), 24, {0});
    auto* object = &self->field_284;
    auto* object2 = pointer<Object_11>(game::exe::var::data::data_E1955C);
    do {
        object->field_0 = object2->field_0;
        object2 = advance(object2, 4);
        object = advance(object, 4);
    } while (s32(addressOf(object2)) < s32(game::exe::var::data::data_E19594));
    self->field_2BC = g_E188A8->field_60C;
    self->field_2F8 = self->field_2F0;
    self->field_2FC = self->field_2F4;
    auto* guiScroller = &self->field_30;
    exe::GuiScroller_SetScrollRange(guiScroller, 0);
    exe::GuiScroller_AttachContent(guiScroller, 0);
}

// 5D5930
s32 MultiGameLobbyScreen_FindSettingRow(MultiGameLobbyScreen* self, s32 key) {
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_2E4 = self->field_2E4.get();
        if (!child_2E4) return 0;
        const u32 value3 = (self->field_2E8 - s32(addressOf(child_2E4))) / 36;
        if (value >= value3) return 0;
        auto* child_2E42 = self->field_2E4.get();
        auto* child_2E43 = self->field_2E4.get();
        if (at<s32>(child_2E43, value2) == key) break;
        ++value;
        value2 += 36;
    }
    auto* object = &self->field_2E4->items_4[s32(value)];
    const s32 value_4 = object->field_4;
    if (value_4 == 0) return 0;
    return object->field_8 - value_4 >> 3;
}

// 5D5D50
// to polish: block left with break
void MultiGameLobbyScreen_OnActivate(MultiGameLobbyScreen* self, GuiWidget* guiWidget) {
    if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) != 2) {
        if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) == 3) {
            const float x = guiWidget->hovered == 0 ? 1.0f : 0.5f;
            callVirtual(guiWidget, 19 /* SetAlpha */, {x});
            return;
        }
        if (addressOf(guiWidget) != u32(at<s32>(self, 20)) && guiWidget != self->guiWidget_80.get() && addressOf(guiWidget) != u32(at<s32>(self, 28)) && guiWidget != self->guiWidget_144.get()) {
            do {
                GuiScroller* guiScroller{};
                if (guiWidget != self->guiWidget_90.get() && guiWidget != self->guiWidget_8C.get()) {
                    if (guiWidget == self->guiWidget_84.get()) {
                        exe::GuiScroller_EndThumbDrag(&self->field_24);
                        break;
                    }
                    if (guiWidget != self->guiWidget_130.get() && guiWidget != self->guiWidget_12C.get()) {
                        if (guiWidget == self->guiWidget_148.get()) {
                            exe::GuiScroller_EndThumbDrag(&self->field_14C);
                            break;
                        }
                        if (guiWidget != self->guiWidget_B0.get() && guiWidget != self->guiWidget_AC.get()) {
                            if (guiWidget == self->guiWidget_BC.get()) {
                                exe::GuiScroller_EndThumbDrag(&self->field_C0);
                                break;
                            }
                            if (exe::MultiGameLobby_IsSettingsOpen(advance(self, -12))) {
                                if (guiWidget != self->guiWidget_214.get() && guiWidget != self->guiWidget_218.get()) return;
                                break;
                            }
                            if (guiWidget != self->guiWidget_138.get() && guiWidget != self->guiWidget_13C.get() && guiWidget != self->guiWidget_140.get()) {
                                break;
                            }
                            if (g_E198B4->field_54->field_8C != 0) {
                                auto* guiWidget_13C = self->guiWidget_13C.get();
                                const bool yes = guiWidget_13C->hovered != 0 || self->guiWidget_140->hovered != 0;
                                const s32 value = u16(u16(yes ? -1 : 0) + 2);
                                callVirtual(guiWidget_13C, 34, {value, 0, 1.0f});
                                callVirtual(self->guiWidget_140.get(), 34, {value, 0, 1.0f});
                                auto* guiWidget_138 = self->guiWidget_138.get();
                                callVirtual(guiWidget_138, 34, {guiWidget_138->hovered != 0, 0, 1.0f});
                                return;
                            }
                            s32 value2{};
                            if (self->guiWidget_13C->hovered == 0 && self->guiWidget_140->hovered == 0) {
                                value2 = 0;
                            }
                            else {
                                value2 = 1;
                            }
                            const bool yes2 = u8(value2) != 0;
                            callVirtual(self->guiWidget_13C.get(), 34, {yes2, 0, 1.0f});
                            callVirtual(self->guiWidget_140.get(), 34, {yes2, 0, 1.0f});
                            auto* guiWidget_1382 = self->guiWidget_138.get();
                            callVirtual(guiWidget_1382, 34, {(guiWidget_1382->hovered != 0 ? -1 : 0) + 2, 0, 1.0f});
                            return;
                        }
                        guiScroller = &self->field_C0;
                    }
                    else {
                        guiScroller = &self->field_14C;
                    }
                }
                else {
                    guiScroller = &self->field_24;
                }
                exe::GuiScroller_SetAutoScroll(guiScroller, 0, 0, 0);
            } while (false);
            if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) == 6) {
                callVirtual(guiWidget, 34, {guiWidget->hovered != 0, 0, 1.0f});
                return;
            }
            if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) != 18) return;
            callVirtual(guiWidget, 33, {guiWidget->hovered != 0});
        }
    }
}

// 5D6060
// to polish: block left with break
void MultiGameLobbyScreen_OnFocus(MultiGameLobbyScreen* self, GuiWidget* guiWidget, s32 arg2) {
    if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) != 2) {
        if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) == 3) {
            const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
            callVirtual(guiWidget, 19 /* SetAlpha */, {x});
            return;
        }
        if (guiWidget != self->guiWidget_98.get() && addressOf(guiWidget) != u32(at<s32>(self, 20)) && guiWidget != self->guiWidget_80.get() && addressOf(guiWidget) != u32(at<s32>(self, 28)) && guiWidget != self->guiWidget_144.get()) {
            do {
                bool yes{};
                if (guiWidget == self->guiWidget_84.get()) {
                    yes = self->field_6C != 0;
                }
                else if (guiWidget == self->guiWidget_148.get()) {
                    yes = self->field_194 != 0;
                }
                else {
                    if (!exe::MultiGameLobby_IsSettingsOpen(advance(self, -12))) {
                        auto* guiWidget_138 = self->guiWidget_138.get();
                        if (guiWidget != guiWidget_138 && guiWidget != self->guiWidget_13C.get() && guiWidget != self->guiWidget_140.get()) break;
                        if (u8(arg2) != 0) {
                            if (guiWidget == guiWidget_138) {
                                callVirtual(guiWidget_138, 34, {1, 0, 1.0f});
                                return;
                            }
                            callVirtual(self->guiWidget_13C.get(), 34, {1, 0, 1.0f});
                            callVirtual(self->guiWidget_140.get(), 34, {1, 0, 1.0f});
                            return;
                        }
                        auto* guiWidget_1382 = self->guiWidget_138.get();
                        if (g_E198B4->field_54->field_8C == 0) {
                            callVirtual(guiWidget_1382, 34, {2, 0, 1.0f});
                            callVirtual(self->guiWidget_13C.get(), 34, {0, 0, 1.0f});
                            callVirtual(self->guiWidget_140.get(), 34, {0, 0, 1.0f});
                            return;
                        }
                        callVirtual(guiWidget_1382, 34, {0, 0, 1.0f});
                        callVirtual(self->guiWidget_13C.get(), 34, {2, 0, 1.0f});
                        callVirtual(self->guiWidget_140.get(), 34, {2, 0, 1.0f});
                        return;
                    }
                    if (guiWidget == self->guiWidget_214.get()) break;
                    yes = guiWidget != self->guiWidget_218.get();
                }
                if (yes) return;
            } while (false);
            if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) == 6) {
                callVirtual(guiWidget, 34, {u8(arg2) != 0, 0, 1.0f});
                return;
            }
            if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) != 18) return;
            callVirtual(guiWidget, 33, {u8(arg2) != 0});
        }
    }
}

// 5D62B0
void MultiGameLobby_ApplySettings() {
    const u32 global_E19564 = g_E19564;
    exe::Game_SetGameMode(g_E188A8, global_E19564 <= 3u ? g_E19568 : global_E19564, 0);
    auto* object = &g_E188A8->field_2020;
    auto* object2 = pointer<Object_16>(game::exe::var::data::data_E1955C);
    do {
        object->field_0 = object2->field_0;
        object2 = advance(object2, 4);
        object = advance(object, 4);
    } while (s32(addressOf(object2)) < s32(game::exe::var::data::data_E19594));
    exe::Session_BroadcastMultiSettings(&g_E188A8->session, game::exe::var::data::data_E1955C);
    exe::Session_BroadcastSceneIndex(&g_E188A8->session);
    auto* game2 = g_E188A8.get();
    if (game2->mission) exe::Session_BroadcastSubScene(&game2->session, game::exe::var::data::data_E195C4, game2->mission->field_1098);
}

// 5D63A0
Object_3* MultiGameLobby_SelectedPlayerSlot(MultiGameLobby* self) {
    s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8);
    auto* object = &g_E188A8->field_748;
    s32 value = 0;
    for (;;) {
        if (object->field_8 != 0) {
            if (selectedIndex == 0) return object;
            --selectedIndex;
        }
        ++value;
        object = advance(object, 280);
        if (value >= 8) return nullptr;
    }
}

// 5D67E0
void MultiGameLobby_SetFocus(MultiGameLobby* self, Object_19* object) {
    auto* child_1C = self->field_1C.get();
    if (child_1C != object) {
        if (child_1C == self->field_A4.get()) self->field_AC = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8);
        exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
        auto* child_1C2 = self->field_1C.get();
        if (child_1C2) callVirtual(child_1C2, 33, {0});
        self->field_1C.address = addressOf(object);
        if (object) callVirtual(object, 33, {1});
        auto* child_1C3 = self->field_1C.get();
        auto* child_150 = self->field_150.get();
        auto* child_C4 = self->field_C4.get();
        self->field_1B1 = child_1C3 == child_150;
        self->field_125 = child_1C3 == child_C4;
        const bool yes = child_1C3 != child_150 && child_1C3 != child_C4;
        self->field_89 = yes;
        auto* child_A4 = self->field_A4.get();
        child_A4->field_78 = child_1C3 != child_A4;
        if (self->field_228->field_85 == 0) {
            if (self->field_1C.get() == self->field_A4.get()) {
                auto* guiListbox_A8 = self->guiListbox_A8.get();
                exe::GuiListbox_SelectIndex(guiListbox_A8, self->field_AC);
                self->field_2D0 += 1e+02f;
                exe::GuiListbox_ClearOtherTwo(guiListbox_A8, self->guiListbox_94, self->guiListbox_A8);
            }
            else {
                exe::GuiListbox_Clear(self->guiListbox_94);
                exe::GuiListbox_Clear(self->guiListbox_A8);
            }
        }
    }
}

// 5D6BA0
// to polish: 2 places without a name
bool MultiGameLobby_SlotsMeetContentMasks(MultiGameLobby* self) {
    auto* singleton = exe::ProfileHintsOwner_GetSingleton(self);
    if (singleton->field_8 == 0) {
        auto* game2 = g_E188A8.get();
        auto* object = as<Object_24>(advance(&game2->field_748, 9));
        s32 value = 0;
        do {
            if (at<u8>(object, -1) != 0 && object->field_0 == 0) {
                const u32 value_2060 = game2->field_2060;
                const u32 value_2064 = game2->field_2064;
                const u32 value2 = object->field_CB & value_2064;
                if ((object->field_C7 & value_2060) != value_2060 || value2 != value_2064) return false;
            }
            ++value;
            object = advance(object, 280);
        } while (value < 8);
    }
    return true;
}

// 5D6C10
void MultiGameLobbyScreen_RefreshMapAvailabilityIcon(MultiGameLobbyScreen* self) {
    Ref<Object_26> local{};
    local.address = 0;
    Object_25 local2{};
    local2.field_0 = 0.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 1.0f;
    local2.field_C = 1.0f;
    exe::TacticalLibrary_CountAvailableMapsForSide(g_E198AC->tacticalLibraryScreen_70, &local, &local2);
    auto* local3 = local.get();
    if (local3) {
        exe::GUI_SetStateTextureAndUV(self->gui_2C, 0, local3, &local2);
        local3 = local.get();
    }
    if (local3 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local3, 4)}) == 0) callVirtual(local3, 0);
}

// 5D6CD0
void Session_DismissLoadPrompt(Session* self) {
    g_E08958 = -1;
    exe::MenuPromptScreen_DismissSlot(exe::MenuPromptScreen_GetSingleton(self), 1);
}

// 5D6E30
// to polish: 2 places without a name
void MultiGameLobbyScreen_BuildMapPreview(MultiGameLobbyScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_settings_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(at<s32>(self, 20), &string, 1);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_map_001_Icon));
    u32 local[3]{};
    exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(childByName, &string2, 1), local);
    string2.destroy();
    u32 value = 0u;
    for (;;) {
        auto* child_1F8 = self->field_1F8.get();
        if (!child_1F8 || value >= u32(self->field_1FC - s32(addressOf(child_1F8)) >> 2)) break;
        exe::GuiWidget_SetResolvedPosition(self->field_1F8.get()[s32(value)], local);
        ++value;
    }
    String string3{};
    string3.construct(pointer<char>(kText_map_001_Icon));
    u32 local2[3]{};
    exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(at<s32>(self, 24), &string3, 1), local2);
    string3.destroy();
    u32 value2 = 0u;
    for (;;) {
        auto* child_244 = self->field_244.get();
        if (!child_244 || value2 >= u32(self->field_248 - s32(addressOf(child_244)) >> 2)) return;
        exe::GuiWidget_SetResolvedPosition(self->field_244.get()[s32(value2)], local2);
        ++value2;
    }
}

// ---- functions whose arguments come in registers
void enter_5D57F0(Cpu& c) { enterPrivate(c, 0, [&] { return PromptResult_AcceptSlotSwap(incoming<PromptResult*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_PromptResult_AcceptSlotSwap), "auto_network", "PromptResult_AcceptSlotSwap", enter_5D57F0},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_SetEditable), "auto_network", "MultiGameLobbyScreen_SetEditable", GAME_MEMBER(MultiGameLobbyScreen_SetEditable)},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_FindSettingRow), "auto_network", "MultiGameLobbyScreen_FindSettingRow", GAME_MEMBER(MultiGameLobbyScreen_FindSettingRow)},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_OnActivate), "auto_network", "MultiGameLobbyScreen_OnActivate", GAME_MEMBER(MultiGameLobbyScreen_OnActivate)},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_OnFocus), "auto_network", "MultiGameLobbyScreen_OnFocus", GAME_MEMBER(MultiGameLobbyScreen_OnFocus)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_ApplySettings), "auto_network", "MultiGameLobby_ApplySettings", GAME_STDCALL(MultiGameLobby_ApplySettings)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_SelectedPlayerSlot), "auto_network", "MultiGameLobby_SelectedPlayerSlot", GAME_MEMBER(MultiGameLobby_SelectedPlayerSlot)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_SetFocus), "auto_network", "MultiGameLobby_SetFocus", GAME_MEMBER(MultiGameLobby_SetFocus)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_SlotsMeetContentMasks), "auto_network", "MultiGameLobby_SlotsMeetContentMasks", GAME_MEMBER(MultiGameLobby_SlotsMeetContentMasks)},
    {EXE_ROW(fn::hud::BSP_MultiGameLobbyScreen_RefreshMapAvailabilityI), "auto_network", "MultiGameLobbyScreen_RefreshMapAvailabilityIcon", GAME_MEMBER(MultiGameLobbyScreen_RefreshMapAvailabilityIcon)},
    {EXE_ROW(fn::network::BSP_Session_DismissLoadPrompt), "auto_network", "Session_DismissLoadPrompt", GAME_MEMBER(Session_DismissLoadPrompt)},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_BuildMapPreview), "auto_network", "MultiGameLobbyScreen_BuildMapPreview", GAME_MEMBER(MultiGameLobbyScreen_BuildMapPreview)},
};
extern "C" const x32::Fn k3a_005D67E0 = GAME_MEMBER(MultiGameLobby_SetFocus); extern "C" void k3_005D67E0(x32::Cpu& c) { k3a_005D67E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5870 = GAME_MEMBER(MultiGameLobbyScreen_SetEditable); extern "C" void k3_005D5870(x32::Cpu& c) { k3a_005D5870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D62B0 = GAME_STDCALL(MultiGameLobby_ApplySettings); extern "C" void k3_005D62B0(x32::Cpu& c) { k3a_005D62B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D63A0 = GAME_MEMBER(MultiGameLobby_SelectedPlayerSlot); extern "C" void k3_005D63A0(x32::Cpu& c) { k3a_005D63A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D6BA0 = GAME_MEMBER(MultiGameLobby_SlotsMeetContentMasks); extern "C" void k3_005D6BA0(x32::Cpu& c) { k3a_005D6BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D6C10 = GAME_MEMBER(MultiGameLobbyScreen_RefreshMapAvailabilityIcon); extern "C" void k3_005D6C10(x32::Cpu& c) { k3a_005D6C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D6CD0 = GAME_MEMBER(Session_DismissLoadPrompt); extern "C" void k3_005D6CD0(x32::Cpu& c) { k3a_005D6CD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
