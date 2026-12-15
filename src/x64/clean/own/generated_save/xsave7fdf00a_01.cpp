// xsave7fdf00a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave7fdf00a_calls.h"
#include "../auto/plain_support.h"

namespace game::xsave7fdf00a {
namespace {
// 7FDF00
// to be polished: plain form, because: plain form asked for
void enter_7FDF00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC8FEBCu);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x7FCu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = memory<u32>(esp + 0x818);
    push(c, edi);
    esp -= 8;
    eax = esp;
    ebp = 0;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08CF0u;  // "PlayerProfile"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    edi = ecx;
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, edx, 0x7FDF45u);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebp;
    memory<u32>(esp + 0x18) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(esp + 0x20) = esp;
    ecx = edi + 0xE8;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD013BCu;  // "Version"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x28) = esp;
    enter(c, esp, eax, 0x7FDF8Au);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x18) = esp;
    ecx = edi + 0x59;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08CE8u;  // "Voice"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, 0x7FDFBAu);
    esp -= 8;
    eax = esp;
    edx = 0xD08CDCu;  // "Difficulty"
    ecx = 0;
    ebx = esp + 0x1C;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, 0x7FDFDEu);
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x5C) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    edx = 0;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    ebx = 0xD08CC8u;  // "SelectedDifficulty"
    ecx = esp + 0x24;
    memory<u32>(eax + 4) = ecx;
    push(c, ebx);
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    push(c, edx);
    ecx = esi;
    edx = memory<u32>(eax + 0xC);
    enter(c, esp, edx, 0x7FE017u);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x60) = eax;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = 1;
    esp -= 8;
    eax = esp;
    edx = 0xD08CB8u;  // "JapanNoseArt"
    ecx = 0;
    ebx = esp + 0x24;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, 0x7FE054u);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xE0) = eax;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = 1;
    esp -= 8;
    eax = esp;
    edx = 0xD08CA8u;  // "AlliedNoseArt"
    ecx = 0;
    ebx = esp + 0x24;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, 0x7FE094u);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xE4) = eax;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(esp + 0x18) = esp;
    ecx = edi + 0x68;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C7Cu;  // "SelectedMissionID"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, 0x7FE0CAu);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C9Cu;  // "DropRateTC"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE0E5u);
    if (u8(eax) == 0) goto at7FE115;
    esp -= 8;
    eax = esp;
    edx = esp + 0x1C;
    ecx = 0xD08C9Cu;  // "DropRateTC"
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    push(c, ebp);
    ecx = esi;
    enter(c, esp, edx, 0x7FE10Bu);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xEC) = eax;
at7FE115:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C90u;  // "DropRateDC"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE130u);
    if (u8(eax) == 0) goto at7FE160;
    esp -= 8;
    eax = esp;
    edx = esp + 0x1C;
    ecx = 0xD08C90u;  // "DropRateDC"
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    push(c, ebp);
    ecx = esi;
    enter(c, esp, edx, 0x7FE156u);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xF0) = eax;
at7FE160:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    ebx = 0xD08C74u;  // "Bonus"
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE17Cu);
    if (u8(eax) == 0) goto at7FE295;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE19Bu);
    eax = memory<u32>(edi + 0xB4);
    { const u32 left = memory<u32>(edi + 0xB0), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = edi + 0xAC;
    memory<u32>(esp + 0x14) = eax;
    if (carry || zero) goto at7FE1B8;
    enter(c, esp, 0xBF6713u, 0x7FE1B8u);  // LIBCRT_unmatched_00bf6713
at7FE1B8:
    eax = memory<u32>(ebx + 4);
    { const u32 left = eax, right = memory<u32>(ebx + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x28) = eax;
    if (carry || zero) goto at7FE1C9;
    enter(c, esp, 0xBF6713u, 0x7FE1C9u);  // LIBCRT_unmatched_00bf6713
at7FE1C9:
    ecx = memory<u32>(esp + 0x14);
    edx = memory<u32>(esp + 0x28);
    push(c, ecx);
    push(c, ebx);
    push(c, edx);
    push(c, ebx);
    eax = esp + 0x3C;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x4954F0u, 0x7FE1E1u);  // STL_CheckedNativeStringVector_EraseRange_004954f0
    memory<u32>(esp + 0x18) = ebp;
at7FE1E5:
    ecx = memory<u32>(esp + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE204u);
    if (u8(eax) == 0) goto at7FE28C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    edx = memory<u32>(esp + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    memory<u32>(eax) = ebp;
    ecx = esp + 0x24;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x824) = ebp;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, edx, 0x7FE24Cu);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x450540u, 0x7FE258u);  // STL_CheckedNativeStringVector_Append_00450540
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE282;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x7FE27Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FE282u);  // SizedStoragePool_ReturnBlock
at7FE282:
    memory<u32>(esp + 0x18) += 1;
    goto at7FE1E5;
at7FE28C:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0x7FE295u);
at7FE295:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C6Cu;  // "Unlocks"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE2B0u);
    ecx = memory<u32>(edi + 0x74);
    edx = memory<u32>(ecx + 4);
    ebx = edi + 0x70;
    push(c, edx);
    ecx = ebx;
    enter(c, esp, 0x4CEC60u, 0x7FE2C1u);  // NativeStringSet_EraseSubtree
    eax = memory<u32>(ebx + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(ebx + 4);
    memory<u32>(ebx + 8) = ebp;
    memory<u32>(eax) = eax;
    eax = memory<u32>(ebx + 4);
    memory<u32>(eax + 8) = eax;
    memory<u32>(esp + 0x18) = ebp;
    esp = esp;
at7FE2E0:
    ecx = memory<u32>(esp + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE2FFu);
    if (u8(eax) == 0) goto at7FE390;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    edx = memory<u32>(esp + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    memory<u32>(eax) = ebp;
    ecx = esp + 0x24;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x824) = 1;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, edx, 0x7FE34Bu);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x4D0640u, 0x7FE35Cu);  // STL_NativeStringSetCI_Insert_004D0640
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE386;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x7FE37Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FE386u);  // SizedStoragePool_ReturnBlock
at7FE386:
    memory<u32>(esp + 0x18) += 1;
    goto at7FE2E0;
at7FE390:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0x7FE399u);
    ecx = memory<u32>(edi + 0x8C);
    edx = memory<u32>(ecx + 4);
    ebx = edi + 0x88;
    push(c, edx);
    ecx = ebx;
    enter(c, esp, 0x4CEC60u, 0x7FE3B0u);  // NativeStringSet_EraseSubtree
    eax = memory<u32>(ebx + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(ebx + 4);
    memory<u32>(ebx + 8) = ebp;
    memory<u32>(eax) = eax;
    ebx = memory<u32>(ebx + 4);
    memory<u32>(ebx + 8) = ebx;
    enter(c, esp, 0x4C1E90u, 0x7FE3C9u);  // ProfileHintsOwner_GetSingleton
    if (memory<u32>(eax + 8) == ebp) goto at7FE3D6;
    ecx = edi + 8;
    enter(c, esp, 0x4D05E0u, 0x7FE3D6u);  // PooledStringList_ClearStorage
at7FE3D6:
    esp -= 8;
    eax = esp;
    ebx = 0xD08C50u;  // "AllSeenHints"
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, edx, 0x7FE3F2u);
    if (u8(eax) == 0) goto at7FE502;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, edx, 0x7FE411u);
    memory<u32>(esp + 0x18) = ebp;
at7FE415:
    ecx = memory<u32>(esp + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE434u);
    if (u8(eax) == 0) goto at7FE4E8;
    ecx = 0;
    memory<u32>(esp + 0x1C) = ecx;
    memory<u32>(esp + 0x20) = ecx;
    edx = memory<u32>(esp + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ecx;
    memory<u32>(esp + 0x18) = esp;
    ecx = esp + 0x24;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x824) = 2;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, edx, 0x7FE482u);
    ebx = memory<u32>(edi + 0xC);
    ecx = memory<u32>(ebx + 4);
    ebp = edi + 8;
    eax = esp + 0x1C;
    push(c, eax);
    push(c, ecx);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, 0x4CE6F0u, 0x7FE499u);  // NativeRenderResourceAliasNode_AllocateCopy
    push(c, 1);
    ecx = ebp;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, 0x4CE780u, 0x7FE4A6u);  // NativeAliasList_GrowCount
    eax = memory<u32>(esp + 0x14);
    memory<u32>(ebx + 4) = eax;
    ecx = memory<u32>(eax + 4);
    memory<u32>(ecx) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE4DC;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x7FE4D5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FE4DCu);  // SizedStoragePool_ReturnBlock
at7FE4DC:
    memory<u32>(esp + 0x18) += 1;
    ebp = 0;
    goto at7FE415;
at7FE4E8:
    if (memory<u32>(edi + 0x10) <= 0x3E8u) goto at7FE4F9;
    ecx = edi + 8;
    enter(c, esp, 0x4D05E0u, 0x7FE4F9u);  // PooledStringList_ClearStorage
at7FE4F9:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0x7FE502u);
at7FE502:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C3Cu;  // "SavedLobbyFilters"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE51Du);
    if (u8(eax) != 0) goto at7FE5BE;
    memory<u32>(edi + 0x20) = ebp;
    memory<u32>(edi + 0x24) = ebp;
    memory<u32>(edi + 0x28) = ebp;
    memory<u32>(edi + 0x2C) = 9;
    ecx = memory<u32>(edi + 0x18);
    eax = memory<u32>(ecx);
    ebx = edi + 0x14;
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(ebx + 4);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx + 8) = ebp;
    if (zero) goto at7FE568;
    ecx = ecx;
at7FE550:
    ecx = memory<u32>(eax);
    push(c, eax);
    memory<u32>(esp + 0x18) = ecx;
    enter(c, esp, 0xBF65ACu, 0x7FE55Cu);  // _free
    eax = memory<u32>(esp + 0x18);
    esp += 4;
    if (eax != memory<u32>(ebx + 4)) goto at7FE550;
at7FE568:
    memory<u32>(esp + 0x18) = ebp;
    esp = esp;
at7FE570:
    ebp = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebp + 4);
    { const u32 left = memory<u32>(esp + 0x18), right = 5, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    eax = esp + 0x27;
    push(c, eax);
    push(c, ecx);
    setLow(edx, (less) ? 1 : 0);
    push(c, ebp);
    ecx = ebx;
    memory<u8>(esp + 0x33) = u8(u8(edx));
    enter(c, esp, 0x7F8390u, 0x7FE590u);  // AllocateNativeFileblockGateNode
    push(c, 1);
    ecx = ebx;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, 0x7FA3A0u, 0x7FE59Du);  // STL_list_GrowSizeChecked_007fa3a0
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(ebp + 4) = ecx;
    eax = memory<u32>(ecx + 4);
    memory<u32>(eax) = ecx;
    eax = memory<u32>(esp + 0x18);
    eax += 1;
    { const u32 left = eax, right = 9, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x18) = eax;
    if (less) goto at7FE570;
    goto at7FE9D9;
at7FE5BE:
    ecx = memory<u32>(edi + 0x18);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(edi + 0x18), result = u32(left - right); zero = result == 0; }
    memory<u32>(edi + 0x1C) = ebp;
    if (zero) goto at7FE5E5;
at7FE5D3:
    ebx = memory<u32>(eax);
    push(c, eax);
    enter(c, esp, 0xBF65ACu, 0x7FE5DBu);  // _free
    esp += 4;
    { const u32 left = ebx, right = memory<u32>(edi + 0x18), result = u32(left - right); zero = result == 0; }
    eax = ebx;
    if (!zero) goto at7FE5D3;
at7FE5E5:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C3Cu;  // "SavedLobbyFilters"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE600u);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C28u;  // "filterPlayerCount"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE61Bu);
    if (u8(eax) == 0) goto at7FE6C8;
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x7FE638u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE656;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD08C28u);  // "filterPlayerCount"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x7FE653u);  // _memcpy
    esp += 0xCu;
at7FE656:
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    esp -= 8;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    edx = esp + 0x24;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edx;
    eax = esp;
    memory<u32>(esp + 0x824) = 3;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = ebp;
    ecx = ebx;
    if (!zero) goto at7FE68D;
    ecx = 0xF8745Cu;
at7FE68D:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, 0x7FE699u);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE6BF;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x7FE6B8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FE6BFu);  // SizedStoragePool_ReturnBlock
at7FE6BF:
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x20) = eax;
    goto at7FE6CB;
at7FE6C8:
    memory<u32>(edi + 0x20) = ebp;
at7FE6CB:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C18u;  // "filterFreeSlots"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE6E6u);
    if (u8(eax) == 0) goto at7FE793;
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x7FE703u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE721;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD08C18u);  // "filterFreeSlots"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x7FE71Eu);  // _memcpy
    esp += 0xCu;
at7FE721:
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    esp -= 8;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    edx = esp + 0x24;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edx;
    eax = esp;
    memory<u32>(esp + 0x824) = 4;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = ebp;
    ecx = ebx;
    if (!zero) goto at7FE758;
    ecx = 0xF8745Cu;
at7FE758:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, 0x7FE764u);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE78A;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x7FE783u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FE78Au);  // SizedStoragePool_ReturnBlock
at7FE78A:
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x24) = eax;
    goto at7FE796;
at7FE793:
    memory<u32>(edi + 0x24) = ebp;
at7FE796:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08C08u;  // "filterLatency"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE7B1u);
    if (u8(eax) == 0) goto at7FE85E;
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x7FE7CEu);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE7EC;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD08C08u);  // "filterLatency"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x7FE7E9u);  // _memcpy
    esp += 0xCu;
at7FE7EC:
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    esp -= 8;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    edx = esp + 0x24;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edx;
    eax = esp;
    memory<u32>(esp + 0x824) = 5;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = ebp;
    ecx = ebx;
    if (!zero) goto at7FE823;
    ecx = 0xF8745Cu;
at7FE823:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, 0x7FE82Fu);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE855;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x7FE84Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FE855u);  // SizedStoragePool_ReturnBlock
at7FE855:
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x28) = eax;
    goto at7FE861;
at7FE85E:
    memory<u32>(edi + 0x28) = ebp;
at7FE861:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xD08BFCu;  // "arraySize"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE87Cu);
    if (u8(eax) == 0) goto at7FE929;
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x7FE899u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE8B7;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD08BFCu);  // "arraySize"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x7FE8B4u);  // _memcpy
    esp += 0xCu;
at7FE8B7:
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    esp -= 8;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    edx = esp + 0x24;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edx;
    eax = esp;
    memory<u32>(esp + 0x824) = 6;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = ebp;
    ecx = ebx;
    if (!zero) goto at7FE8EE;
    ecx = 0xF8745Cu;
at7FE8EE:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, 0x7FE8FAu);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE920;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x7FE919u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FE920u);  // SizedStoragePool_ReturnBlock
at7FE920:
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x2C) = eax;
    goto at7FE92C;
at7FE929:
    memory<u32>(edi + 0x2C) = ebp;
at7FE92C:
    if (memory<u32>(edi + 0x2C) == ebp) goto at7FE9D0;
    memory<u32>(esp + 0x18) = ebp;
    esp = esp;
at7FE940:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebp;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE95Bu);
    if (u8(eax) == 0) goto at7FE9D0;
    if (s32(ebp) >= s32(memory<u32>(edi + 0x2C))) goto at7FE9D0;
    edx = memory<u32>(esp + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    memory<u32>(eax) = 3;
    ecx = esp + 0x2F;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, edx, 0x7FE999u);
    ebx = memory<u32>(edi + 0x18);
    edx = memory<u32>(ebx + 4);
    ecx = edi + 0x14;
    eax = esp + 0x27;
    push(c, eax);
    push(c, edx);
    push(c, ebx);
    enter(c, esp, 0x7F8390u, 0x7FE9AEu);  // AllocateNativeFileblockGateNode
    push(c, 1);
    ecx = edi + 0x14;
    ebp = eax;
    enter(c, esp, 0x7FA3A0u, 0x7FE9BAu);  // STL_list_GrowSizeChecked_007fa3a0
    memory<u32>(esp + 0x18) += 1;
    memory<u32>(ebx + 4) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = ebp;
    ebp = memory<u32>(esp + 0x18);
    goto at7FE940;
at7FE9D0:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0x7FE9D9u);
at7FE9D9:
    esp -= 8;
    eax = esp;
    ebp = 0;
    memory<u32>(eax) = ebp;
    ebx = 0xD08C60u;  // "SeenUnlocks"
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FE9F7u);
    if (u8(eax) == 0) goto at7FEAD3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FEA16u);
    ebx = 0;
    goto at7FEA20;
at7FEA20:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FEA3Bu);
    if (u8(eax) == 0) goto at7FEACA;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(esp + 0x18) = esp;
    ecx = esp + 0x24;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x824) = 7;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, 0x7FEA83u);
    ecx = esp + 0x1C;
    push(c, ecx);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi + 0x88;
    enter(c, esp, 0x4D0640u, 0x7FEA98u);  // STL_NativeStringSetCI_Insert_004D0640
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FEAC2;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x7FEABBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FEAC2u);  // SizedStoragePool_ReturnBlock
at7FEAC2:
    ebx += 1;
    goto at7FEA20;
at7FEACA:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, 0x7FEAD3u);
at7FEAD3:
    eax = memory<u32>(edi + 0xA4);
    ecx = memory<u32>(eax + 4);
    ebx = edi + 0xA0;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x58B520u, 0x7FEAEAu);  // STL_NativeStringIntTree_EraseSubtree
    eax = memory<u32>(ebx + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(ebx + 4);
    memory<u32>(ebx + 8) = ebp;
    memory<u32>(eax) = eax;
    eax = memory<u32>(ebx + 4);
    memory<u32>(eax + 8) = eax;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xCF8560u;  // "Achievements"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FEB19u);
    if (u8(eax) == 0) goto at7FEC70;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = 0xCF8560u;  // "Achievements"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, 0x7FEB3Cu);
    memory<u32>(esp + 0x28) = ebp;
    eax = esp + 0x38;
    ecx = 0xF9u;
    esp = esp;
at7FEB50:
    memory<u32>(eax) = 0xFFFFFFFFu;
    eax += 8;
    ecx -= 1;
    if (s32(ecx) >= 0) goto at7FEB50;
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x18);
    eax = esp + 0x38;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x80C) = ebp;
    enter(c, esp, edx, 0x7FEB73u);
    { const u32 left = memory<u32>(esp + 0x808), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = ebp;
    if (less || zero) goto at7FEC67;
    eax = esp + 0x38;
    memory<u32>(esp + 0x18) = eax;
    esp = esp;
at7FEB90:
    eax = memory<u32>(esp + 0x18);
    ecx = memory<u32>(eax);
    if (ecx != ebp) goto at7FECB9;
    eax = memory<u32>(eax + 4);
    memory<u32>(esp + 0x10) = eax;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    edx = eax + 1;
at7FEBB0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at7FEBB0;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, 0x41DD40u, 0x7FEBC7u);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x20);
    if (ebp == 0) goto at7FEBE5;
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, edx);
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x7FEBE2u);  // _memcpy
    esp += 0xCu;
at7FEBE5:
    eax = esp + 0x1C;
    push(c, eax);
    ecx = ebx;
    memory<u32>(esp + 0x818) = 8;
    enter(c, esp, 0x5070C0u, 0x7FEBFCu);  // STL_CaseInsensitiveStringIntMap_Index
    esp -= 8;
    ecx = esp;
    memory<u32>(ecx + 4) = eax;
    eax = memory<u32>(esp + 0x20);
    memory<u32>(ecx) = 1;
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(esi);
    eax = memory<u32>(eax);
    edx = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x18) = esp;
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x7FEC22u);
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FEC48;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x7FEC41u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FEC48u);  // SizedStoragePool_ReturnBlock
at7FEC48:
    ebp = 0;
at7FEC4A:
    eax = memory<u32>(esp + 0x14);
    memory<u32>(esp + 0x18) += 8;
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esp + 0x808), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = eax;
    if (less) goto at7FEB90;
at7FEC67:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0x7FEC70u);
at7FEC70:
    ebx = memory<u32>(edi + 0x64);
    if (ebx == ebp) goto at7FEC8A;
    ecx = ebx;
    enter(c, esp, 0x7FD780u, 0x7FEC7Eu);  // MissionProgress_Destroy
    push(c, ebx);
    enter(c, esp, 0xBF65ACu, 0x7FEC84u);  // _free
    esp += 4;
    memory<u32>(edi + 0x64) = ebp;
at7FEC8A:
    push(c, 0x24u);
    enter(c, esp, 0xBF681Bu, 0x7FEC91u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xAu;
    if (zero) goto at7FED50;
    ecx = eax;
    enter(c, esp, 0x920E10u, 0x7FECB2u);  // MissionProgress_Construct
    ebx = eax;
    goto at7FED52;
at7FECB9:
    if (ecx != 1) goto at7FEC4A;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    eax = memory<u32>(esp + 0x28);
    ecx = eax;
    eax += 1;
    esp -= 8;
    memory<u32>(esp + 0x30) = eax;
    eax = esp;
    memory<u32>(esp + 0x18) = esp;
    memory<u32>(eax) = ebp;
    edx = esp + 0x34;
    memory<u32>(eax + 4) = edx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x824) = 9;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, edx, 0x7FED0Bu);
    eax = esp + 0x2C;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x5070C0u, 0x7FED17u);  // STL_CaseInsensitiveStringIntMap_Index
    memory<u32>(eax) = 1;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FEC4A;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x7FED44u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7FED4Bu);  // SizedStoragePool_ReturnBlock
    goto at7FEC4A;
at7FED50:
    ebx = 0;
at7FED52:
    ecx = 0xCF854Cu;  // "Score"
    eax = 0;
    push(c, ecx);
    memory<u32>(edi + 0x64) = ebx;
    edx = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x81C) = 0xFFFFFFFFu;
    enter(c, esp, eax, 0x7FED72u);
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x920000u, 0x7FED7Au);  // MissionProgress_ReadArchive
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0x7FED83u);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0x7FED8Cu);
    ecx = memory<u32>(edi + 0x64);
    enter(c, esp, 0x90BF50u, 0x7FED94u);  // MissionProgress_SumMultiScores
    memory<u32>(edi + 0x30) = eax;
    ecx = memory<u32>(edi + 0x98);
    esi = memory<u32>(ecx + 4);
    edi += 0x94u;
    { const u8 left = memory<u8>(esi + 0x29), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = esi;
    if (!zero) goto at7FEDD6;
    edi = edi;
at7FEDB0:
    edx = memory<u32>(ebx + 8);
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x7FA880u, 0x7FEDBBu);  // STL_ProfileTransientTree_EraseSubtree
    ebx = memory<u32>(ebx);
    ecx = esi + 0xC;
    enter(c, esp, 0x7F89F0u, 0x7FEDC5u);  // STL_ProfileTransientPair_DestroyStrings
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x7FEDCBu);  // _free
    esp += 4;
    { const u8 left = memory<u8>(ebx + 0x29), right = 0, result = u8(left - right); zero = result == 0; }
    esi = ebx;
    if (zero) goto at7FEDB0;
at7FEDD6:
    eax = memory<u32>(edi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = ebp;
    memory<u32>(eax) = eax;
    edi = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = edi;
    enter(c, esp, 0x425C20u, 0x7FEDEFu);  // ProfileManager_GetSingleton
    ecx = eax;
    enter(c, esp, 0x4374F0u, 0x7FEDF6u);  // ProfileManager_RefreshCheckpointState
    ecx = memory<u32>(esp + 0x80C);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x808u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {0x7FDF00, "auto_save", "PlayerProfile_ReadArchive", enter_7FDF00},
};
const bool installed = install(rows);
}  // namespace
}
