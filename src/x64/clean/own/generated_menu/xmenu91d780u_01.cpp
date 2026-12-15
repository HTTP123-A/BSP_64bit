// xmenu91d780u_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu91d780u_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu91d780u {
namespace {
// 91D780
// to be polished: plain form, because: plain form asked for
void enter_91D780(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCA65F0u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x74u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebp = 0;
    memory<u32>(esp + 0x14) = ebp;
    ebx = memory<u32>(0xE188A8u);
    push(c, edi);
    push(c, 1);
    memory<u32>(esp + 0x20) = ecx;
    ebx += 0x2198u;
    push(c, 3);
    ecx = esp + 0x68;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x68) = ebp;
    memory<u32>(esp + 0x6C) = ebp;
    enter(c, esp, 0x41DD40u, 0x91D7D1u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esp + 0x60);
    if (zero) goto at91D7EF;
    ecx = esi + 1;
    push(c, ecx);
    push(c, 0xCF1468u);  // "USN"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91D7ECu);  // _memcpy
    esp += 0xCu;
at91D7EF:
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x78;
    memory<u32>(esp + 0x94) = ebp;
    memory<u32>(esp + 0x78) = ebp;
    memory<u32>(esp + 0x7C) = ebp;
    enter(c, esp, 0x41DD40u, 0x91D80Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x74);
    if (eax == ebp) goto at91D829;
    edx = memory<u32>(esp + 0x70);
    edx += 1;
    push(c, edx);
    push(c, 0xD18BCCu);  // "USN0"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91D826u);  // _memcpy
    esp += 0xCu;
at91D829:
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x60;
    memory<u8>(esp + 0x94) = u8(1);
    memory<u32>(esp + 0x60) = ebp;
    memory<u32>(esp + 0x64) = ebp;
    enter(c, esp, 0x41DD40u, 0x91D846u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x5C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x58);
    if (zero) goto at91D864;
    ecx = edi + 1;
    push(c, ecx);
    push(c, 0xD18780u);  // "IJN"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91D861u);  // _memcpy
    esp += 0xCu;
at91D864:
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x70;
    memory<u8>(esp + 0x94) = u8(2);
    memory<u32>(esp + 0x70) = ebp;
    memory<u32>(esp + 0x74) = ebp;
    enter(c, esp, 0x41DD40u, 0x91D881u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x6C);
    if (eax == ebp) goto at91D89F;
    edx = memory<u32>(esp + 0x68);
    edx += 1;
    push(c, edx);
    push(c, 0xD18BC4u);  // "IJN0"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91D89Cu);  // _memcpy
    esp += 0xCu;
at91D89F:
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    eax = memory<u32>(0xE188A8u);
    push(c, esi);
    eax += 0x650u;
    push(c, ebp);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x28) = eax;
    eax = memory<u32>(eax + 0x64);
    push(c, ecx);
    ecx = ebx;
    memory<u8>(esp + 0x98) = u8(4);
    memory<u32>(esp + 0x30) = eax;
    enter(c, esp, 0x469840u, 0x91D8D2u);  // NativeString_Substring
    edx = esp + 0x60;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x90) = u8(5);
    memory<u32>(esp + 0x1C) = 1;
    enter(c, esp, 0x435C40u, 0x91D8EEu);  // NativeString_EqualsInsensitive
    if (u8(eax) != 0) goto at91D91F;
    push(c, edi);
    push(c, ebp);
    eax = esp + 0x80;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x469840u, 0x91D903u);  // NativeString_Substring
    ecx = esp + 0x58;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x1C) = 3;
    enter(c, esp, 0x435C40u, 0x91D917u);  // NativeString_EqualsInsensitive
    if (u8(eax) != 0) goto at91D91F;
    setLow(ebx, 0);
    goto at91D921;
at91D91F:
    setLow(ebx, 1);
at91D921:
    if ((memory<u8>(esp + 0x18) & 2) == 0) goto at91D94C;
    ecx = memory<u32>(esp + 0x7C);
    memory<u32>(esp + 0x18) &= 0xFFFFFFFDu;
    if (ecx == ebp) goto at91D94C;
    eax = memory<u32>(esp + 0x78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91D945u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91D94Cu);  // SizedStoragePool_ReturnBlock
at91D94C:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 1); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 4;
    if (zero) goto at91D982;
    ecx = memory<u32>(esp + 0x4C);
    memory<u32>(esp + 0x18) &= 0xFFFFFFFEu;
    if (ecx == ebp) goto at91D982;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91D97Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91D982u);  // SizedStoragePool_ReturnBlock
at91D982:
    if (u8(ebx) == 0) goto at91E15F;
    push(c, 0xD18BBCu);  // "CA_OF"
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x1A) = u8(1);
    memory<u8>(esp + 0x1B) = u8(1);
    memory<u8>(esp + 0x18) = u8(1);
    memory<u8>(esp + 0x19) = u8(1);
    enter(c, esp, 0x41E870u, 0x91D9ACu);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x48;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(6);
    enter(c, esp, 0x50FC30u, 0x91D9C7u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91D9DA;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91D9DF;
at91D9DA:
    enter(c, esp, 0xBF6713u, 0x91D9DFu);  // LIBCRT_unmatched_00bf6713
at91D9DF:
    edx = memory<u32>(esi + 0x48);
    eax = memory<u32>(edx);
    memory<u32>(esp + 0x40) = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91DA0F;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91DA08u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DA0Fu);  // SizedStoragePool_ReturnBlock
at91DA0F:
    push(c, 0xD18BB4u);  // "CA_CJM"
    ecx = esp + 0x4C;
    enter(c, esp, 0x41E870u, 0x91DA1Du);  // NativeString_Assign
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(7);
    enter(c, esp, 0x50FC30u, 0x91DA38u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91DA4B;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91DA50;
at91DA4B:
    enter(c, esp, 0xBF6713u, 0x91DA50u);  // LIBCRT_unmatched_00bf6713
at91DA50:
    eax = memory<u32>(esi + 0x48);
    ecx = memory<u32>(eax);
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x28) = ecx;
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91DA80;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91DA79u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DA80u);  // SizedStoragePool_ReturnBlock
at91DA80:
    push(c, 0xD18BACu);  // "CA_SA"
    ecx = esp + 0x4C;
    enter(c, esp, 0x41E870u, 0x91DA8Eu);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x48;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(8);
    enter(c, esp, 0x50FC30u, 0x91DAA9u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91DABC;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91DAC1;
at91DABC:
    enter(c, esp, 0xBF6713u, 0x91DAC1u);  // LIBCRT_unmatched_00bf6713
at91DAC1:
    edx = memory<u32>(esi + 0x48);
    eax = memory<u32>(edx);
    memory<u32>(esp + 0x38) = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91DAF1;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91DAEAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DAF1u);  // SizedStoragePool_ReturnBlock
at91DAF1:
    push(c, 0xD18BA4u);  // "CA_CUM"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91DAFFu);  // NativeString_Assign
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(9);
    enter(c, esp, 0x50FC30u, 0x91DB1Au);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91DB2D;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91DB32;
at91DB2D:
    enter(c, esp, 0xBF6713u, 0x91DB32u);  // LIBCRT_unmatched_00bf6713
at91DB32:
    eax = memory<u32>(esi + 0x48);
    ebp = memory<u32>(eax);
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91DB5E;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91DB57u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DB5Eu);  // SizedStoragePool_ReturnBlock
at91DB5E:
    edi = 1;
    ebx = edi + 0xA;
at91DB66:
    { const u32 left = edi, right = 0xAu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    push(c, edi);
    if (!less) goto at91DB8B;
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, 0x4263B0u, 0x91DB7Au);  // NativeString_ConcatInt
    esi = eax;
    memory<u32>(esp + 0x18) |= 4;
    memory<u8>(esp + 0x8C) = u8(0xAu);
    goto at91DBA7;
at91DB8B:
    edx = esp + 0x7C;
    push(c, edx);
    ecx = esp + 0x68;
    enter(c, esp, 0x4263B0u, 0x91DB99u);  // NativeString_ConcatInt
    esi = eax;
    memory<u32>(esp + 0x18) |= 8;
    memory<u32>(esp + 0x8C) = ebx;
at91DBA7:
    eax = esp + 0x50;
    if (eax == esi) goto at91DBD8;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x58;
    enter(c, esp, 0x41DD40u, 0x91DBBDu);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at91DBD8;
    ecx = memory<u32>(esp + 0x50);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x54);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91DBD5u);  // _memcpy
    esp += 0xCu;
at91DBD8:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 8); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xAu;
    if (zero) goto at91DC0E;
    ecx = memory<u32>(esp + 0x7C);
    memory<u32>(esp + 0x18) &= 0xFFFFFFF7u;
    if (ecx == 0) goto at91DC0E;
    eax = memory<u32>(esp + 0x78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91DC07u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DC0Eu);  // SizedStoragePool_ReturnBlock
at91DC0E:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 4); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 4;
    if (zero) goto at91DC44;
    ecx = memory<u32>(esp + 0x4C);
    memory<u32>(esp + 0x18) &= 0xFFFFFFFBu;
    if (ecx == 0) goto at91DC44;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91DC3Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DC44u);  // SizedStoragePool_ReturnBlock
at91DC44:
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x28);
    enter(c, esp, 0x594A70u, 0x91DC52u);  // STL_MissionScoreMap_Index_00594a70
    { const u32 left = memory<u32>(esp + 0x54), right = 0, result = u32(left - right); zero = result == 0; }
    esi = eax;
    eax = memory<u32>(esp + 0x54);
    if (!zero) goto at91DC64;
    eax = 0xF899A0u;
at91DC64:
    edx = memory<u32>(esi + 0x26C);
    ecx = memory<u32>(esi + 0x270);
    push(c, edx);
    edx = memory<u32>(esi + 0x274);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    push(c, 0xD18B88u);  // "Campaign Finish %s %d%d%d"
    enter(c, esp, 0x4254B0u, 0x91DC84u);
    ecx = memory<u32>(esp + 0x44);
    esp += 0x14u;
    push(c, 0);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, 0x43E9A0u, 0x91DC97u);  // NativeString_MatchesAtOffset
    if (u8(eax) == 0) goto at91DCDE;
    ecx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(ecx + 8);
    if (s32(memory<u32>(esp + 0x38)) <= s32(eax)) goto at91DCAC;
    if (eax != 0) goto at91DCB8;
at91DCAC:
    if (s32(memory<u32>(ecx)) <= 0) goto at91DCB8;
    ecx = 1;
    goto at91DCBA;
at91DCB8:
    ecx = 0;
at91DCBA:
    memory<u8>(esp + 0x14) = u8(memory<u8>(esp + 0x14) & u8(ecx));
    if (ebp != eax) goto at91DCD6;
    ecx = memory<u32>(esp + 0x1C);
    if (s32(memory<u32>(ecx)) <= 0) goto at91DCD6;
    eax = 1;
    memory<u8>(esp + 0x15) = u8(memory<u8>(esp + 0x15) & u8(eax));
    goto at91DD15;
at91DCD6:
    eax = 0;
    memory<u8>(esp + 0x15) = u8(memory<u8>(esp + 0x15) & u8(eax));
    goto at91DD15;
at91DCDE:
    if (s32(memory<u32>(esi + 0x274)) > 0) goto at91DCFD;
    if (s32(memory<u32>(esi + 0x270)) > 0) goto at91DCFD;
    if (s32(memory<u32>(esi + 0x26C)) > 0) goto at91DCFD;
    eax = 0;
    goto at91DD02;
at91DCFD:
    eax = 1;
at91DD02:
    memory<u8>(esp + 0x14) = u8(memory<u8>(esp + 0x14) & u8(eax));
    setLow(edx, (s32(memory<u32>(esi + ebp * 4 + 0x26C)) > 0) ? 1 : 0);
    memory<u8>(esp + 0x15) = u8(memory<u8>(esp + 0x15) & u8(edx));
at91DD15:
    edi += 1;
    if (s32(edi) <= 14) goto at91DB66;
    ebp = 1;
    ebx = ebp + 0xC;
    esp = esp;
at91DD30:
    { const u32 left = ebp, right = 0xAu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    push(c, ebp);
    if (!less) goto at91DD55;
    eax = esp + 0x4C;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0x4263B0u, 0x91DD44u);  // NativeString_ConcatInt
    esi = eax;
    memory<u32>(esp + 0x18) |= 0x10u;
    memory<u8>(esp + 0x8C) = u8(0xCu);
    goto at91DD71;
at91DD55:
    ecx = esp + 0x7C;
    push(c, ecx);
    ecx = esp + 0x60;
    enter(c, esp, 0x4263B0u, 0x91DD63u);  // NativeString_ConcatInt
    esi = eax;
    memory<u32>(esp + 0x18) |= 0x20u;
    memory<u32>(esp + 0x8C) = ebx;
at91DD71:
    edx = esp + 0x50;
    if (edx == esi) goto at91DDA2;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, 0x41DD40u, 0x91DD85u);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at91DDA2;
    eax = memory<u32>(esp + 0x50);
    ecx = memory<u32>(esi + 4);
    esi = memory<u32>(esp + 0x54);
    push(c, eax);
    push(c, ecx);
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x91DD9Du);  // _memcpy
    esp += 0xCu;
    goto at91DDA6;
at91DDA2:
    esi = memory<u32>(esp + 0x54);
at91DDA6:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 0x20u); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xCu;
    if (zero) goto at91DDDC;
    ecx = memory<u32>(esp + 0x7C);
    memory<u32>(esp + 0x18) &= 0xFFFFFFDFu;
    if (ecx == 0) goto at91DDDC;
    eax = memory<u32>(esp + 0x78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91DDD5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DDDCu);  // SizedStoragePool_ReturnBlock
at91DDDC:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 0x10u); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 4;
    if (zero) goto at91DE12;
    ecx = memory<u32>(esp + 0x4C);
    memory<u32>(esp + 0x18) &= 0xFFFFFFEFu;
    if (ecx == 0) goto at91DE12;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91DE0Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DE12u);  // SizedStoragePool_ReturnBlock
at91DE12:
    ecx = memory<u32>(esp + 0x24);
    edx = esp + 0x50;
    push(c, edx);
    enter(c, esp, 0x594A70u, 0x91DE20u);  // STL_MissionScoreMap_Index_00594a70
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    eax = esi;
    if (!zero) goto at91DE2D;
    eax = 0xF899A0u;
at91DE2D:
    ecx = memory<u32>(edi + 0x26C);
    edx = memory<u32>(edi + 0x270);
    push(c, ecx);
    ecx = memory<u32>(edi + 0x274);
    push(c, edx);
    push(c, ecx);
    push(c, eax);
    push(c, 0xD18B88u);  // "Campaign Finish %s %d%d%d"
    enter(c, esp, 0x4254B0u, 0x91DE4Du);
    esp += 0x14u;
    if (esi != 0) goto at91DE59;
    esi = 0xF899A0u;
at91DE59:
    edx = memory<u32>(esp + 0x30);
    ecx = memory<u32>(edx + 4);
    if (ecx == 0) goto at91DED2;
    if (esi == 0) goto at91DED2;
    setLow(eax, memory<u8>(ecx));
    if (u8(eax) == 0) goto at91DE87;
    edi = edi;
at91DE70:
    setLow(edx, memory<u8>(esi));
    if (u8(edx) == 0) goto at91DE87;
    if (u8(eax) != u8(edx)) goto at91DE87;
    setLow(eax, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    if (u8(eax) != 0) goto at91DE70;
at91DE87:
    setLow(eax, (memory<u8>(esi) == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at91DED2;
    esi = memory<u32>(esp + 0x1C);
    eax = memory<u32>(esi + 8);
    if (s32(memory<u32>(esp + 0x40)) <= s32(eax)) goto at91DEA2;
    if (eax != 0) goto at91DEAE;
at91DEA2:
    if (s32(memory<u32>(esi)) <= 0) goto at91DEAE;
    ecx = 1;
    goto at91DEB0;
at91DEAE:
    ecx = 0;
at91DEB0:
    memory<u8>(esp + 0x16) = u8(memory<u8>(esp + 0x16) & u8(ecx));
    if (memory<u32>(esp + 0x28) != eax) goto at91DECA;
    if (s32(memory<u32>(esi)) <= 0) goto at91DECA;
    eax = 1;
    memory<u8>(esp + 0x17) = u8(memory<u8>(esp + 0x17) & u8(eax));
    goto at91DF0D;
at91DECA:
    eax = 0;
    memory<u8>(esp + 0x17) = u8(memory<u8>(esp + 0x17) & u8(eax));
    goto at91DF0D;
at91DED2:
    if (s32(memory<u32>(edi + 0x274)) > 0) goto at91DEF1;
    if (s32(memory<u32>(edi + 0x270)) > 0) goto at91DEF1;
    if (s32(memory<u32>(edi + 0x26C)) > 0) goto at91DEF1;
    eax = 0;
    goto at91DEF6;
at91DEF1:
    eax = 1;
at91DEF6:
    memory<u8>(esp + 0x16) = u8(memory<u8>(esp + 0x16) & u8(eax));
    eax = memory<u32>(esp + 0x28);
    setLow(ecx, (s32(memory<u32>(edi + eax * 4 + 0x26C)) > 0) ? 1 : 0);
    memory<u8>(esp + 0x17) = u8(memory<u8>(esp + 0x17) & u8(ecx));
at91DF0D:
    ebp += 1;
    if (s32(ebp) <= 14) goto at91DD30;
    esi = 0;
    if (memory<u8>(esp + 0x14) == 0) goto at91DFAE;
    push(c, 1);
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91DF3Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91DF59;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, 0xD18BACu);  // "CA_SA"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91DF56u);  // _memcpy
    esp += 0xCu;
at91DF59:
    edi = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(edi + 0x250);
    edx = memory<u32>(0xE188A8u);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x50;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0xEu);
    enter(c, esp, 0x90EDE0u, 0x91DF85u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91DFB2;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91DFA5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91DFACu);  // SizedStoragePool_ReturnBlock
    goto at91DFB2;
at91DFAE:
    edi = memory<u32>(esp + 0x1C);
at91DFB2:
    if (memory<u8>(esp + 0x15) == 0) goto at91E03F;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91DFD2u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91DFF0;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18BA4u);  // "CA_CUM"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91DFEDu);  // _memcpy
    esp += 0xCu;
at91DFF0:
    eax = memory<u32>(edi + 0x250);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0xFu);
    enter(c, esp, 0x90EDE0u, 0x91E018u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E03F;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91E038u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E03Fu);  // SizedStoragePool_ReturnBlock
at91E03F:
    if (memory<u8>(esp + 0x16) == 0) goto at91E0CC;
    push(c, 1);
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91E05Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E07D;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, 0xD18BBCu);  // "CA_OF"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91E07Au);  // _memcpy
    esp += 0xCu;
at91E07D:
    ecx = memory<u32>(edi + 0x250);
    edx = memory<u32>(0xE188A8u);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x50;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x10u);
    enter(c, esp, 0x90EDE0u, 0x91E0A5u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E0CC;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91E0C5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E0CCu);  // SizedStoragePool_ReturnBlock
at91E0CC:
    if (memory<u8>(esp + 0x17) == 0) goto at91E15F;
    push(c, 1);
    esi = 0;
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91E0EEu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E10C;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18BB4u);  // "CA_CJM"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91E109u);  // _memcpy
    esp += 0xCu;
at91E10C:
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(eax + 0x250);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    edx = memory<u32>(0xE188A8u);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x11u);
    enter(c, esp, 0x90EDE0u, 0x91E138u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E15F;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91E158u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E15Fu);  // SizedStoragePool_ReturnBlock
at91E15F:
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x91E16Au);  // Game_GetEffectiveGameMode
    ebp = 0;
    push(c, 1);
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, 0x41DD40u, 0x91E189u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x48);
    if (zero) goto at91E1A7;
    eax = ebx + 1;
    push(c, eax);
    push(c, 0xD18B80u);  // "CA_IC"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x91E1A4u);  // _memcpy
    esp += 0xCu;
at91E1A7:
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x12u);
    enter(c, esp, 0x50FC30u, 0x91E1C2u);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == ebp) goto at91E1D8;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at91E1DD;
at91E1D8:
    enter(c, esp, 0xBF6713u, 0x91E1DDu);  // LIBCRT_unmatched_00bf6713
at91E1DD:
    { const u32 result = u32(edi); zero = result == 0; }
    edx = memory<u32>(esi + 0x48);
    ebp = memory<u32>(edx + 4);
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E202;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x91E1FBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E202u);  // SizedStoragePool_ReturnBlock
at91E202:
    ecx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ecx + 4);
    eax = memory<u32>(eax);
    ebx = ecx;
    edi = eax;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = edi;
at91E217:
    { const u32 result = u32(ebx); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (zero) goto at91E222;
    if (ebx == ecx) goto at91E227;
at91E222:
    enter(c, esp, 0xBF6713u, 0x91E227u);  // LIBCRT_unmatched_00bf6713
at91E227:
    if (edi == esi) goto at91E2E0;
    if (ebx != 0) goto at91E238;
    enter(c, esp, 0xBF6713u, 0x91E238u);  // LIBCRT_unmatched_00bf6713
at91E238:
    if (edi != memory<u32>(ebx + 4)) goto at91E242;
    enter(c, esp, 0xBF6713u, 0x91E242u);  // LIBCRT_unmatched_00bf6713
at91E242:
    eax = memory<u32>(edi + 0x1A8);
    eax &= ebp;
    if (eax == ebp) goto at91E2C2;
    if (edi != memory<u32>(ebx + 4)) goto at91E258;
    enter(c, esp, 0xBF6713u, 0x91E258u);  // LIBCRT_unmatched_00bf6713
at91E258:
    ecx = memory<u32>(esp + 0x30);
    esi = memory<u32>(ecx + 4);
    if (esi != 0) goto at91E268;
    esi = 0xF899A0u;
at91E268:
    ecx = memory<u32>(edi + 0x10);
    if (ecx == 0) goto at91E2C6;
    if (esi == 0) goto at91E2C6;
    setLow(eax, memory<u8>(ecx));
    if (u8(eax) == 0) goto at91E297;
    esp = esp;
at91E280:
    setLow(edx, memory<u8>(esi));
    if (u8(edx) == 0) goto at91E297;
    if (u8(eax) != u8(edx)) goto at91E297;
    setLow(eax, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    if (u8(eax) != 0) goto at91E280;
at91E297:
    setLow(eax, (memory<u8>(esi) == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at91E2C6;
    if (edi != memory<u32>(ebx + 4)) goto at91E2AB;
    enter(c, esp, 0xBF6713u, 0x91E2ABu);  // LIBCRT_unmatched_00bf6713
at91E2AB:
    ecx = memory<u32>(esp + 0x38);
    edx = 1;
    edx = edx << (ecx & 31);
    edx |= memory<u32>(edi + 0x1A8);
    edx &= ebp;
    if (edx != ebp) goto at91E2C6;
at91E2C2:
    memory<u32>(esp + 0x28) += ebp;
at91E2C6:
    ecx = esp + 0x48;
    enter(c, esp, 0x581290u, 0x91E2CFu);
    edi = memory<u32>(esp + 0x4C);
    ebx = memory<u32>(esp + 0x48);
    ecx = memory<u32>(esp + 0x24);
    goto at91E217;
at91E2E0:
    push(c, 1);
    ebx = 0;
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebx;
    memory<u32>(esp + 0x54) = ebx;
    enter(c, esp, 0x41DD40u, 0x91E2F7u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x48);
    if (zero) goto at91E315;
    eax = ebp + 1;
    push(c, eax);
    push(c, 0xD18B80u);  // "CA_IC"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x91E312u);  // _memcpy
    esp += 0xCu;
at91E315:
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x13u);
    enter(c, esp, 0x50FC30u, 0x91E330u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebx) goto at91E343;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91E348;
at91E343:
    enter(c, esp, 0xBF6713u, 0x91E348u);  // LIBCRT_unmatched_00bf6713
at91E348:
    eax = memory<u32>(esi + 0x48);
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = memory<u32>(eax), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    setLow(ebx, (zero) ? 1 : 0);
    if (edi == 0) goto at91E373;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x91E36Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E373u);  // SizedStoragePool_ReturnBlock
at91E373:
    if (u8(ebx) == 0) goto at91E406;
    push(c, 1);
    esi = 0;
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91E392u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E3B0;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B80u);  // "CA_IC"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91E3ADu);  // _memcpy
    esp += 0xCu;
at91E3B0:
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x1C);
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(edx + 0x250);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x14u);
    enter(c, esp, 0x90EDE0u, 0x91E3DFu);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E406;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91E3FFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E406u);  // SizedStoragePool_ReturnBlock
at91E406:
    ebp = 0;
    push(c, 1);
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, 0x41DD40u, 0x91E421u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x48);
    if (zero) goto at91E43F;
    edx = ebx + 1;
    push(c, edx);
    push(c, 0xD18B78u);  // "CA_VR"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x91E43Cu);  // _memcpy
    esp += 0xCu;
at91E43F:
    ecx = memory<u32>(0xE19900u);
    eax = esp + 0x48;
    push(c, eax);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x15u);
    enter(c, esp, 0x50FC30u, 0x91E45Au);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == ebp) goto at91E470;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at91E475;
at91E470:
    enter(c, esp, 0xBF6713u, 0x91E475u);  // LIBCRT_unmatched_00bf6713
at91E475:
    { const u32 result = u32(edi); zero = result == 0; }
    ecx = memory<u32>(esi + 0x48);
    ebp = memory<u32>(ecx + 4);
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E49A;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x91E493u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E49Au);  // SizedStoragePool_ReturnBlock
at91E49A:
    ecx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ecx + 4);
    eax = memory<u32>(eax);
    ebx = ecx;
    edi = eax;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = edi;
at91E4B0:
    { const u32 result = u32(ebx); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (zero) goto at91E4BB;
    if (ebx == ecx) goto at91E4C0;
at91E4BB:
    enter(c, esp, 0xBF6713u, 0x91E4C0u);  // LIBCRT_unmatched_00bf6713
at91E4C0:
    if (edi == esi) goto at91E572;
    if (ebx != 0) goto at91E4D1;
    enter(c, esp, 0xBF6713u, 0x91E4D1u);  // LIBCRT_unmatched_00bf6713
at91E4D1:
    if (edi != memory<u32>(ebx + 4)) goto at91E4DB;
    enter(c, esp, 0xBF6713u, 0x91E4DBu);  // LIBCRT_unmatched_00bf6713
at91E4DB:
    edx = memory<u32>(edi + 0x1A8);
    edx &= ebp;
    if (edx == ebp) goto at91E554;
    if (edi != memory<u32>(ebx + 4)) goto at91E4F1;
    enter(c, esp, 0xBF6713u, 0x91E4F1u);  // LIBCRT_unmatched_00bf6713
at91E4F1:
    eax = memory<u32>(esp + 0x30);
    esi = memory<u32>(eax + 4);
    if (esi != 0) goto at91E501;
    esi = 0xF899A0u;
at91E501:
    ecx = memory<u32>(edi + 0x10);
    if (ecx == 0) goto at91E558;
    if (esi == 0) goto at91E558;
    setLow(eax, memory<u8>(ecx));
    if (u8(eax) == 0) goto at91E529;
at91E512:
    setLow(edx, memory<u8>(esi));
    if (u8(edx) == 0) goto at91E529;
    if (u8(eax) != u8(edx)) goto at91E529;
    setLow(eax, memory<u8>(ecx + 1));
    ecx += 1;
    esi += 1;
    if (u8(eax) != 0) goto at91E512;
at91E529:
    setLow(eax, (memory<u8>(esi) == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at91E558;
    if (edi != memory<u32>(ebx + 4)) goto at91E53D;
    enter(c, esp, 0xBF6713u, 0x91E53Du);  // LIBCRT_unmatched_00bf6713
at91E53D:
    ecx = memory<u32>(esp + 0x38);
    edx = 1;
    edx = edx << (ecx & 31);
    edx |= memory<u32>(edi + 0x1A8);
    edx &= ebp;
    if (edx != ebp) goto at91E558;
at91E554:
    memory<u32>(esp + 0x28) += ebp;
at91E558:
    ecx = esp + 0x48;
    enter(c, esp, 0x581290u, 0x91E561u);
    edi = memory<u32>(esp + 0x4C);
    ebx = memory<u32>(esp + 0x48);
    ecx = memory<u32>(esp + 0x24);
    goto at91E4B0;
at91E572:
    push(c, 1);
    ebx = 0;
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebx;
    memory<u32>(esp + 0x54) = ebx;
    enter(c, esp, 0x41DD40u, 0x91E589u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x48);
    if (zero) goto at91E5A7;
    eax = ebp + 1;
    push(c, eax);
    push(c, 0xD18B78u);  // "CA_VR"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x91E5A4u);  // _memcpy
    esp += 0xCu;
at91E5A7:
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x16u);
    enter(c, esp, 0x50FC30u, 0x91E5C2u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebx) goto at91E5D5;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91E5DA;
at91E5D5:
    enter(c, esp, 0xBF6713u, 0x91E5DAu);  // LIBCRT_unmatched_00bf6713
at91E5DA:
    eax = memory<u32>(esi + 0x48);
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = memory<u32>(eax), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    setLow(ebx, (zero) ? 1 : 0);
    if (edi == 0) goto at91E605;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x91E5FEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E605u);  // SizedStoragePool_ReturnBlock
at91E605:
    if (u8(ebx) == 0) goto at91E698;
    push(c, 1);
    esi = 0;
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91E624u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E642;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B78u);  // "CA_VR"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91E63Fu);  // _memcpy
    esp += 0xCu;
at91E642:
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x1C);
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(edx + 0x250);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x17u);
    enter(c, esp, 0x90EDE0u, 0x91E671u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E698;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91E691u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E698u);  // SizedStoragePool_ReturnBlock
at91E698:
    ecx = memory<u32>(0xF8A2FCu);
    if (ecx == 0) goto at91FF24;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x198);
    enter(c, esp, eax, 0x91E6B0u);
    if (u8(eax) == 0) goto at91FF24;
    ecx = memory<u32>(esp + 0x1C);
    esi = 0;
    if (memory<u32>(ecx + 0x178) == esi) goto at91ECE6;
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, 0x41DD40u, 0x91E6DFu);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == esi) goto at91E6FD;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B68u);  // "Counter_CA_US"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x91E6FAu);  // _memcpy
    esp += 0xCu;
at91E6FD:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x94) = u8(0x18u);
    memory<u32>(esp + 0x38) = esi;
    memory<u32>(esp + 0x3C) = esi;
    enter(c, esp, 0x41DD40u, 0x91E71Au);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x34);
    if (ebp == esi) goto at91E738;
    eax = memory<u32>(esp + 0x30);
    eax += 1;
    push(c, eax);
    push(c, 0xD18B60u);  // "CA_USV"
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x91E735u);  // _memcpy
    esp += 0xCu;
at91E738:
    edi = memory<u32>(esp + 0x20);
    ecx = memory<u32>(edi + 0xA4);
    edi += 0xA0u;
    edx = esp + 0x40;
    memory<u32>(esp + 0x2C) = ecx;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x90) = u8(0x19u);
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, 0x4BF370u, 0x91E764u);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(edi); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91E773;
    enter(c, esp, 0xBF6713u, 0x91E773u);  // LIBCRT_unmatched_00bf6713
at91E773:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = edi;
    if (zero) goto at91E7A9;
    if (memory<u32>(esp + 0x40) != 0) goto at91E78C;
    eax = memory<u32>(esi + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at91E79F;
at91E78C:
    if (memory<u32>(esi + 0xC) == 0) goto at91E7A3;
    eax = memory<u32>(esi + 0x10);
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0xBF7FBFu, 0x91E79Cu);  // __stricmp
    esp += 8;
at91E79F:
    if (s32(eax) < 0) goto at91E7A9;
at91E7A3:
    eax = esp + 0x78;
    goto at91E7B8;
at91E7A9:
    ecx = memory<u32>(edi + 4);
    memory<u32>(esp + 0x4C) = ecx;
    memory<u32>(esp + 0x48) = edi;
    eax = esp + 0x48;
at91E7B8:
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = memory<u32>(eax + 4);
    if (zero) goto at91E7C5;
    if (ecx == edi) goto at91E7CA;
at91E7C5:
    enter(c, esp, 0xBF6713u, 0x91E7CAu);  // LIBCRT_unmatched_00bf6713
at91E7CA:
    if (esi == memory<u32>(esp + 0x2C)) goto at91E7E0;
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x5070C0u, 0x91E7DCu);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91E7E2;
at91E7E0:
    edi = 0;
at91E7E2:
    ecx = memory<u32>(0xE19900u);
    eax = esp + 0x30;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x91E7F5u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91E808;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91E80D;
at91E808:
    enter(c, esp, 0xBF6713u, 0x91E80Du);  // LIBCRT_unmatched_00bf6713
at91E80D:
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x178);
    ecx = memory<u32>(esi + 0x48);
    eax += edi;
    { const u32 left = eax, right = memory<u32>(ecx), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x18u);
    setLow(ebx, (zero) ? 1 : 0);
    if (ebp == 0) goto at91E844;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x91E83Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E844u);  // SizedStoragePool_ReturnBlock
at91E844:
    { const u32 left = memory<u32>(esp + 0x44), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E86E;
    eax = memory<u32>(esp + 0x40);
    edx = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    enter(c, esp, 0x419CC0u, 0x91E867u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E86Eu);  // SizedStoragePool_ReturnBlock
at91E86E:
    if (u8(ebx) == 0) goto at91E8FE;
    push(c, 1);
    esi = 0;
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91E88Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E8AB;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B60u);  // "CA_USV"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91E8A8u);  // _memcpy
    esp += 0xCu;
at91E8AB:
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(eax + 0x250);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    edx = memory<u32>(0xE188A8u);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x1Au);
    enter(c, esp, 0x90EDE0u, 0x91E8D7u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E8FE;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91E8F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91E8FEu);  // SizedStoragePool_ReturnBlock
at91E8FE:
    eax = memory<u32>(esp + 0x1C);
    ebx = 0;
    if (memory<u32>(eax + 0x178) == ebx) goto at91EA6B;
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = ebx;
    enter(c, esp, 0x41DD40u, 0x91E925u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x44);
    if (edi == ebx) goto at91E943;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B68u);  // "Counter_CA_US"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x91E940u);  // _memcpy
    esp += 0xCu;
at91E943:
    memory<u32>(esp + 0x18) |= 0x40u;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x94) = u8(0x1Bu);
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, 0x41DD40u, 0x91E965u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at91E983;
    edx = memory<u32>(esp + 0x30);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B58u);  // "CA_USE"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91E980u);  // _memcpy
    esp += 0xCu;
at91E983:
    ebp = memory<u32>(esp + 0x38);
    eax = memory<u32>(ebp + 4);
    memory<u32>(esp + 0x18) |= 0x80u;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0x90) = 0x1Cu;
    memory<u32>(esp + 0x40) = eax;
    enter(c, esp, 0x4BF370u, 0x91E9ADu);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91E9BC;
    enter(c, esp, 0xBF6713u, 0x91E9BCu);  // LIBCRT_unmatched_00bf6713
at91E9BC:
    { const u32 left = esi, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = ebp;
    if (zero) goto at91E9F0;
    if (memory<u32>(esp + 0x40) != ebx) goto at91E9D4;
    eax = memory<u32>(esi + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at91E9E6;
at91E9D4:
    if (memory<u32>(esi + 0xC) == ebx) goto at91E9EA;
    edx = memory<u32>(esi + 0x10);
    push(c, edx);
    push(c, edi);
    enter(c, esp, 0xBF7FBFu, 0x91E9E3u);  // __stricmp
    esp += 8;
at91E9E6:
    if (s32(eax) < s32(ebx)) goto at91E9F0;
at91E9EA:
    eax = esp + 0x78;
    goto at91E9FF;
at91E9F0:
    eax = memory<u32>(ebp + 4);
    memory<u32>(esp + 0x4C) = eax;
    memory<u32>(esp + 0x48) = ebp;
    eax = esp + 0x48;
at91E9FF:
    ecx = memory<u32>(eax);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(eax + 4);
    if (zero) goto at91EA0C;
    if (ecx == ebp) goto at91EA11;
at91EA0C:
    enter(c, esp, 0xBF6713u, 0x91EA11u);  // LIBCRT_unmatched_00bf6713
at91EA11:
    if (esi == memory<u32>(esp + 0x3C)) goto at91EA27;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x5070C0u, 0x91EA23u);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91EA29;
at91EA27:
    edi = 0;
at91EA29:
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x30;
    push(c, edx);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x91EA3Cu);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebx) goto at91EA4F;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91EA54;
at91EA4F:
    enter(c, esp, 0xBF6713u, 0x91EA54u);  // LIBCRT_unmatched_00bf6713
at91EA54:
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x178);
    ecx = memory<u32>(esi + 0x48);
    eax += edi;
    if (eax != memory<u32>(ecx)) goto at91EA6F;
    setLow(ebx, 1);
    goto at91EA71;
at91EA6B:
    ebp = memory<u32>(esp + 0x38);
at91EA6F:
    setLow(ebx, 0);
at91EA71:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 0x80u); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0x1Bu;
    if (zero) goto at91EAAA;
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(esp + 0x18) &= 0xFFFFFF7Fu;
    if (ecx == 0) goto at91EAAA;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91EAA3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91EAAAu);  // SizedStoragePool_ReturnBlock
at91EAAA:
    esi = 0;
    { const u8 result = u8(memory<u8>(esp + 0x18) & 0x40u); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 4;
    if (zero) goto at91EAE2;
    ecx = memory<u32>(esp + 0x44);
    memory<u32>(esp + 0x18) &= 0xFFFFFFBFu;
    if (ecx == esi) goto at91EAE2;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91EADBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91EAE2u);  // SizedStoragePool_ReturnBlock
at91EAE2:
    if (u8(ebx) == 0) goto at91EB6F;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91EAFFu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91EB1D;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B58u);  // "CA_USE"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91EB1Au);  // _memcpy
    esp += 0xCu;
at91EB1D:
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx + 0x250);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x50;
    push(c, eax);
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    memory<u8>(esp + 0x9C) = u8(0x1Du);
    enter(c, esp, 0x90EDE0u, 0x91EB48u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91EB6F;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91EB68u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91EB6Fu);  // SizedStoragePool_ReturnBlock
at91EB6F:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91EB84u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    if (edi == esi) goto at91EBA2;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B68u);  // "Counter_CA_US"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x91EB9Fu);  // _memcpy
    esp += 0xCu;
at91EBA2:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x94) = u8(0x1Eu);
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, 0x41DD40u, 0x91EBBFu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == esi) goto at91EBDD;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B68u);  // "Counter_CA_US"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91EBDAu);  // _memcpy
    esp += 0xCu;
at91EBDD:
    ebx = memory<u32>(ebp + 4);
    eax = esp + 0x48;
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x90) = u8(0x1Fu);
    enter(c, esp, 0x4BF370u, 0x91EBF4u);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(ebp); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91EC03;
    enter(c, esp, 0xBF6713u, 0x91EC03u);  // LIBCRT_unmatched_00bf6713
at91EC03:
    { const u32 left = esi, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = ebp;
    if (zero) goto at91EC39;
    if (memory<u32>(esp + 0x48) != 0) goto at91EC1C;
    eax = memory<u32>(esi + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at91EC2F;
at91EC1C:
    if (memory<u32>(esi + 0xC) == 0) goto at91EC33;
    ecx = memory<u32>(esi + 0x10);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, 0xBF7FBFu, 0x91EC2Cu);  // __stricmp
    esp += 8;
at91EC2F:
    if (s32(eax) < 0) goto at91EC39;
at91EC33:
    eax = esp + 0x78;
    goto at91EC48;
at91EC39:
    edx = memory<u32>(ebp + 4);
    memory<u32>(esp + 0x3C) = edx;
    memory<u32>(esp + 0x38) = ebp;
    eax = esp + 0x38;
at91EC48:
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = memory<u32>(eax + 4);
    if (zero) goto at91EC55;
    if (ecx == ebp) goto at91EC5A;
at91EC55:
    enter(c, esp, 0xBF6713u, 0x91EC5Au);  // LIBCRT_unmatched_00bf6713
at91EC5A:
    if (esi == ebx) goto at91EC6E;
    eax = esp + 0x48;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, 0x5070C0u, 0x91EC6Au);  // STL_CaseInsensitiveStringIntMap_Index
    eax = memory<u32>(eax);
    goto at91EC70;
at91EC6E:
    eax = 0;
at91EC70:
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx + 0x178);
    ecx = memory<u32>(ecx + 0x250);
    push(c, 0);
    edx += eax;
    push(c, edx);
    edx = memory<u32>(0xE188A8u);
    eax = esp + 0x48;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, 0x90EDE0u, 0x91EC9Cu);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x1Eu);
    if (zero) goto at91ECC3;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91ECBCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91ECC3u);  // SizedStoragePool_ReturnBlock
at91ECC3:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91ECE6;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x91ECDFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91ECE6u);  // SizedStoragePool_ReturnBlock
at91ECE6:
    eax = memory<u32>(esp + 0x1C);
    if (memory<u32>(eax + 0x17C) == 0) goto at91F2E3;
    push(c, 1);
    ebp = 0;
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = ebp;
    memory<u32>(esp + 0x4C) = ebp;
    enter(c, esp, 0x41DD40u, 0x91ED0Eu);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == ebp) goto at91ED2C;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B48u);  // "Counter_CA_JP"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x91ED29u);  // _memcpy
    esp += 0xCu;
at91ED2C:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x40;
    memory<u8>(esp + 0x94) = u8(0x20u);
    memory<u32>(esp + 0x40) = ebp;
    memory<u32>(esp + 0x44) = ebp;
    enter(c, esp, 0x41DD40u, 0x91ED49u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebp) goto at91ED67;
    edx = memory<u32>(esp + 0x38);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B40u);  // "CA_JPV"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91ED64u);  // _memcpy
    esp += 0xCu;
at91ED67:
    edi = memory<u32>(esp + 0x20);
    eax = memory<u32>(edi + 0xA4);
    edi += 0xA0u;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0x90) = u8(0x21u);
    memory<u32>(esp + 0x38) = eax;
    enter(c, esp, 0x4BF370u, 0x91ED8Fu);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91ED9E;
    enter(c, esp, 0xBF6713u, 0x91ED9Eu);  // LIBCRT_unmatched_00bf6713
at91ED9E:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = edi;
    if (zero) goto at91EDD2;
    if (memory<u32>(esp + 0x40) != ebp) goto at91EDB6;
    eax = memory<u32>(esi + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at91EDC8;
at91EDB6:
    if (memory<u32>(esi + 0xC) == ebp) goto at91EDCC;
    edx = memory<u32>(esi + 0x10);
    push(c, edx);
    push(c, ebx);
    enter(c, esp, 0xBF7FBFu, 0x91EDC5u);  // __stricmp
    esp += 8;
at91EDC8:
    if (s32(eax) < s32(ebp)) goto at91EDD2;
at91EDCC:
    eax = esp + 0x78;
    goto at91EDE1;
at91EDD2:
    eax = memory<u32>(edi + 4);
    memory<u32>(esp + 0x4C) = eax;
    memory<u32>(esp + 0x48) = edi;
    eax = esp + 0x48;
at91EDE1:
    ecx = memory<u32>(eax);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(eax + 4);
    if (zero) goto at91EDEE;
    if (ecx == edi) goto at91EDF3;
at91EDEE:
    enter(c, esp, 0xBF6713u, 0x91EDF3u);  // LIBCRT_unmatched_00bf6713
at91EDF3:
    if (esi == memory<u32>(esp + 0x34)) goto at91EE09;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x5070C0u, 0x91EE05u);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91EE0B;
at91EE09:
    edi = 0;
at91EE0B:
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x38;
    push(c, edx);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x91EE1Eu);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91EE31;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91EE36;
at91EE31:
    enter(c, esp, 0xBF6713u, 0x91EE36u);  // LIBCRT_unmatched_00bf6713
at91EE36:
    ebp = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ebp + 0x17C);
    eax = memory<u32>(esi + 0x48);
    edx += edi;
    { const u32 left = edx, right = memory<u32>(eax), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x20u);
    setLow(ebx, (zero) ? 1 : 0);
    if (memory<u32>(esp + 0x3C) == 0) goto at91EE74;
    eax = memory<u32>(esp + 0x38);
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91EE6Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91EE74u);  // SizedStoragePool_ReturnBlock
at91EE74:
    { const u32 left = memory<u32>(esp + 0x44), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91EE9E;
    eax = memory<u32>(esp + 0x40);
    edx = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    enter(c, esp, 0x419CC0u, 0x91EE97u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91EE9Eu);  // SizedStoragePool_ReturnBlock
at91EE9E:
    esi = 0;
    if (u8(ebx) == 0) goto at91EF2A;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, 0x41DD40u, 0x91EEBDu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91EEDB;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B40u);  // "CA_JPV"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91EED8u);  // _memcpy
    esp += 0xCu;
at91EEDB:
    eax = memory<u32>(ebp + 0x250);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x22u);
    enter(c, esp, 0x90EDE0u, 0x91EF03u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91EF2A;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91EF23u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91EF2Au);  // SizedStoragePool_ReturnBlock
at91EF2A:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, 0x41DD40u, 0x91EF3Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == esi) goto at91EF5D;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B48u);  // "Counter_CA_JP"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91EF5Au);  // _memcpy
    esp += 0xCu;
at91EF5D:
    push(c, 1);
    esi = 0;
    push(c, 6);
    ecx = esp + 0x40;
    memory<u8>(esp + 0x94) = u8(0x23u);
    memory<u32>(esp + 0x40) = esi;
    memory<u32>(esp + 0x44) = esi;
    enter(c, esp, 0x41DD40u, 0x91EF7Cu);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    if (ebp == esi) goto at91EF9A;
    eax = memory<u32>(esp + 0x38);
    eax += 1;
    push(c, eax);
    push(c, 0xD18B38u);  // "CA_JPE"
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x91EF97u);  // _memcpy
    esp += 0xCu;
at91EF9A:
    edi = memory<u32>(esp + 0x20);
    ebx = memory<u32>(edi + 0xA4);
    ecx = esp + 0x40;
    edi += 0xA0u;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0x90) = u8(0x24u);
    enter(c, esp, 0x4BF370u, 0x91EFBEu);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(edi); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91EFCD;
    enter(c, esp, 0xBF6713u, 0x91EFCDu);  // LIBCRT_unmatched_00bf6713
at91EFCD:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = edi;
    if (zero) goto at91F007;
    if (memory<u32>(esp + 0x40) != 0) goto at91EFE6;
    eax = memory<u32>(esi + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at91EFFD;
at91EFE6:
    if (memory<u32>(esi + 0xC) == 0) goto at91F001;
    edx = memory<u32>(esi + 0x10);
    eax = memory<u32>(esp + 0x44);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7FBFu, 0x91EFFAu);  // __stricmp
    esp += 8;
at91EFFD:
    if (s32(eax) < 0) goto at91F007;
at91F001:
    eax = esp + 0x78;
    goto at91F016;
at91F007:
    ecx = memory<u32>(edi + 4);
    memory<u32>(esp + 0x4C) = ecx;
    memory<u32>(esp + 0x48) = edi;
    eax = esp + 0x48;
at91F016:
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = memory<u32>(eax + 4);
    if (zero) goto at91F023;
    if (ecx == edi) goto at91F028;
at91F023:
    enter(c, esp, 0xBF6713u, 0x91F028u);  // LIBCRT_unmatched_00bf6713
at91F028:
    if (esi == ebx) goto at91F03C;
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x5070C0u, 0x91F038u);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91F03E;
at91F03C:
    edi = 0;
at91F03E:
    ecx = memory<u32>(0xE19900u);
    eax = esp + 0x38;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x91F051u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F064;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91F069;
at91F064:
    enter(c, esp, 0xBF6713u, 0x91F069u);  // LIBCRT_unmatched_00bf6713
at91F069:
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x17C);
    ecx = memory<u32>(esi + 0x48);
    eax += edi;
    { const u32 left = eax, right = memory<u32>(ecx), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x23u);
    setLow(ebx, (zero) ? 1 : 0);
    if (ebp == 0) goto at91F0A0;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x91F099u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F0A0u);  // SizedStoragePool_ReturnBlock
at91F0A0:
    { const u32 left = memory<u32>(esp + 0x44), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F0CA;
    eax = memory<u32>(esp + 0x40);
    edx = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    enter(c, esp, 0x419CC0u, 0x91F0C3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F0CAu);  // SizedStoragePool_ReturnBlock
at91F0CA:
    ebp = 0;
    if (u8(ebx) == 0) goto at91F15A;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, 0x41DD40u, 0x91F0E9u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebp) goto at91F107;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B38u);  // "CA_JPE"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91F104u);  // _memcpy
    esp += 0xCu;
at91F107:
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(eax + 0x250);
    push(c, ebp);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    edx = memory<u32>(0xE188A8u);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x25u);
    enter(c, esp, 0x90EDE0u, 0x91F133u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F15A;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F153u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F15Au);  // SizedStoragePool_ReturnBlock
at91F15A:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, 0x41DD40u, 0x91F16Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebp) goto at91F18D;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B48u);  // "Counter_CA_JP"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91F18Au);  // _memcpy
    esp += 0xCu;
at91F18D:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x94) = u8(0x26u);
    memory<u32>(esp + 0x48) = ebp;
    memory<u32>(esp + 0x4C) = ebp;
    enter(c, esp, 0x41DD40u, 0x91F1AAu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == ebp) goto at91F1C8;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B48u);  // "Counter_CA_JP"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x91F1C5u);  // _memcpy
    esp += 0xCu;
at91F1C8:
    edi = memory<u32>(esp + 0x20);
    ebx = memory<u32>(edi + 0xA4);
    edi += 0xA0u;
    eax = esp + 0x48;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x90) = u8(0x27u);
    enter(c, esp, 0x4BF370u, 0x91F1ECu);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91F1FB;
    enter(c, esp, 0xBF6713u, 0x91F1FBu);  // LIBCRT_unmatched_00bf6713
at91F1FB:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = edi;
    if (zero) goto at91F233;
    if (memory<u32>(esp + 0x48) != ebp) goto at91F213;
    eax = memory<u32>(esi + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at91F229;
at91F213:
    if (memory<u32>(esi + 0xC) == ebp) goto at91F22D;
    ecx = memory<u32>(esi + 0x10);
    edx = memory<u32>(esp + 0x4C);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, 0xBF7FBFu, 0x91F226u);  // __stricmp
    esp += 8;
at91F229:
    if (s32(eax) < s32(ebp)) goto at91F233;
at91F22D:
    eax = esp + 0x78;
    goto at91F242;
at91F233:
    eax = memory<u32>(edi + 4);
    memory<u32>(esp + 0x3C) = eax;
    memory<u32>(esp + 0x38) = edi;
    eax = esp + 0x38;
at91F242:
    ecx = memory<u32>(eax);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(eax + 4);
    if (zero) goto at91F24F;
    if (ecx == edi) goto at91F254;
at91F24F:
    enter(c, esp, 0xBF6713u, 0x91F254u);  // LIBCRT_unmatched_00bf6713
at91F254:
    if (esi == ebx) goto at91F268;
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x5070C0u, 0x91F264u);  // STL_CaseInsensitiveStringIntMap_Index
    eax = memory<u32>(eax);
    goto at91F26A;
at91F268:
    eax = 0;
at91F26A:
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx + 0x17C);
    ecx = memory<u32>(ecx + 0x250);
    push(c, ebp);
    edx += eax;
    push(c, edx);
    edx = memory<u32>(0xE188A8u);
    eax = esp + 0x48;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, 0x90EDE0u, 0x91F295u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x26u);
    if (zero) goto at91F2BC;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F2B5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F2BCu);  // SizedStoragePool_ReturnBlock
at91F2BC:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F2E3;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91F2DCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F2E3u);  // SizedStoragePool_ReturnBlock
at91F2E3:
    eax = memory<u32>(esp + 0x1C);
    esi = 0;
    if (memory<u32>(eax + 0x180) == esi) goto at91F5B6;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, 0x41DD40u, 0x91F30Au);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == esi) goto at91F328;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD18B28u);  // "Counter_CA_HOS"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x91F325u);  // _memcpy
    esp += 0xCu;
at91F328:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x40;
    memory<u8>(esp + 0x94) = u8(0x28u);
    memory<u32>(esp + 0x40) = esi;
    memory<u32>(esp + 0x44) = esi;
    enter(c, esp, 0x41DD40u, 0x91F345u);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    if (ebp == esi) goto at91F363;
    edx = memory<u32>(esp + 0x38);
    edx += 1;
    push(c, edx);
    push(c, 0xD18B20u);  // "CA_HOS"
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x91F360u);  // _memcpy
    esp += 0xCu;
at91F363:
    esi = memory<u32>(esp + 0x20);
    eax = memory<u32>(esi + 0xA4);
    esi += 0xA0u;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0x90) = u8(0x29u);
    memory<u32>(esp + 0x38) = eax;
    enter(c, esp, 0x4BF370u, 0x91F38Bu);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    memory<u32>(esp + 0x7C) = edi;
    if (!zero) goto at91F39A;
    enter(c, esp, 0xBF6713u, 0x91F39Au);  // LIBCRT_unmatched_00bf6713
at91F39A:
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = esi;
    if (zero) goto at91F3D0;
    if (memory<u32>(esp + 0x40) != 0) goto at91F3B3;
    eax = memory<u32>(edi + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at91F3C6;
at91F3B3:
    if (memory<u32>(edi + 0xC) == 0) goto at91F3CA;
    edx = memory<u32>(edi + 0x10);
    push(c, edx);
    push(c, ebx);
    enter(c, esp, 0xBF7FBFu, 0x91F3C3u);  // __stricmp
    esp += 8;
at91F3C6:
    if (s32(eax) < 0) goto at91F3D0;
at91F3CA:
    eax = esp + 0x78;
    goto at91F3DF;
at91F3D0:
    eax = memory<u32>(esi + 4);
    memory<u32>(esp + 0x4C) = eax;
    memory<u32>(esp + 0x48) = esi;
    eax = esp + 0x48;
at91F3DF:
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = memory<u32>(eax + 4);
    if (zero) goto at91F3EC;
    if (ecx == esi) goto at91F3F1;
at91F3EC:
    enter(c, esp, 0xBF6713u, 0x91F3F1u);  // LIBCRT_unmatched_00bf6713
at91F3F1:
    if (edi == memory<u32>(esp + 0x34)) goto at91F407;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x5070C0u, 0x91F403u);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91F409;
at91F407:
    edi = 0;
at91F409:
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x38;
    push(c, edx);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x91F41Cu);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F42F;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91F434;
at91F42F:
    enter(c, esp, 0xBF6713u, 0x91F434u);  // LIBCRT_unmatched_00bf6713
at91F434:
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x180);
    ecx = memory<u32>(esi + 0x48);
    eax += edi;
    { const u32 left = eax, right = memory<u32>(ecx), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x28u);
    setLow(ebx, (zero) ? 1 : 0);
    if (ebp == 0) goto at91F46B;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x91F464u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F46Bu);  // SizedStoragePool_ReturnBlock
at91F46B:
    { const u32 left = memory<u32>(esp + 0x44), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F495;
    eax = memory<u32>(esp + 0x40);
    edx = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    enter(c, esp, 0x419CC0u, 0x91F48Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F495u);  // SizedStoragePool_ReturnBlock
at91F495:
    if (u8(ebx) == 0) goto at91F500;
    push(c, 0xD18B20u);  // "CA_HOS"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91F4A7u);  // NativeString_Assign
    esi = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(esi + 0x250);
    edx = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x2Au);
    enter(c, esp, 0x90EDE0u, 0x91F4D7u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F504;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F4F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F4FEu);  // SizedStoragePool_ReturnBlock
    goto at91F504;
at91F500:
    esi = memory<u32>(esp + 0x1C);
at91F504:
    push(c, 0xD18B28u);  // "Counter_CA_HOS"
    ecx = esp + 0x4C;
    enter(c, esp, 0x41E870u, 0x91F512u);  // NativeString_Assign
    setLow(ebx, 0x2Bu);
    push(c, 0xD18B28u);  // "Counter_CA_HOS"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x91F529u);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x20);
    push(c, 0);
    eax = esp + 0x4C;
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(0x2Cu);
    enter(c, esp, 0x5097D0u, 0x91F541u);  // Profile_GetNamedCounter
    eax += memory<u32>(esi + 0x180);
    edx = memory<u32>(esi + 0x250);
    push(c, eax);
    eax = memory<u32>(0xE188A8u);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, 0x90EDE0u, 0x91F567u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91F58D;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F586u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F58Du);  // SizedStoragePool_ReturnBlock
at91F58D:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F5B4;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91F5ADu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F5B4u);  // SizedStoragePool_ReturnBlock
at91F5B4:
    esi = 0;
at91F5B6:
    ecx = memory<u32>(esp + 0x1C);
    if (memory<u32>(ecx + 0x184) == esi) goto at91F7AB;
    push(c, 0xD18B10u);  // "Counter_CA_WOG"
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x91F5D4u);  // NativeString_Assign
    setLow(ebx, 0x2Du);
    push(c, 0xD18B08u);  // "CA_WOG"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x91F5EBu);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x78;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x2Eu);
    enter(c, esp, 0x50FC30u, 0x91F606u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F619;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91F61E;
at91F619:
    enter(c, esp, 0xBF6713u, 0x91F61Eu);  // LIBCRT_unmatched_00bf6713
at91F61E:
    edi = memory<u32>(esp + 0x20);
    esi = memory<u32>(esi + 0x48);
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x5097D0u, 0x91F631u);  // Profile_GetNamedCounter
    ebp = memory<u32>(esp + 0x1C);
    eax += memory<u32>(ebp + 0x184);
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    { const u32 left = eax, right = memory<u32>(esi), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x7C);
    memory<u8>(esp + 0x17) = u8((zero) ? 1 : 0);
    if (eax == 0) goto at91F668;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F661u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F668u);  // SizedStoragePool_ReturnBlock
at91F668:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F68F;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91F688u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F68Fu);  // SizedStoragePool_ReturnBlock
at91F68F:
    if (memory<u8>(esp + 0x17) == 0) goto at91F6F7;
    push(c, 0xD18B08u);  // "CA_WOG"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91F6A4u);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x250);
    edx = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x2Fu);
    enter(c, esp, 0x90EDE0u, 0x91F6D0u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F6F7;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F6F0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F6F7u);  // SizedStoragePool_ReturnBlock
at91F6F7:
    push(c, 0xD18B10u);  // "Counter_CA_WOG"
    ecx = esp + 0x4C;
    enter(c, esp, 0x41E870u, 0x91F705u);  // NativeString_Assign
    setLow(ebx, 0x30u);
    push(c, 0xD18B10u);  // "Counter_CA_WOG"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x91F71Cu);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x4C;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x94) = u8(0x31u);
    enter(c, esp, 0x5097D0u, 0x91F732u);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x184);
    edx = memory<u32>(ebp + 0x250);
    push(c, eax);
    eax = memory<u32>(0xE188A8u);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, 0x90EDE0u, 0x91F758u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91F77E;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F777u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F77Eu);  // SizedStoragePool_ReturnBlock
at91F77E:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F7A5;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91F79Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F7A5u);  // SizedStoragePool_ReturnBlock
at91F7A5:
    ebp = memory<u32>(esp + 0x1C);
    goto at91F7B1;
at91F7AB:
    edi = memory<u32>(esp + 0x20);
    ebp = ecx;
at91F7B1:
    if (memory<u32>(ebp + 0x188) == 0) goto at91F9A9;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x91F7C9u);  // Game_GetEffectiveGameMode
    if (eax > 3) goto at91F9A9;
    push(c, 0xD18AF8u);  // "Counter_CA_AA"
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x91F7E0u);  // NativeString_Assign
    setLow(ebx, 0x32u);
    push(c, 0xD18AF0u);  // "CA_AA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x91F7F7u);  // NativeString_Assign
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x33u);
    enter(c, esp, 0x50FC30u, 0x91F812u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F825;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91F82A;
at91F825:
    enter(c, esp, 0xBF6713u, 0x91F82Au);  // LIBCRT_unmatched_00bf6713
at91F82A:
    esi = memory<u32>(esi + 0x48);
    eax = esp + 0x40;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x5097D0u, 0x91F839u);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x188);
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    { const u32 left = eax, right = memory<u32>(esi), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x7C);
    memory<u8>(esp + 0x17) = u8((zero) ? 1 : 0);
    if (eax == 0) goto at91F86C;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F865u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F86Cu);  // SizedStoragePool_ReturnBlock
at91F86C:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F893;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91F88Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F893u);  // SizedStoragePool_ReturnBlock
at91F893:
    if (memory<u8>(esp + 0x17) == 0) goto at91F8FA;
    push(c, 0xD18AF0u);  // "CA_AA"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91F8A8u);  // NativeString_Assign
    edx = memory<u32>(ebp + 0x250);
    eax = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    memory<u8>(esp + 0x9C) = u8(0x34u);
    enter(c, esp, 0x90EDE0u, 0x91F8D3u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F8FA;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F8F3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F8FAu);  // SizedStoragePool_ReturnBlock
at91F8FA:
    push(c, 0xD18AF8u);  // "Counter_CA_AA"
    ecx = esp + 0x4C;
    enter(c, esp, 0x41E870u, 0x91F908u);  // NativeString_Assign
    setLow(ebx, 0x35u);
    push(c, 0xD18AF8u);  // "Counter_CA_AA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x91F91Fu);  // NativeString_Assign
    push(c, 0);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0x94) = u8(0x36u);
    enter(c, esp, 0x5097D0u, 0x91F935u);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x188);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    eax = memory<u32>(ebp + 0x250);
    edx = esp + 0x80;
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x90EDE0u, 0x91F95Cu);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91F982;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91F97Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F982u);  // SizedStoragePool_ReturnBlock
at91F982:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F9A9;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91F9A2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91F9A9u);  // SizedStoragePool_ReturnBlock
at91F9A9:
    if (memory<u32>(ebp + 0x18C) == 0) goto at91FBA1;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x91F9C1u);  // Game_GetEffectiveGameMode
    if (eax > 3) goto at91FBA1;
    push(c, 0xD18AE0u);  // "Counter_CA_FA"
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x91F9D8u);  // NativeString_Assign
    setLow(ebx, 0x37u);
    push(c, 0xD18AD8u);  // "CA_FA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x91F9EFu);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x78;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x38u);
    enter(c, esp, 0x50FC30u, 0x91FA0Au);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91FA1D;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91FA22;
at91FA1D:
    enter(c, esp, 0xBF6713u, 0x91FA22u);  // LIBCRT_unmatched_00bf6713
at91FA22:
    esi = memory<u32>(esi + 0x48);
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x5097D0u, 0x91FA31u);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x18C);
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    { const u32 left = eax, right = memory<u32>(esi), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x7C);
    memory<u8>(esp + 0x17) = u8((zero) ? 1 : 0);
    if (eax == 0) goto at91FA64;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FA5Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FA64u);  // SizedStoragePool_ReturnBlock
at91FA64:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FA8B;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FA84u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FA8Bu);  // SizedStoragePool_ReturnBlock
at91FA8B:
    if (memory<u8>(esp + 0x17) == 0) goto at91FAF3;
    push(c, 0xD18AD8u);  // "CA_FA"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91FAA0u);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x250);
    edx = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x39u);
    enter(c, esp, 0x90EDE0u, 0x91FACCu);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FAF3;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FAECu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FAF3u);  // SizedStoragePool_ReturnBlock
at91FAF3:
    push(c, 0xD18AE0u);  // "Counter_CA_FA"
    ecx = esp + 0x4C;
    enter(c, esp, 0x41E870u, 0x91FB01u);  // NativeString_Assign
    setLow(ebx, 0x3Au);
    push(c, 0xD18AE0u);  // "Counter_CA_FA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x91FB18u);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x4C;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x94) = u8(0x3Bu);
    enter(c, esp, 0x5097D0u, 0x91FB2Eu);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x18C);
    edx = memory<u32>(ebp + 0x250);
    push(c, eax);
    eax = memory<u32>(0xE188A8u);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, 0x90EDE0u, 0x91FB54u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91FB7A;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FB73u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FB7Au);  // SizedStoragePool_ReturnBlock
at91FB7A:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FBA1;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FB9Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FBA1u);  // SizedStoragePool_ReturnBlock
at91FBA1:
    eax = memory<u32>(0xE188A8u);
    if (memory<u32>(eax + 0x1FE4) == 0) goto at91FF24;
    if (memory<u8>(eax + 0x218C) != 0) goto at91FF24;
    ecx = memory<u32>(0xF8A2FCu);
    if (memory<u8>(ecx + 0x4D) == 0) goto at91FF24;
    ecx = memory<u32>(esp + 0x24);
    enter(c, esp, 0x90BF50u, 0x91FBD9u);  // MissionProgress_SumMultiScores
    edx = memory<u32>(esp + 0x1C);
    ebx = eax;
    ebx += memory<u32>(edx + 0x1E0);
    ecx = edi;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, 0x574050u, 0x91FBF0u);  // SessionFilter_ReadRankSetting
    eax = u8(eax);
    memory<u32>(esp + 0x38) = eax;
    ebp = 0;
    esp = esp;
at91FC00:
    push(c, 0xCEF15Cu);  // "RANK"
    ecx = esp + 0x4C;
    enter(c, esp, 0x41E870u, 0x91FC0Eu);  // NativeString_Assign
    edi = memory<u32>(esp + 0x18);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    edi |= 0x100u;
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x3Cu);
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x50FC30u, 0x91FC37u);  // AwardTable_FindRecord
    ecx = memory<u32>(eax + 0x48);
    if (ecx == 0) goto at91FCA6;
    eax = memory<u32>(eax + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at91FCA6;
    push(c, 0xCEF15Cu);  // "RANK"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91FC58u);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x78;
    edi |= 0x200u;
    push(c, edx);
    ecx += 0x10u;
    memory<u32>(esp + 0x90) = 0x3Du;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x50FC30u, 0x91FC80u);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == 0) goto at91FC95;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at91FC9A;
at91FC95:
    enter(c, esp, 0xBF6713u, 0x91FC9Au);  // LIBCRT_unmatched_00bf6713
at91FC9A:
    eax = memory<u32>(esi + 0x48);
    if (s32(memory<u32>(eax + ebp * 4)) > s32(ebx)) goto at91FCA6;
    setLow(ebx, 1);
    goto at91FCA8;
at91FCA6:
    setLow(ebx, 0);
at91FCA8:
    { const u32 result = u32(edi & 0x200u); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0x3Cu;
    if (zero) goto at91FCE4;
    ecx = memory<u32>(esp + 0x7C);
    edi &= 0xFFFFFDFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x18) = edi;
    if (zero) goto at91FCE4;
    eax = memory<u32>(esp + 0x78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FCDDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FCE4u);  // SizedStoragePool_ReturnBlock
at91FCE4:
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 4;
    if (zero) goto at91FD20;
    ecx = memory<u32>(esp + 0x4C);
    edi &= 0xFFFFFEFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x18) = edi;
    if (zero) goto at91FD20;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FD19u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FD20u);  // SizedStoragePool_ReturnBlock
at91FD20:
    if (u8(ebx) == 0) goto at91FD30;
    ebx = memory<u32>(esp + 0x40);
    ebp += 1;
    goto at91FC00;
at91FD30:
    if (s32(memory<u32>(esp + 0x38)) >= s32(ebp)) goto at91FF24;
    push(c, 0xCEF15Cu);  // "RANK"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91FD48u);  // NativeString_Assign
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x250);
    push(c, 0);
    push(c, ebp);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x3Eu);
    enter(c, esp, 0x90EDE0u, 0x91FD77u);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FD9E;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FD97u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FD9Eu);  // SizedStoragePool_ReturnBlock
at91FD9E:
    push(c, 0xD18AD0u);  // "RANK_FR"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91FDACu);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x78;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x3Fu);
    enter(c, esp, 0x50FC30u, 0x91FDC7u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91FDDA;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91FDDF;
at91FDDA:
    enter(c, esp, 0xBF6713u, 0x91FDDFu);  // LIBCRT_unmatched_00bf6713
at91FDDF:
    edx = memory<u32>(esi + 0x48);
    { const u32 left = ebp, right = memory<u32>(edx), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x7C);
    setLow(ebx, (zero) ? 1 : 0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FE0E;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FE07u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FE0Eu);  // SizedStoragePool_ReturnBlock
at91FE0E:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = esp + 0x78;
    if (zero) goto at91FE4F;
    push(c, 0xD18AD0u);  // "RANK_FR"
    enter(c, esp, 0x41E870u, 0x91FE20u);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx + 0x250);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x21A0);
    memory<u8>(esp + 0x98) = u8(0x40u);
    push(c, edx);
    goto at91FEF8;
at91FE4F:
    push(c, 0xCF5678u);  // "RANK_SR"
    enter(c, esp, 0x41E870u, 0x91FE59u);  // NativeString_Assign
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x41u);
    enter(c, esp, 0x50FC30u, 0x91FE74u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91FE87;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91FE8C;
at91FE87:
    enter(c, esp, 0xBF6713u, 0x91FE8Cu);  // LIBCRT_unmatched_00bf6713
at91FE8C:
    eax = memory<u32>(esi + 0x48);
    { const u32 left = ebp, right = memory<u32>(eax), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x7C);
    setLow(ebx, (zero) ? 1 : 0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FEBB;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FEB4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FEBBu);  // SizedStoragePool_ReturnBlock
at91FEBB:
    if (u8(ebx) == 0) goto at91FF24;
    push(c, 0xCF5678u);  // "RANK_SR"
    ecx = esp + 0x7C;
    enter(c, esp, 0x41E870u, 0x91FECDu);  // NativeString_Assign
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x250);
    push(c, 0);
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    memory<u8>(esp + 0x98) = u8(0x42u);
    push(c, eax);
at91FEF8:
    enter(c, esp, 0x90EDE0u, 0x91FEFDu);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FF24;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FF1Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FF24u);  // SizedStoragePool_ReturnBlock
at91FF24:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(3);
    if (zero) goto at91FF4B;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FF44u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FF4Bu);  // SizedStoragePool_ReturnBlock
at91FF4B:
    ecx = memory<u32>(esp + 0x6C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(2);
    if (zero) goto at91FF72;
    eax = memory<u32>(esp + 0x68);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FF6Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FF72u);  // SizedStoragePool_ReturnBlock
at91FF72:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(1);
    if (zero) goto at91FF99;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FF92u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FF99u);  // SizedStoragePool_ReturnBlock
at91FF99:
    ecx = memory<u32>(esp + 0x74);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0);
    if (zero) goto at91FFC0;
    eax = memory<u32>(esp + 0x70);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x91FFB9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FFC0u);  // SizedStoragePool_ReturnBlock
at91FFC0:
    eax = memory<u32>(esp + 0x64);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at91FFEA;
    edx = memory<u32>(esp + 0x60);
    push(c, 1);
    edx += 1;
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x91FFE3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x91FFEAu);  // SizedStoragePool_ReturnBlock
at91FFEA:
    ecx = memory<u32>(esp + 0x84);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x91D780, "auto_menu", "MissionScoreRecord_EvaluateCampaignAwards", enter_91D780},
};
const bool installed = install(rows);
}  // namespace
}
