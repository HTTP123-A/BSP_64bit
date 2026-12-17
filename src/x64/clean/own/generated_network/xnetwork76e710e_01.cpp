// xnetwork76e710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76e710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76e710e {
namespace {
// 76E710
void Session_ReceiveSceneName(s32 extra, Object_1* object, u32) {
    s32 value_1C = object->field_1C;
    if (value_1C == 0) value_1C = game::exe::var::data::data_F1B03C;
    if (exe::Game_BuildSceneRecord(g_E188A8, extra, value_1C, 1, object->field_28, 0)) ++g_F1AF2C;
}

// 76E750
void Session_BroadcastMovCamAddInterpolator(Session* self, Object_3* p) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 49);
    const s32 value_0 = p->field_0;
    sessionMessage.direction = p->field_4;
    sessionMessage.entries = p->field_8;
    sessionMessage.field_24 = p->field_C;
    const float x_10 = p->field_10;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage;
    sessionMessage.name = value_0;
    sessionMessage.field_28 = x_10;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76E7F0
bool WideString_MatchesAt(WideString* self, Object_6* needle, u32 pos) {
    auto* child_4 = needle->field_4.get();
    if (!child_4) child_4 = pointer<Object_7>(game::exe::var::data::data_F1B040);
    const s32 text2 = self->text;
    if (text2 == 0 || !child_4 || pos > self->length) return false;
    Object_8* object = pointer<Object_8>(text2 + s32(pos * 2));
    s32 value_0 = object->field_0;
    while (u16(value_0) != 0) {
        const s32 value_02 = child_4->field_0;
        if (u16(value_02) == 0 || u16(value_0) != u16(value_02)) break;
        value_0 = object->field_2;
        object = advance(object, 2);
        child_4 = advance(child_4, 2);
    }
    return child_4->field_0 == 0;
}

// 76EB40
Object_10* function_76EB40(Object_9* self, Object_9* object, Object_10* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 10)) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
        }
        object2 = advance(object2, 10);
    }
    return object2;
}

// 76F0E0
// to polish: block left with break
void Session_RefreshFromOnlineSession(Session* self) {
    do {
        auto* object_11 = g_F8A2FC.get();
        if (object_11 && callVirtual<bool>(object_11, 102)) {
            auto* result = callVirtual<Object_12*>(g_F8A2FC.get(), 32);
            if (result->field_8 != 0) {
                auto* result2 = callVirtual<Object_13*>(g_F8A2FC.get(), 32);
                auto* child_4 = result2->field_4.get();
                auto* child_42 = (*child_4).get();
                auto* object = child_42->field_20 < 16u ? &child_42->field_C : child_42->field_C.field_0.get();
                exe::strncpy(&self->field_100, object, 32);
                break;
            }
        }
        s32 value_4{};
        void* p{};
        if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
            auto* game2 = g_E188A8.get();
            auto* object2 = &game2->field_6A0;
            if (game2->field_6A0.field_0 == 0) object2 = &game2->field_68C;
            value_4 = object2->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::data_F1B03C;
            p = &self->field_100;
        }
        else {
            value_4 = exe::XenonSystemManager_GetSelectedUsername(g_F8ABE8);
            p = &self->field_100;
        }
        exe::strncpy(p, value_4, 32);
    } while (false);
    self->field_128 = 0;
    self->field_12A = 0;
    self->field_129 = 0;
    self->field_170 = 0;
    self->field_174 = 0;
    self->field_127 = 8;
    self->field_12D = 1;
    self->field_12C = 20;
}

// 76F210
void Session_StepEntityReplication(Session* self, u32, s32 arg2) {
    if (g_E188A8) {
        if (self->transport) exe::Replication_DrainChildQueues();
        if (u8(arg2) != 0) {
            auto* transport = self->transport.get();
            if (transport) {
                transport->field_98 = 0;
                exe::GameTuning_GetSingleton(0);
                exe::Replication_FlushQueuedRows();
            }
            auto* fallbackTransport = self->fallbackTransport.get();
            if (fallbackTransport && fallbackTransport->field_9C >= 8) {
                exe::Replication_StepLocalPlayerRecord();
                exe::Plane_SendSyncAckBatch();
            }
        }
    }
}

// 76F280
void function_76F280(Object_21* self) {
    if (self->field_20 >= 16u) exe::free(self->field_C);
    self->field_20 = 15u;
    self->field_1C = 0;
    part<u8>(self->field_C, 0) = 0;
}

// 76F2B0
void Session_ReassignPeerUnits(s32 playerIndex) {
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    const bool yes = effectiveGameMode == 4 || effectiveGameMode == 5 || effectiveGameMode == 6 || effectiveGameMode == 7;
    auto* child_0 = g_F87198->field_0.get();
    for (;;) {
        if (child_0 == g_F87198.get()) {
            exe::Game_ReassignUnitsOnPlayerDrop(g_E188A8);
            return;
        }
        auto* child_8 = child_0->field_8.get();
        if (!yes) {
            if (child_8->field_1AC == playerIndex) {
                s32 value = 0;
                do {
                    callVirtual(child_8, 85, {value, 8});
                    ++value;
                } while (value < 9);
            }
        }
        else if (child_8 && child_8->field_180 == playerIndex) callVirtual(child_8, 28, {1});
        child_0 = child_0->field_0.get();
    }
}

// 76F360
void Session_CollectIncompatibleClients(Session* self) {
    if (self->role != 1) return;
    auto* transport = self->transport.get();
    auto* object = &transport->field_8;
    for (auto* child_0 = transport->field_8.field_4->field_0.get(); child_0 != object->field_4.get(); child_0 = child_0->field_0.get()) {
        exe::function_7F7450(child_0->field_8->playerRecord_D50);
    }
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 13);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76F400
s32 Session_AllPeersSceneChecked(Session* self) {
    if (self->role != 1) return 1;
    auto* transport = self->transport.get();
    auto* child_0 = transport->field_8.field_4->field_0.get();
    auto* object = &transport->field_8;
    u32 value = 0u;
    for (; child_0 != object->field_4.get(); child_0 = child_0->field_0.get()) {
        if (!exe::PlayerRecord_IsSceneCheckSet(child_0->field_8->playerRecord_D50)) {
            if (exe::PlayerRecord_IsSceneCheckClear(child_0->field_8->playerRecord_D50)) {
                exe::SessionTransport_KickPeer(self->transport, child_0->field_8->playerRecord_D50->field_50, 1);
            }
        }
        else {
            ++value;
        }
    }
    if (value < u32(object->field_8 - 1)) return 2;
    return (callVirtual<s32>(g_F8A2FC.get(), 90) != 0 ? -1 : 0) + 1;
}

// 76F4C0
void Session_ReceiveBlackout(Object_27* object, u32) {
    auto* object_29 = g_E198C4.get();
    if (object_29 && object_29->hudNarrativeScreen_A4) {
        String string{};
        string.length = 0;
        string.characters.address = 0;
        exe::HudNarrativeScreen_ArmBlackoutFade(object_29->hudNarrativeScreen_A4, object->field_18, object->field_1C, &string);
        string.destroy();
    }
}

// 76F560
void Session_ReceiveMovCamRefPosPolar(SessionMessage2E* sessionMessage2E, u32) {
    auto* object_29 = g_E198C4.get();
    if (object_29 && object_29->movCam_98) {
        String string{};
        string.length = 0;
        string.characters.address = 0;
        const s32 value_28 = sessionMessage2E->field_28;
        const s32 value_2C = sessionMessage2E->field_2C;
        const s32 value_24 = sessionMessage2E->field_24;
        const s32 value_20 = sessionMessage2E->field_20;
        const s32 value_1C = sessionMessage2E->field_1C;
        const s32 resolveEntity = exe::SessionMessage2E_ResolveEntity(sessionMessage2E);
        exe::MovCam_SetRefPosPolar(exe::MovCam_EnsureTarget(object_29->movCam_98), resolveEntity, value_1C, value_20, value_24, value_28, value_2C, &string, 0);
        string.destroy();
    }
}

// ---- functions whose arguments come in registers
void enter_76E710(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ReceiveSceneName(incoming<s32>(c.ebx), incomingArgument<Object_1*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_Session_ReceiveSceneName), "auto_network", "Session_ReceiveSceneName", enter_76E710},
    {EXE_ROW(fn::network::Session_BroadcastMovCamAddInterpolator), "auto_network", "Session_BroadcastMovCamAddInterpolator", GAME_MEMBER(Session_BroadcastMovCamAddInterpolator)},
    {EXE_ROW(fn::other::BSP_WideString_MatchesAt), "auto_network", "WideString_MatchesAt", GAME_MEMBER(WideString_MatchesAt)},
    {EXE_ROW(fn::network::fn_76EB40), "auto_network", "function_76EB40", GAME_REGISTERS(function_76EB40)},
    {EXE_ROW(fn::network::BSP_Session_RefreshFromOnlineSession), "auto_network", "Session_RefreshFromOnlineSession", GAME_MEMBER(Session_RefreshFromOnlineSession)},
    {EXE_ROW(fn::network::BSP_Session_StepEntityReplication), "auto_network", "Session_StepEntityReplication", GAME_MEMBER(Session_StepEntityReplication)},
    {EXE_ROW(fn::network::fn_76F280), "auto_network", "function_76F280", GAME_MEMBER(function_76F280)},
    {EXE_ROW(fn::network::BSP_Session_ReassignPeerUnits), "auto_network", "Session_ReassignPeerUnits", GAME_STDCALL(Session_ReassignPeerUnits)},
    {EXE_ROW(fn::network::BSP_Session_CollectIncompatibleClients), "auto_network", "Session_CollectIncompatibleClients", GAME_MEMBER(Session_CollectIncompatibleClients)},
    {EXE_ROW(fn::network::BSP_Session_AllPeersSceneChecked), "auto_network", "Session_AllPeersSceneChecked", GAME_MEMBER(Session_AllPeersSceneChecked)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveBlackout), "auto_network", "Session_ReceiveBlackout", GAME_STDCALL(Session_ReceiveBlackout)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveMovCamRefPosPolar), "auto_network", "Session_ReceiveMovCamRefPosPolar", GAME_STDCALL(Session_ReceiveMovCamRefPosPolar)},
};
extern "C" const x32::Fn k3a_0076F210 = GAME_MEMBER(Session_StepEntityReplication); extern "C" void k3_0076F210(x32::Cpu& c) { k3a_0076F210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F0E0 = GAME_MEMBER(Session_RefreshFromOnlineSession); extern "C" void k3_0076F0E0(x32::Cpu& c) { k3a_0076F0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F280 = GAME_MEMBER(function_76F280); extern "C" void k3_0076F280(x32::Cpu& c) { k3a_0076F280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F2B0 = GAME_STDCALL(Session_ReassignPeerUnits); extern "C" void k3_0076F2B0(x32::Cpu& c) { k3a_0076F2B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F360 = GAME_MEMBER(Session_CollectIncompatibleClients); extern "C" void k3_0076F360(x32::Cpu& c) { k3a_0076F360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F400 = GAME_MEMBER(Session_AllPeersSceneChecked); extern "C" void k3_0076F400(x32::Cpu& c) { k3a_0076F400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F4C0 = GAME_STDCALL(Session_ReceiveBlackout); extern "C" void k3_0076F4C0(x32::Cpu& c) { k3a_0076F4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076F560 = GAME_STDCALL(Session_ReceiveMovCamRefPosPolar); extern "C" void k3_0076F560(x32::Cpu& c) { k3a_0076F560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076EB40 = GAME_REGISTERS(function_76EB40); extern "C" void k3_0076EB40(x32::Cpu& c) { k3a_0076EB40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0076E710 = &::game::xnetwork76e710e::enter_76E710; extern "C" void k3_0076E710(x32::Cpu& c) { k3a_0076E710(c); }   // K3 direct target (batch 6: adapter of this module)
