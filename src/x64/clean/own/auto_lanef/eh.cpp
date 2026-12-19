// own/auto_lanef/eh.cpp - lane F 17.12: compiler-made exception code of the exe (unwind funclets, catch blocks, frame handler stubs) and the CRT exception /
// start-up helpers that had NO row, in their plain form (autocpp/plain.py). They run only when an exception unwinds through exe frames. Module lanef_plain,
// ON per address only after the judge rated it equal.
#include "own/auto/plain_support.h"

namespace game::lanef_plain_eh {
namespace {
using x32::Cpu;
// 408A50 Catch_All_00408a50
void enter_408A50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ebp + 8);
    ecx = memory<u32>(ebp - 0x14);
    memory<u32>(ebp - 0x18) = eax;
    eax += 1;
    memory<u32>(ebp - 0x10) = entry;
    word4 = eax;
    memory<u8>(ebp - 4) = u8(2);
    enter(c, entry - 4, 0x408B60u, 0x408A69u);  // LegacySboString_AllocateBytes
    memory<u32>(ebp + 8) = eax;
    eax = 0x408A72u;
    c.esp = entry + 4; return;
}

// 408AE0 Catch_All_00408ae0
void enter_408AE0(Cpu& c) {
    using namespace plain;
    u32 &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    esi = memory<u32>(ebp - 0x14);
    if (memory<u32>(esi + 0x18) < 0x10u) goto at408AF5;
    edx = memory<u32>(esi + 4);
    word4 = edx;
    enter(c, entry - 4, 0xBF65ACu, 0x408AF2u);  // _free
at408AF5:
    word4 = 0;
    memory<u32>(esi + 0x18) = 0xFu;
    memory<u32>(esi + 0x14) = 0;
    word8 = 0;
    memory<u8>(esi + 4) = u8(0);
    enter(c, entry - 8, 0xBF6885u, 0x408B10u);
    x32::trap(c, 0x408B10u); return;
}

// 444252 StringFloatNode_AllocationCatch_00444252
void enter_444252(Cpu& c) {
    using namespace plain;
    u32 &edx = c.edx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    edx = memory<u32>(ebp - 0x14);
    word4 = edx;
    enter(c, entry - 4, 0xBF65ACu, 0x44425Bu);  // _free
    word4 = 0;
    word8 = 0;
    enter(c, entry - 8, 0xBF6885u, 0x444267u);
    x32::trap(c, 0x444267u); return;
}

// 44CE6D Catch_All_0044ce6d
void enter_44CE6D(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp - 0x14);
    if (esi == edi) goto at44CE8F;
    ebx = memory<u32>(ebp + 0xC);
    ebx = ebx;
at44CE80:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x431F40u, 0x44CE88u);  // NativeString_DestroyStorage_00431F40
    esi += 8;
    if (esi != edi) goto at44CE80;
at44CE8F:
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x44CE98u);
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 44D10A Catch_All_0044d10a
void enter_44D10A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x14);
    edi = memory<u32>(ebp + 8);
    if (esi == edi) goto at44D126;
    ebx = memory<u32>(ebp + 0xC);
at44D117:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x431F40u, 0x44D11Fu);  // NativeString_DestroyStorage_00431F40
    esi += 8;
    if (esi != edi) goto at44D117;
at44D126:
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x44D12Fu);
    ecx = memory<u32>(ebp - 0xC);
    eax = edi;
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 44F5C8 Catch_All_0044f5c8
void enter_44F5C8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    ecx = memory<u32>(ebp - 0x14);
    esi = memory<u32>(ebp - 0x20);
    push(c, ecx);
    ecx = memory<u32>(ebp - 0x18);
    push(c, esi);
    enter(c, esp, 0x432360u, 0x44F5D8u);  // STL_NativeStringRange_DestroyDispatch_00432360
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x44F5DEu);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x44F5EAu);
    ebx = memory<u32>(esi + 8);
    edi = memory<u32>(ebp + 0xC);
    edx = ebx;
    edx -= edi;
    edx = u32(s32(edx) >> 3);
    if (edx >= ecx) goto at44F679;
    eax = ecx * 8;
    memory<u32>(ebp + 0x14) = eax;
    eax += edi;
    push(c, eax);
    push(c, ebx);
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x44F170u, 0x44F611u);  // STL_TagDispatch_0044f170
    eax = memory<u32>(esi + 8);
    edx = eax;
    ecx = ebp - 0x28;
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x10);
    edx -= edi;
    edx = u32(s32(edx) >> 3);
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    memory<u8>(ebp - 4) = u8(3);
    enter(c, esp, 0x44DB60u, 0x44F631u);  // STL_NativeStringRange_UninitializedFillN_0044DB60
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    esi -= eax;
    eax = ebp - 0x28;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    memory<u32>(ebp - 4) = 0;
    enter(c, esp, 0x44C770u, 0x44F64Eu);  // STL_NativeStringRange_Fill_0044C770
    esp += 0xCu;
    goto at44F6B5;
at44F679:
    ecx += ecx;
    ecx += ecx;
    ecx += ecx;
    push(c, ebx);
    eax = ebx;
    eax -= ecx;
    push(c, ebx);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, 0x44F170u, 0x44F693u);  // STL_TagDispatch_0044f170
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp + 0x10);
    push(c, ebx);
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x44D850u, 0x44F6A1u);  // STL_NativeStringRange_CopyBackwardDispatch_0044D850
    ecx = memory<u32>(ebp + 0x14);
    edx = ebp - 0x28;
    push(c, edx);
    eax = ecx + edi;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x44C770u, 0x44F6B2u);  // STL_NativeStringRange_Fill_0044C770
    esp += 0x18u;
at44F6B5:
    eax = memory<u32>(ebp - 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at44F6D9;
    ecx = memory<u32>(ebp - 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x44F6D2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x44F6D9u);  // SizedStoragePool_ReturnBlock
at44F6D9:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 44F653 Catch_All_0044f653
void enter_44F653(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    eax = memory<u32>(ebp + 0x10);
    ecx = memory<u32>(ebp - 0x18);
    edx = memory<u32>(ecx + 8);
    eax += eax;
    eax += eax;
    eax += eax;
    edx += eax;
    push(c, edx);
    edx = memory<u32>(ebp + 0xC);
    eax += edx;
    push(c, eax);
    enter(c, esp, 0x432360u, 0x44F670u);  // STL_NativeStringRange_DestroyDispatch_00432360
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x44F679u);
    ecx += ecx;
    ecx += ecx;
    ecx += ecx;
    push(c, ebx);
    eax = ebx;
    eax -= ecx;
    push(c, ebx);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, 0x44F170u, 0x44F693u);  // STL_TagDispatch_0044f170
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp + 0x10);
    push(c, ebx);
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x44D850u, 0x44F6A1u);  // STL_NativeStringRange_CopyBackwardDispatch_0044D850
    ecx = memory<u32>(ebp + 0x14);
    edx = ebp - 0x28;
    push(c, edx);
    eax = ecx + edi;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x44C770u, 0x44F6B2u);  // STL_NativeStringRange_Fill_0044C770
    esp += 0x18u;
    eax = memory<u32>(ebp - 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at44F6D9;
    ecx = memory<u32>(ebp - 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x44F6D2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x44F6D9u);  // SizedStoragePool_ReturnBlock
at44F6D9:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 4D2746 Catch_All_004d2746
void enter_4D2746(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    eax = ebp + 0x10;
    push(c, eax);
    ecx = ebp - 0x1C;
    enter(c, esp, 0x4BE820u, 0x4D2752u);  // RenderAliasIterator_NotEqual
    if (u8(eax) == 0) goto at4D2798;
    esi = memory<u32>(ebp - 0x14);
    edi = memory<u32>(ebp + 0xC);
    ebx = memory<u32>(ebp + 8);
at4D2760:
    ecx = ebp + 8;
    memory<u32>(ebp + 8) = ebx;
    memory<u32>(ebp + 0xC) = edi;
    enter(c, esp, 0x4BECC0u, 0x4D276Eu);  // RenderAliasIterator_Previous
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(eax);
    push(c, ecx);
    push(c, edx);
    eax = ebp + 0x18;
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x4D0990u, 0x4D2780u);  // RenderAliasList_EraseNode
    ecx = ebp - 0x1C;
    enter(c, esp, 0x4B9FF0u, 0x4D2788u);  // RenderAliasIterator_Next
    ecx = ebp + 0x10;
    push(c, ecx);
    ecx = ebp - 0x1C;
    enter(c, esp, 0x4BE820u, 0x4D2794u);  // RenderAliasIterator_NotEqual
    if (u8(eax) != 0) goto at4D2760;
at4D2798:
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x4D27A1u);
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x20; return;
}

// 4D490C Catch_All_004d490c
void enter_4D490C(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx = memory<u32>(ebp - 0x14);
    enter(c, entry, 0x4D0A10u, 0x4D4914u);  // PooledStringList_DestroyStorage
    word4 = 0;
    word8 = 0;
    enter(c, entry - 8, 0xBF6885u, 0x4D491Du);
    x32::trap(c, 0x4D491Du); return;
}

// 557654 Catch_All_00557654
void enter_557654(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx = memory<u32>(ebp - 0x14);
    enter(c, entry, 0x4CB130u, 0x55765Cu);  // STL_Vector_Tidy_004cb130
    word4 = 0;
    word8 = 0;
    enter(c, entry - 8, 0xBF6885u, 0x557665u);
    x32::trap(c, 0x557665u); return;
}

// 557C84 Catch_All_00557c84
void enter_557C84(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx = memory<u32>(ebp - 0x14);
    enter(c, entry, 0x432440u, 0x557C8Cu);  // STL_NativeStringVector_Tidy_00432440
    word4 = 0;
    word8 = 0;
    enter(c, entry - 8, 0xBF6885u, 0x557C95u);
    x32::trap(c, 0x557C95u); return;
}

// 559E5A Catch_All_00559e5a
void enter_559E5A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp + 8);
    if (esi == edi) goto at559E76;
    ebx = memory<u32>(ebp + 0xC);
at559E67:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x559DC0u, 0x559E6Fu);  // TMPL_NativeStringVector_Tidy_00559dc0
    esi += 0x10u;
    if (esi != edi) goto at559E67;
at559E76:
    ebx = 0;
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, 0xBF6885u, 0x559E7Fu);
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 55B216 Catch_All_0055b216
void enter_55B216(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx = memory<u32>(ebp - 0x14);
    enter(c, entry, 0x55AFF0u, 0x55B21Eu);  // TMPL_StringVectorVector_Tidy_0055aff0
    word4 = 0;
    word8 = 0;
    enter(c, entry - 8, 0xBF6885u, 0x55B227u);
    x32::trap(c, 0x55B227u); return;
}

// 697AF1 Catch_All_00697af1
void enter_697AF1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    edx = memory<u32>(ebp - 0x14);
    push(c, edx);
    enter(c, esp, 0xBF65ACu, 0x697AFAu);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x697B06u);
    ebx = memory<u32>(esi + 8);
    edi = memory<u32>(ebp + 0xC);
    eax = ebx;
    eax -= edi;
    eax = u32(s32(eax) >> 2);
    if (eax >= edx) goto at697B7C;
    eax = edx * 4;
    memory<u32>(ebp + 0xC) = eax;
    eax += edi;
    push(c, eax);
    push(c, ebx);
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x697860u, 0x697B2Du);  // STL_TagDispatch_00697860
    eax = memory<u32>(esi + 8);
    edx = eax;
    ecx = ebp + 0x14;
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x10);
    edx -= edi;
    edx = u32(s32(edx) >> 2);
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp - 4) = 2;
    enter(c, esp, 0x697760u, 0x697B50u);  // STL_TagDispatch_00697760
    eax = memory<u32>(ebp + 0xC);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = ebp + 0x14;
    push(c, ecx);
    esi -= eax;
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0x6970B0u, 0x697B66u);  // STL_Fill_006970b0
    esp += 0xCu;
    ecx = memory<u32>(ebp - 0xC);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
at697B7C:
    ecx = edx * 4;
    push(c, ebx);
    eax = ebx;
    eax -= ecx;
    push(c, ebx);
    memory<u32>(ebp + 0xC) = ecx;
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, 0x697860u, 0x697B97u);  // STL_TagDispatch_00697860
    edx = memory<u32>(ebp + 0x10);
    push(c, ebx);
    push(c, edx);
    push(c, edi);
    memory<u32>(esi + 8) = eax;
    enter(c, esp, 0x697440u, 0x697BA5u);  // STL_CopyBackward_00697440
    ecx = memory<u32>(ebp + 0xC);
    eax = ebp + 0x14;
    push(c, eax);
    ecx += edi;
    push(c, ecx);
    push(c, edi);
    enter(c, esp, 0x6970B0u, 0x697BB5u);  // STL_Fill_006970b0
    esp += 0x18u;
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 697AFD STL_Vector_InsertN_SharedRethrow_00697AFD
void enter_697AFD(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x697B06u);
    ebx = memory<u32>(esi + 8);
    edi = memory<u32>(ebp + 0xC);
    eax = ebx;
    eax -= edi;
    eax = u32(s32(eax) >> 2);
    if (eax >= edx) goto at697B7C;
    eax = edx * 4;
    memory<u32>(ebp + 0xC) = eax;
    eax += edi;
    push(c, eax);
    push(c, ebx);
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x697860u, 0x697B2Du);  // STL_TagDispatch_00697860
    eax = memory<u32>(esi + 8);
    edx = eax;
    ecx = ebp + 0x14;
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x10);
    edx -= edi;
    edx = u32(s32(edx) >> 2);
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp - 4) = 2;
    enter(c, esp, 0x697760u, 0x697B50u);  // STL_TagDispatch_00697760
    eax = memory<u32>(ebp + 0xC);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = ebp + 0x14;
    push(c, ecx);
    esi -= eax;
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0x6970B0u, 0x697B66u);  // STL_Fill_006970b0
    esp += 0xCu;
    ecx = memory<u32>(ebp - 0xC);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
at697B7C:
    ecx = edx * 4;
    push(c, ebx);
    eax = ebx;
    eax -= ecx;
    push(c, ebx);
    memory<u32>(ebp + 0xC) = ecx;
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, 0x697860u, 0x697B97u);  // STL_TagDispatch_00697860
    edx = memory<u32>(ebp + 0x10);
    push(c, ebx);
    push(c, edx);
    push(c, edi);
    memory<u32>(esi + 8) = eax;
    enter(c, esp, 0x697440u, 0x697BA5u);  // STL_CopyBackward_00697440
    ecx = memory<u32>(ebp + 0xC);
    eax = ebp + 0x14;
    push(c, eax);
    ecx += edi;
    push(c, ecx);
    push(c, edi);
    enter(c, esp, 0x6970B0u, 0x697BB5u);  // STL_Fill_006970b0
    esp += 0x18u;
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 69809B Catch_All_0069809b
void enter_69809B(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp - 0x14);
    if (esi == edi) goto at6980B7;
    ebx = memory<u32>(ebp + 0xC);
at6980A8:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x4D29D0u, 0x6980B0u);  // STL_Vector_Tidy_004d29d0
    esi += 0x10u;
    if (esi != edi) goto at6980A8;
at6980B7:
    ebx = 0;
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, 0xBF6885u, 0x6980C0u);
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 69816E Catch_All_0069816e
void enter_69816E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp + 8);
    if (esi == edi) goto at69818F;
    ebx = memory<u32>(ebp + 0xC);
    goto at698180;
at698180:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x4D29D0u, 0x698188u);  // STL_Vector_Tidy_004d29d0
    esi += 0x10u;
    if (esi != edi) goto at698180;
at69818F:
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x698198u);
    eax = memory<u32>(ebp - 0x2C);
    if (eax == ecx) goto at6981A8;
    push(c, eax);
    enter(c, esp, 0xBF65ACu, 0x6981A5u);  // _free
    esp += 4;
at6981A8:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 69856E Catch_All_0069856e
void enter_69856E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false;
    ecx = memory<u32>(ebp + 0x10);
    esi = memory<u32>(ebp + 0x14);
    push(c, ecx);
    ecx = memory<u32>(ebp - 0x14);
    push(c, esi);
    enter(c, esp, 0x4D9E40u, 0x69857Eu);  // STL_TagDispatch_004d9e40
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x698584u);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x698590u);
    eax = memory<u32>(esi + 8);
    ebx = memory<u32>(ebp + 0xC);
    edx = eax;
    edx -= ebx;
    edx = u32(s32(edx) >> 4);
    { const u32 left = edx, right = edi, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp - 0x18) = eax;
    if (!carry) goto at69861A;
    ecx = edi;
    ecx = ecx << 4;
    memory<u32>(ebp + 0x14) = ecx;
    ecx += ebx;
    push(c, ecx);
    push(c, eax);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, 0x698350u, 0x6985B8u);  // STL_TagDispatch_00698350
    eax = memory<u32>(esi + 8);
    edx = eax;
    edx -= ebx;
    ecx = ebp - 0x28;
    push(c, ecx);
    edx = u32(s32(edx) >> 4);
    edi -= edx;
    push(c, edi);
    push(c, eax);
    ecx = esi;
    memory<u8>(ebp - 4) = u8(3);
    enter(c, esp, 0x698310u, 0x6985D5u);  // STL_TagDispatch_00698310
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = ebp - 0x28;
    push(c, ecx);
    esi -= eax;
    push(c, esi);
    push(c, ebx);
    memory<u32>(ebp - 4) = 0;
    enter(c, esp, 0x698010u, 0x6985F2u);  // STL_FillObjects_00698010
    esp += 0xCu;
    goto at698651;
at69861A:
    edi = edi << 4;
    ecx = edi;
    push(c, eax);
    edi = eax;
    edi -= ecx;
    push(c, eax);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x698350u, 0x698630u);  // STL_TagDispatch_00698350
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp - 0x18);
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, 0x698380u, 0x69863Eu);  // STL_TagDispatch_00698380
    edx = memory<u32>(ebp + 0x14);
    ecx = ebp - 0x28;
    push(c, ecx);
    edx += ebx;
    push(c, edx);
    push(c, ebx);
    enter(c, esp, 0x698010u, 0x69864Eu);  // STL_FillObjects_00698010
    esp += 0x18u;
at698651:
    eax = memory<u32>(ebp - 0x24);
    if (eax == 0) goto at698661;
    push(c, eax);
    enter(c, esp, 0xBF65ACu, 0x69865Eu);  // _free
    esp += 4;
at698661:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6985F7 Catch_All_006985f7
void enter_6985F7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    ecx = memory<u32>(ebp - 0x14);
    eax = memory<u32>(ebp + 0x10);
    edx = memory<u32>(ecx + 8);
    eax = eax << 4;
    edx += eax;
    push(c, edx);
    edx = memory<u32>(ebp + 0xC);
    eax += edx;
    push(c, eax);
    enter(c, esp, 0x4D9E40u, 0x698611u);  // STL_TagDispatch_004d9e40
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x69861Au);
    edi = edi << 4;
    ecx = edi;
    push(c, eax);
    edi = eax;
    edi -= ecx;
    push(c, eax);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x698350u, 0x698630u);  // STL_TagDispatch_00698350
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp - 0x18);
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, 0x698380u, 0x69863Eu);  // STL_TagDispatch_00698380
    edx = memory<u32>(ebp + 0x14);
    ecx = ebp - 0x28;
    push(c, ecx);
    edx += ebx;
    push(c, edx);
    push(c, ebx);
    enter(c, esp, 0x698010u, 0x69864Eu);  // STL_FillObjects_00698010
    esp += 0x18u;
    eax = memory<u32>(ebp - 0x24);
    if (eax == 0) goto at698661;
    push(c, eax);
    enter(c, esp, 0xBF65ACu, 0x69865Eu);  // _free
    esp += 4;
at698661:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6A3290 Catch_All_006a3290
void enter_6A3290(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp + 8);
    if (esi == edi) goto at6A32AF;
    ebx = memory<u32>(ebp + 0xC);
    ecx = ecx;
at6A32A0:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x559DC0u, 0x6A32A8u);  // TMPL_NativeStringVector_Tidy_00559dc0
    esi += 0x10u;
    if (esi != edi) goto at6A32A0;
at6A32AF:
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x6A32B8u);
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at6A32DE;
    edx = memory<u32>(ebp + 8);
    push(c, edx);
    edx = memory<u32>(ebp - 0x28);
    eax = ebp - 0x30;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x432050u, 0x6A32D5u);  // STL_NativeStringRange_Destroy_00432050
    push(c, ebx);
    enter(c, esp, 0xBF65ACu, 0x6A32DBu);  // _free
    esp += 4;
at6A32DE:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6A43FB Catch_All_006a43fb
void enter_6A43FB(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp - 0x14);
    if (esi == edi) goto at6A4417;
    ebx = memory<u32>(ebp + 0xC);
at6A4408:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x559DC0u, 0x6A4410u);  // TMPL_NativeStringVector_Tidy_00559dc0
    esi += 0x10u;
    if (esi != edi) goto at6A4408;
at6A4417:
    ebx = 0;
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, 0xBF6885u, 0x6A4420u);
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6A5DC5 Catch_All_006a5dc5
void enter_6A5DC5(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    ecx = memory<u32>(ebp + 0x10);
    esi = memory<u32>(ebp + 0x14);
    push(c, ecx);
    ecx = memory<u32>(ebp - 0x14);
    push(c, esi);
    enter(c, esp, 0x55AC60u, 0x6A5DD5u);  // TMPL_StringVectorRange_DestroyWrap_0055ac60
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x6A5DDBu);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x6A5DE7u);
    eax = memory<u32>(esi + 8);
    ebx = memory<u32>(ebp + 0xC);
    edx = eax;
    edx -= ebx;
    edx = u32(s32(edx) >> 4);
    { const u32 left = edx, right = edi, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp - 0x18) = eax;
    if (!carry) goto at6A5E71;
    ecx = edi;
    ecx = ecx << 4;
    memory<u32>(ebp + 0x14) = ecx;
    ecx += ebx;
    push(c, ecx);
    push(c, eax);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, 0x6A4B50u, 0x6A5E0Fu);  // STL_StringVectorRange_TransferToEmpty_Thunk_006a4b50
    eax = memory<u32>(esi + 8);
    edx = eax;
    edx -= ebx;
    ecx = ebp - 0x28;
    push(c, ecx);
    edx = u32(s32(edx) >> 4);
    edi -= edx;
    push(c, edi);
    push(c, eax);
    ecx = esi;
    memory<u8>(ebp - 4) = u8(3);
    enter(c, esp, 0x6A5170u, 0x6A5E2Cu);  // STL_TagDispatch_006a5170
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = ebp - 0x28;
    push(c, ecx);
    esi -= eax;
    push(c, esi);
    push(c, ebx);
    memory<u32>(ebp - 4) = 0;
    enter(c, esp, 0x6A2A00u, 0x6A5E49u);  // STL_FillStringVectors_006a2a00
    esp += 0xCu;
    goto at6A5EA8;
at6A5E71:
    edi = edi << 4;
    ecx = edi;
    push(c, eax);
    edi = eax;
    edi -= ecx;
    push(c, eax);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x6A4B50u, 0x6A5E87u);  // STL_StringVectorRange_TransferToEmpty_Thunk_006a4b50
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp - 0x18);
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, 0x6A4B80u, 0x6A5E95u);  // STL_MoveBackward_Vector16_006a4b80
    edx = memory<u32>(ebp + 0x14);
    ecx = ebp - 0x28;
    push(c, ecx);
    edx += ebx;
    push(c, edx);
    push(c, ebx);
    enter(c, esp, 0x6A2A00u, 0x6A5EA5u);  // STL_FillStringVectors_006a2a00
    esp += 0x18u;
at6A5EA8:
    esi = memory<u32>(ebp - 0x24);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at6A5ED1;
    eax = memory<u32>(ebp + 0x10);
    edx = memory<u32>(ebp - 0x20);
    push(c, eax);
    ecx = ebp - 0x28;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x432050u, 0x6A5EC8u);  // STL_NativeStringRange_Destroy_00432050
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x6A5ECEu);  // _free
    esp += 4;
at6A5ED1:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6A5E4E Catch_All_006a5e4e
void enter_6A5E4E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    ecx = memory<u32>(ebp - 0x14);
    eax = memory<u32>(ebp + 0x10);
    edx = memory<u32>(ecx + 8);
    eax = eax << 4;
    edx += eax;
    push(c, edx);
    edx = memory<u32>(ebp + 0xC);
    eax += edx;
    push(c, eax);
    enter(c, esp, 0x55AC60u, 0x6A5E68u);  // TMPL_StringVectorRange_DestroyWrap_0055ac60
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x6A5E71u);
    edi = edi << 4;
    ecx = edi;
    push(c, eax);
    edi = eax;
    edi -= ecx;
    push(c, eax);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x6A4B50u, 0x6A5E87u);  // STL_StringVectorRange_TransferToEmpty_Thunk_006a4b50
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp - 0x18);
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, 0x6A4B80u, 0x6A5E95u);  // STL_MoveBackward_Vector16_006a4b80
    edx = memory<u32>(ebp + 0x14);
    ecx = ebp - 0x28;
    push(c, ecx);
    edx += ebx;
    push(c, edx);
    push(c, ebx);
    enter(c, esp, 0x6A2A00u, 0x6A5EA5u);  // STL_FillStringVectors_006a2a00
    esp += 0x18u;
    esi = memory<u32>(ebp - 0x24);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at6A5ED1;
    eax = memory<u32>(ebp + 0x10);
    edx = memory<u32>(ebp - 0x20);
    push(c, eax);
    ecx = ebp - 0x28;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x432050u, 0x6A5EC8u);  // STL_NativeStringRange_Destroy_00432050
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x6A5ECEu);  // _free
    esp += 4;
at6A5ED1:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6A6DB0 Catch_All_006a6db0
void enter_6A6DB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp + 8);
    if (esi == edi) goto at6A6DCF;
    ebx = memory<u32>(ebp + 0xC);
    ecx = ecx;
at6A6DC0:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x6A6CE0u, 0x6A6DC8u);  // STL_StringVectorVector_Tidy_006a6ce0
    esi += 0x10u;
    if (esi != edi) goto at6A6DC0;
at6A6DCF:
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x6A6DD8u);
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at6A6DFE;
    edx = memory<u32>(ebp + 8);
    push(c, edx);
    edx = memory<u32>(ebp - 0x28);
    eax = ebp - 0x30;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x55A3A0u, 0x6A6DF5u);  // STL_StringVectorRange_Destroy_0055A3A0
    push(c, ebx);
    enter(c, esp, 0xBF65ACu, 0x6A6DFBu);  // _free
    esp += 4;
at6A6DFE:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6A6FFB Catch_All_006a6ffb
void enter_6A6FFB(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp - 0x14);
    if (esi == edi) goto at6A7017;
    ebx = memory<u32>(ebp + 0xC);
at6A7008:
    push(c, esi);
    ecx = ebx;
    enter(c, esp, 0x6A6CE0u, 0x6A7010u);  // STL_StringVectorVector_Tidy_006a6ce0
    esi += 0x10u;
    if (esi != edi) goto at6A7008;
at6A7017:
    ebx = 0;
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, 0xBF6885u, 0x6A7020u);
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 87BB02 DamageableSectionVector_GrowthCatch_0087BB02
void enter_87BB02(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    eax = memory<u32>(ebp + 0x10);
    esi = memory<u32>(ebp + 0x14);
    ecx = memory<u32>(ebp - 0x14);
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x878AC0u, 0x87BB12u);  // DamageableSection_DestroyRange
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x87BB18u);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x87BB24u);
    ecx = memory<u32>(esi + 8);
    ebx = memory<u32>(ebp + 0xC);
    edx = ecx;
    edx -= ebx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    { const u32 left = eax, right = edi, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp + 0x14) = ecx;
    if (!carry) goto at87BBD2;
    eax = edi + edi * 2;
    eax = eax << 4;
    memory<u32>(ebp + 0x14) = eax;
    eax += ebx;
    push(c, eax);
    push(c, ecx);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, 0x87B610u, 0x87BB5Fu);  // DamageableSection_UninitializedCopyWrapper
    ecx = memory<u32>(esi + 8);
    edx = ebp - 0x48;
    push(c, edx);
    edx = ecx;
    edx -= ebx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edi -= eax;
    push(c, edi);
    push(c, ecx);
    ecx = esi;
    memory<u8>(ebp - 4) = u8(3);
    enter(c, esp, 0x87AD20u, 0x87BB8Au);  // DamageableSection_UninitializedFillWrapper
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = ebp - 0x48;
    push(c, ecx);
    esi -= eax;
    push(c, esi);
    push(c, ebx);
    memory<u32>(ebp - 4) = 0;
    enter(c, esp, 0x879390u, 0x87BBA7u);  // DamageableSection_AssignFill
    esp += 0xCu;
    goto at87BC0A;
at87BBD2:
    push(c, ecx);
    edi = edi + edi * 2;
    eax = ecx;
    edi = edi << 4;
    eax -= edi;
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, 0x87B610u, 0x87BBE9u);  // DamageableSection_UninitializedCopyWrapper
    ecx = memory<u32>(ebp + 0x10);
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp + 0x14);
    push(c, eax);
    push(c, ecx);
    push(c, ebx);
    enter(c, esp, 0x8798C0u, 0x87BBFAu);  // DamageableSection_CopyBackwardWrapper
    edx = ebp - 0x48;
    push(c, edx);
    edi += ebx;
    push(c, edi);
    push(c, ebx);
    enter(c, esp, 0x879390u, 0x87BC07u);  // DamageableSection_AssignFill
    esp += 0x18u;
at87BC0A:
    esi = memory<u32>(ebp - 0x24);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at87BC2E;
    eax = esi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0x87BC22u);
    if (eax != 0) goto at87BC2E;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, 0x87BC2Eu);
at87BC2E:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 87C518 DamageableFakeEffectVector_GrowthCatch_0087C518
void enter_87C518(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    ecx = memory<u32>(ebp + 0x10);
    esi = memory<u32>(ebp + 0x14);
    push(c, ecx);
    ecx = memory<u32>(ebp - 0x14);
    push(c, esi);
    enter(c, esp, 0x87B5B0u, 0x87C528u);  // destroy_native_damageable_fake_effect_rows_0087b5b0
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x87C52Eu);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0x87C53Au);
    eax = memory<u32>(esi + 8);
    ebx = memory<u32>(ebp + 0xC);
    edx = eax;
    edx -= ebx;
    edx = u32(s32(edx) >> 4);
    { const u32 left = edx, right = edi, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp - 0x18) = eax;
    if (!carry) goto at87C5C4;
    ecx = edi;
    ecx = ecx << 4;
    memory<u32>(ebp + 0x14) = ecx;
    ecx += ebx;
    push(c, ecx);
    push(c, eax);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, 0x87BC50u, 0x87C562u);  // uninitialized_copy_native_damageable_fake_effect_rows_0087bc50
    eax = memory<u32>(esi + 8);
    edx = eax;
    edx -= ebx;
    ecx = ebp - 0x28;
    push(c, ecx);
    edx = u32(s32(edx) >> 4);
    edi -= edx;
    push(c, edi);
    push(c, eax);
    ecx = esi;
    memory<u8>(ebp - 4) = u8(3);
    enter(c, esp, 0x87B5D0u, 0x87C57Fu);  // uninitialized_fill_native_damageable_fake_effect_rows_0087b5d0
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    esi -= eax;
    eax = ebp - 0x28;
    push(c, eax);
    push(c, esi);
    push(c, ebx);
    memory<u32>(ebp - 4) = 0;
    enter(c, esp, 0x878C40u, 0x87C59Cu);  // fill_native_damageable_fake_effect_rows_00878c40
    esp += 0xCu;
    goto at87C5FC;
at87C5C4:
    edi = edi << 4;
    ecx = edi;
    push(c, eax);
    edi = eax;
    edi -= ecx;
    push(c, eax);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x87BC50u, 0x87C5DAu);  // uninitialized_copy_native_damageable_fake_effect_rows_0087bc50
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp - 0x18);
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, 0x879870u, 0x87C5E8u);  // copy_backward_native_damageable_fake_effect_rows_00879870
    ecx = memory<u32>(ebp + 0x14);
    edx = ebp - 0x28;
    push(c, edx);
    eax = ecx + ebx;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x878C40u, 0x87C5F9u);  // fill_native_damageable_fake_effect_rows_00878c40
    esp += 0x18u;
at87C5FC:
    eax = memory<u32>(ebp - 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at87C621;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0x87C614u);
    if (eax != 0) goto at87C621;
    ecx = memory<u32>(ebp - 0x1C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    enter(c, esp, edx, 0x87C621u);
at87C621:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// AD196A Catch_All_00ad196a
void enter_AD196A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esi = memory<u32>(ebp - 0x18);
    edi = memory<u32>(ebp + 8);
    if (esi == edi) goto atAD1982;
atAD1974:
    ecx = esi;
    enter(c, esp, 0xAD0860u, 0xAD197Bu);  // GuiTextureRef_Release_00ad0860
    esi += 0x2Cu;
    if (esi != edi) goto atAD1974;
atAD1982:
    ebx = 0;
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, 0xBF6885u, 0xAD198Bu);
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// AD2306 Catch_All_00ad2306
void enter_AD2306(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx = memory<u32>(ebp - 0x14);
    enter(c, entry, 0xAD21B0u, 0xAD230Eu);  // STL_Vector_TidyDestroy_00ad21b0
    word4 = 0;
    word8 = 0;
    enter(c, entry - 8, 0xBF6885u, 0xAD2317u);
    x32::trap(c, 0xAD2317u); return;
}

// B83137 BSP_SceneRegistryVector_InsertGrowthCatch
void enter_B83137(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    edx = memory<u32>(ebp + 0x14);
    push(c, edx);
    enter(c, esp, 0xBF65ACu, 0xB83140u);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xBF6885u, 0xB8314Cu);
    ebx = memory<u32>(esi + 8);
    edi = memory<u32>(ebp + 0xC);
    eax = ebx;
    eax -= edi;
    eax = u32(s32(eax) >> 3);
    if (eax >= edx) goto atB831C2;
    eax = edx * 8;
    memory<u32>(ebp + 0x14) = eax;
    eax += edi;
    push(c, eax);
    push(c, ebx);
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0xB82C90u, 0xB83173u);  // SceneRegistryVector_CopyPairRange
    eax = memory<u32>(esi + 8);
    edx = eax;
    ecx = ebp - 0x1C;
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x10);
    edx -= edi;
    edx = u32(s32(edx) >> 3);
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp - 4) = 2;
    enter(c, esp, 0xB82B80u, 0xB83196u);  // SceneRegistry_FillIteratorPairsEnd
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = ebp - 0x1C;
    push(c, ecx);
    esi -= eax;
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0xB824F0u, 0xB831ACu);  // SceneRegistryVector_AssignPairRange
    esp += 0xCu;
    ecx = memory<u32>(ebp - 0xC);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
atB831C2:
    ecx = edx * 8;
    push(c, ebx);
    eax = ebx;
    eax -= ecx;
    push(c, ebx);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, 0xB82C90u, 0xB831DDu);  // SceneRegistryVector_CopyPairRange
    edx = memory<u32>(ebp + 0x10);
    push(c, ebx);
    push(c, edx);
    push(c, edi);
    memory<u32>(esi + 8) = eax;
    enter(c, esp, 0xB82A90u, 0xB831EBu);  // SceneRegistryVector_MovePairsBackward
    ecx = memory<u32>(ebp + 0x14);
    eax = ebp - 0x1C;
    push(c, eax);
    ecx += edi;
    push(c, ecx);
    push(c, edi);
    enter(c, esp, 0xB824F0u, 0xB831FBu);  // SceneRegistryVector_AssignPairRange
    esp += 0x18u;
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// BF6340 exception
void enter_BF6340(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    wordC = edi;
    edi = ecx;
    memory<u32>(edi) = 0xD69370u;
    eax = memory<u32>(ebx);
    if (eax == 0) goto atBF637B;
    word10 = eax;
    enter(c, entry - 0x10, 0xC03DE0u, 0xBF635Bu);
    esi = eax;
    ++esi;
    word14 = esi;
    enter(c, entry - 0x14, 0xBF9F1Au, 0xBF6364u);  // _malloc
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    ecx = word10;
    memory<u32>(edi + 4) = eax;
    if (zero) goto atBF637F;
    word10 = memory<u32>(ebx);
    word14 = esi;
    word18 = eax;
    enter(c, entry - 0x18, 0xBF93A4u, 0xBF6376u);
    goto atBF637F;
atBF637B:
    memory<u32>(edi + 4) &= 0;
atBF637F:
    memory<u32>(edi + 8) = 1;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// BF638E exception_00bf638e
void enter_BF638E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = ecx;
    ecx = arg1;
    memory<u32>(eax) = 0xD69370u;
    ecx = memory<u32>(ecx);
    memory<u32>(eax + 8) &= 0;
    memory<u32>(eax + 4) = ecx;
    c.esp = entry + 0xC; return;
}

// BF63A6 exception_00bf63a6
void enter_BF63A6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = ecx;
    memory<u32>(esi) = 0xD69370u;
    eax = memory<u32>(ebx + 8);
    memory<u32>(esi + 8) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    eax = memory<u32>(ebx + 4);
    wordC = edi;
    if (zero) goto atBF63F3;
    if (eax == 0) goto atBF63ED;
    word10 = eax;
    enter(c, entry - 0x10, 0xC03DE0u, 0xBF63CCu);
    edi = eax;
    ++edi;
    word14 = edi;
    enter(c, entry - 0x14, 0xBF9F1Au, 0xBF63D5u);  // _malloc
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    ecx = word10;
    memory<u32>(esi + 4) = eax;
    if (zero) goto atBF63F6;
    word10 = memory<u32>(ebx + 4);
    word14 = edi;
    word18 = eax;
    enter(c, entry - 0x18, 0xBF93A4u, 0xBF63E8u);
    goto atBF63F6;
atBF63ED:
    memory<u32>(esi + 4) &= 0;
    goto atBF63F6;
atBF63F3:
    memory<u32>(esi + 4) = eax;
atBF63F6:
    edi = wordC;
    eax = esi;
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// BFB8F0 __except_handler3
void enter_BFB8F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false, negative = false;
    push(c, ebp);
    ebp = esp;
    esp -= 8;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    push(c, ebp);
    ebx = memory<u32>(ebp + 0xC);
    eax = memory<u32>(ebp + 8);
    if ((memory<u32>(eax + 4) & 6) != 0) goto atBFB9D1;
    memory<u32>(ebp - 8) = eax;
    eax = memory<u32>(ebp + 0x10);
    memory<u32>(ebp - 4) = eax;
    eax = ebp - 8;
    memory<u32>(ebx - 4) = eax;
    esi = memory<u32>(ebx + 0xC);
    edi = memory<u32>(ebx + 8);
    push(c, ebx);
    enter(c, esp, 0xC16960u, 0xBFB929u);
    esp += 4;
    eax |= eax;
    if (s32(eax) <= 0) goto atBFB9C3;
atBFB934:
    if (esi == 0xFFFFFFFFu) goto atBFB9CA;
    ecx = esi + esi * 2;
    eax = memory<u32>(edi + ecx * 4 + 4);
    eax |= eax;
    if (eax == 0) goto atBFB9AE;
    push(c, esi);
    push(c, ebp);
    ebp = ebx + 0x10;
    ebx = 0;
    ecx = 0;
    edx = 0;
    esi = 0;
    edi = 0;
    enter(c, esp, eax, 0xBFB959u);
    ebp = pop(c);
    esi = pop(c);
    ebx = memory<u32>(ebp + 0xC);
    { const u32 result = u32(eax | eax); eax = result; zero = result == 0; negative = s32(result) < 0; }
    if (zero) goto atBFB9AE;
    if (negative) goto atBFB9BC;
    push(c, 1);
    push(c, memory<u32>(ebp + 8));
    enter(c, esp, 0xC1672Fu, 0xBFB96Eu);
    esp += 8;
    edi = memory<u32>(ebx + 8);
    push(c, ebx);
    enter(c, esp, 0xC16764u, 0xBFB97Au);
    esp += 4;
    ebp = ebx + 0x10;
    push(c, esi);
    push(c, ebx);
    enter(c, esp, 0xC167C9u, 0xBFB987u);
    esp += 8;
    ecx = esi + esi * 2;
    push(c, 1);
    eax = memory<u32>(edi + ecx * 4 + 8);
    enter(c, esp, 0xC16879u, 0xBFB998u);  // __NLG_Notify
    eax = memory<u32>(edi + ecx * 4);
    memory<u32>(ebx + 0xC) = eax;
    eax = memory<u32>(edi + ecx * 4 + 8);
    ebx = 0;
    ecx = 0;
    edx = 0;
    esi = 0;
    edi = 0;
    enter(c, esp, eax, 0xBFB9AEu);
atBFB9AE:
    edi = memory<u32>(ebx + 8);
    ecx = esi + esi * 2;
    esi = memory<u32>(edi + ecx * 4);
    goto atBFB934;
atBFB9BC:
    eax = 0;
    goto atBFB9E6;
atBFB9C3:
    eax = memory<u32>(ebp + 8);
    memory<u32>(eax + 4) |= 8;
atBFB9CA:
    eax = 1;
    goto atBFB9E6;
atBFB9D1:
    push(c, ebp);
    ebp = ebx + 0x10;
    push(c, 0xFFFFFFFFu);
    push(c, ebx);
    enter(c, esp, 0xC167C9u, 0xBFB9DDu);
    esp += 8;
    ebp = pop(c);
    eax = 1;
atBFB9E6:
    ebp = pop(c);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// BFE120 __security_check_cookie
void enter_BFE120(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, negative = false, overflow = false, parity = false, less = false;
    if (ecx != memory<u32>(0xE15590u)) goto atBFE12A;
    c.esp = esp + 4; return;
atBFE12A:
    goto atC185A4;
atC185A4:
    push(c, ebp);
    ebp = esp;
    { const u32 left = esp, right = 0x328u, result = u32(left - right); esp = result; carry = left < right; zero = result == 0; negative = s32(result) < 0; overflow = int64_t(s32(left)) - s32(right) != s32(result); parity = even(result); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(0x109E670u) = eax;
    memory<u32>(0x109E66Cu) = ecx;
    memory<u32>(0x109E668u) = edx;
    memory<u32>(0x109E664u) = ebx;
    memory<u32>(0x109E660u) = esi;
    memory<u32>(0x109E65Cu) = edi;
    memory<u16>(0x109E688u) = u16(0x2Bu);
    memory<u16>(0x109E67Cu) = u16(0x23u);
    memory<u16>(0x109E658u) = u16(0x2Bu);
    memory<u16>(0x109E654u) = u16(0x2Bu);
    memory<u16>(0x109E650u) = u16(0x53u);
    memory<u16>(0x109E64Cu) = u16(0x2Bu);
    push(c, 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11);
    memory<u32>(0x109E680u) = pop(c);
    eax = memory<u32>(ebp);
    memory<u32>(0x109E674u) = eax;
    eax = memory<u32>(ebp + 4);
    memory<u32>(0x109E678u) = eax;
    eax = ebp + 8;
    memory<u32>(0x109E684u) = eax;
    eax = memory<u32>(ebp - 0x320);
    memory<u32>(0x109E5C0u) = 0x10001u;
    eax = memory<u32>(0x109E678u);
    memory<u32>(0x109E574u) = eax;
    memory<u32>(0x109E568u) = 0xC0000409u;
    memory<u32>(0x109E56Cu) = 1;
    eax = memory<u32>(0xE15590u);
    memory<u32>(ebp - 0x328) = eax;
    eax = memory<u32>(0xE15594u);
    memory<u32>(ebp - 0x324) = eax;
    enter(c, esp, memory<u32>(0xCE2108u), 0xC18663u);
    memory<u32>(0x109E5B8u) = eax;
    push(c, 1);
    enter(c, esp, 0xC04EF3u, 0xC1866Fu);  // Crt_ClearDebuggerHookState
    ecx = pop(c);
    push(c, 0);
    enter(c, esp, memory<u32>(0xCE222Cu), 0xC18678u);
    push(c, 0xD6E1CCu);
    enter(c, esp, memory<u32>(0xCE210Cu), 0xC18683u);
    if (memory<u32>(0x109E5B8u) != 0) goto atC18694;
    push(c, 1);
    enter(c, esp, 0xC04EF3u, 0xC18693u);  // Crt_ClearDebuggerHookState
    ecx = pop(c);
atC18694:
    push(c, 0xC0000409u);
    enter(c, esp, memory<u32>(0xCE2228u), 0xC1869Fu);
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2224u), 0xC186A6u);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// BFE3FE __initstdio
void enter_BFE3FE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = memory<u32>(0x109FEC0u);
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = esi;
    word8 = 0x14u;
    esi = word8;
    if (!zero) goto atBFE412;
    eax = 0x200u;
    goto atBFE418;
atBFE412:
    if (s32(eax) >= s32(esi)) goto atBFE41D;
    eax = esi;
atBFE418:
    memory<u32>(0x109FEC0u) = eax;
atBFE41D:
    word8 = 4;
    wordC = eax;
    enter(c, entry - 0xC, 0xC0485Au, 0xBFE425u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = wordC;
    ecx = word8;
    memory<u32>(0x109EEB8u) = eax;
    if (!zero) goto atBFE44E;
    word8 = 4;
    wordC = esi;
    memory<u32>(0x109FEC0u) = esi;
    enter(c, entry - 0xC, 0xC0485Au, 0xBFE43Eu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = wordC;
    ecx = word8;
    memory<u32>(0x109EEB8u) = eax;
    if (!zero) goto atBFE44E;
    word8 = 0x1Au;
    eax = word8;
    esi = word4;
    c.esp = entry + 4; return;
atBFE44E:
    edx = 0;
    ecx = 0xE15598u;
    goto atBFE45C;
atBFE457:
    eax = memory<u32>(0x109EEB8u);
atBFE45C:
    memory<u32>(edx + eax) = ecx;
    ecx += 0x20u;
    edx += 4;
    if (s32(ecx) < 14768152) goto atBFE457;
    word8 = 0xFFFFFFFEu;
    esi = word8;
    edx = 0;
    ecx = 0xE155A8u;
    word8 = edi;
atBFE478:
    edi = edx;
    edi &= 0x1Fu;
    edi = edi * 0x38u;
    eax = edx;
    eax = u32(s32(eax) >> 5);
    eax = memory<u32>(eax * 4 + 0x109EDA0);
    eax = memory<u32>(edi + eax);
    if (eax == 0xFFFFFFFFu) goto atBFE49C;
    if (eax == esi) goto atBFE49C;
    if (eax != 0) goto atBFE49E;
atBFE49C:
    memory<u32>(ecx) = esi;
atBFE49E:
    ecx += 0x20u;
    ++edx;
    if (s32(ecx) < 14767624) goto atBFE478;
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// BFE4AF __endstdio
void enter_BFE4AF(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    enter(c, entry, 0xBFCE5Eu, 0xBFE4B4u);  // _flushall
    if (memory<u8>(0x109DDBCu) == 0) goto atBFE4C2;
    enter(c, entry, 0xC186A8u, 0xBFE4C2u);  // _fcloseall
atBFE4C2:
    word4 = memory<u32>(0x109EEB8u);
    enter(c, entry - 4, 0xBF9DC8u, 0xBFE4CDu);  // _free_00bf9dc8
    ecx = word4;
    c.esp = entry + 4; return;
}

// C03B44 _threadstartex
void enter_C03B44(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    enter(c, entry - 4, 0xC05070u, 0xC03B4Au);  // CRT_SelectThreadDataGetter
    enter(c, entry - 4, 0xC0506Au, 0xC03B4Fu);
    word8 = eax;
    enter(c, entry - 8, 0xC05055u, 0xC03B55u);
    if (eax != 0) goto atC03B84;
    esi = arg1;
    word8 = esi;
    enter(c, entry - 8, 0xC0506Au, 0xC03B63u);
    wordC = eax;
    enter(c, entry - 0xC, 0xC050A2u, 0xC03B69u);
    if (eax != 0) goto atC03B7A;
    enter(c, entry - 4, memory<u32>(0xCE2258u), 0xC03B73u);
    word8 = eax;
    enter(c, entry - 8, memory<u32>(0xCE22C8u), 0xC03B7Au);
atC03B7A:
    enter(c, entry - 4, memory<u32>(0xCE223Cu), 0xC03B80u);
    memory<u32>(esi) = eax;
    goto atC03BA0;
atC03B84:
    ecx = arg1;
    edx = memory<u32>(ecx + 0x54);
    memory<u32>(eax + 0x54) = edx;
    edx = memory<u32>(ecx + 0x58);
    memory<u32>(eax + 0x58) = edx;
    edx = memory<u32>(ecx + 4);
    word8 = ecx;
    memory<u32>(eax + 4) = edx;
    enter(c, entry - 8, 0xC05246u, 0xC03BA0u);
atC03BA0:
    if (memory<u32>(0xD693DCu) == 0) goto atC03BBE;
    word8 = 0xD693DCu;
    enter(c, entry - 8, 0xC16DD0u, 0xC03BB3u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word8;
    if (zero) goto atC03BBE;
    enter(c, entry - 4, memory<u32>(0xD693DCu), 0xC03BBEu);
atC03BBE:
    enter(c, entry - 4, 0xC03B03u, 0xC03BC3u);
    x32::trap(c, 0xC03BC3u); return;
}

// C07991 ___InternalCxxFrameHandler
void enter_C07991(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg8 = memory<u32>(entry + 0x20), &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14);
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    enter(c, entry - 0x10, 0xC0522Eu, 0xC0799Cu);
    { const u32 left = memory<u32>(eax + 0x20C), right = 0, result = u32(left - right); zero = result == 0; }
    eax = arg5;
    ecx = arg1;
    edi = 0xE06D7363u;
    esi = 0x1FFFFFFFu;
    ebx = 0x19930522u;
    if (!zero) goto atC079DA;
    edx = memory<u32>(ecx);
    if (edx == edi) goto atC079DA;
    if (edx == 0x80000026u) goto atC079DA;
    edx = memory<u32>(eax);
    edx &= esi;
    if (edx < ebx) goto atC079DA;
    if ((memory<u8>(eax + 0x20) & 1) != 0) goto atC07A6D;
atC079DA:
    if ((memory<u8>(ecx + 4) & 0x66u) == 0) goto atC07A03;
    if (memory<u32>(eax + 4) == 0) goto atC07A6D;
    if (arg6 != 0) goto atC07A6D;
    word14 = 0xFFFFFFFFu;
    word18 = eax;
    word1C = arg4;
    word20 = arg2;
    enter(c, entry - 0x20, 0xC069A2u, 0xC079FEu);
    goto atC07A6D;
atC07A03:
    if (memory<u32>(eax + 0xC) != 0) goto atC07A1B;
    edx = memory<u32>(eax);
    edx &= esi;
    if (edx < 0x19930521u) goto atC07A6D;
    if (memory<u32>(eax + 0x1C) == 0) goto atC07A6D;
atC07A1B:
    if (memory<u32>(ecx) != edi) goto atC07A51;
    if (memory<u32>(ecx + 0x10) < 3) goto atC07A51;
    if (memory<u32>(ecx + 0x14) <= ebx) goto atC07A51;
    edx = memory<u32>(ecx + 0x1C);
    edx = memory<u32>(edx + 8);
    if (edx == 0) goto atC07A51;
    esi = part<u8>(arg8, 0);
    word14 = esi;
    word18 = arg7;
    word1C = arg6;
    word20 = eax;
    word24 = arg4;
    word28 = arg3;
    word2C = arg2;
    word30 = ecx;
    enter(c, entry - 0x30, edx, 0xC07A4Cu);
    goto atC07A70;
atC07A51:
    word14 = arg7;
    word18 = arg6;
    word1C = arg8;
    word20 = eax;
    word24 = arg4;
    word28 = arg3;
    word2C = arg2;
    word30 = ecx;
    enter(c, entry - 0x30, 0xC07623u, 0xC07A6Au);
atC07A6D:
    eax = 0;
    ++eax;
atC07A70:
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C07C00 __SEH_prolog4: the frame setup of every function with a __try/__except or C++ cleanup (MSVC 8 CRT). On entry [esp] = the return address,
// [esp+4] = the function's scope table, [esp+8] = the size of its locals. Builds the frame, links the exception record into fs:0, saves the cookie-xored
// scope table. Leaves ebp = the frame, eax = the new fs:0 record; returns through the saved return address. (The epilog is C07C45.)
void enter_C07C00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0xC07C90u);                                // __except_handler4
    push(c, memory<u32>(x32::g_fs));                   // the previous record
    eax = memory<u32>(esp + 0x10);                     // the size of the locals
    memory<u32>(esp + 0x10) = ebp;                     // its slot keeps the caller's ebp
    ebp = esp + 0x10;
    esp -= eax;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    eax = memory<u32>(0xE15590u);                      // __security_cookie
    memory<u32>(ebp - 4) ^= eax;
    eax ^= ebp;
    push(c, eax);
    memory<u32>(ebp - 0x18) = esp;
    push(c, memory<u32>(ebp - 8));                     // the return address, taken by the ret below
    eax = memory<u32>(ebp - 4);
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;                // the try level: none
    memory<u32>(ebp - 8) = eax;
    eax = ebp - 0x10;
    memory<u32>(x32::g_fs) = eax;
    c.esp = esp + 4; return;
}

// C07C45 __SEH_epilog4
void enter_C07C45(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    memory<u32>(x32::g_fs) = ecx;
    ecx = pop(c);
    edi = pop(c);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    push(c, ecx);
    c.esp = esp + 4; return;
}

// BF7C6E __ehvec_dtor (stdcall, ret 10h): ptr, element size, count, destructor (thiscall). Destroys the elements from the last one to the first.
// The exe's scope table also has a termination handler (BF7CB9) that finishes the loop through BF7C10 when a destructor throws; here a throwing
// destructor is not continued (the game's destructors do not throw; the handler was only ever run on the normal exit, where it does nothing).
void enter_BF7C6E(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 ptr = memory<u32>(entry + 4);
    const u32 size = memory<u32>(entry + 8);
    s32 count = s32(memory<u32>(entry + 0xC));
    const u32 destructor = memory<u32>(entry + 0x10);
    ptr += size * u32(count);
    c.eax = size * u32(count);                         // what the exe leaves in eax when no destructor runs
    while (--count >= 0) {
        ptr -= size;
        c.ecx = ptr;
        enter(c, entry - 4, destructor, 0xBF7C9Cu);
    }
    c.esp = entry + 0x14; return;
}

// BF7CD1 __ehvec_ctor (stdcall, ret 14h): ptr, element size, count, constructor (thiscall), destructor. Constructs the elements from the first to the last.
// A throwing constructor would have the termination handler (BF7D1E) destroy the finished ones through BF7C10; that path is not followed here.
void enter_BF7CD1(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 ptr = memory<u32>(entry + 4);
    const u32 size = memory<u32>(entry + 8);
    const s32 count = s32(memory<u32>(entry + 0xC));
    const u32 constructor = memory<u32>(entry + 0x10);
    s32 i = 0;
    for (; i < count; ++i) {
        c.ecx = ptr;
        enter(c, entry - 4, constructor, 0xBF7CF8u);
        ptr += size;
    }
    c.eax = u32(i);                                    // the exe's loop counter is left in eax
    c.esp = entry + 0x18; return;
}

// C0DBC4 __local_unwind4
void enter_C0DBC4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edx = arg1;
    eax = arg2;
    ecx = arg3;
    word10 = ebp;
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    word20 = ecx;
    word24 = 0xC0DC54u;
    word28 = memory<u32>(x32::g_fs);
    eax = memory<u32>(0xE15590u);
    eax ^= (entry - 0x28);
    word20 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x28);
atC0DBF6:
    eax = arg2;
    ebx = memory<u32>(eax + 8);
    ecx = arg1;
    ebx ^= memory<u32>(ecx);
    esi = memory<u32>(eax + 0xC);
    if (esi == 0xFFFFFFFEu) goto atC0DC46;
    edx = arg3;
    if (edx == 0xFFFFFFFEu) goto atC0DC18;
    if (esi <= edx) goto atC0DC46;
atC0DC18:
    esi = esi + esi * 2;
    ebx = ebx + esi * 4 + 0x10;
    ecx = memory<u32>(ebx);
    memory<u32>(eax + 0xC) = ecx;
    if (memory<u32>(ebx + 4) != 0) goto atC0DBF6;
    word2C = 0x101u;
    eax = memory<u32>(ebx + 8);
    enter(c, entry - 0x2C, 0xC16879u, 0xC0DC37u);  // __NLG_Notify
    ecx = 1;
    eax = memory<u32>(ebx + 8);
    enter(c, entry - 0x28, 0xC16898u, 0xC0DC44u);  // CrtCallCleanupInheritedFrame
    goto atC0DBF6;
atC0DC46:
    memory<u32>(x32::g_fs) = word28;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// C0DC54 BSP_CrtSeh4NestedLocalUnwindHandler
void enter_C0DC54(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg1;
    { const u32 result = u32(memory<u32>(ecx + 4) & 6); zero = result == 0; }
    eax = 1;
    if (zero) goto atC0DC99;
    eax = arg2;
    ecx = memory<u32>(eax + 8);
    ecx ^= eax;
    enter(c, entry, 0xBFE120u, 0xC0DC74u);  // __security_check_cookie
    word4 = ebp;
    ebp = memory<u32>(eax + 0x18);
    word8 = memory<u32>(eax + 0xC);
    wordC = memory<u32>(eax + 0x10);
    word10 = memory<u32>(eax + 0x14);
    enter(c, entry - 0x10, 0xC0DBC4u, 0xC0DC86u);  // __local_unwind4
    ebp = word4;
    eax = arg2;
    edx = arg4;
    memory<u32>(edx) = eax;
    eax = 3;
atC0DC99:
    c.esp = entry + 4; return;
}

// C0DCB6 _EH4_CallFilterFunc
void enter_C0DCB6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    push(c, ebx);
    ebp = edx;
    eax = 0;
    ebx = 0;
    edx = 0;
    esi = 0;
    edi = 0;
    enter(c, esp, ecx, 0xC0DCC8u);
    ebx = pop(c);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// C0DCCD _EH4_TransferToHandler
void enter_C0DCCD(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ebp = edx;
    esi = ecx;
    eax = ecx;
    word4 = 1;
    enter(c, entry - 4, 0xC16879u, 0xC0DCDAu);  // __NLG_Notify
    eax = 0;
    ebx = 0;
    ecx = 0;
    edx = 0;
    edi = 0;
    { leaveTo(c, entry, esi); return; }
}

// C0DCE6 _EH4_GlobalUnwind
void enter_C0DCE6(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    word14 = 0;
    word18 = 0;
    word1C = 0xC0DCFBu;
    word20 = ecx;
    enter(c, entry - 0x20, 0xC2F25Cu, 0xC0DCFBu);  // RtlUnwind
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C0DD00 _EH4_LocalUnwind
void enter_C0DD00(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = arg1;
    word8 = edx;
    wordC = ecx;
    word10 = arg2;
    enter(c, entry - 0x10, 0xC0DBC4u, 0xC0DD10u);  // __local_unwind4
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// C119BF __heap_init
void enter_C119BF(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = 0;
    { const u32 left = arg1, right = eax, result = u32(left - right); zero = result == 0; }
    word4 = 0;
    setLow(eax, (zero) ? 1 : 0);
    word8 = 0x1000u;
    wordC = eax;
    enter(c, entry - 0xC, memory<u32>(0xCE208Cu), 0xC119D6u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0x109E1BCu) = eax;
    if (!zero) goto atC119E2;
atC119DF:
    eax = 0;
    c.esp = entry + 4; return;
atC119E2:
    enter(c, entry, 0xC11964u, 0xC119E7u);  // ___heap_select
    { const u32 left = eax, right = 3, result = u32(left - right); zero = result == 0; }
    memory<u32>(0x109ED7Cu) = eax;
    if (!zero) goto atC11A15;
    word4 = 0x3F8u;
    enter(c, entry - 4, 0xC11CF5u, 0xC119FBu);  // ___sbh_heap_init
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word4;
    if (!zero) goto atC11A15;
    word4 = memory<u32>(0x109E1BCu);
    enter(c, entry - 4, memory<u32>(0xCE2090u), 0xC11A0Cu);
    memory<u32>(0x109E1BCu) &= 0;
    goto atC119DF;
atC11A15:
    eax = 0;
    ++eax;
    c.esp = entry + 4; return;
}

// C11CF5 ___sbh_heap_init
void enter_C11CF5(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = 0x140u;
    word8 = 0;
    wordC = memory<u32>(0x109E1BCu);
    enter(c, entry - 0xC, memory<u32>(0xCE20F8u), 0xC11D08u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0x109ED68u) = eax;
    if (!zero) goto atC11D12;
    c.esp = entry + 4; return;
atC11D12:
    ecx = arg1;
    memory<u32>(0x109E310u) &= 0;
    memory<u32>(0x109ED64u) &= 0;
    memory<u32>(0x109ED70u) = eax;
    eax = 0;
    memory<u32>(0x109ED6Cu) = ecx;
    memory<u32>(0x109ED74u) = 0x10u;
    ++eax;
    c.esp = entry + 4; return;
}

// C13048 __raise_exc_ex
void enter_C13048(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10);
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    setLow(ecx, part<u8>(arg3, 0));
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    edi = 0;
    memory<u32>(eax + 4) = edi;
    eax = arg1;
    ebx = 0;
    memory<u32>(eax + 8) = edi;
    eax = arg1;
    ++ebx;
    { const u8 result = u8(u8(ecx) & 0x10u); zero = result == 0; }
    memory<u32>(eax + 0xC) = edi;
    if (zero) goto atC1307A;
    eax = arg1;
    memory<u32>(eax + 4) |= ebx;
    arg3 = 0xC000008Fu;
atC1307A:
    if ((u8(ecx) & 2) == 0) goto atC1308D;
    eax = arg1;
    memory<u32>(eax + 4) |= 2;
    arg3 = 0xC0000093u;
atC1308D:
    if ((u8(ebx) & u8(ecx)) == 0) goto atC1309F;
    eax = arg1;
    memory<u32>(eax + 4) |= 4;
    arg3 = 0xC0000091u;
atC1309F:
    if ((u8(ecx) & 4) == 0) goto atC130B2;
    eax = arg1;
    memory<u32>(eax + 4) |= 8;
    arg3 = 0xC000008Eu;
atC130B2:
    if ((u8(ecx) & 8) == 0) goto atC130C5;
    eax = arg1;
    memory<u32>(eax + 4) |= 0x10u;
    arg3 = 0xC0000090u;
atC130C5:
    esi = arg2;
    ecx = memory<u32>(esi);
    eax = arg1;
    ecx = ecx << 4;
    ecx = ~ecx;
    ecx ^= memory<u32>(eax + 8);
    ecx &= 0x10u;
    memory<u32>(eax + 8) ^= ecx;
    ecx = memory<u32>(esi);
    eax = arg1;
    ecx += ecx;
    ecx = ~ecx;
    ecx ^= memory<u32>(eax + 8);
    ecx &= 8;
    memory<u32>(eax + 8) ^= ecx;
    ecx = memory<u32>(esi);
    eax = arg1;
    ecx = ecx >> 1;
    ecx = ~ecx;
    ecx ^= memory<u32>(eax + 8);
    ecx &= 4;
    memory<u32>(eax + 8) ^= ecx;
    ecx = memory<u32>(esi);
    eax = arg1;
    ecx = ecx >> 3;
    ecx = ~ecx;
    ecx ^= memory<u32>(eax + 8);
    ecx &= 2;
    memory<u32>(eax + 8) ^= ecx;
    ecx = memory<u32>(esi);
    eax = arg1;
    ecx = ecx >> 5;
    ecx = ~ecx;
    ecx ^= memory<u32>(eax + 8);
    ecx &= ebx;
    memory<u32>(eax + 8) ^= ecx;
    enter(c, entry - 0x10, 0xC13890u, 0xC13129u);  // __statfp
    if ((u8(ebx) & u8(eax)) == 0) goto atC13134;
    ecx = arg1;
    memory<u32>(ecx + 0xC) |= 0x10u;
atC13134:
    if ((u8(eax) & 4) == 0) goto atC1313F;
    ecx = arg1;
    memory<u32>(ecx + 0xC) |= 8;
atC1313F:
    if ((u8(eax) & 8) == 0) goto atC1314A;
    ecx = arg1;
    memory<u32>(ecx + 0xC) |= 4;
atC1314A:
    if ((u8(eax) & 0x10u) == 0) goto atC13155;
    ecx = arg1;
    memory<u32>(ecx + 0xC) |= 2;
atC13155:
    if ((u8(eax) & 0x20u) == 0) goto atC1315F;
    eax = arg1;
    memory<u32>(eax + 0xC) |= ebx;
atC1315F:
    eax = memory<u32>(esi);
    ecx = 0xC00u;
    eax &= ecx;
    if (eax == 0) goto atC1319F;
    if (eax == 0x400u) goto atC13193;
    if (eax == 0x800u) goto atC13184;
    if (eax != ecx) goto atC131A5;
    eax = arg1;
    memory<u32>(eax) |= 3;
    goto atC131A5;
atC13184:
    eax = arg1;
    ecx = memory<u32>(eax);
    ecx &= 0xFFFFFFFEu;
    ecx |= 2;
atC1318F:
    memory<u32>(eax) = ecx;
    goto atC131A5;
atC13193:
    eax = arg1;
    ecx = memory<u32>(eax);
    ecx &= 0xFFFFFFFDu;
    ecx |= ebx;
    goto atC1318F;
atC1319F:
    eax = arg1;
    memory<u32>(eax) &= 0xFFFFFFFCu;
atC131A5:
    eax = memory<u32>(esi);
    ecx = 0x300u;
    eax &= ecx;
    if (eax == 0) goto atC131D0;
    if (eax == 0x200u) goto atC131C3;
    if (eax != ecx) goto atC131DD;
    eax = arg1;
    memory<u32>(eax) &= 0xFFFFFFE3u;
    goto atC131DD;
atC131C3:
    eax = arg1;
    ecx = memory<u32>(eax);
    ecx &= 0xFFFFFFE7u;
    ecx |= 4;
    goto atC131DB;
atC131D0:
    eax = arg1;
    ecx = memory<u32>(eax);
    ecx &= 0xFFFFFFEBu;
    ecx |= 8;
atC131DB:
    memory<u32>(eax) = ecx;
atC131DD:
    eax = arg1;
    ecx = arg4;
    ecx = ecx << 5;
    ecx ^= memory<u32>(eax);
    ecx &= 0x1FFE0u;
    memory<u32>(eax) ^= ecx;
    eax = arg1;
    memory<u32>(eax + 0x20) |= ebx;
    { const u32 left = arg7, right = edi, result = u32(left - right); zero = result == 0; }
    eax = arg1;
    edi = arg6;
    if (zero) goto atC13227;
    memory<u32>(eax + 0x20) &= 0xFFFFFFE1u;
    eax = arg5;
    fpu.push(memory<float>(eax));
    eax = arg1;
    memory<float>(eax + 0x10) = float(fpu.pop());
    eax = arg1;
    memory<u32>(eax + 0x60) |= ebx;
    eax = arg1;
    memory<u32>(eax + 0x60) &= 0xFFFFFFE1u;
    fpu.push(memory<float>(edi));
    eax = arg1;
    memory<float>(eax + 0x50) = float(fpu.pop());
    goto atC1325B;
atC13227:
    ecx = memory<u32>(eax + 0x20);
    ecx &= 0xFFFFFFE3u;
    ecx |= 2;
    memory<u32>(eax + 0x20) = ecx;
    eax = arg5;
    fpu.push(memory<double>(eax));
    eax = arg1;
    memory<double>(eax + 0x10) = fpu.pop();
    eax = arg1;
    memory<u32>(eax + 0x60) |= ebx;
    eax = arg1;
    ecx = memory<u32>(eax + 0x60);
    ecx &= 0xFFFFFFE3u;
    ecx |= 2;
    memory<u32>(eax + 0x60) = ecx;
    fpu.push(memory<double>(edi));
    eax = arg1;
    memory<double>(eax + 0x50) = fpu.pop();
atC1325B:
    enter(c, entry - 0x10, 0xC1389Bu, 0xC13260u);  // __clrfp
    eax = entry + 4;
    word14 = eax;
    word18 = ebx;
    word1C = 0;
    word20 = arg3;
    enter(c, entry - 0x20, memory<u32>(0xCE2280u), 0xC13270u);
    ecx = arg1;
    if ((memory<u8>(ecx + 8) & 0x10u) == 0) goto atC1327C;
    memory<u32>(esi) &= 0xFFFFFFFEu;
atC1327C:
    if ((memory<u8>(ecx + 8) & 8) == 0) goto atC13285;
    memory<u32>(esi) &= 0xFFFFFFFBu;
atC13285:
    if ((memory<u8>(ecx + 8) & 4) == 0) goto atC1328E;
    memory<u32>(esi) &= 0xFFFFFFF7u;
atC1328E:
    if ((memory<u8>(ecx + 8) & 2) == 0) goto atC13297;
    memory<u32>(esi) &= 0xFFFFFFEFu;
atC13297:
    if ((memory<u8>(ecx + 8) & u8(ebx)) == 0) goto atC1329F;
    memory<u32>(esi) &= 0xFFFFFFDFu;
atC1329F:
    eax = memory<u32>(ecx);
    eax &= 3;
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); eax = result; zero = result == 0; }
    edx = 0xFFFFF3FFu;
    if (zero) goto atC132DE;
    --eax;
    if (eax == 0) goto atC132D0;
    --eax;
    if (eax == 0) goto atC132C0;
    --eax;
    if (eax != 0) goto atC132E0;
    memory<u32>(esi) |= 0xC00u;
    goto atC132E0;
atC132C0:
    eax = memory<u32>(esi);
    eax &= 0xFFFFFBFFu;
    eax |= 0x800u;
atC132CC:
    memory<u32>(esi) = eax;
    goto atC132E0;
atC132D0:
    eax = memory<u32>(esi);
    eax &= 0xFFFFF7FFu;
    eax |= 0x400u;
    goto atC132CC;
atC132DE:
    memory<u32>(esi) &= edx;
atC132E0:
    eax = memory<u32>(ecx);
    eax = eax >> 2;
    eax &= 7;
    eax -= ebx;
    if (eax == 0) goto atC13301;
    --eax;
    if (eax == 0) goto atC132F6;
    --eax;
    if (eax != 0) goto atC1330C;
    memory<u32>(esi) &= edx;
    goto atC1330C;
atC132F6:
    eax = memory<u32>(esi);
    eax &= edx;
    eax |= 0x200u;
    goto atC1330A;
atC13301:
    eax = memory<u32>(esi);
    eax &= edx;
    eax |= 0x300u;
atC1330A:
    memory<u32>(esi) = eax;
atC1330C:
    if (arg7 == ebx) goto atC13318;
    fpu.push(memory<float>(ecx + 0x50));
    memory<float>(edi) = float(fpu.pop());
    goto atC1331D;
atC13318:
    fpu.push(memory<double>(ecx + 0x50));
    memory<double>(edi) = fpu.pop();
atC1331D:
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C13322 __raise_exc
void enter_C13322(Cpu& c) {
    using namespace plain;
    u32 &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC);
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0;
    wordC = arg6;
    word10 = arg5;
    word14 = arg4;
    word18 = arg3;
    word1C = arg2;
    word20 = arg1;
    enter(c, entry - 0x20, 0xC13048u, 0xC1333Eu);  // __raise_exc_ex
    ebp = word4;
    c.esp = entry + 4; return;
}

// C13364 __handle_exc
void enter_C13364(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    word18 = ebx;
    word1C = esi;
    ebx = 0;
    esi = eax;
    esi &= 0x1Fu;
    ++ebx;
    { const u8 result = u8(u8(eax) & 8); zero = result == 0; }
    word8 = esi;
    if (zero) goto atC13392;
    if ((part<u8>(arg3, 0) & u8(ebx)) == 0) goto atC13392;
    word20 = ebx;
    enter(c, entry - 0x20, 0xC138CEu, 0xC13389u);  // LIBCRT_unmatched_00c138ce
    ecx = word20;
    esi &= 0xFFFFFFF7u;
    goto atC13523;
atC13392:
    if ((u8(eax) & 4) == 0) goto atC133AC;
    if ((part<u8>(arg3, 0) & 4) == 0) goto atC133AC;
    word20 = 4;
    enter(c, entry - 0x20, 0xC138CEu, 0xC133A3u);  // LIBCRT_unmatched_00c138ce
    ecx = word20;
    esi &= 0xFFFFFFFBu;
    goto atC13523;
atC133AC:
    if ((u8(ebx) & u8(eax)) == 0) goto atC1344E;
    if ((part<u8>(arg3, 0) & 8) == 0) goto atC1344E;
    word20 = 8;
    enter(c, entry - 0x20, 0xC138CEu, 0xC133C5u);  // LIBCRT_unmatched_00c138ce
    eax = arg3;
    ecx = word20;
    ecx = 0xC00u;
    eax &= ecx;
    if (eax == 0) goto atC13426;
    if (eax == 0x400u) goto atC13410;
    if (eax == 0x800u) goto atC133FA;
    if (eax != ecx) goto atC13446;
    fpu.push(0.0);
    ecx = arg2;
    fpu.compare(fpu[0], memory<double>(ecx)); fpu.drop();
    setWord(eax, fpu.status());
    fpu.push(memory<double>(0xE165B0u));
    if (!even((high(eax) & 5))) goto atC13444;
    goto atC13442;
atC133FA:
    fpu.push(0.0);
    ecx = arg2;
    fpu.compare(fpu[0], memory<double>(ecx)); fpu.drop();
    setWord(eax, fpu.status());
    if (!even((high(eax) & 5))) goto atC13434;
    fpu.push(memory<double>(0xE165B0u));
    goto atC13442;
atC13410:
    fpu.push(0.0);
    ecx = arg2;
    fpu.compare(fpu[0], memory<double>(ecx)); fpu.drop();
    setWord(eax, fpu.status());
    if (even((high(eax) & 5))) goto atC1343C;
    fpu.push(memory<double>(0xE165B0u));
    goto atC13444;
atC13426:
    fpu.push(0.0);
    ecx = arg2;
    fpu.compare(fpu[0], memory<double>(ecx)); fpu.drop();
    setWord(eax, fpu.status());
    if (even((high(eax) & 5))) goto atC1343C;
atC13434:
    fpu.push(memory<double>(0xE165A0u));
    goto atC13444;
atC1343C:
    fpu.push(memory<double>(0xE165A0u));
atC13442:
    fpu[0] = -fpu[0];
atC13444:
    memory<double>(ecx) = fpu.pop();
atC13446:
    esi &= 0xFFFFFFFEu;
    goto atC13523;
atC1344E:
    if ((u8(eax) & 2) == 0) goto atC13523;
    if ((part<u8>(arg3, 0) & 0x10u) == 0) goto atC13523;
    esi = 0;
    if ((u8(eax) & 0x10u) == 0) goto atC13468;
    esi = ebx;
atC13468:
    fpu.push(0.0);
    word20 = edi;
    edi = arg2;
    fpu.compare(fpu[0], memory<double>(edi)); fpu.drop();
    setWord(eax, fpu.status());
    if (!even((high(eax) & 0x44u))) goto atC1350D;
    fpu.push(memory<double>(edi));
    eax = entry - 0xC;
    word24 = eax;
    word28 = ecx;
    word2C = ecx;
    memory<double>(entry - 0x2C) = fpu.pop();
    enter(c, entry - 0x2C, 0xC12F99u, 0xC1348Bu);  // LIBCRT_unmatched_00c12f99
    ecx = wordC;
    memory<double>(entry - 0x14) = fpu.pop();
    ecx += 0xFFFFFA00u;
    if (s32(ecx) >= -1074) goto atC134AF;
    fpu.push(memory<double>(entry - 0x14));
    esi = ebx;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A258u));
    goto atC13503;
atC134AF:
    fpu.push(0.0);
    fpu.compare(fpu[0], memory<double>(entry - 0x14)); fpu.drop();
    setWord(eax, fpu.status());
    if ((high(eax) & 0x41u) != 0) goto atC134BF;
    edx = ebx;
    goto atC134C1;
atC134BF:
    edx = 0;
atC134C1:
    eax = part<u8>(word10, 2);
    eax &= 0xFu;
    eax |= 0x10u;
    part<u16>(word10, 2) = u16(u16(eax));
    eax = 0xFFFFFC03u;
    if (s32(ecx) >= s32(eax)) goto atC134FA;
    eax -= ecx;
atC134DA:
    if ((part<u8>(word14, 0) & u8(ebx)) == 0) goto atC134E5;
    if (esi != 0) goto atC134E5;
    esi = ebx;
atC134E5:
    word14 = word14 >> 1;
    if ((part<u8>(word10, 0) & u8(ebx)) == 0) goto atC134F4;
    word14 |= 0x80000000u;
atC134F4:
    word10 = word10 >> 1;
    --eax;
    if (eax != 0) goto atC134DA;
atC134FA:
    if (edx == 0) goto atC13506;
    fpu.push(memory<double>(entry - 0x14));
    fpu[0] = -fpu[0];
atC13503:
    memory<double>(entry - 0x14) = fpu.pop();
atC13506:
    fpu.push(memory<double>(entry - 0x14));
    memory<double>(edi) = fpu.pop();
    goto atC1350F;
atC1350D:
    esi = ebx;
atC1350F:
    { const u32 result = u32(esi); zero = result == 0; }
    edi = word20;
    if (zero) goto atC1351C;
    word20 = 0x10u;
    enter(c, entry - 0x20, 0xC138CEu, 0xC1351Bu);  // LIBCRT_unmatched_00c138ce
    ecx = word20;
atC1351C:
    word8 &= 0xFFFFFFFDu;
    esi = word8;
atC13523:
    if ((part<u8>(arg1, 0) & 0x10u) == 0) goto atC1353A;
    if ((part<u8>(arg3, 0) & 0x20u) == 0) goto atC1353A;
    word20 = 0x20u;
    enter(c, entry - 0x20, 0xC138CEu, 0xC13536u);  // LIBCRT_unmatched_00c138ce
    ecx = word20;
    esi &= 0xFFFFFFEFu;
atC1353A:
    eax = 0;
    { const u32 result = u32(esi); zero = result == 0; }
    esi = word1C;
    setLow(eax, (zero) ? 1 : 0);
    ebx = word18;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C16784 _unwind_handler_00c16784
void enter_C16784(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = arg1;
    { const u32 result = u32(memory<u32>(ecx + 4) & 6); zero = result == 0; }
    eax = 1;
    if (zero) goto atC167C8;
    eax = arg5;
    ecx = memory<u32>(eax - 4);
    ecx ^= eax;
    enter(c, entry, 0xBFE120u, 0xC167A4u);  // __security_check_cookie
    word4 = ebp;
    ebp = memory<u32>(eax + 0x10);
    edx = memory<u32>(eax + 0x28);
    word8 = edx;
    edx = memory<u32>(eax + 0x24);
    wordC = edx;
    enter(c, entry - 0xC, 0xC167C9u, 0xC167B5u);
    ebp = word4;
    eax = arg2;
    edx = arg4;
    memory<u32>(edx) = eax;
    eax = 3;
atC167C8:
    c.esp = entry + 4; return;
}

// C16879 __NLG_Notify
void enter_C16879(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    word8 = ecx;
    ebx = 0xE16830u;
    ecx = arg1;
    memory<u32>(ebx + 8) = ecx;
    memory<u32>(ebx + 4) = eax;
    memory<u32>(ebx + 0xC) = ebp;
    wordC = ebp;
    word10 = ecx;
    word14 = eax;
    eax = word14;
    ecx = word10;
    ebp = wordC;
    ecx = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// C168A0 _ValidateScopeTableHandlers
void enter_C168A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    word8 = ebp;
    ebp = arg1;
    eax = 0;
    edx |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    wordC = esi;
    if (zero) goto atC16942;
atC168B5:
    ecx = ecx + ecx * 2;
    esi = memory<u32>(ebp + ecx * 4 + 8);
    ebx = ebp + ecx * 4;
    esi -= edi;
    esi &= 0xFFFFF000u;
    if (esi == edx) goto atC168F9;
    if (eax == 0) goto atC168E0;
    ecx = memory<u32>(eax + 0xC);
    if (esi < ecx) goto atC168E0;
    edx = memory<u32>(eax + 8);
    edx += ecx;
    if (esi < edx) goto atC168F7;
atC168E0:
    word10 = esi;
    word14 = edi;
    enter(c, entry - 0x14, 0xC16D80u, 0xC168E7u);  // __FindPESection
    if (eax == 0) goto atC1694B;
    if ((memory<u32>(eax + 0x24) & 0x20000000u) == 0) goto atC1694B;
atC168F7:
    edx = esi;
atC168F9:
    ecx = memory<u32>(ebx + 4);
    if (ecx == 0) goto atC16937;
    ecx -= edi;
    ecx &= 0xFFFFF000u;
    esi = ecx;
    if (esi == edx) goto atC16937;
    ecx = memory<u32>(eax + 0xC);
    if (esi < ecx) goto atC1691E;
    edx = memory<u32>(eax + 8);
    edx += ecx;
    if (esi < edx) goto atC16935;
atC1691E:
    word10 = esi;
    word14 = edi;
    enter(c, entry - 0x14, 0xC16D80u, 0xC16925u);  // __FindPESection
    if (eax == 0) goto atC1694B;
    if ((memory<u32>(eax + 0x24) & 0x20000000u) == 0) goto atC1694B;
atC16935:
    edx = esi;
atC16937:
    ecx = memory<u32>(ebx);
    if (ecx != 0xFFFFFFFFu) goto atC168B5;
atC16942:
    esi = wordC;
    ebp = word8;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
atC1694B:
    esi = wordC;
    ebp = word8;
    eax = 0;
    ebx = word4;
    c.esp = entry + 4; return;
}

// C16D26 _RTC_Terminate
void enter_C16D26(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi, &edi = c.edi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    word8 = edi;
    eax = 0xD83E7Cu;
    edi = 0xD83E7Cu;
    { const u32 left = eax, right = edi, result = u32(left - right); carry = left < right; }
    esi = eax;
    if (!carry) goto atC16D47;
atC16D38:
    eax = memory<u32>(esi);
    if (eax == 0) goto atC16D40;
    enter(c, entry - 8, eax, 0xC16D40u);
atC16D40:
    esi += 4;
    if (esi < edi) goto atC16D38;
atC16D47:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// C16D50 __ValidateImageBase
void enter_C16D50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    ecx = arg1;
    if (memory<u16>(ecx) == 0x5A4Du) goto atC16D5E;
atC16D5B:
    eax = 0;
    c.esp = entry + 4; return;
atC16D5E:
    eax = memory<u32>(ecx + 0x3C);
    eax += ecx;
    if (memory<u32>(eax) != 0x4550u) goto atC16D5B;
    ecx = 0;
    setLow(ecx, (memory<u16>(eax + 0x18) == 0x10Bu) ? 1 : 0);
    eax = ecx;
    c.esp = entry + 4; return;
}

// C16D80 __FindPESection
void enter_C16D80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    eax = arg1;
    ecx = memory<u32>(eax + 0x3C);
    ecx += eax;
    eax = memory<u16>(ecx + 0x14);
    word4 = ebx;
    word8 = esi;
    esi = memory<u16>(ecx + 6);
    edx = 0;
    { const u32 result = u32(esi); carry = false; zero = result == 0; }
    wordC = edi;
    eax = eax + ecx + 0x18;
    if (carry || zero) goto atC16DBC;
    edi = arg2;
atC16DA2:
    ecx = memory<u32>(eax + 0xC);
    if (edi < ecx) goto atC16DB2;
    ebx = memory<u32>(eax + 8);
    ebx += ecx;
    if (edi < ebx) goto atC16DBE;
atC16DB2:
    edx += 1;
    eax += 0x28u;
    if (edx < esi) goto atC16DA2;
atC16DBC:
    eax = 0;
atC16DBE:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// C17643 ___crtInitCritSecNoSpinCount_8
void enter_C17643(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = arg1;
    enter(c, entry - 4, memory<u32>(0xCE220Cu), 0xC1764Du);
    eax = 0;
    ++eax;
    c.esp = entry + 0xC; return;
}

// C17653 ___crtInitCritSecAndSpinCount
// exceptions lead back into it at 1 places
void body_C17653(Cpu& c, u32 resume) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    switch (resume) {
    case 0xC176F0u: goto atC176F0;
    default: break;
    }
    push(c, 0x14u);
    push(c, 0xE037B8u);
    enter(c, esp, 0xC07C00u, 0xC1765Fu);
    edi = 0;
    memory<u32>(ebp - 0x1C) = edi;
    push(c, memory<u32>(0x109E454u));
    enter(c, esp, 0xC04FDEu, 0xC1766Fu);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    esi = eax;
    if (esi != edi) goto atC176C9;
    eax = ebp - 0x1C;
    push(c, eax);
    enter(c, esp, 0xBFBAB2u, 0xC1767Fu);  // __get_osplatform
    ecx = pop(c);
    if (eax == edi) goto atC17691;
    push(c, edi);
    push(c, edi);
    push(c, edi);
    push(c, edi);
    push(c, edi);
    enter(c, esp, 0xBF65BBu, 0xC1768Eu);  // __invoke_watson
    esp += 0x14u;
atC17691:
    if (memory<u32>(ebp - 0x1C) == 1) goto atC176B8;
    push(c, 0xD6E1BCu);  // "kernel32.dll"
    enter(c, esp, memory<u32>(0xCE215Cu), 0xC176A2u);
    if (eax == edi) goto atC176B8;
    push(c, 0xD6E194u);  // "InitializeCriticalSectionAndSpinCount"
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE20F4u), 0xC176B2u);
    esi = eax;
    if (esi != edi) goto atC176BD;
atC176B8:
    esi = 0xC17643u;
atC176BD:
    push(c, esi);
    enter(c, esp, 0xC04F67u, 0xC176C3u);  // CRT_EncodePointerCurrentState
    ecx = pop(c);
    memory<u32>(0x109E454u) = eax;
atC176C9:
    memory<u32>(ebp - 4) = edi;
    push(c, memory<u32>(ebp + 0xC));
    push(c, memory<u32>(ebp + 8));
    enter(c, esp, esi, 0xC176D4u);
    memory<u32>(ebp - 0x20) = eax;
    goto atC17708;
atC176F0:
    esp = memory<u32>(ebp - 0x18);
    if (memory<u32>(ebp - 0x24) != 0xC0000017u) goto atC17704;
    push(c, 8);
    enter(c, esp, memory<u32>(0xCE22BCu), 0xC17704u);
atC17704:
    memory<u32>(ebp - 0x20) &= 0;
atC17708:
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    eax = memory<u32>(ebp - 0x20);
    enter(c, esp, 0xC07C45u, 0xC17717u);  // __SEH_epilog4
    c.esp = esp + 4; return;
}
void enter_C17653(Cpu& c) { x32::run_resume(c, 0xC17653u, body_C17653); }

// C1815E ___security_init_cookie
void enter_C1815E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp -= 0x10u;
    eax = memory<u32>(0xE15590u);
    memory<u32>(ebp - 8) &= 0;
    memory<u32>(ebp - 4) &= 0;
    push(c, ebx);
    push(c, edi);
    edi = 0xBB40E64Eu;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = 0xFFFF0000u;
    if (zero) goto atC1818E;
    if ((ebx & eax) == 0) goto atC1818E;
    eax = ~eax;
    memory<u32>(0xE15594u) = eax;
    goto atC181EE;
atC1818E:
    push(c, esi);
    eax = ebp - 8;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2100u), 0xC18199u);
    esi = memory<u32>(ebp - 4);
    esi ^= memory<u32>(ebp - 8);
    enter(c, esp, memory<u32>(0xCE21DCu), 0xC181A5u);
    esi ^= eax;
    enter(c, esp, memory<u32>(0xCE223Cu), 0xC181ADu);
    esi ^= eax;
    enter(c, esp, memory<u32>(0xCE22ACu), 0xC181B5u);
    esi ^= eax;
    eax = ebp - 0x10;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2270u), 0xC181C1u);
    eax = memory<u32>(ebp - 0xC);
    eax ^= memory<u32>(ebp - 0x10);
    esi ^= eax;
    if (esi != edi) goto atC181D4;
    esi = 0xBB40E64Fu;
    goto atC181DF;
atC181D4:
    if ((ebx & esi) != 0) goto atC181DF;
    eax = esi;
    eax = eax << 16;
    esi |= eax;
atC181DF:
    memory<u32>(0xE15590u) = esi;
    esi = ~esi;
    memory<u32>(0xE15594u) = esi;
    esi = pop(c);
atC181EE:
    edi = pop(c);
    ebx = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C185A4 ___report_gsfailure
void enter_C185A4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, negative = false, overflow = false, parity = false, less = false;
    push(c, ebp);
    ebp = esp;
    { const u32 left = esp, right = 0x328u, result = u32(left - right); esp = result; carry = left < right; zero = result == 0; negative = s32(result) < 0; overflow = int64_t(s32(left)) - s32(right) != s32(result); parity = even(result); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(0x109E670u) = eax;
    memory<u32>(0x109E66Cu) = ecx;
    memory<u32>(0x109E668u) = edx;
    memory<u32>(0x109E664u) = ebx;
    memory<u32>(0x109E660u) = esi;
    memory<u32>(0x109E65Cu) = edi;
    memory<u16>(0x109E688u) = u16(0x2Bu);
    memory<u16>(0x109E67Cu) = u16(0x23u);
    memory<u16>(0x109E658u) = u16(0x2Bu);
    memory<u16>(0x109E654u) = u16(0x2Bu);
    memory<u16>(0x109E650u) = u16(0x53u);
    memory<u16>(0x109E64Cu) = u16(0x2Bu);
    push(c, 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11);
    memory<u32>(0x109E680u) = pop(c);
    eax = memory<u32>(ebp);
    memory<u32>(0x109E674u) = eax;
    eax = memory<u32>(ebp + 4);
    memory<u32>(0x109E678u) = eax;
    eax = ebp + 8;
    memory<u32>(0x109E684u) = eax;
    eax = memory<u32>(ebp - 0x320);
    memory<u32>(0x109E5C0u) = 0x10001u;
    eax = memory<u32>(0x109E678u);
    memory<u32>(0x109E574u) = eax;
    memory<u32>(0x109E568u) = 0xC0000409u;
    memory<u32>(0x109E56Cu) = 1;
    eax = memory<u32>(0xE15590u);
    memory<u32>(ebp - 0x328) = eax;
    eax = memory<u32>(0xE15594u);
    memory<u32>(ebp - 0x324) = eax;
    enter(c, esp, memory<u32>(0xCE2108u), 0xC18663u);
    memory<u32>(0x109E5B8u) = eax;
    push(c, 1);
    enter(c, esp, 0xC04EF3u, 0xC1866Fu);  // Crt_ClearDebuggerHookState
    ecx = pop(c);
    push(c, 0);
    enter(c, esp, memory<u32>(0xCE222Cu), 0xC18678u);
    push(c, 0xD6E1CCu);
    enter(c, esp, memory<u32>(0xCE210Cu), 0xC18683u);
    if (memory<u32>(0x109E5B8u) != 0) goto atC18694;
    push(c, 1);
    enter(c, esp, 0xC04EF3u, 0xC18693u);  // Crt_ClearDebuggerHookState
    ecx = pop(c);
atC18694:
    push(c, 0xC0000409u);
    enter(c, esp, memory<u32>(0xCE2228u), 0xC1869Fu);
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2224u), 0xC186A6u);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C27489 __87except
void enter_C27489(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    const u32 aligned = (entry - 4) & 0xFFFFFFF0u;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &low4 = memory<u32>(aligned - 4), &low40 = memory<u32>(aligned - 0x40), &low84 = memory<u32>(aligned - 0x84), &low88 = memory<u32>(aligned - 0x88);
    u32 &low8C = memory<u32>(aligned - 0x8C), &low90 = memory<u32>(aligned - 0x90), &low94 = memory<u32>(aligned - 0x94), &low98 = memory<u32>(aligned - 0x98);
    u32 &low9C = memory<u32>(aligned - 0x9C), &lowA0 = memory<u32>(aligned - 0xA0), &lowA4 = memory<u32>(aligned - 0xA4), &lowA8 = memory<u32>(aligned - 0xA8);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(0xE15590u);
    eax ^= (aligned - 0x84);
    low4 = eax;
    eax = arg3;
    ecx = memory<u16>(eax);
    low88 = ebx;
    low8C = esi;
    esi = arg2;
    eax = memory<u32>(esi);
    { const u32 left = eax, right = 1, result = u32(left - right); eax = result; zero = result == 0; }
    low90 = edi;
    low84 = ecx;
    if (zero) goto atC274E3;
    --eax;
    if (eax == 0) goto atC274DF;
    --eax;
    if (eax == 0) goto atC274DB;
    --eax;
    if (eax == 0) goto atC274D7;
    --eax;
    if (eax == 0) goto atC274E3;
    --eax;
    --eax;
    if (eax == 0) goto atC274CF;
    --eax;
    if (eax != 0) goto atC2753F;
    low94 = 0x10u;
    goto atC274E5;
atC274CF:
    memory<u32>(esi) = 1;
    goto atC2753F;
atC274D7:
    low94 = 0x12u;
    goto atC274E5;
atC274DB:
    low94 = 0x11u;
    goto atC274E5;
atC274DF:
    low94 = 4;
    goto atC274E5;
atC274E3:
    low94 = 8;
atC274E5:
    ebx = low94;
    low94 = ecx;
    edi = esi + 0x18;
    low98 = edi;
    low9C = ebx;
    enter(c, aligned - 0x9C, 0xC13364u, 0xC274F1u);  // __handle_exc
    if (eax != 0) goto atC2753F;
    eax = arg1;
    if (eax == 0x10u) goto atC27511;
    if (eax == 0x16u) goto atC27511;
    if (eax == 0x1Du) goto atC27511;
    low40 &= 0xFFFFFFFEu;
    goto atC27526;
atC27511:
    ecx = low40;
    fpu.push(memory<double>(esi + 0x10));
    ecx &= 0xFFFFFFE3u;
    memory<double>(aligned - 0x50) = fpu.pop();
    ecx |= 3;
    low40 = ecx;
atC27526:
    low94 = edi;
    ecx = esi + 8;
    low98 = ecx;
    low9C = eax;
    lowA0 = ebx;
    eax = aligned - 0x84;
    lowA4 = eax;
    eax = aligned - 0x80;
    lowA8 = eax;
    enter(c, aligned - 0xA8, 0xC13322u, 0xC2753Cu);  // __raise_exc
atC2753F:
    low94 = 0xFFFFu;
    low98 = low84;
    enter(c, aligned - 0x98, 0xC138A7u, 0xC2754Du);  // __ctrlfp
    { const u32 left = memory<u32>(esi), right = 8, result = u32(left - right); zero = result == 0; }
    ecx = low98;
    ecx = low94;
    if (zero) goto atC27568;
    if (memory<u32>(0xE16BD0u) != 0) goto atC27568;
    low94 = esi;
    enter(c, aligned - 0x94, 0xC28545u, 0xC27563u);  // _matherr
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = low94;
    if (!zero) goto atC27570;
atC27568:
    low94 = memory<u32>(esi);
    enter(c, aligned - 0x94, 0xC13545u, 0xC2756Fu);  // __set_errno_from_matherr
    ecx = low94;
atC27570:
    ecx = low4;
    edi = low90;
    esi = low8C;
    ebx = low88;
    ecx ^= (aligned - 0x84);
    enter(c, aligned - 0x84, 0xBFE120u, 0xC27581u);  // __security_check_cookie
    ebp = word4;
    c.esp = entry + 4; return;
}

// C2DBB0 __termcon
void enter_C2DBB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(0xE16ED0u);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    word4 = esi;
    esi = memory<u32>(0xCE225Cu);
    if (zero) goto atC2DBC9;
    if (eax == 0xFFFFFFFEu) goto atC2DBC9;
    word8 = eax;
    enter(c, entry - 8, esi, 0xC2DBC9u);
atC2DBC9:
    eax = memory<u32>(0xE16ECCu);
    if (eax == 0xFFFFFFFFu) goto atC2DBDB;
    if (eax == 0xFFFFFFFEu) goto atC2DBDB;
    word8 = eax;
    enter(c, entry - 8, esi, 0xC2DBDBu);
atC2DBDB:
    esi = word4;
    c.esp = entry + 4; return;
}

// C2F25C RtlUnwind
void enter_C2F25C(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, memory<u32>(0xCE21B8u)); return; }
}

// C5E123 BSP_NativeStringPool_GetSingleton_ExceptionHandler
void enter_C5E123(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC5E123;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC5E123:
    eax = 0xD841ECu;
    goto atBF6B43;
}

// C5E163 EHHandler_00c5e163
void enter_C5E163(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC5E163;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC5E163:
    eax = 0xD8424Cu;
    goto atBF6B43;
}

// C5E198 EHHandler_00c5e198
void enter_C5E198(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC5E198;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC5E198:
    eax = 0xD842D8u;
    goto atBF6B43;
}

// C5E849 EHHandler_00c5e849
void enter_C5E849(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC5E849;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC5E849:
    eax = 0xD84D50u;
    goto atBF6B43;
}

// C5EEA8 Unwind_00c5eea8
void enter_C5EEA8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0xCu;
    { leaveTo(c, entry, 0x402F70u); return; }  // RecursiveCriticalSection_Destroy
}

// C5EEB3 Unwind_00c5eeb3
void enter_C5EEB3(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x28u;
    { leaveTo(c, entry, 0x435560u); return; }  // TableBacking_FreeIfPresent
}

// C5F371 EHHandler_00c5f371
void enter_C5F371(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC5F371;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC5F371:
    eax = 0xD85BDCu;
    goto atBF6B43;
}

// C5FB80 Unwind_00c5fb80
void enter_C5FB80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ebp - 0x6C);
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xC5FB89u);  // _free
    ecx = word4;
    c.esp = entry + 4; return;
}

// C61A90 Unwind_00c61a90
void enter_C61A90(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x54u;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
}

// C61BE8 Unwind_00c61be8
void enter_C61BE8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x14);
    eax &= 1;
    if (eax == 0) goto atC61C00;
    memory<u32>(ebp - 0x14) &= 0xFFFFFFFEu;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0x468B30u); return; }  // NativeString_DestroyStorage_00468B30
atC61C00:
    c.esp = entry + 4; return;
}

// C63303 BSP_PointAnnouncement_Construct_ExceptionHandler
void enter_C63303(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC63303;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC63303:
    eax = 0xD8B428u;
    goto atBF6B43;
}

// C6333B BSP_PointAnnouncement_Create_ExceptionHandler
void enter_C6333B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6333B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6333B:
    eax = 0xD8B488u;
    goto atBF6B43;
}

// C63540 Unwind_00c63540
void enter_C63540(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp + 8;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
}

// C64D28 EH_MissionEntityLock_Construct
void enter_C64D28(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64D28;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64D28:
    eax = 0xD8D278u;
    goto atBF6B43;
}

// C64D53 EHHandler_00c64d53
void enter_C64D53(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64D53;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64D53:
    eax = 0xD8D2ACu;
    goto atBF6B43;
}

// C64DA8 EH_FrameJobOwner_Construct
void enter_C64DA8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64DA8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64DA8:
    eax = 0xD8D330u;
    goto atBF6B43;
}

// C64DC8 EH_FrameJobOwner_Destroy
void enter_C64DC8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64DC8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64DC8:
    eax = 0xD8D35Cu;
    goto atBF6B43;
}

// C64EE8 EH_FrameJobPool_FreeFailedAllocation
void enter_C64EE8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ebp - 0x18);
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xC64EF1u);  // _free
    ecx = word4;
    c.esp = entry + 4; return;
}

// C64EF3 EH_FrameJobPool_GetSingleton
void enter_C64EF3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64EF3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64EF3:
    eax = 0xD8D4F0u;
    goto atBF6B43;
}

// C64F13 EHHandler_00c64f13
void enter_C64F13(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64F13;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64F13:
    eax = 0xD8D524u;
    goto atBF6B43;
}

// C64F53 BSP_ResourceManagerSingleton_EH_00c64f53
void enter_C64F53(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64F53;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64F53:
    eax = 0xD8D58Cu;
    goto atBF6B43;
}

// C64F93 EH_MissionEntityLock_Get
void enter_C64F93(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC64F93;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC64F93:
    eax = 0xD8D5ECu;
    goto atBF6B43;
}

// C65157 EH_LiveEffectReferences_Reserve
void enter_C65157(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC65157;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC65157:
    eax = 0xD8D8A4u;
    goto atBF6B43;
}

// C65B48 EH_UnitRegistryCountGrowth
void enter_C65B48(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC65B48;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC65B48:
    eax = 0xD8E50Cu;
    goto atBF6B43;
}

// C65C68 EH_LiveEffectManager_Construct
void enter_C65C68(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC65C68;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC65C68:
    eax = 0xD8E698u;
    goto atBF6B43;
}

// C65E73 EH_LiveEffectManager_GetSingleton
void enter_C65E73(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC65E73;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC65E73:
    eax = 0xD8EA20u;
    goto atBF6B43;
}

// C66680 Unwind_00c66680
void enter_C66680(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(ebp - 0x18);
    eax = eax * 0x2Cu;
    eax += memory<u32>(ebp - 0x14);
    word4 = eax;
    ecx = memory<u32>(ebp - 0x10);
    word8 = ecx;
    enter(c, entry - 8, 0x401130u, 0xC66693u);
    c.esp = entry + 4; return;
}

// C669C1 EHHandler_00c669c1
void enter_C669C1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC669C1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC669C1:
    eax = 0xD8F898u;
    goto atBF6B43;
}

// C66F8B EHHandler_00c66f8b
void enter_C66F8B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC66F8B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC66F8B:
    eax = 0xD8FCB4u;
    goto atBF6B43;
}

// C66FA8 EHHandler_00c66fa8
void enter_C66FA8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC66FA8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC66FA8:
    eax = 0xD8FCE0u;
    goto atBF6B43;
}

// C686B3 EHHandler_00c686b3
void enter_C686B3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC686B3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC686B3:
    eax = 0xD917A4u;
    goto atBF6B43;
}

// C68808 EH_handler_00c68808
void enter_C68808(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC68808;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC68808:
    eax = 0xD91980u;
    goto atBF6B43;
}

// C68833 EH_handler_00c68833
void enter_C68833(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC68833;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC68833:
    eax = 0xD919B4u;
    goto atBF6B43;
}

// C688E8 EH_handler_00c688e8
void enter_C688E8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC688E8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC688E8:
    eax = 0xD91AE4u;
    goto atBF6B43;
}

// C68CF7 EH_handler_00c68cf7
void enter_C68CF7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC68CF7;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC68CF7:
    eax = 0xD91FC0u;
    goto atBF6B43;
}

// C68F9B Unwind_00c68f9b
void enter_C68F9B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x1C);
    eax &= 1;
    if (eax == 0) goto atC68FB3;
    memory<u32>(ebp - 0x1C) &= 0xFFFFFFFEu;
    ecx = ebp - 0x14;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atC68FB3:
    c.esp = entry + 4; return;
}

// C68FB4 EH_handler_00c68fb4
void enter_C68FB4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC68FB4;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC68FB4:
    eax = 0xD922D0u;
    goto atBF6B43;
}

// C68FF0 Unwind_00c68ff0
void enter_C68FF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(ebp - 0x14);
    ecx = memory<u32>(eax + 4);
    ecx = ecx << 4;
    edx = memory<u32>(ebp - 0x14);
    ecx += memory<u32>(edx);
    word4 = ecx;
    eax = memory<u32>(ebp - 0x10);
    word8 = eax;
    enter(c, entry - 8, 0x401130u, 0xC69008u);
    c.esp = entry + 4; return;
}

// C6900C EH_handler_00c6900c
void enter_C6900C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6900C;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6900C:
    eax = 0xD92328u;
    goto atBF6B43;
}

// C69088 EH_handler_00c69088
void enter_C69088(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC69088;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC69088:
    eax = 0xD92440u;
    goto atBF6B43;
}

// C6918B EH_handler_00c6918b
void enter_C6918B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6918B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6918B:
    eax = 0xD925A0u;
    goto atBF6B43;
}

// C691EB EH_handler_00c691eb
void enter_C691EB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC691EB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC691EB:
    eax = 0xD92658u;
    goto atBF6B43;
}

// C6920B EH_handler_00c6920b
void enter_C6920B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6920B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6920B:
    eax = 0xD92684u;
    goto atBF6B43;
}

// C6AFA8 BSP_ModelEffectOptions_GetSingleton_ExceptionHandler
void enter_C6AFA8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6AFA8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6AFA8:
    eax = 0xD94564u;
    goto atBF6B43;
}

// C6C240 Unwind_00c6c240
void enter_C6C240(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xB17D70u); return; }  // Material_ReturnRawSlot
}

// C6C248 EHHandler_00c6c248
void enter_C6C248(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6C248;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6C248:
    eax = 0xD95D44u;
    goto atBF6B43;
}

// C6DC30 Unwind_00c6dc30
void enter_C6DC30(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    { leaveTo(c, entry, 0x55A3F0u); return; }  // STL_Tree_Destroy_0055a3f0
}

// C6DC38 Unwind_00c6dc38
void enter_C6DC38(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0xCu;
    { leaveTo(c, entry, 0x55AAB0u); return; }  // STL_Tree_Destroy_0055aab0
}

// C6DC43 Unwind_00c6dc43
void enter_C6DC43(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x18u;
    { leaveTo(c, entry, 0x55AAF0u); return; }  // STL_Tree_Destroy_0055aaf0
}

// C6DC4E Unwind_00c6dc4e
void enter_C6DC4E(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x24u;
    { leaveTo(c, entry, 0x445900u); return; }  // WeatherFloatMap_Destroy
}

// C6DC59 Unwind_00c6dc59
void enter_C6DC59(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x30u;
    { leaveTo(c, entry, 0x4324A0u); return; }  // NativeStringVector_DestroyStorage
}

// C6DC64 Unwind_00c6dc64
void enter_C6DC64(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x40u;
    { leaveTo(c, entry, 0x4324A0u); return; }  // NativeStringVector_DestroyStorage
}

// C6DC6F Unwind_00c6dc6f
void enter_C6DC6F(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x50u;
    { leaveTo(c, entry, 0x55B490u); return; }  // STL_IntScalarTreeMap_Destroy_N20_0055B490
}

// C6DC7A Unwind_00c6dc7a
void enter_C6DC7A(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x5Cu;
    { leaveTo(c, entry, 0x55B110u); return; }  // TMPL_StringVectorVector_Tidy_0055b110
}

// C6DC85 Unwind_00c6dc85
void enter_C6DC85(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x6Cu;
    { leaveTo(c, entry, 0x55A430u); return; }  // STL_Tree_Destroy_0055a430
}

// C6F9D8 EHHandler_00c6f9d8
void enter_C6F9D8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6F9D8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6F9D8:
    eax = 0xD9ACBCu;
    goto atBF6B43;
}

// C6FDEB EHHandler_00c6fdeb
void enter_C6FDEB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC6FDEB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC6FDEB:
    eax = 0xD9B16Cu;
    goto atBF6B43;
}

// C7EA20 EHHandler_00c7ea20
void enter_C7EA20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC7EA20;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC7EA20:
    eax = 0xDAB68Cu;
    goto atBF6B43;
}

// C7EA83 EHHandler_00c7ea83
void enter_C7EA83(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC7EA83;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC7EA83:
    eax = 0xDAB720u;
    goto atBF6B43;
}

// C7EB18 EHHandler_00c7eb18
void enter_C7EB18(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC7EB18;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC7EB18:
    eax = 0xDAB804u;
    goto atBF6B43;
}

// C7EB90 EHHandler_00c7eb90
void enter_C7EB90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC7EB90;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC7EB90:
    eax = 0xDAB8A8u;
    goto atBF6B43;
}

// C7ECC0 EHHandler_00c7ecc0
void enter_C7ECC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC7ECC0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC7ECC0:
    eax = 0xDABB40u;
    goto atBF6B43;
}

// C7EE45 EHHandler_00c7ee45
void enter_C7EE45(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC7EE45;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC7EE45:
    eax = 0xDABB8Cu;
    goto atBF6B43;
}

// C7F260 Unwind_00c7f260
void enter_C7F260(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp - 0x30;
    { leaveTo(c, entry, 0x4324A0u); return; }  // NativeStringVector_DestroyStorage
}

// C7F470 Unwind_00c7f470
void enter_C7F470(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp - 0x28;
    { leaveTo(c, entry, 0x4324A0u); return; }  // NativeStringVector_DestroyStorage
}

// C7F4B0 Unwind_00c7f4b0
void enter_C7F4B0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp + 8;
    { leaveTo(c, entry, 0x4324A0u); return; }  // NativeStringVector_DestroyStorage
}

// C7F530 Unwind_00c7f530
void enter_C7F530(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp - 0x30;
    { leaveTo(c, entry, 0x55B110u); return; }  // TMPL_StringVectorVector_Tidy_0055b110
}

// C7F5C0 Unwind_00c7f5c0
void enter_C7F5C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp - 0x28;
    { leaveTo(c, entry, 0x55B110u); return; }  // TMPL_StringVectorVector_Tidy_0055b110
}

// C7F5E0 Unwind_00c7f5e0
void enter_C7F5E0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp + 8;
    { leaveTo(c, entry, 0x55B110u); return; }  // TMPL_StringVectorVector_Tidy_0055b110
}

// C7F970 Unwind_00c7f970
void enter_C7F970(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    { leaveTo(c, entry, 0x69BA20u); return; }  // SingletonBase_Destruct_00e198e8
}

// C7F978 Unwind_00c7f978
void enter_C7F978(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 8;
    { leaveTo(c, entry, 0x6AA420u); return; }  // STL_Tree_Destroy_006aa420
}

// C7F983 Unwind_00c7f983
void enter_C7F983(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x14u;
    { leaveTo(c, entry, 0x4324A0u); return; }  // NativeStringVector_DestroyStorage
}

// C7F98E Unwind_00c7f98e
void enter_C7F98E(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x24u;
    { leaveTo(c, entry, 0x6A2B00u); return; }  // STL_Tree_Destroy_006a2b00
}

// C7F999 Unwind_00c7f999
void enter_C7F999(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x30u;
    { leaveTo(c, entry, 0x6A7960u); return; }  // STL_StringVectorGroupVector_Tidy_006a7960
}

// C7F9A4 Unwind_00c7f9a4
void enter_C7F9A4(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x40u;
    { leaveTo(c, entry, 0x6A1420u); return; }  // STL_DwordVectorVector_Tidy_006a1420
}

// C7F9AF Unwind_00c7f9af
void enter_C7F9AF(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x54u;
    { leaveTo(c, entry, 0x6A1DF0u); return; }  // STL_Tree_Destroy_006a1df0
}

// C7F9BA Unwind_00c7f9ba
void enter_C7F9BA(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x60u;
    { leaveTo(c, entry, 0x6A7040u); return; }  // STL_Tree_Destroy_006a7040
}

// C7F9C5 Unwind_00c7f9c5
void enter_C7F9C5(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x6Cu;
    { leaveTo(c, entry, 0x6AA420u); return; }  // STL_Tree_Destroy_006aa420
}

// C7F9D0 Unwind_00c7f9d0
void enter_C7F9D0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x78u;
    { leaveTo(c, entry, 0xB669A0u); return; }  // LuaStateOwner_Close_00b669a0
}

// C84B64 EH_UnitPartConstruction
void enter_C84B64(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC84B64;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC84B64:
    eax = 0xDB33F4u;
    goto atBF6B43;
}

// C855C0 BSP_Unwind_ParticlePopulationLockBase
void enter_C855C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0x729420u); return; }  // NativeParticlePopulationLock_ClearBase
}

// C855C8 BSP_FH3_ParticlePopulationLockConstruction
void enter_C855C8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC855C8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC855C8:
    eax = 0xDB46B4u;
    goto atBF6B43;
}

// C85613 BSP_FH3_ParticlePopulationLockPublication
void enter_C85613(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC85613;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC85613:
    eax = 0xDB4714u;
    goto atBF6B43;
}

// C878AC EH_LiveEffectReferences_Append
void enter_C878AC(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC878AC;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC878AC:
    eax = 0xDB71D8u;
    goto atBF6B43;
}

// C8F9A8 EH_handler_00c8f9a8
void enter_C8F9A8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC8F9A8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC8F9A8:
    eax = 0xDC05ACu;
    goto atBF6B43;
}

// C9184D EH_UnitInstance_OnWrecked
void enter_C9184D(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC9184D;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC9184D:
    eax = 0xDC293Cu;
    goto atBF6B43;
}

// C94CC8 BSP_PointEffectManager_Construct_ExceptionHandler
void enter_C94CC8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94CC8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94CC8:
    eax = 0xDC6ABCu;
    goto atBF6B43;
}

// C94CE8 EH_EffectDeletionLock_Construct
void enter_C94CE8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94CE8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94CE8:
    eax = 0xDC6AE8u;
    goto atBF6B43;
}

// C94D13 BSP_PointEffectManager_GetSingleton_ExceptionHandler
void enter_C94D13(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94D13;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94D13:
    eax = 0xDC6B1Cu;
    goto atBF6B43;
}

// C94D33 EH_EffectDeletionLock_GetSingleton
void enter_C94D33(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94D33;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94D33:
    eax = 0xDC6B50u;
    goto atBF6B43;
}

// C94DB1 EHHandler_00c94db1
void enter_C94DB1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94DB1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94DB1:
    eax = 0xDC6BECu;
    goto atBF6B43;
}

// C94DC8 EHHandler_00c94dc8
void enter_C94DC8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94DC8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94DC8:
    eax = 0xDC6C18u;
    goto atBF6B43;
}

// C94E17 BSP_PointEffectReferenceArray_Reserve_ExceptionHandler
void enter_C94E17(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94E17;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94E17:
    eax = 0xDC6C70u;
    goto atBF6B43;
}

// C94E90 EH_LiveEffectManager_Insert
void enter_C94E90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94E90;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94E90:
    eax = 0xDC6CFCu;
    goto atBF6B43;
}

// C94EA8 EH_EffectDeletionList_GrowCount
void enter_C94EA8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94EA8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94EA8:
    eax = 0xDC6D28u;
    goto atBF6B43;
}

// C94EFA BSP_PointEffectInstance_Destroy_ExceptionHandler
void enter_C94EFA(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94EFA;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94EFA:
    eax = 0xDC6D4Cu;
    goto atBF6B43;
}

// C94F99 EH_LiveEffectManager_Destroy
void enter_C94F99(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94F99;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94F99:
    eax = 0xDC6E44u;
    goto atBF6B43;
}

// C94FB8 EH_LiveEffectManager_EnqueueDeletion
void enter_C94FB8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC94FB8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC94FB8:
    eax = 0xDC6E70u;
    goto atBF6B43;
}

// C95022 BSP_PointEffect_Construct_ExceptionHandler
void enter_C95022(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC95022;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC95022:
    eax = 0xDC6E94u;
    goto atBF6B43;
}

// C9515C BSP_PointEffect_Create_ExceptionHandler
void enter_C9515C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC9515C;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC9515C:
    eax = 0xDC6FDCu;
    goto atBF6B43;
}

// C95FC0 BSP_GameplayEffectDefinition_UnwindBase
void enter_C95FC0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    { leaveTo(c, entry, 0xBD30F0u); return; }  // RefCounted_DestroyBase_00bd30f0
}

// C95FC8 BSP_GameplayEffectDefinition_UnwindComponents
void enter_C95FC8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 8;
    { leaveTo(c, entry, 0x86FC30u); return; }  // EffectComponentReferenceArray_Destroy
}

// C95FDE BSP_GameplayEffectDefinition_Destroy_ExceptionHandler
void enter_C95FDE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC95FDE;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC95FDE:
    eax = 0xDC7F7Cu;
    goto atBF6B43;
}

// C96610 BSP_DamageableClassModel_CompilerExceptionHandler
void enter_C96610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC96610;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC96610:
    eax = 0xDC87D8u;
    goto atBF6B43;
}

// C9667E BSP_DamageableClassBinding_CompilerExceptionHandler
void enter_C9667E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC9667E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC9667E:
    eax = 0xDC8900u;
    goto atBF6B43;
}

// C96770 EH_UnitPartPointerVector_InsertCopies
void enter_C96770(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atC96770;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atC96770:
    eax = 0xDC8AA8u;
    goto atBF6B43;
}

// CA6AE0 Unwind_00ca6ae0
void enter_CA6AE0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0x923660u); return; }  // PendingEntityLock_BaseUnwind
}

// CA6AE8 EHHandler_00ca6ae8
void enter_CA6AE8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA6AE8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA6AE8:
    eax = 0xDD9CE4u;
    goto atBF6B43;
}

// CA6B73 EHHandler_00ca6b73
void enter_CA6B73(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA6B73;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA6B73:
    eax = 0xDD9DACu;
    goto atBF6B43;
}

// CA6D58 EH_PendingEntityList_GrowCount
void enter_CA6D58(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA6D58;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA6D58:
    eax = 0xDDA008u;
    goto atBF6B43;
}

// CA6DC8 EH_PendingEntity_Destroy
void enter_CA6DC8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA6DC8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA6DC8:
    eax = 0xDDA0E4u;
    goto atBF6B43;
}

// CA6DE8 EH_PendingEntity_Kill
void enter_CA6DE8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA6DE8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA6DE8:
    eax = 0xDDA110u;
    goto atBF6B43;
}

// CA6E60 EH_PendingEntity_Drain
void enter_CA6E60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA6E60;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA6E60:
    eax = 0xDDA204u;
    goto atBF6B43;
}

// CA6EF9 EH_MissionEntity_LuaSelfObject
void enter_CA6EF9(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA6EF9;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA6EF9:
    eax = 0xDDA2C4u;
    goto atBF6B43;
}

// CA70D0 EH_MissionEntity_OnKilledReleaseLuaSelf
void enter_CA70D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA70D0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA70D0:
    eax = 0xDDA4E4u;
    goto atBF6B43;
}

// CA71A0 EH_UnitClassLuaBinding
void enter_CA71A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCA71A0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCA71A0:
    eax = 0xDDA610u;
    goto atBF6B43;
}

// CB62BE EHHandler_00cb62be
void enter_CB62BE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB62BE;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB62BE:
    eax = 0xDEC478u;
    goto atBF6B43;
}

// CB63A0 EH_ShadowTargetSingleton_Construct
void enter_CB63A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB63A0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB63A0:
    eax = 0xDEC5C4u;
    goto atBF6B43;
}

// CB63C0 EH_ShadowTargetSingleton_Destroy
void enter_CB63C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB63C0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB63C0:
    eax = 0xDEC5F8u;
    goto atBF6B43;
}

// CB65A8 EH_ShadowDepthTarget_Construct
void enter_CB65A8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB65A8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB65A8:
    eax = 0xDEC82Cu;
    goto atBF6B43;
}

// CB65C8 EH_ShadowDepthTarget_Destroy
void enter_CB65C8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB65C8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB65C8:
    eax = 0xDEC858u;
    goto atBF6B43;
}

// CB66BB EHHandler_00cb66bb
void enter_CB66BB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB66BB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB66BB:
    eax = 0xDEC9A4u;
    goto atBF6B43;
}

// CB672B EHHandler_00cb672b
void enter_CB672B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB672B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB672B:
    eax = 0xDECA30u;
    goto atBF6B43;
}

// CB6798 EHHandler_00cb6798
void enter_CB6798(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6798;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6798:
    eax = 0xDECAB4u;
    goto atBF6B43;
}

// CB6833 EHHandler_00cb6833
void enter_CB6833(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6833;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6833:
    eax = 0xDECB7Cu;
    goto atBF6B43;
}

// CB6A09 EHHandler_00cb6a09
void enter_CB6A09(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6A09;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6A09:
    eax = 0xDECE58u;
    goto atBF6B43;
}

// CB6A66 EHHandler_00cb6a66
void enter_CB6A66(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6A66;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6A66:
    eax = 0xDECEC8u;
    goto atBF6B43;
}

// CB6AE1 EHHandler_00cb6ae1
void enter_CB6AE1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6AE1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6AE1:
    eax = 0xDECF50u;
    goto atBF6B43;
}

// CB6AF8 EHHandler_00cb6af8
void enter_CB6AF8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6AF8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6AF8:
    eax = 0xDECF7Cu;
    goto atBF6B43;
}

// CB6B18 EHHandler_00cb6b18
void enter_CB6B18(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6B18;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6B18:
    eax = 0xDECFA8u;
    goto atBF6B43;
}

// CB6DF0 BSP_GuiGroup_FactoryEHBoundary
void enter_CB6DF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB6DF0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB6DF0:
    eax = 0xDED36Cu;
    goto atBF6B43;
}

// CB7088 BSP_GuiCameraStore_CreateEHBoundary
void enter_CB7088(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB7088;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB7088:
    eax = 0xDED780u;
    goto atBF6B43;
}

// CB73F1 BSP_GuiWidget_CopyCtorEHBoundary
void enter_CB73F1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB73F1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB73F1:
    eax = 0xDEDC64u;
    goto atBF6B43;
}

// CB7421 BSP_GuiWidgetBase_ExceptionHandler
void enter_CB7421(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB7421;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB7421:
    eax = 0xDEDCA0u;
    goto atBF6B43;
}

// CB7571 EHHandler_GuiWidget_ReadProperties_00cb7571
void enter_CB7571(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB7571;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB7571:
    eax = 0xDEDDECu;
    goto atBF6B43;
}

// CB88E0 Unwind_00cb88e0
void enter_CB88E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ebp - 0x88);
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCB88ECu);  // _free
    ecx = word4;
    c.esp = entry + 4; return;
}

// CB88EE Unwind_00cb88ee
void enter_CB88EE(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x88);
    { leaveTo(c, entry, 0xB71350u); return; }  // CameraPool_ReturnStaticRawSlot
}

// CB88F9 Unwind_00cb88f9
void enter_CB88F9(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x8C);
    eax &= 1;
    if (eax == 0) goto atCB891A;
    memory<u32>(ebp - 0x8C) &= 0xFFFFFFFEu;
    ecx = ebp - 0x84;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCB891A:
    c.esp = entry + 4; return;
}

// CB891B Unwind_00cb891b
void enter_CB891B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x8C);
    eax &= 2;
    if (eax == 0) goto atCB8939;
    memory<u32>(ebp - 0x8C) &= 0xFFFFFFFDu;
    ecx = ebp - 0x6C;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCB8939:
    c.esp = entry + 4; return;
}

// CB8948 Unwind_00cb8948
void enter_CB8948(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x8C);
    eax &= 4;
    if (eax == 0) goto atCB8966;
    memory<u32>(ebp - 0x8C) &= 0xFFFFFFFBu;
    ecx = ebp - 0x74;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCB8966:
    c.esp = entry + 4; return;
}

// CB8983 Unwind_00cb8983
void enter_CB8983(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x84);
    { leaveTo(c, entry, 0xB7B610u); return; }  // DirectionalLightPool_ReturnStaticSlot
}

// CB898E Unwind_00cb898e
void enter_CB898E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x8C);
    eax &= 8;
    if (eax == 0) goto atCB89AC;
    memory<u32>(ebp - 0x8C) &= 0xFFFFFFF7u;
    ecx = ebp - 0x6C;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCB89AC:
    c.esp = entry + 4; return;
}

// CB89AD FUN_00cb89ad
void enter_CB89AD(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB89AD;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB89AD:
    eax = 0xDEF8D4u;
    goto atBF6B43;
}

// CB8A93 EHHandler_GuiPageConstruction_00cb8a93
void enter_CB8A93(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB8A93;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB8A93:
    eax = 0xDEFA98u;
    goto atBF6B43;
}

// CB8B0E BSP_GuiGroupPool_CtorEHBoundary
void enter_CB8B0E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCB8B0E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCB8B0E:
    eax = 0xDEFB70u;
    goto atBF6B43;
}

// CBAD6E BSP_NativeParticleModelPool_Construct_ExceptionHandler
void enter_CBAD6E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBAD6E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBAD6E:
    eax = 0xDF2BDCu;
    goto atBF6B43;
}

// CBAD96 BSP_NativeParticleModel_Destroy_FH3Dispatcher
void enter_CBAD96(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBAD96;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBAD96:
    eax = 0xDF2C10u;
    goto atBF6B43;
}

// CBAFD1 BSP_FH3_ParticleDefinitionFactory
void enter_CBAFD1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBAFD1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBAFD1:
    eax = 0xDF2E84u;
    goto atBF6B43;
}

// CBAFF3 BSP_FH3_ParticleDefinitionBaseDestruction
void enter_CBAFF3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBAFF3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBAFF3:
    eax = 0xDF2EB8u;
    goto atBF6B43;
}

// CBB013 BSP_FH3_ParticleDefinitionBaseConstruction
void enter_CBB013(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB013;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB013:
    eax = 0xDF2EECu;
    goto atBF6B43;
}

// CBB1BB BSP_NativeParticleModelBytes_Resize_FH3Dispatcher
void enter_CBB1BB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB1BB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB1BB:
    eax = 0xDF3158u;
    goto atBF6B43;
}

// CBB1DB BSP_NativeParticleModelRecords_Resize_FH3Dispatcher
void enter_CBB1DB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB1DB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB1DB:
    eax = 0xDF3184u;
    goto atBF6B43;
}

// CBB21B BSP_NativeParticleModelArrays_Destroy_FH3Dispatcher
void enter_CBB21B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB21B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB21B:
    eax = 0xDF31E4u;
    goto atBF6B43;
}

// CBB407 BSP_ParticleTypeDefinition_Create_Dispatcher_EH
void enter_CBB407(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB407;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB407:
    eax = 0xDF341Cu;
    goto atBF6B43;
}

// CBB4DB BSP_FH3_ParticleSmartAreaRecordAllocation
void enter_CBB4DB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB4DB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB4DB:
    eax = 0xDF3568u;
    goto atBF6B43;
}

// CBB5AB BSP_FH3_ParticleSphereRecordAllocation
void enter_CBB5AB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB5AB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB5AB:
    eax = 0xDF365Cu;
    goto atBF6B43;
}

// CBB67B BSP_FH3_ParticleConeRecordAllocation
void enter_CBB67B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB67B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB67B:
    eax = 0xDF3750u;
    goto atBF6B43;
}

// CBB7B6 BSP_NativeParticleEmitterBase_Destroy_FH3Dispatcher
void enter_CBB7B6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB7B6;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB7B6:
    eax = 0xDF38D8u;
    goto atBF6B43;
}

// CBB7C8 BSP_NativeParticleEmitterContainer_Destroy_FH3Dispatcher
void enter_CBB7C8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBB7C8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBB7C8:
    eax = 0xDF3904u;
    goto atBF6B43;
}

// CBBBC8 BSP_FH3_ParticleEmissionState
void enter_CBBBC8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBBBC8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBBBC8:
    eax = 0xDF3DF8u;
    goto atBF6B43;
}

// CBBBF0 EHHandler_00cbbbf0
void enter_CBBBF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBBBF0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBBBF0:
    eax = 0xDF3E2Cu;
    goto atBF6B43;
}

// CBBC10 EHHandler_00cbbc10
void enter_CBBC10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBBC10;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBBC10:
    eax = 0xDF3E60u;
    goto atBF6B43;
}

// CBBC8E EHHandler_00cbbc8e
void enter_CBBC8E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBBC8E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBBC8E:
    eax = 0xDF3F10u;
    goto atBF6B43;
}

// CBC390 Unwind_00cbc390
void enter_CBC390(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    { leaveTo(c, entry, 0xB0F0C0u); return; }  // RenderService_DestroyBase
}

// CBC398 Unwind_00cbc398
void enter_CBC398(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x684u;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
}

// CBC3A6 Unwind_00cbc3a6
void enter_CBC3A6(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x68Cu;
    { leaveTo(c, entry, 0xB14590u); return; }  // RendererRecordVector_DestroyStorageThunk
}

// CBC3B4 Unwind_00cbc3b4
void enter_CBC3B4(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x69Cu;
    { leaveTo(c, entry, 0x4324A0u); return; }  // NativeStringVector_DestroyStorage
}

// CBC3F3 BSP_EH_RenderResourcesConstruct_00cbc3f3
void enter_CBC3F3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC3F3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC3F3:
    eax = 0xDF45B4u;
    goto atBF6B43;
}

// CBC432 EHHandler_00cbc432
void enter_CBC432(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC432;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC432:
    eax = 0xDF4640u;
    goto atBF6B43;
}

// CBC570 Unwind_00cbc570
void enter_CBC570(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    goto atCBC570;
atA81880:
    { leaveTo(c, entry, 0xBD30F0u); return; }  // RefCounted_DestroyBase_00bd30f0
atCBC570:
    ecx = memory<u32>(ebp - 0x18);
    goto atA81880;
}

// CBC578 Unwind_00cbc578
void enter_CBC578(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x3Cu;
    { leaveTo(c, entry, 0xB18D50u); return; }  // MaterialEffect_DestroyElevenNameHeaders
}

// CBC583 Unwind_00cbc583
void enter_CBC583(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0xB8u;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
}

// CBC599 BSP_MaterialEffect_BaseConstructorHandler_00cbc599
void enter_CBC599(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC599;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC599:
    eax = 0xDF4828u;
    goto atBF6B43;
}

// CBC6E1 EHHandler_00cbc6e1
void enter_CBC6E1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC6E1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC6E1:
    eax = 0xDF49F4u;
    goto atBF6B43;
}

// CBC6F8 EHHandler_00cbc6f8
void enter_CBC6F8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC6F8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC6F8:
    eax = 0xDF4A20u;
    goto atBF6B43;
}

// CBC718 EHHandler_00cbc718
void enter_CBC718(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC718;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC718:
    eax = 0xDF4A4Cu;
    goto atBF6B43;
}

// CBC798 EHHandler_00cbc798
void enter_CBC798(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC798;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC798:
    eax = 0xDF4B04u;
    goto atBF6B43;
}

// CBC808 EH_BSP_WorldParameterTable_SetRecord
void enter_CBC808(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBC808;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBC808:
    eax = 0xDF4BA8u;
    goto atBF6B43;
}

// CBCC0E EHHandler_00cbcc0e
void enter_CBCC0E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBCC0E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBCC0E:
    eax = 0xDF50E4u;
    goto atBF6B43;
}

// CBCCB8 EHHandler_00cbccb8
void enter_CBCCB8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBCCB8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBCCB8:
    eax = 0xDF51E0u;
    goto atBF6B43;
}

// CBCEF0 Unwind_00cbcef0
void enter_CBCEF0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x30);
    { leaveTo(c, entry, 0xB3DCC0u); return; }  // D3D9SurfacePool_ReturnCanonicalSlot
}

// CBD168 EHHandler_00cbd168
void enter_CBD168(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD168;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD168:
    eax = 0xDF5874u;
    goto atBF6B43;
}

// CBD230 Unwind_00cbd230
void enter_CBD230(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xB49960u); return; }  // LogicalVertexPool_ReturnSlotUnwind
}

// CBD238 EHHandler_00cbd238
void enter_CBD238(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD238;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD238:
    eax = 0xDF59C8u;
    goto atBF6B43;
}

// CBD2FB EHHandler_00cbd2fb
void enter_CBD2FB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD2FB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD2FB:
    eax = 0xDF5AD0u;
    goto atBF6B43;
}

// CBD348 EHHandler_00cbd348
void enter_CBD348(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD348;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD348:
    eax = 0xDF5B28u;
    goto atBF6B43;
}

// CBD3C0 Unwind_00cbd3c0
void enter_CBD3C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp - 0x1C;
    { leaveTo(c, entry, 0xB21110u); return; }  // Renderer_DestroyOptionalGuard
}

// CBD3C8 Unwind_00cbd3c8
void enter_CBD3C8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp + 0x10);
    { leaveTo(c, entry, 0xB3DCC0u); return; }  // D3D9SurfacePool_ReturnCanonicalSlot
}

// CBD3D0 BSP_EH_RenderTargetFactory_00cbd3d0
void enter_CBD3D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD3D0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD3D0:
    eax = 0xDF5BF8u;
    goto atBF6B43;
}

// CBD3E8 Unwind_00cbd3e8
void enter_CBD3E8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp + 0x18);
    { leaveTo(c, entry, 0xB3DCC0u); return; }  // D3D9SurfacePool_ReturnCanonicalSlot
}

// CBD3F0 BSP_EH_DepthSurfaceFactory_00cbd3f0
void enter_CBD3F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD3F0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD3F0:
    eax = 0xDF5C2Cu;
    goto atBF6B43;
}

// CBD408 EHHandler_00cbd408
void enter_CBD408(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD408;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD408:
    eax = 0xDF5C58u;
    goto atBF6B43;
}

// CBD436 EHHandler_00cbd436
void enter_CBD436(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD436;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD436:
    eax = 0xDF5C8Cu;
    goto atBF6B43;
}

// CBD458 BSP_Renderer_DrawDebugLineRecords_EHHandler
void enter_CBD458(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD458;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD458:
    eax = 0xDF5CC8u;
    goto atBF6B43;
}

// CBD78B BSP_MaterialEffect_RegistryLoadHandler_00cbd78b
void enter_CBD78B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBD78B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBD78B:
    eax = 0xDF5FA0u;
    goto atBF6B43;
}

// CBECC8 EHHandler_00cbecc8
void enter_CBECC8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBECC8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBECC8:
    eax = 0xDF74A0u;
    goto atBF6B43;
}

// CBED14 EHHandler_00cbed14
void enter_CBED14(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBED14;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBED14:
    eax = 0xDF74C4u;
    goto atBF6B43;
}

// CBEDB3 EHHandler_00cbedb3
void enter_CBEDB3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBEDB3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBEDB3:
    eax = 0xDF75D0u;
    goto atBF6B43;
}

// CBEF88 EHHandler_TextureReload_00cbef88
void enter_CBEF88(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBEF88;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBEF88:
    eax = 0xDF7868u;
    goto atBF6B43;
}

// CBF018 BSP_InstanceGenerator_BindingDestructorHandler_00cbf018
void enter_CBF018(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBF018;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBF018:
    eax = 0xDF7928u;
    goto atBF6B43;
}

// CBF428 Unwind_00cbf428
void enter_CBF428(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    { leaveTo(c, entry, 0xB55BE0u); return; }  // DestroyNativeInstanceGenerator_00b55be0
}

// CBF430 BSP_InstanceGenerator_GenericConstructorHandler_00cbf430
void enter_CBF430(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBF430;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBF430:
    eax = 0xDF7DB8u;
    goto atBF6B43;
}

// CBF450 BSP_InstanceGenerator_BuildingConstructorHandler_00cbf450
void enter_CBF450(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBF450;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBF450:
    eax = 0xDF7DF4u;
    goto atBF6B43;
}

// CBF476 BSP_InstanceGenerator_AttachHandler_00cbf476
void enter_CBF476(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBF476;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBF476:
    eax = 0xDF7E28u;
    goto atBF6B43;
}

// CBFAB0 Unwind_00cbfab0
void enter_CBFAB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x20);
    { leaveTo(c, entry, 0xBD30F0u); return; }  // RefCounted_DestroyBase_00bd30f0
}

// CBFAB8 EHHandler_00cbfab8
void enter_CBFAB8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFAB8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFAB8:
    eax = 0xDF862Cu;
    goto atBF6B43;
}

// CBFAF8 EHHandler_00cbfaf8
void enter_CBFAF8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFAF8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFAF8:
    eax = 0xDF8684u;
    goto atBF6B43;
}

// CBFB18 EHHandler_00cbfb18
void enter_CBFB18(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFB18;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFB18:
    eax = 0xDF86B0u;
    goto atBF6B43;
}

// CBFB4B Unwind_00cbfb4b
void enter_CBFB4B(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x34);
    { leaveTo(c, entry, 0xB72F70u); return; }  // MeshObjectPool_ReturnStaticSlot
}

// CBFB53 Unwind_00cbfb53
void enter_CBFB53(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp + 8);
    { leaveTo(c, entry, 0xB748C0u); return; }  // NativeModelPool_ReturnCanonicalSlot
}

// CBFB5B Unwind_00cbfb5b
void enter_CBFB5B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x38);
    eax &= 1;
    if (eax == 0) goto atCBFB73;
    memory<u32>(ebp - 0x38) &= 0xFFFFFFFEu;
    ecx = ebp - 0x24;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCBFB73:
    c.esp = entry + 4; return;
}

// CBFB74 Unwind_00cbfb74
void enter_CBFB74(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp + 8);
    { leaveTo(c, entry, 0xB71350u); return; }  // CameraPool_ReturnStaticRawSlot
}

// CBFB7C Unwind_00cbfb7c
void enter_CBFB7C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x38);
    eax &= 2;
    if (eax == 0) goto atCBFB94;
    memory<u32>(ebp - 0x38) &= 0xFFFFFFFDu;
    ecx = ebp - 0x1C;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCBFB94:
    c.esp = entry + 4; return;
}

// CBFBAB EHHandler_00cbfbab
void enter_CBFBAB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFBAB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFBAB:
    eax = 0xDF86D4u;
    goto atBF6B43;
}

// CBFC3B EHHandler_00cbfc3b
void enter_CBFC3B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFC3B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFC3B:
    eax = 0xDF8758u;
    goto atBF6B43;
}

// CBFC50 Unwind_00cbfc50
void enter_CBFC50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xB0F5E0u); return; }  // RenderEffectBase_Destroy_D5E140
}

// CBFC58 Unwind_00cbfc58
void enter_CBFC58(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x254u;
    { leaveTo(c, entry, 0xB4F0A0u); return; }  // DistortionRecords_Destroy8
}

// CBFC66 EHHandler_00cbfc66
void enter_CBFC66(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFC66;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFC66:
    eax = 0xDF87ECu;
    goto atBF6B43;
}

// CBFF6A EHHandler_00cbff6a
void enter_CBFF6A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFF6A;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFF6A:
    eax = 0xDF8A94u;
    goto atBF6B43;
}

// CBFFDA EHHandler_00cbffda
void enter_CBFFDA(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCBFFDA;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCBFFDA:
    eax = 0xDF8AE0u;
    goto atBF6B43;
}

// CC0014 EHHandler_00cc0014
void enter_CC0014(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC0014;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC0014:
    eax = 0xDF8B64u;
    goto atBF6B43;
}

// CC0330 Unwind_00cc0330
void enter_CC0330(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x24);
    { leaveTo(c, entry, 0xBD30F0u); return; }  // RefCounted_DestroyBase_00bd30f0
}

// CC0338 Unwind_00cc0338
void enter_CC0338(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x24);
    ecx += 8;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
}

// CC0343 BSP_InstanceGenerator_BaseConstructorHandler_00cc0343
void enter_CC0343(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC0343;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC0343:
    eax = 0xDF8E84u;
    goto atBF6B43;
}

// CC0363 BSP_InstanceGenerator_BaseDestructorHandler_00cc0363
void enter_CC0363(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC0363;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC0363:
    eax = 0xDF8EB8u;
    goto atBF6B43;
}

// CC19CE BSP_NativeNodePool_Construct_ExceptionHandler
void enter_CC19CE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC19CE;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC19CE:
    eax = 0xDFA8C4u;
    goto atBF6B43;
}

// CC19F3 Unwind_00cc19f3
void enter_CC19F3(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x164u;
    { leaveTo(c, entry, 0xB6F3E0u); return; }  // NodePointLightArray_Destroy
}

// CC1A01 FH3_Handler_BSP_Node_Destroy
void enter_CC1A01(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1A01;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1A01:
    eax = 0xDFA900u;
    goto atBF6B43;
}

// CC1A31 BSP_Node_Construct_ExceptionHandler
void enter_CC1A31(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1A31;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1A31:
    eax = 0xDFA93Cu;
    goto atBF6B43;
}

// CC1AD0 Unwind_00cc1ad0
void enter_CC1AD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x28);
    { leaveTo(c, entry, 0xB6F440u); return; }  // Node_Destroy
}

// CC1AE3 Unwind_00cc1ae3
void enter_CC1AE3(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x28);
    ecx += 0x438u;
    { leaveTo(c, entry, 0x605FD0u); return; }  // RefCounted_ClearOwnerPointer
}

// CC1AF1 EHHandler_00cc1af1
void enter_CC1AF1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1AF1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1AF1:
    eax = 0xDFAA38u;
    goto atBF6B43;
}

// CC1B28 Unwind_00cc1b28
void enter_CC1B28(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x438u;
    { leaveTo(c, entry, 0x605FD0u); return; }  // RefCounted_ClearOwnerPointer
}

// CC1B36 FH3_Handler_BSP_Camera_Destroy
void enter_CC1B36(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1B36;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1B36:
    eax = 0xDFAAA0u;
    goto atBF6B43;
}

// CC1B53 FH3_Handler_BSP_NativeScene_Destruct
void enter_CC1B53(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1B53;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1B53:
    eax = 0xDFAAD4u;
    goto atBF6B43;
}

// CC1B73 EHHandler_00cc1b73
void enter_CC1B73(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1B73;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1B73:
    eax = 0xDFAB08u;
    goto atBF6B43;
}

// CC1CCE EHHandler_00cc1cce
void enter_CC1CCE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1CCE;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1CCE:
    eax = 0xDFACECu;
    goto atBF6B43;
}

// CC1EB8 BSP_AmbientLight_DestroyEHBoundary
void enter_CC1EB8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1EB8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1EB8:
    eax = 0xDFAF90u;
    goto atBF6B43;
}

// CC1ED8 Unwind_00cc1ed8
void enter_CC1ED8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x178u;
    { leaveTo(c, entry, 0xB7C1C0u); return; }  // LightSceneArray_Destroy
}

// CC1EE6 FH3_Handler_BSP_Light_Destroy
void enter_CC1EE6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1EE6;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1EE6:
    eax = 0xDFAFC4u;
    goto atBF6B43;
}

// CC1EF0 Unwind_00cc1ef0
void enter_CC1EF0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xB7C5B0u); return; }  // Light_Destroy
}

// CC1EF8 Unwind_00cc1ef8
void enter_CC1EF8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x1E0u;
    { leaveTo(c, entry, 0x5A1610u); return; }  // PointerArray_DestroyStorage
}

// CC1F06 FH3_Handler_BSP_PointLight_Destroy
void enter_CC1F06(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1F06;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1F06:
    eax = 0xDFAFF8u;
    goto atBF6B43;
}

// CC1F18 BSP_GroupParamsParser_SingletonEH_00cc1f18
void enter_CC1F18(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1F18;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1F18:
    eax = 0xDFB024u;
    goto atBF6B43;
}

// CC1F38 BSP_MeshParser_SingletonEH_00cc1f38
void enter_CC1F38(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1F38;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1F38:
    eax = 0xDFB050u;
    goto atBF6B43;
}

// CC1F58 BSP_SkinedMeshParser_SingletonEH_00cc1f58
void enter_CC1F58(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1F58;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1F58:
    eax = 0xDFB07Cu;
    goto atBF6B43;
}

// CC1F78 BSP_MatrixIndexedMeshParser_SingletonEH_00cc1f78
void enter_CC1F78(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1F78;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1F78:
    eax = 0xDFB0A8u;
    goto atBF6B43;
}

// CC1F98 BSP_CameraParser_SingletonEH_00cc1f98
void enter_CC1F98(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1F98;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1F98:
    eax = 0xDFB0D4u;
    goto atBF6B43;
}

// CC1FB8 BSP_SkinedMeshAnimationParser_SingletonEH_00cc1fb8
void enter_CC1FB8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1FB8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1FB8:
    eax = 0xDFB100u;
    goto atBF6B43;
}

// CC1FE3 BSP_ResourceDispatch_CompilerExceptionHandler
void enter_CC1FE3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC1FE3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC1FE3:
    eax = 0xDFB134u;
    goto atBF6B43;
}

// CC2000 EH_handler_00cc2000
void enter_CC2000(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2000;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2000:
    eax = 0xDFB168u;
    goto atBF6B43;
}

// CC2018 EH_handler_00cc2018
void enter_CC2018(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2018;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2018:
    eax = 0xDFB194u;
    goto atBF6B43;
}

// CC2051 EH_handler_00cc2051
void enter_CC2051(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2051;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2051:
    eax = 0xDFB1C8u;
    goto atBF6B43;
}

// CC2081 EH_handler_00cc2081
void enter_CC2081(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2081;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2081:
    eax = 0xDFB1FCu;
    goto atBF6B43;
}

// CC2098 EH_handler_00cc2098
void enter_CC2098(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2098;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2098:
    eax = 0xDFB228u;
    goto atBF6B43;
}

// CC20C1 EH_handler_00cc20c1
void enter_CC20C1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC20C1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC20C1:
    eax = 0xDFB288u;
    goto atBF6B43;
}

// CC20E1 EH_handler_00cc20e1
void enter_CC20E1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC20E1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC20E1:
    eax = 0xDFB2E8u;
    goto atBF6B43;
}

// CC20F8 BSP_ResourceParserErase_EH_00cc20f8
void enter_CC20F8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC20F8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC20F8:
    eax = 0xDFB314u;
    goto atBF6B43;
}

// CC2118 EH_handler_00cc2118
void enter_CC2118(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2118;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2118:
    eax = 0xDFB340u;
    goto atBF6B43;
}

// CC2138 EH_handler_00cc2138
void enter_CC2138(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2138;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2138:
    eax = 0xDFB36Cu;
    goto atBF6B43;
}

// CC2158 EH_handler_00cc2158
void enter_CC2158(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2158;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2158:
    eax = 0xDFB398u;
    goto atBF6B43;
}

// CC2183 Unwind_00cc2183
void enter_CC2183(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = ebp - 0xA4;
    { leaveTo(c, entry, 0xBE9ED0u); return; }  // StructuredNodeHandle_Release
}

// CC21A4 EH_handler_00cc21a4
void enter_CC21A4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC21A4;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC21A4:
    eax = 0xDFB3BCu;
    goto atBF6B43;
}

// CC21C0 EH_handler_00cc21c0
void enter_CC21C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC21C0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC21C0:
    eax = 0xDFB418u;
    goto atBF6B43;
}

// CC2200 Unwind_00cc2200
void enter_CC2200(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    { leaveTo(c, entry, 0xB7D2C0u); return; }  // ResourceManager_BaseDestroy_00b7d2c0
}

// CC2208 Unwind_00cc2208
void enter_CC2208(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 8;
    { leaveTo(c, entry, 0xB80E90u); return; }  // ResourceParserTree_Destroy_00b80e90
}

// CC2213 Unwind_00cc2213
void enter_CC2213(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x14u;
    { leaveTo(c, entry, 0xB80ED0u); return; }  // ResourceCacheTree_Destroy_00b80ed0
}

// CC221E BSP_ResourceManagerDestroy_EH_00cc221e
void enter_CC221E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC221E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC221E:
    eax = 0xDFB480u;
    goto atBF6B43;
}

// CC2230 Unwind_00cc2230
void enter_CC2230(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xB7D2C0u); return; }  // ResourceManager_BaseDestroy_00b7d2c0
}

// CC2238 Unwind_00cc2238
void enter_CC2238(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 8;
    { leaveTo(c, entry, 0xB80E90u); return; }  // ResourceParserTree_Destroy_00b80e90
}

// CC2243 Unwind_00cc2243
void enter_CC2243(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x14u;
    { leaveTo(c, entry, 0xB80ED0u); return; }  // ResourceCacheTree_Destroy_00b80ed0
}

// CC224E BSP_ResourceManagerConstruct_EH_00cc224e
void enter_CC224E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC224E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC224E:
    eax = 0xDFB4BCu;
    goto atBF6B43;
}

// CC22D8 BSP_SceneRegistry_GrowListSizeFH3Handler
void enter_CC22D8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC22D8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC22D8:
    eax = 0xDFB554u;
    goto atBF6B43;
}

// CC232E BSP_SceneResource_DestroyEHBoundary
void enter_CC232E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC232E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC232E:
    eax = 0xDFB5BCu;
    goto atBF6B43;
}

// CC2340 BSP_SceneRegistryVector_InsertFH3Handler
void enter_CC2340(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2340;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2340:
    eax = 0xDFB620u;
    goto atBF6B43;
}

// CC2350 BSP_SceneRegistry_VectorCtorEHBoundary
void enter_CC2350(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2350;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2350:
    eax = 0xDFB6A0u;
    goto atBF6B43;
}

// CC237B BSP_SceneRegistry_CtorEHBoundary
void enter_CC237B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC237B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC237B:
    eax = 0xDFB724u;
    goto atBF6B43;
}

// CC23B9 BSP_SceneResource_CtorEHBoundary
void enter_CC23B9(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC23B9;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC23B9:
    eax = 0xDFB768u;
    goto atBF6B43;
}

// CC2538 EHHandler_00cc2538
void enter_CC2538(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2538;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2538:
    eax = 0xDFB970u;
    goto atBF6B43;
}

// CC25E3 BSP_ResourceContainerDestroy_UnwindPrimaryArray_00cc25e3
void enter_CC25E3(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x10u;
    { leaveTo(c, entry, 0xB87B20u); return; }  // ResourceItemArray_DestroyRawPointers
}

// CC25EE BSP_ResourceContainerDestroy_UnwindHierarchyArray_00cc25ee
void enter_CC25EE(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x1Cu;
    { leaveTo(c, entry, 0xB87B40u); return; }  // HierarchyItemArray_DestroyRawPointers
}

// CC25F9 BSP_ResourceContainerDestroy_CompilerExceptionHandler_00cc25f9
void enter_CC25F9(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC25F9;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC25F9:
    eax = 0xDFBA64u;
    goto atBF6B43;
}

// CC2863 EHHandler_00cc2863
void enter_CC2863(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2863;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2863:
    eax = 0xDFBE34u;
    goto atBF6B43;
}

// CC28D8 BSP_CameraItemDestroy_EH_00cc28d8
void enter_CC28D8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC28D8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC28D8:
    eax = 0xDFBEE4u;
    goto atBF6B43;
}

// CC2900 EHHandler_00cc2900
void enter_CC2900(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2900;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2900:
    eax = 0xDFBF18u;
    goto atBF6B43;
}

// CC2970 BSP_CameraItemRead_EH_00cc2970
void enter_CC2970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2970;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2970:
    eax = 0xDFBFB4u;
    goto atBF6B43;
}

// CC298B BSP_CameraItemParse_EH_00cc298b
void enter_CC298B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC298B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC298B:
    eax = 0xDFBFE0u;
    goto atBF6B43;
}

// CC2AAB BSP_GroupParamsItemParse_EH_00cc2aab
void enter_CC2AAB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2AAB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2AAB:
    eax = 0xDFC158u;
    goto atBF6B43;
}

// CC2AF8 FH3_Handler_BSP_Group_Destroy
void enter_CC2AF8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2AF8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2AF8:
    eax = 0xDFC1C0u;
    goto atBF6B43;
}

// CC2DF8 BSP_MeshResource_Support_00cc2df8
void enter_CC2DF8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2DF8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2DF8:
    eax = 0xDFC59Cu;
    goto atBF6B43;
}

// CC2E20 BSP_MeshTextureFieldRead_CompilerExceptionHandler_00cc2e20
void enter_CC2E20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2E20;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2E20:
    eax = 0xDFC5D0u;
    goto atBF6B43;
}

// CC2E38 BSP_MeshVertexStreamRead_CompilerExceptionHandler_00cc2e38
void enter_CC2E38(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2E38;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2E38:
    eax = 0xDFC5FCu;
    goto atBF6B43;
}

// CC2E58 BSP_MeshWeightNamesRead_CompilerExceptionHandler_00cc2e58
void enter_CC2E58(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2E58;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2E58:
    eax = 0xDFC628u;
    goto atBF6B43;
}

// CC2EA0 BSP_Mesh_SubsetFieldHandler_00cc2ea0
void enter_CC2EA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2EA0;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2EA0:
    eax = 0xDFC688u;
    goto atBF6B43;
}

// CC2EB8 BSP_Mesh_FieldsHandler_00cc2eb8
void enter_CC2EB8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2EB8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2EB8:
    eax = 0xDFC6B4u;
    goto atBF6B43;
}

// CC2ED8 BSP_Mesh_NodeConstructorHandler_00cc2ed8
void enter_CC2ED8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2ED8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2ED8:
    eax = 0xDFC6E0u;
    goto atBF6B43;
}

// CC2F03 BSP_MeshResource_Support_00cc2f03
void enter_CC2F03(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2F03;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2F03:
    eax = 0xDFC714u;
    goto atBF6B43;
}

// CC2F23 BSP_MeshResource_Support_00cc2f23
void enter_CC2F23(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2F23;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2F23:
    eax = 0xDFC748u;
    goto atBF6B43;
}

// CC2F43 BSP_MeshResource_Support_00cc2f43
void enter_CC2F43(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC2F43;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC2F43:
    eax = 0xDFC77Cu;
    goto atBF6B43;
}

// CC3D3E BSP_NativeTracerPool_Construct_ExceptionHandler
void enter_CC3D3E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC3D3E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC3D3E:
    eax = 0xDFD530u;
    goto atBF6B43;
}

// CC3E94 BSP_NativeTracer_Construct_FH3Dispatcher
void enter_CC3E94(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC3E94;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC3E94:
    eax = 0xDFD694u;
    goto atBF6B43;
}

// CC43C8 EH_handler_00cc43c8
void enter_CC43C8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC43C8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC43C8:
    eax = 0xDFDCBCu;
    goto atBF6B43;
}

// CC43F8 EH_handler_00cc43f8
void enter_CC43F8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC43F8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC43F8:
    eax = 0xDFDCF8u;
    goto atBF6B43;
}

// CC4420 EH_handler_00cc4420
void enter_CC4420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC4420;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC4420:
    eax = 0xDFDD2Cu;
    goto atBF6B43;
}

// CC47C0 Unwind_00cc47c0
void enter_CC47C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(ebp - 0x18);
    eax = eax * 0x24u;
    eax += memory<u32>(ebp - 0x14);
    word4 = eax;
    ecx = memory<u32>(ebp - 0x10);
    word8 = ecx;
    enter(c, entry - 8, 0x401130u, 0xCC47D3u);
    c.esp = entry + 4; return;
}

// CC47F0 Unwind_00cc47f0
void enter_CC47F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(ebp - 0x14);
    ecx = memory<u32>(eax + 4);
    ecx = ecx * 0x24u;
    edx = memory<u32>(ebp - 0x14);
    ecx += memory<u32>(edx);
    word4 = ecx;
    eax = memory<u32>(ebp - 0x10);
    word8 = eax;
    enter(c, entry - 8, 0x401130u, 0xCC4808u);
    c.esp = entry + 4; return;
}

// CC4B20 Unwind_00cc4b20
void enter_CC4B20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xBBC4E0u); return; }  // ProceduralFactorySlot_DestroyAndClear
}

// CC4B28 Unwind_00cc4b28
void enter_CC4B28(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 4;
    { leaveTo(c, entry, 0xBBC500u); return; }  // ProceduralFactorySlot_DestroyAndClear_00bbc500
}

// CC4B33 Unwind_00cc4b33
void enter_CC4B33(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 8;
    { leaveTo(c, entry, 0xBBC500u); return; }  // ProceduralFactorySlot_DestroyAndClear_00bbc500
}

// CC4B3E EHHandler_00cc4b3e
void enter_CC4B3E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC4B3E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC4B3E:
    eax = 0xDFE96Cu;
    goto atBF6B43;
}

// CC4B50 Unwind_00cc4b50
void enter_CC4B50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xBBC440u); return; }  // ProceduralFactory_StampBaseProfile
}

// CC4B58 EHHandler_00cc4b58
void enter_CC4B58(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC4B58;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC4B58:
    eax = 0xDFE998u;
    goto atBF6B43;
}

// CC4B98 EHHandler_00cc4b98
void enter_CC4B98(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC4B98;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC4B98:
    eax = 0xDFE9F0u;
    goto atBF6B43;
}

// CC4BD0 Unwind_00cc4bd0
void enter_CC4BD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x1C);
    { leaveTo(c, entry, 0xBBC4E0u); return; }  // ProceduralFactorySlot_DestroyAndClear
}

// CC4BD8 Unwind_00cc4bd8
void enter_CC4BD8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x1C);
    ecx += 4;
    { leaveTo(c, entry, 0xBBC500u); return; }  // ProceduralFactorySlot_DestroyAndClear_00bbc500
}

// CC4BE3 Unwind_00cc4be3
void enter_CC4BE3(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x1C);
    ecx += 8;
    { leaveTo(c, entry, 0xBBC500u); return; }  // ProceduralFactorySlot_DestroyAndClear_00bbc500
}

// CC4BEE Unwind_00cc4bee
void enter_CC4BEE(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x1C);
    ecx += 0xCu;
    { leaveTo(c, entry, 0xBBC500u); return; }  // ProceduralFactorySlot_DestroyAndClear_00bbc500
}

// CC4C4C Unwind_00cc4c4c
void enter_CC4C4C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x20);
    eax &= 4;
    if (eax == 0) goto atCC4C64;
    memory<u32>(ebp - 0x20) &= 0xFFFFFFFBu;
    ecx = ebp - 0x14;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCC4C64:
    c.esp = entry + 4; return;
}

// CC4C70 Unwind_00cc4c70
void enter_CC4C70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    eax = memory<u32>(ebp - 0x20);
    eax &= 8;
    if (eax == 0) goto atCC4C88;
    memory<u32>(ebp - 0x20) &= 0xFFFFFFF7u;
    ecx = ebp - 0x14;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
atCC4C88:
    c.esp = entry + 4; return;
}

// CC4C89 EHHandler_00cc4c89
void enter_CC4C89(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC4C89;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC4C89:
    eax = 0xDFEA40u;
    goto atBF6B43;
}

// CC4CAB EHHandler_00cc4cab
void enter_CC4CAB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC4CAB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC4CAB:
    eax = 0xDFEAECu;
    goto atBF6B43;
}

// CC55B8 EH_handler_00cc55b8
void enter_CC55B8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC55B8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC55B8:
    eax = 0xDFF674u;
    goto atBF6B43;
}

// CC59A1 EHHandler_LuaReaderLookupChild_00cc59a1
void enter_CC59A1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC59A1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC59A1:
    eax = 0xDFFBDCu;
    goto atBF6B43;
}

// CC5AF8 EHHandler_LuaReader_StoreValue_00cc5af8
void enter_CC5AF8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC5AF8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC5AF8:
    eax = 0xDFFD2Cu;
    goto atBF6B43;
}

// CC5B18 EHHandler_LuaReader_ReadField_00cc5b18
void enter_CC5B18(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC5B18;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC5B18:
    eax = 0xDFFDB0u;
    goto atBF6B43;
}

// CC5B38 EHHandler_LuaReader_ReadFieldOrDefault_00cc5b38
void enter_CC5B38(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC5B38;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC5B38:
    eax = 0xDFFDDCu;
    goto atBF6B43;
}

// CC6083 EH_handler_00cc6083
void enter_CC6083(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6083;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6083:
    eax = 0xE003E8u;
    goto atBF6B43;
}

// CC6173 EH_handler_00cc6173
void enter_CC6173(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6173;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6173:
    eax = 0xE0054Cu;
    goto atBF6B43;
}

// CC6223 EH_handler_00cc6223
void enter_CC6223(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6223;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6223:
    eax = 0xE00650u;
    goto atBF6B43;
}

// CC63E8 EH_handler_00cc63e8
void enter_CC63E8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC63E8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC63E8:
    eax = 0xE008CCu;
    goto atBF6B43;
}

// CC6690 EH_handler_00cc6690
void enter_CC6690(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6690;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6690:
    eax = 0xE00C1Cu;
    goto atBF6B43;
}

// CC6728 EH_handler_00cc6728
void enter_CC6728(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6728;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6728:
    eax = 0xE00D7Cu;
    goto atBF6B43;
}

// CC6753 EH_handler_00cc6753
void enter_CC6753(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6753;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6753:
    eax = 0xE00DB0u;
    goto atBF6B43;
}

// CC6B28 EH_FrameJobPool_WorkerMain
void enter_CC6B28(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6B28;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6B28:
    eax = 0xE012FCu;
    goto atBF6B43;
}

// CC6B48 EH_FrameJobPool_Construct
void enter_CC6B48(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6B48;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6B48:
    eax = 0xE01328u;
    goto atBF6B43;
}

// CC6B68 EH_FrameJobPool_Destroy
void enter_CC6B68(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6B68;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6B68:
    eax = 0xE01354u;
    goto atBF6B43;
}

// CC6B88 EH_FrameJobPool_ScalarDelete
void enter_CC6B88(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6B88;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6B88:
    eax = 0xE01380u;
    goto atBF6B43;
}

// CC6BE1 EH_handler_00cc6be1
void enter_CC6BE1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6BE1;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6BE1:
    eax = 0xE013E8u;
    goto atBF6B43;
}

// CC6D88 EH_handler_00cc6d88
void enter_CC6D88(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6D88;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6D88:
    eax = 0xE0168Cu;
    goto atBF6B43;
}

// CC6E0E EHHandler_00cc6e0e
void enter_CC6E0E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6E0E;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6E0E:
    eax = 0xE01738u;
    goto atBF6B43;
}

// CC6E6B EHHandler_00cc6e6b
void enter_CC6E6B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6E6B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6E6B:
    eax = 0xE017B8u;
    goto atBF6B43;
}

// CC6E8B EHHandler_00cc6e8b
void enter_CC6E8B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC6E8B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC6E8B:
    eax = 0xE017E4u;
    goto atBF6B43;
}

// CC70A8 EH_handler_00cc70a8
void enter_CC70A8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC70A8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC70A8:
    eax = 0xE01A90u;
    goto atBF6B43;
}

// CC70C0 Unwind_00cc70c0
void enter_CC70C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    { leaveTo(c, entry, 0xBF09B0u); return; }  // StreamReader_Destroy
}

// CC70C8 Unwind_00cc70c8
void enter_CC70C8(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 0x10u;
    { leaveTo(c, entry, 0xBE9F00u); return; }  // StructuredReader_DestroyNameStack
}

// CC70D3 EH_handler_00cc70d3
void enter_CC70D3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC70D3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC70D3:
    eax = 0xE01AC4u;
    goto atBF6B43;
}

// CC7138 EH_handler_00cc7138
void enter_CC7138(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC7138;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC7138:
    eax = 0xE01B58u;
    goto atBF6B43;
}

// CC7158 Unwind_00cc7158
void enter_CC7158(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x18);
    ecx += 0x10u;
    { leaveTo(c, entry, 0x41DD20u); return; }  // NativeString_DestroyStorage
}

// CC716B EH_handler_00cc716b
void enter_CC716B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC716B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC716B:
    eax = 0xE01B94u;
    goto atBF6B43;
}

// CC719B EH_handler_00cc719b
void enter_CC719B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC719B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC719B:
    eax = 0xE01BD0u;
    goto atBF6B43;
}

// CC71FB EH_handler_00cc71fb
void enter_CC71FB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC71FB;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC71FB:
    eax = 0xE01C64u;
    goto atBF6B43;
}

// CC721B EH_handler_00cc721b
void enter_CC721B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC721B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC721B:
    eax = 0xE01C90u;
    goto atBF6B43;
}

// CC77A7 EH_handler_00cc77a7
void enter_CC77A7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC77A7;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC77A7:
    eax = 0xE023E0u;
    goto atBF6B43;
}

// CC7810 Unwind_00cc7810
void enter_CC7810(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x10);
    ecx += 4;
    { leaveTo(c, entry, 0xBF0980u); return; }  // ResourceReaderBuffer_Destroy
}

// CC781B EH_handler_00cc781b
void enter_CC781B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC781B;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC781B:
    eax = 0xE02464u;
    goto atBF6B43;
}

// CC7B9C EH_handler_00cc7b9c
void enter_CC7B9C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC7B9C;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC7B9C:
    eax = 0xE0290Cu;
    goto atBF6B43;
}

// CC7BD8 EH_handler_00cc7bd8
void enter_CC7BD8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC7BD8;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC7BD8:
    eax = 0xE02964u;
    goto atBF6B43;
}

// CC7EC3 EHHandler_00cc7ec3
void enter_CC7EC3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    goto atCC7EC3;
atBF6B43:
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    word14 = esi;
    word18 = edi;
    word8 = eax;
    eax = 0;
    word1C = eax;
    word20 = eax;
    word24 = eax;
    word28 = word8;
    word2C = arg4;
    word30 = arg3;
    word34 = arg2;
    word38 = arg1;
    enter(c, entry - 0x38, 0xC07991u, 0xBF6B69u);  // ___InternalCxxFrameHandler
    wordC = eax;
    edi = word18;
    esi = word14;
    ebx = word10;
    eax = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atCC7EC3:
    eax = 0xE03BDCu;
    goto atBF6B43;
}

x32::Rep rows[] = {
    {0x00408A50, "lanef_plain", "Catch_All_00408a50", enter_408A50},
    {0x00408AE0, "lanef_plain", "Catch_All_00408ae0", enter_408AE0},
    {0x00444252, "lanef_plain", "StringFloatNode_AllocationCatch_00444252", enter_444252},
    {0x0044CE6D, "lanef_plain", "Catch_All_0044ce6d", enter_44CE6D},
    {0x0044D10A, "lanef_plain", "Catch_All_0044d10a", enter_44D10A},
    {0x0044F5C8, "lanef_plain", "Catch_All_0044f5c8", enter_44F5C8},
    {0x0044F653, "lanef_plain", "Catch_All_0044f653", enter_44F653},
    {0x004D2746, "lanef_plain", "Catch_All_004d2746", enter_4D2746},
    {0x004D490C, "lanef_plain", "Catch_All_004d490c", enter_4D490C},
    {0x00557654, "lanef_plain", "Catch_All_00557654", enter_557654},
    {0x00557C84, "lanef_plain", "Catch_All_00557c84", enter_557C84},
    {0x00559E5A, "lanef_plain", "Catch_All_00559e5a", enter_559E5A},
    {0x0055B216, "lanef_plain", "Catch_All_0055b216", enter_55B216},
    {0x00697AF1, "lanef_plain", "Catch_All_00697af1", enter_697AF1},
    {0x00697AFD, "lanef_plain", "STL_Vector_InsertN_SharedRethrow_00697AFD", enter_697AFD},
    {0x0069809B, "lanef_plain", "Catch_All_0069809b", enter_69809B},
    {0x0069816E, "lanef_plain", "Catch_All_0069816e", enter_69816E},
    {0x0069856E, "lanef_plain", "Catch_All_0069856e", enter_69856E},
    {0x006985F7, "lanef_plain", "Catch_All_006985f7", enter_6985F7},
    {0x006A3290, "lanef_plain", "Catch_All_006a3290", enter_6A3290},
    {0x006A43FB, "lanef_plain", "Catch_All_006a43fb", enter_6A43FB},
    {0x006A5DC5, "lanef_plain", "Catch_All_006a5dc5", enter_6A5DC5},
    {0x006A5E4E, "lanef_plain", "Catch_All_006a5e4e", enter_6A5E4E},
    {0x006A6DB0, "lanef_plain", "Catch_All_006a6db0", enter_6A6DB0},
    {0x006A6FFB, "lanef_plain", "Catch_All_006a6ffb", enter_6A6FFB},
    {0x0087BB02, "lanef_plain", "DamageableSectionVector_GrowthCatch_0087BB02", enter_87BB02},
    {0x0087C518, "lanef_plain", "DamageableFakeEffectVector_GrowthCatch_0087C518", enter_87C518},
    {0x00AD196A, "lanef_plain", "Catch_All_00ad196a", enter_AD196A},
    {0x00AD2306, "lanef_plain", "Catch_All_00ad2306", enter_AD2306},
    {0x00B83137, "lanef_plain", "BSP_SceneRegistryVector_InsertGrowthCatch", enter_B83137},
    {0x00BF6340, "lanef_plain", "exception", enter_BF6340},
    {0x00BF638E, "lanef_plain", "exception_00bf638e", enter_BF638E},
    {0x00BF63A6, "lanef_plain", "exception_00bf63a6", enter_BF63A6},
    {0x00BF7C6E, "lanef_plain", "__ehvec_dtor", enter_BF7C6E},
    {0x00BF7CD1, "lanef_plain", "__ehvec_ctor", enter_BF7CD1},
    {0x00BFB8F0, "lanef_plain", "__except_handler3", enter_BFB8F0},
    {0x00BFE120, "lanef_plain", "__security_check_cookie", enter_BFE120},
    {0x00BFE3FE, "lanef_plain", "__initstdio", enter_BFE3FE},
    {0x00BFE4AF, "lanef_plain", "__endstdio", enter_BFE4AF},
    {0x00C03B44, "lanef_plain", "_threadstartex", enter_C03B44},
    {0x00C07991, "lanef_plain", "___InternalCxxFrameHandler", enter_C07991},
    {0x00C07C00, "lanef_plain", "__SEH_prolog4", enter_C07C00},
    {0x00C07C45, "lanef_plain", "__SEH_epilog4", enter_C07C45},
    {0x00C0DBC4, "lanef_plain", "__local_unwind4", enter_C0DBC4},
    {0x00C0DC54, "lanef_plain", "BSP_CrtSeh4NestedLocalUnwindHandler", enter_C0DC54},
    {0x00C0DCB6, "lanef_plain", "_EH4_CallFilterFunc", enter_C0DCB6},
    {0x00C0DCCD, "lanef_plain", "_EH4_TransferToHandler", enter_C0DCCD},
    {0x00C0DCE6, "lanef_plain", "_EH4_GlobalUnwind", enter_C0DCE6},
    {0x00C0DD00, "lanef_plain", "_EH4_LocalUnwind", enter_C0DD00},
    {0x00C119BF, "lanef_plain", "__heap_init", enter_C119BF},
    {0x00C11CF5, "lanef_plain", "___sbh_heap_init", enter_C11CF5},
    {0x00C13048, "lanef_plain", "__raise_exc_ex", enter_C13048},
    {0x00C13322, "lanef_plain", "__raise_exc", enter_C13322},
    {0x00C13364, "lanef_plain", "__handle_exc", enter_C13364},
    {0x00C16784, "lanef_plain", "_unwind_handler_00c16784", enter_C16784},
    {0x00C16879, "lanef_plain", "__NLG_Notify", enter_C16879},
    {0x00C168A0, "lanef_plain", "_ValidateScopeTableHandlers", enter_C168A0},
    {0x00C16D26, "lanef_plain", "_RTC_Terminate", enter_C16D26},
    {0x00C16D50, "lanef_plain", "__ValidateImageBase", enter_C16D50},
    {0x00C16D80, "lanef_plain", "__FindPESection", enter_C16D80},
    {0x00C17643, "lanef_plain", "___crtInitCritSecNoSpinCount_8", enter_C17643},
    {0x00C17653, "lanef_plain", "___crtInitCritSecAndSpinCount", enter_C17653},
    {0x00C1815E, "lanef_plain", "___security_init_cookie", enter_C1815E},
    {0x00C185A4, "lanef_plain", "___report_gsfailure", enter_C185A4},
    {0x00C27489, "lanef_plain", "__87except", enter_C27489},
    {0x00C2DBB0, "lanef_plain", "__termcon", enter_C2DBB0},
    {0x00C2F25C, "lanef_plain", "RtlUnwind", enter_C2F25C},
    {0x00C5E123, "lanef_plain", "BSP_NativeStringPool_GetSingleton_ExceptionHandler", enter_C5E123},
    {0x00C5E163, "lanef_plain", "EHHandler_00c5e163", enter_C5E163},
    {0x00C5E198, "lanef_plain", "EHHandler_00c5e198", enter_C5E198},
    {0x00C5E849, "lanef_plain", "EHHandler_00c5e849", enter_C5E849},
    {0x00C5EEA8, "lanef_plain", "Unwind_00c5eea8", enter_C5EEA8},
    {0x00C5EEB3, "lanef_plain", "Unwind_00c5eeb3", enter_C5EEB3},
    {0x00C5F371, "lanef_plain", "EHHandler_00c5f371", enter_C5F371},
    {0x00C5FB80, "lanef_plain", "Unwind_00c5fb80", enter_C5FB80},
    {0x00C61A90, "lanef_plain", "Unwind_00c61a90", enter_C61A90},
    {0x00C61BE8, "lanef_plain", "Unwind_00c61be8", enter_C61BE8},
    {0x00C63303, "lanef_plain", "BSP_PointAnnouncement_Construct_ExceptionHandler", enter_C63303},
    {0x00C6333B, "lanef_plain", "BSP_PointAnnouncement_Create_ExceptionHandler", enter_C6333B},
    {0x00C63540, "lanef_plain", "Unwind_00c63540", enter_C63540},
    {0x00C64D28, "lanef_plain", "EH_MissionEntityLock_Construct", enter_C64D28},
    {0x00C64D53, "lanef_plain", "EHHandler_00c64d53", enter_C64D53},
    {0x00C64DA8, "lanef_plain", "EH_FrameJobOwner_Construct", enter_C64DA8},
    {0x00C64DC8, "lanef_plain", "EH_FrameJobOwner_Destroy", enter_C64DC8},
    {0x00C64EE8, "lanef_plain", "EH_FrameJobPool_FreeFailedAllocation", enter_C64EE8},
    {0x00C64EF3, "lanef_plain", "EH_FrameJobPool_GetSingleton", enter_C64EF3},
    {0x00C64F13, "lanef_plain", "EHHandler_00c64f13", enter_C64F13},
    {0x00C64F53, "lanef_plain", "BSP_ResourceManagerSingleton_EH_00c64f53", enter_C64F53},
    {0x00C64F93, "lanef_plain", "EH_MissionEntityLock_Get", enter_C64F93},
    {0x00C65157, "lanef_plain", "EH_LiveEffectReferences_Reserve", enter_C65157},
    {0x00C65B48, "lanef_plain", "EH_UnitRegistryCountGrowth", enter_C65B48},
    {0x00C65C68, "lanef_plain", "EH_LiveEffectManager_Construct", enter_C65C68},
    {0x00C65E73, "lanef_plain", "EH_LiveEffectManager_GetSingleton", enter_C65E73},
    {0x00C66680, "lanef_plain", "Unwind_00c66680", enter_C66680},
    {0x00C669C1, "lanef_plain", "EHHandler_00c669c1", enter_C669C1},
    {0x00C66F8B, "lanef_plain", "EHHandler_00c66f8b", enter_C66F8B},
    {0x00C66FA8, "lanef_plain", "EHHandler_00c66fa8", enter_C66FA8},
    {0x00C686B3, "lanef_plain", "EHHandler_00c686b3", enter_C686B3},
    {0x00C68808, "lanef_plain", "EH_handler_00c68808", enter_C68808},
    {0x00C68833, "lanef_plain", "EH_handler_00c68833", enter_C68833},
    {0x00C688E8, "lanef_plain", "EH_handler_00c688e8", enter_C688E8},
    {0x00C68CF7, "lanef_plain", "EH_handler_00c68cf7", enter_C68CF7},
    {0x00C68F9B, "lanef_plain", "Unwind_00c68f9b", enter_C68F9B},
    {0x00C68FB4, "lanef_plain", "EH_handler_00c68fb4", enter_C68FB4},
    {0x00C68FF0, "lanef_plain", "Unwind_00c68ff0", enter_C68FF0},
    {0x00C6900C, "lanef_plain", "EH_handler_00c6900c", enter_C6900C},
    {0x00C69088, "lanef_plain", "EH_handler_00c69088", enter_C69088},
    {0x00C6918B, "lanef_plain", "EH_handler_00c6918b", enter_C6918B},
    {0x00C691EB, "lanef_plain", "EH_handler_00c691eb", enter_C691EB},
    {0x00C6920B, "lanef_plain", "EH_handler_00c6920b", enter_C6920B},
    {0x00C6AFA8, "lanef_plain", "BSP_ModelEffectOptions_GetSingleton_ExceptionHandler", enter_C6AFA8},
    {0x00C6C240, "lanef_plain", "Unwind_00c6c240", enter_C6C240},
    {0x00C6C248, "lanef_plain", "EHHandler_00c6c248", enter_C6C248},
    {0x00C6DC30, "lanef_plain", "Unwind_00c6dc30", enter_C6DC30},
    {0x00C6DC38, "lanef_plain", "Unwind_00c6dc38", enter_C6DC38},
    {0x00C6DC43, "lanef_plain", "Unwind_00c6dc43", enter_C6DC43},
    {0x00C6DC4E, "lanef_plain", "Unwind_00c6dc4e", enter_C6DC4E},
    {0x00C6DC59, "lanef_plain", "Unwind_00c6dc59", enter_C6DC59},
    {0x00C6DC64, "lanef_plain", "Unwind_00c6dc64", enter_C6DC64},
    {0x00C6DC6F, "lanef_plain", "Unwind_00c6dc6f", enter_C6DC6F},
    {0x00C6DC7A, "lanef_plain", "Unwind_00c6dc7a", enter_C6DC7A},
    {0x00C6DC85, "lanef_plain", "Unwind_00c6dc85", enter_C6DC85},
    {0x00C6F9D8, "lanef_plain", "EHHandler_00c6f9d8", enter_C6F9D8},
    {0x00C6FDEB, "lanef_plain", "EHHandler_00c6fdeb", enter_C6FDEB},
    {0x00C7EA20, "lanef_plain", "EHHandler_00c7ea20", enter_C7EA20},
    {0x00C7EA83, "lanef_plain", "EHHandler_00c7ea83", enter_C7EA83},
    {0x00C7EB18, "lanef_plain", "EHHandler_00c7eb18", enter_C7EB18},
    {0x00C7EB90, "lanef_plain", "EHHandler_00c7eb90", enter_C7EB90},
    {0x00C7ECC0, "lanef_plain", "EHHandler_00c7ecc0", enter_C7ECC0},
    {0x00C7EE45, "lanef_plain", "EHHandler_00c7ee45", enter_C7EE45},
    {0x00C7F260, "lanef_plain", "Unwind_00c7f260", enter_C7F260},
    {0x00C7F470, "lanef_plain", "Unwind_00c7f470", enter_C7F470},
    {0x00C7F4B0, "lanef_plain", "Unwind_00c7f4b0", enter_C7F4B0},
    {0x00C7F530, "lanef_plain", "Unwind_00c7f530", enter_C7F530},
    {0x00C7F5C0, "lanef_plain", "Unwind_00c7f5c0", enter_C7F5C0},
    {0x00C7F5E0, "lanef_plain", "Unwind_00c7f5e0", enter_C7F5E0},
    {0x00C7F970, "lanef_plain", "Unwind_00c7f970", enter_C7F970},
    {0x00C7F978, "lanef_plain", "Unwind_00c7f978", enter_C7F978},
    {0x00C7F983, "lanef_plain", "Unwind_00c7f983", enter_C7F983},
    {0x00C7F98E, "lanef_plain", "Unwind_00c7f98e", enter_C7F98E},
    {0x00C7F999, "lanef_plain", "Unwind_00c7f999", enter_C7F999},
    {0x00C7F9A4, "lanef_plain", "Unwind_00c7f9a4", enter_C7F9A4},
    {0x00C7F9AF, "lanef_plain", "Unwind_00c7f9af", enter_C7F9AF},
    {0x00C7F9BA, "lanef_plain", "Unwind_00c7f9ba", enter_C7F9BA},
    {0x00C7F9C5, "lanef_plain", "Unwind_00c7f9c5", enter_C7F9C5},
    {0x00C7F9D0, "lanef_plain", "Unwind_00c7f9d0", enter_C7F9D0},
    {0x00C84B64, "lanef_plain", "EH_UnitPartConstruction", enter_C84B64},
    {0x00C855C0, "lanef_plain", "BSP_Unwind_ParticlePopulationLockBase", enter_C855C0},
    {0x00C855C8, "lanef_plain", "BSP_FH3_ParticlePopulationLockConstruction", enter_C855C8},
    {0x00C85613, "lanef_plain", "BSP_FH3_ParticlePopulationLockPublication", enter_C85613},
    {0x00C878AC, "lanef_plain", "EH_LiveEffectReferences_Append", enter_C878AC},
    {0x00C8F9A8, "lanef_plain", "EH_handler_00c8f9a8", enter_C8F9A8},
    {0x00C9184D, "lanef_plain", "EH_UnitInstance_OnWrecked", enter_C9184D},
    {0x00C94CC8, "lanef_plain", "BSP_PointEffectManager_Construct_ExceptionHandler", enter_C94CC8},
    {0x00C94CE8, "lanef_plain", "EH_EffectDeletionLock_Construct", enter_C94CE8},
    {0x00C94D13, "lanef_plain", "BSP_PointEffectManager_GetSingleton_ExceptionHandler", enter_C94D13},
    {0x00C94D33, "lanef_plain", "EH_EffectDeletionLock_GetSingleton", enter_C94D33},
    {0x00C94DB1, "lanef_plain", "EHHandler_00c94db1", enter_C94DB1},
    {0x00C94DC8, "lanef_plain", "EHHandler_00c94dc8", enter_C94DC8},
    {0x00C94E17, "lanef_plain", "BSP_PointEffectReferenceArray_Reserve_ExceptionHandler", enter_C94E17},
    {0x00C94E90, "lanef_plain", "EH_LiveEffectManager_Insert", enter_C94E90},
    {0x00C94EA8, "lanef_plain", "EH_EffectDeletionList_GrowCount", enter_C94EA8},
    {0x00C94EFA, "lanef_plain", "BSP_PointEffectInstance_Destroy_ExceptionHandler", enter_C94EFA},
    {0x00C94F99, "lanef_plain", "EH_LiveEffectManager_Destroy", enter_C94F99},
    {0x00C94FB8, "lanef_plain", "EH_LiveEffectManager_EnqueueDeletion", enter_C94FB8},
    {0x00C95022, "lanef_plain", "BSP_PointEffect_Construct_ExceptionHandler", enter_C95022},
    {0x00C9515C, "lanef_plain", "BSP_PointEffect_Create_ExceptionHandler", enter_C9515C},
    {0x00C95FC0, "lanef_plain", "BSP_GameplayEffectDefinition_UnwindBase", enter_C95FC0},
    {0x00C95FC8, "lanef_plain", "BSP_GameplayEffectDefinition_UnwindComponents", enter_C95FC8},
    {0x00C95FDE, "lanef_plain", "BSP_GameplayEffectDefinition_Destroy_ExceptionHandler", enter_C95FDE},
    {0x00C96610, "lanef_plain", "BSP_DamageableClassModel_CompilerExceptionHandler", enter_C96610},
    {0x00C9667E, "lanef_plain", "BSP_DamageableClassBinding_CompilerExceptionHandler", enter_C9667E},
    {0x00C96770, "lanef_plain", "EH_UnitPartPointerVector_InsertCopies", enter_C96770},
    {0x00CA6AE0, "lanef_plain", "Unwind_00ca6ae0", enter_CA6AE0},
    {0x00CA6AE8, "lanef_plain", "EHHandler_00ca6ae8", enter_CA6AE8},
    {0x00CA6B73, "lanef_plain", "EHHandler_00ca6b73", enter_CA6B73},
    {0x00CA6D58, "lanef_plain", "EH_PendingEntityList_GrowCount", enter_CA6D58},
    {0x00CA6DC8, "lanef_plain", "EH_PendingEntity_Destroy", enter_CA6DC8},
    {0x00CA6DE8, "lanef_plain", "EH_PendingEntity_Kill", enter_CA6DE8},
    {0x00CA6E60, "lanef_plain", "EH_PendingEntity_Drain", enter_CA6E60},
    {0x00CA6EF9, "lanef_plain", "EH_MissionEntity_LuaSelfObject", enter_CA6EF9},
    {0x00CA70D0, "lanef_plain", "EH_MissionEntity_OnKilledReleaseLuaSelf", enter_CA70D0},
    {0x00CA71A0, "lanef_plain", "EH_UnitClassLuaBinding", enter_CA71A0},
    {0x00CB62BE, "lanef_plain", "EHHandler_00cb62be", enter_CB62BE},
    {0x00CB63A0, "lanef_plain", "EH_ShadowTargetSingleton_Construct", enter_CB63A0},
    {0x00CB63C0, "lanef_plain", "EH_ShadowTargetSingleton_Destroy", enter_CB63C0},
    {0x00CB65A8, "lanef_plain", "EH_ShadowDepthTarget_Construct", enter_CB65A8},
    {0x00CB65C8, "lanef_plain", "EH_ShadowDepthTarget_Destroy", enter_CB65C8},
    {0x00CB66BB, "lanef_plain", "EHHandler_00cb66bb", enter_CB66BB},
    {0x00CB672B, "lanef_plain", "EHHandler_00cb672b", enter_CB672B},
    {0x00CB6798, "lanef_plain", "EHHandler_00cb6798", enter_CB6798},
    {0x00CB6833, "lanef_plain", "EHHandler_00cb6833", enter_CB6833},
    {0x00CB6A09, "lanef_plain", "EHHandler_00cb6a09", enter_CB6A09},
    {0x00CB6A66, "lanef_plain", "EHHandler_00cb6a66", enter_CB6A66},
    {0x00CB6AE1, "lanef_plain", "EHHandler_00cb6ae1", enter_CB6AE1},
    {0x00CB6AF8, "lanef_plain", "EHHandler_00cb6af8", enter_CB6AF8},
    {0x00CB6B18, "lanef_plain", "EHHandler_00cb6b18", enter_CB6B18},
    {0x00CB6DF0, "lanef_plain", "BSP_GuiGroup_FactoryEHBoundary", enter_CB6DF0},
    {0x00CB7088, "lanef_plain", "BSP_GuiCameraStore_CreateEHBoundary", enter_CB7088},
    {0x00CB73F1, "lanef_plain", "BSP_GuiWidget_CopyCtorEHBoundary", enter_CB73F1},
    {0x00CB7421, "lanef_plain", "BSP_GuiWidgetBase_ExceptionHandler", enter_CB7421},
    {0x00CB7571, "lanef_plain", "EHHandler_GuiWidget_ReadProperties_00cb7571", enter_CB7571},
    {0x00CB88E0, "lanef_plain", "Unwind_00cb88e0", enter_CB88E0},
    {0x00CB88EE, "lanef_plain", "Unwind_00cb88ee", enter_CB88EE},
    {0x00CB88F9, "lanef_plain", "Unwind_00cb88f9", enter_CB88F9},
    {0x00CB891B, "lanef_plain", "Unwind_00cb891b", enter_CB891B},
    {0x00CB8948, "lanef_plain", "Unwind_00cb8948", enter_CB8948},
    {0x00CB8983, "lanef_plain", "Unwind_00cb8983", enter_CB8983},
    {0x00CB898E, "lanef_plain", "Unwind_00cb898e", enter_CB898E},
    {0x00CB89AD, "lanef_plain", "FUN_00cb89ad", enter_CB89AD},
    {0x00CB8A93, "lanef_plain", "EHHandler_GuiPageConstruction_00cb8a93", enter_CB8A93},
    {0x00CB8B0E, "lanef_plain", "BSP_GuiGroupPool_CtorEHBoundary", enter_CB8B0E},
    {0x00CBAD6E, "lanef_plain", "BSP_NativeParticleModelPool_Construct_ExceptionHandler", enter_CBAD6E},
    {0x00CBAD96, "lanef_plain", "BSP_NativeParticleModel_Destroy_FH3Dispatcher", enter_CBAD96},
    {0x00CBAFD1, "lanef_plain", "BSP_FH3_ParticleDefinitionFactory", enter_CBAFD1},
    {0x00CBAFF3, "lanef_plain", "BSP_FH3_ParticleDefinitionBaseDestruction", enter_CBAFF3},
    {0x00CBB013, "lanef_plain", "BSP_FH3_ParticleDefinitionBaseConstruction", enter_CBB013},
    {0x00CBB1BB, "lanef_plain", "BSP_NativeParticleModelBytes_Resize_FH3Dispatcher", enter_CBB1BB},
    {0x00CBB1DB, "lanef_plain", "BSP_NativeParticleModelRecords_Resize_FH3Dispatcher", enter_CBB1DB},
    {0x00CBB21B, "lanef_plain", "BSP_NativeParticleModelArrays_Destroy_FH3Dispatcher", enter_CBB21B},
    {0x00CBB407, "lanef_plain", "BSP_ParticleTypeDefinition_Create_Dispatcher_EH", enter_CBB407},
    {0x00CBB4DB, "lanef_plain", "BSP_FH3_ParticleSmartAreaRecordAllocation", enter_CBB4DB},
    {0x00CBB5AB, "lanef_plain", "BSP_FH3_ParticleSphereRecordAllocation", enter_CBB5AB},
    {0x00CBB67B, "lanef_plain", "BSP_FH3_ParticleConeRecordAllocation", enter_CBB67B},
    {0x00CBB7B6, "lanef_plain", "BSP_NativeParticleEmitterBase_Destroy_FH3Dispatcher", enter_CBB7B6},
    {0x00CBB7C8, "lanef_plain", "BSP_NativeParticleEmitterContainer_Destroy_FH3Dispatcher", enter_CBB7C8},
    {0x00CBBBC8, "lanef_plain", "BSP_FH3_ParticleEmissionState", enter_CBBBC8},
    {0x00CBBBF0, "lanef_plain", "EHHandler_00cbbbf0", enter_CBBBF0},
    {0x00CBBC10, "lanef_plain", "EHHandler_00cbbc10", enter_CBBC10},
    {0x00CBBC8E, "lanef_plain", "EHHandler_00cbbc8e", enter_CBBC8E},
    {0x00CBC390, "lanef_plain", "Unwind_00cbc390", enter_CBC390},
    {0x00CBC398, "lanef_plain", "Unwind_00cbc398", enter_CBC398},
    {0x00CBC3A6, "lanef_plain", "Unwind_00cbc3a6", enter_CBC3A6},
    {0x00CBC3B4, "lanef_plain", "Unwind_00cbc3b4", enter_CBC3B4},
    {0x00CBC3F3, "lanef_plain", "BSP_EH_RenderResourcesConstruct_00cbc3f3", enter_CBC3F3},
    {0x00CBC432, "lanef_plain", "EHHandler_00cbc432", enter_CBC432},
    {0x00CBC570, "lanef_plain", "Unwind_00cbc570", enter_CBC570},
    {0x00CBC578, "lanef_plain", "Unwind_00cbc578", enter_CBC578},
    {0x00CBC583, "lanef_plain", "Unwind_00cbc583", enter_CBC583},
    {0x00CBC599, "lanef_plain", "BSP_MaterialEffect_BaseConstructorHandler_00cbc599", enter_CBC599},
    {0x00CBC6E1, "lanef_plain", "EHHandler_00cbc6e1", enter_CBC6E1},
    {0x00CBC6F8, "lanef_plain", "EHHandler_00cbc6f8", enter_CBC6F8},
    {0x00CBC718, "lanef_plain", "EHHandler_00cbc718", enter_CBC718},
    {0x00CBC798, "lanef_plain", "EHHandler_00cbc798", enter_CBC798},
    {0x00CBC808, "lanef_plain", "EH_BSP_WorldParameterTable_SetRecord", enter_CBC808},
    {0x00CBCC0E, "lanef_plain", "EHHandler_00cbcc0e", enter_CBCC0E},
    {0x00CBCCB8, "lanef_plain", "EHHandler_00cbccb8", enter_CBCCB8},
    {0x00CBCEF0, "lanef_plain", "Unwind_00cbcef0", enter_CBCEF0},
    {0x00CBD168, "lanef_plain", "EHHandler_00cbd168", enter_CBD168},
    {0x00CBD230, "lanef_plain", "Unwind_00cbd230", enter_CBD230},
    {0x00CBD238, "lanef_plain", "EHHandler_00cbd238", enter_CBD238},
    {0x00CBD2FB, "lanef_plain", "EHHandler_00cbd2fb", enter_CBD2FB},
    {0x00CBD348, "lanef_plain", "EHHandler_00cbd348", enter_CBD348},
    {0x00CBD3C0, "lanef_plain", "Unwind_00cbd3c0", enter_CBD3C0},
    {0x00CBD3C8, "lanef_plain", "Unwind_00cbd3c8", enter_CBD3C8},
    {0x00CBD3D0, "lanef_plain", "BSP_EH_RenderTargetFactory_00cbd3d0", enter_CBD3D0},
    {0x00CBD3E8, "lanef_plain", "Unwind_00cbd3e8", enter_CBD3E8},
    {0x00CBD3F0, "lanef_plain", "BSP_EH_DepthSurfaceFactory_00cbd3f0", enter_CBD3F0},
    {0x00CBD408, "lanef_plain", "EHHandler_00cbd408", enter_CBD408},
    {0x00CBD436, "lanef_plain", "EHHandler_00cbd436", enter_CBD436},
    {0x00CBD458, "lanef_plain", "BSP_Renderer_DrawDebugLineRecords_EHHandler", enter_CBD458},
    {0x00CBD78B, "lanef_plain", "BSP_MaterialEffect_RegistryLoadHandler_00cbd78b", enter_CBD78B},
    {0x00CBECC8, "lanef_plain", "EHHandler_00cbecc8", enter_CBECC8},
    {0x00CBED14, "lanef_plain", "EHHandler_00cbed14", enter_CBED14},
    {0x00CBEDB3, "lanef_plain", "EHHandler_00cbedb3", enter_CBEDB3},
    {0x00CBEF88, "lanef_plain", "EHHandler_TextureReload_00cbef88", enter_CBEF88},
    {0x00CBF018, "lanef_plain", "BSP_InstanceGenerator_BindingDestructorHandler_00cbf018", enter_CBF018},
    {0x00CBF428, "lanef_plain", "Unwind_00cbf428", enter_CBF428},
    {0x00CBF430, "lanef_plain", "BSP_InstanceGenerator_GenericConstructorHandler_00cbf430", enter_CBF430},
    {0x00CBF450, "lanef_plain", "BSP_InstanceGenerator_BuildingConstructorHandler_00cbf450", enter_CBF450},
    {0x00CBF476, "lanef_plain", "BSP_InstanceGenerator_AttachHandler_00cbf476", enter_CBF476},
    {0x00CBFAB0, "lanef_plain", "Unwind_00cbfab0", enter_CBFAB0},
    {0x00CBFAB8, "lanef_plain", "EHHandler_00cbfab8", enter_CBFAB8},
    {0x00CBFAF8, "lanef_plain", "EHHandler_00cbfaf8", enter_CBFAF8},
    {0x00CBFB18, "lanef_plain", "EHHandler_00cbfb18", enter_CBFB18},
    {0x00CBFB4B, "lanef_plain", "Unwind_00cbfb4b", enter_CBFB4B},
    {0x00CBFB53, "lanef_plain", "Unwind_00cbfb53", enter_CBFB53},
    {0x00CBFB5B, "lanef_plain", "Unwind_00cbfb5b", enter_CBFB5B},
    {0x00CBFB74, "lanef_plain", "Unwind_00cbfb74", enter_CBFB74},
    {0x00CBFB7C, "lanef_plain", "Unwind_00cbfb7c", enter_CBFB7C},
    {0x00CBFBAB, "lanef_plain", "EHHandler_00cbfbab", enter_CBFBAB},
    {0x00CBFC3B, "lanef_plain", "EHHandler_00cbfc3b", enter_CBFC3B},
    {0x00CBFC50, "lanef_plain", "Unwind_00cbfc50", enter_CBFC50},
    {0x00CBFC58, "lanef_plain", "Unwind_00cbfc58", enter_CBFC58},
    {0x00CBFC66, "lanef_plain", "EHHandler_00cbfc66", enter_CBFC66},
    {0x00CBFF6A, "lanef_plain", "EHHandler_00cbff6a", enter_CBFF6A},
    {0x00CBFFDA, "lanef_plain", "EHHandler_00cbffda", enter_CBFFDA},
    {0x00CC0014, "lanef_plain", "EHHandler_00cc0014", enter_CC0014},
    {0x00CC0330, "lanef_plain", "Unwind_00cc0330", enter_CC0330},
    {0x00CC0338, "lanef_plain", "Unwind_00cc0338", enter_CC0338},
    {0x00CC0343, "lanef_plain", "BSP_InstanceGenerator_BaseConstructorHandler_00cc0343", enter_CC0343},
    {0x00CC0363, "lanef_plain", "BSP_InstanceGenerator_BaseDestructorHandler_00cc0363", enter_CC0363},
    {0x00CC19CE, "lanef_plain", "BSP_NativeNodePool_Construct_ExceptionHandler", enter_CC19CE},
    {0x00CC19F3, "lanef_plain", "Unwind_00cc19f3", enter_CC19F3},
    {0x00CC1A01, "lanef_plain", "FH3_Handler_BSP_Node_Destroy", enter_CC1A01},
    {0x00CC1A31, "lanef_plain", "BSP_Node_Construct_ExceptionHandler", enter_CC1A31},
    {0x00CC1AD0, "lanef_plain", "Unwind_00cc1ad0", enter_CC1AD0},
    {0x00CC1AE3, "lanef_plain", "Unwind_00cc1ae3", enter_CC1AE3},
    {0x00CC1AF1, "lanef_plain", "EHHandler_00cc1af1", enter_CC1AF1},
    {0x00CC1B28, "lanef_plain", "Unwind_00cc1b28", enter_CC1B28},
    {0x00CC1B36, "lanef_plain", "FH3_Handler_BSP_Camera_Destroy", enter_CC1B36},
    {0x00CC1B53, "lanef_plain", "FH3_Handler_BSP_NativeScene_Destruct", enter_CC1B53},
    {0x00CC1B73, "lanef_plain", "EHHandler_00cc1b73", enter_CC1B73},
    {0x00CC1CCE, "lanef_plain", "EHHandler_00cc1cce", enter_CC1CCE},
    {0x00CC1EB8, "lanef_plain", "BSP_AmbientLight_DestroyEHBoundary", enter_CC1EB8},
    {0x00CC1ED8, "lanef_plain", "Unwind_00cc1ed8", enter_CC1ED8},
    {0x00CC1EE6, "lanef_plain", "FH3_Handler_BSP_Light_Destroy", enter_CC1EE6},
    {0x00CC1EF0, "lanef_plain", "Unwind_00cc1ef0", enter_CC1EF0},
    {0x00CC1EF8, "lanef_plain", "Unwind_00cc1ef8", enter_CC1EF8},
    {0x00CC1F06, "lanef_plain", "FH3_Handler_BSP_PointLight_Destroy", enter_CC1F06},
    {0x00CC1F18, "lanef_plain", "BSP_GroupParamsParser_SingletonEH_00cc1f18", enter_CC1F18},
    {0x00CC1F38, "lanef_plain", "BSP_MeshParser_SingletonEH_00cc1f38", enter_CC1F38},
    {0x00CC1F58, "lanef_plain", "BSP_SkinedMeshParser_SingletonEH_00cc1f58", enter_CC1F58},
    {0x00CC1F78, "lanef_plain", "BSP_MatrixIndexedMeshParser_SingletonEH_00cc1f78", enter_CC1F78},
    {0x00CC1F98, "lanef_plain", "BSP_CameraParser_SingletonEH_00cc1f98", enter_CC1F98},
    {0x00CC1FB8, "lanef_plain", "BSP_SkinedMeshAnimationParser_SingletonEH_00cc1fb8", enter_CC1FB8},
    {0x00CC1FE3, "lanef_plain", "BSP_ResourceDispatch_CompilerExceptionHandler", enter_CC1FE3},
    {0x00CC2000, "lanef_plain", "EH_handler_00cc2000", enter_CC2000},
    {0x00CC2018, "lanef_plain", "EH_handler_00cc2018", enter_CC2018},
    {0x00CC2051, "lanef_plain", "EH_handler_00cc2051", enter_CC2051},
    {0x00CC2081, "lanef_plain", "EH_handler_00cc2081", enter_CC2081},
    {0x00CC2098, "lanef_plain", "EH_handler_00cc2098", enter_CC2098},
    {0x00CC20C1, "lanef_plain", "EH_handler_00cc20c1", enter_CC20C1},
    {0x00CC20E1, "lanef_plain", "EH_handler_00cc20e1", enter_CC20E1},
    {0x00CC20F8, "lanef_plain", "BSP_ResourceParserErase_EH_00cc20f8", enter_CC20F8},
    {0x00CC2118, "lanef_plain", "EH_handler_00cc2118", enter_CC2118},
    {0x00CC2138, "lanef_plain", "EH_handler_00cc2138", enter_CC2138},
    {0x00CC2158, "lanef_plain", "EH_handler_00cc2158", enter_CC2158},
    {0x00CC2183, "lanef_plain", "Unwind_00cc2183", enter_CC2183},
    {0x00CC21A4, "lanef_plain", "EH_handler_00cc21a4", enter_CC21A4},
    {0x00CC21C0, "lanef_plain", "EH_handler_00cc21c0", enter_CC21C0},
    {0x00CC2200, "lanef_plain", "Unwind_00cc2200", enter_CC2200},
    {0x00CC2208, "lanef_plain", "Unwind_00cc2208", enter_CC2208},
    {0x00CC2213, "lanef_plain", "Unwind_00cc2213", enter_CC2213},
    {0x00CC221E, "lanef_plain", "BSP_ResourceManagerDestroy_EH_00cc221e", enter_CC221E},
    {0x00CC2230, "lanef_plain", "Unwind_00cc2230", enter_CC2230},
    {0x00CC2238, "lanef_plain", "Unwind_00cc2238", enter_CC2238},
    {0x00CC2243, "lanef_plain", "Unwind_00cc2243", enter_CC2243},
    {0x00CC224E, "lanef_plain", "BSP_ResourceManagerConstruct_EH_00cc224e", enter_CC224E},
    {0x00CC22D8, "lanef_plain", "BSP_SceneRegistry_GrowListSizeFH3Handler", enter_CC22D8},
    {0x00CC232E, "lanef_plain", "BSP_SceneResource_DestroyEHBoundary", enter_CC232E},
    {0x00CC2340, "lanef_plain", "BSP_SceneRegistryVector_InsertFH3Handler", enter_CC2340},
    {0x00CC2350, "lanef_plain", "BSP_SceneRegistry_VectorCtorEHBoundary", enter_CC2350},
    {0x00CC237B, "lanef_plain", "BSP_SceneRegistry_CtorEHBoundary", enter_CC237B},
    {0x00CC23B9, "lanef_plain", "BSP_SceneResource_CtorEHBoundary", enter_CC23B9},
    {0x00CC2538, "lanef_plain", "EHHandler_00cc2538", enter_CC2538},
    {0x00CC25E3, "lanef_plain", "BSP_ResourceContainerDestroy_UnwindPrimaryArray_00cc25e3", enter_CC25E3},
    {0x00CC25EE, "lanef_plain", "BSP_ResourceContainerDestroy_UnwindHierarchyArray_00cc25ee", enter_CC25EE},
    {0x00CC25F9, "lanef_plain", "BSP_ResourceContainerDestroy_CompilerExceptionHandler_00cc25f9", enter_CC25F9},
    {0x00CC2863, "lanef_plain", "EHHandler_00cc2863", enter_CC2863},
    {0x00CC28D8, "lanef_plain", "BSP_CameraItemDestroy_EH_00cc28d8", enter_CC28D8},
    {0x00CC2900, "lanef_plain", "EHHandler_00cc2900", enter_CC2900},
    {0x00CC2970, "lanef_plain", "BSP_CameraItemRead_EH_00cc2970", enter_CC2970},
    {0x00CC298B, "lanef_plain", "BSP_CameraItemParse_EH_00cc298b", enter_CC298B},
    {0x00CC2AAB, "lanef_plain", "BSP_GroupParamsItemParse_EH_00cc2aab", enter_CC2AAB},
    {0x00CC2AF8, "lanef_plain", "FH3_Handler_BSP_Group_Destroy", enter_CC2AF8},
    {0x00CC2DF8, "lanef_plain", "BSP_MeshResource_Support_00cc2df8", enter_CC2DF8},
    {0x00CC2E20, "lanef_plain", "BSP_MeshTextureFieldRead_CompilerExceptionHandler_00cc2e20", enter_CC2E20},
    {0x00CC2E38, "lanef_plain", "BSP_MeshVertexStreamRead_CompilerExceptionHandler_00cc2e38", enter_CC2E38},
    {0x00CC2E58, "lanef_plain", "BSP_MeshWeightNamesRead_CompilerExceptionHandler_00cc2e58", enter_CC2E58},
    {0x00CC2EA0, "lanef_plain", "BSP_Mesh_SubsetFieldHandler_00cc2ea0", enter_CC2EA0},
    {0x00CC2EB8, "lanef_plain", "BSP_Mesh_FieldsHandler_00cc2eb8", enter_CC2EB8},
    {0x00CC2ED8, "lanef_plain", "BSP_Mesh_NodeConstructorHandler_00cc2ed8", enter_CC2ED8},
    {0x00CC2F03, "lanef_plain", "BSP_MeshResource_Support_00cc2f03", enter_CC2F03},
    {0x00CC2F23, "lanef_plain", "BSP_MeshResource_Support_00cc2f23", enter_CC2F23},
    {0x00CC2F43, "lanef_plain", "BSP_MeshResource_Support_00cc2f43", enter_CC2F43},
    {0x00CC3D3E, "lanef_plain", "BSP_NativeTracerPool_Construct_ExceptionHandler", enter_CC3D3E},
    {0x00CC3E94, "lanef_plain", "BSP_NativeTracer_Construct_FH3Dispatcher", enter_CC3E94},
    {0x00CC43C8, "lanef_plain", "EH_handler_00cc43c8", enter_CC43C8},
    {0x00CC43F8, "lanef_plain", "EH_handler_00cc43f8", enter_CC43F8},
    {0x00CC4420, "lanef_plain", "EH_handler_00cc4420", enter_CC4420},
    {0x00CC47C0, "lanef_plain", "Unwind_00cc47c0", enter_CC47C0},
    {0x00CC47F0, "lanef_plain", "Unwind_00cc47f0", enter_CC47F0},
    {0x00CC4B20, "lanef_plain", "Unwind_00cc4b20", enter_CC4B20},
    {0x00CC4B28, "lanef_plain", "Unwind_00cc4b28", enter_CC4B28},
    {0x00CC4B33, "lanef_plain", "Unwind_00cc4b33", enter_CC4B33},
    {0x00CC4B3E, "lanef_plain", "EHHandler_00cc4b3e", enter_CC4B3E},
    {0x00CC4B50, "lanef_plain", "Unwind_00cc4b50", enter_CC4B50},
    {0x00CC4B58, "lanef_plain", "EHHandler_00cc4b58", enter_CC4B58},
    {0x00CC4B98, "lanef_plain", "EHHandler_00cc4b98", enter_CC4B98},
    {0x00CC4BD0, "lanef_plain", "Unwind_00cc4bd0", enter_CC4BD0},
    {0x00CC4BD8, "lanef_plain", "Unwind_00cc4bd8", enter_CC4BD8},
    {0x00CC4BE3, "lanef_plain", "Unwind_00cc4be3", enter_CC4BE3},
    {0x00CC4BEE, "lanef_plain", "Unwind_00cc4bee", enter_CC4BEE},
    {0x00CC4C4C, "lanef_plain", "Unwind_00cc4c4c", enter_CC4C4C},
    {0x00CC4C70, "lanef_plain", "Unwind_00cc4c70", enter_CC4C70},
    {0x00CC4C89, "lanef_plain", "EHHandler_00cc4c89", enter_CC4C89},
    {0x00CC4CAB, "lanef_plain", "EHHandler_00cc4cab", enter_CC4CAB},
    {0x00CC55B8, "lanef_plain", "EH_handler_00cc55b8", enter_CC55B8},
    {0x00CC59A1, "lanef_plain", "EHHandler_LuaReaderLookupChild_00cc59a1", enter_CC59A1},
    {0x00CC5AF8, "lanef_plain", "EHHandler_LuaReader_StoreValue_00cc5af8", enter_CC5AF8},
    {0x00CC5B18, "lanef_plain", "EHHandler_LuaReader_ReadField_00cc5b18", enter_CC5B18},
    {0x00CC5B38, "lanef_plain", "EHHandler_LuaReader_ReadFieldOrDefault_00cc5b38", enter_CC5B38},
    {0x00CC6083, "lanef_plain", "EH_handler_00cc6083", enter_CC6083},
    {0x00CC6173, "lanef_plain", "EH_handler_00cc6173", enter_CC6173},
    {0x00CC6223, "lanef_plain", "EH_handler_00cc6223", enter_CC6223},
    {0x00CC63E8, "lanef_plain", "EH_handler_00cc63e8", enter_CC63E8},
    {0x00CC6690, "lanef_plain", "EH_handler_00cc6690", enter_CC6690},
    {0x00CC6728, "lanef_plain", "EH_handler_00cc6728", enter_CC6728},
    {0x00CC6753, "lanef_plain", "EH_handler_00cc6753", enter_CC6753},
    {0x00CC6B28, "lanef_plain", "EH_FrameJobPool_WorkerMain", enter_CC6B28},
    {0x00CC6B48, "lanef_plain", "EH_FrameJobPool_Construct", enter_CC6B48},
    {0x00CC6B68, "lanef_plain", "EH_FrameJobPool_Destroy", enter_CC6B68},
    {0x00CC6B88, "lanef_plain", "EH_FrameJobPool_ScalarDelete", enter_CC6B88},
    {0x00CC6BE1, "lanef_plain", "EH_handler_00cc6be1", enter_CC6BE1},
    {0x00CC6D88, "lanef_plain", "EH_handler_00cc6d88", enter_CC6D88},
    {0x00CC6E0E, "lanef_plain", "EHHandler_00cc6e0e", enter_CC6E0E},
    {0x00CC6E6B, "lanef_plain", "EHHandler_00cc6e6b", enter_CC6E6B},
    {0x00CC6E8B, "lanef_plain", "EHHandler_00cc6e8b", enter_CC6E8B},
    {0x00CC70A8, "lanef_plain", "EH_handler_00cc70a8", enter_CC70A8},
    {0x00CC70C0, "lanef_plain", "Unwind_00cc70c0", enter_CC70C0},
    {0x00CC70C8, "lanef_plain", "Unwind_00cc70c8", enter_CC70C8},
    {0x00CC70D3, "lanef_plain", "EH_handler_00cc70d3", enter_CC70D3},
    {0x00CC7138, "lanef_plain", "EH_handler_00cc7138", enter_CC7138},
    {0x00CC7158, "lanef_plain", "Unwind_00cc7158", enter_CC7158},
    {0x00CC716B, "lanef_plain", "EH_handler_00cc716b", enter_CC716B},
    {0x00CC719B, "lanef_plain", "EH_handler_00cc719b", enter_CC719B},
    {0x00CC71FB, "lanef_plain", "EH_handler_00cc71fb", enter_CC71FB},
    {0x00CC721B, "lanef_plain", "EH_handler_00cc721b", enter_CC721B},
    {0x00CC77A7, "lanef_plain", "EH_handler_00cc77a7", enter_CC77A7},
    {0x00CC7810, "lanef_plain", "Unwind_00cc7810", enter_CC7810},
    {0x00CC781B, "lanef_plain", "EH_handler_00cc781b", enter_CC781B},
    {0x00CC7B9C, "lanef_plain", "EH_handler_00cc7b9c", enter_CC7B9C},
    {0x00CC7BD8, "lanef_plain", "EH_handler_00cc7bd8", enter_CC7BD8},
    {0x00CC7EC3, "lanef_plain", "EHHandler_00cc7ec3", enter_CC7EC3},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_eh
