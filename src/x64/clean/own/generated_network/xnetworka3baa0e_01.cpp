// xnetworka3baa0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3baa0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3baa0e {
namespace {
// A3BAA0
void NetworkConsoleSend_ActivateFirstFreeChannel(NetworkConsoleSend* self, Object_4* object) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    auto* object2 = &self->field_19C;
    u32 value = 0u;
    bool leave = false;
    do {
        if (object2->field_0 != 0) {
            leave = true;
            break;
        }
        ++value;
        object2 = advance(object2, 1180);
    } while (value < 16u);
    if (!leave) {
        if (!child_148) return;
    }
    else {
        auto* object3 = as<Object_6>(advance(self, s32(value) * 1180));
        object3->field_19C = 0;
        object3->field_1A0 = object->field_0;
        object3->field_1A4 = object->field_4;
        object3->field_1A8 = object->field_8;
        object3->field_1AC = object->field_C;
        exe::XSocketHTONS(part<u16>(object->field_0, 2));
        if (!child_148) return;
    }
    --child_148->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_148});
}

// A3BB30
// to polish: 2 places without a name
s32 NetworkConsoleSend_FindChannelByIpv4(NetworkConsoleSend* self, Object_7* object) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    auto* object2 = as<Object_8>(advance(&self->field_19C, 8));
    s32 value = 0;
    bool leave = false;
    do {
        if (at<u8>(object2, -8) == 0 && object2->field_0 == object->field_4) {
            leave = true;
            break;
        }
        ++value;
        object2 = advance(object2, 1180);
    } while (u32(value) < 16u);
    if (leave) {
        if (child_148) {
            --child_148->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_148});
        }
        return value;
    }
    exe::function_A4D494(part<u16>(object->field_0, 2));
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return -1;
}

// A3BBB0
// to polish: 3 places without a name
void NetworkConsoleSend_RequestDisconnectByIpv4(NetworkConsoleSend* self, Object_9* object, float x2) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    auto* object2 = as<Object_8>(advance(&self->field_19C, 8));
    s32 value = 0;
    bool leave = false;
    do {
        if (at<u8>(object2, -8) == 0 && object2->field_0 == object->field_4) {
            leave = true;
            break;
        }
        ++value;
        object2 = advance(object2, 1180);
    } while (u32(value) < 16u);
    if (!leave) {
        if (!child_148) return;
    }
    else if (value < 0) {
        if (!child_148) return;
    }
    else {
        exe::NetworkConsoleChannel_RequestDisconnect(advance(self, value * 1180 + 412), x2);
        if (!child_148) return;
    }
    --child_148->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_148});
}

// A3BC60
// to polish: 3 places without a name
void NetworkConsoleSend_RemoveChannelByIpv4(NetworkConsoleSend* self, Object_10* object) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    auto* object2 = as<Object_8>(advance(&self->field_19C, 8));
    s32 value = 0;
    bool leave = false;
    do {
        if (at<u8>(object2, -8) == 0 && object2->field_0 == object->field_4) {
            leave = true;
            break;
        }
        ++value;
        object2 = advance(object2, 1180);
    } while (u32(value) < 16u);
    if (!leave) {
        if (!child_148) return;
    }
    else if (value < 0) {
        if (!child_148) return;
    }
    else {
        exe::NetworkConsoleChannel_ReturnQueuesAndReset(advance(self, value * 1180 + 412), &self->field_2046E8, &self->field_4003EC);
        if (!child_148) return;
    }
    --child_148->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_148});
}

// A3BD20
float NetworkConsoleSend_GetAverageLatencyByIpv4(NetworkConsoleSend* self, Object_7* object, s32 arg2) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    const s32 channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, object);
    if (channelByIpv4 < 0) {
        if (child_148) {
            --child_148->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_148});
        }
        return 1.0f;
    }
    const float averageLatency = exe::NetworkConsoleChannel_GetAverageLatency(advance(self, channelByIpv4 * 1180 + 412), arg2);
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return averageLatency;
}

// A3BDA0
float NetworkConsoleSend_EstimateLatencyByIpv4(NetworkConsoleSend* self, Object_7* object, s32 arg2) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    const s32 channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, object);
    if (channelByIpv4 < 0) {
        if (child_148) {
            --child_148->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_148});
        }
        return 1.0f;
    }
    const float estimateLatency = exe::NetworkConsoleChannel_EstimateLatency(advance(self, channelByIpv4 * 1180 + 412), arg2);
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return estimateLatency;
}

// A3BE60
// to polish: 4 places without a name
float NetworkConsoleSend_GetProfileValueByIpv4(NetworkConsoleSend* self, Object_7* object) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    const s32 channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, object);
    if (channelByIpv4 < 0) {
        if (child_148) {
            --child_148->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_148});
        }
        return 1.0f;
    }
    const float x = at<float>(self, at<s32>(&self->field_19C, channelByIpv4 * 1180 + 1172) * 20 + 24);
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return x;
}

// A3BEE0
s32 NetworkConsoleSend_GetPendingCountByIpv4(NetworkConsoleSend* self, Object_7* object) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    const s32 channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, object);
    if (channelByIpv4 < 0) {
        if (child_148) {
            --child_148->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_148});
        }
        return 1;
    }
    auto* networkConsoleChannel = as<NetworkConsoleChannel>(advance(self, channelByIpv4 * 1180 + 412));
    const s32 value = networkConsoleChannel->field_70 - networkConsoleChannel->field_60;
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return value;
}

// A3BF50
// to polish: 2 places without a name
float NetworkConsoleSend_SecondsSinceChannelTimeByIpv4(NetworkConsoleSend* self, Object_7* object) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    const s32 channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, object);
    u32 local[4]{};
    float x{};
    if (channelByIpv4 < 0) {
        x = 666.0f;
    }
    else {
        const float x2 = at<float>(&self->field_19C, channelByIpv4 * 1180 + 32);
        auto* result = callVirtual<Object_12*>(g_1090AB0.get(), 8, {local});
        if (x2 > 0.0f) {
            x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))) - x2;
        }
        else {
            x = 0.0f;
        }
    }
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return x;
}

// A3C080
s32 NetworkConsoleSend_RecvFromLocked(NetworkConsoleSend* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    s32 local{};
    local = 16;
    const s32 xSocketRecvFrom = exe::XSocketRecvFrom(arg1, arg2, arg3, 0, arg4, &local);
    if (xSocketRecvFrom < 0) exe::XSocketWSAGetLastError();
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return xSocketRecvFrom;
}

// A3C140
s32 NetworkConsoleSend_SendToLocked(NetworkConsoleSend* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    const s32 xSocketSendTo = exe::XSocketSendTo(arg1, arg2, arg3, 0, arg4, 16);
    if (xSocketSendTo != 0) exe::XSocketWSAGetLastError();
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
    return xSocketSendTo;
}

// A3C1A0
// to polish: block left with break
bool NetworkConsoleSend_EnqueuePacket(NetworkConsoleSend* self, s32 arg1, Object_7* object, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    if (self->field_15C == 0u) {
        if (!child_148) return false;
    }
    else {
        auto* object2 = &self->field_160;
        u32 value = 0u;
        bool leave = false;
        do {
            if (object2->field_0 == arg1) {
                leave = true;
                break;
            }
            ++value;
            object2 = advance(object2, 4);
        } while (value < self->field_15C);
        if (leave) {
            auto* child_2046E8 = self->field_2046E8.get();
            if (!child_2046E8) {
                if (child_148) {
                    --child_148->field_18;
                    call(imported(kImport_LeaveCriticalSection), 0, {child_148});
                }
                return false;
            }
            do {
                self->field_2046E8.address = child_2046E8->field_0.address;
                child_2046E8->field_4 = arg1;
                child_2046E8->field_8 = object->field_0;
                child_2046E8->field_C = object->field_4;
                child_2046E8->field_10 = object->field_8;
                const s32 value2 = u8(arg6);
                child_2046E8->field_14 = object->field_C;
                child_2046E8->field_18 = arg3;
                child_2046E8->field_1C = u8(value2);
                if (u8(value2) == 0) {
                    const s32 channelByIpv4 = exe::NetworkConsoleSend_FindChannelByIpv4(self, object);
                    if (channelByIpv4 >= 0) {
                        auto* object3 = &child_2046E8->field_28;
                        if (arg5 != 0) std::memcpy(&object3->field_8, pointer<void>(arg4), u32(arg5));
                        child_2046E8->field_20 = arg5 + 8;
                        object3->field_1 = u8(u16(arg5 + 6) >> 8);
                        object3->field_0 = u8(u8(arg5) + 6);
                        if (exe::NetworkConsoleChannel_QueuePacket(advance(self, channelByIpv4 * 1180 + 412), object3, arg3, child_2046E8)) break;
                    }
                }
                else if (self->field_4B5C == 0) {
                    child_2046E8->field_28.field_2 = u8(arg3 & 0xFu);
                    child_2046E8->field_28.field_1 = 0;
                    child_2046E8->field_28.field_0 = 3;
                    std::memcpy(advance(&child_2046E8->field_28, 3), pointer<void>(arg4), u32(arg5));
                    child_2046E8->field_20 = arg5 + 3;
                    const s32 value3 = (s32(addressOf(child_2046E8) - addressOf(self)) - 23304) / 2092;
                    self->items_4B68[self->field_4B60] = u16(value3);
                    ++self->field_4B60;
                    break;
                }
                child_2046E8->field_0.address = self->field_2046E8.address;
                self->field_2046E8.address = addressOf(child_2046E8);
            } while (false);
            if (child_148) {
                --child_148->field_18;
                call(imported(kImport_LeaveCriticalSection), 0, {child_148});
            }
            return true;
        }
        if (!child_148) return false;
    }
    --child_148->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_ActivateFirstFreeChannel), "auto_network", "NetworkConsoleSend_ActivateFirstFreeChannel", GAME_MEMBER(NetworkConsoleSend_ActivateFirstFreeChannel)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_FindChannelByIpv4), "auto_network", "NetworkConsoleSend_FindChannelByIpv4", GAME_MEMBER(NetworkConsoleSend_FindChannelByIpv4)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_RequestDisconnectByIpv4), "auto_network", "NetworkConsoleSend_RequestDisconnectByIpv4", GAME_MEMBER(NetworkConsoleSend_RequestDisconnectByIpv4)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_RemoveChannelByIpv4), "auto_network", "NetworkConsoleSend_RemoveChannelByIpv4", GAME_MEMBER(NetworkConsoleSend_RemoveChannelByIpv4)},
    {EXE_ROW(fn::network::NetworkConsoleSend_GetAverageLatencyByIpv4), "auto_network", "NetworkConsoleSend_GetAverageLatencyByIpv4", GAME_MEMBER(NetworkConsoleSend_GetAverageLatencyByIpv4)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_EstimateLatencyByIpv4), "auto_network", "NetworkConsoleSend_EstimateLatencyByIpv4", GAME_MEMBER(NetworkConsoleSend_EstimateLatencyByIpv4)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_GetProfileValueByIpv4), "auto_network", "NetworkConsoleSend_GetProfileValueByIpv4", GAME_MEMBER(NetworkConsoleSend_GetProfileValueByIpv4)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_GetPendingCountByIpv4), "auto_network", "NetworkConsoleSend_GetPendingCountByIpv4", GAME_MEMBER(NetworkConsoleSend_GetPendingCountByIpv4)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_SecondsSinceChannelTimeBy), "auto_network", "NetworkConsoleSend_SecondsSinceChannelTimeByIpv4", GAME_MEMBER(NetworkConsoleSend_SecondsSinceChannelTimeByIpv4)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_RecvFromLocked), "auto_network", "NetworkConsoleSend_RecvFromLocked", GAME_MEMBER(NetworkConsoleSend_RecvFromLocked)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_SendToLocked), "auto_network", "NetworkConsoleSend_SendToLocked", GAME_MEMBER(NetworkConsoleSend_SendToLocked)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_EnqueuePacket), "auto_network", "NetworkConsoleSend_EnqueuePacket", GAME_MEMBER(NetworkConsoleSend_EnqueuePacket)},
};
extern "C" const x32::Fn k3a_00A3BAA0 = GAME_MEMBER(NetworkConsoleSend_ActivateFirstFreeChannel); extern "C" void k3_00A3BAA0(x32::Cpu& c) { k3a_00A3BAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3BF50 = GAME_MEMBER(NetworkConsoleSend_SecondsSinceChannelTimeByIpv4); extern "C" void k3_00A3BF50(x32::Cpu& c) { k3a_00A3BF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3C1A0 = GAME_MEMBER(NetworkConsoleSend_EnqueuePacket); extern "C" void k3_00A3C1A0(x32::Cpu& c) { k3a_00A3C1A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3BB30 = GAME_MEMBER(NetworkConsoleSend_FindChannelByIpv4); extern "C" void k3_00A3BB30(x32::Cpu& c) { k3a_00A3BB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3BBB0 = GAME_MEMBER(NetworkConsoleSend_RequestDisconnectByIpv4); extern "C" void k3_00A3BBB0(x32::Cpu& c) { k3a_00A3BBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3BC60 = GAME_MEMBER(NetworkConsoleSend_RemoveChannelByIpv4); extern "C" void k3_00A3BC60(x32::Cpu& c) { k3a_00A3BC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3BDA0 = GAME_MEMBER(NetworkConsoleSend_EstimateLatencyByIpv4); extern "C" void k3_00A3BDA0(x32::Cpu& c) { k3a_00A3BDA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3BE60 = GAME_MEMBER(NetworkConsoleSend_GetProfileValueByIpv4); extern "C" void k3_00A3BE60(x32::Cpu& c) { k3a_00A3BE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3BEE0 = GAME_MEMBER(NetworkConsoleSend_GetPendingCountByIpv4); extern "C" void k3_00A3BEE0(x32::Cpu& c) { k3a_00A3BEE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3C080 = GAME_MEMBER(NetworkConsoleSend_RecvFromLocked); extern "C" void k3_00A3C080(x32::Cpu& c) { k3a_00A3C080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3C140 = GAME_MEMBER(NetworkConsoleSend_SendToLocked); extern "C" void k3_00A3C140(x32::Cpu& c) { k3a_00A3C140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
