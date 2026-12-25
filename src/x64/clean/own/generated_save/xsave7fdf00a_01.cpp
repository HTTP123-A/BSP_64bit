// xsave7fdf00a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave7fdf00a_calls.h"
#include "../auto/plain_support.h"
#include "own/mission/profile_limits.h"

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
    push(c, game::exe::fn::eh::BSP_PlayerProfile_ReadArchive);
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
    memory<u32>(eax + 4) = game::exe::var::text::PlayerProfile;  // "PlayerProfile"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    edi = ecx;
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x45);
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
    memory<u32>(eax + 4) = game::exe::var::text::Version;  // "Version"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x28) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x8A);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x18) = esp;
    ecx = edi + 0x59;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::Voice;  // "Voice"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xBA);
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::Difficulty;  // "Difficulty"
    ecx = 0;
    ebx = esp + 0x1C;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xDE);
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x5C) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    edx = 0;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    ebx = game::exe::var::text::SelectedDifficulty;  // "SelectedDifficulty"
    ecx = esp + 0x24;
    memory<u32>(eax + 4) = ecx;
    push(c, ebx);
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    push(c, edx);
    ecx = esi;
    edx = memory<u32>(eax + 0xC);
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x117);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x60) = eax;
    ::mission::keepDifficulties(edi + 0x5C, edi + 0x60);                   // memreview: the place in the best scores and the damage factors
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = 1;
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::JapanNoseArt;  // "JapanNoseArt"
    ecx = 0;
    ebx = esp + 0x24;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x154);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xE0) = eax;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = 1;
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::AlliedNoseArt;  // "AlliedNoseArt"
    ecx = 0;
    ebx = esp + 0x24;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x194);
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
    memory<u32>(eax + 4) = game::exe::var::text::SelectedMissionID;  // "SelectedMissionID"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x1CA);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::DropRateTC;  // "DropRateTC"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x1E5);
    if (u8(eax) == 0) goto at7FE115;
    esp -= 8;
    eax = esp;
    edx = esp + 0x1C;
    ecx = game::exe::var::text::DropRateTC;  // "DropRateTC"
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    push(c, ebp);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x20B);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xEC) = eax;
at7FE115:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::DropRateDC;  // "DropRateDC"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x230);
    if (u8(eax) == 0) goto at7FE160;
    esp -= 8;
    eax = esp;
    edx = esp + 0x1C;
    ecx = game::exe::var::text::DropRateDC;  // "DropRateDC"
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    push(c, ebp);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x256);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xF0) = eax;
at7FE160:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    ebx = game::exe::var::text::Bonus;  // "Bonus"
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x27C);
    if (u8(eax) == 0) goto at7FE295;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x29B);
    eax = memory<u32>(edi + 0xB4);
    { const u32 left = memory<u32>(edi + 0xB0), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = edi + 0xAC;
    memory<u32>(esp + 0x14) = eax;
    if (carry || zero) goto at7FE1B8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x2B8);  // LIBCRT_unmatched_00bf6713
at7FE1B8:
    eax = memory<u32>(ebx + 4);
    { const u32 left = eax, right = memory<u32>(ebx + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x28) = eax;
    if (carry || zero) goto at7FE1C9;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x2C9);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x2E1);  // STL_CheckedNativeStringVector_EraseRange_004954f0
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x304);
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
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x34C);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x358);  // STL_CheckedNativeStringVector_Append_00450540
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE282;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x37B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x382);  // SizedStoragePool_ReturnBlock
at7FE282:
    memory<u32>(esp + 0x18) += 1;
    goto at7FE1E5;
at7FE28C:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x395);
at7FE295:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::Unlocks;  // "Unlocks"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x3B0);
    ecx = memory<u32>(edi + 0x74);
    edx = memory<u32>(ecx + 4);
    ebx = edi + 0x70;
    push(c, edx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeStringSet_EraseSubtree, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x3C1);  // NativeStringSet_EraseSubtree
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x3FF);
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
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x44B);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::stl::nativeStringSetCIInsert, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x45C);  // STL_NativeStringSetCI_Insert_004D0640
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE386;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x47F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x486);  // SizedStoragePool_ReturnBlock
at7FE386:
    memory<u32>(esp + 0x18) += 1;
    goto at7FE2E0;
at7FE390:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x499);
    ecx = memory<u32>(edi + 0x8C);
    edx = memory<u32>(ecx + 4);
    ebx = edi + 0x88;
    push(c, edx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeStringSet_EraseSubtree, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x4B0);  // NativeStringSet_EraseSubtree
    eax = memory<u32>(ebx + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(ebx + 4);
    memory<u32>(ebx + 8) = ebp;
    memory<u32>(eax) = eax;
    ebx = memory<u32>(ebx + 4);
    memory<u32>(ebx + 8) = ebx;
    enter(c, esp, game::exe::fn::mission::hintsOwner, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x4C9);  // ProfileHintsOwner_GetSingleton
    if (memory<u32>(eax + 8) == ebp) goto at7FE3D6;
    ecx = edi + 8;
    enter(c, esp, game::exe::fn::other::BSP_PooledStringList_ClearStorage, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x4D6);  // PooledStringList_ClearStorage
at7FE3D6:
    esp -= 8;
    eax = esp;
    ebx = game::exe::var::text::AllSeenHints;  // "AllSeenHints"
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x4F2);
    if (u8(eax) == 0) goto at7FE502;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x511);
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x534);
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
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x582);
    ebx = memory<u32>(edi + 0xC);
    ecx = memory<u32>(ebx + 4);
    ebp = edi + 8;
    eax = esp + 0x1C;
    push(c, eax);
    push(c, ecx);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x599);  // NativeRenderResourceAliasNode_AllocateCopy
    push(c, 1);
    ecx = ebp;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeAliasList_GrowCount, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x5A6);  // NativeAliasList_GrowCount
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x5D5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x5DC);  // SizedStoragePool_ReturnBlock
at7FE4DC:
    memory<u32>(esp + 0x18) += 1;
    ebp = 0;
    goto at7FE415;
at7FE4E8:
    if (memory<u32>(edi + 0x10) <= 0x3E8u) goto at7FE4F9;
    ecx = edi + 8;
    enter(c, esp, game::exe::fn::other::BSP_PooledStringList_ClearStorage, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x5F9);  // PooledStringList_ClearStorage
at7FE4F9:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x602);
at7FE502:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::SavedLobbyFilters;  // "SavedLobbyFilters"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x61D);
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
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x65C);  // _free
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
    enter(c, esp, game::exe::fn::other::BSP_AllocateNativeFileblockGateNode, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x690);  // AllocateNativeFileblockGateNode
    push(c, 1);
    ecx = ebx;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x69D);  // STL_list_GrowSizeChecked_007fa3a0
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
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x6DB);  // _free
    esp += 4;
    { const u32 left = ebx, right = memory<u32>(edi + 0x18), result = u32(left - right); zero = result == 0; }
    eax = ebx;
    if (!zero) goto at7FE5D3;
at7FE5E5:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::SavedLobbyFilters;  // "SavedLobbyFilters"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x700);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::filterPlayerCount;  // "filterPlayerCount"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x71B);
    if (u8(eax) == 0) goto at7FE6C8;
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x738);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE656;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::filterPlayerCount);  // "filterPlayerCount"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x753);  // _memcpy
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
    ecx = game::exe::var::data::data_F8745C;
at7FE68D:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x799);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE6BF;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x7B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x7BF);  // SizedStoragePool_ReturnBlock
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
    memory<u32>(eax + 4) = game::exe::var::text::filterFreeSlots;  // "filterFreeSlots"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x7E6);
    if (u8(eax) == 0) goto at7FE793;
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x803);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE721;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::filterFreeSlots);  // "filterFreeSlots"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x81E);  // _memcpy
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
    ecx = game::exe::var::data::data_F8745C;
at7FE758:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x864);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE78A;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x883);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x88A);  // SizedStoragePool_ReturnBlock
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
    memory<u32>(eax + 4) = game::exe::var::text::filterLatency;  // "filterLatency"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x8B1);
    if (u8(eax) == 0) goto at7FE85E;
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x8CE);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE7EC;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::filterLatency);  // "filterLatency"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x8E9);  // _memcpy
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
    ecx = game::exe::var::data::data_F8745C;
at7FE823:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x92F);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE855;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x94E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x955);  // SizedStoragePool_ReturnBlock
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
    memory<u32>(eax + 4) = game::exe::var::text::arraySize;  // "arraySize"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x97C);
    if (u8(eax) == 0) goto at7FE929;
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x999);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == ebp) goto at7FE8B7;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::arraySize);  // "arraySize"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x9B4);  // _memcpy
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
    ecx = game::exe::var::data::data_F8745C;
at7FE8EE:
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0x9FA);
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FE920;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xA19);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xA20);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xA5B);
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
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xA99);
    ebx = memory<u32>(edi + 0x18);
    edx = memory<u32>(ebx + 4);
    ecx = edi + 0x14;
    eax = esp + 0x27;
    push(c, eax);
    push(c, edx);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::BSP_AllocateNativeFileblockGateNode, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xAAE);  // AllocateNativeFileblockGateNode
    push(c, 1);
    ecx = edi + 0x14;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xABA);  // STL_list_GrowSizeChecked_007fa3a0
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xAD9);
at7FE9D9:
    esp -= 8;
    eax = esp;
    ebp = 0;
    memory<u32>(eax) = ebp;
    ebx = game::exe::var::text::SeenUnlocks;  // "SeenUnlocks"
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xAF7);
    if (u8(eax) == 0) goto at7FEAD3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xB16);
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xB3B);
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xB83);
    ecx = esp + 0x1C;
    push(c, ecx);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi + 0x88;
    enter(c, esp, game::exe::fn::stl::nativeStringSetCIInsert, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xB98);  // STL_NativeStringSetCI_Insert_004D0640
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FEAC2;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xBBB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xBC2);  // SizedStoragePool_ReturnBlock
at7FEAC2:
    ebx += 1;
    goto at7FEA20;
at7FEACA:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xBD3);
at7FEAD3:
    eax = memory<u32>(edi + 0xA4);
    ecx = memory<u32>(eax + 4);
    ebx = edi + 0xA0;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::STL_NativeStringIntTree_EraseSubtree, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xBEA);  // STL_NativeStringIntTree_EraseSubtree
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
    memory<u32>(eax + 4) = game::exe::var::text::Achievements;  // "Achievements"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xC19);
    if (u8(eax) == 0) goto at7FEC70;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::Achievements;  // "Achievements"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xC3C);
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
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xC73);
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xCC7);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x20);
    if (ebp == 0) goto at7FEBE5;
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, edx);
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xCE2);  // _memcpy
    esp += 0xCu;
at7FEBE5:
    eax = esp + 0x1C;
    push(c, eax);
    ecx = ebx;
    memory<u32>(esp + 0x818) = 8;
    enter(c, esp, game::exe::fn::awards::counterFor, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xCFC);  // STL_CaseInsensitiveStringIntMap_Index
    {
    const u32 number = eax;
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
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xD22);
    ::mission::keepAchievement(::game::pointer<const char>(ebp), number);   // memreview: RANK is a number into Achievements.RANK.Params
    }
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xFFFFFFFFu;
    if (zero) goto at7FEC48;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xD41);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xD48);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xD70);
at7FEC70:
    ebx = memory<u32>(edi + 0x64);
    if (ebx == ebp) goto at7FEC8A;
    ecx = ebx;
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_Destroy, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xD7E);  // MissionProgress_Destroy
    push(c, ebx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xD84);  // _free
    esp += 4;
    memory<u32>(edi + 0x64) = ebp;
at7FEC8A:
    push(c, 0x24u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xD91);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x814) = 0xAu;
    if (zero) goto at7FED50;
    ecx = eax;
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_Construct, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xDB2);  // MissionProgress_Construct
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
    enter(c, esp, edx, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE0B);
    eax = esp + 0x2C;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::awards::counterFor, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE17);  // STL_CaseInsensitiveStringIntMap_Index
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE44);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE4B);  // SizedStoragePool_ReturnBlock
    goto at7FEC4A;
at7FED50:
    ebx = 0;
at7FED52:
    ecx = game::exe::var::text::Score;  // "Score"
    eax = 0;
    push(c, ecx);
    memory<u32>(edi + 0x64) = ebx;
    edx = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x81C) = 0xFFFFFFFFu;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE72);
    push(c, esi);
    ecx = ebx;
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_ReadArchive, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE7A);  // MissionProgress_ReadArchive
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE83);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE8C);
    ecx = memory<u32>(edi + 0x64);
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_SumMultiScores, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xE94);  // MissionProgress_SumMultiScores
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
    enter(c, esp, game::exe::fn::other::STL_ProfileTransientTree_EraseSubtree, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xEBB);  // STL_ProfileTransientTree_EraseSubtree
    ebx = memory<u32>(ebx);
    ecx = esi + 0xC;
    enter(c, esp, game::exe::fn::other::STL_ProfileTransientPair_DestroyStrings, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xEC5);  // STL_ProfileTransientPair_DestroyStrings
    push(c, esi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xECB);  // _free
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
    enter(c, esp, game::exe::fn::mission::checkpoints, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xEEF);  // ProfileManager_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::mission::refreshCheckpoint, game::exe::fn::files::BSP_PlayerProfile_ReadArchive + 0xEF6);  // ProfileManager_RefreshCheckpointState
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
    {s32(game::exe::fn::files::BSP_PlayerProfile_ReadArchive), "auto_save", "PlayerProfile_ReadArchive", enter_7FDF00},
};
const bool installed = install(rows);
}  // namespace
}
