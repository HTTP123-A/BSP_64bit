// xnetwork76a710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76a710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76a710e {
namespace {
// 76A710
void decrement_session_byte12b(GameEmbeddedState* self) {
    self->field_12B = u8(self->field_12B + 255);
}

// 76A7A0
void function_76A7A0(Object_2* self) {
    exe::MNetworkClient_TailConnectToServer(self->mNetworkClient_18C);
}

// 76A870
void Session_ReceiveMovCamPathPointProperty(s32 arg1, u32) {
    auto* object_3 = g_E198C4.get();
    if (object_3 && object_3->movCam_98) exe::MovCam_ReceivePathPoints(exe::MovCam_EnsureTarget(object_3->movCam_98), arg1);
}

// 76A8A0
void Session_ReceiveMovCamAddInterpolator(Object_5* object, u32) {
    auto* allocate2 = as<MovCamInterpolator>(allocate(24u));
    s32 init{};
    if (!allocate2) {
        init = 0;
    }
    else {
        const s32 value_20 = object->field_20;
        const s32 value_1C = object->field_1C;
        init = exe::MovCamInterpolator_Init(allocate2, object->field_18, value_1C, value_20, object->field_24, object->field_28);
    }
    auto* object_3 = g_E198C4.get();
    if (object_3 && object_3->movCam_98) exe::MovCam_AddInterpolator(exe::MovCam_EnsureTarget(object_3->movCam_98), init);
}

// 76A940
void Session_ReceiveMovCamDeviationFactor(Object_7* object, u32) {
    auto* object_3 = g_E198C4.get();
    if (object_3 && object_3->movCam_98) exe::MovCam_SetDeviationFactor(object_3->movCam_98, object->field_18);
}

// 76A970
void Session_ReceiveMovCamBlackBar(Object_8* object, u32) {
    auto* object_3 = g_E198C4.get();
    if (object_3) {
        if (object_3->hudMovieScreen_9C) {
            auto* hudMovieScreen_9C = object_3->hudMovieScreen_9C.get();
            if (object->field_18 == 0) {
                exe::HudMovieScreen_HideBlackBars(hudMovieScreen_9C);
            }
            else {
                exe::HudMovieScreen_ShowBlackBars(hudMovieScreen_9C);
            }
            object_3 = g_E198C4.get();
        }
        if (object_3 && object_3->hudEngineMovieScreen_A0) {
            auto* hudEngineMovieScreen_A0 = object_3->hudEngineMovieScreen_A0.get();
            if (object->field_18 == 0) {
                exe::HudEngineMovieScreen_HideBlackBars(hudEngineMovieScreen_A0);
            }
            else {
                exe::HudEngineMovieScreen_ShowBlackBars(hudEngineMovieScreen_A0);
            }
        }
    }
}

// 76AA00
void Session_UpdateTransport(Session* self, float x1) {
    if (self->transport) {
        auto* transport = self->transport.get();
        call(u32(transport->field_A4->field_18), &transport->field_A4, {x1});
        return;
    }
    if (self->fallbackTransport) {
        auto* fallbackTransport = self->fallbackTransport.get();
        call(u32(fallbackTransport->field_C8->field_18), &fallbackTransport->field_C8, {x1});
    }
}

// 76B220
Session* function_76B220(Session* self, u32 arg1) {
    self->mode = kTable_Session;
    if (self->overlapped != 0) exe::free(self->serverTransport);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 76B320
void* MNetwork_LockIncomingPeers(MNetwork* self) {
    auto* child_34 = self->field_34.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_34});
    ++child_34->field_18;
    return &self->field_28;
}

// 76B350
void* MNetwork_LockRemovalQueue(MNetwork* self) {
    auto* child_24 = self->field_24.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_24});
    ++child_24->field_18;
    return &self->field_18;
}

// 76B400
bool SessionStartGate_TickCounter(SessionStartGate* self) {
    const s32 value_10 = self->field_10;
    if (s16(value_10) >= 0) return true;
    self->field_10 = u16(value_10 + 1);
    return false;
}

// 76B670
SessionMessage05* SessionMessage05_BuildServerInfo(SessionMessage05* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32* to, s32 arg10, s32 arg11, float x12) {
    exe::SessionMessage_ConstructBase(self, 5);
    self->field_18 = u8(arg1);
    self->field_19 = u8(arg2);
    self->field_3C = u8(arg5);
    self->field_3D = u8(arg6);
    self->field_3B = u8(arg4);
    self->field_45 = u8(arg8);
    self->field_48 = arg10;
    self->field_44 = u8(arg7);
    self->field_4 = 1;
    self->slots = kTable_SessionMessage05;
    self->field_40 = x12;
    self->field_4C = arg11;
    exe::strncpy(&self->field_1A, arg3, 32);
    self->field_3A = 0;
    auto* object = &self->field_50;
    s32 value = 0;
    for (;;) {
        object->field_0 = to[value];
        ++value;
        object = advance(object, 4);
        if (value >= 13) return self;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::decrement_session_byte12b), "auto_network", "decrement_session_byte12b", GAME_MEMBER(decrement_session_byte12b)},
    {EXE_ROW(fn::network::fn_76A7A0), "auto_network", "function_76A7A0", GAME_MEMBER(function_76A7A0)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveMovCamPathPointProperty), "auto_network", "Session_ReceiveMovCamPathPointProperty", GAME_STDCALL(Session_ReceiveMovCamPathPointProperty)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveMovCamAddInterpolator), "auto_network", "Session_ReceiveMovCamAddInterpolator", GAME_STDCALL(Session_ReceiveMovCamAddInterpolator)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveMovCamDeviationFactor), "auto_network", "Session_ReceiveMovCamDeviationFactor", GAME_STDCALL(Session_ReceiveMovCamDeviationFactor)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveMovCamBlackBar), "auto_network", "Session_ReceiveMovCamBlackBar", GAME_STDCALL(Session_ReceiveMovCamBlackBar)},
    {EXE_ROW(fn::network::BSP_Session_UpdateTransport), "auto_network", "Session_UpdateTransport", GAME_MEMBER(Session_UpdateTransport)},
    {EXE_ROW(fn::network::function_76B220), "auto_network", "function_76B220", GAME_MEMBER(function_76B220)},
    {EXE_ROW(fn::network::MNetwork_LockIncomingPeers), "auto_network", "MNetwork_LockIncomingPeers", GAME_MEMBER(MNetwork_LockIncomingPeers)},
    {EXE_ROW(fn::network::MNetwork_LockRemovalQueue), "auto_network", "MNetwork_LockRemovalQueue", GAME_MEMBER(MNetwork_LockRemovalQueue)},
    {EXE_ROW(fn::network::BSP_SessionStartGate_TickCounter), "auto_network", "SessionStartGate_TickCounter", GAME_MEMBER(SessionStartGate_TickCounter)},
    {EXE_ROW(fn::network::BSP_SessionMessage05_BuildServerInfo), "auto_network", "SessionMessage05_BuildServerInfo", GAME_MEMBER(SessionMessage05_BuildServerInfo)},
};
extern "C" const x32::Fn k3a_0076AA00 = GAME_MEMBER(Session_UpdateTransport); extern "C" void k3_0076AA00(x32::Cpu& c) { k3a_0076AA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076B400 = GAME_MEMBER(SessionStartGate_TickCounter); extern "C" void k3_0076B400(x32::Cpu& c) { k3a_0076B400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076A7A0 = GAME_MEMBER(function_76A7A0); extern "C" void k3_0076A7A0(x32::Cpu& c) { k3a_0076A7A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076A870 = GAME_STDCALL(Session_ReceiveMovCamPathPointProperty); extern "C" void k3_0076A870(x32::Cpu& c) { k3a_0076A870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076A8A0 = GAME_STDCALL(Session_ReceiveMovCamAddInterpolator); extern "C" void k3_0076A8A0(x32::Cpu& c) { k3a_0076A8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076A940 = GAME_STDCALL(Session_ReceiveMovCamDeviationFactor); extern "C" void k3_0076A940(x32::Cpu& c) { k3a_0076A940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076A970 = GAME_STDCALL(Session_ReceiveMovCamBlackBar); extern "C" void k3_0076A970(x32::Cpu& c) { k3a_0076A970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076B670 = GAME_MEMBER(SessionMessage05_BuildServerInfo); extern "C" void k3_0076B670(x32::Cpu& c) { k3a_0076B670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
