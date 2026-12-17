// xnetworka39c50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka39c50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka39c50e {
namespace {
// A39C50
s32 cNetworkClient_JoinLocalPlayer(BSP* self, s32 invited) {
    Object_2 local2{};
    local2.field_0 = invited;
    const s32 value = part<u8>(local2.field_0, 0);
    const s32 value2 = u8(value) != 0 ? kText_Invite : s32(game::exe::var::rdata::rdata_CE3A90);
    exe::function_4254B0(value2, kText_ONLINE_Client_Join_Local_Player_s, value2);
    s32 local{};
    local = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    local2.field_0 = u8(value) != 0;
    if (exe::XSessionJoinLocal(self->field_904, 1, &local, &local2, 0) == 0) return 0;
    return exe::function_A4D422(0);
}

// A39CC0
s32 cNetworkClient_LeaveLocalPlayer(BSP* self, s32 extra) {
    exe::function_4254B0_1(extra, kText_ONLINE_Client_Remove_Local_Player);
    const s32 activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    const s32 value_904 = self->field_904;
    s32 local{};
    local = activeUserSlot;
    if (exe::XSessionLeaveLocal(value_904, 1, &local, 0) == 0) return 0;
    return exe::function_A4D422(0);
}

// A39D10
void cNetworkClient_Update(BSP* self, u32) {
    if (self->field_818 != 0) {
        if (self->field_879 == 0) {
            if (self->field_880 != 0) callVirtual(self, 5 /* RunRecoilLoopAndLoadModelResource */);
        }
        else {
            exe::cNetworkClient_EnumerateLanServers(self);
        }
    }
}

// A39D40
void cNetworkClient_SetServerAddress(BSP* self, Object_3* sockaddrIn) {
    Object_4* object = pointer<Object_4>(self->field_874 + 3444);
    object->field_0 = sockaddrIn->field_0;
    object->field_4 = sockaddrIn->field_4;
    object->field_8 = sockaddrIn->field_8;
    object->field_C = sockaddrIn->field_C;
    self->field_878 = 1;
    exe::NetworkConsoleSend_ActivateFirstFreeChannel(g_F8ABDC, self->field_874 + 3444);
}

// A39D90
void cNetworkClient_Close(BSP* self) {
    exe::cNetworkConsole_UnregisterKey(self);
    exe::cNetworkConsole_CloseSockets(self);
    if (self->field_860 == 0) exe::cNetworkClient_DeleteSession(self);
    self->field_818 = 0;
}

// A39DC0
void cNetworkClient_DisconnectFromServer(BSP* self, s32 extra) {
    exe::function_4254B0_0(extra);
    exe::function_4254B0_0(extra);
    exe::NetworkConsoleSend_EnqueuePacket(g_F8ABDC, self->field_858, self->field_874 + 3444, 7, 0, 0, 0);
    if (self->field_860 == 0) exe::cNetworkClient_DeleteSession(self);
    if (self->field_880 != 0) self->field_880 = 0;
}

// A39E30
void cNetworkClient_Destruct(BSP* self) {
    self->table = kTable_BSP;
    const s32 value_874 = self->field_874;
    self->field_819 = 1;
    if (value_874 != 0 && self->field_878 != 0) {
        exe::NetworkConsoleSend_EnqueuePacket(g_F8ABDC, self->field_858, value_874 + 3444, 7, 0, 0, 0);
        exe::NetworkConsoleSend_RequestDisconnectByIpv4(g_F8ABDC, self->field_874 + 3444, 2.0f);
    }
    exe::cNetworkConsole_UnregisterKey(self);
    exe::cNetworkConsole_CloseSockets(self);
    if (self->field_860 == 0) exe::cNetworkClient_DeleteSession(self);
    self->field_818 = 0;
    exe::function_A39550(self);
}

// A39F00
s32 cNetworkClient_RemoveRemotePlayer(BSP* self, Object_5* object) {
    const s32 value_4 = object->field_4;
    exe::function_4254B0_3(value_4, kText_ONLINE_Client_Remove_Remote_Player_llx, object->field_0, value_4);
    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
    if (at<u64>(object, 0) == activeXuid) return exe::cNetworkClient_LeaveLocalPlayer(self);
    if (exe::XSessionLeaveRemote(self->field_904, 1, object, 0) == 0) return 0;
    return call<s32>(imported(kImport_xlive_1082), 0, {0});
}

// A39F70
// to polish: block left with break
bool cNetworkClient_Open(BSP* self, u32) {
    if (self->field_818 != 0) {
        exe::cNetworkConsole_UnregisterKey(self);
        exe::cNetworkConsole_CloseSockets(self);
        if (self->field_860 == 0) exe::cNetworkClient_DeleteSession(self);
        self->field_818 = 0;
    }
    auto* object_6 = g_F8A2FC.get();
    if (object_6 && callVirtual<bool>(object_6, 103) && g_E188A8->field_218C != 0) {
        self->field_861 = 1;
    }
    else {
        self->field_861 = 0;
    }
    do {
        if (callVirtual<bool>(g_F8A2FC.get(), 103)) {
            if (self->field_860 != 0) {
                exe::cNetworkConsole_RegisterKey(self);
                break;
            }
            self->field_860 = u8(callVirtual<s32>(g_F8A2FC.get(), 103));
        }
        if (self->field_860 != 0) exe::cNetworkConsole_RegisterKey(self);
    } while (false);
    exe::NetworkConsoleSend_SetOption150(g_F8ABDC, 0);
    if (callVirtual<s32>(self, 4 /* ActivateModelAndBulletClasses */) == 0) return false;
    exe::cNetworkConsole_OpenSockets(self);
    self->field_888 = 170;
    exe::XNetRandom(&self->field_889, 8);
    exe::NetworkConsoleSend_RegisterSocket(g_F8ABDC, self->field_858, 0);
    self->field_879 = 0;
    self->field_87C = 0;
    self->field_818 = 1;
    return true;
}

// A3A0C0
WideString* WideString_AssignCString(WideString* self, WideString* wideString) {
    const s32 value = addressOf(as<Object_9>(wideString->items_2));
    auto* wideString2 = wideString;
    WideString* wideString3{};
    for (;;) {
        wideString3 = as<WideString>(as<Object_9>(wideString2->items_2));
        if (wideString2->length == 0) break;
        wideString2 = wideString3;
    }
    exe::WideString_Resize(self, s32(addressOf(wideString3)) - value >> 1, 1);
    Object_10* object = pointer<Object_10>(part<s32>(self->items_2, 2));
    if (object) {
        s32 length2{};
        do {
            length2 = wideString->length;
            object->field_0 = u16(length2);
            wideString = advance(wideString, 2);
            object = advance(object, 2);
        } while (u16(length2) != 0);
    }
    return self;
}

// A3A110
// to polish: 4 places without a name
void WideString_AssignPadded(WideString* self, s32 length2) {
    exe::WideString_AssignCString(&g_E1953C, self);
    const u32 value = at<s32>(&g_E1953C, 0);
    exe::WideString_Resize(&g_E1953C, length2, 1);
    const u32 value2 = at<s32>(&g_E1953C, 0);
    if (value < value2) std::memset(pointer<void>(part<s32>(g_E1953C.items_2, 2) + s32(value * 2)), 32, (value2 - value) * 2);
}

// A3A160
void cNetworkClient_HandlePacket(BSP* self, s32 arg1, s32 arg2, WideString* wideString, u32 arg4) {
    if (arg1 != 0 && callVirtual<s32>(self, 1, {arg1 + 3444}) != 0) {
        const s32 value = arg2 - 1;
        switch (value) {
        case 0: {
            auto* child_207C = g_E188A8->field_207C.get();
            if (child_207C->field_9C != 7) child_207C->field_9C = 7;
            callVirtual(self, 9 /* GetUnderwaterArmourDefault */);
            return;
        }
        case 1: {
            auto* child_207C2 = g_E188A8->field_207C.get();
            if (child_207C2->field_9C != 5) child_207C2->field_9C = 5;
            g_E08898 = 1;
            return;
        }
        case 2: {
            auto* child_207C3 = g_E188A8->field_207C.get();
            if (child_207C3->field_9C != 5) child_207C3->field_9C = 5;
            g_E08898 = 2;
            return;
        }
        case 3: {
            auto* child_207C4 = g_E188A8->field_207C.get();
            if (child_207C4->field_9C != 5) child_207C4->field_9C = 5;
            g_E08898 = 3;
            return;
        }
        case 6: {
            callVirtual(self, 3, {self->field_874 + 3444});
            exe::cNetworkConsole_UnregisterKey(self);
            return;
        }
        case 8: {
            auto* child_207C5 = g_E188A8->field_207C.get();
            if (child_207C5->field_9C != 5) child_207C5->field_9C = 5;
            exe::WideString_AssignPadded(wideString, arg4 >> 1);
            g_E08898 = 4;
            return;
        }
        case 9: {
            auto* child_207C6 = g_E188A8->field_207C.get();
            if (child_207C6->field_9C != 5) child_207C6->field_9C = 5;
            g_E08898 = 5;
            return;
        }
        default: {
            exe::NetworkConsoleBase_HandlePacket(self, arg1, arg2, wideString, arg4);
            return;
        }
        }
    }
}

// ---- functions whose arguments come in registers
void enter_A39CC0(Cpu& c) { enterPrivate(c, 0, [&] { return cNetworkClient_LeaveLocalPlayer(incoming<BSP*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_A39DC0(Cpu& c) { enterPrivate(c, 0, [&] { return cNetworkClient_DisconnectFromServer(incoming<BSP*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_cNetworkClient_JoinLocalPlayer), "auto_network", "cNetworkClient_JoinLocalPlayer", GAME_MEMBER(cNetworkClient_JoinLocalPlayer)},
    {s32(game::exe::fn::network::BSP_cNetworkClient_LeaveLocalPlayer), "auto_network", "cNetworkClient_LeaveLocalPlayer", enter_A39CC0},
    {EXE_ROW(fn::network::BSP_cNetworkClient_Update), "auto_network", "cNetworkClient_Update", GAME_MEMBER(cNetworkClient_Update)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_SetServerAddress), "auto_network", "cNetworkClient_SetServerAddress", GAME_MEMBER(cNetworkClient_SetServerAddress)},
    {EXE_ROW(fn::network::cNetworkClient_Close), "auto_network", "cNetworkClient_Close", GAME_MEMBER(cNetworkClient_Close)},
    {s32(game::exe::fn::network::BSP_cNetworkClient_DisconnectFromServer), "auto_network", "cNetworkClient_DisconnectFromServer", enter_A39DC0},
    {EXE_ROW(fn::network::BSP_cNetworkClient_Destruct), "auto_network", "cNetworkClient_Destruct", GAME_MEMBER(cNetworkClient_Destruct)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_RemoveRemotePlayer), "auto_network", "cNetworkClient_RemoveRemotePlayer", GAME_MEMBER(cNetworkClient_RemoveRemotePlayer)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_Open), "auto_network", "cNetworkClient_Open", GAME_MEMBER(cNetworkClient_Open)},
    {EXE_ROW(fn::other::BSP_WideString_AssignCString), "auto_network", "WideString_AssignCString", GAME_MEMBER(WideString_AssignCString)},
    {EXE_ROW(fn::other::BSP_WideString_AssignPadded), "auto_network", "WideString_AssignPadded", GAME_REGISTERS(WideString_AssignPadded)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_HandlePacket), "auto_network", "cNetworkClient_HandlePacket", GAME_MEMBER(cNetworkClient_HandlePacket)},
};
extern "C" const x32::Fn k3a_00A39C50 = GAME_MEMBER(cNetworkClient_JoinLocalPlayer); extern "C" void k3_00A39C50(x32::Cpu& c) { k3a_00A39C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39F70 = GAME_MEMBER(cNetworkClient_Open); extern "C" void k3_00A39F70(x32::Cpu& c) { k3a_00A39F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39D10 = GAME_MEMBER(cNetworkClient_Update); extern "C" void k3_00A39D10(x32::Cpu& c) { k3a_00A39D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39D40 = GAME_MEMBER(cNetworkClient_SetServerAddress); extern "C" void k3_00A39D40(x32::Cpu& c) { k3a_00A39D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39E30 = GAME_MEMBER(cNetworkClient_Destruct); extern "C" void k3_00A39E30(x32::Cpu& c) { k3a_00A39E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39F00 = GAME_MEMBER(cNetworkClient_RemoveRemotePlayer); extern "C" void k3_00A39F00(x32::Cpu& c) { k3a_00A39F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3A0C0 = GAME_MEMBER(WideString_AssignCString); extern "C" void k3_00A3A0C0(x32::Cpu& c) { k3a_00A3A0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3A110 = GAME_REGISTERS(WideString_AssignPadded); extern "C" void k3_00A3A110(x32::Cpu& c) { k3a_00A3A110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3A160 = GAME_MEMBER(cNetworkClient_HandlePacket); extern "C" void k3_00A3A160(x32::Cpu& c) { k3a_00A3A160(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A39CC0 = &::game::xnetworka39c50e::enter_A39CC0; extern "C" void k3_00A39CC0(x32::Cpu& c) { k3a_00A39CC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A39DC0 = &::game::xnetworka39c50e::enter_A39DC0; extern "C" void k3_00A39DC0(x32::Cpu& c) { k3a_00A39DC0(c); }   // K3 direct target (batch 6: adapter of this module)
