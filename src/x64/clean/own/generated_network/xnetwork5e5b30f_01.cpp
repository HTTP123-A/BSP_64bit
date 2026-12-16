// xnetwork5e5b30f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5e5b30f_calls.h"

namespace game::xnetwork5e5b30f {
namespace {
// 5E5B30
// to polish: 47 places without a name, block left with break, long
u8 MultiGameLobbyScreen_Update(MultiGameLobbyScreen* self, s32 extra, float x1) {
    s32 value_4 = g_E198AC->field_60->field_4;
    if (u8(value_4) != 0) return u8(value_4);
    if (self->field_271 != u8(value_4)) {
        value_4 = exe::Session_AllPeersSceneChecked(&g_E188A8->session);
        if (value_4 != 1) {
            if (value_4 != 0) return u8(value_4);
            self->field_271 = u8(value_4);
            return u8(exe::MultiGameLobby_ConfirmLeave(self, extra));
        }
        self->field_271 = 0;
        callVirtual(g_F8A2FC.get(), 93, {0});
        callVirtual(g_E198B4.get(), 3 /* Thunk */);
        exe::Game_RequestMissionReload(g_E188A8);
        if (g_E188A8->sessionMode == 1) exe::MetricsSystem_ReportMissionStart(g_E1AED4, extra, 9, 0);
        exe::MultiChatScreen_ClearLogs(g_E198B4->multiChatScreen_54);
        exe::function_AA83F0(self->guiWidget_134);
        auto* guiScroller = &self->field_158;
        exe::GuiScroller_SetScrollRange(guiScroller, 0);
        exe::GuiScroller_AttachContent(guiScroller, 0);
        exe::function_AA83F0(self->guiWidget_B4);
        auto* guiScroller2 = &self->field_CC;
        exe::GuiScroller_SetScrollRange(guiScroller2, 0);
        return u8(exe::GuiScroller_AttachContent(guiScroller2, 0));
    }
    u32 value_42{};
    if (!callVirtual<bool>(self->field_18.get(), 14) || self->field_228->field_85 == 0) {
        auto* multiChatScreen_54 = g_E198B4->multiChatScreen_54.get();
        GuiScroller* guiScroller3{};
        if (g_E188A8->paused == 0) {
            if (exe::MultiChatScreen_RebuildMessageRows(multiChatScreen_54, self->field_1B4, self->guiWidget_134)) {
                auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_134);
                const float x_4 = size2->field_4;
                auto* size = exe::GuiWidget_GetSize(self->guiWidget_1B8);
                value_42 = bitsOf(size->field_4);
                auto* guiScroller4 = &self->field_158;
                exe::GuiScroller_SetScrollRange(guiScroller4, x_4 - floatOf(value_42));
                self->field_174 = -0.0f - self->field_164;
                exe::GuiScroller_SyncThumbPosition(guiScroller4);
            }
            guiScroller3 = &self->field_158;
        }
        else {
            if (exe::MultiChatScreen_RebuildMessageRows(multiChatScreen_54, self->field_128, self->guiWidget_B4)) {
                auto* size3 = exe::GuiWidget_GetSize(self->guiWidget_B4);
                const float x_42 = size3->field_4;
                auto* size4 = exe::GuiWidget_GetSize(self->guiWidget_12C);
                value_42 = bitsOf(size4->field_4);
                auto* guiScroller5 = &self->field_CC;
                exe::GuiScroller_SetScrollRange(guiScroller5, x_42 - floatOf(value_42));
                self->selection2f4 = -0.0f - self->rows244;
                exe::GuiScroller_SyncThumbPosition(guiScroller5);
            }
            guiScroller3 = &self->field_CC;
        }
        exe::GuiScroller_Update(guiScroller3, 1);
        exe::GuiScroller_Update(&self->field_30, 1);
    }
    if (self->field_270 != 0) {
        value_4 = callVirtual<s32>(g_F8A2FC.get(), 96);
        if (u8(value_4) != 0) return u8(value_4);
        return u8(exe::MultiGameLobby_LeaveToMenu(self));
    }
    value_4 = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75);
    if (u8(value_4) != 0) {
        if (exe::MultiGameLobby_IsSettingsOpen(self)) {
            auto* object = &g_E188A8->field_2020;
            auto* object2 = &self->field_284;
            auto* object3 = pointer<Object_14>(game::exe::var::data::data_E1955C);
            do {
                const s32 value_0 = object2->field_0;
                object3->field_0 = value_0;
                object->field_0 = value_0;
                object3 = advance(object3, 4);
                object2 = advance(object2, 4);
                object = advance(object, 4);
            } while (s32(addressOf(object3)) < s32(game::exe::var::data::data_E19594));
            const u32 global_E19564 = g_E19564;
            exe::Game_SetGameMode(g_E188A8, global_E19564 <= 3u ? g_E19568 : global_E19564, 0);
            self->animation = 1;
            g_E19594 = self->field_2BC;
            exe::Game_SelectSceneRecord(g_E188A8, self->field_2BC);
            self->field_2C0 = exe::MultiGameLobby_SelectedMapNumberMask(exe::Game_GetEffectiveGameMode(g_E188A8));
            const s32 value_2F8 = self->field_2F8;
            self->field_2F0 = value_2F8;
            const s32 value_2FC = self->field_2FC;
            self->field_2F4 = value_2FC;
            if (value_2F8 != -1 && value_2FC != -1) {
                auto* result = exe::function_427AE0(exe::function_5D5160(self) + 4, value_2FC);
                s32 value_43 = result->field_4;
                if (value_43 == 0) value_43 = game::exe::var::data::emptyDigits;
                exe::Game_SetCommandLineText(g_E188A8, value_43);
            }
        }
        return u8(exe::MultiGameLobby_ConfirmLeave(self, extra));
    }
    if (self->field_282 != 0) {
        if (g_E188A8->field_2164 != 0) return u8(value_4);
        self->field_282 = 0;
        g_E19698->field_4 = 0;
    }
    s32 value = g_E188A8->sessionMode == 1;
    u32 value2 = u8(value) * 0x1000000;
    const bool isSettingsOpen = exe::MultiGameLobby_IsSettingsOpen(self);
    auto* game2 = g_E188A8.get();
    struct { String part; u8 rest[60]; } string_{};
    String& string = string_.part;
    if (!isSettingsOpen) {
        do {
            MultiChatScreen* multiChatScreen_542{};
            if (exe::FrontEnd_ActionEdgeOrRepeat(game2, 76) == 0) {
                if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77) != 0) {
                    const s32 value_1C = self->field_1C;
                    if (value_1C == self->field_A4) {
                        exe::MultiGameLobby_SetFocus(self, self->field_8C);
                        break;
                    }
                    const s32 value_20 = self->field_20;
                    if (value_1C == value_20) {
                        exe::MultiGameLobby_SetFocus(self, self->field_28);
                        break;
                    }
                    if (value_1C != self->field_150) {
                        if (value_1C != self->field_C4) break;
                        exe::MultiGameLobby_SetFocus(self, value_20);
                        break;
                    }
                    exe::MultiGameLobby_SetFocus(self, value_20);
                    auto* multiChatScreen_543 = g_E198B4->multiChatScreen_54.get();
                    call(u32(multiChatScreen_543->part6c->field_C), &multiChatScreen_543->part6c);
                    break;
                }
                if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 70) != 0) {
                    const s32 value_1C2 = self->field_1C;
                    if (value_1C2 == self->field_20 || value_1C2 == self->field_28) exe::MultiGameLobby_SetFocus(self, self->field_8C);
                    const s32 value_1C3 = self->field_1C;
                    if (value_1C3 != self->field_150) {
                        if (value_1C3 != self->field_C4) break;
                        exe::MultiGameLobby_SetFocus(self, self->field_A4);
                        break;
                    }
                    exe::MultiGameLobby_SetFocus(self, self->field_A4);
                    auto* multiChatScreen_544 = g_E198B4->multiChatScreen_54.get();
                    call(u32(multiChatScreen_544->part6c->field_C), &multiChatScreen_544->part6c);
                    break;
                }
                if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 71) == 0) {
                    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74) == 0) {
                        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 292) == 0) break;
                        value_4 = exe::MultiGameLobby_CheckClientCompatibility(self);
                        if (u8(value_4) != 0) return u8(value_4);
                        break;
                    }
                    const s32 value_1C4 = self->field_1C;
                    if (value_1C4 == self->field_20) {
                        exe::MultiGameLobby_ApplyLocalMap();
                        break;
                    }
                    if (value_1C4 == self->field_8C) {
                        exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
                        exe::MultiGameLobbyScreen_SetEditable(self, 1);
                        break;
                    }
                    if (value_1C4 == self->field_28) {
                        auto* game3 = g_E188A8.get();
                        const s32 value_28 = game3->players[s32(game3->players[8].address)]->field_28;
                        g_E198AC->field_70->field_98 = value_28;
                        g_E198AC->field_70->field_94 = 8;
                        exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 11);
                        break;
                    }
                    if (value_1C4 != self->field_A4) break;
                    auto* guiListbox_A8 = self->guiListbox_A8.get();
                    s32* p = pointer<s32>(self->lobbyPage + 4);
                    const s32 inst = exe::STL_inst(guiListbox_A8);
                    call(u32(*p), &self->lobbyPage, {inst, guiListbox_A8});
                    value = value2 >> 24;
                    break;
                }
                const s32 value_1C5 = self->field_1C;
                if (value_1C5 == self->field_8C) {
                    exe::MultiGameLobby_SetFocus(self, self->field_20);
                    break;
                }
                if (value_1C5 != self->field_A4 || exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8) != 7) break;
                if (g_E188A8->paused != 0) {
                    exe::MultiGameLobby_SetFocus(self, self->field_C4);
                    break;
                }
                exe::MultiGameLobby_SetFocus(self, self->field_150);
                multiChatScreen_542 = g_E198B4->multiChatScreen_54.get();
            }
            else {
                const s32 value_1C6 = self->field_1C;
                if (value_1C6 == self->field_8C) {
                    exe::MultiGameLobby_SetFocus(self, self->field_A4);
                    break;
                }
                if (value_1C6 == self->field_28) {
                    exe::MultiGameLobby_SetFocus(self, self->field_20);
                    break;
                }
                if (value_1C6 != self->field_20) break;
                if (g_E188A8->paused != 0) {
                    exe::MultiGameLobby_SetFocus(self, self->field_C4);
                    break;
                }
                exe::MultiGameLobby_SetFocus(self, self->field_150);
                multiChatScreen_542 = g_E198B4->multiChatScreen_54.get();
            }
            exe::MultiChatScreen_SetChatMode(multiChatScreen_542, 2);
            exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 30, 0);
        } while (false);
        const float x_2D0 = self->field_2D0;
        if (x_2D0 >= 1e+02f) {
            if (u8(value) != 0) {
                if (callVirtual<bool>(g_F8A2FC.get(), 102)) {
                    auto* game4 = g_E188A8.get();
                    const s32 value_2064 = game4->field_2064;
                    const s32 value_2060 = game4->field_2060;
                    const s32 value3 = s8(game4->field_201D);
                    const s32 value4 = s8(game4->field_201C);
                    auto* object4 = &game4->field_2020;
                    callVirtual(g_F8A2FC.get(), 95, {object4, value4, value3, value_2060, value_2064, game4->field_2068, game4->field_206C});
                }
                exe::MultiGameLobby_ApplySettings();
            }
            self->field_2D0 = 0.0f;
        }
        else {
            self->field_2D0 = x_2D0 + x1;
        }
    }
    else {
        do {
            s32 value5{};
            if (exe::FrontEnd_ActionEdgeOrRepeat(game2, 76) == 0) {
                if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77) == 0) {
                    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74) == 0) break;
                    return u8(exe::MultiGameLobby_ApplySelectedMap(self));
                }
                value5 = 1;
            }
            else {
                value5 = -1;
            }
            exe::MultiGameLobby_StepSetting(self, value5);
        } while (false);
        value_42 = self->field_228->field_F4;
        exe::GuiWidget_GetResolvedPosition(self->guiWidget_220, advance(&string, 16));
        auto* guiWidget_220 = self->guiWidget_220.get();
        at<float>(&string, 52) = at<float>(&string, 16);
        at<float>(&string, 56) = floatOf(value_42);
        at<float>(&string, 60) = at<float>(&string, 24);
        exe::GuiWidget_SetResolvedPosition(guiWidget_220, advance(&string, 52));
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_224, advance(&string, 52));
        const float x = resolvedPosition->x;
        auto* guiWidget_224 = self->guiWidget_224.get();
        at<float>(&string, 16) = x;
        at<float>(&string, 20) = resolvedPosition->y;
        const float z = resolvedPosition->z;
        at<float>(&string, 52) = x;
        at<float>(&string, 24) = z;
        at<float>(&string, 56) = floatOf(value_42);
        at<float>(&string, 60) = z;
        exe::GuiWidget_SetResolvedPosition(guiWidget_224, advance(&string, 52));
    }
    if (self->animation != 0) exe::MultiGameLobbyScreen_RefreshSettingRows(self);
    const bool isLocalPlayerReady = exe::MultiLobby_IsLocalPlayerReady();
    if (self->field_281 != isLocalPlayerReady) {
        self->field_280 = 0;
        self->field_281 = isLocalPlayerReady;
    }
    auto* game5 = g_E188A8.get();
    if (g_E08958 != -1 && game5->clock >= g_E19598) g_E08958 = -1;
    value_4 = exe::MultiLobby_IsLocalSlotValid();
    if (u8(value_4) == 0) return u8(value_4);
    if (g_E1960A != u8(value_4)) g_E1960A = u8(value_4);
    if (u8(value) != 0) {
        auto* provisional = exe::InputBackend_GetDeviceByClassAndIndex_Provisional(g_F8BBF4, 0, 0);
        if (provisional && callVirtual<bool>(provisional, 8, {211}) && exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8) != 0) {
            exe::MultiGameLobby_RequestSelectedSlot(self);
        }
        game5 = g_E188A8.get();
    }
    const s32 value_C = game5->players[s32(game5->players[8].address)]->field_C;
    u32 value6 = (value_42 & 0xFFFFFF00u) | 0xB1u;
    const s32 value7 = value_C != 0 && game5->sessionMode == 1 ? kText_FE_start : kText_FE_ready;
    s32 value8{};
    do {
        exe::NativeString_Assign(advance(&string, 36), value7);
        string.length = 0;
        string.characters.address = 0;
        at<s32>(&string, 8) = 0;
        at<s32>(&string, 12) = 0;
        at<s32>(&string, 28) = 0;
        at<s32>(&string, 32) = 0;
        exe::NativeString_Assign(advance(&string, 44), kText_globals_back);
        if (!exe::NetworkSession_CountsMissionStart(&g_E188A8->session)) {
            const bool countUnreadyPlayers = exe::Lobby_CountUnreadyPlayers();
            if (!countUnreadyPlayers) {
                value6 = (value6 & 0xFFFFFF00u) | countUnreadyPlayers;
                exe::NativeString_AssignCString(advance(&string, 36), s32(game::exe::var::strings::empty));
                value8 = 0;
                break;
            }
        }
        value8 = 1;
    } while (false);
    exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
    s32 value9{};
    s32 value10{};
    s32 value11{};
    if (g_E198B4->multiChatScreen_54->field_64 == 0) {
        if (self->field_1C == self->field_150) exe::MultiGameLobby_SetFocus(self, self->field_A4);
        const s32 value_1C7 = self->field_1C;
        if (value_1C7 == self->field_A4) {
            MultiGameLobby* players{};
            Game* game6{};
            if (exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8) <= -1) {
                game6 = g_E188A8.get();
                players = nullptr;
            }
            else {
                const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8);
                game6 = g_E188A8.get();
                players = game6->players[selectedIndex].get();
            }
            do {
                if (players) {
                    value2 = (value2 & 0xFF00FFFFu) | 0x10000u;
                    if (players == game6->players[s32(game6->players[8].address)].get()) break;
                }
                value2 &= 0xFF00FFFFu;
            } while (false);
            const bool yes = !players || players->field_9 != 0;
            do {
                if (players) {
                    value2 = (value2 & 0xFFFFFFu) | 0x1000000u;
                    if (players->field_A != 0) break;
                }
                value2 &= 0xFFFFFFu;
            } while (false);
            if (self->guiListbox_A8->field_85 != 0 && players) {
                auto* game7 = g_E188A8.get();
                if (game7->sessionMode == 1) {
                    if (!yes) {
                        if (players != exe::Game_GetLocalSlotRecord(game7)) {
                            auto* provisional2 = exe::InputBackend_GetDeviceByClassAndIndex_Provisional(g_F8BBF4, 0, 0);
                            if (provisional2 && callVirtual<bool>(provisional2, 8, {211})) {
                                exe::MultiGameLobby_ConfirmKickPlayer(players, yes);
                            }
                            else if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 80) != 0) exe::MultiGameLobby_ConfirmKickPlayer(players, yes);
                        }
                    }
                    else {
                        const bool actionEdgeOrRepeat = exe::FrontEnd_ActionEdgeOrRepeat(game7, 82);
                        exe::MultiGameLobbyScreen_StepSelectedSlotAi(self, actionEdgeOrRepeat, exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 81));
                    }
                }
                if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 79) != 0 && !yes && exe::XenonSystemManager_IsSignedIntoLive(g_F8ABE8) && !callVirtual<bool>(g_F8A2FC.get(), 103)) {
                    const s32 value_80 = players->field_80;
                    const s32 value_84 = players->field_84;
                    exe::function_A4D440(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), value_80, value_84);
                }
            }
            bool leave{};
            do {
                leave = false;
                if (g_E188A8->sessionMode == 1) {
                    if (u8(value2 >> 16) != 0) {
                        value10 = 0;
                        value9 = 0;
                        value11 = 0;
                        leave = true;
                        break;
                    }
                    const bool isStandardGameMode = exe::Game_IsStandardGameMode(self);
                    if (!yes) {
                        exe::NativeString_AssignCString(advance(&string, 28), kText_FE_multi_lobby_kickplayer_help);
                        value10 = 0;
                        value9 = 167;
                        break;
                    }
                    if ((!isStandardGameMode || (exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8) == 4 || exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8) == 0) && value2 >> 24 != 0u) && (!callVirtual<bool>(g_F8A2FC.get(), 102) || g_F8A2FC->field_4D == 0)) {
                        exe::NativeString_AssignCString(advance(&string, 8), kText_FE_multi_lobby_change_ai);
                        value10 = 1;
                        value9 = 0;
                        break;
                    }
                }
                else if (u8(value2 >> 16) != 0) {
                    value10 = 0;
                    value9 = 0;
                    value11 = 0;
                    leave = true;
                    break;
                }
                value10 = 0;
                value9 = 0;
            } while (false);
            if (!leave) {
                exe::NativeString_AssignCString(&string, kText_FE_multi_lobby_swapslot_help);
                value11 = 162;
            }
            if (!yes && exe::XenonSystemManager_IsSignedIntoLive(g_F8ABE8) && !callVirtual<bool>(g_F8A2FC.get(), 103)) {
                exe::NativeString_AssignCString(advance(&string, 8), kText_globals_showgamercard);
                value10 = 165;
            }
        }
        else {
            bool leave2{};
            do {
                leave2 = false;
                s32 value_8A{};
                if (value_1C7 == self->field_8C) {
                    if (exe::MultiGameLobby_IsSettingsOpen(self)) {
                        value6 = (value6 & 0xFFFFFF00u) | 0xA2u;
                        exe::NativeString_AssignCString(advance(&string, 36), kText_globals_accept);
                        exe::NativeString_AssignCString(advance(&string, 8), kText_globals_change);
                        exe::NativeString_AssignCString(advance(&string, 44), kText_globals_cancel);
                        value9 = 0;
                        value10 = 175;
                        break;
                    }
                    if (g_E188A8->sessionMode == 1) {
                        exe::NativeString_AssignCString(advance(&string, 8), kText_FE_settings);
                        value10 = 162;
                    }
                    else {
                        value10 = 0;
                    }
                    value_8A = self->field_8A;
                }
                else {
                    if (value_1C7 == self->field_20) {
                        exe::NativeString_AssignHeader(&string, advance(&string, 16));
                        if (self->field_2DC == 0) {
                            value9 = 0;
                            value10 = 0;
                            value11 = 179;
                            leave2 = true;
                            break;
                        }
                        exe::NativeString_AssignCString(advance(&string, 8), kText_FE_unlock);
                        value9 = 0;
                        value10 = 162;
                        value11 = 179;
                        leave2 = true;
                        break;
                    }
                    if (value_1C7 == self->field_28) {
                        exe::NativeString_AssignCString(advance(&string, 8), kText_FE_noseart);
                        value9 = 0;
                        value10 = 162;
                        break;
                    }
                    if (value_1C7 == self->field_150) {
                        const s32 value_1B2 = self->field_1B2;
                        value9 = u8(u8(value_1B2) != 0 ? 178 : 0);
                        const s32 value12 = u8(value_1B2) != 0 ? kText_globals_scroll_menu : s32(game::exe::var::strings::empty);
                        exe::NativeString_AssignCString(advance(&string, 28), value12);
                        value10 = 0;
                        break;
                    }
                    if (value_1C7 != self->field_C4) {
                        value9 = 0;
                        value10 = 0;
                        value11 = 0;
                        leave2 = true;
                        break;
                    }
                    value_8A = self->field_126;
                    value10 = 0;
                }
                value9 = u8(u8(value_8A) != 0 ? 178 : 0);
                const s32 value13 = u8(value_8A) != 0 ? kText_globals_scroll_menu : s32(game::exe::var::strings::empty);
                exe::NativeString_AssignCString(advance(&string, 28), value13);
            } while (false);
            if (!leave2) {
                exe::NativeString_AssignHeader(&string, advance(&string, 16));
                value11 = 179;
            }
        }
    }
    else if (self->field_1C == 0) {
        value9 = 0;
        value10 = 0;
        value11 = 0;
    }
    else {
        exe::MultiGameLobby_SetFocus(self, self->field_150);
        exe::NativeString_AssignHeader(&string, advance(&string, 16));
        const s32 value_1B22 = self->field_1B2;
        value9 = u8(u8(value_1B22) != 0 ? 178 : 0);
        const s32 value14 = u8(value_1B22) != 0 ? kText_globals_scroll_menu : s32(game::exe::var::strings::empty);
        exe::NativeString_AssignCString(advance(&string, 28), value14);
        value10 = 0;
        value11 = 179;
    }
    do {
        auto* mainMenuCommandBar = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, value6, advance(&string, 36), 0, value11, &string, value8, value10, advance(&string, 8), 1, value9, advance(&string, 28), 1, -93, advance(&string, 44), 2);
        exe::MultiGameLobbyScreen_UpdatePlayersTitle(self);
        exe::MultiGameLobbyScreen_RefreshPlayerRows(self);
        exe::MultiGameLobby_RefreshMapIfChanged(self);
        s32 value15{};
        if (!exe::MultiGameLobby_IsSettingsOpen(self)) {
            value15 = 9;
        }
        else {
            const s32 value_1C8 = self->field_1C;
            if (value_1C8 != self->field_8C) break;
            value15 = 10;
        }
        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value15);
    } while (false);
    exe::NativeString_DestroyStorage(advance(&string, 16));
    exe::NativeString_DestroyStorage(advance(&string, 44));
    exe::NativeString_DestroyStorage(advance(&string, 28));
    exe::NativeString_DestroyStorage(advance(&string, 8));
    exe::NativeString_DestroyStorage(&string);
    value_4 = exe::NativeString_DestroyStorage(advance(&string, 36));
    return u8(value_4);
}

// ---- functions whose arguments come in registers
void enter_5E5B30(Cpu& c) { enterPrivate(c, 1, [&] { return MultiGameLobbyScreen_Update(incoming<MultiGameLobbyScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiGameLobbyScreen_Update), "auto_network", "MultiGameLobbyScreen_Update", enter_5E5B30},
};
const bool installed = install(rows);
}  // namespace
}
