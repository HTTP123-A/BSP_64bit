// xnetwork8e0f40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8e0f40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork8e0f40e {
namespace {
// 8E0F40
s32 function_8E0F40(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_8E0CD0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 28;
}

// 8E0FC0
Object_2* function_8E0FC0(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        const s32 result = exe::function_8E09C0(arg5, self->field_8, arg3);
        exe::STL_Receive28Range_Destroy(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 8E1380
SessionMessage55* SessionMessage55_ConstructObjCreateSnapshot(SessionMessage55* self, Object_6* object) {
    Ref<Object_6> local{};
    local.address = addressOf(object);
    exe::SessionMessage_ConstructBase(self, 55);
    self->field_4 = 1;
    auto* object2 = &self->field_18;
    self->field_0 = kTable_SessionMessage55;
    object2->field_4.address = addressOf(exe::STL_PointerList_AllocateSentinel());
    object2->field_8 = 0;
    self->field_24.field_4 = 0;
    self->field_24.field_8 = 0;
    self->field_24.field_C = 0;
    auto* local2 = local.get();
    auto* child_0 = local2->field_24.field_4->field_0.get();
    auto* object3 = &local2->field_24;
    for (;;) {
        auto* child_4 = object3->field_4.get();
        if (child_0 == child_4) return self;
        auto* child_8 = child_0->field_8.get();
        const s32 value_1C = child_8->field_1C;
        local.address = addressOf(child_8);
        if (value_1C == 0) {
            auto* child_42 = object2->field_4.get();
            auto* buyNode4 = exe::STL_List_BuyNode4(child_42, child_42->field_4, &local);
            exe::STL_List_CheckedSizeAdd(object2, 1);
            child_42->field_4.address = addressOf(buyNode4);
            (*buyNode4->field_4.get()).address = addressOf(buyNode4);
        }
        child_0 = child_0->field_0.get();
    }
}

// 8E1480
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_8E1480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::SessionMessage55_Destroy;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    word18 = edi;
    edi = ecx;
    word10 = edi;
    memory<u32>(edi) = game::exe::var::rdata::rdata_D16124;
    ecx = memory<u32>(edi + 0x28);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = edi + 0x24;
    word4 = 1;
    if (zero) goto at8E14D0;
    eax = word10;
    edx = memory<u32>(esi + 8);
    word1C = eax;
    word20 = esi;
    enter(c, entry - 0x20, game::exe::fn::other::STL_Receive28Range_Destroy_008de660, game::exe::fn::network::SessionMessage55_Destroy + 0x44);  // STL_Receive28Range_Destroy_008de660
    ecx = memory<u32>(esi + 4);
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::ship::deleteSlot, game::exe::fn::network::SessionMessage55_Destroy + 0x4D);  // _free
at8E14D0:
    ecx = edi + 0x18;
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    enter(c, entry - 0x18, game::exe::fn::other::STL_PointerList_Destroy_008db580, game::exe::fn::network::SessionMessage55_Destroy + 0x6D);  // STL_PointerList_Destroy_008db580
    ecx = wordC;
    memory<u32>(edi) = game::exe::vtable::Message;
    edi = word18;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// 8E1530
s32 SessionMessage_CreateTypes55To62(SessionMessage* self) {
    void* p = as<void>(advance(self, -55));
    switch (s32(addressOf(p))) {
    case 0: {
        auto* allocate2 = as<SessionMessage55>(allocate(52u));
        if (allocate2) return exe::SessionMessage55_Construct(allocate2);
        break;
    }
    case 1: {
        auto* allocate3 = as<SessionMessage56>(allocate(48u));
        if (allocate3) return exe::SessionMessage56_Construct(allocate3);
        break;
    }
    case 2: {
        auto* allocate4 = as<SessionMessage57>(allocate(36u));
        if (allocate4) return exe::SessionMessage57_Construct(allocate4);
        break;
    }
    case 3: {
        auto* allocate5 = as<SessionMessage58>(allocate(36u));
        if (allocate5) return exe::SessionMessage58_Construct(allocate5);
        break;
    }
    case 4: {
        auto* allocate6 = as<SessionMessage59>(allocate(44u));
        if (allocate6) return exe::SessionMessage59_Construct(allocate6);
        break;
    }
    case 5: {
        auto* allocate7 = as<SessionMessage60>(allocate(44u));
        if (allocate7) return exe::SessionMessage60_Construct(allocate7);
        break;
    }
    case 6: {
        auto* allocate8 = as<SessionMessage61>(allocate(44u));
        if (allocate8) return exe::SessionMessage61_Construct(allocate8);
        break;
    }
    case 7: {
        auto* allocate9 = as<SessionMessage62>(allocate(44u));
        if (allocate9) return exe::SessionMessage62_Construct(allocate9);
        break;
    }
    }
    return 0;
}

// 8E1930
// to be polished: plain form, because: plain form asked for
void enter_8E1930(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word54 = memory<u32>(entry - 0x54);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_SessionMessage55_Read;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebx;
    ebx = arg1;
    word2C = ebp;
    word30 = esi;
    word34 = edi;
    edi = ecx;
    word38 = 8;
    eax = edi + 0x10;
    ebx += 4;
    word3C = eax;
    ecx = ebx;
    word20 = edi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, game::exe::fn::network::BSP_SessionMessage55_Read + 0x36);  // BitCursor_ReadUnsignedByte
    word38 = 8;
    ecx = entry + 4;
    word3C = ecx;
    ecx = ebx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, game::exe::fn::network::BSP_SessionMessage55_Read + 0x44);  // BitCursor_ReadUnsignedDword
    edx = arg1;
    edi += 0x18u;
    word38 = 0;
    word3C = edx;
    ecx = edi;
    enter(c, entry - 0x3C, game::exe::fn::other::STL_PointerList_Resize_008e0ec0, game::exe::fn::network::BSP_SessionMessage55_Read + 0x55);  // STL_PointerList_Resize_008e0ec0
    eax = memory<u32>(edi + 4);
    ebp = memory<u32>(eax);
    word10 = ebp;
    edi = edi;
at8E1990:
    { const u32 left = edi, right = edi, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(edi + 4);
    if (zero) goto at8E199C;
    enter(c, entry - 0x34, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionMessage55_Read + 0x6C);  // LIBCRT_unmatched_00bf6713
at8E199C:
    if (ebp == esi) goto at8E1B79;
    word38 = 0x2Cu;
    enter(c, entry - 0x38, game::exe::fn::crt::newMemory, game::exe::fn::network::BSP_SessionMessage55_Read + 0x7B);  // operator_new_00bf681b
    word1C = eax;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    word4 = esi;
    if (zero) goto at8E19C5;
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::network::BSP_SessionMessage55Entry_Construct, game::exe::fn::network::BSP_SessionMessage55_Read + 0x93);  // SessionMessage55Entry_Construct
    esi = eax;
at8E19C5:
    { const u32 left = ebp, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (!zero) goto at8E19D7;
    enter(c, entry - 0x34, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionMessage55_Read + 0xA7);  // LIBCRT_unmatched_00bf6713
at8E19D7:
    eax = esi + 4;
    word38 = eax;
    ecx = ebx;
    memory<u32>(ebp + 8) = esi;
    word1C = eax;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, game::exe::fn::network::BSP_SessionMessage55_Read + 0xB9);  // BitCursor_ReadOwnedString
    eax = esi + 0xC;
    word38 = eax;
    ecx = ebx;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, game::exe::fn::network::BSP_SessionMessage55_Read + 0xC4);  // BitCursor_ReadOwnedString
    word38 = 2;
    ecx = esi + 0x18;
    word3C = ecx;
    ecx = ebx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, game::exe::fn::network::BSP_SessionMessage55_Read + 0xD1);  // BitCursor_ReadUnsignedDword
    word38 = 2;
    esi += 0x1Cu;
    word3C = esi;
    ecx = ebx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, game::exe::fn::network::BSP_SessionMessage55_Read + 0xDE);  // BitCursor_ReadUnsignedDword
    word38 = 8;
    edx = entry + 4;
    word3C = edx;
    ecx = ebx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, game::exe::fn::network::BSP_SessionMessage55_Read + 0xEC);  // BitCursor_ReadUnsignedDword
    { const u32 left = arg1, right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    word24 = 0;
    if (carry || zero) goto at8E1B5A;
    edi = word20;
    edi += 0x24u;
at8E1A36:
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at8E1A55;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x92492493u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at8E1A55:
    ecx = (entry - 0x50);
    eax += 1;
    word18 = (entry - 0x50);
    memory<u32>(ecx) = 0;
    memory<u32>(ecx + 4) = 0;
    word54 = eax;
    ecx = edi;
    enter(c, entry - 0x54, game::exe::fn::other::STL_Receive28Vector_Resize_008e17c0, game::exe::fn::network::BSP_SessionMessage55_Read + 0x146);  // STL_Receive28Vector_Resize_008e17c0
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at8E1A95;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x92492493u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at8E1A95:
    esi = eax - 1;
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at8E1ABB;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x92492493u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (esi < eax) goto at8E1AC0;
at8E1ABB:
    enter(c, entry - 0x34, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionMessage55_Read + 0x190);  // LIBCRT_unmatched_00bf6713
at8E1AC0:
    ecx = memory<u32>(edi + 4);
    ebp = word1C;
    eax = esi * 8;
    eax -= esi;
    esi = ecx + eax * 4;
    if (esi == ebp) goto at8E1AFD;
    edx = memory<u32>(ebp);
    word38 = 1;
    word3C = edx;
    ecx = esi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionMessage55_Read + 0x1B4);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at8E1AFD;
    eax = memory<u32>(esi);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(esi + 4);
    word38 = eax;
    word3C = ecx;
    word40 = edx;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionMessage55_Read + 0x1CA);  // _memcpy
at8E1AFD:
    ebp = esi + 8;
    word38 = ebp;
    ecx = ebx;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_BitCursor_ReadBoolean, game::exe::fn::network::BSP_SessionMessage55_Read + 0x1D8);  // BitCursor_ReadBoolean
    if (memory<u8>(ebp) == 0) goto at8E1B24;
    word38 = 0xCu;
    eax = esi + 0xA;
    word3C = eax;
    ecx = ebx;
    enter(c, entry - 0x3C, game::exe::fn::reader::bits, game::exe::fn::network::BSP_SessionMessage55_Read + 0x1EB);  // BitCursor_ReadWordBits
    memory<u32>(esi + 0xC) = 0;
    goto at8E1B41;
at8E1B24:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    word38 = 0x20u;
    word3C = ecx;
    part<float>(word3C, 0) = float(fpu.pop());
    word40 = 1;
    word44 = 0;
    word48 = 3;
    esi += 0x10u;
    word4C = esi;
    ecx = ebx;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, game::exe::fn::network::BSP_SessionMessage55_Read + 0x211);  // BitCursor_ReadNumericFloatArray
at8E1B41:
    eax = word24;
    eax += 1;
    { const u32 left = eax, right = arg1, result = u32(left - right); carry = left < right; }
    word24 = eax;
    if (carry) goto at8E1A36;
    ebp = word10;
at8E1B5A:
    edi = word20;
    edi += 0x18u;
    if (ebp != memory<u32>(edi + 4)) goto at8E1B6B;
    enter(c, entry - 0x34, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionMessage55_Read + 0x23B);  // LIBCRT_unmatched_00bf6713
at8E1B6B:
    ecx = memory<u32>(ebp);
    word10 = ecx;
    ebp = ecx;
    goto at8E1990;
at8E1B79:
    ecx = wordC;
    edi = word34;
    esi = word30;
    ebp = word2C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word28;
    c.esp = entry + 8; return;
}

// 8E47E0
void SessionMessage67_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->name.field_0, 4);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->direction);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_24.field_0, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28.field_0, 4);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->position.field_0, 0), 12);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->position.field_0, 2), 12);
}

// 8E4850
void SessionMessage67_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->name, 4);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->direction);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_24, 32);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_28, 4);
    exe::BitCursor_ReadWordBits(bitCursor, &self->position, 12);
    exe::BitCursor_ReadWordBits(bitCursor, advance(&self->position, 2), 12);
}

// 8E48C0
void SessionMessage68_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->name.field_0, 4);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->entries, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->field_24.field_0, 0), 12);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->field_24.field_0, 2), 12);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_28.field_0, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_30.field_0, 3);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_34, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_38.field_0, 4);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->direction.field_0, 0), 12);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->position.field_0, 5);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_3C);
}

// 8E4990
void SessionMessage68_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->name, 4);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_24, 12);
    exe::BitCursor_ReadWordBits(bitCursor, advance(&self->field_24, 2), 12);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_28, 32);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_30, 3);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_34, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_38, 4);
    exe::BitCursor_ReadWordBits(bitCursor, &self->direction, 12);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->position, 5);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_3C);
}

// 8E4A60
void SessionMessage69_Write(SessionMessage69* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    auto* child_1C = self->field_1C.get();
    const s32 value = child_1C ? self->field_20 - s32(addressOf(child_1C)) >> 1 : 0;
    exe::BitCursor_WriteSignedDwordBits(bitCursor, value, 8);
    u32 value2 = 0u;
    for (;;) {
        auto* child_1C2 = self->field_1C.get();
        if (!child_1C2 || value2 >= u32(self->field_20 - s32(addressOf(child_1C2)) >> 1)) return;
        exe::BitCursor_WriteWordBits(bitCursor, self->field_1C.get()[s32(value2)], 12);
        exe::BitCursor_WriteOwnedString(bitCursor, self->field_2C + s32(value2 * 8));
        ++value2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_8E0F40), "auto_network", "function_8E0F40", GAME_MEMBER(function_8E0F40)},
    {EXE_ROW(fn::network::fn_8E0FC0), "auto_network", "function_8E0FC0", GAME_MEMBER(function_8E0FC0)},
    {EXE_ROW(fn::network::SessionMessage55_ConstructObjCreateSnapshot), "auto_network", "SessionMessage55_ConstructObjCreateSnapshot", GAME_MEMBER(SessionMessage55_ConstructObjCreateSnapshot)},
    {EXE_ROW(fn::network::SessionMessage55_Destroy), "auto_network", "SessionMessage55_Destroy", enter_8E1480},
    {EXE_ROW(fn::network::SessionMessage_CreateTypes55To62), "auto_network", "SessionMessage_CreateTypes55To62", GAME_MEMBER(SessionMessage_CreateTypes55To62)},
    {s32(game::exe::fn::network::BSP_SessionMessage55_Read), "auto_network", "SessionMessage55_Read", enter_8E1930},
    {EXE_ROW(fn::network::SessionMessage67_Write), "auto_network", "SessionMessage67_Write", GAME_MEMBER(SessionMessage67_Write)},
    {EXE_ROW(fn::network::SessionMessage67_Read), "auto_network", "SessionMessage67_Read", GAME_MEMBER(SessionMessage67_Read)},
    {EXE_ROW(fn::network::SessionMessage68_Write), "auto_network", "SessionMessage68_Write", GAME_MEMBER(SessionMessage68_Write)},
    {EXE_ROW(fn::network::SessionMessage68_Read), "auto_network", "SessionMessage68_Read", GAME_MEMBER(SessionMessage68_Read)},
    {EXE_ROW(fn::network::SessionMessage69_Write), "auto_network", "SessionMessage69_Write", GAME_MEMBER(SessionMessage69_Write)},
};
extern "C" const x32::Fn k3a_008E0F40 = GAME_MEMBER(function_8E0F40); extern "C" void k3_008E0F40(x32::Cpu& c) { k3a_008E0F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0FC0 = GAME_MEMBER(function_8E0FC0); extern "C" void k3_008E0FC0(x32::Cpu& c) { k3a_008E0FC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
