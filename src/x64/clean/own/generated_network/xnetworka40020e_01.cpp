// xnetworka40020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka40020e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka40020e {
namespace {
// A40020
void XenonSystemManager_ResetSignInState(XenonSystemManager* self) {
    s32 value_20 = self->field_20;
    if (value_20 != 0 && self->field_8C != 0) value_20 = call<s32>(u32(value_20), 0);
    if (self->field_3BD == 0) {
        self->field_119 = 0;
        self->field_11C = 1;
        self->field_11A = 0;
    }
    self->field_2F = 0;
    self->field_2D = 0;
    self->field_2E = 0;
    self->field_120 = 0;
    self->field_124 = -1;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_35C = 0;
    self->field_358 = 0;
    const s32 value_368 = self->field_368;
    const s32 value_364 = self->field_364;
    if (value_364 != value_368) {
        const s32 value = self->field_368 - value_368 >> 2;
        const s32 value2 = value * 4;
        value_20 = value2 + value_364;
        if (value > 0) exe::memmove_s(value_364, value2, value_368, value2);
        self->field_368 = value_20;
    }
    self->field_3B0 = 0;
    exe::function_4254B0(value_20, kText_XenonSystemManager_ChangeState_To_d, 0);
    self->field_3B4 = 1;
    self->field_3B8 = 1;
}

// A409F0
void XLiveSystem_Pump(XLiveSystem* self) {
    exe::XenonSystemManager_DrainNotifications(self);
    exe::XLiveSystem_PumpSigninUi(self);
    u32 local[4]{};
    callVirtual(g_1090AB0.get(), 8, {local});
    if (self->field_12C == 7) exe::XLiveSystem_UploadStorage(self);
    if (self->field_12C == 3) exe::XLiveSystem_DownloadStorage(self);
    exe::XLiveSystem_PumpAchievements(self, 0);
    auto* result = callVirtual<Object_3*>(g_1090AB0.get(), 8, {local});
    const float x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
    if (g_E0E3EC != 0) g_F8ABFC = x;
    g_E0E3EC = 0;
    if (!(x - g_F8ABFC > 2.0f)) return;
    bool yes = self->field_8C != 0;
    if (self->field_119 != 0 && self->field_11C == 0) yes = false;
    const s32 value_20 = self->field_20;
    if (value_20 != 0 && yes) call(u32(value_20), 0);
    g_F8ABFC = x;
}

// A410A0
// to polish: 2 places without a name
void OnlineAwards_GrantIfSessionActive(OnlineAwards* self, s32 arg1) {
    s32 local{};
    local = arg1;
    if (at<u8>(&self->items_8C[35], 1) != 0) {
        const s32 value_8C = self->items_8C[36];
        auto* p = &self->items_8C[value_8C];
        if ((self->items_8C[value_8C] == 2 || *p == 1) && at<u8>(&self->items_8C[35], 2) != 0) {
            exe::StlVectorInt_PushBack(&self->field_360, &local);
        }
    }
}

// A410F0
void MNetworkServerXLive_Slot4C_AdjustorThunk(MNetworkServerXLive* self, s32 arg1) {
    exe::MNetwork_QueueIncomingPeer(advance(self, -164), arg1);
}

// A41100
void MNetworkClientXLive_BeginLanSearch(MNetworkClientXLive* self, u32, u32) {
    self->field_941 = 1;
    self->field_944 = 0;
}

// A41120
void MNetworkClientXLive_EndLanSearch(MNetworkClientXLive* self) {
    self->field_941 = 0;
}

// A41140
s32 cNetworkClient_WriteLocalAddress(MNetworkClientXLive* self, Object_9* out) {
    std::memcpy(advance(out, 90), &self->field_81C, 36u);
    out->field_7E = self->field_840;
    out->field_82 = self->field_844;
    auto* object = &out->field_86;
    auto* object2 = &self->field_848;
    object->field_0 = self->field_848.field_0;
    object->field_4 = object2->field_4;
    object->field_8 = object2->field_8;
    const s32 value_C = object2->field_C;
    object->field_C = value_C;
    return value_C;
}

// A411A0
bool XnAddr_Equals(Object_11* a, Object_12* b) {
    if (a->field_24 == b->field_24 && a->field_25 == b->field_25 && a->field_26 == b->field_26 && a->field_27 == b->field_27 && a->field_28 == b->field_28 && a->field_29 == b->field_29) {
        if (a->field_2A == b->field_2A && a->field_2B == b->field_2B) return true;
    }
    return false;
}

// A41210
s32 MNetworkClientXLive_Slot8_AdjustorThunk(MNetworkClientXLive* self, s32 arg1, s32 arg2, s32 arg3) {
    return exe::MNetwork_ReceivePacket(advance(self, -200), arg1, arg2, arg3);
}

// A41220
void MNetworkClientXLive_OnDisconnected(MNetworkClientXLive* self, u32) {
    at<s32>(self, -44) = 4;
    self->field_81A = 1;
    if (self->field_880 != 0) self->field_880 = 0;
}

// A41250
// to be polished: plain form, because: plain form asked for
void enter_A41250(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx += u32(-164);
    { leaveTo(c, entry, game::exe::fn::network::BSP_MNetwork_ReceivePacket); return; }  // MNetwork_ReceivePacket
}

// A41260
void MNetworkServerXLive_Update(MNetworkServerXLive* self, float x1) {
    exe::cNetworkServer_Update(self, x1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_ResetSignInState), "auto_network", "XenonSystemManager_ResetSignInState", GAME_MEMBER(XenonSystemManager_ResetSignInState)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_Pump), "auto_network", "XLiveSystem_Pump", GAME_MEMBER(XLiveSystem_Pump)},
    {EXE_ROW(fn::network::BSP_OnlineAwards_GrantIfSessionActive), "auto_network", "OnlineAwards_GrantIfSessionActive", GAME_MEMBER(OnlineAwards_GrantIfSessionActive)},
    {EXE_ROW(fn::network::MNetworkServerXLive_Slot4C_AdjustorThunk), "auto_network", "MNetworkServerXLive_Slot4C_AdjustorThunk", GAME_MEMBER(MNetworkServerXLive_Slot4C_AdjustorThunk)},
    {EXE_ROW(fn::network::MNetworkClientXLive_BeginLanSearch), "auto_network", "MNetworkClientXLive_BeginLanSearch", GAME_MEMBER(MNetworkClientXLive_BeginLanSearch)},
    {EXE_ROW(fn::network::MNetworkClientXLive_EndLanSearch), "auto_network", "MNetworkClientXLive_EndLanSearch", GAME_MEMBER(MNetworkClientXLive_EndLanSearch)},
    {EXE_ROW(fn::network::cNetworkClient_WriteLocalAddress), "auto_network", "cNetworkClient_WriteLocalAddress", GAME_MEMBER(cNetworkClient_WriteLocalAddress)},
    {EXE_ROW(fn::network::XnAddr_Equals), "auto_network", "XnAddr_Equals", GAME_STDCALL(XnAddr_Equals)},
    {EXE_ROW(fn::network::MNetworkClientXLive_Slot8_AdjustorThunk), "auto_network", "MNetworkClientXLive_Slot8_AdjustorThunk", GAME_MEMBER(MNetworkClientXLive_Slot8_AdjustorThunk)},
    {EXE_ROW(fn::network::MNetworkClientXLive_OnDisconnected), "auto_network", "MNetworkClientXLive_OnDisconnected", GAME_MEMBER(MNetworkClientXLive_OnDisconnected)},
    {s32(game::exe::fn::network::BSP_MNetworkServerXLive_Slot38_AdjustorThunk), "auto_network", "MNetworkServerXLive_Slot38_AdjustorThunk", enter_A41250},
    {EXE_ROW(fn::network::MNetworkServerXLive_Update), "auto_network", "MNetworkServerXLive_Update", GAME_MEMBER(MNetworkServerXLive_Update)},
};
extern "C" const x32::Fn k3a_00A40020 = GAME_MEMBER(XenonSystemManager_ResetSignInState); extern "C" void k3_00A40020(x32::Cpu& c) { k3a_00A40020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A410A0 = GAME_MEMBER(OnlineAwards_GrantIfSessionActive); extern "C" void k3_00A410A0(x32::Cpu& c) { k3a_00A410A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
