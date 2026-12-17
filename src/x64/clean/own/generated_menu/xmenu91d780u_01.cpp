// xmenu91d780u_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu91d780u_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    push(c, game::exe::fn::eh::BSP_MissionScoreRecord_EvaluateCampaignAwards);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x74u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebp = 0;
    memory<u32>(esp + 0x14) = ebp;
    ebx = memory<u32>(game::exe::var::theGame);
    push(c, edi);
    push(c, 1);
    memory<u32>(esp + 0x20) = ecx;
    ebx += 0x2198u;
    push(c, 3);
    ecx = esp + 0x68;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x68) = ebp;
    memory<u32>(esp + 0x6C) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x51);  // NativeString_Resize
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esp + 0x60);
    if (zero) goto at91D7EF;
    ecx = esi + 1;
    push(c, ecx);
    push(c, game::exe::var::text::USN);  // "USN"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x6C);  // _memcpy
    esp += 0xCu;
at91D7EF:
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x78;
    memory<u32>(esp + 0x94) = ebp;
    memory<u32>(esp + 0x78) = ebp;
    memory<u32>(esp + 0x7C) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x8B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x74);
    if (eax == ebp) goto at91D829;
    edx = memory<u32>(esp + 0x70);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::USN0);  // "USN0"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xA6);  // _memcpy
    esp += 0xCu;
at91D829:
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x60;
    memory<u8>(esp + 0x94) = u8(1);
    memory<u32>(esp + 0x60) = ebp;
    memory<u32>(esp + 0x64) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xC6);  // NativeString_Resize
    eax = memory<u32>(esp + 0x5C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x58);
    if (zero) goto at91D864;
    ecx = edi + 1;
    push(c, ecx);
    push(c, game::exe::var::text::IJN);  // "IJN"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xE1);  // _memcpy
    esp += 0xCu;
at91D864:
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x70;
    memory<u8>(esp + 0x94) = u8(2);
    memory<u32>(esp + 0x70) = ebp;
    memory<u32>(esp + 0x74) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x101);  // NativeString_Resize
    eax = memory<u32>(esp + 0x6C);
    if (eax == ebp) goto at91D89F;
    edx = memory<u32>(esp + 0x68);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::IJN0);  // "IJN0"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x11C);  // _memcpy
    esp += 0xCu;
at91D89F:
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    eax = memory<u32>(game::exe::var::theGame);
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x152);  // NativeString_Substring
    edx = esp + 0x60;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x90) = u8(5);
    memory<u32>(esp + 0x1C) = 1;
    enter(c, esp, game::exe::fn::menu::equalNames, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x16E);  // NativeString_EqualsInsensitive
    if (u8(eax) != 0) goto at91D91F;
    push(c, edi);
    push(c, ebp);
    eax = esp + 0x80;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x183);  // NativeString_Substring
    ecx = esp + 0x58;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x1C) = 3;
    enter(c, esp, game::exe::fn::menu::equalNames, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x197);  // NativeString_EqualsInsensitive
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1C5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1CC);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1FB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x202);  // SizedStoragePool_ReturnBlock
at91D982:
    if (u8(ebx) == 0) goto at91E15F;
    push(c, game::exe::var::text::CA_OF);  // "CA_OF"
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x1A) = u8(1);
    memory<u8>(esp + 0x1B) = u8(1);
    memory<u8>(esp + 0x18) = u8(1);
    memory<u8>(esp + 0x19) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x22C);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x48;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(6);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x247);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91D9DA;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91D9DF;
at91D9DA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x25F);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x288);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x28F);  // SizedStoragePool_ReturnBlock
at91DA0F:
    push(c, game::exe::var::text::CA_CJM);  // "CA_CJM"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x29D);  // NativeString_Assign
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(7);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2B8);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91DA4B;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91DA50;
at91DA4B:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2D0);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x300);  // SizedStoragePool_ReturnBlock
at91DA80:
    push(c, game::exe::var::text::CA_SA);  // "CA_SA"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x30E);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x48;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(8);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x329);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91DABC;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91DAC1;
at91DABC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x341);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x36A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x371);  // SizedStoragePool_ReturnBlock
at91DAF1:
    push(c, game::exe::var::text::CA_CUM);  // "CA_CUM"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x37F);  // NativeString_Assign
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(9);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x39A);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91DB2D;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91DB32;
at91DB2D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x3B2);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x3D7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x3DE);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x3FA);  // NativeString_ConcatInt
    esi = eax;
    memory<u32>(esp + 0x18) |= 4;
    memory<u8>(esp + 0x8C) = u8(0xAu);
    goto at91DBA7;
at91DB8B:
    edx = esp + 0x7C;
    push(c, edx);
    ecx = esp + 0x68;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x419);  // NativeString_ConcatInt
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x43D);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at91DBD8;
    ecx = memory<u32>(esp + 0x50);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x54);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x455);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x487);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x48E);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x4BD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x4C4);  // SizedStoragePool_ReturnBlock
at91DC44:
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x28);
    enter(c, esp, game::exe::fn::script::STL_MissionScoreMap_Index_00594a70, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x4D2);  // STL_MissionScoreMap_Index_00594a70
    { const u32 left = memory<u32>(esp + 0x54), right = 0, result = u32(left - right); zero = result == 0; }
    esi = eax;
    eax = memory<u32>(esp + 0x54);
    if (!zero) goto at91DC64;
    eax = game::exe::var::data::data_F899A0;
at91DC64:
    edx = memory<u32>(esi + 0x26C);
    ecx = memory<u32>(esi + 0x270);
    push(c, edx);
    edx = memory<u32>(esi + 0x274);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    push(c, game::exe::var::text::Campaign_Finish_s_d_d_d);  // "Campaign Finish %s %d%d%d"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x504);
    ecx = memory<u32>(esp + 0x44);
    esp += 0x14u;
    push(c, 0);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_MatchesAtOffset, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x517);  // NativeString_MatchesAtOffset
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x5C4);  // NativeString_ConcatInt
    esi = eax;
    memory<u32>(esp + 0x18) |= 0x10u;
    memory<u8>(esp + 0x8C) = u8(0xCu);
    goto at91DD71;
at91DD55:
    ecx = esp + 0x7C;
    push(c, ecx);
    ecx = esp + 0x60;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x5E3);  // NativeString_ConcatInt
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x605);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at91DDA2;
    eax = memory<u32>(esp + 0x50);
    ecx = memory<u32>(esi + 4);
    esi = memory<u32>(esp + 0x54);
    push(c, eax);
    push(c, ecx);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x61D);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x655);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x65C);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x68B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x692);  // SizedStoragePool_ReturnBlock
at91DE12:
    ecx = memory<u32>(esp + 0x24);
    edx = esp + 0x50;
    push(c, edx);
    enter(c, esp, game::exe::fn::script::STL_MissionScoreMap_Index_00594a70, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x6A0);  // STL_MissionScoreMap_Index_00594a70
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    eax = esi;
    if (!zero) goto at91DE2D;
    eax = game::exe::var::data::data_F899A0;
at91DE2D:
    ecx = memory<u32>(edi + 0x26C);
    edx = memory<u32>(edi + 0x270);
    push(c, ecx);
    ecx = memory<u32>(edi + 0x274);
    push(c, edx);
    push(c, ecx);
    push(c, eax);
    push(c, game::exe::var::text::Campaign_Finish_s_d_d_d);  // "Campaign Finish %s %d%d%d"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x6CD);
    esp += 0x14u;
    if (esi != 0) goto at91DE59;
    esi = game::exe::var::data::data_F899A0;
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x7BB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91DF59;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_SA);  // "CA_SA"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x7D6);  // _memcpy
    esp += 0xCu;
at91DF59:
    edi = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(edi + 0x250);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x50;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0xEu);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x805);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91DFB2;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x825);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x82C);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x852);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91DFF0;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::CA_CUM);  // "CA_CUM"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x86D);  // _memcpy
    esp += 0xCu;
at91DFF0:
    eax = memory<u32>(edi + 0x250);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0xFu);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x898);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E03F;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x8B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x8BF);  // SizedStoragePool_ReturnBlock
at91E03F:
    if (memory<u8>(esp + 0x16) == 0) goto at91E0CC;
    push(c, 1);
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x8DF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E07D;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_OF);  // "CA_OF"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x8FA);  // _memcpy
    esp += 0xCu;
at91E07D:
    ecx = memory<u32>(edi + 0x250);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x50;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x10u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x925);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E0CC;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x945);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x94C);  // SizedStoragePool_ReturnBlock
at91E0CC:
    if (memory<u8>(esp + 0x17) == 0) goto at91E15F;
    push(c, 1);
    esi = 0;
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x96E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E10C;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::CA_CJM);  // "CA_CJM"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x989);  // _memcpy
    esp += 0xCu;
at91E10C:
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(eax + 0x250);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x11u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x9B8);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E15F;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x9D8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x9DF);  // SizedStoragePool_ReturnBlock
at91E15F:
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x9EA);  // Game_GetEffectiveGameMode
    ebp = 0;
    push(c, 1);
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xA09);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x48);
    if (zero) goto at91E1A7;
    eax = ebx + 1;
    push(c, eax);
    push(c, game::exe::var::text::CA_IC);  // "CA_IC"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xA24);  // _memcpy
    esp += 0xCu;
at91E1A7:
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x12u);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xA42);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == ebp) goto at91E1D8;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at91E1DD;
at91E1D8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xA5D);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xA7B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xA82);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xAA7);  // LIBCRT_unmatched_00bf6713
at91E227:
    if (edi == esi) goto at91E2E0;
    if (ebx != 0) goto at91E238;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xAB8);  // LIBCRT_unmatched_00bf6713
at91E238:
    if (edi != memory<u32>(ebx + 4)) goto at91E242;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xAC2);  // LIBCRT_unmatched_00bf6713
at91E242:
    eax = memory<u32>(edi + 0x1A8);
    eax &= ebp;
    if (eax == ebp) goto at91E2C2;
    if (edi != memory<u32>(ebx + 4)) goto at91E258;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xAD8);  // LIBCRT_unmatched_00bf6713
at91E258:
    ecx = memory<u32>(esp + 0x30);
    esi = memory<u32>(ecx + 4);
    if (esi != 0) goto at91E268;
    esi = game::exe::var::data::data_F899A0;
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xB2B);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::shared::fn_581290, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xB4F);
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xB77);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x48);
    if (zero) goto at91E315;
    eax = ebp + 1;
    push(c, eax);
    push(c, game::exe::var::text::CA_IC);  // "CA_IC"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xB92);  // _memcpy
    esp += 0xCu;
at91E315:
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x13u);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xBB0);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebx) goto at91E343;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91E348;
at91E343:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xBC8);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xBEC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xBF3);  // SizedStoragePool_ReturnBlock
at91E373:
    if (u8(ebx) == 0) goto at91E406;
    push(c, 1);
    esi = 0;
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xC12);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E3B0;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_IC);  // "CA_IC"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xC2D);  // _memcpy
    esp += 0xCu;
at91E3B0:
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x1C);
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(edx + 0x250);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x14u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xC5F);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E406;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xC7F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xC86);  // SizedStoragePool_ReturnBlock
at91E406:
    ebp = 0;
    push(c, 1);
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xCA1);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x48);
    if (zero) goto at91E43F;
    edx = ebx + 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_VR);  // "CA_VR"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xCBC);  // _memcpy
    esp += 0xCu;
at91E43F:
    ecx = memory<u32>(game::exe::var::mission::awards);
    eax = esp + 0x48;
    push(c, eax);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x15u);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xCDA);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == ebp) goto at91E470;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at91E475;
at91E470:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xCF5);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xD13);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xD1A);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xD40);  // LIBCRT_unmatched_00bf6713
at91E4C0:
    if (edi == esi) goto at91E572;
    if (ebx != 0) goto at91E4D1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xD51);  // LIBCRT_unmatched_00bf6713
at91E4D1:
    if (edi != memory<u32>(ebx + 4)) goto at91E4DB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xD5B);  // LIBCRT_unmatched_00bf6713
at91E4DB:
    edx = memory<u32>(edi + 0x1A8);
    edx &= ebp;
    if (edx == ebp) goto at91E554;
    if (edi != memory<u32>(ebx + 4)) goto at91E4F1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xD71);  // LIBCRT_unmatched_00bf6713
at91E4F1:
    eax = memory<u32>(esp + 0x30);
    esi = memory<u32>(eax + 4);
    if (esi != 0) goto at91E501;
    esi = game::exe::var::data::data_F899A0;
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xDBD);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::shared::fn_581290, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xDE1);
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xE09);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x48);
    if (zero) goto at91E5A7;
    eax = ebp + 1;
    push(c, eax);
    push(c, game::exe::var::text::CA_VR);  // "CA_VR"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xE24);  // _memcpy
    esp += 0xCu;
at91E5A7:
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x16u);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xE42);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebx) goto at91E5D5;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91E5DA;
at91E5D5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xE5A);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xE7E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xE85);  // SizedStoragePool_ReturnBlock
at91E605:
    if (u8(ebx) == 0) goto at91E698;
    push(c, 1);
    esi = 0;
    push(c, 5);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xEA4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E642;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_VR);  // "CA_VR"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xEBF);  // _memcpy
    esp += 0xCu;
at91E642:
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x1C);
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(edx + 0x250);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x17u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xEF1);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E698;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xF11);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xF18);  // SizedStoragePool_ReturnBlock
at91E698:
    ecx = memory<u32>(game::exe::var::networkSession);
    if (ecx == 0) goto at91FF24;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x198);
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xF30);
    if (u8(eax) == 0) goto at91FF24;
    ecx = memory<u32>(esp + 0x1C);
    esi = 0;
    if (memory<u32>(ecx + 0x178) == esi) goto at91ECE6;
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xF5F);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == esi) goto at91E6FD;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Counter_CA_US);  // "Counter_CA_US"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xF7A);  // _memcpy
    esp += 0xCu;
at91E6FD:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x94) = u8(0x18u);
    memory<u32>(esp + 0x38) = esi;
    memory<u32>(esp + 0x3C) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xF9A);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x34);
    if (ebp == esi) goto at91E738;
    eax = memory<u32>(esp + 0x30);
    eax += 1;
    push(c, eax);
    push(c, game::exe::var::text::CA_USV);  // "CA_USV"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xFB5);  // _memcpy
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
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xFE4);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(edi); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91E773;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0xFF3);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x101C);  // __stricmp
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x104A);  // LIBCRT_unmatched_00bf6713
at91E7CA:
    if (esi == memory<u32>(esp + 0x2C)) goto at91E7E0;
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x105C);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91E7E2;
at91E7E0:
    edi = 0;
at91E7E2:
    ecx = memory<u32>(game::exe::var::mission::awards);
    eax = esp + 0x30;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1075);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91E808;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91E80D;
at91E808:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x108D);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x10BD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x10C4);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x10E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x10EE);  // SizedStoragePool_ReturnBlock
at91E86E:
    if (u8(ebx) == 0) goto at91E8FE;
    push(c, 1);
    esi = 0;
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x110D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91E8AB;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::CA_USV);  // "CA_USV"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1128);  // _memcpy
    esp += 0xCu;
at91E8AB:
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(eax + 0x250);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x1Au);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1157);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91E8FE;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1177);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x117E);  // SizedStoragePool_ReturnBlock
at91E8FE:
    eax = memory<u32>(esp + 0x1C);
    ebx = 0;
    if (memory<u32>(eax + 0x178) == ebx) goto at91EA6B;
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x11A5);  // NativeString_Resize
    edi = memory<u32>(esp + 0x44);
    if (edi == ebx) goto at91E943;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Counter_CA_US);  // "Counter_CA_US"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x11C0);  // _memcpy
    esp += 0xCu;
at91E943:
    memory<u32>(esp + 0x18) |= 0x40u;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x94) = u8(0x1Bu);
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x11E5);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at91E983;
    edx = memory<u32>(esp + 0x30);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_USE);  // "CA_USE"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1200);  // _memcpy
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
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x122D);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91E9BC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x123C);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1263);  // __stricmp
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1291);  // LIBCRT_unmatched_00bf6713
at91EA11:
    if (esi == memory<u32>(esp + 0x3C)) goto at91EA27;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x12A3);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91EA29;
at91EA27:
    edi = 0;
at91EA29:
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x30;
    push(c, edx);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x12BC);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebx) goto at91EA4F;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91EA54;
at91EA4F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x12D4);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1323);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x132A);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x135B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1362);  // SizedStoragePool_ReturnBlock
at91EAE2:
    if (u8(ebx) == 0) goto at91EB6F;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x137F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91EB1D;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_USE);  // "CA_USE"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x139A);  // _memcpy
    esp += 0xCu;
at91EB1D:
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx + 0x250);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x50;
    push(c, eax);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    memory<u8>(esp + 0x9C) = u8(0x1Du);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x13C8);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91EB6F;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x13E8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x13EF);  // SizedStoragePool_ReturnBlock
at91EB6F:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1404);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    if (edi == esi) goto at91EBA2;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Counter_CA_US);  // "Counter_CA_US"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x141F);  // _memcpy
    esp += 0xCu;
at91EBA2:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x94) = u8(0x1Eu);
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x143F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == esi) goto at91EBDD;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Counter_CA_US);  // "Counter_CA_US"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x145A);  // _memcpy
    esp += 0xCu;
at91EBDD:
    ebx = memory<u32>(ebp + 4);
    eax = esp + 0x48;
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x90) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1474);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(ebp); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91EC03;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1483);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x14AC);  // __stricmp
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x14DA);  // LIBCRT_unmatched_00bf6713
at91EC5A:
    if (esi == ebx) goto at91EC6E;
    eax = esp + 0x48;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x14EA);  // STL_CaseInsensitiveStringIntMap_Index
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
    edx = memory<u32>(game::exe::var::theGame);
    eax = esp + 0x48;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x151C);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x1Eu);
    if (zero) goto at91ECC3;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x153C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1543);  // SizedStoragePool_ReturnBlock
at91ECC3:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91ECE6;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x155F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1566);  // SizedStoragePool_ReturnBlock
at91ECE6:
    eax = memory<u32>(esp + 0x1C);
    if (memory<u32>(eax + 0x17C) == 0) goto at91F2E3;
    push(c, 1);
    ebp = 0;
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = ebp;
    memory<u32>(esp + 0x4C) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x158E);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == ebp) goto at91ED2C;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Counter_CA_JP);  // "Counter_CA_JP"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x15A9);  // _memcpy
    esp += 0xCu;
at91ED2C:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x40;
    memory<u8>(esp + 0x94) = u8(0x20u);
    memory<u32>(esp + 0x40) = ebp;
    memory<u32>(esp + 0x44) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x15C9);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebp) goto at91ED67;
    edx = memory<u32>(esp + 0x38);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_JPV);  // "CA_JPV"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x15E4);  // _memcpy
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
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x160F);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91ED9E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x161E);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1645);  // __stricmp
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1673);  // LIBCRT_unmatched_00bf6713
at91EDF3:
    if (esi == memory<u32>(esp + 0x34)) goto at91EE09;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1685);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91EE0B;
at91EE09:
    edi = 0;
at91EE0B:
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x38;
    push(c, edx);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x169E);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == ebp) goto at91EE31;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91EE36;
at91EE31:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x16B6);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x16ED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x16F4);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1717);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x171E);  // SizedStoragePool_ReturnBlock
at91EE9E:
    esi = 0;
    if (u8(ebx) == 0) goto at91EF2A;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = esi;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x173D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == esi) goto at91EEDB;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::CA_JPV);  // "CA_JPV"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1758);  // _memcpy
    esp += 0xCu;
at91EEDB:
    eax = memory<u32>(ebp + 0x250);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, esi);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x22u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1783);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91EF2A;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x17A3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x17AA);  // SizedStoragePool_ReturnBlock
at91EF2A:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x17BF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == esi) goto at91EF5D;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Counter_CA_JP);  // "Counter_CA_JP"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x17DA);  // _memcpy
    esp += 0xCu;
at91EF5D:
    push(c, 1);
    esi = 0;
    push(c, 6);
    ecx = esp + 0x40;
    memory<u8>(esp + 0x94) = u8(0x23u);
    memory<u32>(esp + 0x40) = esi;
    memory<u32>(esp + 0x44) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x17FC);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    if (ebp == esi) goto at91EF9A;
    eax = memory<u32>(esp + 0x38);
    eax += 1;
    push(c, eax);
    push(c, game::exe::var::text::CA_JPE);  // "CA_JPE"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1817);  // _memcpy
    esp += 0xCu;
at91EF9A:
    edi = memory<u32>(esp + 0x20);
    ebx = memory<u32>(edi + 0xA4);
    ecx = esp + 0x40;
    edi += 0xA0u;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0x90) = u8(0x24u);
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x183E);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(edi); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91EFCD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x184D);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x187A);  // __stricmp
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x18A8);  // LIBCRT_unmatched_00bf6713
at91F028:
    if (esi == ebx) goto at91F03C;
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x18B8);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91F03E;
at91F03C:
    edi = 0;
at91F03E:
    ecx = memory<u32>(game::exe::var::mission::awards);
    eax = esp + 0x38;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x18D1);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F064;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91F069;
at91F064:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x18E9);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1919);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1920);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1943);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x194A);  // SizedStoragePool_ReturnBlock
at91F0CA:
    ebp = 0;
    if (u8(ebx) == 0) goto at91F15A;
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1969);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebp) goto at91F107;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::CA_JPE);  // "CA_JPE"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1984);  // _memcpy
    esp += 0xCu;
at91F107:
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(eax + 0x250);
    push(c, ebp);
    push(c, 1);
    edx = esp + 0x50;
    push(c, edx);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x25u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x19B3);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F15A;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x19D3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x19DA);  // SizedStoragePool_ReturnBlock
at91F15A:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x19EF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebp) goto at91F18D;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Counter_CA_JP);  // "Counter_CA_JP"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1A0A);  // _memcpy
    esp += 0xCu;
at91F18D:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x94) = u8(0x26u);
    memory<u32>(esp + 0x48) = ebp;
    memory<u32>(esp + 0x4C) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1A2A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == ebp) goto at91F1C8;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Counter_CA_JP);  // "Counter_CA_JP"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1A45);  // _memcpy
    esp += 0xCu;
at91F1C8:
    edi = memory<u32>(esp + 0x20);
    ebx = memory<u32>(edi + 0xA4);
    edi += 0xA0u;
    eax = esp + 0x48;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x90) = u8(0x27u);
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1A6C);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x7C) = esi;
    if (!zero) goto at91F1FB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1A7B);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1AA6);  // __stricmp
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1AD4);  // LIBCRT_unmatched_00bf6713
at91F254:
    if (esi == ebx) goto at91F268;
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1AE4);  // STL_CaseInsensitiveStringIntMap_Index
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
    edx = memory<u32>(game::exe::var::theGame);
    eax = esp + 0x48;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1B15);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x26u);
    if (zero) goto at91F2BC;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1B35);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1B3C);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1B5C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1B63);  // SizedStoragePool_ReturnBlock
at91F2E3:
    eax = memory<u32>(esp + 0x1C);
    esi = 0;
    if (memory<u32>(eax + 0x180) == esi) goto at91F5B6;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = esi;
    memory<u32>(esp + 0x4C) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1B8A);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == esi) goto at91F328;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Counter_CA_HOS);  // "Counter_CA_HOS"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1BA5);  // _memcpy
    esp += 0xCu;
at91F328:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x40;
    memory<u8>(esp + 0x94) = u8(0x28u);
    memory<u32>(esp + 0x40) = esi;
    memory<u32>(esp + 0x44) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1BC5);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    if (ebp == esi) goto at91F363;
    edx = memory<u32>(esp + 0x38);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CA_HOS);  // "CA_HOS"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1BE0);  // _memcpy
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
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1C0B);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    memory<u32>(esp + 0x7C) = edi;
    if (!zero) goto at91F39A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1C1A);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1C43);  // __stricmp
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1C71);  // LIBCRT_unmatched_00bf6713
at91F3F1:
    if (edi == memory<u32>(esp + 0x34)) goto at91F407;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1C83);  // STL_CaseInsensitiveStringIntMap_Index
    edi = memory<u32>(eax);
    goto at91F409;
at91F407:
    edi = 0;
at91F409:
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x38;
    push(c, edx);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1C9C);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F42F;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91F434;
at91F42F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1CB4);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1CE4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1CEB);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1D0E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1D15);  // SizedStoragePool_ReturnBlock
at91F495:
    if (u8(ebx) == 0) goto at91F500;
    push(c, game::exe::var::text::CA_HOS);  // "CA_HOS"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1D27);  // NativeString_Assign
    esi = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(esi + 0x250);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x2Au);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1D57);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F504;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1D77);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1D7E);  // SizedStoragePool_ReturnBlock
    goto at91F504;
at91F500:
    esi = memory<u32>(esp + 0x1C);
at91F504:
    push(c, game::exe::var::text::Counter_CA_HOS);  // "Counter_CA_HOS"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1D92);  // NativeString_Assign
    setLow(ebx, 0x2Bu);
    push(c, game::exe::var::text::Counter_CA_HOS);  // "Counter_CA_HOS"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1DA9);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x20);
    push(c, 0);
    eax = esp + 0x4C;
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::files::BSP_Profile_GetNamedCounter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1DC1);  // Profile_GetNamedCounter
    eax += memory<u32>(esi + 0x180);
    edx = memory<u32>(esi + 0x250);
    push(c, eax);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1DE7);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91F58D;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E06);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E0D);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E2D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E34);  // SizedStoragePool_ReturnBlock
at91F5B4:
    esi = 0;
at91F5B6:
    ecx = memory<u32>(esp + 0x1C);
    if (memory<u32>(ecx + 0x184) == esi) goto at91F7AB;
    push(c, game::exe::var::text::Counter_CA_WOG);  // "Counter_CA_WOG"
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E54);  // NativeString_Assign
    setLow(ebx, 0x2Du);
    push(c, game::exe::var::text::CA_WOG);  // "CA_WOG"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E6B);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x78;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E86);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F619;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91F61E;
at91F619:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1E9E);  // LIBCRT_unmatched_00bf6713
at91F61E:
    edi = memory<u32>(esp + 0x20);
    esi = memory<u32>(esi + 0x48);
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::files::BSP_Profile_GetNamedCounter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1EB1);  // Profile_GetNamedCounter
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1EE1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1EE8);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F08);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F0F);  // SizedStoragePool_ReturnBlock
at91F68F:
    if (memory<u8>(esp + 0x17) == 0) goto at91F6F7;
    push(c, game::exe::var::text::CA_WOG);  // "CA_WOG"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F24);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x250);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x2Fu);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F50);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F6F7;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F70);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F77);  // SizedStoragePool_ReturnBlock
at91F6F7:
    push(c, game::exe::var::text::Counter_CA_WOG);  // "Counter_CA_WOG"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F85);  // NativeString_Assign
    setLow(ebx, 0x30u);
    push(c, game::exe::var::text::Counter_CA_WOG);  // "Counter_CA_WOG"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1F9C);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x4C;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x94) = u8(0x31u);
    enter(c, esp, game::exe::fn::files::BSP_Profile_GetNamedCounter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1FB2);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x184);
    edx = memory<u32>(ebp + 0x250);
    push(c, eax);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1FD8);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91F77E;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1FF7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x1FFE);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x201E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2025);  // SizedStoragePool_ReturnBlock
at91F7A5:
    ebp = memory<u32>(esp + 0x1C);
    goto at91F7B1;
at91F7AB:
    edi = memory<u32>(esp + 0x20);
    ebp = ecx;
at91F7B1:
    if (memory<u32>(ebp + 0x188) == 0) goto at91F9A9;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2049);  // Game_GetEffectiveGameMode
    if (eax > 3) goto at91F9A9;
    push(c, game::exe::var::text::Counter_CA_AA);  // "Counter_CA_AA"
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2060);  // NativeString_Assign
    setLow(ebx, 0x32u);
    push(c, game::exe::var::text::CA_AA);  // "CA_AA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2077);  // NativeString_Assign
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x33u);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2092);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91F825;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91F82A;
at91F825:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x20AA);  // LIBCRT_unmatched_00bf6713
at91F82A:
    esi = memory<u32>(esi + 0x48);
    eax = esp + 0x40;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::files::BSP_Profile_GetNamedCounter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x20B9);  // Profile_GetNamedCounter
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x20E5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x20EC);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x210C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2113);  // SizedStoragePool_ReturnBlock
at91F893:
    if (memory<u8>(esp + 0x17) == 0) goto at91F8FA;
    push(c, game::exe::var::text::CA_AA);  // "CA_AA"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2128);  // NativeString_Assign
    edx = memory<u32>(ebp + 0x250);
    eax = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    memory<u8>(esp + 0x9C) = u8(0x34u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2153);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91F8FA;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2173);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x217A);  // SizedStoragePool_ReturnBlock
at91F8FA:
    push(c, game::exe::var::text::Counter_CA_AA);  // "Counter_CA_AA"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2188);  // NativeString_Assign
    setLow(ebx, 0x35u);
    push(c, game::exe::var::text::Counter_CA_AA);  // "Counter_CA_AA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x219F);  // NativeString_Assign
    push(c, 0);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0x94) = u8(0x36u);
    enter(c, esp, game::exe::fn::files::BSP_Profile_GetNamedCounter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x21B5);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x188);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    eax = memory<u32>(ebp + 0x250);
    edx = esp + 0x80;
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x21DC);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91F982;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x21FB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2202);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2222);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2229);  // SizedStoragePool_ReturnBlock
at91F9A9:
    if (memory<u32>(ebp + 0x18C) == 0) goto at91FBA1;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2241);  // Game_GetEffectiveGameMode
    if (eax > 3) goto at91FBA1;
    push(c, game::exe::var::text::Counter_CA_FA);  // "Counter_CA_FA"
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2258);  // NativeString_Assign
    setLow(ebx, 0x37u);
    push(c, game::exe::var::text::CA_FA);  // "CA_FA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x226F);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x78;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x38u);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x228A);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91FA1D;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91FA22;
at91FA1D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x22A2);  // LIBCRT_unmatched_00bf6713
at91FA22:
    esi = memory<u32>(esi + 0x48);
    edx = esp + 0x40;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::files::BSP_Profile_GetNamedCounter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x22B1);  // Profile_GetNamedCounter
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x22DD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x22E4);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2304);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x230B);  // SizedStoragePool_ReturnBlock
at91FA8B:
    if (memory<u8>(esp + 0x17) == 0) goto at91FAF3;
    push(c, game::exe::var::text::CA_FA);  // "CA_FA"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2320);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x250);
    edx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x21A0);
    memory<u8>(esp + 0x9C) = u8(0x39u);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x234C);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FAF3;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x236C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2373);  // SizedStoragePool_ReturnBlock
at91FAF3:
    push(c, game::exe::var::text::Counter_CA_FA);  // "Counter_CA_FA"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2381);  // NativeString_Assign
    setLow(ebx, 0x3Au);
    push(c, game::exe::var::text::Counter_CA_FA);  // "Counter_CA_FA"
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2398);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x4C;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x94) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::files::BSP_Profile_GetNamedCounter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x23AE);  // Profile_GetNamedCounter
    eax += memory<u32>(ebp + 0x18C);
    edx = memory<u32>(ebp + 0x250);
    push(c, eax);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x23D4);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at91FB7A;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x23F3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x23FA);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x241A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2421);  // SizedStoragePool_ReturnBlock
at91FBA1:
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) == 0) goto at91FF24;
    if (memory<u8>(eax + 0x218C) != 0) goto at91FF24;
    ecx = memory<u32>(game::exe::var::networkSession);
    if (memory<u8>(ecx + 0x4D) == 0) goto at91FF24;
    ecx = memory<u32>(esp + 0x24);
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_SumMultiScores, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2459);  // MissionProgress_SumMultiScores
    edx = memory<u32>(esp + 0x1C);
    ebx = eax;
    ebx += memory<u32>(edx + 0x1E0);
    ecx = edi;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2470);  // SessionFilter_ReadRankSetting
    eax = u8(eax);
    memory<u32>(esp + 0x38) = eax;
    ebp = 0;
    esp = esp;
at91FC00:
    push(c, game::exe::var::text::RANK);  // "RANK"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x248E);  // NativeString_Assign
    edi = memory<u32>(esp + 0x18);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    edi |= 0x100u;
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x3Cu);
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x24B7);  // AwardTable_FindRecord
    ecx = memory<u32>(eax + 0x48);
    if (ecx == 0) goto at91FCA6;
    eax = memory<u32>(eax + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at91FCA6;
    push(c, game::exe::var::text::RANK);  // "RANK"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x24D8);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x78;
    edi |= 0x200u;
    push(c, edx);
    ecx += 0x10u;
    memory<u32>(esp + 0x90) = 0x3Du;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2500);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == 0) goto at91FC95;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at91FC9A;
at91FC95:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x251A);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x255D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2564);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2599);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x25A0);  // SizedStoragePool_ReturnBlock
at91FD20:
    if (u8(ebx) == 0) goto at91FD30;
    ebx = memory<u32>(esp + 0x40);
    ebp += 1;
    goto at91FC00;
at91FD30:
    if (s32(memory<u32>(esp + 0x38)) >= s32(ebp)) goto at91FF24;
    push(c, game::exe::var::text::RANK);  // "RANK"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x25C8);  // NativeString_Assign
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x250);
    push(c, 0);
    push(c, ebp);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(0x3Eu);
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x25F7);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FD9E;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2617);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x261E);  // SizedStoragePool_ReturnBlock
at91FD9E:
    push(c, game::exe::var::text::RANK_FR);  // "RANK_FR"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x262C);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x78;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x3Fu);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2647);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91FDDA;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at91FDDF;
at91FDDA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x265F);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2687);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x268E);  // SizedStoragePool_ReturnBlock
at91FE0E:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = esp + 0x78;
    if (zero) goto at91FE4F;
    push(c, game::exe::var::text::RANK_FR);  // "RANK_FR"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x26A0);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx + 0x250);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x80;
    push(c, eax);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x21A0);
    memory<u8>(esp + 0x98) = u8(0x40u);
    push(c, edx);
    goto at91FEF8;
at91FE4F:
    push(c, game::exe::var::text::RANK_SR);  // "RANK_SR"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x26D9);  // NativeString_Assign
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x90) = u8(0x41u);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x26F4);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at91FE87;
    edx = memory<u32>(esi + 0x4C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at91FE8C;
at91FE87:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x270C);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2734);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x273B);  // SizedStoragePool_ReturnBlock
at91FEBB:
    if (u8(ebx) == 0) goto at91FF24;
    push(c, game::exe::var::text::RANK_SR);  // "RANK_SR"
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x274D);  // NativeString_Assign
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 0x250);
    push(c, 0);
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    memory<u8>(esp + 0x98) = u8(0x42u);
    push(c, eax);
at91FEF8:
    enter(c, esp, game::exe::fn::mission::grantAward, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x277D);  // MissionScoring_GrantAward
    eax = memory<u32>(esp + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at91FF24;
    ecx = memory<u32>(esp + 0x78);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x279D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x27A4);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x27C4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x27CB);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x27EB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x27F2);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2812);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2819);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2839);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2840);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x2863);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards + 0x286A);  // SizedStoragePool_ReturnBlock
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
    {s32(game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards), "auto_menu", "MissionScoreRecord_EvaluateCampaignAwards", enter_91D780},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0091D780 = &::game::xmenu91d780u::enter_91D780; extern "C" void k3_0091D780(x32::Cpu& c) { k3a_0091D780(c); }   // K3 direct target (batch 6: adapter of this module)
