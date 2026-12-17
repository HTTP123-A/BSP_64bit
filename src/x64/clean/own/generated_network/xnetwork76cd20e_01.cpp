// xnetwork76cd20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76cd20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76cd20e {
namespace {
// 76CD20
void Session_ReceiveConnState(Session* self, s32 arg1, u32) {
    auto* smoothedRemainderTriplet = &self->clientSceneMatchC4;
    Object_3* object = pointer<Object_3>(arg1 + 24);
    s32 value = 8;
    for (;;) {
        exe::SmoothedRemainderTriplet_Update(smoothedRemainderTriplet, object->field_0, object->field_4);
        object = advance(object, 12);
        smoothedRemainderTriplet = advance(smoothedRemainderTriplet, 28);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 76CD60
void SessionMessage33_Write(SessionMessage33* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 4);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 4);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_28);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_30);
    exe::BitCursor_WriteQword(bitCursor, self->field_38, self->field_3C);
}

// 76CDD0
s32 SessionMessage33_Read(SessionMessage33* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 4);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_28);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_30);
    return exe::BitCursor_ReadQword(bitCursor, &self->field_38);
}

// 76CEA0
void Session_ReceiveCounter(Session* self, s32 extra, s32 arg1) {
    if (self->role == 2) {
        auto* object_6 = g_E198C4.get();
        if (object_6 && object_6->hudCounters_C8) exe::HudCounters_ApplyCounterRecord(object_6->hudCounters_C8, extra, arg1);
    }
}

// 76CF30
void SessionMessage4D_SendPendingSelection(SessionMessage4D* self, s32 arg1, Object_8* object) {
    auto* allocate2 = as<SessionMessage>(allocate(32u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::SessionMessage_ConstructBase(allocate2, 77);
        allocate2->name = arg1;
        allocate2->field_4 = 1;
        allocate2->vtable = kTable_SessionMessage77;
        if (!object) {
            allocate2->direction = 0;
        }
        else {
            allocate2->direction = object->field_174;
        }
    }
    callVirtual(self, 10, {allocate2});
}

// 76CFD0
void SessionMessage4D_ReceivePendingSelection(Object_10* object, u32) {
    u32 local[64]{};
    exe::FormatString256(local, kText_LOFING_myplayer_d_msgplayer_d, g_E188A8->localPlayer, object->field_18);
    auto* game2 = g_E188A8.get();
    if (game2 && game2->localPlayer == object->field_18) g_E198C4->field_40->field_78 = object->field_1C;
}

// 76D030
void Session_ReceiveSceneLoad(u32, u32) {
    auto* game2 = g_E188A8.get();
    game2->field_1EE3 = game2->sessionMode != 0;
    callVirtual(g_F8A2FC.get(), 21);
    exe::Game_RequestState(g_E188A8, 10);
}

// 76D090
void Session_HostReceiveSceneLoaded(Object_13* object, u32) {
    if (g_E188A8->field_624 == 0) {
        auto* child_14 = object->field_14.get();
        child_14->field_E = 1;
        child_14->field_10 = 65533;
        child_14->field_18 = 0;
    }
}

// 76D0E0
void Session_ReceiveGameClosed(Object_15* object, u32) {
    if (object->field_18 != 0) {
        g_E188A8->field_624 = 2;
        return;
    }
    auto* object_16 = g_E198AC.get();
    s32 value{};
    if (object_16 && object_16->field_60 && object_16->field_60->field_4 != 0) {
        value = (addressOf(object_16) & 0xFFFFFF00u) | 1;
    }
    else {
        value = addressOf(object_16) & 0xFFFFFF00u;
    }
    exe::Game_ShowGameClosed(g_E188A8, value);
    g_E188A8->field_1EE4 = 1;
}

// 76D140
void Session_HostReceiveQuit(Session* self, Object_18* object, u32) {
    auto* transport = self->transport.get();
    if (transport) exe::SessionTransport_KickPeer(transport, object->field_8, 0);
}

// 76D170
void Session_ReceiveKicked(Session* self, Object_20* object, u32) {
    if (self->fallbackTransport) {
        callVirtual(self->fallbackTransport.get(), 15);
        auto* fallbackTransport = self->fallbackTransport.get();
        const s32 value = (object->field_18 != 0 ? -1 : 0) + 4;
        if (fallbackTransport->field_9C != value) fallbackTransport->field_9C = value;
    }
}

// 76D1B0
void MMultiPlayer_ServerSendSceneScoring(MMultiPlayer* self, s32 extra) {
    exe::function_4254B0(extra, kText_MMultiPlayer_ServerSendSceneScoring);
    exe::function_905370();
    s32 value = 0;
    do {
        exe::MissionScoreRecord_SendSync(g_E188A8->scoring + value + 4);
        value += 644;
    } while (value < 5152);
    auto* sessionTransport_188 = self->sessionTransport_188.get();
    if (!sessionTransport_188) sessionTransport_188 = self->sessionTransport_18C.get();
    exe::SessionTransport_FlushPeerBuffers(sessionTransport_188);
}

// ---- functions whose arguments come in registers
void enter_76CEA0(Cpu& c) { enterPrivate(c, 1, [&] { return Session_ReceiveCounter(incoming<Session*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_76D1B0(Cpu& c) { enterPrivate(c, 0, [&] { return MMultiPlayer_ServerSendSceneScoring(incoming<MMultiPlayer*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_ReceiveConnState), "auto_network", "Session_ReceiveConnState", GAME_MEMBER(Session_ReceiveConnState)},
    {EXE_ROW(fn::network::SessionMessage33_Write), "auto_network", "SessionMessage33_Write", GAME_MEMBER(SessionMessage33_Write)},
    {EXE_ROW(fn::network::SessionMessage33_Read), "auto_network", "SessionMessage33_Read", GAME_MEMBER(SessionMessage33_Read)},
    {s32(game::exe::fn::network::BSP_Session_ReceiveCounter), "auto_network", "Session_ReceiveCounter", enter_76CEA0},
    {EXE_ROW(fn::sessionMessage4D::sendPendingSelection), "auto_network", "SessionMessage4D_SendPendingSelection", GAME_MEMBER(SessionMessage4D_SendPendingSelection)},
    {EXE_ROW(fn::network::BSP_SessionMessage4D_ReceivePendingSelection), "auto_network", "SessionMessage4D_ReceivePendingSelection", GAME_STDCALL(SessionMessage4D_ReceivePendingSelection)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveSceneLoad), "auto_network", "Session_ReceiveSceneLoad", GAME_STDCALL(Session_ReceiveSceneLoad)},
    {EXE_ROW(fn::network::BSP_Session_HostReceiveSceneLoaded), "auto_network", "Session_HostReceiveSceneLoaded", GAME_STDCALL(Session_HostReceiveSceneLoaded)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveGameClosed), "auto_network", "Session_ReceiveGameClosed", GAME_STDCALL(Session_ReceiveGameClosed)},
    {EXE_ROW(fn::network::BSP_Session_HostReceiveQuit), "auto_network", "Session_HostReceiveQuit", GAME_MEMBER(Session_HostReceiveQuit)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveKicked), "auto_network", "Session_ReceiveKicked", GAME_MEMBER(Session_ReceiveKicked)},
    {s32(game::exe::fn::network::BSP_MMultiPlayer_ServerSendSceneScoring), "auto_network", "MMultiPlayer_ServerSendSceneScoring", enter_76D1B0},
};
extern "C" const x32::Fn k3a_0076CFD0 = GAME_STDCALL(SessionMessage4D_ReceivePendingSelection); extern "C" void k3_0076CFD0(x32::Cpu& c) { k3a_0076CFD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076CD20 = GAME_MEMBER(Session_ReceiveConnState); extern "C" void k3_0076CD20(x32::Cpu& c) { k3a_0076CD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D030 = GAME_STDCALL(Session_ReceiveSceneLoad); extern "C" void k3_0076D030(x32::Cpu& c) { k3a_0076D030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D0E0 = GAME_STDCALL(Session_ReceiveGameClosed); extern "C" void k3_0076D0E0(x32::Cpu& c) { k3a_0076D0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D140 = GAME_MEMBER(Session_HostReceiveQuit); extern "C" void k3_0076D140(x32::Cpu& c) { k3a_0076D140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D170 = GAME_MEMBER(Session_ReceiveKicked); extern "C" void k3_0076D170(x32::Cpu& c) { k3a_0076D170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D090 = GAME_STDCALL(Session_HostReceiveSceneLoaded); extern "C" void k3_0076D090(x32::Cpu& c) { k3a_0076D090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0076CEA0 = &::game::xnetwork76cd20e::enter_76CEA0; extern "C" void k3_0076CEA0(x32::Cpu& c) { k3a_0076CEA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0076D1B0 = &::game::xnetwork76cd20e::enter_76D1B0; extern "C" void k3_0076D1B0(x32::Cpu& c) { k3a_0076D1B0(c); }   // K3 direct target (batch 6: adapter of this module)
