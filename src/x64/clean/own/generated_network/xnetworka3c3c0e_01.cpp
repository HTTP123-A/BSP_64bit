// xnetworka3c3c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3c3c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3c3c0e {
namespace {
// A3C5E0
// to polish: 22 places without a name, block left with break, long
s32 NetworkConsoleSend_SendWorker(NetworkConsoleSend* self) {
    Object_12 local{};
    local.networkConsoleSend_C.address = addressOf(self);
    u32 local2[4]{};
    struct { Object_14 part; u8 rest[12]; } local3_{};
    Object_14& local3 = local3_.part;
    s32 value_1C{};
    Object_15* object{};
    void* p{};
    void* p2{};
    float x{};
    s32 value_18{};
    Object_9* child_18{};
    s32 value{};
    Object_15* selectSendPacket{};
    Object_16* object3{};
    s32 value_182{};
    s32 value_0{};
    s32 value2{};
    s32 value_02{};
    s32 value3{};
    Object_9* child_0{};
    NetworkConsoleChannel* networkConsoleChannel{};
    s32 channelByIpv4{};
    s32 value_48C{};
    s32 value4{};
    float x2{};
    float x_490{};
    u32 value_4B60{};
    NetworkConsoleChannel* networkConsoleChannel2{};
    float x3{};
    s32 value5{};
    float x4{};
    Object_19* result{};
    Object_9* object4{};
    for (;;) {
        child_0 = self->field_14C.field_0.get();
        if (child_0) {
            call(imported(kImport_EnterCriticalSection), 0, {child_0});
            ++child_0->field_18;
        }
        if (g_F8ABE0 != 0) break;
        g_F8ABE1 = 1;
        if (child_0) {
            --child_0->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_0});
        }
        callVirtual(g_1090AB0.get(), 8, {local2});
        call(imported(kImport_Sleep), 0, {25});
        auto* child_02 = self->field_148.field_0.get();
        local.field_38 = kTable_WarningManager;
        local.field_3C.address = addressOf(child_02);
        if (child_02) {
            call(imported(kImport_EnterCriticalSection), 0, {child_02});
            ++child_02->field_18;
        }
        auto* object2 = as<Object_18>(advance(&self->field_19C, 28));
        local.field_18 = 16;
        do {
            networkConsoleChannel2 = as<NetworkConsoleChannel>(advance(object2, -28));
            if (at<u8>(object2, -28) == 0) {
                result = callVirtual<Object_19*>(g_1090AB0.get(), 8, {&local3});
                value = at<u8>(object2, -4);
                local.field_1C = bitsOf(float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))));
                if (u8(value) != 0 && floatOf(local.field_1C) >= object2->field_0) {
                    exe::NetworkConsoleSend_RemoveChannelByIpv4(self, advance(object2, -24));
                }
                else if (object2->field_54 - object2->field_44 > 168 && u8(value) == 0) {
                    exe::NetworkConsoleChannel_RequestDisconnect(networkConsoleChannel2, 1.0f);
                }
            }
            object2 = advance(object2, 1180);
            value_18 = local.field_18;
            local.field_18 = value_18 - 1;
        } while (value_18 != 1);
        local.field_38 = kTable_WarningManager;
        if (child_02) {
            --child_02->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_02});
        }
        auto* child_03 = self->field_148.field_0.get();
        local.field_34.address = addressOf(child_03);
        local.field_40 = kTable_WarningManager;
        local.field_44.address = addressOf(child_03);
        if (child_03) {
            call(imported(kImport_EnterCriticalSection), 0, {child_03});
            ++child_03->field_18;
        }
        if (self->field_4B60 != 0u) {
            local.field_18 = 0;
            auto* object5 = as<Object_5>(self->items_4B68);
            do {
                value5 = object5->field_0 * 2092;
                object4 = pointer<Object_9>(at<s32>(self, value5 + 23336));
                object = as<Object_15>(advance(self, value5 + 23304));
                p = as<void>(&object->field_8.field_20);
                if (at<s32>(self, value5 + 23316) != 0) exe::XSocketSendTo(object->field_4, p, object4, 0, &object->field_8, 16);
                value_182 = local.field_18;
                object->field_0.address = self->field_2046E8.address;
                value3 = value_182 + 1;
                self->field_2046E8.address = addressOf(object);
                object5 = advance(object5, 2);
                value_4B60 = self->field_4B60;
                local.field_18 = value3;
            } while (u32(value3) < value_4B60);
            self->field_4B60 = 0u;
        }
        local.field_1 = 0;
        auto* result2 = callVirtual<Object_20*>(g_1090AB0.get(), 8, {&local3.field_10});
        const float x5 = float(double(std::int64_t(result2->field_0)));
        const float x6 = float(double(std::int64_t(result2->field_8)));
        local.field_18 = 1;
        local.field_14 = 0;
        local.field_10 = x5 / x6;
        s32 value6 = 0;
        do {
            value2 = addressOf(advance(self, value6 * 1180));
            value_02 = pointer<Object_17>(value2)->field_19C.field_0;
            networkConsoleChannel = pointer<NetworkConsoleChannel>(value2 + 412);
            local.field_1C = value2;
            local.networkConsoleChannel_2C.address = addressOf(networkConsoleChannel);
            if (value_02 == 0) {
                value_48C = networkConsoleChannel->field_48C;
                if (value_48C == 0) {
                    part<float>(local.items_3, 1) = 0.1f;
                }
                else if (u32(value_48C) >= 5u) {
                    x_490 = networkConsoleChannel->field_490;
                    local.field_24 = value_48C;
                    x4 = float(local.field_24);
                    if (value_48C < 0) x4 += 4.2949673e+09f;
                    part<float>(local.items_3, 1) = x_490 / x4;
                }
                else {
                    part<float>(local.items_3, 1) = at<float>(g_F8ABDC, networkConsoleChannel->field_494 * 20 + 16);
                }
                x2 = !(part<float>(local.items_3, 1) > 0.45f) ? part<float>(local.items_3, 1) : 0.45f;
                x3 = float(local.field_18);
                local.field_8 = x2;
                if (local.field_18 < 0) x3 += 4.2949673e+09f;
                local.field_20 = x3 * 0.06f + 0.05f;
                local.field_8 = local.field_20 + local.field_8;
                selectSendPacket = exe::NetworkConsoleChannel_SelectSendPacket(networkConsoleChannel, as<Object_13>(local.items_3), &local.field_2, local.field_10, local.field_8);
                if (!selectSendPacket) {
                    value_0 = networkConsoleChannel->field_0;
                    local.field_30 = at<float>(&pointer<Object_17>(value2)->field_19C, 36);
                    if (value_0 == 0 && at<u8>(&pointer<Object_17>(value2)->field_19C, 24) == 0) {
                        value4 = at<s32>(&pointer<Object_17>(value2)->field_19C, 20);
                        if (value4 != 0 && local.field_10 > local.field_30 + 0.5f && !exe::NetworkConsoleSend_EnqueuePacket(self, value4, value2 + 416, 8, 0, 0, 0)) {
                            at<s32>(&pointer<Object_17>(value2)->field_19C, 20) = 0;
                        }
                    }
                }
                else {
                    do {
                        p2 = as<void>(&selectSendPacket->field_8.field_20);
                        exe::NetworkConsoleChannel_WriteAckHeader(networkConsoleChannel, p2);
                        child_18 = selectSendPacket->field_8.field_18.get();
                        if (local.field_2 == 0) {
                            object3 = &selectSendPacket->field_8;
                            local.field_24 = exe::XSocketSendTo(selectSendPacket->field_4, p2, child_18, 0, object3, 16);
                            local.field_20 = floatOf(g_F871B4);
                            channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(local.networkConsoleSend_C, object3);
                            exe::NetworkPacketStatistics_RecordSent(local.field_20, channelByIpv4, p2, child_18);
                            if (local.field_24 == -1) {
                                exe::XSocketWSAGetLastError();
                                exe::XSocketHTONS(part<u16>(selectSendPacket->field_8.field_0, 2));
                                value_1C = local.field_1C;
                                if (at<u8>(&pointer<Object_17>(value_1C)->field_19C, 24) == 0) {
                                    x = at<float>(&pointer<Object_17>(value_1C)->field_19C, 36);
                                    local.field_28 = x;
                                    if (x > 0.0f) {
                                        local.field_24 = bitsOf(local.field_28);
                                        if (local.field_10 - floatOf(local.field_24) > 6.0f) {
                                            exe::NetworkConsoleChannel_RequestDisconnect(local.networkConsoleChannel_2C, 0);
                                        }
                                    }
                                }
                                self = local.networkConsoleSend_C.get();
                                break;
                            }
                            self = local.networkConsoleSend_C.get();
                            at<float>(pointer<u8>(local.field_1C), 448) = local.field_10;
                        }
                        local.field_1 = 1;
                    } while (false);
                    if (s32(local.items_3[0]) != 0 || local.field_2 != 0) {
                        selectSendPacket->field_0.address = self->field_2046E8.address;
                        self->field_2046E8.address = addressOf(selectSendPacket);
                    }
                }
            }
            if (local.field_14 == 15 && local.field_1 != 0) {
                ++local.field_18;
                local.field_14 = -1;
                local.field_1 = 0;
            }
            value6 = local.field_14 + 1;
            local.field_14 = value6;
        } while (value6 < 16);
        auto* child_34 = local.field_34.get();
        local.field_40 = kTable_WarningManager;
        if (child_34) {
            --child_34->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_34});
        }
    }
    g_F8ABE1 = 0;
    if (child_0) {
        --child_0->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_0});
    }
    return 0;
}

// A3CAF0
// to polish: block left with break
s32 NetworkConsoleSend_ReceiveWorker(NetworkConsoleSend* self) {
    s32 local{};
    s32 local2{};
    struct { Object_16 part; u8 rest[12]; } local3_{};
    Object_16& local3 = local3_.part;
    struct { Object_21 part; u8 rest[2044]; } local4_{};
    Object_21& local4 = local4_.part;
    Object_10* child_4003EC{};
    s32 xSocketRecvFrom{};
    Object_15* child_0{};
    Object_10* child_4003EC2{};
    s32 value{};
    NetworkConsoleChannel* networkConsoleChannel{};
    Object_9* child_02{};
    s32 local22{};
    Object_15* classifyReceived{};
    s32 value2{};
    u32 value3{};
    s32 value5{};
    s32 channelByIpv4{};
    for (;;) {
        child_02 = self->field_14C.field_0.get();
        if (child_02) {
            call(imported(kImport_EnterCriticalSection), 0, {child_02});
            ++child_02->field_18;
        }
        if (g_F8ABE0 != 0) break;
        g_F8ABE2 = 1;
        if (child_02) {
            --child_02->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_02});
        }
        callVirtual(g_1090AB0.get(), 8, {&local3.field_24});
        call(imported(kImport_Sleep), 0, {25});
        auto* child_03 = self->field_148.field_0.get();
        local3.field_18.address = addressOf(child_03);
        local3.field_1C = kTable_WarningManager;
        local3.field_20.address = addressOf(child_03);
        if (child_03) {
            call(imported(kImport_EnterCriticalSection), 0, {child_03});
            ++child_03->field_18;
        }
        value3 &= 0xFFFFFFu;
        if (self->field_15C != 0u) {
            s32 value4 = 0;
            do {
                value5 = at<s32>(&self->field_160, value4 * 4);
                local3.field_14 = 16;
                xSocketRecvFrom = exe::XSocketRecvFrom(value5, &local4, 2048, 0, &local3, &local3.field_14);
                if (xSocketRecvFrom > 0) {
                    value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
                    if (local4.field_0 == 3 && local4.field_1 == 0) {
                        if (self->field_4B5C == 0) {
                            child_4003EC2 = self->field_4003EC.get();
                            if (child_4003EC2) {
                                self->field_4003EC.address = child_4003EC2->field_0.address;
                                child_4003EC2->field_0.address = 0;
                                child_4003EC2->field_4 = at<s32>(&self->field_160, value4 * 4);
                                child_4003EC2->field_8 = local3.field_0;
                                child_4003EC2->field_C = local3.field_4;
                                child_4003EC2->field_10 = local3.field_8;
                                child_4003EC2->field_14 = local3.field_C;
                                child_4003EC2->field_18 = xSocketRecvFrom;
                                std::memcpy(as<Object_11>(child_4003EC2->items_20), &local4, u32(xSocketRecvFrom));
                                value = (s32(addressOf(child_4003EC2) - addressOf(self)) - 0x2046ec) / 2080;
                                at<u16>(self, s32(self->field_4B64) * 2 + 21304) = u16(value);
                                ++self->field_4B64;
                            }
                        }
                    }
                    else {
                        do {
                            channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, &local3);
                            if (channelByIpv4 == -1) {
                                if (self->field_150 == 0 || local4.field_2 & 0xFu) break;
                                exe::NetworkConsoleSend_ActivateFirstFreeChannel(self, &local3);
                                channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, &local3);
                                if (channelByIpv4 == -1) break;
                            }
                            networkConsoleChannel = as<NetworkConsoleChannel>(advance(self, channelByIpv4 * 1180 + 412));
                            local = -1;
                            local2 = 0;
                            local3.networkConsoleChannel_10.address = addressOf(networkConsoleChannel);
                            classifyReceived = exe::NetworkConsoleChannel_ClassifyReceived(networkConsoleChannel, &local4, &local, &local2);
                            if (classifyReceived) {
                                if (!classifyReceived->field_0) {
                                    child_0 = classifyReceived;
                                }
                                else {
                                    child_0 = classifyReceived;
                                    do {
                                        child_0 = child_0->field_0.get();
                                    } while (child_0->field_0);
                                }
                                child_0->field_0.address = self->field_2046E8.address;
                                self->field_2046E8.address = addressOf(classifyReceived);
                            }
                            if (local >= 0) {
                                child_4003EC = self->field_4003EC.get();
                                if (child_4003EC) {
                                    self->field_4003EC.address = child_4003EC->field_0.address;
                                    child_4003EC->field_0.address = 0;
                                    child_4003EC->field_4 = at<s32>(&self->field_160, value4 * 4);
                                    child_4003EC->field_8 = local3.field_0;
                                    child_4003EC->field_C = local3.field_4;
                                    local22 = local2;
                                    child_4003EC->field_10 = local3.field_8;
                                    child_4003EC->field_14 = local3.field_C;
                                    child_4003EC->field_18 = xSocketRecvFrom;
                                    child_4003EC->field_1C = local22;
                                    std::memcpy(as<Object_11>(child_4003EC->items_20), &local4, u32(xSocketRecvFrom));
                                    exe::NetworkConsoleChannel_AppendReceived(local3.networkConsoleChannel_10, child_4003EC, local);
                                }
                            }
                        } while (false);
                        value2 = local4.field_2 & 0xFu;
                        if (u8(value2) == 5 || u8(value2) == 6) {
                            exe::NetworkPacketStatistics_RecordReceived(g_F871B4, channelByIpv4, &local4, xSocketRecvFrom);
                        }
                    }
                }
                if (value4 == s32(self->field_15C - 1) && value3 >> 24 != 0u) {
                    value3 &= 0xFFFFFFu;
                    value4 = -1;
                }
                ++value4;
            } while (u32(value4) < self->field_15C);
            child_03 = local3.field_18.get();
        }
        local3.field_1C = kTable_WarningManager;
        if (child_03) {
            --child_03->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_03});
        }
    }
    g_F8ABE2 = 0;
    if (child_02) {
        --child_02->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_02});
    }
    return 0;
}

// A3CE60
NetworkConsoleChannel* NetworkConsoleChannel_Construct(NetworkConsoleChannel* self) {
    exe::function_BF7CD1(&self->field_8C, 16, 64, kFunction_NetworkConsoleSlot_Construct, kFunction_NetworkConsoleSlot_Destroy);
    exe::NetworkConsoleChannel_Reset(self);
    return self;
}

// A3CEC0
s32 NetworkConsoleSend_SendThreadEntry(NetworkConsoleSend* networkConsoleSend) {
    exe::Thread_SetDebugName(-1, kText_cNetworkConsoleSend_sSendThread);
    return exe::NetworkConsoleSend_SendWorker(networkConsoleSend);
}

// A3CEE0
s32 NetworkConsoleSend_ReceiveThreadEntry(NetworkConsoleSend* networkConsoleSend) {
    exe::Thread_SetDebugName(-1, kText_cNetworkConsoleSend_sRecvThread);
    return exe::NetworkConsoleSend_ReceiveWorker(networkConsoleSend);
}

// A3D1A0
void NetworkConsoleSend_Destroy(NetworkConsoleSend* self) {
    self->field_0 = kTable_NetworkConsoleSend;
    exe::CriticalSection_DestroyOwned(&self->field_148);
    exe::CriticalSection_DestroyOwned(&self->field_14C);
    exe::destroyArray(&self->field_2046EC, 2080, 1000, kFunction_NetworkConsoleQueue820_Destroy);
    exe::destroyArray(&self->field_5B08, 2092, 1000, kFunction_NetworkConsoleQueue82c_Destroy);
    exe::destroyArray(&self->field_19C, 1180, 16, kFunction_NetworkConsoleChannel_DestroySlots);
    exe::NetworkConsoleSendBase_Destroy(self);
}

// A3D280
void cNetworkServer_CloseSystemLink(BSP* self) {
    auto* object_23 = g_F8A2FC.get();
    if (object_23 && callVirtual<bool>(object_23, 103)) exe::cNetworkConsole_UnregisterKey(self);
    exe::cNetworkConsole_CloseSockets(self);
    self->field_818 = 0;
}

// A3D480
bool cNetworkServer_Open(BSP* self, u32, u32) {
    if (callVirtual<bool>(g_F8A2FC.get(), 103) && g_E188A8->field_218C != 0) {
        self->field_861 = 1;
    }
    else {
        self->field_861 = 0;
    }
    g_F8A2FC->field_75 = 0;
    if (callVirtual<s32>(self, 4 /* ActivateModelAndBulletClasses */) == 0) return false;
    exe::cNetworkConsole_OpenSockets(self);
    exe::NetworkConsoleSend_SetOption150(g_F8ABDC, 1);
    if (callVirtual<bool>(g_F8A2FC.get(), 103)) {
        self->field_860 = 1;
        exe::cNetworkConsole_RegisterKey(self);
    }
    exe::NetworkConsoleSend_RegisterSocket(g_F8ABDC, self->field_858, 0);
    self->field_818 = 1;
    self->field_804 = 1;
    return true;
}

// A3D540
void cNetworkServer_AnswerLanProbes(BSP* self) {
    if (self->field_861 == 0) {
        const s32 value_85C = self->field_85C;
        if (value_85C != -1) {
            struct { Object_25 part; u8 rest[244]; } local_{};
            Object_25& local = local_.part;
            const s32 recvFromLocked = exe::NetworkConsoleSend_RecvFromLocked(g_F8ABDC, value_85C, &local.field_180, 255, &local.field_24);
            if (recvFromLocked == -1) {
                exe::XSocketWSAGetLastError();
            }
            else if (recvFromLocked == 9) {
                const s32 value_180 = local.field_180;
                local.field_4 = value_180;
                local.field_8 = local.field_184;
                local.field_C = local.field_188;
                if (u8(value_180) == 170) {
                    local.field_34 = 153;
                    call(imported(kImport_lstrcpynW), 0, {&local.field_36, s32(game::exe::var::rdata::rdata_D23F4C), 32});
                    const s32 value_840 = self->field_840;
                    local.field_76 = at<s32>(&local, 5);
                    const s32 value_844 = self->field_844;
                    local.field_7A = at<s32>(&local, 9);
                    const s32 value_848 = self->field_848;
                    local.field_82 = value_844;
                    const s32 value_850 = self->field_850;
                    local.field_7E = value_840;
                    const s32 value_84C = self->field_84C;
                    local.field_86 = value_848;
                    const s32 value_854 = self->field_854;
                    local.field_8E = value_850;
                    local.field_8A = value_84C;
                    local.field_92 = value_854;
                    std::memcpy(&local.field_96, &self->field_81C, 36u);
                    callVirtual(self, 10 /* Create */, {&local, &local.field_10});
                    const s32 value_10 = local.field_10;
                    std::memcpy(&local.field_BA, pointer<void>(local.field_0), u32(value_10));
                    local.field_17C = value_10;
                    local.field_14.field_0 = 2;
                    local.field_18 = -1;
                    const s32 result = exe::function_A4D494(1003);
                    const s32 value_85C2 = self->field_85C;
                    local.field_14.field_2 = u16(result);
                    exe::NetworkConsoleSend_SendToLocked(g_F8ABDC, value_85C2, &local.field_34, 332, &local.field_14);
                    call(imported(kImport_GetLastError), 0);
                    exe::free(local.field_0);
                }
            }
        }
    }
}

// A3D6F0
void cNetworkServer_Update(BSP* self, u32) {
    const s32 value_9C = g_E188A8->field_2078->field_9C;
    if ((value_9C == 2 || value_9C == 3) && callVirtual<bool>(g_F8A2FC.get(), 103)) exe::cNetworkServer_AnswerLanProbes(self);
    callVirtual(self, 5 /* RunRecoilLoopAndLoadModelResource */);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_SendWorker), "auto_network", "NetworkConsoleSend_SendWorker", GAME_MEMBER(NetworkConsoleSend_SendWorker)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_ReceiveWorker), "auto_network", "NetworkConsoleSend_ReceiveWorker", GAME_MEMBER(NetworkConsoleSend_ReceiveWorker)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_Construct), "auto_network", "NetworkConsoleChannel_Construct", GAME_MEMBER(NetworkConsoleChannel_Construct)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_SendThreadEntry), "auto_network", "NetworkConsoleSend_SendThreadEntry", GAME_STDCALL(NetworkConsoleSend_SendThreadEntry)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_ReceiveThreadEntry), "auto_network", "NetworkConsoleSend_ReceiveThreadEntry", GAME_STDCALL(NetworkConsoleSend_ReceiveThreadEntry)},
    {EXE_ROW(fn::network::NetworkConsoleSend_Destroy), "auto_network", "NetworkConsoleSend_Destroy", GAME_MEMBER(NetworkConsoleSend_Destroy)},
    {EXE_ROW(fn::network::cNetworkServer_CloseSystemLink), "auto_network", "cNetworkServer_CloseSystemLink", GAME_MEMBER(cNetworkServer_CloseSystemLink)},
    {EXE_ROW(fn::network::BSP_cNetworkServer_Open), "auto_network", "cNetworkServer_Open", GAME_MEMBER(cNetworkServer_Open)},
    {EXE_ROW(fn::network::BSP_cNetworkServer_AnswerLanProbes), "auto_network", "cNetworkServer_AnswerLanProbes", GAME_MEMBER(cNetworkServer_AnswerLanProbes)},
    {EXE_ROW(fn::network::BSP_cNetworkServer_Update), "auto_network", "cNetworkServer_Update", GAME_MEMBER(cNetworkServer_Update)},
};
extern "C" const x32::Fn k3a_00A3C5E0 = GAME_MEMBER(NetworkConsoleSend_SendWorker); extern "C" void k3_00A3C5E0(x32::Cpu& c) { k3a_00A3C5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3CAF0 = GAME_MEMBER(NetworkConsoleSend_ReceiveWorker); extern "C" void k3_00A3CAF0(x32::Cpu& c) { k3a_00A3CAF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3D480 = GAME_MEMBER(cNetworkServer_Open); extern "C" void k3_00A3D480(x32::Cpu& c) { k3a_00A3D480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3D540 = GAME_MEMBER(cNetworkServer_AnswerLanProbes); extern "C" void k3_00A3D540(x32::Cpu& c) { k3a_00A3D540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3D6F0 = GAME_MEMBER(cNetworkServer_Update); extern "C" void k3_00A3D6F0(x32::Cpu& c) { k3a_00A3D6F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
