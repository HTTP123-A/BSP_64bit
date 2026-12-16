// xnetwork76d220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76d220e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76d220e {
namespace {
// 76D220
Object_2* Session_ResetOnlineFlag74(s32 extra, ScoreSyncMessage* scoreSyncMessage, u32) {
    exe::ScoreSyncMessage_Apply(scoreSyncMessage, extra);
    auto* object_2 = g_F8A2FC.get();
    object_2->field_74 = 0;
    return object_2;
}

// 76D260
void Session_HostReceiveSceneTerm(Object_3* object, u32) {
    auto* child_D50 = object->field_8->field_D50.get();
    if (child_D50) child_D50->field_1A = 0;
}

// 76D280
void Session_BroadcastMusicControlSetLevel(Session* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 42);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage;
    sessionMessage.name = floatOf(arg1);
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76D310
void Session_BroadcastBlackout(Session* self, float x1, float x2) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 43);
    sessionMessage.name = x1;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage_;
    sessionMessage.direction = x2;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76D390
void Session_BroadcastMovCamHandModeTargeted(Session* self, Object_8* object, s32 arg2, s32 arg3) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 45);
    part<u8>(sessionMessage.name, 2) = u8(arg2);
    const s32 value_174 = object->field_174;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage__;
    part<u8>(sessionMessage.name, 3) = u8(arg3);
    part<u16>(sessionMessage.name, 0) = u16(value_174);
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76D420
void Session_ReceiveMovCamHandModeTargeted(SessionMessage2D* sessionMessage2D, u32) {
    auto* object_10 = g_E198C4.get();
    if (object_10 && object_10->movCam_98) {
        const s32 value_1B = sessionMessage2D->field_1B;
        const s32 value_1A = sessionMessage2D->field_1A;
        const s32 resolveEntity = exe::SessionMessage2D_ResolveEntity(sessionMessage2D);
        exe::MovCam_SetHandModeTargeted(exe::MovCam_EnsureTarget(object_10->movCam_98), resolveEntity, value_1A, value_1B);
    }
}

// 76D460
void Session_BroadcastMovCamRefPosModePolar(Session* self, Object_12* object, float x2, float x3, float x4, s32 arg5, float x6) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 46);
    const s32 value_174 = object->field_174;
    sessionMessage.direction = x2;
    sessionMessage.entries = x3;
    sessionMessage.field_24 = x4;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage___;
    sessionMessage.field_28 = u8(arg5);
    sessionMessage.position = x6;
    part<u16>(sessionMessage.name, 0) = u16(value_174);
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76D510
void Session_BroadcastMovCamRefPosModeRadius(Session* self, Object_13* object, float x2, s32 arg3, float x4) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 47);
    const s32 value_174 = object->field_174;
    sessionMessage.direction = x2;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage____;
    part<u8>(sessionMessage.entries, 0) = u8(arg3);
    sessionMessage.field_24 = x4;
    part<u16>(sessionMessage.name, 0) = u16(value_174);
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76D5B0
void Session_BroadcastMovCamPathWalkPointProperty(Session* self, Vec3* to, float x2, s32 arg3, float x4) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 48);
    sessionMessage.name = to->x;
    sessionMessage.direction = to->y;
    sessionMessage.entries = to->z;
    sessionMessage.field_24 = x2;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage_____;
    sessionMessage.field_28 = u8(arg3);
    sessionMessage.position = x4;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76D660
void Session_BroadcastMovCamSetDeviationFactor(Session* self, float x1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 50);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage______;
    sessionMessage.name = x1;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
}

// 76D6D0
void Session_BroadcastMovCamNewAddPosition(Session* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 51);
    sessionMessage.name = floatOf(arg1);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage_______;
    part<u8>(sessionMessage.direction, 0) = 0;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
    exe::SessionMessage_MOVCAMNEW_ADDPOSITION_Destruct(&sessionMessage);
    ++self->field_280;
}

// 76D760
void Session_ReceiveMovCamNewAddPosition(Session* self, Object_14* object, u32) {
    if (self->role != 1) {
        ++self->field_284;
        auto* object_10 = g_E198C4.get();
        const float x = float(object->field_C - g_F876B0) / 1e+03f;
        if (object_10 && object_10->hudMovieScreen_9C) {
            const s32 value_18 = object->field_18;
            exe::MovieCameraKeyframe_ShiftStartTime(exe::HudMovieScreen_GetCamera(object_10->hudMovieScreen_9C), value_18, x);
            object->field_1C = 0;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_76D220(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ResetOnlineFlag74(incoming<s32>(c.ebx), incomingArgument<ScoreSyncMessage*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_Session_ResetOnlineFlag74), "auto_network", "Session_ResetOnlineFlag74", enter_76D220},
    {EXE_ROW(fn::network::BSP_Session_HostReceiveSceneTerm), "auto_network", "Session_HostReceiveSceneTerm", GAME_STDCALL(Session_HostReceiveSceneTerm)},
    {EXE_ROW(fn::sound::BSP_Session_BroadcastMusicControlSetLevel), "auto_network", "Session_BroadcastMusicControlSetLevel", GAME_MEMBER(Session_BroadcastMusicControlSetLevel)},
    {EXE_ROW(fn::network::BSP_Session_BroadcastBlackout), "auto_network", "Session_BroadcastBlackout", GAME_MEMBER(Session_BroadcastBlackout)},
    {EXE_ROW(fn::network::Session_BroadcastMovCamHandModeTargeted), "auto_network", "Session_BroadcastMovCamHandModeTargeted", GAME_MEMBER(Session_BroadcastMovCamHandModeTargeted)},
    {EXE_ROW(fn::ai::BSP_Session_ReceiveMovCamHandModeTargeted), "auto_network", "Session_ReceiveMovCamHandModeTargeted", GAME_STDCALL(Session_ReceiveMovCamHandModeTargeted)},
    {EXE_ROW(fn::network::Session_BroadcastMovCamRefPosModePolar), "auto_network", "Session_BroadcastMovCamRefPosModePolar", GAME_MEMBER(Session_BroadcastMovCamRefPosModePolar)},
    {EXE_ROW(fn::network::BSP_Session_BroadcastMovCamRefPosModeRadius), "auto_network", "Session_BroadcastMovCamRefPosModeRadius", GAME_MEMBER(Session_BroadcastMovCamRefPosModeRadius)},
    {EXE_ROW(fn::network::Session_BroadcastMovCamPathWalkPointProperty), "auto_network", "Session_BroadcastMovCamPathWalkPointProperty", GAME_MEMBER(Session_BroadcastMovCamPathWalkPointProperty)},
    {EXE_ROW(fn::network::Session_BroadcastMovCamSetDeviationFactor), "auto_network", "Session_BroadcastMovCamSetDeviationFactor", GAME_MEMBER(Session_BroadcastMovCamSetDeviationFactor)},
    {EXE_ROW(fn::network::BSP_Session_BroadcastMovCamNewAddPosition), "auto_network", "Session_BroadcastMovCamNewAddPosition", GAME_MEMBER(Session_BroadcastMovCamNewAddPosition)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveMovCamNewAddPosition), "auto_network", "Session_ReceiveMovCamNewAddPosition", GAME_MEMBER(Session_ReceiveMovCamNewAddPosition)},
};
extern "C" const x32::Fn k3a_0076D280 = GAME_MEMBER(Session_BroadcastMusicControlSetLevel); extern "C" void k3_0076D280(x32::Cpu& c) { k3a_0076D280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D420 = GAME_STDCALL(Session_ReceiveMovCamHandModeTargeted); extern "C" void k3_0076D420(x32::Cpu& c) { k3a_0076D420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D510 = GAME_MEMBER(Session_BroadcastMovCamRefPosModeRadius); extern "C" void k3_0076D510(x32::Cpu& c) { k3a_0076D510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D6D0 = GAME_MEMBER(Session_BroadcastMovCamNewAddPosition); extern "C" void k3_0076D6D0(x32::Cpu& c) { k3a_0076D6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D760 = GAME_MEMBER(Session_ReceiveMovCamNewAddPosition); extern "C" void k3_0076D760(x32::Cpu& c) { k3a_0076D760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076D260 = GAME_STDCALL(Session_HostReceiveSceneTerm); extern "C" void k3_0076D260(x32::Cpu& c) { k3a_0076D260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
