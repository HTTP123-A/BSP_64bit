// xnetworka49840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka49840e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka49840e {
namespace {
// A49840
// to polish: 3 places without a name
s32 XLiveVoice_IsRemoteTalking(XLiveVoice* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 local{};
    local = arg3;
    const s32 local2 = local;
    if (at<s32>(self, local2 * 4 + 132) == 0) return 0;
    s32 result = callInterface<s32>(self->field_78.get(), 15, {arg1, arg2});
    const s32 result2 = callInterface<s32>(self->field_78.get(), 13, {local2});
    if (result != 0) {
        if (exe::XLiveVoice_FindRemoteTalker(self, arg1, arg2, &local) < 0) return 0;
        Object_2* object = pointer<Object_2>(self->field_80 + local * 56);
        if (at<s32>(object, local2 * 4 + 24) != 0 || object->items_28[local2] != 0 || at<s32>(object, local2 * 4 + 8) == -1) result = 0;
        if (result2 == 0 && self->items_C4[local2] == 0) return 0;
    }
    return result;
}

// A49920
void XLiveMatchmaking_RemoveResultAt(XLiveMatchmaking* self, u32 index) {
    const u32 value_1808 = self->field_1808;
    if (index < value_1808) {
        const u32 value = value_1808 - 1;
        self->field_1808 = value;
        auto* object = as<Object_6>(advance(self, s32(index) * 246));
        std::memcpy(object, &object->field_F6, (value - index) * 246);
    }
}

// A49990
void XLiveHostQos_RemoveEntryAt(XLiveHostQos* self, u32 index) {
    const u32 value_78 = self->field_78;
    if (index < value_78) {
        const u32 value = value_78 - 1;
        self->field_78 = value;
        auto* object = as<Object_8>(advance(self, s32(index) * 118));
        std::memcpy(object, &object->field_76, (value - index) * 118);
    }
}

// A499D0
XLiveSession* XLiveSession_Construct(XLiveSession* self) {
    self->field_158 = 0;
    self->field_160 = 0;
    self->field_130 = 0;
    self->field_15C = 0;
    self->field_C0 = 0;
    return self;
}

// A49A00
s32 XLiveSession_FlagRestart_Provisional(XLiveSession* self) {
    const s32 value_158 = self->field_158;
    switch (value_158) {
    case 1: case 2: {
        self->field_160 = 1;
        return 0;
    }
    case 4: {
        self->field_158 = 2;
        return 0;
    }
    default: {
        return -0x7FFF0001;
    }
    }
}

// A49B00
s32 XLiveSession_Start(XLiveSession* self) {
    if (self->field_C0 != 0) return 0;
    self->field_C0 = 1;
    self->field_C4 = 0;
    return exe::XSessionStart(self->field_12C, 0, 0);
}

// A49B30
s32 XLiveSession_End(XLiveSession* self) {
    if (self->field_C4 != 0) return 0;
    if (self->field_C0 == 0) {
        self->field_C0 = 1;
        self->field_C4 = 0;
        exe::XSessionStart(self->field_12C, 0, 0);
    }
    self->field_C0 = 0;
    self->field_C4 = 1;
    return exe::XSessionEnd(self->field_12C, 0);
}

// A49B90
s32 XLiveSession_JoinRemotePlayer(XLiveSession* self, Object_10* xuid, s32 invited) {
    Object_11 local{};
    local.field_0 = invited;
    const s32 value = part<u8>(local.field_0, 0);
    const s32 value2 = u8(value) != 0 ? kText_TRUE : kText_FALSE;
    const s32 value_4 = xuid->field_4;
    exe::function_4254B0(value_4, kText_ONLINE_Server_Join_Remote_Player_llx_Inv, xuid->field_0, value_4, value2);
    const s32 value_12C = self->field_12C;
    local.field_0 = u8(value) != 0;
    if (exe::XSessionJoinRemote(value_12C, 1, xuid, &local, 0) == 0) return 0;
    return exe::function_A4D422(0);
}

// A49C10
s32 XLiveSession_StartQosListen(XLiveSession* self, s32 arg1, s32 arg2, s32 arg3) {
    u32 value = arg3 == 0 ? 4u : 12u;
    if (self->field_130 == 0) value |= 1;
    const s32 xNetQosListen = exe::XNetQosListen(&self->field_C7, arg1, arg2, arg3, value);
    if (xNetQosListen == 0) {
        self->field_130 = 1;
        return 0;
    }
    exe::function_4254B0_2(xNetQosListen, kText_Failed_to_start_QoS_listener_error_0x_08, xNetQosListen);
    return xNetQosListen;
}

// A49C80
s32 XLiveSession_StopQosListen(XLiveSession* self) {
    if (self->field_130 == 0) return 0;
    const s32 xNetQosListen = exe::XNetQosListen(&self->field_C7, 0, 0, 0, 16);
    if (xNetQosListen == 0) {
        self->field_130 = 0;
        return 0;
    }
    exe::function_4254B0_2(xNetQosListen, kText_Warning_Failed_to_stop_QoS_listener_erro, xNetQosListen);
    return xNetQosListen;
}

// A49CF0
XLiveMatchmaking* XLiveMatchmaking_Construct(XLiveMatchmaking* self) {
    self->field_1808 = 0u;
    self->field_193C = 0;
    self->field_1940 = 1;
    self->field_1938 = 0;
    self->field_1960 = 0;
    return self;
}

// A49D20
// to polish: 3 places without a name
s32 XLiveMatchmaking_ReleaseQosAndRelinkResults(XLiveMatchmaking* self) {
    if (self->field_193C != 4) return -0x7FFF0001;
    const s32 value_1938 = self->field_1938;
    if (value_1938 != 0) {
        exe::function_A4D45E(value_1938);
        self->field_1938 = 0;
    }
    const u32 value_1808 = self->field_1808;
    if (value_1808 == 0u) return 0;
    auto* object = &self->field_1870;
    auto* object2 = as<Object_4>(self->items_BE);
    u32 value = value_1808;
    for (;;) {
        object2->field_34 = 0;
        object->field_0.address = addressOf(advance(object2, -24));
        at<s32>(object, -100) = addressOf(object2);
        object->field_64.address = addressOf(advance(object2, -16));
        object = advance(object, 4);
        object2 = advance(object2, 246);
        const u32 value2 = value - 1;
        if (value == 1u) break;
        value = value2;
    }
    auto* object3 = &self->field_1870;
    void* p = &self->field_180C;
    if (exe::XNetQosLookup(value_1808, p, object3, &self->field_1870.field_64, 0, 0, 0, 8, 64000, 0, 0, &self->field_1938) != 0) {
        return -0x7FFFBFFB;
    }
    self->field_193C = 3;
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_XLiveVoice_IsRemoteTalking), "auto_network", "XLiveVoice_IsRemoteTalking", GAME_MEMBER(XLiveVoice_IsRemoteTalking)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_RemoveResultAt), "auto_network", "XLiveMatchmaking_RemoveResultAt", GAME_MEMBER(XLiveMatchmaking_RemoveResultAt)},
    {EXE_ROW(fn::network::BSP_XLiveHostQos_RemoveEntryAt), "auto_network", "XLiveHostQos_RemoveEntryAt", GAME_MEMBER(XLiveHostQos_RemoveEntryAt)},
    {EXE_ROW(fn::network::BSP_XLiveSession_Construct), "auto_network", "XLiveSession_Construct", GAME_MEMBER(XLiveSession_Construct)},
    {EXE_ROW(fn::network::BSP_XLiveSession_FlagRestart_Provisional), "auto_network", "XLiveSession_FlagRestart_Provisional", GAME_MEMBER(XLiveSession_FlagRestart_Provisional)},
    {EXE_ROW(fn::network::BSP_XLiveSession_Start), "auto_network", "XLiveSession_Start", GAME_MEMBER(XLiveSession_Start)},
    {EXE_ROW(fn::network::BSP_XLiveSession_End), "auto_network", "XLiveSession_End", GAME_MEMBER(XLiveSession_End)},
    {EXE_ROW(fn::network::BSP_XLiveSession_JoinRemotePlayer), "auto_network", "XLiveSession_JoinRemotePlayer", GAME_MEMBER(XLiveSession_JoinRemotePlayer)},
    {EXE_ROW(fn::network::BSP_XLiveSession_StartQosListen), "auto_network", "XLiveSession_StartQosListen", GAME_MEMBER(XLiveSession_StartQosListen)},
    {EXE_ROW(fn::network::BSP_XLiveSession_StopQosListen), "auto_network", "XLiveSession_StopQosListen", GAME_MEMBER(XLiveSession_StopQosListen)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_Construct), "auto_network", "XLiveMatchmaking_Construct", GAME_MEMBER(XLiveMatchmaking_Construct)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_ReleaseQosAndRelinkResults), "auto_network", "XLiveMatchmaking_ReleaseQosAndRelinkResults", GAME_MEMBER(XLiveMatchmaking_ReleaseQosAndRelinkResults)},
};
extern "C" const x32::Fn k3a_00A49840 = GAME_MEMBER(XLiveVoice_IsRemoteTalking); extern "C" void k3_00A49840(x32::Cpu& c) { k3a_00A49840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49920 = GAME_MEMBER(XLiveMatchmaking_RemoveResultAt); extern "C" void k3_00A49920(x32::Cpu& c) { k3a_00A49920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49990 = GAME_MEMBER(XLiveHostQos_RemoveEntryAt); extern "C" void k3_00A49990(x32::Cpu& c) { k3a_00A49990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49B00 = GAME_MEMBER(XLiveSession_Start); extern "C" void k3_00A49B00(x32::Cpu& c) { k3a_00A49B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49B30 = GAME_MEMBER(XLiveSession_End); extern "C" void k3_00A49B30(x32::Cpu& c) { k3a_00A49B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49B90 = GAME_MEMBER(XLiveSession_JoinRemotePlayer); extern "C" void k3_00A49B90(x32::Cpu& c) { k3a_00A49B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49C10 = GAME_MEMBER(XLiveSession_StartQosListen); extern "C" void k3_00A49C10(x32::Cpu& c) { k3a_00A49C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49C80 = GAME_MEMBER(XLiveSession_StopQosListen); extern "C" void k3_00A49C80(x32::Cpu& c) { k3a_00A49C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49D20 = GAME_MEMBER(XLiveMatchmaking_ReleaseQosAndRelinkResults); extern "C" void k3_00A49D20(x32::Cpu& c) { k3a_00A49D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A499D0 = GAME_MEMBER(XLiveSession_Construct); extern "C" void k3_00A499D0(x32::Cpu& c) { k3a_00A499D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49A00 = GAME_MEMBER(XLiveSession_FlagRestart_Provisional); extern "C" void k3_00A49A00(x32::Cpu& c) { k3a_00A49A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49CF0 = GAME_MEMBER(XLiveMatchmaking_Construct); extern "C" void k3_00A49CF0(x32::Cpu& c) { k3a_00A49CF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
