// xnetworka3a320e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3a320e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3a320e {
namespace {
// A3A320
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_A3A320(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, game::exe::fn::network::BSP_cNetworkClient_HandlePacket); return; }  // cNetworkClient_HandlePacket
}


// A3A330
NetworkConsoleSlot* NetworkConsoleSlot_Construct(NetworkConsoleSlot* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    return self;
}

// A3A3D0
NetworkConsoleQueue82c* NetworkConsoleQueue82c_Construct(NetworkConsoleQueue82c* self) {
    self->field_0.address = addressOf(&self->field_82C);
    return self;
}

// A3A500
NetworkConsoleQueue820* NetworkConsoleQueue820_Construct(NetworkConsoleQueue820* self) {
    self->field_0.address = addressOf(&self->field_820);
    self->field_1C = 0;
    return self;
}

// A3A6B0
u32 NetworkConsoleHeader_ExtendSequence(Object_5* header, u32 reference) {
    const u32 value = (reference & 0xFFFFFC00u) | ((header->field_2 & 0xC0u) * 4 | header->field_3);
    if (value >= 1024u && value > reference + 512) return value - 1024;
    if (reference < 512u || value >= reference - 512) return value;
    const u32 value2 = value + 1024;
    return value2;
}

// A3A770
void NetworkConsoleChannel_DestroySlots(NetworkConsoleChannel* self) {
    exe::destroyArray(&self->field_8C, 16, 64, kFunction_NetworkConsoleSlot_Destroy);
}

// A3AB30
// to polish: 6 places without a name
void NetworkConsoleChannel_AppendReceived(NetworkConsoleChannel* self, Object_14* object, s32 arg2) {
    Object_14* object2 = pointer<Object_14>(at<s32>(&self->field_44, arg2 * 4 + 12));
    if (!object2) {
        at<s32>(&self->field_44, arg2 * 4) = addressOf(object);
    }
    else {
        object2->field_0.address = addressOf(object);
    }
    const s32 value = self->items_2C[arg2] + 1;
    at<s32>(&self->field_44, arg2 * 4 + 12) = addressOf(object);
    if (object->field_1C == value) {
        Object_14* object3 = pointer<Object_14>(at<s32>(&self->field_44, arg2 * 4));
        self->items_2C[arg2] = value;
        s32 value2{};
        while (object3) {
            auto* child_0 = object3;
            s32 value3 = 0;
            do {
                value2 = self->items_2C[arg2] + 1;
                if (child_0->field_1C == value2) {
                    self->items_2C[arg2] = value2;
                    value3 = 1;
                }
                child_0 = child_0->field_0.get();
            } while (child_0);
            if (u8(value3) == 0) break;
        }
    }
}

// A3ABA0
// to polish: 22 places without a name
Object_14* NetworkConsoleChannel_TakeQueuedPacket(NetworkConsoleChannel* self, s32 socket) {
    auto* object = &self->field_44;
    u32 value = 0u;
    Object_14* child_02{};
    bool yes{};
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0 == object->field_C.get()) {
            if (child_0) {
                const bool yes2 = value >= 2u || at<s32>(object, -16) + 1 == child_0->field_1C;
                if (child_0->field_4 == socket && yes2) {
                    Object_14* object2 = pointer<Object_14>(at<s32>(&self->field_44, s32(value) * 4));
                    if (value < 2u) ++at<s32>(self, s32(value) * 4 + 52);
                    at<s32>(&self->field_44, s32(value) * 4) = 0;
                    at<s32>(&self->field_44, s32(value) * 4 + 12) = 0;
                    return object2;
                }
            }
        }
        else if (child_0) {
            Object_14* object3 = nullptr;
            for (;;) {
                yes = value >= 2u || at<s32>(object, -16) + 1 == child_0->field_1C;
                if (child_0->field_4 == socket && yes) {
                    if (value < 2u) ++at<s32>(self, s32(value) * 4 + 52);
                    if (addressOf(child_0) == u32(at<s32>(&self->field_44, s32(value) * 4))) {
                        at<s32>(&self->field_44, s32(value) * 4) = child_0->field_0.address;
                        return child_0;
                    }
                    if (addressOf(child_0) == u32(at<s32>(&self->field_44, s32(value) * 4 + 12))) {
                        at<s32>(&self->field_44, s32(value) * 4 + 12) = addressOf(object3);
                    }
                    object3->field_0.address = child_0->field_0.address;
                    return child_0;
                }
                child_02 = child_0->field_0.get();
                if (!child_02) break;
                object3 = child_0;
                child_0 = child_02;
            }
        }
        ++value;
        object = advance(object, 4);
        if (value >= 3u) return nullptr;
    }
}

// A3AC80
void NetworkConsoleSend_SetOption150(NetworkConsoleSend* self, s32 arg1) {
    self->field_150 = u8(arg1);
    self->field_4B5C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::cNetworkClient_HandlePacket_Thunk), "auto_network", "cNetworkClient_HandlePacket_Thunk", enter_A3A320},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSlot_Construct), "auto_network", "NetworkConsoleSlot_Construct", GAME_MEMBER(NetworkConsoleSlot_Construct)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleQueue82c_Construct), "auto_network", "NetworkConsoleQueue82c_Construct", GAME_MEMBER(NetworkConsoleQueue82c_Construct)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleQueue820_Construct), "auto_network", "NetworkConsoleQueue820_Construct", GAME_MEMBER(NetworkConsoleQueue820_Construct)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleHeader_ExtendSequence), "auto_network", "NetworkConsoleHeader_ExtendSequence", GAME_STDCALL(NetworkConsoleHeader_ExtendSequence)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_DestroySlots), "auto_network", "NetworkConsoleChannel_DestroySlots", GAME_MEMBER(NetworkConsoleChannel_DestroySlots)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_AppendReceived), "auto_network", "NetworkConsoleChannel_AppendReceived", GAME_MEMBER(NetworkConsoleChannel_AppendReceived)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleChannel_TakeQueuedPacket), "auto_network", "NetworkConsoleChannel_TakeQueuedPacket", GAME_MEMBER(NetworkConsoleChannel_TakeQueuedPacket)},
    {EXE_ROW(fn::network::BSP_NetworkConsoleSend_SetOption150), "auto_network", "NetworkConsoleSend_SetOption150", GAME_MEMBER(NetworkConsoleSend_SetOption150)},
};
extern "C" const x32::Fn k3a_00A3A6B0 = GAME_STDCALL(NetworkConsoleHeader_ExtendSequence); extern "C" void k3_00A3A6B0(x32::Cpu& c) { k3a_00A3A6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3AB30 = GAME_MEMBER(NetworkConsoleChannel_AppendReceived); extern "C" void k3_00A3AB30(x32::Cpu& c) { k3a_00A3AB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3ABA0 = GAME_MEMBER(NetworkConsoleChannel_TakeQueuedPacket); extern "C" void k3_00A3ABA0(x32::Cpu& c) { k3a_00A3ABA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3AC80 = GAME_MEMBER(NetworkConsoleSend_SetOption150); extern "C" void k3_00A3AC80(x32::Cpu& c) { k3a_00A3AC80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
