// xnetwork770940e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xnetwork770940e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork770940e {
namespace {
// 770940
void Session_BroadcastCountdownStop(Session* self) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 44);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage;
    sessionMessage.name.length = 0;
    sessionMessage.name.characters.address = 0;
    sessionMessage.field_28 = 1;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
    exe::SessionMessage_COUNTDOWN_Destruct(&sessionMessage);
}

// 7709C0
// to polish: 2 places without a name
void Session_ReceiveCountdown(Object_5* object, u32) {
    auto* object_6 = g_E188A8.get();
    if (object->field_28 != 0) {
        if (object_6->missionCountdown_21E8) exe::MissionCountdown_Stop(object_6->missionCountdown_21E8, 0);
        exe::HudCounters_CancelCountdown(g_E198C4->hudCounters_C8);
        return;
    }
    if (object_6->missionCountdown_21E8) {
        String string2{};
        string2.length = 0;
        string2.characters.address = 0;
        const s32 value_20 = object->field_20;
        exe::MissionCountdown_Start(object_6->missionCountdown_21E8, &object->field_18, value_20, object->field_24, &string2, 0);
        string2.destroy();
    }
    auto* string3 = &object->field_18;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<float>(&string, 8) = object->field_24;
    string.length = 0;
    string.characters.address = 0;
    string.assign(*string3);
    exe::HudCounters_ShowCountdown(g_E198C4->hudCounters_C8, string.length, string.characters, at<s32>(&string, 8));
}

// 770AF0
void Session_SendMessageToSecondaryFirstPeer(Session* self, Object_10* message) {
    auto* fallbackTransport = self->fallbackTransport.get();
    if (fallbackTransport) {
        if (fallbackTransport->field_10 == 0) {
            exe::SessionTransport_SendLocked(self->fallbackTransport, 0, message);
            return;
        }
        auto* child_C = fallbackTransport->field_C.get();
        auto* child_C2 = (*child_C).get();
        exe::SessionTransport_SendLocked(self->fallbackTransport, child_C2->field_8, message);
    }
}

// 770B50
void Session_SendMessageToNonlocalPeer(Session* self, s32 arg1, Object_10* object) {
    auto* transport = self->transport.get();
    if (!transport) {
        if (self->fallbackTransport && callVirtual<bool>(object, 3, {41})) {
            exe::SessionTransport_SendLocked(self->fallbackTransport, arg1, object);
        }
    }
    else {
        s32 value_8{};
        if (transport->field_10 == 0) {
            value_8 = 0;
        }
        else {
            auto* child_C = transport->field_C.get();
            auto* child_C2 = (*child_C).get();
            ::game::checked::checkIterator(addressOf(child_C2) != addressOf(child_C));
            value_8 = child_C2->field_8;
        }
        if (value_8 != arg1) exe::SessionTransport_SendLocked(self->transport, arg1, object);
    }
}

// 770BD0
// to polish: 3 places without a name
void Session_HostRelayToTeam(Session* self, s32 team, Object_10* message, s32 exceptPeer) {
    if (self->role == 1) {
        auto* object_6 = g_E188A8.get();
        const s32 value = 6348;
        for (s32 i = 0; i < at<s32>(object_6->items_0[383], 2440); ++i) {
            Object_13* object = pointer<Object_13>(at<s32>(object_6, i * 4 + value));
            const s32 value_50 = object->field_50;
            if (value_50 != exceptPeer && object->field_9 == 0 && object->field_28 == team && value_50 != 0) {
                exe::Session_SendMessageToNonlocalPeer(self, value_50, message);
                object_6 = g_E188A8.get();
            }
        }
    }
}

// 770C50
// to polish: 5 places without a name
void Session_SendToUnmutedPlayers(Session* self, Object_10* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 role = self->role;
    if (role == 1 || role == 2) {
        auto* object_6 = g_E188A8.get();
        s32 value = 0;
        s32 value2 = 0;
        do {
            auto* p = as<s32>(advance(object_6, value + 1944));
            if (arg4 != at<s32>(object_6, value + 1944) && at<u8>(object_6, value + 1873) == 0 && object_6->items_750[value] != 0) {
                auto* object2 = as<Object_8>(advance(object_6, value + 1992));
                if (!exe::VoiceMuteTable_IsMuted(&self->field_190, object2->field_0, at<s32>(object_6, value + 1996), arg2, arg3)) {
                    const s32 value_0 = object2->field_0;
                    const s32 value_4 = object2->field_4;
                    if (value_0 != arg2 || value_4 != arg3) {
                        const s32 p2 = *p;
                        if (p2 == 0) {
                            exe::function_4254B0(value_0, kText_d_Nem_kuldom_el_mert_nincs_peerInfoja__4, value2, value_0, value_4);
                        }
                        else {
                            exe::Session_SendMessageToNonlocalPeer(self, p2, object);
                        }
                    }
                }
                object_6 = g_E188A8.get();
            }
            ++value2;
            value += 280;
        } while (value < 2240);
    }
}

// 770D40
void Session_SendToTeamUnmuted(Session* self, s32 arg1, Object_10* object, s32 arg3, s32 arg4, s32 arg5) {
    const s32 role = self->role;
    if (role == 1 || role == 2) {
        s32 value = 0;
        do {
            auto* object2 = as<Object_7>(advance(g_E188A8.get(), value + 1864));
            if (object2 && object2->field_9 == 0 && object2->field_8 != 0 && arg5 != object2->field_50) {
                auto* voiceMuteTable = &self->field_190;
                if (!exe::VoiceMuteTable_IsMuted(voiceMuteTable, object2->field_80, object2->field_84, arg3, arg4) && !exe::VoiceMuteTable_IsMuted(voiceMuteTable, arg3, arg4, object2->field_80, object2->field_84)) {
                    const s32 value_50 = object2->field_50;
                    if (value_50 != 0 && object2->field_28 == arg1 && (object2->field_80 != arg3 || object2->field_84 != arg4)) {
                        exe::Session_SendMessageToNonlocalPeer(self, value_50, object);
                    }
                }
            }
            value += 280;
        } while (value < 2240);
    }
}

// 770E40
void Session_SetModeHost(Session* self) {
    exe::Session_SetMode(self, 1);
}

// 770FF0
SessionMessage08* SessionMessage08_BuildSceneName(SessionMessage08* self, s32 arg1, String* string, String* string2) {
    exe::SessionMessage_ConstructBase(self, 8);
    self->field_4 = 1;
    auto* string3 = &self->field_18;
    self->field_0 = kText_v;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string);
    auto* string4 = &self->field_20;
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string2);
    self->field_28 = arg1;
    return self;
}

// 7710E0
SessionMessage18* SessionMessage18_BuildSubScene(SessionMessage18* self, String* string, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 24);
    self->field_4 = 1;
    auto* string2 = &self->field_18;
    self->field_0 = kTable_SessionMessage24;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_20 = arg2;
    return self;
}

// 771190
SessionMessage09* SessionMessage09_BuildSceneIndex(SessionMessage09* self, s32 arg1, String* string, s32 arg3, s32 arg4) {
    exe::SessionMessage_ConstructBase(self, 9);
    self->field_4 = 1;
    auto* string2 = &self->empty00f1af25;
    self->slots = kTable_SessionMessage09;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_2C = arg4;
    self->field_20 = arg1;
    self->field_28 = arg3;
    return self;
}

// 771240
SessionMessage* SessionMessage_COUNTDOWN_ConstructText(SessionMessage* self, String* string, float x2, float x3) {
    exe::SessionMessage_ConstructBase(self, 44);
    self->field_4 = 1;
    auto* string2 = &self->name;
    self->vtable = kTable_SessionMessage;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->entries = x2;
    self->field_24 = x3;
    self->field_28 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_BroadcastCountdownStop), "auto_network", "Session_BroadcastCountdownStop", GAME_MEMBER(Session_BroadcastCountdownStop)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveCountdown), "auto_network", "Session_ReceiveCountdown", GAME_STDCALL(Session_ReceiveCountdown)},
    {EXE_ROW(fn::planes::sendBySecondWay), "auto_network", "Session_SendMessageToSecondaryFirstPeer", GAME_MEMBER(Session_SendMessageToSecondaryFirstPeer)},
    {EXE_ROW(fn::mission::sendToPeer), "auto_network", "Session_SendMessageToNonlocalPeer", GAME_MEMBER(Session_SendMessageToNonlocalPeer)},
    {EXE_ROW(fn::network::Session_HostRelayToTeam), "auto_network", "Session_HostRelayToTeam", GAME_MEMBER(Session_HostRelayToTeam)},
    {EXE_ROW(fn::network::BSP_Session_SendToUnmutedPlayers), "auto_network", "Session_SendToUnmutedPlayers", GAME_MEMBER(Session_SendToUnmutedPlayers)},
    {EXE_ROW(fn::network::BSP_Session_SendToTeamUnmuted), "auto_network", "Session_SendToTeamUnmuted", GAME_MEMBER(Session_SendToTeamUnmuted)},
    {EXE_ROW(fn::network::BSP_Session_SetModeHost), "auto_network", "Session_SetModeHost", GAME_MEMBER(Session_SetModeHost)},
    {EXE_ROW(fn::network::BSP_SessionMessage08_BuildSceneName), "auto_network", "SessionMessage08_BuildSceneName", GAME_MEMBER(SessionMessage08_BuildSceneName)},
    {EXE_ROW(fn::network::BSP_SessionMessage18_BuildSubScene), "auto_network", "SessionMessage18_BuildSubScene", GAME_MEMBER(SessionMessage18_BuildSubScene)},
    {EXE_ROW(fn::network::BSP_SessionMessage09_BuildSceneIndex), "auto_network", "SessionMessage09_BuildSceneIndex", GAME_MEMBER(SessionMessage09_BuildSceneIndex)},
    {EXE_ROW(fn::hud::BSP_SessionMessage_COUNTDOWN_ConstructText), "auto_network", "SessionMessage_COUNTDOWN_ConstructText", GAME_MEMBER(SessionMessage_COUNTDOWN_ConstructText)},
};
extern "C" const x32::Fn k3a_00770D40 = GAME_MEMBER(Session_SendToTeamUnmuted); extern "C" void k3_00770D40(x32::Cpu& c) { k3a_00770D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00770FF0 = GAME_MEMBER(SessionMessage08_BuildSceneName); extern "C" void k3_00770FF0(x32::Cpu& c) { k3a_00770FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00770940 = GAME_MEMBER(Session_BroadcastCountdownStop); extern "C" void k3_00770940(x32::Cpu& c) { k3a_00770940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007709C0 = GAME_STDCALL(Session_ReceiveCountdown); extern "C" void k3_007709C0(x32::Cpu& c) { k3a_007709C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00770AF0 = GAME_MEMBER(Session_SendMessageToSecondaryFirstPeer); extern "C" void k3_00770AF0(x32::Cpu& c) { k3a_00770AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00770B50 = GAME_MEMBER(Session_SendMessageToNonlocalPeer); extern "C" void k3_00770B50(x32::Cpu& c) { k3a_00770B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00770C50 = GAME_MEMBER(Session_SendToUnmutedPlayers); extern "C" void k3_00770C50(x32::Cpu& c) { k3a_00770C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00770E40 = GAME_MEMBER(Session_SetModeHost); extern "C" void k3_00770E40(x32::Cpu& c) { k3a_00770E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007710E0 = GAME_MEMBER(SessionMessage18_BuildSubScene); extern "C" void k3_007710E0(x32::Cpu& c) { k3a_007710E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00771190 = GAME_MEMBER(SessionMessage09_BuildSceneIndex); extern "C" void k3_00771190(x32::Cpu& c) { k3a_00771190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00771240 = GAME_MEMBER(SessionMessage_COUNTDOWN_ConstructText); extern "C" void k3_00771240(x32::Cpu& c) { k3a_00771240(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
