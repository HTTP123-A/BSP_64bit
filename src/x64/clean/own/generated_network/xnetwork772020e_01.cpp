// xnetwork772020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork772020e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork772020e {
namespace {
// 772020
// to polish: 5 places without a name
void Session_HostRelayChat(Session* self, SessionMessage* sessionMessage) {
    const s32 entries = sessionMessage->entries;
    bool yes{};
    switch (entries) {
    case 0: {
        const s32 value_24 = sessionMessage->field_24;
        auto* multiChatScreen_54 = g_E198B4->multiChatScreen_54.get();
        auto* p = &sessionMessage->field_28;
        auto* object = &sessionMessage->name;
        exe::MultiChatScreen_AddMessageUnlessMuted(multiChatScreen_54, object, 0, value_24, p, &sessionMessage->field_30, sessionMessage->field_38, sessionMessage->field_3C);
        return;
    }
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: {
        exe::Session_SendMessageToNonlocalPeer(self, at<s32>(g_E188A8, entries * 280 + 1944), sessionMessage);
        return;
    }
    case 8: {
        exe::Session_SendToUnmutedPlayers(self, sessionMessage, sessionMessage->field_38, sessionMessage->field_3C, 0);
        const s32 value_242 = sessionMessage->field_24;
        const s32 entries2 = sessionMessage->entries;
        auto* p2 = &sessionMessage->field_28;
        auto* multiChatScreen_542 = g_E198B4->multiChatScreen_54.get();
        auto* object2 = &sessionMessage->name;
        exe::MultiChatScreen_AddMessageUnlessMuted(multiChatScreen_542, object2, entries2, value_242, p2, &sessionMessage->field_30, sessionMessage->field_38, sessionMessage->field_3C);
        return;
    }
    case 9: {
        exe::Session_SendToTeamUnmuted(self, 0, sessionMessage, sessionMessage->field_38, sessionMessage->field_3C, 0);
        auto* game2 = g_E188A8.get();
        yes = at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40) != 0;
        break;
    }
    case 10: {
        exe::Session_SendToTeamUnmuted(self, 1, sessionMessage, sessionMessage->field_38, sessionMessage->field_3C, 0);
        auto* game3 = g_E188A8.get();
        yes = at<s32>(pointer<u8>(at<s32>(game3, game3->localPlayer * 4 + 6348)), 40) != 1;
        break;
    }
    default: {
        return;
    }
    }
    if (yes) return;
    const s32 value_243 = sessionMessage->field_24;
    const s32 entries3 = sessionMessage->entries;
    auto* p3 = &sessionMessage->field_28;
    auto* multiChatScreen_543 = g_E198B4->multiChatScreen_54.get();
    auto* object3 = &sessionMessage->name;
    exe::MultiChatScreen_AddMessageUnlessMuted(multiChatScreen_543, object3, entries3, value_243, p3, &sessionMessage->field_30, sessionMessage->field_38, sessionMessage->field_3C);
}

// 772170
// to polish: 2 places without a name
void Session_SendChat(Session* self, Object_3* object, s32 arg2, s32 arg3, float* to, void* to2, s32 arg6, s32 arg7) {
    struct { SessionMessage33 part; u8 rest[124]; } sessionMessage33_{};
    SessionMessage33& sessionMessage33 = sessionMessage33_.part;
    if (self->role == 1) {
        exe::Session_HostRelayChat(self, exe::SessionMessage33_ConstructChat(&sessionMessage33, object, arg2, arg3, to, to2, arg6, arg7));
        exe::SessionMessage33_Destroy(&sessionMessage33);
        return;
    }
    exe::Session_SendMessageToSecondaryFirstPeer(self, exe::SessionMessage33_ConstructChat(advance(&sessionMessage33, 64), object, arg2, arg3, to, to2, arg6, arg7));
    exe::SessionMessage33_Destroy(advance(&sessionMessage33, 64));
    auto* menuManager = g_E198B4.get();
    if (menuManager) {
        exe::MultiChatScreen_AddMessageUnlessMuted(menuManager->multiChatScreen_54, object, arg2, arg3, to, to2, arg6, arg7);
    }
}

// 7722E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_7722E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    if (memory<u32>(ecx + 0xF4) != 1) goto at7722F6;
    eax = arg1;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::network::BSP_Session_HostRelayChat, game::exe::fn::network::BSP_Session_ReceiveChat + 0x13);  // Session_HostRelayChat
    c.esp = entry + 0xC; return;
at7722F6:
    ecx = memory<u32>(game::exe::var::menus::network);
    if (ecx == 0) goto at772328;
    eax = arg1;
    edx = memory<u32>(eax + 0x3C);
    ecx = memory<u32>(ecx + 0x54);
    word4 = edx;
    edx = memory<u32>(eax + 0x38);
    word8 = edx;
    edx = eax + 0x30;
    wordC = edx;
    edx = eax + 0x28;
    word10 = edx;
    edx = memory<u32>(eax + 0x24);
    word14 = edx;
    edx = memory<u32>(eax + 0x20);
    word18 = edx;
    eax += 0x18u;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_MultiChatScreen_AddMessageUnlessMuted, game::exe::fn::network::BSP_Session_ReceiveChat + 0x48);  // MultiChatScreen_AddMessageUnlessMuted
at772328:
    c.esp = entry + 0xC; return;
}

// 772330
// to polish: 4 places without a name
void Session_SendToPlayerSlot(Session* self, s32 extra, SessionMessage* sessionMessage) {
    const s32 role = self->role;
    if (role == 1 || role == 0) {
        auto* game2 = g_E188A8.get();
        const s32 direction = sessionMessage->direction;
        if (direction == game2->localPlayer) {
            exe::HudCounters_ApplyCounterRecord(g_E198C4->hudCounters_C8, extra, sessionMessage);
        }
        else {
            Object_9* object = pointer<Object_9>(at<s32>(pointer<u8>(at<s32>(game2, direction * 4 + 6348)), 80));
            if (object) exe::Session_SendMessageToNonlocalPeer(self, object, sessionMessage);
        }
    }
}

// 772390
void Session_BroadcastSceneIndex(Session* self) {
    auto* game2 = g_E188A8.get();
    const s32 value = game2->mission + 2316;
    struct { SessionMessage09 part; u8 rest[44]; } sessionMessage09_{};
    SessionMessage09& sessionMessage09 = sessionMessage09_.part;
    const s32 buildSceneIndex = exe::SessionMessage09_BuildSceneIndex(&sessionMessage09, game2->field_60C, value, game2->field_2060, game2->field_2064);
    exe::SessionTransport_BroadcastExcept(self->transport, buildSceneIndex, 0);
    exe::SessionMessage09_Destroy(&sessionMessage09);
    auto* menuManager = g_E198B4.get();
    if (menuManager && menuManager->multiGameLobby_48) exe::MultiGameLobby_OnLocalSlotChanged(menuManager->multiGameLobby_48);
}

// 772430
void Session_BroadcastSubScene(Session* self, s32 arg1, s32 arg2) {
    struct { SessionMessage18 part; u8 rest[32]; } sessionMessage18_{};
    SessionMessage18& sessionMessage18 = sessionMessage18_.part;
    const s32 buildSubScene = exe::SessionMessage18_BuildSubScene(&sessionMessage18, arg1, arg2);
    exe::SessionTransport_BroadcastExcept(self->transport, buildSubScene, 0);
    exe::SessionMessage24_Destroy(&sessionMessage18);
}

// 7724A0
void Session_ReceiveSceneIndex(Session* self, s32 extra, Object_12* object, u32) {
    auto* game2 = g_E188A8.get();
    if (game2->mission != 0 && exe::NativeString_NotEqualCaseInsensitive(game2->mission + 2316, &object->field_18)) {
        exe::Session_RequestPlayerReady(self, g_E188A8->localSlot, 0, 1);
        if (g_E198AC) {
            auto* menuManager = g_E198B4.get();
            if (menuManager && exe::MenuManager_HasScreen(menuManager, 11, 0)) {
                exe::TacticalLibraryScreen_Leave(g_E198AC->tacticalLibraryScreen_70, extra);
            }
        }
    }
    exe::Game_SelectSceneRecord(g_E188A8, object->field_20);
    auto* game3 = g_E188A8.get();
    if (game3->mission != 0) {
        if (!exe::NativeString_EqualsInsensitive(game3->mission + 2316, &object->field_18)) {
            auto* fallbackTransport = self->fallbackTransport.get();
            if (fallbackTransport) fallbackTransport->field_C4 = 0;
            SessionMessage sessionMessage{};
            exe::SessionMessage_ConstructBase(&sessionMessage, 10);
            sessionMessage.field_4 = 1;
            sessionMessage.vtable = kTable_SessionMessage10;
            exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
            sessionMessage.vtable = kTable_SessionMessageRoot;
        }
        else {
            auto* fallbackTransport2 = self->fallbackTransport.get();
            if (fallbackTransport2) fallbackTransport2->field_C4 = 1;
        }
        auto* menuManager2 = g_E198B4.get();
        if (menuManager2 && menuManager2->multiGameLobby_48) {
            exe::MultiGameLobby_OnSceneIndexReceived(menuManager2->multiGameLobby_48, extra);
        }
    }
    g_E188A8->field_2060 = object->field_28;
    g_E188A8->field_2064 = object->field_2C;
}

// 772610
void Session_BeginMissionReload(Session* self) {
    auto* game2 = g_E188A8.get();
    game2->field_1EE3 = game2->sessionMode != 0;
    g_E188A8->field_1EE5 = 0;
    auto* transport = self->transport.get();
    if (transport->field_9C != 4) transport->field_9C = 4;
    auto* transport2 = self->transport.get();
    auto* child_4 = transport2->field_8.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* object = &transport2->field_8;
    SessionMessage sessionMessage{};
    for (;;) {
        child_0 = child_0->field_0.get();
        if (child_0 == object->field_4.get()) break;
        exe::SessionMessage_ConstructBase(&sessionMessage, 11);
        sessionMessage.field_4 = 1;
        sessionMessage.vtable = kTable_SessionMessage11;
        sessionMessage.name.field_0 = 0;
        exe::Session_SendMessageToNonlocalPeer(self, child_0->field_8, &sessionMessage);
        sessionMessage.vtable = kTable_SessionMessageRoot;
    }
    auto* transport3 = self->transport.get();
    if (!transport3) transport3 = self->fallbackTransport.get();
    exe::SessionTransport_FlushPeerBuffers(transport3);
}

// 772710
void Session_ClientCheckSceneLoad(Session* self, u32, u32) {
    const s32 result = callVirtual<s32>(g_F8A2FC.get(), 90);
    exe::Session_DismissLoadPrompt();
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 13);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session;
    part<u8>(sessionMessage.name.field_0, 0) = result == 0;
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
    self->serverTransport = 0;
}

// 7727A0
void Session_BroadcastEndScene(Session* self, s32 arg1) {
    auto* transport = self->transport.get();
    self->field_290 = u8(arg1);
    auto* object = &transport->field_8;
    auto* child_0 = transport->field_8.field_4->field_0.get();
    u32 value = 0x1000000u;
    SessionMessage sessionMessage{};
    while (child_0 != object->field_4.get()) {
        auto* child_8 = child_0->field_8.get();
        if (value >> 24 == 0u) {
            exe::SessionMessage_ConstructBase(&sessionMessage, 18);
            sessionMessage.field_4 = 1;
            sessionMessage.vtable = kTable_Session_;
            exe::Session_SendMessageToNonlocalPeer(self, child_8, &sessionMessage);
            auto* child_D50 = child_8->field_D50.get();
            sessionMessage.vtable = kTable_SessionMessageRoot;
            if (child_D50) child_D50->field_1A = u8(arg1);
        }
        else {
            auto* child_D502 = child_8->field_D50.get();
            if (child_D502) child_D502->field_1A = u8(arg1);
        }
        child_0 = child_0->field_0.get();
        value &= 0xFFFFFFu;
    }
    auto* transport2 = self->transport.get();
    if (!transport2) transport2 = self->fallbackTransport.get();
    exe::SessionTransport_FlushPeerBuffers(transport2);
    g_E188A8->field_1EE4 = 1;
}

// 772990
void Session_ReceiveEndScene(Session* self, u32, u32) {
    self->field_274 = 1;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 18);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session_;
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
    auto* transport = self->transport.get();
    sessionMessage.vtable = kTable_SessionMessageRoot;
    if (!transport) transport = self->fallbackTransport.get();
    exe::SessionTransport_FlushPeerBuffers(transport);
    exe::Game_EndScene(g_E188A8, 0);
    g_E188A8->field_1EE4 = 1;
}

// 772A40
// to polish: 2 places without a name
void Session_ClientSendLocalScore(Session* self) {
    if (g_E188A8->sessionMode != 2) return;
    struct { SessionMessage part; u8 rest[336]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::SessionMessage_ConstructBase(&sessionMessage, 21);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_LuaBinding;
    sessionMessage.direction = -1;
    auto* game2 = g_E188A8.get();
    const s32 localPlayer = game2->localPlayer;
    sessionMessage.name.field_0 = 1;
    sessionMessage.direction = localPlayer;
    const float x = at<float>(game2->scoring, game2->localPlayer * 644 + 24);
    sessionMessage.field_28 = x;
    exe::Session_SendMessageToSecondaryFirstPeer(self, &sessionMessage);
}

// ---- functions whose arguments come in registers
void enter_772330(Cpu& c) { enterPrivate(c, 1, [&] { return Session_SendToPlayerSlot(incoming<Session*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<SessionMessage*>(c, 0)); }); }
void enter_7724A0(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ReceiveSceneIndex(incoming<Session*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_12*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_HostRelayChat), "auto_network", "Session_HostRelayChat", GAME_MEMBER(Session_HostRelayChat)},
    {EXE_ROW(fn::network::BSP_Session_SendChat), "auto_network", "Session_SendChat", GAME_MEMBER(Session_SendChat)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveChat), "auto_network", "Session_ReceiveChat", enter_7722E0},
    {s32(game::exe::fn::network::BSP_Session_SendToPlayerSlot), "auto_network", "Session_SendToPlayerSlot", enter_772330},
    {EXE_ROW(fn::network::BSP_Session_BroadcastSceneIndex), "auto_network", "Session_BroadcastSceneIndex", GAME_MEMBER(Session_BroadcastSceneIndex)},
    {EXE_ROW(fn::network::BSP_Session_BroadcastSubScene), "auto_network", "Session_BroadcastSubScene", GAME_MEMBER(Session_BroadcastSubScene)},
    {s32(game::exe::fn::network::BSP_Session_ReceiveSceneIndex), "auto_network", "Session_ReceiveSceneIndex", enter_7724A0},
    {EXE_ROW(fn::mission::reloadMission), "auto_network", "Session_BeginMissionReload", GAME_MEMBER(Session_BeginMissionReload)},
    {EXE_ROW(fn::network::BSP_Session_ClientCheckSceneLoad), "auto_network", "Session_ClientCheckSceneLoad", GAME_MEMBER(Session_ClientCheckSceneLoad)},
    {EXE_ROW(fn::network::BSP_Session_BroadcastEndScene), "auto_network", "Session_BroadcastEndScene", GAME_MEMBER(Session_BroadcastEndScene)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveEndScene), "auto_network", "Session_ReceiveEndScene", GAME_MEMBER(Session_ReceiveEndScene)},
    {EXE_ROW(fn::network::BSP_Session_ClientSendLocalScore), "auto_network", "Session_ClientSendLocalScore", GAME_MEMBER(Session_ClientSendLocalScore)},
};
extern "C" const x32::Fn k3a_00772020 = GAME_MEMBER(Session_HostRelayChat); extern "C" void k3_00772020(x32::Cpu& c) { k3a_00772020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772170 = GAME_MEMBER(Session_SendChat); extern "C" void k3_00772170(x32::Cpu& c) { k3a_00772170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007722E0 = enter_7722E0; extern "C" void k3_007722E0(x32::Cpu& c) { k3a_007722E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772390 = GAME_MEMBER(Session_BroadcastSceneIndex); extern "C" void k3_00772390(x32::Cpu& c) { k3a_00772390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772430 = GAME_MEMBER(Session_BroadcastSubScene); extern "C" void k3_00772430(x32::Cpu& c) { k3a_00772430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772710 = GAME_MEMBER(Session_ClientCheckSceneLoad); extern "C" void k3_00772710(x32::Cpu& c) { k3a_00772710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772990 = GAME_MEMBER(Session_ReceiveEndScene); extern "C" void k3_00772990(x32::Cpu& c) { k3a_00772990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00772A40 = GAME_MEMBER(Session_ClientSendLocalScore); extern "C" void k3_00772A40(x32::Cpu& c) { k3a_00772A40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00772330 = &::game::xnetwork772020e::enter_772330; extern "C" void k3_00772330(x32::Cpu& c) { k3a_00772330(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007724A0 = &::game::xnetwork772020e::enter_7724A0; extern "C" void k3_007724A0(x32::Cpu& c) { k3a_007724A0(c); }   // K3 direct target (batch 6: adapter of this module)
