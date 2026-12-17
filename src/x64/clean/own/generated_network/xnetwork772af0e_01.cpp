// xnetwork772af0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork772af0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork772af0e {
namespace {
// 772AF0
void Session_SendToRemotePlayer(Session* self, s32 arg1, Object_4* object) {
    if (g_E188A8->field_1EF0.role != 2) {
        const s32 value_50 = object->field_50;
        if (value_50 != 0 && object->field_8 != 0) exe::Session_SendMessageToNonlocalPeer(self, value_50, arg1);
    }
}

// 772B30
void Session_BroadcastCountdownText(Session* self, s32 arg1, float x2, float x3) {
    SessionMessage sessionMessage{};
    auto* constructText = exe::SessionMessage_COUNTDOWN_ConstructText(&sessionMessage, arg1, x2, x3);
    exe::SessionTransport_BroadcastExcept(self->transport, constructText, 0);
    exe::SessionMessage_COUNTDOWN_Destruct(&sessionMessage);
}

// 772BB0
void Session_SetRemoteVoice(Session* self, s32 arg1, s32 arg2, s32 arg3) {
    SessionMessage sessionMessage{};
    if (self->role == 1) {
        auto* playerByXuid = exe::Session_FindPlayerByXuid(arg1, arg2);
        const s32 value = !playerByXuid ? 0 : playerByXuid->field_50;
        if (u8(arg3) == 0) {
            exe::SessionMessage_ConstructBase(&sessionMessage, 39);
            sessionMessage.field_4 = 1;
            sessionMessage.vtable = kTable_SessionMessage39;
            sessionMessage.name = arg1;
            sessionMessage.direction = arg2;
            exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, value);
        }
        else {
            exe::SessionMessage_ConstructBase(&sessionMessage, 38);
            sessionMessage.field_4 = 1;
            sessionMessage.vtable = kTable_SessionMessage38;
            sessionMessage.name = arg1;
            sessionMessage.direction = arg2;
            exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, value);
        }
    }
    else {
        SessionMessage* sessionMessage2{};
        if (u8(arg3) == 0) {
            exe::SessionMessage_ConstructBase(&sessionMessage.entries, 39);
            sessionMessage.field_24 = 1;
            sessionMessage.entries = kTable_SessionMessage39;
            sessionMessage.field_38 = arg1;
            sessionMessage.field_3C = arg2;
            sessionMessage2 = as<SessionMessage>(&sessionMessage.entries);
        }
        else {
            exe::SessionMessage_ConstructBase(&sessionMessage, 38);
            sessionMessage.field_4 = 1;
            sessionMessage.vtable = kTable_SessionMessage38;
            sessionMessage.name = arg1;
            sessionMessage.direction = arg2;
            sessionMessage2 = &sessionMessage;
        }
        exe::Session_SendMessageToSecondaryFirstPeer(self, sessionMessage2);
    }
    auto* playerByXuid2 = exe::Session_FindPlayerByXuid(arg1, arg2);
    if (playerByXuid2) playerByXuid2->field_89 = u8(arg3);
}

// 772D20
void Session_ServerReceiveAddRemoteVoice(Session* self, s32 extra, Object_9* object, u32) {
    exe::function_4254B0(extra, kText_P2P_VOICE___ServerReceiveAddRemoteVoice);
    auto* playerByXuid = exe::Session_FindPlayerByXuid(object->field_18, object->field_1C);
    if (playerByXuid) playerByXuid->field_89 = 1;
    exe::Session_SetRemoteVoice(self, object->field_18, object->field_1C, 1);
    callVirtual(g_F8A2FC.get(), 43, {object->field_18, object->field_1C});
}

// 772D80
void Session_ServerReceiveRemoveRemoteVoice(Session* self, s32 extra, Object_10* object, u32) {
    exe::function_4254B0(extra, kText_P2P_VOICE___ServerReceiveRemoveRemoteVoi);
    auto* playerByXuid = exe::Session_FindPlayerByXuid(object->field_18, object->field_1C);
    if (playerByXuid) playerByXuid->field_89 = 0;
    exe::Session_SetRemoteVoice(self, object->field_18, object->field_1C, 0);
    callVirtual(g_F8A2FC.get(), 44, {object->field_18, object->field_1C});
}

// 772EC0
// to polish: block left with break
void Session_OnPeerRemoved(Session* self, Object_11* peer) {
    Ref<Object_11> local2{};
    local2.address = addressOf(peer);
    if (self->role == 1) exe::GamePeerRows_RemovePeer(&self->clientStage9c, local2);
    auto* onlineStats_24C = self->onlineStats_24C.get();
    auto* onlineStats_24C2 = advance(self->onlineStats_24C.get(), self->field_250 * 4);
    if (onlineStats_24C != onlineStats_24C2) {
        OnlineStats* onlineStats{};
        do {
            auto* child_0 = onlineStats_24C->field_0.get();
            if (child_0->field_8.get() == local2.get()) {
                callVirtual(child_0, 0, {1});
                auto* onlineStats2 = advance(self->onlineStats_24C.get(), self->field_250 * 4 + -4);
                if (onlineStats_24C != onlineStats2) {
                    auto* onlineStats3 = onlineStats_24C;
                    do {
                        onlineStats3->field_0.address = onlineStats3->field_4.address;
                        onlineStats3 = advance(onlineStats3, 4);
                        onlineStats = advance(self->onlineStats_24C.get(), self->field_250 * 4 + -4);
                    } while (onlineStats3 != onlineStats);
                }
                --self->field_250;
            }
            else {
                onlineStats_24C = advance(onlineStats_24C, 4);
            }
            onlineStats_24C2 = self->onlineStats_24C.get();
        } while (onlineStats_24C != advance(onlineStats_24C2, self->field_250 * 4));
    }
    Object_12 local{};
    s32 value{};
    Object_11* local22{};
    do {
        auto* object_15 = g_F8A2FC.get();
        local22 = local2.get();
        if (object_15) {
            if (!local22) {
                value = kText_Remove_Empty_Peer;
                break;
            }
            auto* child_8 = local22->field_8.get();
            if (child_8) {
                callVirtual(object_15, 44, {child_8->field_28, child_8->field_2C});
                exe::VoiceMuteTable_Remove(&self->field_190, child_8->field_28, child_8->field_2C);
                const u32 result = callVirtual<u32>(g_F8A2FC.get(), 96);
                object_15 = g_F8A2FC.get();
                if (u8(result) != 0) {
                    callVirtual(object_15, 100, {(result & 0xFFFFFF00u) | (child_8->field_58 == 0)});
                    local.field_20 = 15;
                    local.field_1C = 0;
                    local.field_C = 0;
                    const s32 value_28 = child_8->field_28;
                    local.field_4 = child_8->field_2C;
                    local.field_0 = value_28;
                    exe::CharacterString_AssignCString(&local.field_8, child_8);
                    callVirtual(g_F8A2FC.get(), 87, {&local});
                    exe::function_76F280(&local);
                    object_15 = g_F8A2FC.get();
                }
            }
            onlineStats_24C2 = g_E188A8.get();
            if (onlineStats_24C2->field_218C == 0) {
                onlineStats_24C2 = callVirtual<OnlineStats*>(object_15, 103);
                if (u8(addressOf(onlineStats_24C2)) != 0) {
                    onlineStats_24C2 = local22->onlineStats_D50.get();
                    if (onlineStats_24C2 && onlineStats_24C2->field_1C < g_E188A8->field_18C8) {
                        const s32 value_DBF = local22->field_DBF;
                        exe::function_4254B0_2(value_DBF, kText_x_UnregisterKey_remove_peer, value_DBF);
                        onlineStats_24C2 = exe::function_A4D488(&local22->field_DB8);
                    }
                }
            }
        }
        value = !local22 ? kText_Remove_Empty_Peer : kText_Remove_Valid_Peer;
    } while (false);
    exe::function_4254B0(onlineStats_24C2, value);
    exe::NetworkConsoleSend_RequestDisconnectByIpv4(g_F8ABDC, &local22->field_D74, 2.0f);
    auto* transport = self->transport.get();
    if (!transport) transport = self->fallbackTransport.get();
    exe::function_76F6F0(&transport->field_8, &local2);
    if (local22) callVirtual(local22, 0, {1});
}

// 7735B0
void Session_HostClearAllSelections(Session* self) {
    s32 value = 0;
    s32 value2 = 0;
    for (;;) {
        if (g_E188A8->items_750[value] != 0) {
            exe::Session_RequestPlayerReady(self, value2, 0, 1);
            exe::Session_HostSelectPlayer(self, value2, -1);
        }
        value += 280;
        ++value2;
        if (value >= 2240) return;
    }
}

// 7740B0
Object_19* function_7740B0(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_19>(allocate(24u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* lanHostRecord = &allocate2->field_8;
    if (lanHostRecord) exe::LanHostRecord_CopyConstruct(lanHostRecord, arg3);
    return allocate2;
}

// 774150
Object_21* function_774150(Object_21* self, Object_22* object) {
    const u32 value_4 = object->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>((object->field_8 - s32(value_4)) / 10);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x19999999)) exe::function_42A000();
    const s32 result = exe::function_429390(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 10;
    const s32 value_8 = object->field_8;
    const u32 value_42 = object->field_4;
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_76EB40(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 774280
void function_774280(Object_24* self) {
    if (self->field_8 >= 2u) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        Object_25 local{};
        local.field_4.address = addressOf(child_0);
        auto* child_02 = child_0->field_0.get();
        auto* child_03 = self;
        for (;;) {
            auto* child_42 = self->field_4.get();
            if (child_02 == child_42) break;
            const s32 value_8 = child_0->field_8;
            const s32 value_82 = child_02->field_8;
            if (value_8 == value_82) {
                s32 stricmp{};
                if (value_8 == 0) {
                    stricmp = value_82 != 0 ? -1 : 0;
                }
                else if (value_82 == 0) {
                    stricmp = 1;
                }
                else {
                    stricmp = exe::stricmp(child_0->field_C, child_02->field_C);
                }
                if (stricmp == 0 && child_0->field_10 == child_02->field_10 && child_0->field_14 == child_02->field_14) {
                    auto* result = exe::function_773FD0(self, &local, child_03, child_02);
                    child_03 = result->field_0.get();
                    child_02 = result->field_4.get();
                    continue;
                }
            }
            auto* child_04 = child_02->field_0.get();
            child_0 = child_02;
            child_02 = child_04;
        }
    }
}

// 7746F0
// to polish: 7 places without a name
void Session_ReceiveSessionManager(Session* self, Object_28* object, u32) {
    const s32 value_18 = object->field_18;
    exe::function_4254B0_3(value_18, kText_ONLINE_SESSION_MANAGER_PlayerIndex_d_Sta, object->field_19, value_18);
    auto* onlineStats = g_E188A8.get();
    const s32 role = onlineStats->field_1EF0.role;
    struct { SessionMessageE4 part; u8 rest[44]; } sessionMessageE4_{};
    SessionMessageE4& sessionMessageE4 = sessionMessageE4_.part;
    if (role == 2 && object->field_18 == 1 && self->serverTransport == 0) {
        self->serverTransport = 1;
        exe::Session_ClientSendLocalScore(&g_E188A8->field_1EF0);
        exe::Session_SendMessageToSecondaryFirstPeer(self, exe::SessionMessageE4_BuildSessionManager(&sessionMessageE4, g_E188A8->field_18C8, 2));
        sessionMessageE4.field_0 = kText_bL;
        if (sessionMessageE4.field_18 == 3) exe::function_4C0FD0(&sessionMessageE4.field_1C);
        exe::function_4C1F70(&sessionMessageE4.field_1C);
        auto* onlineStats2 = g_E188A8.get();
        auto* transport = onlineStats2->field_1EF0.transport.get();
        if (!transport) transport = onlineStats2->field_1EF0.fallbackTransport.get();
        exe::SessionTransport_FlushPeerBuffers(transport);
        return;
    }
    if (role == 1 && object->field_18 == 2) {
        at<s32>(onlineStats, object->field_19 * 280 + 2028) = 2;
        if (exe::Session_AllRemotePlayersInState(2)) {
            exe::debrief_bringup(g_E188A8->field_21A0, 0);
            exe::MMultiPlayer_ServerSendSceneScoring(&g_E188A8->field_1EF0);
            g_F8A2FC->field_74 = 0;
            callVirtual(g_F8A2FC.get(), 97);
        }
        auto* onlineStats3 = g_E188A8.get();
        onlineStats3->items_18CC[s32(onlineStats3->items_18CC[8].address)]->field_A4 = 4;
        return;
    }
    if (role != 2 || object->field_18 != 3) {
        SessionMessageE4* sessionMessageE42{};
        if (role == 1 && object->field_18 == 4) {
            at<s32>(onlineStats, object->field_19 * 280 + 2028) = 4;
            if (!exe::Session_AllRemotePlayersInState(4)) return;
            callVirtual(g_F8A2FC.get(), 22);
            auto* buildSessionManager = exe::SessionMessageE4_BuildSessionManager(&sessionMessageE4, g_E188A8->field_18C8, 5);
            exe::SessionTransport_BroadcastExcept(self->transport, buildSessionManager, 0);
            sessionMessageE42 = &sessionMessageE4;
        }
        else {
            if (role != 2 || object->field_18 != 5) return;
            callVirtual(g_F8A2FC.get(), 22);
            exe::Session_SendMessageToSecondaryFirstPeer(self, exe::SessionMessageE4_BuildSessionManager(advance(&sessionMessageE4, 56), g_E188A8->field_18C8, 5));
            sessionMessageE42 = advance(&sessionMessageE4, 56);
        }
        exe::SessionMessageE4_Destruct(sessionMessageE42);
        return;
    }
    auto* fallbackTransport = onlineStats->field_1EF0.fallbackTransport.get();
    const s32 value = !fallbackTransport ? 0 : fallbackTransport->field_9CC;
    exe::function_4C0FD0(&g_F8A2FC->field_2200);
    auto* child_0 = object->field_1C.field_4->field_0.get();
    auto* object2 = &object->field_1C;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (child_0 == child_4) break;
        auto* p = as<s32>(advance(child_0, 8));
        *p = value;
        auto* object_15 = g_F8A2FC.get();
        auto* child_2204 = object_15->field_2204.get();
        auto* result = exe::function_4C6090(child_2204, child_2204->field_4, p);
        exe::function_4CF800(&object_15->field_2200, 1);
        child_2204->field_4.address = addressOf(result);
        (*result->field_4.get()).address = addressOf(result);
        child_0 = child_0->field_0.get();
    }
    auto* child_22042 = g_F8A2FC->field_2204.get();
    const s32 value_0 = child_22042->field_0;
    std::memcpy(&sessionMessageE4, pointer<void>(value_0 + 8), 56u);
    const s32 value_20 = sessionMessageE4.field_20;
    const s32 value_28 = sessionMessageE4.field_28;
    const s32 value2 = at<s32>(&sessionMessageE4, 24);
    const s32 value_14 = sessionMessageE4.field_14;
    const s32 value_10 = sessionMessageE4.field_10;
    const s32 value_C = sessionMessageE4.field_C;
    const s32 value_8 = sessionMessageE4.field_8;
    auto* onlineStats4 = g_E188A8.get();
    exe::OnlineStats_WriteSessionStats(onlineStats4, value, value_8, value_C, value_10, value_14, value2, value_28, value_20, sessionMessageE4.field_1C.field_0, 0, sessionMessageE4.field_2C, sessionMessageE4.field_30);
    exe::LuaOptionTables_ApplyDefaultStrings();
}

// ---- functions whose arguments come in registers
void enter_772D20(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ServerReceiveAddRemoteVoice(incoming<Session*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_9*>(c, 0), incomingArgument<u32>(c, 1)); }); }
void enter_772D80(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ServerReceiveRemoveRemoteVoice(incoming<Session*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_10*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_SendToRemotePlayer), "auto_network", "Session_SendToRemotePlayer", GAME_MEMBER(Session_SendToRemotePlayer)},
    {EXE_ROW(fn::hud::BSP_Session_BroadcastCountdownText), "auto_network", "Session_BroadcastCountdownText", GAME_MEMBER(Session_BroadcastCountdownText)},
    {EXE_ROW(fn::sound::BSP_Session_SetRemoteVoice), "auto_network", "Session_SetRemoteVoice", GAME_MEMBER(Session_SetRemoteVoice)},
    {s32(game::exe::fn::sound::BSP_Session_ServerReceiveAddRemoteVoice), "auto_network", "Session_ServerReceiveAddRemoteVoice", enter_772D20},
    {s32(game::exe::fn::sound::BSP_Session_ServerReceiveRemoveRemoteVoice), "auto_network", "Session_ServerReceiveRemoveRemoteVoice", enter_772D80},
    {EXE_ROW(fn::network::BSP_Session_OnPeerRemoved), "auto_network", "Session_OnPeerRemoved", GAME_MEMBER(Session_OnPeerRemoved)},
    {EXE_ROW(fn::network::Session_HostClearAllSelections), "auto_network", "Session_HostClearAllSelections", GAME_MEMBER(Session_HostClearAllSelections)},
    {EXE_ROW(fn::network::fn_7740B0), "auto_network", "function_7740B0", GAME_STDCALL(function_7740B0)},
    {EXE_ROW(fn::network::fn_774150), "auto_network", "function_774150", GAME_MEMBER(function_774150)},
    {EXE_ROW(fn::network::fn_774280), "auto_network", "function_774280", GAME_MEMBER(function_774280)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveSessionManager), "auto_network", "Session_ReceiveSessionManager", GAME_MEMBER(Session_ReceiveSessionManager)},
};
extern "C" const x32::Fn k3a_00772BB0 = GAME_MEMBER(Session_SetRemoteVoice); extern "C" void k3_00772BB0(x32::Cpu& c) { k3a_00772BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772EC0 = GAME_MEMBER(Session_OnPeerRemoved); extern "C" void k3_00772EC0(x32::Cpu& c) { k3a_00772EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772B30 = GAME_MEMBER(Session_BroadcastCountdownText); extern "C" void k3_00772B30(x32::Cpu& c) { k3a_00772B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00774150 = GAME_MEMBER(function_774150); extern "C" void k3_00774150(x32::Cpu& c) { k3a_00774150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007746F0 = GAME_MEMBER(Session_ReceiveSessionManager); extern "C" void k3_007746F0(x32::Cpu& c) { k3a_007746F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00772D20 = &::game::xnetwork772af0e::enter_772D20; extern "C" void k3_00772D20(x32::Cpu& c) { k3a_00772D20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00772D80 = &::game::xnetwork772af0e::enter_772D80; extern "C" void k3_00772D80(x32::Cpu& c) { k3a_00772D80(c); }   // K3 direct target (batch 6: adapter of this module)
