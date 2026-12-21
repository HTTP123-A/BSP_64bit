// xnetwork783150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/shared/containers.h"
#include "xnetwork783150e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork783150e {
namespace {
// 783150
Object_1* function_783150(Object_1* self, u32 arg1) {
    self->field_0 = kText_P1x;
    auto* object = &self->field_D30;
    s32 value = 3;
    for (;;) {
        exe::free(object->field_0);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7833E0
void SessionTarget_UpdateTickHistory(SessionTarget* self, s32 arg1) {
    const s32 global_F876B0 = g_F876B0;
    if (global_F876B0 < 10) {
        exe::SessionTargetHistory_Reset(self, 0);
        return;
    }
    s32 value = u16(global_F876B0) - arg1;
    const s32 value2 = u16(s32(g_F876A8 / 0.05f));
    if (value <= 32768) {
        if (value < -32768) value += 65536;
    }
    else {
        value -= 65536;
    }
    s32 value3 = arg1 - value2;
    if (value3 <= 32768) {
        if (value3 < -32768) value3 += 65536;
    }
    else {
        value3 -= 65536;
    }
    if (value > 0) {
        exe::SessionTargetHistory_AppendSigned(self, -value);
        return;
    }
    if (value3 <= 0) {
        exe::SessionTargetHistory_AppendSigned(self, 0);
        return;
    }
    exe::SessionTargetHistory_AppendSigned(self, value3);
}

// 783490
void SessionTransport_FlushTargetBuffers(SessionTransport* self, Object_9* peer) {
    auto* child_4 = peer->field_4.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_4});
    ++child_4->field_18;
    auto* object = &peer->field_D40;
    s32 value = 0;
    do {
        auto* child_0 = object->field_0.get();
        const bool partialByte = (child_0->field_C & 7) != 0;
        if (elementAt(child_0->field_8, partialByte) != child_0->field_0.get()) {
            callVirtual(self, 8, {peer, child_0, value});
            auto* child_02 = child_0->field_0.get();
            child_0->field_8.address = addressOf(child_02);
            child_0->field_C = 0u;
            *child_02 = 0;
        }
        object = advance(object, 4);
        ++value;
    } while (value < 3);
    auto* child_42 = peer->field_4.get();
    --child_42->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_42});
}

// 783540
void LanHostRecord_SetBlob88(LanHostRecord* self, s32 arg1, s32 arg2) {
    const s32 value_20 = self->field_20;
    if (value_20 != 0) {
        exe::free(value_20);
        self->field_20 = 0;
    }
    if (arg2 != 136) {
        self->field_20 = 0;
        return;
    }
    const s32 allocate2 = addressOf(allocate(136u));
    self->field_20 = allocate2;
    std::memcpy(pointer<void>(allocate2), pointer<void>(arg1), 136u);
}

// 783970
SessionTargetHistory* SessionTargetHistory_ScalarDelete(SessionTargetHistory* self, u32 flags) {
    self->table = kText_p9x;
    exe::free_BF6989(self->field_C);
    if (flags & 1) exe::free(self);
    return self;
}

// 7839D0
SessionTarget* SessionTarget_Construct(SessionTarget* self, s32 arg1, s32 arg2) {
    self->field_0 = kText_Cx;
    exe::SessionTransportBuffers_Construct(&self->field_10);
    self->field_D72 = 0;
    self->field_D70 = 0;
    self->field_4.address = addressOf(exe::CriticalSection_Create());
    if (arg1 == 0) {
        self->field_8 = 0;
    }
    else {
        const s32 allocate2 = addressOf(allocate(152u));
        self->field_8 = allocate2;
        std::memcpy(pointer<void>(allocate2), pointer<void>(arg1), u32(arg2));
    }
    self->field_D50 = 0;
    auto* allocate3 = as<SessionTargetHistory>(allocate(24u));
    if (!allocate3) {
        allocate3 = nullptr;
    }
    else {
        allocate3->table = kText_p9x;
        exe::SessionTargetHistory_Initialize(allocate3, 50, 0);
    }
    self->sessionTargetHistory_D54.address = addressOf(allocate3);
    auto* allocate4 = as<Object_15>(allocate(24u));
    if (!allocate4) {
        allocate4 = nullptr;
    }
    else {
        allocate4->field_4 = 3;
        allocate4->table = kText_p9x;
        allocate4->field_8 = 0.0f;
        auto* new_ = exe::operator_new((highProductUnsigned(3u, 4u) != 0u ? -1 : 0) | 0xCu);
        allocate4->field_C.address = addressOf(new_);
        new_->x = 0.0f;
        allocate4->field_C->y = 0.0f;
        allocate4->field_C->z = 0.0f;
        allocate4->field_14 = 3.0f * 0.0f;
        allocate4->field_10 = 0;
    }
    self->field_D60 = 6e+02f;
    self->field_D58.address = addressOf(allocate4);
    self->field_D5C = 0.0f;
    self->field_C = 7;
    self->field_D64 = -1.0f;
    self->field_D68 = 0.0f;
    const u32 global_F871B0 = g_F871B0;
    u32 value = 1u;
    s32 value2 = 0;
    bool leave = false;
    do {
        if (!(value & global_F871B0)) {
            leave = true;
            break;
        }
        ++value2;
        value *= 2;
    } while (value2 < 16);
    if (!leave) {
        value2 = -1;
    }
    else {
        g_F871B0 = u16(g_F871B0 | u16(value));
    }
    self->field_D6C = value2;
    self->field_D4C = 0.0f;
    return self;
}

// 783B90
void SessionTarget_Destroy(SessionTarget* self) {
    self->field_0 = kText_Cx;
    const s32 value_D6C = self->field_D6C;
    if (u32(value_D6C) <= 15u) g_F871B0 = u16(g_F871B0 & u16(~s32(1u << s32(value_D6C & 0x1Fu))));
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    auto* sessionTargetHistory_D54 = self->sessionTargetHistory_D54.get();
    if (sessionTargetHistory_D54) callVirtual(sessionTargetHistory_D54, 0, {1});
    auto* child_D58 = self->field_D58.get();
    if (child_D58) callVirtual(child_D58, 0, {1});
    auto* child_4 = self->field_4.get();
    if (child_4) {
        if (child_4->field_18 > 0) {
            const s32 global_CE2210 = g_CE2210;
            do {
                --child_4->field_18;
                call(u32(global_CE2210), 0, {child_4});
            } while (child_4->field_18 > 0);
        }
        call(imported(kImport_DeleteCriticalSection), 0, {child_4});
        exe::free(child_4);
    }
    self->field_10.field_0 = kText_P1x;
    auto* object = &self->field_D40;
    s32 value = 3;
    for (;;) {
        exe::free(object->field_0);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 783C80
void SessionTransport_SerializeMessage(SessionTransport* self, Object_16* peer, Object_17* message) {
    auto* bitCursor_D40 = peer->bitCursor_D40[message->field_4].get();
    s32 value = s32(bitCursor_D40->field_C) + s32(bitCursor_D40->field_8.address - bitCursor_D40->field_0.address) * 8;
    if (value == 0) {
        exe::BitCursor_WriteSignedWordBits(bitCursor_D40, global<u16>(game::exe::var::stepNumber), 16);
        exe::BitCursor_WriteSignedWordBits(bitCursor_D40, part<u16>(message->field_4, 0), 3);
        value = s32(bitCursor_D40->field_C) + s32(bitCursor_D40->field_8.address - bitCursor_D40->field_0.address) * 8;
    }
    callVirtual(message, 1, {bitCursor_D40});
    const s32 value2 = s32(bitCursor_D40->field_C) + s32(bitCursor_D40->field_8.address - bitCursor_D40->field_0.address) * 8;
    if (value2 + 32 >= 8992) {
        const s32 value3 = value2 - value;
        u32 local[128]{};
        exe::BitCursor_CopyAbsoluteMsbSlice(bitCursor_D40, local, value, value3);
        exe::BitCursor_Rewind(bitCursor_D40, value3);
        callVirtual(self, 8, {peer, bitCursor_D40, message->field_4});
        auto* child_0 = bitCursor_D40->field_0.get();
        bitCursor_D40->field_8.address = addressOf(child_0);
        bitCursor_D40->field_C = 0u;
        *child_0 = 0;
        exe::BitCursor_WriteSignedWordBits(bitCursor_D40, global<u16>(game::exe::var::stepNumber), 16);
        exe::BitCursor_WriteSignedWordBits(bitCursor_D40, part<u16>(message->field_4, 0), 3);
        exe::BitCursor_AppendMsbPackedBits(bitCursor_D40, local, value3);
    }
    const s32 value_4 = message->field_4;
    if (value_4 != 2) {
        void* p = as<void>(bitCursor_D40->field_8.get() + ((bitCursor_D40->field_C & 7) != 0) - s32(bitCursor_D40->field_0.address));
        if (p < pointer<void>(0x380)) return;
    }
    callVirtual(self, 8, {peer, bitCursor_D40, value_4});
    auto* child_02 = bitCursor_D40->field_0.get();
    bitCursor_D40->field_8.address = addressOf(child_02);
    bitCursor_D40->field_C = 0u;
    *child_02 = 0;
}

// 783DC0
void SessionTransport_SendLocked(SessionTransport* self, Object_16* object, Object_17* object2) {
    auto* child_4 = object->field_4.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_4});
    ++child_4->field_18;
    exe::SessionTransport_SerializeMessage(self, object, object2);
    auto* child_42 = object->field_4.get();
    --child_42->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_42});
}

// 783E00
void SessionTransport_FlushHost(MNetworkServerXLive* self, Object_21* object, Object_22* object2, s32 arg3) {
    if (arg3 == 1) {
        u32 local[4]{};
        auto* result = callVirtual<Object_23*>(g_1090AB0.get(), 8, {local});
        object->field_D68 = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
        auto* object_24 = g_E188A8.get();
        ++object_24->field_217C;
    }
    else if (arg3 == 0 && self->field_A0 != 0) return;
    const s32 value_0 = object2->field_0;
    const s32 value = ((object2->field_C & 7) != 0) + object2->field_8 - value_0;
    exe::function_786CA0(object, value_0, value);
    callVirtual(self, 9, {object, object2, arg3});
}

// 783EA0
s32 SessionTransport_FlushClient(MNetworkClientXLive* self, Object_21* object, Object_26* object2, s32 arg3) {
    if (arg3 == 1) {
        u32 local[4]{};
        auto* result = callVirtual<Object_27*>(g_1090AB0.get(), 8, {local});
        object->field_D68 = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
        auto* object_24 = g_E188A8.get();
        ++object_24->field_217C;
    }
    const s32 value_0 = object2->field_0;
    const s32 value = ((object2->field_C & 7) != 0) + object2->field_8 - value_0;
    exe::function_786CA0(object, value_0, value);
    return callVirtual<s32>(self, 9 /* DeliverClient */, {object, object2, arg3});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::function_783150), "auto_network", "function_783150", GAME_MEMBER(function_783150)},
    {EXE_ROW(fn::ai::BSP_SessionTarget_UpdateTickHistory), "auto_network", "SessionTarget_UpdateTickHistory", GAME_MEMBER(SessionTarget_UpdateTickHistory)},
    {EXE_ROW(fn::ai::BSP_SessionTransport_FlushTargetBuffers), "auto_network", "SessionTransport_FlushTargetBuffers", GAME_MEMBER(SessionTransport_FlushTargetBuffers)},
    {EXE_ROW(fn::other::BSP_LanHostRecord_SetBlob88), "auto_network", "LanHostRecord_SetBlob88", GAME_MEMBER(LanHostRecord_SetBlob88)},
    {EXE_ROW(fn::network::SessionTargetHistory_ScalarDelete), "auto_network", "SessionTargetHistory_ScalarDelete", GAME_MEMBER(SessionTargetHistory_ScalarDelete)},
    {EXE_ROW(fn::ai::BSP_SessionTarget_Construct), "auto_network", "SessionTarget_Construct", GAME_MEMBER(SessionTarget_Construct)},
    {EXE_ROW(fn::ai::BSP_SessionTarget_Destroy), "auto_network", "SessionTarget_Destroy", GAME_MEMBER(SessionTarget_Destroy)},
    {EXE_ROW(fn::network::BSP_SessionTransport_SerializeMessage), "auto_network", "SessionTransport_SerializeMessage", GAME_MEMBER(SessionTransport_SerializeMessage)},
    {EXE_ROW(fn::network::BSP_SessionTransport_SendLocked), "auto_network", "SessionTransport_SendLocked", GAME_MEMBER(SessionTransport_SendLocked)},
    {EXE_ROW(fn::network::SessionTransport_FlushHost), "auto_network", "SessionTransport_FlushHost", GAME_MEMBER(SessionTransport_FlushHost)},
    {EXE_ROW(fn::network::SessionTransport_FlushClient), "auto_network", "SessionTransport_FlushClient", GAME_MEMBER(SessionTransport_FlushClient)},
};
extern "C" const x32::Fn k3a_007833E0 = GAME_MEMBER(SessionTarget_UpdateTickHistory); extern "C" void k3_007833E0(x32::Cpu& c) { k3a_007833E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783490 = GAME_MEMBER(SessionTransport_FlushTargetBuffers); extern "C" void k3_00783490(x32::Cpu& c) { k3a_00783490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783540 = GAME_MEMBER(LanHostRecord_SetBlob88); extern "C" void k3_00783540(x32::Cpu& c) { k3a_00783540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007839D0 = GAME_MEMBER(SessionTarget_Construct); extern "C" void k3_007839D0(x32::Cpu& c) { k3a_007839D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783B90 = GAME_MEMBER(SessionTarget_Destroy); extern "C" void k3_00783B90(x32::Cpu& c) { k3a_00783B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783C80 = GAME_MEMBER(SessionTransport_SerializeMessage); extern "C" void k3_00783C80(x32::Cpu& c) { k3a_00783C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783DC0 = GAME_MEMBER(SessionTransport_SendLocked); extern "C" void k3_00783DC0(x32::Cpu& c) { k3a_00783DC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
