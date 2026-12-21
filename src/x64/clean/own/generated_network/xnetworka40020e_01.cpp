// xnetworka40020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka40020e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka40020e {
namespace {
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
const bool installed = install(rows);
}  // namespace
}
