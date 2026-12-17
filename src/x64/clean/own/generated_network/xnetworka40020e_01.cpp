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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_A409F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x14u;
    push(c, esi);
    esi = ecx;
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications, game::exe::fn::network::BSP_XLiveSystem_Pump + 0xB);  // XenonSystemManager_DrainNotifications
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_PumpSigninUi, game::exe::fn::network::BSP_XLiveSystem_Pump + 0x12);  // XLiveSystem_PumpSigninUi
    ecx = memory<u32>(game::exe::var::timer);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x20);
    edx = esp + 8;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::network::BSP_XLiveSystem_Pump + 0x24);
    if (memory<u32>(esi + 0x12C) != 7) goto atA40A24;
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_UploadStorage, game::exe::fn::network::BSP_XLiveSystem_Pump + 0x34);  // XLiveSystem_UploadStorage
atA40A24:
    if (memory<u32>(esi + 0x12C) != 3) goto atA40A34;
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_DownloadStorage, game::exe::fn::network::BSP_XLiveSystem_Pump + 0x44);  // XLiveSystem_DownloadStorage
atA40A34:
    push(c, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_PumpAchievements, game::exe::fn::network::BSP_XLiveSystem_Pump + 0x4D);  // XLiveSystem_PumpAchievements
    ecx = memory<u32>(game::exe::var::timer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x20);
    eax = esp + 8;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::network::BSP_XLiveSystem_Pump + 0x5F);
    fpu.push(double(memory<int64_t>(eax)));
    { const u8 left = memory<u8>(game::exe::var::data::data_E0E3EC), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(double(memory<int64_t>(eax + 8)));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 4) = float(fpu.pop());
    if (zero) goto atA40A71;
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8ABFC) = x0.u[0];
atA40A71:
    fpu.push(memory<float>(esp + 4));
    memory<u8>(game::exe::var::data::data_E0E3EC) = u8(0);
    fpu[0] = fpu.sub(fpu[0], memory<float>(game::exe::var::data::data_F8ABFC));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atA40ACB;
    setLow(eax, (memory<u32>(esi + 0x8C) != 0) ? 1 : 0);
    if (memory<u8>(esi + 0x119) == 0) goto atA40AAE;
    if (memory<u32>(esi + 0x11C) != 0) goto atA40AAE;
    setLow(eax, 0);
atA40AAE:
    esi = memory<u32>(esi + 0x20);
    if (esi == 0) goto atA40ABD;
    if (u8(eax) == 0) goto atA40ABD;
    ecx = 0;
    enter(c, esp, esi, game::exe::fn::network::BSP_XLiveSystem_Pump + 0xCD);
atA40ABD:
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8ABFC) = x0.u[0];
atA40ACB:
    esi = pop(c);
    esp += 0x14u;
    c.esp = esp + 4; return;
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_A41210(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx += 0xFFFFFF38u;
    { leaveTo(c, entry, game::exe::fn::network::BSP_MNetwork_ReceivePacket); return; }  // MNetwork_ReceivePacket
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
    {EXE_ROW(fn::network::BSP_XLiveSystem_Pump), "auto_network", "XLiveSystem_Pump", enter_A409F0},
    {EXE_ROW(fn::network::BSP_OnlineAwards_GrantIfSessionActive), "auto_network", "OnlineAwards_GrantIfSessionActive", GAME_MEMBER(OnlineAwards_GrantIfSessionActive)},
    {EXE_ROW(fn::network::MNetworkServerXLive_Slot4C_AdjustorThunk), "auto_network", "MNetworkServerXLive_Slot4C_AdjustorThunk", GAME_MEMBER(MNetworkServerXLive_Slot4C_AdjustorThunk)},
    {EXE_ROW(fn::network::MNetworkClientXLive_BeginLanSearch), "auto_network", "MNetworkClientXLive_BeginLanSearch", GAME_MEMBER(MNetworkClientXLive_BeginLanSearch)},
    {EXE_ROW(fn::network::MNetworkClientXLive_EndLanSearch), "auto_network", "MNetworkClientXLive_EndLanSearch", GAME_MEMBER(MNetworkClientXLive_EndLanSearch)},
    {EXE_ROW(fn::network::cNetworkClient_WriteLocalAddress), "auto_network", "cNetworkClient_WriteLocalAddress", GAME_MEMBER(cNetworkClient_WriteLocalAddress)},
    {EXE_ROW(fn::network::XnAddr_Equals), "auto_network", "XnAddr_Equals", GAME_STDCALL(XnAddr_Equals)},
    {EXE_ROW(fn::network::MNetworkClientXLive_Slot8_AdjustorThunk), "auto_network", "MNetworkClientXLive_Slot8_AdjustorThunk", enter_A41210},
    {EXE_ROW(fn::network::MNetworkClientXLive_OnDisconnected), "auto_network", "MNetworkClientXLive_OnDisconnected", GAME_MEMBER(MNetworkClientXLive_OnDisconnected)},
    {s32(game::exe::fn::network::BSP_MNetworkServerXLive_Slot38_AdjustorThunk), "auto_network", "MNetworkServerXLive_Slot38_AdjustorThunk", enter_A41250},
    {EXE_ROW(fn::network::MNetworkServerXLive_Update), "auto_network", "MNetworkServerXLive_Update", GAME_MEMBER(MNetworkServerXLive_Update)},
};
extern "C" const x32::Fn k3a_00A40020 = GAME_MEMBER(XenonSystemManager_ResetSignInState); extern "C" void k3_00A40020(x32::Cpu& c) { k3a_00A40020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A410A0 = GAME_MEMBER(OnlineAwards_GrantIfSessionActive); extern "C" void k3_00A410A0(x32::Cpu& c) { k3a_00A410A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
