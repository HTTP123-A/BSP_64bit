// xcamera_and_input6aa640t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input6aa640t_calls.h"
#include "../auto/plain_support.h"

namespace game::xcamera_and_input6aa640t {
namespace {
// 6AA640
// to be polished: plain form, because: plain form asked for
void enter_6AA640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC7F9F8u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x8Cu;
    push(c, ebx);
    push(c, ebp);
    ebx = ecx;
    { const u8 left = memory<u8>(ebx + 0x50), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, esi);
    push(c, edi);
    memory<u32>(esp + 0x54) = ebx;
    if (!zero) goto at6AAC2E;
    if (memory<u8>(ebx + 5) == 0) goto at6AAC2E;
    enter(c, esp, 0x4BEC00u, 0x6AA684u);  // InputManager_GetSingleton
    push(c, 0x128u);
    ecx = eax;
    memory<u32>(esp + 0x34) = eax;
    enter(c, esp, 0xA92260u, 0x6AA694u);  // InputManager_IsActionRegistered
    if (u8(eax) == 0) goto at6AAC2E;
    eax = memory<u32>(ebx + 0xC);
    esi = memory<u32>(eax);
    edi = ebx + 8;
    memory<u32>(esp + 0x5C) = esi;
    memory<u32>(esp + 0x58) = edi;
    esp = esp;
at6AA6B0:
    { const u32 result = u32(edi); zero = result == 0; }
    eax = ebx + 8;
    ebx = memory<u32>(eax + 4);
    if (zero) goto at6AA6BE;
    if (edi == eax) goto at6AA6C3;
at6AA6BE:
    enter(c, esp, 0xBF6713u, 0x6AA6C3u);  // LIBCRT_unmatched_00bf6713
at6AA6C3:
    if (esi == ebx) goto at6AAC2E;
    if (edi != 0) goto at6AA6D4;
    enter(c, esp, 0xBF6713u, 0x6AA6D4u);  // LIBCRT_unmatched_00bf6713
at6AA6D4:
    if (esi != memory<u32>(edi + 4)) goto at6AA6DE;
    enter(c, esp, 0xBF6713u, 0x6AA6DEu);  // LIBCRT_unmatched_00bf6713
at6AA6DE:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    eax = esi + 0xC;
    memory<u32>(esp + 0x68) = eax;
    if (!zero) goto at6AA6EF;
    enter(c, esp, 0xBF6713u, 0x6AA6EFu);  // LIBCRT_unmatched_00bf6713
at6AA6EF:
    ebp = esi + 0x14;
    ecx = ebp + 0x50;
    push(c, ecx);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, 0x55B400u, 0x6AA703u);  // STL_IntScalarTreeMap_CopyConstruct_N20_0055B400
    eax = memory<u32>(ebp + 0x1C);
    edi = memory<u32>(eax);
    esi = ebp + 0x18;
    memory<u32>(esp + 0xA4) = 0;
    memory<u32>(esp + 0x64) = edi;
    memory<u32>(esp + 0x60) = esi;
    edi = edi;
at6AA720:
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(ebp + 0x1C);
    eax = ebp + 0x18;
    if (zero) goto at6AA72E;
    if (esi == eax) goto at6AA733;
at6AA72E:
    enter(c, esp, 0xBF6713u, 0x6AA733u);  // LIBCRT_unmatched_00bf6713
at6AA733:
    if (edi == ebx) goto at6AA89E;
    if (esi != 0) goto at6AA744;
    enter(c, esp, 0xBF6713u, 0x6AA744u);  // LIBCRT_unmatched_00bf6713
at6AA744:
    if (edi != memory<u32>(esi + 4)) goto at6AA74E;
    enter(c, esp, 0xBF6713u, 0x6AA74Eu);  // LIBCRT_unmatched_00bf6713
at6AA74E:
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    ebx = edi + 0xC;
    if (!zero) goto at6AA75B;
    enter(c, esp, 0xBF6713u, 0x6AA75Bu);  // LIBCRT_unmatched_00bf6713
at6AA75B:
    push(c, ebx);
    ecx = ebp + 0x24;
    enter(c, esp, 0x444BE0u, 0x6AA764u);  // WeatherFloatMap_LookupOrInsert
    memory<u32>(esp + 0x1C) = eax;
    eax = memory<u32>(edi + 0x14);
    if (eax != 0) goto at6AA775;
    memory<u32>(esp + 0x2C) = eax;
    goto at6AA79B;
at6AA775:
    if (eax == 1) goto at6AA793;
    if (eax == 3) goto at6AA793;
    if (eax == 2) goto at6AA789;
    if (eax != 4) goto at6AA79B;
at6AA789:
    memory<u32>(esp + 0x2C) = 2;
    goto at6AA79B;
at6AA793:
    memory<u32>(esp + 0x2C) = 1;
at6AA79B:
    esi = 0;
    memory<u32>(esp + 0x10) = esi;
at6AA7A1:
    ecx = memory<u32>(edi + 0x1C);
    if (ecx == 0) goto at6AA888;
    eax = memory<u32>(edi + 0x20);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at6AA888;
    if (ecx == 0) goto at6AA7CC;
    eax = memory<u32>(edi + 0x20);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at6AA7D1;
at6AA7CC:
    enter(c, esp, 0xBF6713u, 0x6AA7D1u);  // LIBCRT_unmatched_00bf6713
at6AA7D1:
    edx = memory<u32>(edi + 0x1C);
    eax = memory<u32>(edx + esi * 4);
    ecx = esp + 0x2C;
    push(c, ecx);
    edx = esp + 0x1C;
    push(c, edx);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, 0x6A5AA0u, 0x6AA7EEu);  // STL_IntScalarTreeMap_Index_N20_006A5AA0
    ecx = eax;
    enter(c, esp, 0x6A1560u, 0x6AA7F5u);  // STL_Tree_MapIndex_IntKey_N18A_006a1560
    ebx = eax;
    { const u32 bits = memory<u32>(ebx); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(0xD7A218u); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at6AA814;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebx) = x0.u[0];
at6AA814:
    eax = memory<u32>(esp + 0x1C);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] >= memory<float>(0xD7A24Cu)) goto at6AA86C;
    { const u32 bits = memory<u32>(0xD7A260u); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] >= x0.f[0]) goto at6AA86C;
    esi = memory<u32>(esp + 0x20);
    ecx = memory<u32>(esi + 0x7C);
    esi += 0x78u;
    edx = esp + 0x18;
    push(c, edx);
    eax = esp + 0x78;
    memory<u32>(esp + 0x74) = ecx;
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x546840u, 0x6AA851u);  // STL_IntSet_Find_N14_00546840
    ebp = eax;
    eax = memory<u32>(ebp);
    if (eax == 0) goto at6AA85E;
    if (eax == esi) goto at6AA863;
at6AA85E:
    enter(c, esp, 0xBF6713u, 0x6AA863u);  // LIBCRT_unmatched_00bf6713
at6AA863:
    ecx = memory<u32>(esp + 0x70);
    if (memory<u32>(ebp + 4) != ecx) goto at6AA876;
at6AA86C:
    edx = memory<u32>(esp + 0x1C);
    fpu.push(memory<float>(edx));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx));
    memory<float>(ebx) = float(fpu.pop());
at6AA876:
    memory<u32>(esp + 0x10) += 1;
    esi = memory<u32>(esp + 0x10);
    ebp = memory<u32>(esp + 0x20);
    goto at6AA7A1;
at6AA888:
    ecx = esp + 0x60;
    enter(c, esp, 0x552770u, 0x6AA891u);  // STL_SensitivityIterator_Next_00552770
    edi = memory<u32>(esp + 0x64);
    esi = memory<u32>(esp + 0x60);
    goto at6AA720;
at6AA89E:
    ecx = memory<u32>(esp + 0x20);
    eax = memory<u32>(ecx + 4);
    ebp = memory<u32>(eax);
    ebx = ecx;
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0x34) = ebx;
at6AA8B1:
    esi = memory<u32>(ecx + 4);
    edi = 0;
    if (ebx == edi) goto at6AA8BE;
    if (ebx == ecx) goto at6AA8C3;
at6AA8BE:
    enter(c, esp, 0xBF6713u, 0x6AA8C3u);  // LIBCRT_unmatched_00bf6713
at6AA8C3:
    if (ebp == esi) goto at6AABD5;
    if (ebx != edi) goto at6AA8D4;
    enter(c, esp, 0xBF6713u, 0x6AA8D4u);  // LIBCRT_unmatched_00bf6713
at6AA8D4:
    if (ebp != memory<u32>(ebx + 4)) goto at6AA8DE;
    enter(c, esp, 0xBF6713u, 0x6AA8DEu);  // LIBCRT_unmatched_00bf6713
at6AA8DE:
    ecx = memory<u32>(esp + 0x54);
    eax = ebp + 0xC;
    push(c, eax);
    eax = memory<u32>(esp + 0x6C);
    push(c, eax);
    enter(c, esp, 0x6AA090u, 0x6AA8F0u);  // InputSettings_UseAlternateAxisSlots
    memory<u8>(esp + 0x17) = u8(u8(eax));
    memory<u32>(esp + 0x10) = edi;
    memory<u32>(esp + 0x18) = edi;
    esp = esp;
at6AA900:
    ecx = memory<u32>(esp + 0x20);
    eax = ebp + 0xC;
    push(c, eax);
    ecx += 0xCu;
    enter(c, esp, 0x6A45C0u, 0x6AA910u);  // STL_DescriptorVectorMap_Index_N28_006A45C0
    esi = eax;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at6AA935;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (memory<u32>(esp + 0x10) < eax) goto at6AA93A;
at6AA935:
    enter(c, esp, 0xBF6713u, 0x6AA93Au);  // LIBCRT_unmatched_00bf6713
at6AA93A:
    esi = memory<u32>(esi + 4);
    esi += memory<u32>(esp + 0x18);
    edi = 0;
    memory<u32>(esp + 0x1C) = edi;
at6AA947:
    if (ebp != memory<u32>(ebx + 4)) goto at6AA951;
    enter(c, esp, 0xBF6713u, 0x6AA951u);  // LIBCRT_unmatched_00bf6713
at6AA951:
    ecx = memory<u32>(ebp + 0x18);
    if (ecx == 0) goto at6AABA2;
    eax = memory<u32>(ebp + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at6AABA2;
    if (ebp != memory<u32>(ebx + 4)) goto at6AA976;
    enter(c, esp, 0xBF6713u, 0x6AA976u);  // LIBCRT_unmatched_00bf6713
at6AA976:
    ecx = memory<u32>(ebp + 0x18);
    if (ecx == 0) goto at6AA989;
    eax = memory<u32>(ebp + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at6AA98E;
at6AA989:
    enter(c, esp, 0xBF6713u, 0x6AA98Eu);  // LIBCRT_unmatched_00bf6713
at6AA98E:
    ecx = memory<u32>(ebp + 0x18);
    ebx = memory<u32>(ecx + edi * 4);
    push(c, esi);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x6A5AA0u, 0x6AA9A7u);  // STL_IntScalarTreeMap_Index_N20_006A5AA0
    ecx = eax;
    enter(c, esp, 0x6A1560u, 0x6AA9AEu);  // STL_Tree_MapIndex_IntKey_N18A_006a1560
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(0xD7A218u); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<u32>(esp + 0x28) = x0.u[0];
    if (parity) goto at6AA9D3;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x0.u[0];
at6AA9D3:
    ecx = memory<u32>(esp + 0x20);
    eax = ebp + 0xC;
    push(c, eax);
    ecx += 0x6Cu;
    enter(c, esp, 0x6A4CA0u, 0x6AA9E3u);  // STL_BitVectorMap_Index_N2C_006A4CA0
    edi = eax;
    eax = memory<u32>(edi + 8);
    { const u32 left = eax, right = memory<u32>(edi + 0xC), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x24) = eax;
    if (carry || zero) goto at6AA9F6;
    enter(c, esp, 0xBF6713u, 0x6AA9F6u);  // LIBCRT_unmatched_00bf6713
at6AA9F6:
    if (edi != 0) goto at6AA9FF;
    enter(c, esp, 0xBF6713u, 0x6AA9FFu);  // LIBCRT_unmatched_00bf6713
at6AA9FF:
    { const u32 result = u32(edi); zero = result == 0; }
    eax = memory<u32>(esp + 0x24);
    memory<u32>(esp + 0x4C) = eax;
    memory<u32>(esp + 0x50) = 0;
    if (!zero) goto at6AAA18;
    enter(c, esp, 0xBF6713u, 0x6AAA18u);  // LIBCRT_unmatched_00bf6713
at6AAA18:
    ecx = memory<u32>(esp + 0x10);
    push(c, ecx);
    ecx = esp + 0x4C;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, 0x48D3B0u, 0x6AAA2Au);  // STL_BitIterator_Advance_0048D3B0
    edi = memory<u32>(esp + 0x48);
    if (edi != 0) goto at6AAA3E;
    enter(c, esp, 0xBF6713u, 0x6AAA37u);  // LIBCRT_unmatched_00bf6713
    enter(c, esp, 0xBF6713u, 0x6AAA3Cu);  // LIBCRT_unmatched_00bf6713
    goto at6AAA45;
at6AAA3E:
    if (memory<u32>(esp + 0x4C) != 0) goto at6AAA4A;
at6AAA45:
    enter(c, esp, 0xBF6713u, 0x6AAA4Au);  // LIBCRT_unmatched_00bf6713
at6AAA4A:
    eax = memory<u32>(edi + 8);
    { const u32 left = eax, right = memory<u32>(edi + 0xC), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x24) = eax;
    if (carry || zero) goto at6AAA5F;
    enter(c, esp, 0xBF6713u, 0x6AAA5Bu);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x24);
at6AAA5F:
    edx = memory<u32>(esp + 0x4C);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
    edx = edx << 5;
    edx += memory<u32>(esp + 0x50);
    if (edx < memory<u32>(edi)) goto at6AAA78;
    enter(c, esp, 0xBF6713u, 0x6AAA78u);  // LIBCRT_unmatched_00bf6713
at6AAA78:
    ecx = memory<u32>(esp + 0x50);
    eax = 1;
    eax = eax << (ecx & 31);
    ecx = memory<u32>(esp + 0x4C);
    if ((memory<u32>(ecx) & eax) == 0) goto at6AAA99;
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A250u));
    memory<float>(esp + 0x28) = float(fpu.pop());
at6AAA99:
    if (memory<u8>(esp + 0x17) != 0) goto at6AAAEA;
    edx = memory<u32>(esi);
    fpu.push(memory<float>(esp + 0x28));
    ecx = memory<u32>(esi + 4);
    esp -= 0x18u;
    eax = esp;
    memory<float>(esp + 0x14) = float(fpu.pop());
    memory<u32>(eax) = edx;
    edx = memory<u32>(esi + 8);
    memory<u32>(eax + 4) = ecx;
    ecx = memory<u32>(esi + 0xC);
    memory<u32>(eax + 8) = edx;
    edx = memory<u32>(esi + 0x10);
    memory<u32>(eax + 0xC) = ecx;
    ecx = memory<u32>(esp + 0x48);
    memory<u32>(eax + 0x10) = edx;
    eax = memory<u32>(esp + 0x28);
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0xA93750u, 0x6AAAD8u);  // InputManager_InstallActionBinding
    memory<u32>(esp + 0x1C) += 1;
    edi = memory<u32>(esp + 0x1C);
    ebx = memory<u32>(esp + 0x34);
    goto at6AA947;
at6AAAEA:
    ecx = esi;
    enter(c, esp, 0x699BF0u, 0x6AAAF1u);  // InputSettings_SuppressAlternateBinding
    esp -= 0x18u;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = esp;
    if (!zero) goto at6AAB4E;
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi);
    x0.f[0] -= memory<float>(esp + 0x40);
    edx = memory<u32>(esi + 4);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(eax) = ecx;
    ecx = memory<u32>(esi + 8);
    memory<u32>(eax + 4) = edx;
    edx = memory<u32>(esi + 0xC);
    memory<u32>(eax + 8) = ecx;
    ecx = memory<u32>(esi + 0x10);
    memory<u32>(eax + 0xC) = edx;
    edx = memory<u32>(esp + 0x28);
    edx += 2;
    push(c, edx);
    memory<u32>(eax + 0x10) = ecx;
    ecx = memory<u32>(esp + 0x4C);
    push(c, ebx);
    enter(c, esp, 0xA93750u, 0x6AAB3Cu);  // InputManager_InstallActionBinding
    memory<u32>(esp + 0x1C) += 1;
    edi = memory<u32>(esp + 0x1C);
    ebx = memory<u32>(esp + 0x34);
    goto at6AA947;
at6AAB4E:
    fpu.push(0.0);
    ecx |= 0xFFFFFFFFu;
    memory<float>(esp + 0x14) = float(fpu.pop());
    edx = 0;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = edx;
    edx = memory<u32>(esp + 0x28);
    ebp |= ecx;
    edi = 0;
    memory<u32>(eax + 8) = edi;
    edx += 2;
    memory<u8>(esp + 0xAC) = u8(0);
    ecx = memory<u32>(esp + 0xAC);
    memory<u32>(eax + 0xC) = ebp;
    push(c, edx);
    memory<u32>(eax + 0x10) = ecx;
    ecx = memory<u32>(esp + 0x4C);
    push(c, ebx);
    enter(c, esp, 0xA93750u, 0x6AAB8Cu);  // InputManager_InstallActionBinding
    memory<u32>(esp + 0x1C) += 1;
    ebp = memory<u32>(esp + 0x38);
    edi = memory<u32>(esp + 0x1C);
    ebx = memory<u32>(esp + 0x34);
    goto at6AA947;
at6AABA2:
    eax = memory<u32>(esp + 0x18);
    memory<u32>(esp + 0x10) += 1;
    eax += 0x14u;
    { const u32 left = eax, right = 0x28u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x18) = eax;
    if (less) goto at6AA900;
    ecx = esp + 0x34;
    enter(c, esp, 0x552D40u, 0x6AABC4u);  // STL_WordVectorMapIterator_Next_00552D40
    ebp = memory<u32>(esp + 0x38);
    ebx = memory<u32>(esp + 0x34);
    ecx = memory<u32>(esp + 0x20);
    goto at6AA8B1;
at6AABD5:
    eax = memory<u32>(esp + 0x40);
    edx = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x40;
    push(c, ecx);
    push(c, edx);
    esi = ecx;
    push(c, esi);
    eax = esp + 0x8C;
    push(c, eax);
    memory<u32>(esp + 0xB8) = 0xFFFFFFFFu;
    enter(c, esp, 0x55B230u, 0x6AABFDu);  // STL_IntIntTreeTree_EraseRange_N20_0055B230
    ecx = memory<u32>(esp + 0x40);
    push(c, ecx);
    enter(c, esp, 0xBF65ACu, 0x6AAC07u);  // _free
    eax = 0;
    esp += 4;
    ecx = esp + 0x58;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    enter(c, esp, 0x5540C0u, 0x6AAC1Du);  // STL_InputDeviceIterator_Next_005540C0
    esi = memory<u32>(esp + 0x5C);
    edi = memory<u32>(esp + 0x58);
    ebx = memory<u32>(esp + 0x54);
    goto at6AA6B0;
at6AAC2E:
    ecx = memory<u32>(esp + 0x9C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 76CB90
// to be polished: plain form, because: plain form asked for
void enter_76CB90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC89008u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(0xE188A8u);
    word30 = ebx;
    setLow(ebx, part<u8>(arg2, 0));
    word34 = esi;
    word38 = edi;
    edi = arg1;
    eax = memory<u32>(eax + edi * 4 + 0x18CC);
    esi = ecx;
    memory<u8>(eax + 0xA) = u8(u8(ebx));
    if (memory<u32>(esi + 0xF4) != 1) goto at76CC0A;
    word3C = 0x1Eu;
    ecx = entry - 0x2C;
    enter(c, entry - 0x3C, 0x75B430u, 0x76CBD8u);  // SessionMessage_ConstructBase
    word28 = 1;
    word2C = 0xD030FCu;
    word14 = edi;
    part<u8>(word10, 0) = u8(u8(ebx));
    word3C = 0;
    ecx = entry - 0x2C;
    word40 = ecx;
    ecx = memory<u32>(esi + 0x188);
    word4 = 0;
    enter(c, entry - 0x40, 0x784790u, 0x76CC0Au);  // SessionTransport_BroadcastExcept
at76CC0A:
    ecx = wordC;
    edi = word38;
    esi = word34;
    ebx = word30;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x6AA640, "auto_camera_and_input", "InputSettings_ApplyKeyboardBindings", enter_6AA640},
    {0x76CB90, "auto_camera_and_input", "Session_SetSlotAiEnabled", enter_76CB90},
};
const bool installed = install(rows);
}  // namespace
}
