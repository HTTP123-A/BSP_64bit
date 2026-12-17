// xnetwork76c560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76c560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76c560e {
namespace {
// 76C560
bool Session_AllRemotePlayersInState(Session* self) {
    auto* game2 = g_E188A8.get();
    const s32 localSlot = game2->localSlot;
    auto* object = &game2->field_750;
    s32 value = 0;
    for (;;) {
        if (object->field_14 != localSlot && object->field_0 != 0 && object->field_1 == 0 && object->session_9C.get() != self) {
            return false;
        }
        ++value;
        object = advance(object, 280);
        if (value >= 8) return true;
    }
}

// 76C5A0
s32 Session_ClearReceiveQueue(Session* self) {
    s32 value_250 = self->field_250;
    for (auto* child_24C = self->field_24C.get(); child_24C != advance(self->field_24C.get(), value_250 * 4); child_24C = advance(child_24C, 4)) {
        auto* child_0 = child_24C->field_0.get();
        if (child_0) callVirtual(child_0, 0, {1});
        value_250 = self->field_250;
    }
    self->field_250 = 0;
    return value_250;
}

// 76C600
// to polish: block left with break
void Session_DrainMessageQueue(Session* self) {
    if (self->field_250 > 0) {
        auto* child_24C = self->field_24C.get();
        s32 local{};
        Object_6* child_0{};
        Object_5* object{};
        s32 value_10{};
        Object_5* object2{};
        s32 state{};
        s32 value_C{};
        while (child_24C != advance(self->field_24C.get(), self->field_250 * 4)) {
            bool leave = false;
            do {
                child_0 = child_24C->field_0.get();
                object = as<Object_5>(&child_24C->field_4);
                self->field_258.address = addressOf(object);
                local = 2;
                if (g_E188A8 && child_0) {
                    exe::Session_DispatchQueuedMessage(child_0, &local);
                    if (local == 0) {
                        state = g_E188A8->state;
                        if (state < 10) {
                            value_C = child_0->field_C;
                            if (value_C > 0) {
                                value_10 = child_0->field_10;
                                exe::function_4254B0(value_10, kText_multi_msg_s_from_tick_d_is_dropped_in_ga, table_E0AB68[value_10], value_C, state);
                                local = 2;
                                break;
                            }
                        }
                        child_24C = object;
                        leave = true;
                        break;
                    }
                }
            } while (false);
            if (!leave) {
                auto* object3 = advance(self->field_24C.get(), self->field_250 * 4 + -4);
                if (child_24C != object3) {
                    auto* object4 = child_24C;
                    do {
                        object4->field_0.address = object4->field_4.address;
                        object4 = advance(object4, 4);
                        object2 = advance(self->field_24C.get(), self->field_250 * 4 + -4);
                    } while (object4 != object2);
                }
                --self->field_250;
                if (local == 2 && child_0) callVirtual(child_0, 0, {1});
            }
        }
    }
    self->field_258.address = 0;
}

// 76C740
s32 SessionHostInfo_Classify(Object_7* info14, s32* host) {
    info14->field_14 = info14->field_8->field_D50;
    s32 result = callVirtual<s32>(info14, 3, {2});
    if (u8(result) == 0) {
        result = callVirtual<s32>(info14, 3, {3});
        if (u8(result) == 0) {
            *host = 0;
            return result;
        }
    }
    *host = 2;
    return result;
}

// 76C790
void Session_KickPlayerPeer(Session* self, Object_9* host) {
    exe::SessionTransport_KickPeer(self->transport, host->field_50, 1);
}

// 76C840
// to polish: 2 places without a name
void Session_HostSelectPlayer(Session* self, s32 arg1, s32 arg2) {
    auto* game2 = g_E188A8.get();
    SessionMessage sessionMessage{};
    if (arg2 == -1 || pointer<u8>(at<s32>(game2, arg2 * 4 + 6348))[9] != 0) {
        const s32 value = arg1 * 280;
        auto* object = as<Object_4>(&game2->items_748[value]);
        if (at<u8>(&game2->field_750, value) != 0 && object->field_9 == 0) {
            const s32 value_20 = object->field_20;
            if (value_20 >= 0) {
                exe::Game_RestoreMissionParticipantRecord(game2, value_20);
                exe::SessionMessage_ConstructBase(&sessionMessage.entries, 25);
                sessionMessage.field_24 = 1;
                sessionMessage.entries = kTable_Session;
                sessionMessage.field_38 = -1;
                sessionMessage.field_3C = value_20;
                exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage.entries, 0);
                game2 = g_E188A8.get();
                if (arg1 == game2->localSlot) {
                    exe::Game_SetLocalPlayerSlot(game2, -1);
                    game2 = g_E188A8.get();
                }
            }
            if (arg2 != -1) {
                exe::Game_BindParticipantRecordToSlot(game2, object, arg2);
                exe::SessionMessage_ConstructBase(&sessionMessage, 25);
                sessionMessage.field_4 = 1;
                sessionMessage.vtable = kTable_Session;
                sessionMessage.name = arg1;
                sessionMessage.direction = arg2;
                exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
                auto* game3 = g_E188A8.get();
                const s32 localSlot = game3->localSlot;
                sessionMessage.vtable = kTable_SessionMessageRoot;
                if (arg1 == localSlot) {
                    exe::Game_SetLocalPlayerSlot(game3, arg2);
                    auto* object_11 = g_E198B4.get();
                    if (object_11 && object_11->multiGameLobby_48) exe::MultiGameLobby_OnLocalSlotChanged(object_11->multiGameLobby_48);
                }
            }
        }
    }
}

// 76C9C0
void Session_BroadcastMultiSettings(Session* self, s32 arg1) {
    struct { SessionMessage part; u8 rest[16]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::SessionMessage_ConstructBase(&sessionMessage, 23);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage23;
    std::memcpy(&sessionMessage.name, pointer<void>(arg1), 56u);
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76CA40
void Session_SetPlayerReady(Session* self, s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = u8(arg2);
    auto* object = as<Object_12>(advance(g_E188A8.get(), arg1 * 280 + 1864));
    object->field_C = u8(value);
    object->field_10 = 65533;
    object->field_18 = 0;
    object->field_D = u8(arg3);
    if (self->role != 1) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 29);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session_;
    sessionMessage.name = arg1;
    part<u8>(sessionMessage.direction, 0) = u8(value);
    part<u8>(sessionMessage.direction, 1) = u8(arg3);
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76CAF0
void Session_ReceiveReadyPlayer(Session* self, Object_13* object, u32) {
    if (self->role != 1 || g_E188A8->state == 8) {
        exe::Session_SetPlayerReady(self, object->field_18, object->field_1C, object->field_1D);
    }
}

// 76CB30
void Session_ReceivePlayerUnlockUnit(Session* self, SessionMessage* sessionMessage) {
    at<s32>(&g_E188A8->field_750, sessionMessage->name * 280 + 264) = sessionMessage->direction;
    const s32 direction = sessionMessage->direction;
    exe::function_4254B0_3(direction, kText_UNLOCK_CLASS_received_Player_d_unlock_cl, sessionMessage->name, direction);
    if (g_E188A8->sessionMode == 1) exe::SessionTransport_BroadcastExcept(self->transport, sessionMessage, 0);
}

// 76CC20
void Session_ReceiveAiEnable(Session* self, Object_14* object) {
    exe::Session_SetSlotAiEnabled(self, object->field_18, object->field_1C);
}

// 76CCD0
void Session_ReceiveAiSkillLevel(Session* self, Object_15* object) {
    exe::Session_SetSlotAiSkillLevel(self, object->field_18, object->field_1C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_AllRemotePlayersInState), "auto_network", "Session_AllRemotePlayersInState", GAME_MEMBER(Session_AllRemotePlayersInState)},
    {EXE_ROW(fn::network::Session_ClearReceiveQueue), "auto_network", "Session_ClearReceiveQueue", GAME_MEMBER(Session_ClearReceiveQueue)},
    {EXE_ROW(fn::network::BSP_Session_DrainMessageQueue), "auto_network", "Session_DrainMessageQueue", GAME_MEMBER(Session_DrainMessageQueue)},
    {EXE_ROW(fn::network::SessionHostInfo_Classify), "auto_network", "SessionHostInfo_Classify", GAME_STDCALL(SessionHostInfo_Classify)},
    {EXE_ROW(fn::network::BSP_Session_KickPlayerPeer), "auto_network", "Session_KickPlayerPeer", GAME_MEMBER(Session_KickPlayerPeer)},
    {EXE_ROW(fn::network::BSP_Session_HostSelectPlayer), "auto_network", "Session_HostSelectPlayer", GAME_MEMBER(Session_HostSelectPlayer)},
    {EXE_ROW(fn::network::BSP_Session_BroadcastMultiSettings), "auto_network", "Session_BroadcastMultiSettings", GAME_MEMBER(Session_BroadcastMultiSettings)},
    {EXE_ROW(fn::network::BSP_Session_SetPlayerReady), "auto_network", "Session_SetPlayerReady", GAME_MEMBER(Session_SetPlayerReady)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveReadyPlayer), "auto_network", "Session_ReceiveReadyPlayer", GAME_MEMBER(Session_ReceiveReadyPlayer)},
    {EXE_ROW(fn::network::BSP_Session_ReceivePlayerUnlockUnit), "auto_network", "Session_ReceivePlayerUnlockUnit", GAME_MEMBER(Session_ReceivePlayerUnlockUnit)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveAiEnable), "auto_network", "Session_ReceiveAiEnable", GAME_MEMBER(Session_ReceiveAiEnable)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveAiSkillLevel), "auto_network", "Session_ReceiveAiSkillLevel", GAME_MEMBER(Session_ReceiveAiSkillLevel)},
};
extern "C" const x32::Fn k3a_0076C600 = GAME_MEMBER(Session_DrainMessageQueue); extern "C" void k3_0076C600(x32::Cpu& c) { k3a_0076C600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076C790 = GAME_MEMBER(Session_KickPlayerPeer); extern "C" void k3_0076C790(x32::Cpu& c) { k3a_0076C790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076C840 = GAME_MEMBER(Session_HostSelectPlayer); extern "C" void k3_0076C840(x32::Cpu& c) { k3a_0076C840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076C9C0 = GAME_MEMBER(Session_BroadcastMultiSettings); extern "C" void k3_0076C9C0(x32::Cpu& c) { k3a_0076C9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076CA40 = GAME_MEMBER(Session_SetPlayerReady); extern "C" void k3_0076CA40(x32::Cpu& c) { k3a_0076CA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076CAF0 = GAME_MEMBER(Session_ReceiveReadyPlayer); extern "C" void k3_0076CAF0(x32::Cpu& c) { k3a_0076CAF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076CB30 = GAME_MEMBER(Session_ReceivePlayerUnlockUnit); extern "C" void k3_0076CB30(x32::Cpu& c) { k3a_0076CB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076CC20 = GAME_MEMBER(Session_ReceiveAiEnable); extern "C" void k3_0076CC20(x32::Cpu& c) { k3a_0076CC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076CCD0 = GAME_MEMBER(Session_ReceiveAiSkillLevel); extern "C" void k3_0076CCD0(x32::Cpu& c) { k3a_0076CCD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076C560 = GAME_MEMBER(Session_AllRemotePlayersInState); extern "C" void k3_0076C560(x32::Cpu& c) { k3a_0076C560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
