// xnetworka39480e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka39480e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka39480e {
namespace {
// A39480
void cNetworkConsole_RegisterKey(BSP* self) {
    if (self->field_861 == 0 && self->field_860 != 0) {
        void* p = &self->field_848;
        void* p2 = &self->field_840;
        if (exe::XNetCreateKey(p2, p) == 0) exe::XNetRegisterKey(p2, p);
    }
}

// A394C0
void cNetworkConsole_UnregisterKey(BSP* self) {
    if (self->field_861 == 0 && self->field_860 != 0) exe::function_A4D488(&self->field_840);
    self->field_860 = 0;
    self->field_861 = 0;
}

// A39570
BSP* cNetworkClient_Construct(BSP* self) {
    exe::cNetworkConsole_Construct(self);
    self->field_878 = 0;
    self->field_879 = 0;
    self->field_87C = 0;
    self->field_819 = 0;
    self->field_880 = 0;
    self->field_90C = 0;
    self->field_908 = 0;
    self->field_8A0 = 0;
    self->field_904 = 0;
    self->field_899 = 0;
    self->table = kTable_BSP;
    self->field_89C = 7;
    return self;
}

// A39690
void cNetworkClient_StartSession(BSP* self) {
    self->field_90C = 1;
    exe::XSessionStart(self->field_904, 0, 0);
}

// A396B0
s32 cNetworkClient_EndSession(BSP* self) {
    const s32 value_904 = self->field_904;
    if (value_904 == 0 || self->field_90D != 0 || self->field_90C == 0) return 0;
    self->field_90D = 1;
    return exe::XSessionEnd(value_904, 0);
}

// A396E0
s32 cNetworkClient_JoinRemotePlayer(BSP* self, Object_2* xuid, s32 invited) {
    Object_3 local{};
    local.field_0 = invited;
    const s32 value = part<u8>(local.field_0, 0);
    const s32 value2 = u8(value) != 0 ? kText_Invite : s32(game::exe::var::rdata::rdata_CE3A90);
    const s32 value_4 = xuid->field_4;
    exe::function_4254B0(value_4, kText_ONLINE_Client_Join_Remote_Player_llx_s, xuid->field_0, value_4, value2);
    const s32 value_904 = self->field_904;
    local.field_0 = u8(value) != 0;
    if (exe::XSessionJoinRemote(value_904, 1, xuid, &local, 0) == 0) return 0;
    return exe::function_A4D422(0);
}

// A39750
s32 cNetworkClient_PollCreateResult(BSP* self) {
    if (self->field_908 == 1) {
        auto* p = &self->field_8E8;
        if (self->field_8E8 != 997) {
            if (exe::function_A4D422(p) == 0) {
                self->field_908 = 0;
                return 535;
            }
            s32 local{};
            const s32 result = exe::function_A4D42E(p, &local, 0);
            const s32 result2 = exe::function_A4D422(p);
            exe::function_4254B0(result2, kText_ONLINE____Client_Session_hiba_x_x_x, local, result, result2);
            return -0x7FFF0001;
        }
    }
    return 0;
}

// A397D0
void cNetworkClient_DeleteSession(BSP* self, s32 extra) {
    exe::function_4254B0_1(extra, kText_NETWORK_CLIENT_SessionDelete);
    const s32 value_904 = self->field_904;
    if (value_904 != 0) {
        if (self->field_90D == 0 && self->field_90C != 0) {
            exe::function_4254B0_1(extra, kText_ONLINE_cNetworkClient_SessionEnd);
            self->field_90D = 1;
            exe::XSessionEnd(value_904, 0);
        }
        if (self->field_90E == 0) {
            exe::function_4254B0_1(exe::XSessionDelete(self->field_904, 0), kText_NETWORK_CLIENT_SessionDeleted);
            self->field_90E = 1;
            exe::function_A4D4A6(self->field_904);
            self->field_904 = 0;
        }
        self->field_904 = 0;
    }
}

// A39870
void cNetworkClient_SendConnect(BSP* self, s32 arg1, s32 arg2) {
    exe::SessionTransport_EnqueueNormal(self, 0, self->field_874, arg1, arg2);
    u32 local[4]{};
    callVirtual(g_1090AB0.get(), 8, {local});
    exe::function_4254B0_0(self->field_874->field_D78);
}

// A39900
// to polish: block left with break
void cNetworkClient_EnumerateLanServers(BSP* self) {
    if (self->field_861 == 0) {
        if (self->field_87C < 10) {
            struct { Object_6 part; u8 rest[8]; } local2_{};
            Object_6& local2 = local2_.part;
            local2.field_0 = 2;
            local2.field_4 = -1;
            const s32 result = exe::function_A4D494(1003);
            const s32 value_85C = self->field_85C;
            local2.field_2 = u16(result);
            const s32 sendToLocked = exe::NetworkConsoleSend_SendToLocked(g_F8ABDC, value_85C, &self->field_888, 9, &local2);
            ++self->field_87C;
            self->field_884 = sendToLocked;
            if (sendToLocked == -1) {
                const s32 xSocketWSAGetLastError = exe::XSocketWSAGetLastError();
                const s32 value_87C = self->field_87C;
                exe::function_4254B0_3(value_87C, kText_EnumeratingServers_d_LastErrorCode_d, value_87C, xSocketWSAGetLastError);
            }
        }
        struct { Object_5 part; u8 rest[8]; } local_{};
        Object_5& local = local_.part;
        Object_7 local3{};
        const s32 recvFromLocked = exe::NetworkConsoleSend_RecvFromLocked(g_F8ABDC, self->field_85C, &local3, 332, &local);
        exe::XSocketWSAGetLastError();
        if (recvFromLocked != -1 && recvFromLocked == 332 && local3.field_0 == 153) {
            auto* object = as<Object_15>(advance(&self->field_888, 1));
            auto* object2 = &local3.field_42;
            u32 value = 8u;
            bool leave = false;
            do {
                if (at<s32>(object2, 0) != at<s32>(object, 0)) {
                    leave = true;
                    break;
                }
                value -= 4;
                object = advance(object, 4);
                object2 = advance(object2, 4);
            } while (value >= 4u);
            bool leave2{};
            s32 value2{};
            do {
                leave2 = false;
                s32 value_0{};
                s32 value_02{};
                if (!leave) {
                    if (value == 0u) break;
                    value_02 = object2->field_0;
                    value_0 = object->field_0;
                    value2 = value_02 - value_0;
                    if (value_02 != value_0) {
                        leave2 = true;
                        break;
                    }
                }
                else {
                    value_02 = object2->field_0;
                    value_0 = object->field_0;
                    value2 = value_02 - value_0;
                    if (value_02 != value_0) {
                        leave2 = true;
                        break;
                    }
                }
                const s32 value3 = value - 1;
                auto* object3 = as<Object_16>(object->items_1);
                auto* object4 = as<Object_9>(object2->items_1);
                if (value3 != 0) {
                    const s32 value_03 = object4->field_0;
                    const s32 value_04 = object3->field_0;
                    value2 = value_03 - value_04;
                    if (value_03 == value_04) {
                        const s32 value4 = value3 - 1;
                        auto* object5 = &object3->field_1;
                        auto* object6 = &object4->field_1;
                        if (value4 != 0) {
                            const s32 value_05 = object6->field_0;
                            const s32 value_06 = object5->field_0;
                            value2 = value_05 - value_06;
                            if (value_05 == value_06) {
                                auto* p = &object5->field_1;
                                auto* p2 = &object6->field_1;
                                if (value4 != 1) {
                                    const s32 p22 = *p2;
                                    const s32 p3 = *p;
                                    value2 = p22 - p3;
                                    if (p22 != p3) leave2 = true;
                                }
                            }
                            else {
                                leave2 = true;
                            }
                        }
                    }
                    else {
                        leave2 = true;
                    }
                }
            } while (false);
            const s32 value5 = leave2 ? (value2 > 0 ? 1 : -1) : 0;
            if (value5 == 0) {
                struct { Object_11 part; u8 rest[4]; } local4_{};
                Object_11& local4 = local4_.part;
                const s32 value6 = local4.field_2 & 0xE0u;
                const s32 value7 = u8(value6);
                if (value6 == 0 || u8(value7) == 64) {
                    struct { Object_13 part; u8 rest[24]; } local6_{};
                    Object_13& local6 = local6_.part;
                    const s32 value_7 = local6.field_7;
                    const s32 value_6 = local6.field_6;
                    exe::function_4254B0_9(value_6, kText_GameFound_HA_d_d_d_d_BCA_d_d_d_d, value_6, value_7, local6.field_8, local6.field_9, local.field_4, local.field_5, local.field_6, local.field_7);
                    Object_14 local7{};
                    if (local7.field_C4 == 136) {
                        struct { Object_12 part; u8 rest[8]; } local5_{};
                        Object_12& local5 = local5_.part;
                        callVirtual(self, 7, {&local7.field_2, 136, &local4.field_2, &local5.field_2, &local6.field_2});
                    }
                    else {
                        exe::function_4254B0_1(value_6, s32(game::exe::var::rdata::rdata_D23D04));
                    }
                }
            }
        }
    }
}

// A39B10
Object_4* cNetworkClient_ResolvePacketSource(BSP* self, Object_18* object) {
    if (object) {
        auto* child_874 = self->field_874.get();
        if (child_874 && at<s32>(child_874, 3448) == object->field_4) return child_874;
    }
    Object_19* object2 = pointer<Object_19>(g_E188A8 + 6348);
    s32 value = 0;
    for (;;) {
        auto* child_50 = object2->field_0->field_50.get();
        if (child_50 && child_50->field_D78 == object->field_4) return self->field_874.get();
        ++value;
        object2 = advance(object2, 4);
        if (value >= 8) {
            exe::function_4254B0_1(value, kText_ki_a_franc_kuldozget_nekem_csomagokat_a);
            return nullptr;
        }
    }
}

// A39B80
s32 NetworkClient_Connect(NetworkClient* self) {
    auto* object = &self->field_8E8;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    auto* xenonSystemManager = g_F8ABE8.get();
    s32 value{};
    s32 value2{};
    if (g_F8A2FC->field_4D == 0) {
        value2 = 1;
        value = 1070;
    }
    else {
        value2 = 0;
        value = 1086;
    }
    exe::function_4254B0_1(exe::function_A4D3F2(exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager), 32778, value2), kText_cNetworkClient_Connect_XSessionCreate);
    if (exe::XSessionCreate(value, exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 8, 8, &self->field_8E0, &self->field_8A4, object, &self->field_904) != 997) {
        return -0x7FFF0001;
    }
    self->field_90D = 0;
    self->field_90E = 0;
    self->field_90F = 0;
    self->field_90C = 0;
    self->field_908 = 1;
    return 0;
}

// ---- functions whose arguments come in registers
void enter_A397D0(Cpu& c) { enterPrivate(c, 0, [&] { return cNetworkClient_DeleteSession(incoming<BSP*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_cNetworkConsole_RegisterKey), "auto_network", "cNetworkConsole_RegisterKey", GAME_MEMBER(cNetworkConsole_RegisterKey)},
    {EXE_ROW(fn::network::BSP_cNetworkConsole_UnregisterKey), "auto_network", "cNetworkConsole_UnregisterKey", GAME_MEMBER(cNetworkConsole_UnregisterKey)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_Construct), "auto_network", "cNetworkClient_Construct", GAME_MEMBER(cNetworkClient_Construct)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_StartSession), "auto_network", "cNetworkClient_StartSession", GAME_MEMBER(cNetworkClient_StartSession)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_EndSession), "auto_network", "cNetworkClient_EndSession", GAME_MEMBER(cNetworkClient_EndSession)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_JoinRemotePlayer), "auto_network", "cNetworkClient_JoinRemotePlayer", GAME_MEMBER(cNetworkClient_JoinRemotePlayer)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_PollCreateResult), "auto_network", "cNetworkClient_PollCreateResult", GAME_MEMBER(cNetworkClient_PollCreateResult)},
    {s32(game::exe::fn::network::BSP_cNetworkClient_DeleteSession), "auto_network", "cNetworkClient_DeleteSession", enter_A397D0},
    {EXE_ROW(fn::network::BSP_cNetworkClient_SendConnect), "auto_network", "cNetworkClient_SendConnect", GAME_MEMBER(cNetworkClient_SendConnect)},
    {EXE_ROW(fn::network::BSP_cNetworkClient_EnumerateLanServers), "auto_network", "cNetworkClient_EnumerateLanServers", GAME_MEMBER(cNetworkClient_EnumerateLanServers)},
    {EXE_ROW(fn::network::cNetworkClient_ResolvePacketSource), "auto_network", "cNetworkClient_ResolvePacketSource", GAME_MEMBER(cNetworkClient_ResolvePacketSource)},
    {EXE_ROW(fn::network::BSP_NetworkClient_Connect), "auto_network", "NetworkClient_Connect", GAME_MEMBER(NetworkClient_Connect)},
};
extern "C" const x32::Fn k3a_00A39900 = GAME_MEMBER(cNetworkClient_EnumerateLanServers); extern "C" void k3_00A39900(x32::Cpu& c) { k3a_00A39900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39480 = GAME_MEMBER(cNetworkConsole_RegisterKey); extern "C" void k3_00A39480(x32::Cpu& c) { k3a_00A39480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A394C0 = GAME_MEMBER(cNetworkConsole_UnregisterKey); extern "C" void k3_00A394C0(x32::Cpu& c) { k3a_00A394C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39570 = GAME_MEMBER(cNetworkClient_Construct); extern "C" void k3_00A39570(x32::Cpu& c) { k3a_00A39570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39690 = GAME_MEMBER(cNetworkClient_StartSession); extern "C" void k3_00A39690(x32::Cpu& c) { k3a_00A39690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A396B0 = GAME_MEMBER(cNetworkClient_EndSession); extern "C" void k3_00A396B0(x32::Cpu& c) { k3a_00A396B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A396E0 = GAME_MEMBER(cNetworkClient_JoinRemotePlayer); extern "C" void k3_00A396E0(x32::Cpu& c) { k3a_00A396E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39750 = GAME_MEMBER(cNetworkClient_PollCreateResult); extern "C" void k3_00A39750(x32::Cpu& c) { k3a_00A39750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39870 = GAME_MEMBER(cNetworkClient_SendConnect); extern "C" void k3_00A39870(x32::Cpu& c) { k3a_00A39870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A39B80 = GAME_MEMBER(NetworkClient_Connect); extern "C" void k3_00A39B80(x32::Cpu& c) { k3a_00A39B80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A397D0 = &::game::xnetworka39480e::enter_A397D0; extern "C" void k3_00A397D0(x32::Cpu& c) { k3a_00A397D0(c); }   // K3 direct target (batch 6: adapter of this module)
