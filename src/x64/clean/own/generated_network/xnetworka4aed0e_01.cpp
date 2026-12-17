// xnetworka4aed0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka4aed0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka4aed0e {
namespace {
// A4AED0
s32 XLiveSession_LeaveLocalPlayer(XLiveSession* self, s32 extra) {
    exe::function_4254B0(extra, kText_ONLINE_Server_Remove_Local);
    const s32 activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    const s32 value_12C = self->field_12C;
    s32 local{};
    local = activeUserSlot;
    if (exe::XSessionLeaveLocal(value_12C, 1, &local, 0) == 0) return 0;
    return exe::function_A4D422(0);
}

// A4AF20
s32 XLiveSession_CompleteDelete(XLiveSession* self) {
    auto* p = &self->field_110;
    if (self->field_110 == 997) return 0;
    exe::function_A4D4A6(self->field_12C);
    self->field_12C = -1;
    const s32 result = exe::function_A4D422(p);
    if (result == 0) {
        self->field_158 = result;
        self->field_160 = result;
    }
    return result;
}

// A4AF70
void XLiveMatchmaking_CancelSearch(XLiveMatchmaking* self) {
    const s32 value_1938 = self->field_1938;
    if (value_1938 != 0) {
        exe::function_A4D45E(value_1938);
        self->field_1938 = 0;
    }
    auto* object = &self->field_1944;
    if (self->field_1944.field_0 == 997) exe::function_A4D416(object);
    self->field_1808 = 0;
    const s32 value_1960 = self->field_1960;
    if (value_1960 != 0) {
        exe::free(value_1960);
        self->field_1960 = 0;
    }
}

// A4AFD0
void XLiveHostQos_Cancel(XLiveHostQos* self) {
    if (u32(self->field_8C - 1) > 3u) return;
    const s32 value_88 = self->field_88;
    if (value_88 != 0) {
        exe::function_A4D45E(value_88);
        self->field_88 = 0;
    }
    self->field_78 = 0;
    self->field_8C = 0;
    self->field_90 = 1;
}

// A4B020
void XLiveSession_TerminateXNet_Thunk(XLiveSession* self) {
    exe::XLiveSession_TerminateXNet(self);
}

// A4B030
s32 XLiveSession_CompleteCreate(XLiveSession* self) {
    auto* p = &self->field_110;
    if (self->field_110 != 997) {
        if (exe::function_A4D422(p) != 0) {
            u32 local{};
            exe::function_A4D42E(p, &local, 0);
            exe::function_A4D422(p);
            return -0x7FFF0001;
        }
        self->field_B8 = self->field_C7;
        self->field_A8 = self->field_F3;
        self->field_BC = self->field_CB;
        auto* p2 = &self->field_C7;
        self->field_AC = self->field_F7;
        self->field_B0 = self->field_FB;
        self->field_B4 = self->field_FF;
        g_E188A8->field_2158 = self->field_108;
        g_E188A8->field_215C = self->field_10C;
        self->field_158 = 4;
        const s32 global_E0E3F0 = g_E0E3F0;
        const s32 value = global_E0E3F0 + 1;
        u16* p3 = pointer<u16>(global_E0E3F0 + 2);
        const s32 value2 = addressOf(p3 + 1);
        u16* p4{};
        for (;;) {
            p4 = p3 + 1;
            if (*p3 == 0) break;
            p3 = p4;
        }
        const s32 value3 = s32(addressOf(p4)) - value2 >> 1;
        const s32 value4 = self->field_130 != 0 ? 4 : 5;
        const s32 xNetQosListen = exe::XNetQosListen(p2, value, value3 * 2, 0, value4);
        if (xNetQosListen == 0) {
            self->field_130 = 1;
        }
        else {
            exe::function_4254B0_2(xNetQosListen, kText_Failed_to_start_QoS_listener_error_0x_08, xNetQosListen);
        }
        exe::XLiveSession_JoinLocalPlayer(self);
        if (self->field_160 != 0) {
            const s32 provisional = exe::XLiveSession_FlagRestart_Provisional(self);
            return provisional;
        }
    }
    return 0;
}

// A4B180
s32 XLiveSession_RemoveRemotePlayer(XLiveSession* self, Object_6* object) {
    const s32 value_4 = object->field_4;
    exe::function_4254B0_3(value_4, kText_ONLINE_Server_Remove_Remote_Player_llx, object->field_0, value_4);
    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
    if (at<u64>(object, 0) == activeXuid) return exe::XLiveSession_LeaveLocalPlayer(self);
    if (exe::XSessionLeaveRemote(self->field_12C, 1, object, 0) == 0) return 0;
    return call<s32>(imported(kImport_xlive_1082), 0, {0});
}

// A4B1F0
s32 XLiveSession_PollOverlapped(XLiveSession* self) {
    const s32 value_158 = self->field_158;
    s32 completeCreate{};
    switch (value_158) {
    case 0: case 2: case 4: {
        return 0;
    }
    case 1: {
        completeCreate = exe::XLiveSession_CompleteCreate(self);
        break;
    }
    case 3: {
        exe::XLiveSession_StopQosListen(self);
        completeCreate = exe::XLiveSession_CompleteDelete(self);
        break;
    }
    default: {
        return -0x7FFF0001;
    }
    }
    if (completeCreate < 0) exe::XLiveSession_TerminateXNet(self);
    return completeCreate;
}

// A4B250
void XLiveMatchmaking_Reset(XLiveMatchmaking* self) {
    const s32 value = self->field_193C - 1;
    switch (value) {
    case 0: case 1: case 3: case 11: {
        exe::XLiveMatchmaking_CancelSearch(self);
        self->field_193C = 0;
        self->field_1940 = 1;
        return;
    }
    default: {
        return;
    }
    }
}

// A4B2A0
s32 XLiveMatchmaking_BeginSearch20(XLiveMatchmaking* self, s32 a, s32 b) {
    s32 global_F8AEFC = g_F8AEFC;
    if (global_F8AEFC == 0) global_F8AEFC = game::exe::var::data::data_F8AC02;
    exe::function_4254B0_2(global_F8AEFC, kText_MatchMaking_Query_ID_s, global_F8AEFC);
    if (self->field_193C != 0) {
        exe::XLiveMatchmaking_CancelSearch(self);
        self->field_193C = 0;
        if (self->field_193C != 0) return -0x7FFF0001;
    }
    auto* object = &self->field_1944;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    s32 local{};
    local = 0;
    if (exe::XSessionSearchEx(32, exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 25, 1, 0, 0, 0, 0, &local, 0, object) != 122) {
        return -0x7FFF0001;
    }
    const s32 local2 = local;
    if (local2 == 0) return -0x7FFF0001;
    const s32 new_ = exe::operator_new(local2);
    self->field_1960 = new_;
    if (new_ == 0) return -0x7FFF0001;
    g_F8AC30 = a;
    g_F8AC20 = 0x200000d8;
    g_F8AC34 = b;
    g_F8AC28 = 2;
    g_F8AC08 = 32778;
    const bool yes = g_F8A2FC->field_4D == 0;
    g_F8AC10 = 32779;
    g_F8AC14 = 0;
    g_F8AC0C = yes;
    const s32 value_1960 = self->field_1960;
    if (exe::XSessionSearchEx(32, exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 25, 1, 1, 2, game::exe::var::data::data_F8AC20, game::exe::var::data::data_F8AC08, &local, value_1960, object) != 997) {
        return -0x7FFF0001;
    }
    self->field_193C = 1;
    return 0;
}

// A4B460
void XLiveMatchmaking_Reset_Copy(XLiveMatchmaking* self) {
    exe::XLiveMatchmaking_Reset(self);
}

// A4B490
// to polish: 2 places without a name, block left with break
s32 XLiveMatchmaking_SelectQueryId(u32 arg1, u32 arg2) {
    if ((arg1 | arg2) != 0u) {
        const s32 value = arg1 & 0x80u;
        String string{};
        if (value == 0) {
            string.length = 0;
        }
        else {
            string.length = 1;
        }
        const s32 value2 = arg1 & 0x10u;
        const bool yes = value2 != 0;
        const s32 value3 = arg1 & 0x20u;
        const bool yes2 = value3 != 0;
        const s32 value4 = arg1 & 0x40u;
        const bool yes3 = value4 != 0;
        s32 value5{};
        do {
            const s32 value6 = arg1 & 1;
            if (value6 == 0) {
                const s32 value7 = arg1 & 2;
                if (value7 == 0) {
                    const s32 value8 = arg1 & 4;
                    if (value8 == 0) {
                        const s32 value9 = arg1 & 8;
                        if (value9 == 0) {
                            value5 = 0;
                            break;
                        }
                    }
                }
            }
            value5 = 1;
        } while (false);
        const s32 length2 = string.length;
        const s32 value10 = value5 + yes3 + yes2 + yes + length2;
        if (value10 == 1) {
            if (length2 != 0) return 3;
            if (yes) return 1;
            if (yes2) return 2;
            if (yes3) return 4;
            if (value5 != 0) return 5;
        }
        else if (u32(value10 - 2) <= 2u) {
            string.length = 0;
            string.characters.address = 0;
            String string2{};
            if (length2 != 0) {
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_D08204));
                exe::NativeString_Append(&string, &string2);
                exe::NativeString_DestroyStorage(&string2);
            }
            if (yes) {
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_D16604));
                exe::NativeString_Append(&string, &string2);
                exe::NativeString_DestroyStorage(&string2);
            }
            if (yes2) {
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_D162D4));
                exe::NativeString_Append(&string, &string2);
                exe::NativeString_DestroyStorage(&string2);
            }
            if (yes3) {
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_D16524));
                exe::NativeString_Append(&string, &string2);
                exe::NativeString_DestroyStorage(&string2);
            }
            if (value5 != 0) {
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_D16528));
                exe::NativeString_Append(&string, &string2);
                exe::NativeString_DestroyStorage(&string2);
            }
            auto* string3 = pointer<String>(game::exe::var::data::data_F8AD48);
            s32 value11 = 5;
            bool leave = false;
            do {
                if (exe::NativeString_MatchesAtOffset(string3, &string, 0)) {
                    leave = true;
                    break;
                }
                string3 += 2;
                ++value11;
            } while (s32(addressOf(string3)) < s32(game::exe::var::data::data_F8AEE8));
            if (leave) {
                auto* characters = string.characters.get();
                const s32 value12 = at<s32>(game::exe::var::data::data_F8AD00, value11 * 16);
                if (characters) {
                    const s32 value13 = string.length + 1;
                    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value13, 1);
                }
                return value12;
            }
            string.destroy();
        }
    }
    return 0;
}

// ---- functions whose arguments come in registers
void enter_A4AED0(Cpu& c) { enterPrivate(c, 0, [&] { return XLiveSession_LeaveLocalPlayer(incoming<XLiveSession*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_XLiveSession_LeaveLocalPlayer), "auto_network", "XLiveSession_LeaveLocalPlayer", enter_A4AED0},
    {EXE_ROW(fn::network::BSP_XLiveSession_CompleteDelete), "auto_network", "XLiveSession_CompleteDelete", GAME_MEMBER(XLiveSession_CompleteDelete)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_CancelSearch), "auto_network", "XLiveMatchmaking_CancelSearch", GAME_MEMBER(XLiveMatchmaking_CancelSearch)},
    {EXE_ROW(fn::network::BSP_XLiveHostQos_Cancel), "auto_network", "XLiveHostQos_Cancel", GAME_MEMBER(XLiveHostQos_Cancel)},
    {EXE_ROW(fn::network::BSP_XLiveSession_TerminateXNet_Thunk), "auto_network", "XLiveSession_TerminateXNet_Thunk", GAME_MEMBER(XLiveSession_TerminateXNet_Thunk)},
    {EXE_ROW(fn::network::BSP_XLiveSession_CompleteCreate), "auto_network", "XLiveSession_CompleteCreate", GAME_MEMBER(XLiveSession_CompleteCreate)},
    {EXE_ROW(fn::network::BSP_XLiveSession_RemoveRemotePlayer), "auto_network", "XLiveSession_RemoveRemotePlayer", GAME_MEMBER(XLiveSession_RemoveRemotePlayer)},
    {EXE_ROW(fn::network::BSP_XLiveSession_PollOverlapped), "auto_network", "XLiveSession_PollOverlapped", GAME_MEMBER(XLiveSession_PollOverlapped)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_Reset), "auto_network", "XLiveMatchmaking_Reset", GAME_MEMBER(XLiveMatchmaking_Reset)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_BeginSearch20), "auto_network", "XLiveMatchmaking_BeginSearch20", GAME_MEMBER(XLiveMatchmaking_BeginSearch20)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_Reset_Copy), "auto_network", "XLiveMatchmaking_Reset_Copy", GAME_MEMBER(XLiveMatchmaking_Reset_Copy)},
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_SelectQueryId), "auto_network", "XLiveMatchmaking_SelectQueryId", GAME_STDCALL(XLiveMatchmaking_SelectQueryId)},
};
extern "C" const x32::Fn k3a_00A4AFD0 = GAME_MEMBER(XLiveHostQos_Cancel); extern "C" void k3_00A4AFD0(x32::Cpu& c) { k3a_00A4AFD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B1F0 = GAME_MEMBER(XLiveSession_PollOverlapped); extern "C" void k3_00A4B1F0(x32::Cpu& c) { k3a_00A4B1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B490 = GAME_STDCALL(XLiveMatchmaking_SelectQueryId); extern "C" void k3_00A4B490(x32::Cpu& c) { k3a_00A4B490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4AF20 = GAME_MEMBER(XLiveSession_CompleteDelete); extern "C" void k3_00A4AF20(x32::Cpu& c) { k3a_00A4AF20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4AF70 = GAME_MEMBER(XLiveMatchmaking_CancelSearch); extern "C" void k3_00A4AF70(x32::Cpu& c) { k3a_00A4AF70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B020 = GAME_MEMBER(XLiveSession_TerminateXNet_Thunk); extern "C" void k3_00A4B020(x32::Cpu& c) { k3a_00A4B020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B030 = GAME_MEMBER(XLiveSession_CompleteCreate); extern "C" void k3_00A4B030(x32::Cpu& c) { k3a_00A4B030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B180 = GAME_MEMBER(XLiveSession_RemoveRemotePlayer); extern "C" void k3_00A4B180(x32::Cpu& c) { k3a_00A4B180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B250 = GAME_MEMBER(XLiveMatchmaking_Reset); extern "C" void k3_00A4B250(x32::Cpu& c) { k3a_00A4B250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B2A0 = GAME_MEMBER(XLiveMatchmaking_BeginSearch20); extern "C" void k3_00A4B2A0(x32::Cpu& c) { k3a_00A4B2A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4B460 = GAME_MEMBER(XLiveMatchmaking_Reset_Copy); extern "C" void k3_00A4B460(x32::Cpu& c) { k3a_00A4B460(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A4AED0 = &::game::xnetworka4aed0e::enter_A4AED0; extern "C" void k3_00A4AED0(x32::Cpu& c) { k3a_00A4AED0(c); }   // K3 direct target (batch 6: adapter of this module)
