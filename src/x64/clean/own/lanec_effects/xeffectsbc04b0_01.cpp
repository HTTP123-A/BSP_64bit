// xeffectsbc04b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbc04b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffectsbc04b0 {
namespace {
// BC04B0
s32 NativeTaggedBCBD_ReturnZero() {
    return 0;
}

// BC7AA0
float CloudPuff_GetSortKey(CloudPuff* self) {
    return self->field_34;
}

// BC94D0
s32 function_BC94D0(s32 value, s32* to, s32 arg1, s32 arg2) {
    struct { Object_2 part; u8 rest[12]; } local_{};
    Object_2& local = local_.part;
    local.field_0 = arg1;
    const s32 to2 = *to;
    local.field_4 = arg2;
    local.field_C = value;
    local.field_10 = to2;
    local.field_20 = 0;
    local.field_24 = 0;
    const s32 result = exe::function_BC9770(&local, kText__1_2_1, 56);
    if (result != 0) return result;
    const s32 result2 = exe::function_BC9890(&local, result + 4);
    if (result2 == 1) {
        *to = local.field_14;
        const s32 result3 = exe::function_BCACB0(&local);
        return result3;
    }
    exe::function_BCACB0(&local);
    if (result2 != 2 && (result2 != -5 || local.field_4 != 0)) return result2;
    return -3;
}

// BC9650
s32 inflateReset(Object_2* self) {
    if (self) {
        auto* child_1C = self->field_1C.get();
        if (child_1C) {
            child_1C->field_18 = 0;
            self->field_14 = 0;
            self->field_8 = 0;
            self->field_18 = 0;
            void* p = &child_1C->field_528;
            child_1C->field_0 = 0;
            child_1C->field_4 = 0;
            child_1C->field_C = 0;
            child_1C->field_20 = 0;
            child_1C->field_24 = 0;
            child_1C->field_30 = 0;
            child_1C->field_34 = 0;
            child_1C->field_64.address = addressOf(p);
            child_1C->field_48.address = addressOf(p);
            child_1C->field_44.address = addressOf(p);
            return 0;
        }
    }
    return -2;
}

// BC96A0
s32 inflateInit2(Object_2* self, s32 extra, u8* to, s32 arg2) {
    if (!to || *to != 49 || arg2 != 56) return -6;
    if (!self) return -2;
    self->field_18 = 0;
    if (self->field_20 == 0) {
        self->field_20 = kFunction_BCCDA0;
        self->field_28 = 0;
    }
    if (self->field_24 == 0) self->field_24 = kFunction_BCCDC0;
    auto* result = callRegisters<Object_3*>(u32(self->field_20), self->field_28, 1, {7080});
    if (!result) return -4;
    self->field_1C.address = addressOf(result);
    if (extra >= 0) {
        result->field_8 = (extra >> 4) + 1;
        if (extra < 48) extra &= 0xFu;
    }
    else {
        result->field_8 = 0;
        extra = -extra;
    }
    if (u32(extra - 8) > 7u) {
        callRegisters(u32(self->field_24), self->field_28, result);
        self->field_1C.address = 0;
        return -2;
    }
    result->field_1C = extra;
    result->field_2C = 0;
    return exe::inflateReset(self);
}

// BC9770
s32 function_BC9770(Object_2* self, u8* to, s32 arg1) {
    return exe::inflateInit2(self, 15, to, arg1);
}

// BC97B0
s32 function_BC97B0(s32 extra, Object_4* object) {
    auto* child_1C = object->field_1C.get();
    if (child_1C->field_2C == 0) {
        const s32 result = callRegisters<s32>(u32(object->field_20), object->field_28, 1u << s32(child_1C->field_1C & 0x1Fu), {1});     // zalloc(opaque, 1 << wbits, 1): items in edx (was 0 -> malloc(0), the inflate window overran the heap)
        child_1C->field_2C = result;
        if (result == 0) return 1;
    }
    if (child_1C->field_20 == 0u) {
        child_1C->field_28 = 0u;
        child_1C->field_24 = 0u;
        child_1C->field_20 = 1u << s32(child_1C->field_1C & 0x1Fu);
    }
    const u32 value = extra - object->field_10;
    const u32 value_20 = child_1C->field_20;
    const s32 value_C = object->field_C;
    const s32 value_2C = child_1C->field_2C;
    if (value >= value_20) {
        std::memcpy(pointer<void>(value_2C), pointer<void>(value_C - s32(value_20)), value_20);
        child_1C->field_28 = 0u;
        child_1C->field_24 = child_1C->field_20;
        return 0;
    }
    const u32 value2 = value_20 - child_1C->field_28;
    const u32 value3 = value2 > value ? value : value2;
    std::memcpy(pointer<void>(value_2C + s32(child_1C->field_28)), pointer<void>(value_C - s32(value)), value3);
    const u32 value4 = value - value3;
    if (value != value3) {
        std::memcpy(pointer<void>(child_1C->field_2C), pointer<void>(object->field_C - s32(value4)), value4);
        child_1C->field_28 = value4;
        child_1C->field_24 = child_1C->field_20;
        return 0;
    }
    child_1C->field_28 += value3;
    const u32 value_202 = child_1C->field_20;
    if (child_1C->field_28 == value_202) child_1C->field_28 = 0u;
    const u32 value_24 = child_1C->field_24;
    if (value_24 < value_202) child_1C->field_24 = value_24 + value3;
    return 0;
}

// BCACB0
s32 function_BCACB0(Object_2* self) {
    if (self) {
        auto* child_1C = self->field_1C.get();
        if (child_1C) {
            const s32 value_24 = self->field_24;
            if (value_24 != 0) {
                if (child_1C->field_2C != 0) callRegisters(u32(value_24), self->field_28, child_1C->field_2C);       // zfree(opaque, window): the block in edx
                callRegisters(u32(self->field_24), self->field_28, self->field_1C);
                self->field_1C.address = 0;
                return 0;
            }
        }
    }
    return -2;
}

// BCCDD0
// to be polished: plain form, because: flow without a simple shape
void enter_BCCDD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54);
    eax = memory<u32>(ecx + 0x1C);
    word48 = ebx;
    ebx = memory<u32>(eax + 0x30);
    word4C = ebp;
    ebp = memory<u32>(ecx);
    word50 = esi;
    esi = memory<u32>(ecx + 4);
    ebp -= 1;
    word34 = ecx;
    esi = esi + ebp - 5;
    word3C = esi;
    esi = memory<u32>(ecx + 0xC);
    ecx = memory<u32>(ecx + 0x10);
    word54 = edi;
    edi = ecx;
    edi -= edx;
    edx = memory<u32>(eax + 0x20);
    esi -= 1;
    ecx = ecx + esi - 0x101;
    word20 = ecx;
    ecx = memory<u32>(eax + 0x24);
    word24 = edx;
    edx = memory<u32>(eax + 0x28);
    word10 = ecx;
    ecx = memory<u32>(eax + 0x2C);
    word8 = edx;
    edx = memory<u32>(eax + 0x44);
    wordC = ecx;
    ecx = memory<u32>(eax + 0x48);
    word2C = edx;
    edi += esi;
    word28 = ecx;
    ecx = memory<u32>(eax + 0x4C);
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(eax + 0x50);
    word38 = eax;
    word14 = edi;
    edi = memory<u32>(eax + 0x34);
    word30 = 1;
    eax = word30;
    eax = eax << (ecx & 31);
    edx -= 1;
    word40 = ebp;
    word4 = edx;
    eax -= 1;
    word1C = eax;
    ecx = ecx;
atBCCE70:
    if (edi >= 0xFu) goto atBCCE99;
    eax = memory<u8>(ebp + 1);
    ebp += 1;
    ecx = edi;
    eax = eax << (ecx & 31);
    ebp += 1;
    edi += 8;
    ecx = edi;
    ebx += eax;
    eax = memory<u8>(ebp);
    eax = eax << (ecx & 31);
    word40 = ebp;
    ebx += eax;
    edi += 8;
atBCCE99:
    ecx = word2C;
    edx &= ebx;
    eax = memory<u32>(ecx + edx * 4);
    edx = eax;
    edx = edx >> 8;
    ecx = u8(edx);
    edx = u8(eax);
    ebx = ebx >> (ecx & 31);
    edi -= ecx;
    if (edx == 0) goto atBCCEF8;
atBCCEB5:
    if ((u8(edx) & 0x10u) != 0) goto atBCCF05;
    if ((u8(edx) & 0x40u) != 0) goto atBCD20A;
    ecx = 1;
    word30 = ecx;
    ecx = edx;
    edx = word30;
    edx = edx << (ecx & 31);
    eax = eax >> 16;
    edx -= 1;
    edx &= ebx;
    edx += eax;
    eax = word2C;
    eax = memory<u32>(eax + edx * 4);
    ecx = eax;
    ecx = ecx >> 8;
    ecx = u8(ecx);
    edx = u8(eax);
    ebx = ebx >> (ecx & 31);
    edi -= ecx;
    if (edx != 0) goto atBCCEB5;
atBCCEF8:
    esi += 1;
    eax = eax >> 16;
    memory<u8>(esi) = u8(u8(eax));
    goto atBCD165;
atBCCF05:
    eax = eax >> 16;
    { const u32 result = u32(edx & 0xFu); edx = result; zero = result == 0; }
    word44 = eax;
    if (zero) goto atBCCF3F;
    if (edi >= edx) goto atBCCF29;
    eax = memory<u8>(ebp + 1);
    ebp += 1;
    ecx = edi;
    eax = eax << (ecx & 31);
    word40 = ebp;
    ebx += eax;
    edi += 8;
atBCCF29:
    ecx = edx;
    eax = 1;
    eax = eax << (ecx & 31);
    eax -= 1;
    eax &= ebx;
    word44 += eax;
    ebx = ebx >> (ecx & 31);
    edi -= edx;
atBCCF3F:
    if (edi >= 0xFu) goto atBCCF68;
    edx = memory<u8>(ebp + 1);
    ebp += 1;
    eax = memory<u8>(ebp + 1);
    ecx = edi;
    ebp += 1;
    edx = edx << (ecx & 31);
    edi += 8;
    ecx = edi;
    eax = eax << (ecx & 31);
    ebx += edx;
    word40 = ebp;
    ebx += eax;
    edi += 8;
atBCCF68:
    ecx = word1C;
    edx = word28;
    ecx &= ebx;
    edx = memory<u32>(edx + ecx * 4);
    eax = edx;
    eax = eax >> 8;
    ecx = u8(eax);
    eax = u8(edx);
    ebx = ebx >> (ecx & 31);
    edi -= ecx;
    { const u8 result = u8(u8(eax) & 0x10u); zero = result == 0; }
    word30 = edx;
    if (!zero) goto atBCCFCB;
atBCCF90:
    if ((u8(eax) & 0x40u) != 0) goto atBCD1FD;
    ecx = eax;
    eax = part<u16>(word30, 2);
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = word28;
    edx -= 1;
    edx &= ebx;
    edx += eax;
    edx = memory<u32>(ecx + edx * 4);
    eax = edx;
    eax = eax >> 8;
    ecx = u8(eax);
    eax = u8(edx);
    ebx = ebx >> (ecx & 31);
    edi -= ecx;
    { const u8 result = u8(u8(eax) & 0x10u); zero = result == 0; }
    word30 = edx;
    if (zero) goto atBCCF90;
atBCCFCB:
    edx = edx >> 16;
    eax &= 0xFu;
    { const u32 left = edi, right = eax, result = u32(left - right); carry = left < right; }
    word30 = edx;
    if (!carry) goto atBCD005;
    edx = memory<u8>(ebp + 1);
    ebp += 1;
    ecx = edi;
    edx = edx << (ecx & 31);
    edi += 8;
    word40 = ebp;
    ebx += edx;
    if (edi >= eax) goto atBCD005;
    edx = memory<u8>(ebp + 1);
    ebp += 1;
    ecx = edi;
    edx = edx << (ecx & 31);
    word40 = ebp;
    ebx += edx;
    edi += 8;
atBCD005:
    ecx = 1;
    edx = ecx;
    ecx = eax;
    edx = edx << (ecx & 31);
    edi -= eax;
    edx -= 1;
    edx &= ebx;
    ecx = edx;
    edx = word30;
    edx += ecx;
    ecx = eax;
    eax = esi;
    eax -= word14;
    ebx = ebx >> (ecx & 31);
    { const u32 left = edx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = edx;
    if (carry || zero) goto atBCD184;
    ebp = edx;
    ebp -= eax;
    if (ebp > word10) goto atBCD1E2;
    ecx = wordC;
    eax = word8;
    ecx += 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    word18 = ecx;
    if (!zero) goto atBCD082;
    eax = word24;
    eax -= ebp;
    ecx += eax;
    if (ebp >= word44) goto atBCD0FA;
    word44 -= ebp;
atBCD070:
    setLow(eax, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    { const u32 left = ebp, right = 1, result = u32(left - right); ebp = result; zero = result == 0; }
    memory<u8>(esi) = u8(u8(eax));
    if (!zero) goto atBCD070;
    goto atBCD0F6;
atBCD082:
    if (eax >= ebp) goto atBCD0D8;
    edx = eax;
    edx -= ebp;
    edx += word24;
    ebp -= eax;
    ecx += edx;
    if (ebp >= word44) goto atBCD0FA;
    word44 -= ebp;
atBCD0A0:
    setLow(edx, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    { const u32 left = ebp, right = 1, result = u32(left - right); ebp = result; zero = result == 0; }
    memory<u8>(esi) = u8(u8(edx));
    if (!zero) goto atBCD0A0;
    { const u32 left = eax, right = word44, result = u32(left - right); carry = left < right; }
    ecx = word18;
    if (!carry) goto atBCD0FA;
    word44 -= eax;
    ebp = eax;
atBCD0C0:
    setLow(eax, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    { const u32 left = ebp, right = 1, result = u32(left - right); ebp = result; zero = result == 0; }
    memory<u8>(esi) = u8(u8(eax));
    if (!zero) goto atBCD0C0;
    ecx = esi;
    ecx -= word30;
    goto atBCD0FA;
atBCD0D8:
    eax -= ebp;
    ecx += eax;
    if (ebp >= word44) goto atBCD0FA;
    word44 -= ebp;
atBCD0E6:
    setLow(eax, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    { const u32 left = ebp, right = 1, result = u32(left - right); ebp = result; zero = result == 0; }
    memory<u8>(esi) = u8(u8(eax));
    if (!zero) goto atBCD0E6;
atBCD0F6:
    ecx = esi;
    ecx -= edx;
atBCD0FA:
    eax = word44;
    if (eax <= 2) goto atBCD141;
    edx = eax - 3;
    eax = 0xAAAAAAABu;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); }
    ebp = edx;
    ebp = ebp >> 1;
    ebp += 1;
atBCD114:
    eax = memory<u8>(ecx + 1);
    word44 -= 3;
    ecx += 1;
    esi += 1;
    memory<u8>(esi) = u8(u8(eax));
    setLow(edx, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    memory<u8>(esi) = u8(u8(edx));
    eax = memory<u8>(ecx + 1);
    ecx += 1;
    esi += 1;
    { const u32 left = ebp, right = 1, result = u32(left - right); ebp = result; zero = result == 0; }
    memory<u8>(esi) = u8(u8(eax));
    if (!zero) goto atBCD114;
atBCD141:
    ebp = word44;
    if (ebp == 0) goto atBCD161;
    setLow(edx, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    { const u32 left = ebp, right = 1, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(esi) = u8(u8(edx));
    if (carry || zero) goto atBCD161;
    setLow(eax, memory<u8>(ecx + 1));
    esi += 1;
    memory<u8>(esi) = u8(u8(eax));
atBCD161:
    ebp = word40;
atBCD165:
    edx = word3C;
    if (ebp >= edx) goto atBCD234;
    if (esi >= word20) goto atBCD234;
    edx = word4;
    goto atBCCE70;
atBCD184:
    eax = esi;
    eax -= edx;
    goto atBCD190;
atBCD190:
    ecx = memory<u8>(eax + 1);
    eax += 1;
    memory<u8>(esi + 1) = u8(u8(ecx));
    setLow(edx, memory<u8>(eax + 1));
    esi += 1;
    eax += 1;
    esi += 1;
    memory<u8>(esi) = u8(u8(edx));
    ecx = memory<u8>(eax + 1);
    eax += 1;
    esi += 1;
    memory<u8>(esi) = u8(u8(ecx));
    ecx = word44;
    ecx -= 3;
    { const u32 left = ecx, right = 2, result = u32(left - right); carry = left < right; zero = result == 0; }
    word44 = ecx;
    if (!carry && !zero) goto atBCD190;
    if (ecx == 0) goto atBCD165;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    esi += 1;
    { const u32 left = ecx, right = 1, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(esi) = u8(u8(edx));
    if (carry || zero) goto atBCD165;
    setLow(eax, memory<u8>(eax + 1));
    esi += 1;
    memory<u8>(esi) = u8(u8(eax));
    goto atBCD165;
atBCD1E2:
    ecx = word34;
    edx = word38;
    ebp = word40;
    memory<u32>(ecx + 0x18) = game::exe::var::text::invalid_distance_too_far_back;  // "invalid distance too far back"
    memory<u32>(edx) = 0x1Bu;
    goto atBCD230;
atBCD1FD:
    eax = word34;
    memory<u32>(eax + 0x18) = game::exe::var::text::invalid_distance_code;  // "invalid distance code"
    goto atBCD226;
atBCD20A:
    if ((u8(edx) & 0x20u) == 0) goto atBCD21B;
    edx = word38;
    memory<u32>(edx) = 0xBu;
    goto atBCD230;
atBCD21B:
    eax = word34;
    memory<u32>(eax + 0x18) = game::exe::var::text::invalid_literal_length_code;  // "invalid literal/length code"
atBCD226:
    ecx = word38;
    memory<u32>(ecx) = 0x1Bu;
atBCD230:
    edx = word3C;
atBCD234:
    eax = edi;
    eax = eax >> 3;
    ebp -= eax;
    eax += eax;
    eax += eax;
    eax += eax;
    edi -= eax;
    ecx = edi;
    eax = 1;
    eax = eax << (ecx & 31);
    ecx = word34;
    edx -= ebp;
    edx += 5;
    eax -= 1;
    ebx &= eax;
    eax = ebp + 1;
    memory<u32>(ecx) = eax;
    eax = esi + 1;
    memory<u32>(ecx + 0xC) = eax;
    eax = word20;
    eax -= esi;
    eax += 0x101u;
    memory<u32>(ecx + 0x10) = eax;
    eax = word38;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(eax + 0x34) = edi;
    edi = word54;
    esi = word50;
    ebp = word4C;
    memory<u32>(eax + 0x30) = ebx;
    ebx = word48;
    c.esp = entry + 4; return;
}

// BD1800
void owner_default_slot1() {

}

// BD1810
void owner_default_slot2() {

}

// ---- functions whose arguments come in registers
void enter_BC97B0(Cpu& c) { enterPrivate(c, 0, [&] { return function_BC97B0(incoming<s32>(c.eax), incoming<Object_4*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::NativeTaggedBCBD_ReturnZero), "lanec_effects", "NativeTaggedBCBD_ReturnZero", GAME_STDCALL(NativeTaggedBCBD_ReturnZero)},
    {EXE_ROW(fn::ocean::BSP_CloudPuff_GetSortKey), "lanec_effects", "CloudPuff_GetSortKey", GAME_MEMBER(CloudPuff_GetSortKey)},
    {EXE_ROW(fn::mission::unpack), "lanec_effects", "function_BC94D0", GAME_REGISTERS(function_BC94D0)},
    {EXE_ROW(fn::scene::inflateReset), "lanec_effects", "inflateReset", GAME_MEMBER(inflateReset)},
    {EXE_ROW(fn::scene::inflateInit2), "lanec_effects", "inflateInit2", GAME_REGISTERS(inflateInit2)},
    {EXE_ROW(fn::script::fn_BC9770), "lanec_effects", "function_BC9770", GAME_REGISTERS(function_BC9770)},
    {s32(game::exe::fn::scene::fn_BC97B0), "lanec_effects", "function_BC97B0", enter_BC97B0},
    {EXE_ROW(fn::scene::fn_BCACB0), "lanec_effects", "function_BCACB0", GAME_MEMBER(function_BCACB0)},
    {s32(game::exe::fn::scene::fn_BCCDD0), "lanec_effects", "sub_BCCDD0", enter_BCCDD0},
    {EXE_ROW(fn::effects::owner_default_slot1), "lanec_effects", "owner_default_slot1", GAME_STDCALL(owner_default_slot1)},
    {EXE_ROW(fn::effects::owner_default_slot2), "lanec_effects", "owner_default_slot2", GAME_STDCALL(owner_default_slot2)},
};
extern "C" const x32::Fn k3a_00BC7AA0 = GAME_MEMBER(CloudPuff_GetSortKey); extern "C" void k3_00BC7AA0(x32::Cpu& c) { k3a_00BC7AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC9650 = GAME_MEMBER(inflateReset); extern "C" void k3_00BC9650(x32::Cpu& c) { k3a_00BC9650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC96A0 = GAME_REGISTERS(inflateInit2); extern "C" void k3_00BC96A0(x32::Cpu& c) { k3a_00BC96A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC9770 = GAME_REGISTERS(function_BC9770); extern "C" void k3_00BC9770(x32::Cpu& c) { k3a_00BC9770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCACB0 = GAME_MEMBER(function_BCACB0); extern "C" void k3_00BCACB0(x32::Cpu& c) { k3a_00BCACB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
