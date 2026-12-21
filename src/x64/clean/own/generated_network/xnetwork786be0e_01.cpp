// xnetwork786be0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork786be0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout786be0e {
namespace {
// 786BE0
void GamePeerRows_RemovePeer(GamePeerRows* self, s32 arg1) {
    if (arg1 == 0) return;
    const s32 value_E0 = self->field_E0;
    if (u8(value_E0) == 0) return;
    auto* gamePeerRows = self;
    s32 value = 0;
    while (gamePeerRows->field_0 != arg1) {
        ++value;
        gamePeerRows = advance(gamePeerRows, 28);
        if (value >= 8) return;
    }
    if (value == 0) {
        exe::GamePeerRows_Reset(self, value_E0);
    }
    else {
        at<s32>(self, value * 28) = 0;
    }
    self->field_E4 = 0.0f;
}

// 788250
void NetworkPacketStatistics_FormatTypeColumn(NetworkPacketStatistics* self, s32 type, Object_3* file) {
    const s32 value_0 = self->field_0;
    if (value_0 != 0) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) {
            u32 local[50]{};
            exe::sprintf(local, kText_s_d_d, table_E0AB68[type], value_0, value_4);
            String string{};
            callVirtual(file, 23, {exe::NativeString_Assign(&string, local), 0});
            string.destroy();
        }
    }
}

// 788380
String* NetworkPacketStatistics_FormatField(NetworkPacketStatistics* self, String* out, s32 value) {
    out->length = 0;
    out->characters.address = 0;
    out->assign(*as<String>(self));
    String string{};
    auto* fromUnsigned = exe::NativeString_FromUnsigned(&string, value);
    const s32 value_0 = fromUnsigned->field_0;
    if (value_0 != 0) {
        const s32 length2 = out->length;
        exe::NativeString_Resize(out, value_0 + length2, 1);
        std::memcpy(out->characters.get() + length2, pointer<void>(fromUnsigned->field_4), u32(value_0));
    }
    string.destroy();
    return out;
}

// 78C0E0
void* function_78C0E0(Object_21* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    u32 local[2]{};
    Object_14 local2{};
    Object_22 local3{};
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local2.field_4 = 0u;
        local2.field_8 = 0;
        local2.field_C = 0;
        local3.field_0 = *to;
        exe::function_78B400(&local3.field_4, &local2);
        auto* result = exe::function_78BEA0(self, local, self, child_4, &local3);
        self = result->field_0.get();
        child_4 = result->field_4.get();
        const s32 value_4 = local3.field_4.field_4;
        if (value_4 != 0) exe::free(value_4);
        const u32 value_42 = local2.field_4;
        if (value_42 != 0u) exe::free(value_42);
    }
    return &child_4->field_10;
}

// 7B0BF0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_7B0BF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ebx;
    word8 = ebp;
    ebp = arg1;
    wordC = esi;
    word10 = edi;
    word14 = ebp;
    esi = ecx;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, game::exe::fn::network::SessionMessage_PATH_CREATE_Write + 0x10);  // NetEntityCreateMessage_Write
    edi = 0;
    ebx = 0;
at7B0C04:
    eax = memory<u32>(esi + 0x114);
    if (eax == 0) goto at7B0C7F;
    ecx = memory<u32>(esi + 0x118);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi >= eax) goto at7B0C7F;
    eax = memory<u32>(esi + 0x114);
    if (eax == 0) goto at7B0C50;
    ecx = memory<u32>(esi + 0x118);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at7B0C55;
at7B0C50:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::network::SessionMessage_PATH_CREATE_Write + 0x65);  // LIBCRT_unmatched_00bf6713
at7B0C55:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    eax = memory<u32>(esi + 0x114);
    word14 = 0x20u;
    word18 = ecx;
    part<float>(word18, 0) = float(fpu.pop());
    word1C = 1;
    word20 = 0;
    word24 = 3;
    eax += ebx;
    word28 = eax;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, game::exe::fn::network::SessionMessage_PATH_CREATE_Write + 0x87);  // BitCursor_WriteNumericFloatArray
    edi += 1;
    ebx += 0xCu;
    goto at7B0C04;
at7B0C7F:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}


// 7B2950
SessionMessage* SessionMessage_PATH_CREATE_Construct(SessionMessage* self, Object_28* object) {
    exe::NetEntityCreateMessage_Construct(self, 216, 0, object, 0);
    self->vtable = kTable_SessionMessage;
    auto* object2 = &self->field_110;
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    auto* child_318 = object->field_318.get();
    const s32 value = child_318 ? object->field_31C - s32(addressOf(child_318)) >> 2 : 0;
    exe::STL_CheckedVector12_Resize(object2, value, 0, 0, 0);
    u32 value2 = 0u;
    s32 value3 = 0;
    for (;;) {
        const s32 value_4 = object2->field_4;
        if (value_4 == 0) break;
        const u32 value4 = (object2->field_8 - value_4) / 12;
        if (value2 >= value4) break;
        auto* p = object->field_318.get()[s32(value2)].get();
        const float x = p->x;
        const float y = p->y;
        const s32 value_42 = object2->field_4;
        const float z = p->z;
        Vec3* p2 = pointer<Vec3>(object2->field_4 + value3);
        p2->x = x;
        p2->y = y;
        ++value2;
        p2->z = z;
        value3 += 12;
    }
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_GamePeerRows_RemovePeer), "auto_network", "GamePeerRows_RemovePeer", GAME_MEMBER(GamePeerRows_RemovePeer)},
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_FormatTypeColumn), "auto_network", "NetworkPacketStatistics_FormatTypeColumn", GAME_MEMBER(NetworkPacketStatistics_FormatTypeColumn)},
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_FormatField), "auto_network", "NetworkPacketStatistics_FormatField", GAME_MEMBER(NetworkPacketStatistics_FormatField)},
    {EXE_ROW(fn::network::fn_78C0E0), "auto_network", "function_78C0E0", GAME_MEMBER(function_78C0E0)},
    {EXE_ROW(fn::network::SessionMessage_PATH_CREATE_Write), "auto_network", "SessionMessage_PATH_CREATE_Write", enter_7B0BF0},
    {EXE_ROW(fn::network::BSP_SessionMessage_PATH_CREATE_Construct), "auto_network", "SessionMessage_PATH_CREATE_Construct", GAME_MEMBER(SessionMessage_PATH_CREATE_Construct)},
};
extern "C" const x32::Fn k3a_00786BE0 = GAME_MEMBER(GamePeerRows_RemovePeer); extern "C" void k3_00786BE0(x32::Cpu& c) { k3a_00786BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00788380 = GAME_MEMBER(NetworkPacketStatistics_FormatField); extern "C" void k3_00788380(x32::Cpu& c) { k3a_00788380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078C0E0 = GAME_MEMBER(function_78C0E0); extern "C" void k3_0078C0E0(x32::Cpu& c) { k3a_0078C0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B2950 = GAME_MEMBER(SessionMessage_PATH_CREATE_Construct); extern "C" void k3_007B2950(x32::Cpu& c) { k3a_007B2950(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
