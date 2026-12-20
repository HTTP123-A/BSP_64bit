// xnetwork76f630e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xnetwork76f630e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76f630e {
namespace {
// 76F630
void Session_ReceiveMovCamRefPosRadius(SessionMessage2F* sessionMessage2F, u32) {
    auto* object_3 = g_E198C4.get();
    if (object_3 && object_3->movCam_98) {
        String string{};
        string.length = 0;
        string.characters.address = 0;
        const s32 value_20 = sessionMessage2F->field_20;
        const s32 value_24 = sessionMessage2F->field_24;
        const s32 value_1C = sessionMessage2F->field_1C;
        const s32 resolveEntity = exe::SessionMessage2F_ResolveEntity(sessionMessage2F);
        exe::MovCam_SetRefPosRadius(exe::MovCam_EnsureTarget(object_3->movCam_98), resolveEntity, value_1C, value_20, value_24, &string, 0);
        string.destroy();
    }
}

// 76F7B0
Object_5* function_76F7B0(Object_5* self) {
    self->field_4 = exe::function_76E990();
    self->field_8 = 0;
    return self;
}

// 76F8A0
Object_8* function_76F8A0(SessionTransport* self) {
    if (self->field_10 == 0) return nullptr;
    auto* child_C = self->field_C.get();
    auto* child_C2 = (*child_C).get();
    return child_C2->field_8.get();
}

// 76F8C0
SessionMessage33* SessionMessage33_ConstructChat(SessionMessage33* self, String* string, s32 arg2, s32 arg3, String* string2, String* string3, s32 arg6, s32 arg7) {
    exe::SessionMessage_ConstructBase(self, 33);
    self->field_4 = 1;
    auto* string4 = &self->field_18;
    self->field_0 = kTable_SessionMessage33;
    string4->length = 0;
    string4->characters.address = 0;
    auto* string5 = &self->field_28;
    string5->length = 0;
    string5->characters.address = 0;
    auto* string6 = &self->field_30;
    string6->length = 0;
    string6->characters.address = 0;
    string4->assign(*string);
    self->field_20 = arg2;
    self->field_24 = arg3;
    string5->assign(*string2);
    string6->assign(*string3);
    self->field_3C = arg7;
    self->field_38 = arg6;
    return self;
}

// 76F9E0
SessionMessage34* SessionMessage34_ConstructWithString(SessionMessage34* self, String* string) {
    exe::SessionMessage_ConstructBase(self, 34);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage34;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// 76FAD0
void Session_SetMode(Session* self, s32 mode) {
    if (mode == 0 && g_E198C4) {
        self->field_27D = 1;
        return;
    }
    const s32 role = self->role;
    if (role != mode) {
        self->field_F8 = role;
        self->field_274 = 0;
        self->field_278 = -1.0f;
        callVirtual(g_F8A2FC.get(), 85);
        exe::Game_ClearSceneRecords(g_E188A8);
        g_E188A8->field_608 = 1;
        if (mode == 1) {
            exe::GamePeerRows_Reset(&self->clientStage9c, mode);
            auto* fallbackTransport = self->fallbackTransport.get();
            if (fallbackTransport) {
                callVirtual(fallbackTransport, 0, {mode});
                self->fallbackTransport.address = 0;
            }
            auto* transport = self->transport.get();
            auto* p = &self->transport;
            if (transport) {
                callVirtual(transport, 0, {1});
                (*p).address = 0;
            }
            g_E0AF1C = 1;
            exe::PleaseWaitScreen_RenderFrameNow();
            exe::MNetworkServerXLive_Create(self, p, g_F1AF30, self->field_16A, g_E188A8->field_6A9);
            exe::PleaseWaitScreen_RenderFrameNow();
            auto* p2 = (*p).get();
            if (p2->field_9C != 3) p2->field_9C = 3;
            auto* child_5C = g_E198AC->field_5C.get();
            auto* child_4 = child_5C->field_24.field_4.get();
            auto* object = &child_5C->field_24;
            s32 value{};
            if (!child_4) {
                value = 0;
            }
            else {
                const s32 value2 = (object->field_8 - s32(addressOf(child_4))) / 1076;
                value = value2;
            }
            g_F1AF2C = value;
            if (value > 0) {
                s32 value3 = 0;
                s32 value4 = 0;
                do {
                    checked::checkIndex<1076>(object, value3);
                    s32 value5 = at<s32>(object->field_4, value4 + 36);
                    if (value5 == 0) value5 = game::exe::var::data::data_F1B03C;
                    exe::Game_BuildSceneRecord(g_E188A8, value4, value5, 0, -1, 0);
                    exe::PleaseWaitScreen_RenderFrameNow();
                    ++value3;
                    value4 += 1076;
                } while (value3 < g_F1AF2C);
            }
            auto* game2 = g_E188A8.get();
            exe::Game_SelectSceneRecord(game2, game2->field_60C);
            exe::Game_ResetParticipantTable(g_E188A8);
            g_E188A8->field_1EE5 = 0;
            exe::GamePeerPairs_Reset(&self->field_190);
        }
        else if (mode == 2) {
            exe::GamePeerRows_Reset(&self->clientStage9c, 0);
            auto* fallbackTransport2 = self->fallbackTransport.get();
            auto* p3 = &self->fallbackTransport;
            if (fallbackTransport2) {
                callVirtual(fallbackTransport2, 0, {1});
                (*p3).address = 0;
            }
            auto* transport2 = self->transport.get();
            if (transport2) {
                callVirtual(transport2, 0, {1});
                self->transport.address = 0;
            }
            self->field_125 = 255;
            g_E0AF1C = 2;
            exe::MNetworkClientXLive_Create(self, p3, g_F1AF30, g_E188A8->field_6A9);
            self->field_248 = 2;
            exe::Game_ResetParticipantTable(g_E188A8);
            g_E188A8->field_1EE5 = 0;
            exe::GamePeerPairs_Reset(&self->field_190);
        }
        else if (mode == 0) {
            exe::GamePeerRows_Reset(&self->clientStage9c, 0);
            if (self->role == 2) {
                auto* fallbackTransport3 = self->fallbackTransport.get();
                if (fallbackTransport3) {
                    auto* result = exe::function_76F8A0(fallbackTransport3);
                    if (result) {
                        exe::function_4254B0(result, kText_sent_MQuitMsg);
                        if (self->fallbackTransport->field_9C == 7) {
                            struct { SessionMessage19 part; u8 rest[21]; } sessionMessage19_{};
                            SessionMessage19& sessionMessage19 = sessionMessage19_.part;
                            const s32 construct = exe::SessionMessage19_Construct(&sessionMessage19);
                            auto* result2 = exe::function_76F8A0(self->fallbackTransport);
                            exe::SessionTransport_SendLocked(self->fallbackTransport, result2, construct);
                            exe::SessionTransport_FlushPeerBuffers(self->fallbackTransport);
                        }
                    }
                }
            }
            auto* object_21 = g_E19698.get();
            if (object_21) object_21->field_4 = 0;
            auto* game3 = g_E188A8.get();
            if (game3 && exe::Game_HasLocalPlayerSlot(game3)) at<u16>(pointer<u8>(at<s32>(game3, game3->localPlayer * 4 + 6348)), 16) = 1;
            g_E0AF1C = 1;
            if (self->role == 2) exe::Session_RefreshFromOnlineSession(self);
            self->field_278 = 2.0f;
            self->field_128 = 0;
            self->field_12A = 0;
            self->field_12B = 0;
            g_E17BF2 = 0;
            g_E08178 = 1.0f;
        }
        self->role = mode;
        self->field_270 = 0.0f;
        if (mode == 1) {
            auto* game4 = g_E188A8.get();
            exe::Game_SetGameMode(game4, game4->field_618, 0);
        }
    }
}

// 76FFC0
void Session_FlushOutboundStep(Session* self, float x1, s32 arg2) {
    if (self->role == 0) return;
    const s32 global_F876A1 = g_F876A1;
    g_F876A1 = 1;
    if (self->role == 1) {
        if (g_E188A8->state == 8 && self->field_27C == 0) {
            if (self->field_E9 == 0) exe::GamePeerRows_EnableProbes(&self->clientStage9c);
        }
        else if (self->field_E9 != 0) exe::GamePeerRows_DisableProbes(&self->clientStage9c);
        exe::GamePeerRows_Update(&self->clientStage9c, x1);
    }
    exe::Session_StepEntityReplication(self, x1, arg2);
    auto* transport = self->transport.get();
    if (!transport) transport = self->fallbackTransport.get();
    exe::SessionTransport_FlushPeerBuffers(transport);
    auto* transport2 = self->transport.get();
    if (!transport2) transport2 = self->fallbackTransport.get();
    exe::SessionTransport_StepCurrent(transport2);
    exe::Session_TickTransportCountdowns(self, x1);
    auto* game2 = g_E188A8.get();
    if (game2 && game2->mission != 0 && game2->state == 13) {
        exe::Game_CheckMultiplayerPlayerCount(game2);
        if (self->field_290 != 0) {
            auto* transport3 = self->transport.get();
            if (transport3 && exe::MNetwork_ConsumeSinglePeerFlag1A(transport3)) {
                exe::Game_RequestState(g_E188A8, 16);
                self->field_290 = 0;
            }
        }
    }
    g_F876A1 = u8(global_F876A1);
}

// 7700E0
void Session_UpdateClientClockScale(Session* self) {
    auto* game2 = g_E188A8.get();
    if (!game2 || game2->state != 13 || g_F876B0 < 10) {
        g_E0B6C8 = 1.0f;
        return;
    }
    if (!self->transport) {
        auto* fallbackTransport = self->fallbackTransport.get();
        if (fallbackTransport) {
            auto* result = exe::function_76F8A0(fallbackTransport);
            if (result) {
                auto* child_D54 = result->field_D54.get();
                Math math{};
                math.field_4 = child_D54->field_14 / float(child_D54->field_4);
                math.field_0 = math.field_4 - self->field_240;
                const float x_0 = math.field_0;
                if (x_0 > 0.0f) math.field_0 = x_0 * 1.5f;
                math.field_4 = exe::Math_InterpolateClamped(1.5f, 1.0f, 3.0f, s32(floatBits(1.1f)), exe::Math_AbsFloatByRef_Provisional(&math));
                if (0.0f > math.field_0) {
                    g_E0B6C8 = 1.0f / math.field_4;
                }
                else {
                    g_E0B6C8 = math.field_4;
                }
            }
        }
    }
}

// 7702E0
// to polish: 19 places without a name
void Session_HostRemovePeerPlayer(Session* self, Object_24* peer) {
    auto* child_D50 = peer->field_D50.get();
    struct { String part; u8 rest[172]; } string2_{};
    String& string2 = string2_.part;
    exe::NativeString_Assign(&string2, advance(child_D50, 88));
    const s32 value_1C = child_D50->field_1C;
    String string{};
    string.length = child_D50->field_20;
    exe::Session_HostSelectPlayer(self, value_1C, -1);
    exe::Session_ReassignPeerUnits(child_D50->field_20);
    exe::function_77E4C0(child_D50);
    const s32 value_1C2 = child_D50->field_1C;
    exe::SessionMessage_ConstructBase(advance(&string2, 16), 6);
    at<s32>(&string2, 20) = 1;
    at<s32>(&string2, 16) = kTable_SessionMessage06;
    at<s32>(&string2, 40) = value_1C2;
    exe::SessionTransport_BroadcastExcept(self->transport, advance(&string2, 16), 0);
    exe::Game_NotifyPlayerLeft(g_E188A8, child_D50);
    peer->field_D50.address = 0;
    auto* object_26 = g_F8A2FC.get();
    if (object_26->field_4D != 0) {
        const s32 value_84 = child_D50->field_84;
        at<s32>(&string2, 8) = child_D50->field_80;
        at<s32>(&string2, 12) = value_84;
        exe::XLiveSession_RemoveRemotePlayer(&object_26->field_2098, advance(&string2, 8));
    }
    auto* sessionInfo = &self->field_100;
    exe::SessionInfo_RecountSlots(sessionInfo);
    auto* game2 = g_E188A8.get();
    const s32 state = game2->state;
    if (state == 13 || state == 10 || state == 16) {
        auto* characters = string2.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_F1B03C);
        const s32 value = at<s32>(game2, string.length * 4 + 6348) + 88 - s32(addressOf(characters));
        s32 characters2{};
        do {
            characters2 = *characters;
            characters[value] = u8(characters2);
            ++characters;
        } while (u8(characters2) != 0);
    }
    const float averagePeerQuality = exe::Session_AveragePeerQuality(&self->clientStage9c);
    const s32 value_170 = self->field_170;
    const s32 value_12D = self->field_12D;
    const s32 value_12C = self->field_12C;
    void* p = &self->field_130;
    const s32 value_129 = self->field_129;
    const s32 value_127 = self->field_127;
    const s32 value_169 = self->field_169;
    const s32 value_12A = self->field_12A;
    const s32 value_128 = self->field_128;
    auto* buildServerInfo = exe::SessionMessage05_BuildServerInfo(advance(&string2, 44), value_128, value_12A, sessionInfo, value_169, value_127, value_129, value_12C, value_12D, p, value_170, self->field_174, averagePeerQuality);
    exe::SessionTransport_BroadcastExcept(self->transport, buildServerInfo, 0);
    const s32 value2 = s8(self->field_12A);
    const s32 value3 = s8(self->field_127);
    const s32 value4 = s8(self->field_128);
    exe::function_4254B0_6(value2, kText_MMultiPlayer_ServerRemovePlayer_slot_d_d, value4, value3, value2, s8(self->field_129), s8(self->field_12B));
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::Session_PostSystemChatLine(8, 8, 0, &string2, &string);
    string.destroy();
    string2.destroy();
}

// 770870
void Session_SendHintMessage(Session* self, String* string) {
    if (self->role == 1) {
        SessionMessage34 sessionMessage34{};
        auto* constructWithString = exe::SessionMessage34_ConstructWithString(&sessionMessage34, string);
        exe::SessionTransport_BroadcastExcept(self->transport, constructWithString, 0);
        exe::SessionMessage34_Destroy(&sessionMessage34);
    }
}

// 7708E0
void Session_ShowChatText(Session* self, s32 extra, Object_30* object, s32 arg2) {
    if (self->role != 1) {
        s32 value_4 = object->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_F1B03C;
        exe::Game_SetCommandLineText(g_E188A8, value_4);
        auto* object_31 = g_E198B4.get();
        if (object_31 && object_31->multiGameLobby_48) {
            exe::MultiGameLobby_SelectMapByName(object_31->multiGameLobby_48, object, arg2);
            exe::MultiGameLobby_OnSceneIndexReceived(g_E198B4->multiGameLobby_48, extra);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_7708E0(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ShowChatText(incoming<Session*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_30*>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_ReceiveMovCamRefPosRadius), "auto_network", "Session_ReceiveMovCamRefPosRadius", GAME_STDCALL(Session_ReceiveMovCamRefPosRadius)},
    {EXE_ROW(fn::network::fn_76F7B0), "auto_network", "function_76F7B0", GAME_MEMBER(function_76F7B0)},
    {EXE_ROW(fn::network::fn_76F8A0), "auto_network", "function_76F8A0", GAME_MEMBER(function_76F8A0)},
    {EXE_ROW(fn::network::BSP_SessionMessage33_ConstructChat), "auto_network", "SessionMessage33_ConstructChat", GAME_MEMBER(SessionMessage33_ConstructChat)},
    {EXE_ROW(fn::network::BSP_SessionMessage34_ConstructWithString), "auto_network", "SessionMessage34_ConstructWithString", GAME_MEMBER(SessionMessage34_ConstructWithString)},
    {EXE_ROW(fn::menu::setSession), "auto_network", "Session_SetMode", GAME_MEMBER(Session_SetMode)},
    {EXE_ROW(fn::network::BSP_Session_FlushOutboundStep), "auto_network", "Session_FlushOutboundStep", GAME_MEMBER(Session_FlushOutboundStep)},
    {EXE_ROW(fn::network::BSP_Session_UpdateClientClockScale), "auto_network", "Session_UpdateClientClockScale", GAME_MEMBER(Session_UpdateClientClockScale)},
    {EXE_ROW(fn::network::BSP_Session_HostRemovePeerPlayer), "auto_network", "Session_HostRemovePeerPlayer", GAME_MEMBER(Session_HostRemovePeerPlayer)},
    {EXE_ROW(fn::session::sendHintMessage), "auto_network", "Session_SendHintMessage", GAME_MEMBER(Session_SendHintMessage)},
    {s32(game::exe::fn::hud::BSP_Session_ShowChatText), "auto_network", "Session_ShowChatText", enter_7708E0},
};
extern "C" const x32::Fn k3a_0076F630 = GAME_STDCALL(Session_ReceiveMovCamRefPosRadius); extern "C" void k3_0076F630(x32::Cpu& c) { k3a_0076F630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076FAD0 = GAME_MEMBER(Session_SetMode); extern "C" void k3_0076FAD0(x32::Cpu& c) { k3a_0076FAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076FFC0 = GAME_MEMBER(Session_FlushOutboundStep); extern "C" void k3_0076FFC0(x32::Cpu& c) { k3a_0076FFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F8A0 = GAME_MEMBER(function_76F8A0); extern "C" void k3_0076F8A0(x32::Cpu& c) { k3a_0076F8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F8C0 = GAME_MEMBER(SessionMessage33_ConstructChat); extern "C" void k3_0076F8C0(x32::Cpu& c) { k3a_0076F8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F9E0 = GAME_MEMBER(SessionMessage34_ConstructWithString); extern "C" void k3_0076F9E0(x32::Cpu& c) { k3a_0076F9E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007700E0 = GAME_MEMBER(Session_UpdateClientClockScale); extern "C" void k3_007700E0(x32::Cpu& c) { k3a_007700E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
