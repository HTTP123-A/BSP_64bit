// xnetworka41270e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka41270e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka41270e {
namespace {
// A41270
void MNetworkClientXLive_Update(MNetworkClientXLive* self, float x1) {
    exe::cNetworkClient_Update(self, x1);
}

// A41280
s32 MNetworkClientXLive_StopReceive(MNetworkClientXLive* self) {
    return call<s32>(u32(self->field_C8.model->field_C), &self->field_C8, {0});
}

// A41330
MNetworkServerXLive* function_A41330(MNetworkServerXLive* self, u32 arg1) {
    self->table = kTable_MNetworkServerXLive;
    exe::MNetwork_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A41360
void MNetworkServerXLive_Destruct(MNetworkServerXLive* self) {
    auto* bsp = &self->field_A4;
    self->table = kTable_MNetworkServerXLive_;
    bsp->model.address = addressOf(pointer<Object_3>(kTable_MNetworkServerXLive__));
    exe::cNetworkServer_Destruct(bsp);
    self->table = kTable_MNetworkServerXLive;
    exe::MNetwork_Destruct(self);
}

// A413D0
// to polish: 3 places without a name
s32 MNetworkServerXLive_Slot50_Forward(MNetworkServerXLive* self, s32 arg1) {
    return callVirtual<s32>(pointer<void>(at<s32>(self, -160)), 4, {arg1});
}

// A413E0
// to polish: 3 places without a name
s32 MNetworkServerXLive_Slot54_Forward(MNetworkServerXLive* self) {
    return callVirtual<s32>(pointer<void>(at<s32>(self, -160)), 5);
}

// A413F0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_A413F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx - 0xA0);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 8);
    { leaveTo(c, entry, eax); return; }
}

// A41400
s32 MNetworkServerXLive_DisconnectPeer(MNetworkServerXLive* self, s32 arg1, u32, u32) {
    exe::NetworkConsoleSend_RequestDisconnectByIpv4(g_F8ABDC, arg1 + 3444, 2.0f);
    return callVirtual<s32>(self, 2 /* QueuePeerRemoval */, {arg1});
}

// A41440
float MNetworkServerXLive_GetPeerLatency(s32 arg1) {
    s32 local{};
    local = arg1;
    const s32 local2 = local;
    if (local2 != 0) return exe::NetworkConsoleSend_EstimateLatencyByIpv4(g_F8ABDC, local2 + 3444, &local);
    return 1.0f;
}

// A41470
float MNetworkServerXLive_GetPeerProfileValue(s32 arg1) {
    if (arg1 != 0) return exe::NetworkConsoleSend_GetProfileValueByIpv4(g_F8ABDC, arg1 + 3444);
    return 1.0f;
}

// A414A0
s32 MNetworkServerXLive_GetPeerPendingCount(s32 arg1) {
    if (arg1 != 0) return exe::NetworkConsoleSend_GetPendingCountByIpv4(g_F8ABDC, arg1 + 3444);
    return 100;
}

// A414D0
MNetworkClientXLive* MNetworkClientXLive_Construct(MNetworkClientXLive* self, s32 arg1) {
    exe::MNetworkClient_Construct(self, arg1);
    auto* bsp = &self->field_C8;
    exe::cNetworkClient_Construct(bsp);
    self->field_0 = kTable_MNetworkClientXLive;
    bsp->model.address = addressOf(pointer<Object_3>(kTable_MNetworkClientXLive_));
    self->field_9D8 = kTable_SessionSearchResult;
    auto* allocate2 = as<SessionTarget>(allocate(3520u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::SessionTarget_Construct(allocate2, 0, 0);
        allocate2->field_0 = kTable_Session;
    }
    self->sessionTarget_93C.address = addressOf(allocate2);
    exe::MNetwork_AppendPeer(self, allocate2);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::MNetworkClientXLive_Update), "auto_network", "MNetworkClientXLive_Update", GAME_MEMBER(MNetworkClientXLive_Update)},
    {EXE_ROW(fn::network::MNetworkClientXLive_StopReceive), "auto_network", "MNetworkClientXLive_StopReceive", GAME_MEMBER(MNetworkClientXLive_StopReceive)},
    {EXE_ROW(fn::network::function_A41330), "auto_network", "function_A41330", GAME_MEMBER(function_A41330)},
    {EXE_ROW(fn::network::MNetworkServerXLive_Destruct), "auto_network", "MNetworkServerXLive_Destruct", GAME_MEMBER(MNetworkServerXLive_Destruct)},
    {EXE_ROW(fn::network::MNetworkServerXLive_Slot50_Forward), "auto_network", "MNetworkServerXLive_Slot50_Forward", GAME_MEMBER(MNetworkServerXLive_Slot50_Forward)},
    {EXE_ROW(fn::network::MNetworkServerXLive_Slot54_Forward), "auto_network", "MNetworkServerXLive_Slot54_Forward", GAME_MEMBER(MNetworkServerXLive_Slot54_Forward)},
    {s32(game::exe::fn::network::BSP_MNetworkServerXLive_Slot58_Forward), "auto_network", "MNetworkServerXLive_Slot58_Forward", enter_A413F0},
    {EXE_ROW(fn::network::MNetworkServerXLive_DisconnectPeer), "auto_network", "MNetworkServerXLive_DisconnectPeer", GAME_MEMBER(MNetworkServerXLive_DisconnectPeer)},
    {EXE_ROW(fn::network::MNetworkServerXLive_GetPeerLatency), "auto_network", "MNetworkServerXLive_GetPeerLatency", GAME_STDCALL(MNetworkServerXLive_GetPeerLatency)},
    {EXE_ROW(fn::network::MNetworkServerXLive_GetPeerProfileValue), "auto_network", "MNetworkServerXLive_GetPeerProfileValue", GAME_STDCALL(MNetworkServerXLive_GetPeerProfileValue)},
    {EXE_ROW(fn::network::MNetworkServerXLive_GetPeerPendingCount), "auto_network", "MNetworkServerXLive_GetPeerPendingCount", GAME_STDCALL(MNetworkServerXLive_GetPeerPendingCount)},
    {EXE_ROW(fn::network::BSP_MNetworkClientXLive_Construct), "auto_network", "MNetworkClientXLive_Construct", GAME_MEMBER(MNetworkClientXLive_Construct)},
};
extern "C" const x32::Fn k3a_00A414D0 = GAME_MEMBER(MNetworkClientXLive_Construct); extern "C" void k3_00A414D0(x32::Cpu& c) { k3a_00A414D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
