// xnetworka3b870m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3b870m_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3b870m {
namespace {
// A3B870
// to polish: 6 places without a name
void NetworkConsoleSend_ResetForSocket(NetworkConsoleSend* self, s32 arg1, u32) {
    auto* child_148 = self->field_148.get();
    if (child_148) {
        call(imported(kImport_EnterCriticalSection), 0, {child_148});
        ++child_148->field_18;
    }
    if (part<s32>(self->items_15C, 0) == 0) {
        if (!child_148) return;
    }
    else {
        auto* object = &self->field_160;
        u32 value = 0u;
        bool leave = false;
        do {
            if (object->field_0 == arg1) {
                leave = true;
                break;
            }
            ++value;
            object = advance(object, 4);
        } while (value < u32(part<s32>(self->items_15C, 0)));
        if (!leave) {
            if (!child_148) return;
        }
        else {
            if (self->field_4B60 != 0u) {
                auto* object2 = as<Object_4>(self->items_4B68);
                u32 value2 = 0u;
                do {
                    const s32 value3 = object2->field_0 * 2092;
                    auto* object3 = as<Object_6>(advance(self, value3 + 23304));
                    if (at<s32>(self, value3 + 23308) == arg1) {
                        object3->field_0.address = self->field_2046E8.address;
                        self->field_2046E8.address = addressOf(object3);
                    }
                    ++value2;
                    object2 = advance(object2, 2);
                } while (value2 < self->field_4B60);
                self->field_4B60 = 0u;
            }
            Object_7* object4{};
            Object_5* object5{};
            u32 i{};
            while (self->field_4B64 != 0u) {
                auto* object6 = &self->field_5338;
                u32 value4 = 1u;
                do {
                    object4 = as<Object_7>(advance(self, object6->field_0 * 2080 + 0x2046ec));
                    if (object4 && object4->field_4 == arg1) {
                        object5 = object6;
                        for (i = value4; i < self->field_4B64; ++i) {
                            object5->field_0 = object5->field_2;
                            object5 = advance(object5, 2);
                        }
                        --self->field_4B64;
                        object4->field_0.address = self->field_4003EC.address;
                        self->field_4003EC.address = addressOf(object4);
                    }
                    ++value4;
                    object6 = advance(object6, 2);
                } while (value4 - 1 < self->field_4B64);
            }
            u32 j = value + 1;
            auto* object7 = as<Object_8>(advance(self, s32(j) * 4 + 348));
            for (; j < u32(part<s32>(self->items_15C, 0)); ++j) {
                object7->field_0 = object7->field_4;
                self->items_18F[j] = at<u8>(self, s32(j) + 400);
                object7 = advance(object7, 4);
            }
            const u32 value5 = part<s32>(self->items_15C, 0) - 1;
            part<s32>(self->items_15C, 0) = value5;
            if (value5 == 0u) {
                auto* p = &self->field_4003EC;
                auto* p2 = &self->field_2046E8;
                auto* networkConsoleChannel = &self->field_19C;
                s32 value6 = 16;
                for (;;) {
                    exe::NetworkConsoleChannel_ReturnQueuesAndReset(networkConsoleChannel, p2, p);
                    networkConsoleChannel = advance(networkConsoleChannel, 1180);
                    const s32 value7 = value6 - 1;
                    if (value6 == 1) break;
                    value6 = value7;
                }
                auto* p22 = (*p2).get();
                while (p22) p22 = p22->field_0.get();
                auto* p3 = (*p).get();
                if (!p3) {
                    if (!child_148) return;
                }
                else {
                    do {
                        p3 = p3->field_0.get();
                    } while (p3);
                    if (!child_148) return;
                }
            }
            else if (!child_148) return;
        }
    }
    --child_148->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_148});
}

// A3D060
NetworkConsoleSend* NetworkConsoleSend_Construct(NetworkConsoleSend* self) {
    exe::NetworkConsoleSendBase_Construct(self);
    self->field_0 = kTable_NetworkConsoleSend;
    part<s32>(self->items_15C, 0) = 0;
    exe::function_BF7CD1(&self->field_19C, 1180, 16, kFunction_NetworkConsoleChannel_Construct, kFunction_NetworkConsoleChannel_DestroySlots);
    auto* object = &self->field_5B08;
    self->field_4B5C = 0;
    self->field_4B60 = 0u;
    self->field_4B64 = 0u;
    exe::function_BF7CD1(object, 2092, 1000, kFunction_NetworkConsoleQueue82c_Construct, kFunction_NetworkConsoleQueue82c_Destroy);
    auto* object2 = &self->field_2046EC;
    exe::function_BF7CD1(object2, 2080, 1000, kFunction_NetworkConsoleQueue820_Construct, kFunction_NetworkConsoleQueue820_Destroy);
    self->field_2046E8.address = addressOf(object);
    self->field_4003EC.address = addressOf(object2);
    self->field_203EBC = 0;
    self->field_3FFBCC = 0;
    self->field_4 = 0.0f;
    self->field_148.address = addressOf(exe::CriticalSection_Create());
    auto* create = exe::CriticalSection_Create();
    const s32 global_CE2238 = g_CE2238;
    self->field_14C.address = addressOf(create);
    const s32 result = call<s32>(u32(global_CE2238), 0, {0, 0, kFunction_NetworkConsoleSend_SendThreadEntry, self, 0, 0});
    const s32 global_CE22A0 = g_CE22A0;
    self->field_154 = result;
    call(u32(global_CE22A0), 0, {result, 1});
    const s32 result2 = call<s32>(u32(global_CE2238), 0, {0, 0, kFunction_NetworkConsoleSend_ReceiveThreadEntry, self, 0, 0});
    self->field_158 = result2;
    call(u32(global_CE22A0), 0, {result2, 1});
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_ResetForSocket), "auto_network", "NetworkConsoleSend_ResetForSocket", GAME_MEMBER(NetworkConsoleSend_ResetForSocket)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_Construct), "auto_network", "NetworkConsoleSend_Construct", GAME_MEMBER(NetworkConsoleSend_Construct)},
};
extern "C" const x32::Fn k3a_00A3D060 = GAME_MEMBER(NetworkConsoleSend_Construct); extern "C" void k3_00A3D060(x32::Cpu& c) { k3a_00A3D060(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
