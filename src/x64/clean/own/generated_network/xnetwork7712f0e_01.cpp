// xnetwork7712f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7712f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork7712f0e {
namespace {
// 7712F0
void Session_ClientEnterPlay(Session* self) {
    auto* fallbackTransport = self->fallbackTransport.get();
    if (fallbackTransport->field_9C >= 8) return;
    fallbackTransport->field_9C = 8;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        at<u8>(object_4->items_18CC[value_18EC], 25) = 0;
        object_4 = g_E188A8.get();
    }
    object_4->field_193C = 0;
    exe::InGameInterface_StoreField1C(g_E198C4->inGameInterface_40, 0);
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 7);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage07;
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
}

// 7713A0
// to polish: block left with break
float Session_UpdateStartGate(Session* self, float x1) {
    const s32 role = self->role;
    if (role == 0) return x1;
    auto* object_4 = g_E188A8.get();
    if (object_4) {
        const s32 value_18EC = object_4->field_18EC;
        auto* p = as<Ref<SessionStartGate>>(advance(object_4, value_18EC * 4 + 6348));
        if (object_4->items_18CC[value_18EC]) {
            auto* p2 = (*p).get();
            if (s16(p2->field_10) > 0) return x1;
            struct { SessionMessage17 part; u8 rest[20]; } sessionMessage17_{};
            SessionMessage17& sessionMessage17 = sessionMessage17_.part;
            do {
                if (role == 1) {
                    if (exe::SessionStartGate_TickCounter(p2)) {
                        auto* object = &g_E188A8->field_18D0;
                        s32 value = 0;
                        s32 value2 = 2;
                        for (;;) {
                            Object_10* object2 = pointer<Object_10>(at<s32>(object, -4));
                            if (object2->field_9 == 0 && s16(object2->field_10) <= 0) ++value;
                            auto* child_0 = object->field_0.get();
                            if (child_0->field_9 == 0 && s16(child_0->field_10) <= 0) ++value;
                            auto* child_4 = object->field_4.get();
                            if (child_4->field_9 == 0 && s16(child_4->field_10) <= 0) ++value;
                            auto* child_8 = object->field_8.get();
                            if (child_8->field_9 == 0 && s16(child_8->field_10) <= 0) ++value;
                            object = advance(object, 16);
                            const s32 value3 = value2 - 1;
                            if (value2 == 1) break;
                            value2 = value3;
                        }
                        if (value <= 1) {
                            auto* object_14 = g_E19698.get();
                            if (object_14 && object_14->field_5 != 0) {
                                const float x_10 = object_14->field_10;
                                auto* result = callVirtual<Object_15*>(g_1090AB0.get(), 8, {&sessionMessage17});
                                if (3.0f > float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))) - x_10) break;
                            }
                            exe::Session_BroadcastStartGateState(self);
                            exe::MissionClock_ResetState(0);
                            if (g_F88C30 != 0) exe::PowerUpManager_BroadcastCommandBuildingBindings();
                            auto* construct = exe::SessionMessage17_Construct(&sessionMessage17);
                            exe::SessionTransport_BroadcastExcept(self->transport, construct, 0);
                            auto* transport = self->transport.get();
                            if (!transport) transport = self->fallbackTransport.get();
                            exe::SessionTransport_FlushPeerBuffers(transport);
                            auto* object_42 = g_E188A8.get();
                            object_42->items_18CC[object_42->field_18EC]->field_10 = 1;
                        }
                    }
                }
                else if (exe::SessionStartGate_TickCounter(p2)) {
                    auto* object_142 = g_E19698.get();
                    if (object_142 && object_142->field_5 != 0) {
                        const float x_102 = object_142->field_10;
                        auto* result2 = callVirtual<Object_16*>(g_1090AB0.get(), 8, {&sessionMessage17});
                        if (3.0f > float(double(std::int64_t(result2->field_0)) / double(std::int64_t(result2->field_8))) - x_102) break;
                    }
                    exe::Session_SendMessageToSecondaryFirstPeer(self, exe::SessionMessage17_Construct(&sessionMessage17));
                }
            } while (false);
            auto* object_43 = g_E188A8.get();
            const s32 value_10 = object_43->items_18CC[object_43->field_18EC]->field_10;
            if (value_10 == 65534) return x1;
        }
    }
    return 0.0f;
}

// 7717A0
void Session_HostRefreshScene(Session* self, s32 arg1) {
    auto* object_4 = g_E188A8.get();
    struct { SessionMessage08 part; u8 rest[44]; } sessionMessage08_{};
    SessionMessage08& sessionMessage08 = sessionMessage08_.part;
    if (object_4) {
        s32 value_8{};
        s32 value_82{};
        Object_25* child_42{};
        Object_25* child_4{};
        for (s32 i = 0; i < object_4->field_5F0; ++i) {
            bool leave = false;
            auto* child_5F4 = object_4->field_5F4.get();
            if (i > 0) {
                auto* object = child_5F4;
                s32 value = i;
                bool leave2 = false;
                while (object) {
                    child_4 = object->field_4.get();
                    if (!child_4) {
                        child_4 = object;
                        value_8 = child_4->field_8;
                        leave = true;
                        break;
                    }
                    --value;
                    if (value <= 0) {
                        leave2 = true;
                        break;
                    }
                    object = child_4;
                }
                if (!leave && !leave2) {
                    value_8 = 0;
                    leave = true;
                }
            }
            else {
                child_4 = child_5F4;
            }
            if (!leave) value_8 = !child_4 ? 0 : child_4->field_8;
            bool leave3 = false;
            if (i > 0) {
                s32 value2 = i;
                bool leave4 = false;
                while (child_5F4) {
                    child_42 = child_5F4->field_4.get();
                    if (!child_42) {
                        child_42 = child_5F4;
                        value_82 = child_42->field_8;
                        leave3 = true;
                        break;
                    }
                    --value2;
                    if (value2 <= 0) {
                        leave4 = true;
                        break;
                    }
                    child_5F4 = child_42;
                }
                if (!leave3 && !leave4) {
                    value_82 = 0;
                    leave3 = true;
                }
            }
            else {
                child_42 = child_5F4;
            }
            if (!leave3) value_82 = !child_42 ? 0 : child_42->field_8;
            exe::Session_SendMessageToNonlocalPeer(self, arg1, exe::SessionMessage08_BuildSceneName(&sessionMessage08, i, value_82 + 2316, value_8 + 2336));
            exe::SessionMessage08_Destroy(&sessionMessage08);
            object_4 = g_E188A8.get();
        }
        if (object_4->field_5FC != 0) {
            const s32 value3 = object_4->field_5FC + 2316;
            exe::Session_SendMessageToNonlocalPeer(self, arg1, exe::SessionMessage09_BuildSceneIndex(&sessionMessage08.field_2C, object_4->field_60C, value3, object_4->field_2060, object_4->field_2064));
            exe::SessionMessage09_Destroy(&sessionMessage08.field_2C);
        }
    }
}

// 7718F0
void Session_RequestSelectPlayer(Session* self, MultiGameLobby* multiGameLobby, s32 arg2) {
    if (self->role == 1) {
        exe::Session_HostSelectPlayer(self, multiGameLobby, arg2);
        return;
    }
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 25);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session;
    sessionMessage.name.address = addressOf(multiGameLobby);
    sessionMessage.direction = arg2;
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
}

// 771990
// to polish: 4 places without a name
void Session_SwapSlotRequest(Session* self, s32 extra, MultiGameLobby* multiGameLobby, s32 arg2) {
    auto* object_4 = g_E188A8.get();
    if (arg2 == object_4->field_18EC) {
        exe::MultiGameLobby_PromptSwapSlotRequest(multiGameLobby, arg2, extra);
        return;
    }
    SessionMessage28 sessionMessage28{};
    if (self->role != 1) {
        exe::SessionMessage_ConstructBase(&sessionMessage28.field_20, 26);
        sessionMessage28.field_20.field_4 = 1;
        sessionMessage28.field_20.name.address = addressOf(multiGameLobby);
        sessionMessage28.field_20.direction = arg2;
        sessionMessage28.field_20.vtable = kTable_SessionMessage26;
        exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage28.field_20);
        return;
    }
    s32 value = at<s32>(object_4->items_18CC[arg2], 80);
    SessionMessage28* buildSwapSlotRefuse{};
    if (value == 0) {
        value = at<s32>(object_4, s32(addressOf(multiGameLobby)) * 280 + 1944);
        if (value == 0) return;
        buildSwapSlotRefuse = exe::SessionMessage28_BuildSwapSlotRefuse(&sessionMessage28, multiGameLobby, arg2);
    }
    else {
        exe::SessionMessage_ConstructBase(&sessionMessage28, 26);
        sessionMessage28.field_4 = 1;
        sessionMessage28.multiGameLobby_18.address = addressOf(multiGameLobby);
        sessionMessage28.field_1C = arg2;
        sessionMessage28.field_0 = kTable_SessionMessage26;
        buildSwapSlotRefuse = &sessionMessage28;
    }
    exe::Session_SendMessageToNonlocalPeer(self, value, buildSwapSlotRefuse);
}

// 771AC0
// to polish: 11 places without a name
void Session_SwapSlotAccept(Session* self, s32 extra, MultiGameLobby* multiGameLobby, s32 arg2) {
    struct { String part; u8 rest[40]; } string_{};
    String& string = string_.part;
    if (self->role == 1) {
        auto* object_4 = g_E188A8.get();
        auto* child_18CC = as<Object_29>(object_4->items_18CC[arg2].get());
        const s32 value = s32(addressOf(multiGameLobby)) * 280;
        auto* object = as<Object_6>(&object_4->items_748[value]);
        if (at<u8>(object_4, value + 1872) != 0 && object->field_9 == 0 && child_18CC->field_8 != 0 && child_18CC->field_9 == 0) {
            const s32 value_20 = object->field_20;
            exe::Session_HostSelectPlayer(self, multiGameLobby, -1);
            exe::Session_HostSelectPlayer(self, child_18CC->multiGameLobby_1C, value_20);
            exe::Session_HostSelectPlayer(self, multiGameLobby, arg2);
            exe::NativeString_Assign(advance(&string, 8), &object->field_58);
            exe::NativeString_Assign(&string, &child_18CC->field_58);
            exe::Session_PostSystemChatLine(8, 6, multiGameLobby, &string, advance(&string, 8));
            string.destroy();
            advance(&string, 8)->destroy();
        }
    }
    else {
        exe::SessionMessage_ConstructBase(advance(&string, 16), 27);
        at<s32>(&string, 20) = 1;
        at<s32>(&string, 40) = addressOf(multiGameLobby);
        at<s32>(&string, 44) = arg2;
        at<s32>(&string, 16) = kTable_SessionMessage27;
        exe::Session_SendMessageToSecondaryFirstPeer(self, advance(&string, 16));
        at<s32>(&string, 16) = kTable_SessionMessageRoot;
    }
    auto* object_42 = g_E188A8.get();
    if (multiGameLobby == object_42->multiGameLobby_18C8.get() || arg2 == object_42->field_18EC) {
        auto* menuManager = g_E198B4.get();
        if (menuManager && menuManager->multiGameLobby_48) {
            exe::MultiGameLobby_OnLocalSlotChanged(menuManager->multiGameLobby_48);
            menuManager = g_E198B4.get();
        }
        if (g_E198AC && menuManager && exe::MenuManager_HasScreen(menuManager, 11, 0)) {
            exe::TacticalLibraryScreen_Leave(g_E198AC->tacticalLibraryScreen_70, extra);
        }
    }
}

// 771CC0
// to polish: 2 places without a name
void Session_SwapSlotRefuse(Session* self, MultiGameLobby* multiGameLobby, s32 arg2) {
    auto* object_4 = g_E188A8.get();
    if (multiGameLobby == object_4->multiGameLobby_18C8.get()) {
        exe::MultiGameLobby_ShowSwapSlotRefused(arg2, self);
        return;
    }
    SessionMessage sessionMessage{};
    if (self->role != 1) {
        exe::SessionMessage_ConstructBase(&sessionMessage.entries, 28);
        sessionMessage.field_24 = 1;
        sessionMessage.multiGameLobby_38.address = addressOf(multiGameLobby);
        sessionMessage.field_3C = arg2;
        sessionMessage.entries = kTable_SessionMessage28;
        exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage.entries);
        return;
    }
    const s32 value = at<s32>(object_4, s32(addressOf(multiGameLobby)) * 280 + 1944);
    if (value == 0) return;
    exe::SessionMessage_ConstructBase(&sessionMessage, 28);
    sessionMessage.field_4 = 1;
    sessionMessage.name.address = addressOf(multiGameLobby);
    sessionMessage.direction = arg2;
    sessionMessage.vtable = kTable_SessionMessage28;
    exe::Session_SendMessageToNonlocalPeer(self, value, &sessionMessage);
}

// 771DD0
void Session_RequestPlayerReady(Session* self, MultiGameLobby* multiGameLobby, s32 arg2, s32 arg3) {
    const s32 role = self->role;
    if (role == 1) {
        exe::Session_SetPlayerReady(self, multiGameLobby, arg2, arg3);
        return;
    }
    if (role != 2) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 29);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session_;
    sessionMessage.name.address = addressOf(multiGameLobby);
    part<u8>(sessionMessage.direction, 0) = u8(arg2);
    part<u8>(sessionMessage.direction, 1) = u8(arg3);
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
}

// 771E80
void Session_RequestSlotAiEnable(Session* self, MultiGameLobby* multiGameLobby, s32 arg2) {
    const s32 role = self->role;
    if (role == 1) {
        exe::Session_SetSlotAiEnabled(self, multiGameLobby, arg2);
        return;
    }
    if (role != 2) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 30);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session__;
    sessionMessage.name.address = addressOf(multiGameLobby);
    part<u8>(sessionMessage.direction, 0) = u8(arg2);
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
}

// 771F20
void Session_RequestPlayerSurrender(Session* self, MultiGameLobby* multiGameLobby, s32 arg2) {
    const s32 role = self->role;
    if (role == 1) {
        exe::Session_SetPlayerSurrender(self, multiGameLobby, arg2);
        return;
    }
    if (role != 2) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 32);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session___;
    sessionMessage.name.address = addressOf(multiGameLobby);
    part<u8>(sessionMessage.direction, 0) = u8(arg2);
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
}

// 771FC0
void Session_ReceiveLetsPlay(Session* self, Object_32* object, u32) {
    if (self->role != 2) {
        object->field_14->field_10 = 1;
        return;
    }
    self->field_248 = 2;
    exe::MissionClock_ResetState(0);
    auto* object_4 = g_E188A8.get();
    object_4->items_18CC[object_4->field_18EC]->field_10 = 1;
    exe::Session_ClientEnterPlay(self);
}

// ---- functions whose arguments come in registers
void enter_771990(Cpu& c) { enterPrivate(c, 2, [&] { return Session_SwapSlotRequest(incoming<Session*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<MultiGameLobby*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_771AC0(Cpu& c) { enterPrivate(c, 2, [&] { return Session_SwapSlotAccept(incoming<Session*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<MultiGameLobby*>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_ClientEnterPlay), "auto_network", "Session_ClientEnterPlay", GAME_MEMBER(Session_ClientEnterPlay)},
    {EXE_ROW(fn::network::Session_UpdateStartGate), "auto_network", "Session_UpdateStartGate", GAME_MEMBER(Session_UpdateStartGate)},
    {EXE_ROW(fn::network::BSP_Session_HostRefreshScene), "auto_network", "Session_HostRefreshScene", GAME_MEMBER(Session_HostRefreshScene)},
    {EXE_ROW(fn::network::BSP_Session_RequestSelectPlayer), "auto_network", "Session_RequestSelectPlayer", GAME_MEMBER(Session_RequestSelectPlayer)},
    {s32(game::exe::fn::network::BSP_Session_SwapSlotRequest), "auto_network", "Session_SwapSlotRequest", enter_771990},
    {s32(game::exe::fn::network::BSP_Session_SwapSlotAccept), "auto_network", "Session_SwapSlotAccept", enter_771AC0},
    {EXE_ROW(fn::network::BSP_Session_SwapSlotRefuse), "auto_network", "Session_SwapSlotRefuse", GAME_MEMBER(Session_SwapSlotRefuse)},
    {EXE_ROW(fn::network::BSP_Session_RequestPlayerReady), "auto_network", "Session_RequestPlayerReady", GAME_MEMBER(Session_RequestPlayerReady)},
    {EXE_ROW(fn::network::BSP_Session_RequestSlotAiEnable), "auto_network", "Session_RequestSlotAiEnable", GAME_MEMBER(Session_RequestSlotAiEnable)},
    {EXE_ROW(fn::render::BSP_Session_RequestPlayerSurrender), "auto_network", "Session_RequestPlayerSurrender", GAME_MEMBER(Session_RequestPlayerSurrender)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveLetsPlay), "auto_network", "Session_ReceiveLetsPlay", GAME_MEMBER(Session_ReceiveLetsPlay)},
};
extern "C" const x32::Fn k3a_00771CC0 = GAME_MEMBER(Session_SwapSlotRefuse); extern "C" void k3_00771CC0(x32::Cpu& c) { k3a_00771CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00771E80 = GAME_MEMBER(Session_RequestSlotAiEnable); extern "C" void k3_00771E80(x32::Cpu& c) { k3a_00771E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00771FC0 = GAME_MEMBER(Session_ReceiveLetsPlay); extern "C" void k3_00771FC0(x32::Cpu& c) { k3a_00771FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007712F0 = GAME_MEMBER(Session_ClientEnterPlay); extern "C" void k3_007712F0(x32::Cpu& c) { k3a_007712F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007717A0 = GAME_MEMBER(Session_HostRefreshScene); extern "C" void k3_007717A0(x32::Cpu& c) { k3a_007717A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007718F0 = GAME_MEMBER(Session_RequestSelectPlayer); extern "C" void k3_007718F0(x32::Cpu& c) { k3a_007718F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00771DD0 = GAME_MEMBER(Session_RequestPlayerReady); extern "C" void k3_00771DD0(x32::Cpu& c) { k3a_00771DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00771F20 = GAME_MEMBER(Session_RequestPlayerSurrender); extern "C" void k3_00771F20(x32::Cpu& c) { k3a_00771F20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00771990 = &::game::xnetwork7712f0e::enter_771990; extern "C" void k3_00771990(x32::Cpu& c) { k3a_00771990(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00771AC0 = &::game::xnetwork7712f0e::enter_771AC0; extern "C" void k3_00771AC0(x32::Cpu& c) { k3a_00771AC0(c); }   // K3 direct target (batch 6: adapter of this module)
