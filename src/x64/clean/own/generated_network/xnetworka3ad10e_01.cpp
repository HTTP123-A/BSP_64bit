// xnetworka3ad10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3ad10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3ad10e {
namespace {
// A3AD10
void NetworkConsoleChannel_Reset(NetworkConsoleChannel* self) {
    self->field_0 = 1;
    self->field_18 = 0;
    u32 local[4]{};
    auto* result = callVirtual<Object_4*>(g_1090AB0.get(), 8, {local});
    const float x = float(double(std::int64_t(result->field_0)));
    const float x2 = float(double(std::int64_t(result->field_8)));
    self->items_28[1] = 1;
    self->items_28[0] = 1;
    self->items_2C[3] = 0u;
    self->items_2C[2] = 0u;
    self->items_2C[1] = 0u;
    self->items_2C[0] = 0u;
    self->items_2C[5] = 0u;
    self->items_2C[4] = 0u;
    self->items_2C[13] = 0u;
    self->items_2C[12] = 0u;
    self->items_2C[15] = 0u;
    self->items_2C[14] = 0u;
    self->items_6C[1] = 0u;
    self->items_6C[0] = 0u;
    auto* object = &self->field_90;
    self->field_20 = x / x2;
    self->items_6C[2] = 0u;
    self->items_6C[5] = 0u;
    self->items_2C[6] = 0u;
    self->items_2C[9] = 0u;
    self->items_6C[3] = 0u;
    self->items_6C[6] = 0u;
    self->items_2C[7] = 0u;
    self->items_2C[10] = 0u;
    self->items_6C[4] = 0u;
    self->items_6C[7] = 0u;
    self->items_2C[8] = 0u;
    self->items_2C[11] = 0u;
    self->field_490 = 0.0f;
    self->field_48C = 0;
    self->field_494 = 0;
    self->field_498 = 0.0f;
    s32 value = 32;
    for (;;) {
        at<u8>(object, -4) = 0;
        object->field_0 = 0;
        object->field_1FC = 0;
        object->field_200 = 0;
        object = advance(object, 16);
        const s32 value2 = value - 1;
        if (value == 1) {
            self->field_14 = 0;
            self->field_24 = -1.0f;
            return;
        }
        value = value2;
    }
}

// A3ADF0
void NetworkConsoleChannel_RequestDisconnect(NetworkConsoleChannel* self, float x1) {
    u32 local[4]{};
    if (self->field_18 == 0) {
        self->field_18 = 1;
        auto* result = callVirtual<Object_5*>(g_1090AB0.get(), 8, {local});
        self->field_1C = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))) + x1;
        return;
    }
    auto* result2 = callVirtual<Object_6*>(g_1090AB0.get(), 8, {local});
    const float x = float(double(std::int64_t(result2->field_0)) / double(std::int64_t(result2->field_8))) + x1;
    const float x_1C = self->field_1C;
    if (!(x > x_1C)) {
        self->field_1C = x;
        return;
    }
    self->field_1C = x_1C;
}

// A3AEA0
bool NetworkConsoleTimer_IsDue(NetworkConsoleTimer* self) {
    u32 local[4]{};
    auto* result = callVirtual<Object_8*>(g_1090AB0.get(), 8, {local});
    if (self->field_18 != 0 && float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))) >= self->field_1C) {
        return true;
    }
    return false;
}

// A3AEF0
// to polish: 2 places without a name
float NetworkConsoleChannel_EstimateLatency(NetworkConsoleChannel* self, float* to) {
    *to = floatOf(self->field_494);
    const u32 value_6C = self->items_6C[1];
    if (value_6C != 0u) {
        u32 value = value_6C - self->items_2C[13];
        s32 value2 = value_6C & 0x1Fu;
        if (value < 4u) value = 4u;
        if (value_6C < value) value = value_6C;
        u32 local[4]{};
        if (value != 0u) {
            auto* result = callVirtual<Object_9*>(g_1090AB0.get(), 8, {local});
            const float x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
            float x2 = 0.0f;
            float x3 = 0.0f;
            float x4 = 0.0f;
            float x5 = 0.0f;
            float x6 = 0.0f;
            float x7 = 0.0f;
            float x8 = 0.0f;
            u32 value3 = value;
            do {
                const s32 value4 = value2 * 16;
                auto* object = as<Object_10>(advance(self, value4 + 652));
                float x_C{};
                if (at<u8>(&self->field_90, value4 + 508) == 0) {
                    x_C = x - object->field_8;
                }
                else {
                    x_C = object->field_C;
                }
                if (x_C > x2) {
                    x2 = x_C;
                    x3 = x8;
                    x4 = x7;
                    x5 = x6;
                    x6 = x7;
                    x7 = x8;
                    x8 = x_C;
                }
                else if (x_C > x3) {
                    x3 = x_C;
                    x4 = x7;
                    x5 = x6;
                    x6 = x7;
                    x7 = x_C;
                }
                else if (x_C > x4) {
                    x4 = x_C;
                    x5 = x6;
                    x6 = x_C;
                }
                else if (x_C > x5) x5 = x_C;
                if (value2 == 0) value2 = 32;
                --value3;
                --value2;
            } while (value3 != 0u);
            if (value == 1u) return x2;
            const float x9 = x2 + x3;
            if (value == 2u) return x9 * 0.5f;
            const float x10 = x9 + x4;
            if (value == 3u) return x10 / 3.0f;
            const float x11 = (x10 + x5) * 0.25f;
            return x11;
        }
    }
    return 0.1f;
}

// A3B0F0
float NetworkConsoleChannel_GetAverageLatency(NetworkConsoleChannel* self, s32* to) {
    *to = self->field_494;
    const s32 value_48C = self->field_48C;
    if (value_48C == 0) return 0.1f;
    if (u32(value_48C) < 5u) return at<float>(g_F8ABDC, self->field_494 * 20 + 16);
    const float x_490 = self->field_490;
    float x = float(value_48C);
    if (value_48C < 0) x += 4.2949673e+09f;
    return x_490 / x;
}

// A3B150
// to polish: 6 places without a name
void NetworkConsoleChannel_ReturnQueuesAndReset(NetworkConsoleChannel* self, s32* to, s32* to2) {
    if (self->items_6C[2] != 0u) {
        at<s32>(pointer<u8>(self->items_6C[5]), 0) = *to;
        *to = self->items_6C[2];
        self->items_6C[2] = 0u;
        self->items_6C[5] = 0u;
    }
    if (self->items_6C[3] != 0u) {
        at<s32>(pointer<u8>(self->items_6C[6]), 0) = *to;
        *to = self->items_6C[3];
        self->items_6C[3] = 0u;
        self->items_6C[6] = 0u;
    }
    if (self->items_6C[4] != 0u) {
        at<s32>(pointer<u8>(self->items_6C[7]), 0) = *to;
        *to = self->items_6C[4];
        self->items_6C[4] = 0u;
        self->items_6C[7] = 0u;
    }
    if (self->items_2C[6] != 0u) {
        at<s32>(pointer<u8>(self->items_2C[9]), 0) = *to2;
        *to2 = self->items_2C[6];
        self->items_2C[6] = 0u;
        self->items_2C[9] = 0u;
    }
    if (self->items_2C[7] != 0u) {
        at<s32>(pointer<u8>(self->items_2C[10]), 0) = *to2;
        *to2 = self->items_2C[7];
        self->items_2C[7] = 0u;
        self->items_2C[10] = 0u;
    }
    if (self->items_2C[8] != 0u) {
        at<s32>(pointer<u8>(self->items_2C[11]), 0) = *to2;
        *to2 = self->items_2C[8];
        self->items_2C[8] = 0u;
        self->items_2C[11] = 0u;
    }
    exe::NetworkConsoleChannel_Reset(self);
}

// A3B210
// to polish: 11 places without a name
bool NetworkConsoleChannel_QueuePacket(NetworkConsoleChannel* self, Object_13* object, Object_14* object2, s32 arg3) {
    float local2{};
    local2 = floatOf(arg3);
    const s32 local22 = bitsOf(local2);
    if (local22 != 0) self->field_14 = part<s32>(pointer<Object_15>(local22)->items_1, 3);
    local2 = exe::NetworkConsoleChannel_EstimateLatency(self, &local2);
    const s32 value_494 = self->field_494;
    auto* object_11 = g_F8ABDC.get();
    const s32 value = value_494 * 5;
    auto* object3 = as<Object_12>(advance(object_11, value * 4));
    const float local23 = local2;
    if (local23 > at<float>(object_11, value * 4 + 8)) {
        self->field_494 = value_494 + 1;
    }
    else if (value_494 != 0 && object3->field_C > local23) self->field_494 = value_494 - 1;
    u32 local[4]{};
    auto* result = callVirtual<Object_17*>(g_1090AB0.get(), 8, {local});
    const float x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
    object->field_2 = u8(addressOf(object2) & 0xFu);
    const s32 value_E0E360 = object2->field_E0E360;
    local2 = x;
    if (value_E0E360 == 0) {
        const float x2 = at<float>(g_F8ABDC, (self->field_494 + 1) * 20) + self->field_498;
        self->field_498 = x2;
        if (x2 >= 1.0f) {
            self->field_498 = x2 - 1.0f;
            if (g_F8ABDC->field_150 != 0 && pointer<Object_15>(local22)->field_20 > 32u) return false;
        }
        const float local24 = local2;
        object->field_3 = 0;
        at<s32>(pointer<Object_15>(local22), 0) = 0;
        pointer<Object_15>(local22)->field_828 = 0u;
        pointer<Object_15>(local22)->field_24 = local24 - 1e+03f;
        const s32 value_6C = self->items_6C[7];
        if (value_6C == 0) {
            self->items_6C[4] = local22;
            self->items_6C[7] = local22;
            return true;
        }
        at<s32>(pointer<Object_15>(value_6C), 0) = local22;
        self->items_6C[7] = local22;
        return true;
    }
    const s32 entry_E0E370 = table_E0E370[s32(addressOf(object2))];
    const float local25 = local2;
    ++self->items_6C[entry_E0E370];
    const u32 value2 = u16(self->items_6C[entry_E0E370]);
    object->field_3 = u8(value2);
    object->field_2 = u8(object->field_2 | ((value2 >> 2) & 0xC0u));
    const u32 value_6C2 = self->items_6C[entry_E0E370];
    pointer<Object_15>(local22)->field_24 = local25 - 1e+03f;
    pointer<Object_15>(local22)->field_828 = value_6C2;
    if (at<s32>(self, entry_E0E370 * 4 + 116) == 0) {
        at<s32>(self, entry_E0E370 * 4 + 116) = local22;
    }
    else {
        at<s32>(pointer<u8>(at<s32>(self, entry_E0E370 * 4 + 128)), 0) = local22;
    }
    at<s32>(self, entry_E0E370 * 4 + 128) = local22;
    at<s32>(pointer<Object_15>(local22), 0) = 0;
    const s32 value3 = (s32(self->items_6C[entry_E0E370] & 0x1Fu) + entry_E0E370 * 32) * 16;
    auto* object4 = as<Object_3>(&self->items_8C[value3]);
    if (s32(self->items_8C[value3]) != 0) {
        const float x3 = self->field_490 - object4->field_C;
        --self->field_48C;
        self->field_490 = x3;
    }
    const float local26 = local2;
    object4->field_0 = 0;
    object4->field_4 = self->items_6C[entry_E0E370];
    object4->field_8 = local26;
    return true;
}

// A3B420
// to polish: 12 places without a name, block left with break
s32 NetworkConsoleChannel_ProcessAcks(NetworkConsoleChannel* self, Object_18* object) {
    const u32 value = ((object->field_7 * 256 & 0xFFFFFF00u) | object->field_6) * 256;
    const u32 value2 = value | object->field_5;
    const u32 value_6C = self->items_6C[1];
    u32 value3 = ((object->field_2 & 0x30u) * 16 | object->field_4) | (value_6C & 0xFFFFFC00u);
    if (value3 >= 1024u && value3 > value_6C) value3 -= 1024;
    const u32 value_2C = self->items_2C[13];
    if (value3 >= value_2C && (value3 != value_2C || value2 == (self->items_2C[15] & value2))) {
        u32 local[4]{};
        auto* result = callVirtual<Object_19*>(g_1090AB0.get(), 8, {local});
        s32 value_6C2 = self->items_6C[3];
        const float x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
        self->items_2C[13] = value3;
        self->items_2C[15] = value2;
        const float x2 = x;
        if (value_6C2 != 0) {
            s32 value4 = 0;
            s32 value5 = 0;
            s32 value6 = 0;
            Object_10* object2{};
            u32 value7{};
            float x3{};
            s32 value8{};
            s32 value9{};
            u32 value_828{};
            s32 value_6C3{};
            s32 value10{};
            for (;;) {
                bool leave = false;
                bool leave2 = false;
                do {
                    value_828 = pointer<Object_15>(value_6C2)->field_828;
                    if (value_828 > value3) {
                        value7 = value_828 - value3 - 1;
                        if (value7 >= 24u || !(value2 & (1u << s32(value7 & 0x1Fu)))) {
                            value9 = at<s32>(pointer<Object_15>(value_6C2), 0);
                            value4 = value_6C2;
                            value5 = value_6C2;
                            value_6C2 = value9;
                            break;
                        }
                        value5 = value4;
                    }
                    value8 = (value_828 & 0x1Fu) * 16;
                    object2 = as<Object_10>(advance(self, value8 + 652));
                    if (at<s32>(&self->field_90, value8 + 512) == s32(value_828) && object2->field_0 == 0) {
                        x3 = x2 - object2->field_8;
                        if (x3 > 1.8f) x3 = 1.8f;
                        object2->field_0 = 1;
                        object2->field_C = x3;
                        ++self->field_48C;
                        self->field_490 += x3;
                    }
                    if (value5 == 0) {
                        self->items_6C[3] = at<s32>(pointer<Object_15>(value_6C2), 0);
                        at<s32>(pointer<Object_15>(value_6C2), 0) = value6;
                        value_6C3 = self->items_6C[3];
                        if (value_6C3 == 0) {
                            self->items_6C[6] = value_6C3;
                            return value_6C2;
                        }
                        value6 = value_6C2;
                        value_6C2 = value_6C3;
                        leave2 = true;
                        break;
                    }
                    if (value_6C2 == s32(self->items_6C[6])) {
                        leave = true;
                        break;
                    }
                    value10 = at<s32>(pointer<Object_15>(value_6C2), 0);
                    at<s32>(pointer<Object_15>(value_6C2), 0) = value6;
                    at<s32>(pointer<Object_15>(value5), 0) = value10;
                    value6 = value_6C2;
                    value_6C2 = value10;
                } while (false);
                if (leave) break;
                if (leave2) continue;
                if (value_6C2 == 0) return value6;
            }
            at<s32>(pointer<Object_15>(value_6C2), 0) = value6;
            self->items_6C[6] = value5;
            at<s32>(pointer<Object_15>(value5), 0) = 0;
            return value_6C2;
        }
    }
    return 0;
}

// A3B5F0
s32 NetworkConsoleChannel_ClassifyReceived(NetworkConsoleChannel* self, Object_18* object, s32* to, u32* to2) {
    u32 local[4]{};
    auto* result = callVirtual<Object_20*>(g_1090AB0.get(), 8, {local});
    self->field_20 = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
    const s32 processAcks = exe::NetworkConsoleChannel_ProcessAcks(self, object);
    *to2 = 0u;
    Object_21* object2 = pointer<Object_21>(object->field_2 & 0xFu);
    if (object2->field_E0E360 == 0) {
        if (object2 == pointer<Object_21>(0x8)) {
            *to = -1;
            return processAcks;
        }
        *to = 2;
        return processAcks;
    }
    const s32 entry_E0E370 = table_E0E370[s32(addressOf(object2))];
    const u32 extendSequence = exe::NetworkConsoleHeader_ExtendSequence(object, self->items_2C[entry_E0E370]);
    *to2 = extendSequence;
    if (extendSequence <= self->items_2C[entry_E0E370]) {
        *to = -1;
        return processAcks;
    }
    Object_22* child_0 = pointer<Object_22>(at<s32>(self, entry_E0E370 * 4 + 68));
    while (child_0) {
        if (extendSequence == child_0->field_1C) {
            *to = -1;
            return processAcks;
        }
        child_0 = child_0->field_0.get();
    }
    self->items_28[entry_E0E370] = 0;
    *to = entry_E0E370;
    return processAcks;
}

// A3B6E0
void NetworkClient_StopThreads(NetworkClient* self) {
    auto* child_14C = self->field_14C.get();
    if (child_14C) {
        call(imported(kImport_EnterCriticalSection), 0, {child_14C});
        ++child_14C->field_18;
    }
    g_F8ABE0 = 1;
    if (child_14C) {
        --child_14C->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_14C});
    }
    const s32 global_CE2230 = g_CE2230;
    bool yes{};
    do {
        call(u32(global_CE2230), 0, {10});
        auto* child_14C2 = self->field_14C.get();
        if (child_14C2) {
            call(imported(kImport_EnterCriticalSection), 0, {child_14C2});
            ++child_14C2->field_18;
        }
        yes = g_F8ABE1 != 0 || g_F8ABE2 != 0;
        if (child_14C2) {
            --child_14C2->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_14C2});
        }
    } while (yes);
    const s32 global_CE225C = g_CE225C;
    call(u32(global_CE225C), 0, {self->field_154});
    call(u32(global_CE225C), 0, {self->field_158});
}

// A3B780
void NetworkConsoleSend_TickLatencyEstimates(NetworkConsoleSend* self, s32 arg1) {
    float local2{};
    local2 = floatOf(arg1);
    local2 += self->field_4;
    const float local22 = local2;
    self->field_4 = local22;
    if (local22 > 1.0f) {
        self->field_4 = 0.0f;
        u32 local[4]{};
        callVirtual(g_1090AB0.get(), 8, {local});
        auto* networkConsoleChannel = &self->field_19C;
        s32 value = 16;
        for (;;) {
            if (networkConsoleChannel->field_0 == 0) exe::NetworkConsoleChannel_EstimateLatency(networkConsoleChannel, &local2);
            networkConsoleChannel = advance(networkConsoleChannel, 1180);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
}

// A3B7F0
void NetworkConsoleSend_RegisterSocket(NetworkConsoleSend* self, s32 arg1, s32 arg2) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    const u32 value_15C = self->field_15C;
    if (value_15C != 0u) {
        auto* object = &self->field_160;
        u32 value = 0u;
        bool leave{};
        for (;;) {
            leave = false;
            if (object->field_0 == arg1) break;
            ++value;
            object = advance(object, 4);
            if (value >= value_15C) {
                leave = true;
                break;
            }
        }
        if (!leave) {
            if (child_148) {
                --child_148->field_18;
                call(imported(kImport_LeaveCriticalSection), 0, {child_148});
            }
            return;
        }
    }
    at<s32>(&self->field_160, s32(value_15C) * 4) = arg1;
    self->items_190[s32(self->field_15C)] = u8(arg2);
    ++self->field_15C;
    if (child_148) {
        --child_148->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_148});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_Reset), "auto_network", "NetworkConsoleChannel_Reset", GAME_MEMBER(NetworkConsoleChannel_Reset)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_RequestDisconnect), "auto_network", "NetworkConsoleChannel_RequestDisconnect", GAME_MEMBER(NetworkConsoleChannel_RequestDisconnect)},
    {EXE_ROW(fn::network::NetworkConsoleTimer_IsDue), "auto_network", "NetworkConsoleTimer_IsDue", GAME_MEMBER(NetworkConsoleTimer_IsDue)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_EstimateLatency), "auto_network", "NetworkConsoleChannel_EstimateLatency", GAME_MEMBER(NetworkConsoleChannel_EstimateLatency)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_GetAverageLatency), "auto_network", "NetworkConsoleChannel_GetAverageLatency", GAME_MEMBER(NetworkConsoleChannel_GetAverageLatency)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_ReturnQueuesAndReset), "auto_network", "NetworkConsoleChannel_ReturnQueuesAndReset", GAME_MEMBER(NetworkConsoleChannel_ReturnQueuesAndReset)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_QueuePacket), "auto_network", "NetworkConsoleChannel_QueuePacket", GAME_MEMBER(NetworkConsoleChannel_QueuePacket)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_ProcessAcks), "auto_network", "NetworkConsoleChannel_ProcessAcks", GAME_MEMBER(NetworkConsoleChannel_ProcessAcks)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_ClassifyReceived), "auto_network", "NetworkConsoleChannel_ClassifyReceived", GAME_MEMBER(NetworkConsoleChannel_ClassifyReceived)},
    {EXE_ROW(fn::network::BSP_NetworkClient_StopThreads), "auto_network", "NetworkClient_StopThreads", GAME_MEMBER(NetworkClient_StopThreads)},
    {EXE_ROW(fn::network::NetworkConsoleSend_TickLatencyEstimates), "auto_network", "NetworkConsoleSend_TickLatencyEstimates", GAME_MEMBER(NetworkConsoleSend_TickLatencyEstimates)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_RegisterSocket), "auto_network", "NetworkConsoleSend_RegisterSocket", GAME_MEMBER(NetworkConsoleSend_RegisterSocket)},
};
extern "C" const x32::Fn k3a_00A3ADF0 = GAME_MEMBER(NetworkConsoleChannel_RequestDisconnect); extern "C" void k3_00A3ADF0(x32::Cpu& c) { k3a_00A3ADF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3AEF0 = GAME_MEMBER(NetworkConsoleChannel_EstimateLatency); extern "C" void k3_00A3AEF0(x32::Cpu& c) { k3a_00A3AEF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3B420 = GAME_MEMBER(NetworkConsoleChannel_ProcessAcks); extern "C" void k3_00A3B420(x32::Cpu& c) { k3a_00A3B420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3B7F0 = GAME_MEMBER(NetworkConsoleSend_RegisterSocket); extern "C" void k3_00A3B7F0(x32::Cpu& c) { k3a_00A3B7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3AD10 = GAME_MEMBER(NetworkConsoleChannel_Reset); extern "C" void k3_00A3AD10(x32::Cpu& c) { k3a_00A3AD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3B150 = GAME_MEMBER(NetworkConsoleChannel_ReturnQueuesAndReset); extern "C" void k3_00A3B150(x32::Cpu& c) { k3a_00A3B150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3B210 = GAME_MEMBER(NetworkConsoleChannel_QueuePacket); extern "C" void k3_00A3B210(x32::Cpu& c) { k3a_00A3B210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3B5F0 = GAME_MEMBER(NetworkConsoleChannel_ClassifyReceived); extern "C" void k3_00A3B5F0(x32::Cpu& c) { k3a_00A3B5F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3B6E0 = GAME_MEMBER(NetworkClient_StopThreads); extern "C" void k3_00A3B6E0(x32::Cpu& c) { k3a_00A3B6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3B0F0 = GAME_MEMBER(NetworkConsoleChannel_GetAverageLatency); extern "C" void k3_00A3B0F0(x32::Cpu& c) { k3a_00A3B0F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
