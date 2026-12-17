// own/auto_lanef/stl.cpp - lane F 17.12: exe functions that had NO row (the translated exe code ran), in their plain form (autocpp/plain.py,
// written from the machine code). Step 1 of removing the guest layer; readable rewrites come later. One row per function, module lanef_plain;
// a row is switched on by its own line ADDR:lanef_plain=1 in replace.ini only after the fault-sim judge rated it equal.
#include "own/auto/plain_support.h"

namespace game::lanef_plain_stl {
namespace {
using x32::Cpu;
// 4130A0 STL_allocate_16B_004130A0
void enter_4130A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    if (!carry && !zero) goto at4130B9;
    ecx = 0;
at4130A9:
    ecx = ecx << 4;
    word14 = ecx;
    enter(c, entry - 0x14, 0xBF681Bu, 0x4130B2u);  // operator_new_00bf681b
    c.esp = entry + 4; return;
at4130B9:
    eax |= 0xFFFFFFFFu;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    if (eax >= 0x10u) goto at4130A9;
    eax = entry - 0x10;
    word14 = eax;
    ecx = entry - 0xC;
    word10 = 0;
    enter(c, entry - 0x14, 0xBF6340u, 0x4130DAu);  // exception
    word14 = 0xE03CC0u;
    ecx = entry - 0xC;
    word18 = ecx;
    wordC = 0xD6923Cu;
    enter(c, entry - 0x18, 0xBF6885u, 0x4130F1u);
    x32::trap(c, 0x4130F1u); return;
}

// 41C0B0 STL_List_BuyNode_0041c0b0
void enter_41C0B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = 0xCu;
    enter(c, entry - 4, 0xBF681Bu, 0x41C0B7u);  // operator_new_00bf681b
    if (eax == 0) goto at41C0C4;
    ecx = arg1;
    memory<u32>(eax) = ecx;
at41C0C4:
    ecx = eax + 4;
    if (ecx == 0) goto at41C0D1;
    edx = arg2;
    memory<u32>(ecx) = edx;
at41C0D1:
    ecx = eax + 8;
    if (ecx == 0) goto at41C0E0;
    edx = arg3;
    edx = memory<u32>(edx);
    memory<u32>(ecx) = edx;
at41C0E0:
    c.esp = entry + 0x10; return;
}

// 41E290 STL_List_Tidy_0041e290
void enter_41E290(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x41D710u); return; }  // STL_List_Tidy_0041d710
}

// 41F230 STL_List_Tidy_0041f230
void enter_41F230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x41E200u, 0x41F238u);  // STL_List_Clear_0041E200
    eax = memory<u32>(esi + 4);
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0x41F241u);  // _free
    memory<u32>(esi + 4) = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// 42B100 STL_OperatorDelete_0042B100
void enter_42B100(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = ecx;
    enter(c, entry - 4, 0xBF6989u, 0x42B106u);  // _free_00bf6989
    ecx = word4;
    c.esp = entry + 4; return;
}

// 432440 STL_NativeStringVector_Tidy_00432440
void enter_432440(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at432465;
    eax = word4;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    word10 = esi;
    enter(c, entry - 0x10, 0x432050u, 0x432459u);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0x432462u);  // _free
at432465:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// 43BF60 STL_Record10h_CopyConstruct
void enter_43BF60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = arg1;
    fpu.push(memory<float>(eax));
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edi = ecx;
    memory<float>(edi) = float(fpu.pop());
    esi = edi + 8;
    fpu.push(memory<float>(eax + 4));
    ebx = eax + 8;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<float>(edi + 4) = float(fpu.pop());
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto at43BFAE;
    eax = memory<u32>(ebx);
    word10 = 1;
    word14 = eax;
    ecx = esi;
    enter(c, entry - 0x14, 0x41DD40u, 0x43BF96u);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at43BFAE;
    ecx = memory<u32>(esi);
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(esi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, 0xBF7680u, 0x43BFABu);  // _memcpy
at43BFAE:
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// 43C0B0 STL_Record10hRange_CopyBackward
void enter_43C0B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    ebx = arg2;
    if (arg1 == ebx) goto at43C11D;
    word8 = ebp;
    ebp = arg3;
    wordC = esi;
    word10 = edi;
    edi = ebp + 8;
    esi = ebx + 8;
    goto at43C0D0;
at43C0D0:
    fpu.push(memory<float>(ebx - 0x10));
    ebx -= 0x10u;
    ebp -= 0x10u;
    esi -= 0x10u;
    memory<float>(ebp) = float(fpu.pop());
    fpu.push(memory<float>(esi - 4));
    edi -= 0x10u;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    memory<float>(edi - 4) = float(fpu.pop());
    if (zero) goto at43C110;
    eax = memory<u32>(esi);
    word14 = 1;
    word18 = eax;
    ecx = edi;
    enter(c, entry - 0x18, 0x41DD40u, 0x43C0F8u);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at43C110;
    ecx = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, 0xBF7680u, 0x43C10Du);  // _memcpy
at43C110:
    if (ebx != arg1) goto at43C0D0;
    edi = word10;
    esi = wordC;
    eax = ebp;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 4; return;
at43C11D:
    eax = arg3;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 43CFE0 STL_Record10hRange_Fill
void enter_43CFE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    ebx = arg1;
    if (ebx == arg2) goto at43D03A;
    word8 = ebp;
    ebp = arg3;
    wordC = esi;
    word10 = edi;
    edi = ebp + 8;
    esi = ebx + 8;
at43CFF8:
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    fpu.push(memory<float>(ebp));
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 4));
    memory<float>(esi - 4) = float(fpu.pop());
    if (zero) goto at43D02B;
    eax = memory<u32>(edi);
    word14 = 1;
    word18 = eax;
    ecx = esi;
    enter(c, entry - 0x18, 0x41DD40u, 0x43D013u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at43D02B;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, 0xBF7680u, 0x43D028u);  // _memcpy
at43D02B:
    ebx += 0x10u;
    esi += 0x10u;
    if (ebx != arg2) goto at43CFF8;
    edi = word10;
    esi = wordC;
    ebp = word8;
at43D03A:
    ebx = word4;
    c.esp = entry + 4; return;
}

// 43D110 STL_Record10hRange_UninitializedCopy
void enter_43D110(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = 0xC5F591u;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    word2C = ebx;
    word30 = esi;
    word34 = edi;
    edi = arg1;
    word14 = (entry - 0x34);
    word1C = edx;
    word18 = ecx;
    word20 = edi;
    word8 = 0;
at43D144:
    if (ecx == word1C) goto at43D1DA;
    word24 = edi;
    word28 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word8, 0) = u8(1);
    if (zero) goto at43D1A3;
    fpu.push(memory<float>(ecx));
    esi = edi + 8;
    memory<float>(edi) = float(fpu.pop());
    ebx = ecx + 8;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    fpu.push(memory<float>(ecx + 4));
    memory<float>(edi + 4) = float(fpu.pop());
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto at43D1A3;
    eax = memory<u32>(ebx);
    word38 = 1;
    word3C = eax;
    ecx = esi;
    enter(c, entry - 0x3C, 0x41DD40u, 0x43D188u);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at43D1A0;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    eax = memory<u32>(ebx + 4);
    word3C = eax;
    word40 = ecx;
    enter(c, entry - 0x40, 0xBF7680u, 0x43D19Du);  // _memcpy
at43D1A0:
    ecx = word18;
at43D1A3:
    edi += 0x10u;
    ecx += 0x10u;
    part<u8>(word8, 0) = u8(0);
    arg1 = edi;
    word18 = ecx;
    goto at43D144;
at43D1DA:
    ecx = word10;
    eax = edi;
    edi = word34;
    esi = word30;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word2C;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

// 43D330 STL_Record10hRange_UninitializedFillN
void enter_43D330(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = 0xC5F5F1u;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    word2C = ebx;
    word30 = esi;
    word34 = edi;
    edi = ecx;
    word14 = (entry - 0x34);
    word18 = edx;
    word1C = ecx;
    word20 = edi;
    word8 = 0;
at43D363:
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    if (carry || zero) goto at43D3FB;
    word24 = edi;
    word28 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word8, 0) = u8(1);
    if (zero) goto at43D3C1;
    ebx = arg1;
    fpu.push(memory<float>(ebx));
    esi = edi + 8;
    memory<float>(edi) = float(fpu.pop());
    ebx += 8;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    fpu.push(memory<float>(ebx - 4));
    memory<float>(edi + 4) = float(fpu.pop());
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto at43D3C1;
    eax = memory<u32>(ebx);
    word38 = 1;
    word3C = eax;
    ecx = esi;
    enter(c, entry - 0x3C, 0x41DD40u, 0x43D3A9u);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at43D3C1;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    eax = memory<u32>(ebx + 4);
    word3C = eax;
    word40 = ecx;
    enter(c, entry - 0x40, 0xBF7680u, 0x43D3BEu);  // _memcpy
at43D3C1:
    edx = word18;
    edx -= 1;
    edi += 0x10u;
    part<u8>(word8, 0) = u8(0);
    word18 = edx;
    word1C = edi;
    goto at43D363;
at43D3FB:
    ecx = word10;
    edi = word34;
    esi = word30;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word2C;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

// 446A50 STL_Pod32Range_Copy_00446A50
void enter_446A50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    edx = arg1;
    word4 = ebx;
    ebx = arg2;
    eax = ebx;
    eax -= edx;
    eax = u32(s32(eax) >> 5);
    word8 = ebp;
    ebp = arg3;
    eax = eax << 5;
    eax += ebp;
    if (edx == ebx) goto at446A87;
    wordC = esi;
    ebp -= edx;
    word10 = edi;
at446A72:
    edi = edx + ebp;
    esi = edx;
    edx += 0x20u;
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = 8;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    if (!zero) goto at446A72;
    edi = word10;
    esi = wordC;
at446A87:
    ebp = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 44ECE0 STL_PanelSequenceSlotVector_Tidy
void enter_44ECE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    ebx = ecx;
    word8 = esi;
    esi = memory<u32>(ebx + 4);
    if (esi == 0) goto at44ED0E;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    if (esi == edi) goto at44ED01;
at44ECF3:
    ecx = esi;
    enter(c, entry - 0xC, 0x44B530u, 0x44ECFAu);  // PanelSequenceSlot_Destroy
    esi += 0x14u;
    if (esi != edi) goto at44ECF3;
at44ED01:
    eax = memory<u32>(ebx + 4);
    word10 = eax;
    enter(c, entry - 0x10, 0xBF65ACu, 0x44ED0Au);  // _free
    edi = wordC;
at44ED0E:
    esi = word8;
    memory<u32>(ebx + 4) = 0;
    memory<u32>(ebx + 8) = 0;
    memory<u32>(ebx + 0xC) = 0;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 499280 STL_BitVector_DefaultConstruct_00499280
void enter_499280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = ecx;
    ecx = 0;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = ecx;
    memory<u32>(eax + 0x10) = ecx;
    c.esp = entry + 4; return;
}

// 4D29D0 STL_Vector_Tidy_004d29d0
void enter_4D29D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = arg1;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at4D29E5;
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0x4D29E2u);  // _free
at4D29E5:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word4;
    c.esp = entry + 8; return;
}

// 4D9E40 STL_TagDispatch_004d9e40
void enter_4D9E40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = arg2;
    edx = arg2;
    word4 = eax;
    word8 = ecx;
    ecx = arg1;
    enter(c, entry - 8, 0x4D49B0u, 0x4D9E53u);  // STL_inst_004d49b0
    c.esp = entry + 0xC; return;
}

// 4DCA30 STL_Vector_TidyDestroy_004dca30
void enter_4DCA30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at4DCA55;
    eax = word4;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    word10 = esi;
    enter(c, entry - 0x10, 0x4D49B0u, 0x4DCA49u);  // STL_inst_004d49b0
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0x4DCA52u);  // _free
at4DCA55:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// 504E30 STL_Vector_ThrowSubscript_00504e30
void enter_504E30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word4C = memory<u32>(entry - 0x4C), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC690A8u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word54 = 0x1Bu;
    word58 = 0xCEB66Cu;  // "invalid vector<T> subscript"
    ecx = entry - 0x50;
    word38 = 0xFu;
    word3C = 0;
    part<u8>(word4C, 0) = u8(0);
    enter(c, entry - 0x58, 0x408720u, 0x504E6Du);  // CharacterString_AssignCounted
    eax = entry - 0x50;
    word54 = eax;
    ecx = entry - 0x34;
    word4 = 0;
    enter(c, entry - 0x54, 0x411700u, 0x504E82u);  // NativeLegacyLogicError_Construct
    word54 = 0xD863A8u;
    ecx = entry - 0x34;
    word58 = ecx;
    word34 = 0xD6926Cu;
    enter(c, entry - 0x58, 0xBF6885u, 0x504E99u);
    x32::trap(c, 0x504E99u); return;
}

// 559610 STL_IntScalarTree_Clear_N18_00559610
void enter_559610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(ecx + 8);
    wordC = esi;
    esi = ecx + 4;
    ecx = memory<u32>(eax);
    word10 = eax;
    word14 = esi;
    word18 = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    ecx = esi;
    enter(c, entry - 0x20, 0x5572F0u, 0x55962Cu);  // STL_IntScalarTree_EraseRange_N18_005572F0
    ecx = memory<u32>(esi + 4);
    word10 = ecx;
    enter(c, entry - 0x10, 0xBF65ACu, 0x559635u);  // _free
    eax = 0;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

// 56B250 STL_CheckedEndpoint_0056b250
void enter_56B250(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    edx = memory<u32>(ecx + 4);
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = ecx;
    c.esp = entry + 8; return;
}

// 56B540 STL_WideSboString_DestroyAt4_0056b540
void enter_56B540(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x18) < 8) goto at56B555;
    eax = memory<u32>(esi + 4);
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0x56B552u);  // _free
at56B555:
    eax = 0;
    memory<u32>(esi + 0x18) = 7;
    memory<u32>(esi + 0x14) = eax;
    memory<u16>(esi + 4) = u16(u16(eax));
    esi = word4;
    c.esp = entry + 4; return;
}

// 56B5E0 STL_WideSboString_DestroyAtC_0056b5e0
void enter_56B5E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x20) < 8) goto at56B5F5;
    eax = memory<u32>(esi + 0xC);
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0x56B5F2u);  // _free
at56B5F5:
    eax = 0;
    memory<u32>(esi + 0x20) = 7;
    memory<u32>(esi + 0x1C) = eax;
    memory<u16>(esi + 0xC) = u16(u16(eax));
    esi = word4;
    c.esp = entry + 4; return;
}

// 570770 STL_WideSboString_DestroyAtC_00570770
void enter_570770(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = arg1;
    if (memory<u32>(esi + 0x20) < 8) goto at570787;
    eax = memory<u32>(esi + 0xC);
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0x570784u);  // _free
at570787:
    eax = 0;
    memory<u32>(esi + 0x20) = 7;
    memory<u32>(esi + 0x1C) = eax;
    memory<u16>(esi + 0xC) = u16(u16(eax));
    esi = word4;
    c.esp = entry + 8; return;
}

// 589A90 STL_Tree_Buynode_N1C_00589a90
void enter_589A90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = 0xC6FF51u;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    word20 = ebx;
    word24 = esi;
    word28 = edi;
    word14 = (entry - 0x28);
    word2C = 0x1Cu;
    enter(c, entry - 0x2C, 0xBF681Bu, 0x589AB8u);  // operator_new_00bf681b
    esi = eax;
    word18 = esi;
    word8 = 0;
    word1C = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(word8, 0) = u8(1);
    if (zero) goto at589AED;
    eax = arg5;
    ecx = arg4;
    edx = arg3;
    word2C = eax;
    eax = arg2;
    word30 = ecx;
    ecx = arg1;
    word34 = edx;
    word38 = eax;
    word3C = ecx;
    ecx = esi;
    enter(c, entry - 0x3C, 0x589480u, 0x589AEDu);  // TMPL_Rec1C_Construct_00589480
at589AED:
    ecx = word10;
    edi = word28;
    eax = esi;
    esi = word24;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word20;
    ebp = word4;
    c.esp = entry + 0x18; return;
}

// 58F420 STL_MissionScalarTree_Destroy_0058f420
void enter_58F420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(ecx + 8);
    wordC = esi;
    esi = ecx + 4;
    ecx = memory<u32>(eax);
    word10 = eax;
    word14 = esi;
    word18 = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    ecx = esi;
    enter(c, entry - 0x20, 0x58AD40u, 0x58F43Cu);  // STL_MissionScalarTree_EraseRange_0058ad40
    ecx = memory<u32>(esi + 4);
    word10 = ecx;
    enter(c, entry - 0x10, 0xBF65ACu, 0x58F445u);  // _free
    eax = 0;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

// 5EDAA0 STL_CheckedVectorIterator_005edaa0
void enter_5EDAA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    wordC = edi;
    edi = arg2;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = ecx;
    memory<u32>(esi) = 0;
    if (zero) goto at5EDAC1;
    if (memory<u32>(edi + 4) > ebx) goto at5EDAC1;
    if (ebx <= memory<u32>(edi + 8)) goto at5EDAC6;
at5EDAC1:
    enter(c, entry - 0xC, 0xBF6713u, 0x5EDAC6u);  // LIBCRT_unmatched_00bf6713
at5EDAC6:
    memory<u32>(esi) = edi;
    edi = wordC;
    memory<u32>(esi + 4) = ebx;
    eax = esi;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0xC; return;
}

// 60FA60 STL_HudScoreRowVector_TidyB
void enter_60FA60(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x60F9E0u); return; }  // STL_HudScoreRowVector_Tidy
}

// 613CC0 STL_VectorPair_Tidy_00613CC0
void enter_613CC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x2C);
    word8 = edi;
    edi = 0;
    if (eax == edi) goto at613CD6;
    wordC = eax;
    enter(c, entry - 0xC, 0xBF65ACu, 0x613CD3u);  // _free
at613CD6:
    memory<u32>(esi + 0x2C) = edi;
    memory<u32>(esi + 0x30) = edi;
    memory<u32>(esi + 0x34) = edi;
    eax = memory<u32>(esi + 0x1C);
    if (eax == edi) goto at613CEF;
    wordC = eax;
    enter(c, entry - 0xC, 0xBF65ACu, 0x613CECu);  // _free
at613CEF:
    memory<u32>(esi + 0x1C) = edi;
    memory<u32>(esi + 0x20) = edi;
    memory<u32>(esi + 0x24) = edi;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// 61D5B0 STL_SwapDword_0061d5b0
void enter_61D5B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ecx);
    word4 = esi;
    esi = memory<u32>(edx);
    memory<u32>(ecx) = esi;
    memory<u32>(edx) = eax;
    esi = word4;
    c.esp = entry + 4; return;
}

// 61DC90 STL_TreeLowerBoundInt_0061dc90
void enter_61DC90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = memory<u32>(ecx + 4);
    ecx = memory<u32>(eax + 4);
    if (memory<u8>(ecx + 0x1D) != 0) goto at61DCB6;
    edx = arg1;
    edx = memory<u32>(edx);
at61DCA2:
    if (s32(memory<u32>(ecx + 0xC)) >= s32(edx)) goto at61DCAC;
    ecx = memory<u32>(ecx + 8);
    goto at61DCB0;
at61DCAC:
    eax = ecx;
    ecx = memory<u32>(ecx);
at61DCB0:
    if (memory<u8>(ecx + 0x1D) == 0) goto at61DCA2;
at61DCB6:
    c.esp = entry + 8; return;
}

// 61E1A0 STL_AdjustHeapInt_0061e1a0
void enter_61E1A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    esi = arg1;
    eax = edx + edx + 2;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = edi;
    edi = edx;
    if (!less) goto at61E1CE;
    wordC = ebx;
at61E1B1:
    ebx = memory<u32>(ecx + eax * 4);
    if (s32(ebx) >= s32(memory<u32>(ecx + eax * 4 - 4))) goto at61E1BD;
    eax -= 1;
at61E1BD:
    ebx = memory<u32>(ecx + eax * 4);
    memory<u32>(ecx + edx * 4) = ebx;
    edx = eax;
    eax = eax + eax + 2;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at61E1B1;
    ebx = wordC;
at61E1CE:
    if (!zero) goto at61E1DA;
    eax = memory<u32>(ecx + esi * 4 - 4);
    memory<u32>(ecx + edx * 4) = eax;
    edx = esi - 1;
at61E1DA:
    eax = arg2;
    wordC = eax;
    word10 = edi;
    enter(c, entry - 0x10, 0x61D5C0u, 0x61E1E5u);  // STL_PushHeap_Int_0061D5C0
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// 625EC0 STL_Vector_TidyDestroy_00625EC0
void enter_625EC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto at625EC0;
at625A00:
    word4 = ebx;
    ebx = ecx;
    word8 = esi;
    esi = memory<u32>(ebx + 4);
    if (esi == 0) goto at625A2E;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    if (esi == edi) goto at625A21;
at625A13:
    ecx = esi;
    enter(c, entry - 0xC, 0x61F2C0u, 0x625A1Au);  // RewardsScoreRow_DestroyStrings
    esi += 0x60u;
    if (esi != edi) goto at625A13;
at625A21:
    eax = memory<u32>(ebx + 4);
    word10 = eax;
    enter(c, entry - 0x10, 0xBF65ACu, 0x625A2Au);  // _free
    edi = wordC;
at625A2E:
    esi = word8;
    memory<u32>(ebx + 4) = 0;
    memory<u32>(ebx + 8) = 0;
    memory<u32>(ebx + 0xC) = 0;
    ebx = word4;
    c.esp = entry + 4; return;
at625EC0:
    goto at625A00;
}

// 646170 STL_FillN_00646170
void enter_646170(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    eax = edx;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto at64618F;
    edx = arg1;
    word4 = esi;
    goto at646180;
at646180:
    esi = memory<u32>(edx);
    memory<u32>(ecx) = esi;
    eax -= 1;
    ecx += 4;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (!carry && !zero) goto at646180;
    esi = word4;
at64618F:
    c.esp = entry + 0xC; return;
}

// 647C90 STL_Vector_TidyDestroy_00647C90
void enter_647C90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto at647C90;
at647AD0:
    word4 = ebx;
    ebx = ecx;
    word8 = esi;
    esi = memory<u32>(ebx + 4);
    if (esi == 0) goto at647AFE;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    if (esi == edi) goto at647AF1;
at647AE3:
    ecx = esi;
    enter(c, entry - 0xC, 0x645FC0u, 0x647AEAu);  // NativeStringPair_DestroyStorage_00645FC0
    esi += 0x10u;
    if (esi != edi) goto at647AE3;
at647AF1:
    eax = memory<u32>(ebx + 4);
    word10 = eax;
    enter(c, entry - 0x10, 0xBF65ACu, 0x647AFAu);  // _free
    edi = wordC;
at647AFE:
    esi = word8;
    memory<u32>(ebx + 4) = 0;
    memory<u32>(ebx + 8) = 0;
    memory<u32>(ebx + 0xC) = 0;
    ebx = word4;
    c.esp = entry + 4; return;
at647C90:
    goto at647AD0;
}

// 657A70 STL_ConstructDword_00657a70
void enter_657A70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    if (eax == 0) goto at657A80;
    ecx = arg2;
    edx = memory<u32>(ecx);
    memory<u32>(eax) = edx;
at657A80:
    c.esp = entry + 0xC; return;
}

// 687A80 STL_allocator_allocate_00687a80
void enter_687A80(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    ecx = arg1;
    edx = 0;
    enter(c, entry, 0x6876D0u, 0x687A8Bu);
    c.esp = entry + 8; return;
}

// 6A6CE0 STL_StringVectorVector_Tidy_006a6ce0
void enter_6A6CE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = arg1;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at6A6D06;
    eax = arg1;
    edx = memory<u32>(esi + 8);
    word8 = eax;
    wordC = esi;
    enter(c, entry - 0xC, 0x55A3A0u, 0x6A6CFAu);  // STL_StringVectorRange_Destroy_0055A3A0
    ecx = memory<u32>(esi + 4);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0x6A6D03u);  // _free
at6A6D06:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6A7190 STL_StringVectorGroupRange_Destroy_Thunk_006a7190
void enter_6A7190(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = arg2;
    edx = arg2;
    word4 = eax;
    word8 = ecx;
    ecx = arg1;
    enter(c, entry - 8, 0x6A6EE0u, 0x6A71A3u);  // STL_StringVectorGroupRange_Destroy_006A6EE0
    c.esp = entry + 0xC; return;
}

// 6A7960 STL_StringVectorGroupVector_Tidy_006a7960
void enter_6A7960(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at6A7985;
    eax = word4;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    word10 = esi;
    enter(c, entry - 0x10, 0x6A6EE0u, 0x6A7979u);  // STL_StringVectorGroupRange_Destroy_006A6EE0
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0x6A7982u);  // _free
at6A7985:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// 717D50 STL_String_Tidy_00717d50
void enter_717D50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x38) < 0x10u) goto at717D66;
    eax = memory<u32>(esi + 0x24);
    wordC = eax;
    enter(c, entry - 0xC, 0xBF65ACu, 0x717D63u);  // _free
at717D66:
    ebx = 0;
    memory<u32>(esi + 0x38) = 0xFu;
    memory<u32>(esi + 0x34) = ebx;
    memory<u8>(esi + 0x24) = u8(u8(ebx));
    if (memory<u32>(esi + 0x18) < 0x10u) goto at717D87;
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0x717D84u);  // _free
at717D87:
    memory<u32>(esi + 0x14) = ebx;
    memory<u32>(esi + 0x18) = 0xFu;
    memory<u8>(esi + 4) = u8(u8(ebx));
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 725920 STL_Vector_Tidy_GeomMeshElement_00725920
void enter_725920(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x7256A0u); return; }  // STL_Vector_Tidy_GeomMeshElement_007256a0
}

// 752250 STL_inst_00752250
void enter_752250(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC87CA8u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = esi;
    esi = arg1;
    ecx = esi + 0xC;
    word4 = 0;
    enter(c, entry - 0x10, 0xA53210u, 0x75227Au);
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x10, 0xA53210u, 0x752289u);
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    esi = word10;
    c.esp = entry + 8; return;
}

// 752CA0 STL_inst_00752ca0
void enter_752CA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at752CC5;
    eax = word4;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    word10 = esi;
    enter(c, entry - 0x10, 0x752900u, 0x752CB9u);  // STL_inst_00752900
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0x752CC2u);  // _free
at752CC5:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// 753490 STL_inst_00753490
void enter_753490(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = esi;
    esi = ecx + 4;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at7534B6;
    eax = word4;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    word10 = esi;
    enter(c, entry - 0x10, 0x752900u, 0x7534AAu);  // STL_inst_00752900
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0x7534B3u);  // _free
at7534B6:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// 7C3200 STL_UninitCopy_007c3200
void enter_7C3200(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    ebx = arg1;
    if (ebx == arg2) goto at7C327D;
    ecx = arg3;
    word8 = ebp;
    wordC = esi;
    word10 = edi;
    esi = ecx + 0xC;
    edi = ebx + 0xC;
at7C3218:
    eax = memory<u32>(ebx);
    ebp = memory<u32>(ecx);
    if (ebp == eax) goto at7C324B;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ecx) = eax;
    if (zero) goto at7C3230;
    eax += 4;
    word14 = eax;
    enter(c, entry - 0x14, memory<u32>(0xCE221Cu), 0x7C3230u);
at7C3230:
    if (ebp == 0) goto at7C324B;
    eax = ebp + 4;
    word14 = eax;
    enter(c, entry - 0x14, memory<u32>(0xCE2220u), 0x7C323Eu);
    if (eax != 0) goto at7C324B;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x10, eax, 0x7C324Bu);
at7C324B:
    fpu.push(memory<float>(edi - 8));
    ecx = arg3;
    memory<float>(esi - 8) = float(fpu.pop());
    ecx += 0x10u;
    fpu.push(memory<float>(edi - 4));
    ebx += 0x10u;
    memory<float>(esi - 4) = float(fpu.pop());
    esi += 0x10u;
    fpu.push(memory<float>(edi));
    edi += 0x10u;
    { const u32 left = ebx, right = arg2, result = u32(left - right); zero = result == 0; }
    memory<float>(esi - 0x10) = float(fpu.pop());
    arg3 = ecx;
    if (!zero) goto at7C3218;
    edi = word10;
    esi = wordC;
    ebp = word8;
    eax = ecx;
    ebx = word4;
    c.esp = entry + 4; return;
at7C327D:
    eax = arg3;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 7FBB90 STL_ProfileBonusVector_Tidy_007fbb90
void enter_7FBB90(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x7FB340u); return; }  // ProfileBonusVector_DestroyStorage
}

// 846A10 STL_VectorShipyardStock_Tidy_00846A10
void enter_846A10(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x846850u); return; }  // STL_VectorShipyardStock_Tidy_00846850
}

// 846A20 STL_VectorShipyardHangars_Tidy_00846A20
void enter_846A20(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x8468A0u); return; }  // STL_VectorShipyardHangars_Tidy_008468A0
}

// 877E50 STL_Tree_Dec_00877E50
void enter_877E50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x8767A0u, 0x877E58u);  // STL_DamageableCrewTreeIterator_Decrement_008767A0
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// 8E65A0 STL_PowerupList36_Construct
void enter_8E65A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x8E5960u, 0x8E65A8u);  // STL_PowerupList36_AllocateHead
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = 0;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// 8E65C0 STL_PowerupList48_Construct
void enter_8E65C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x8E5980u, 0x8E65C8u);  // STL_PowerupList48_AllocateHead
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = 0;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// 8EA750 STL_PowerupRuntimeMap_Construct
void enter_8EA750(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x8E5CA0u, 0x8EA758u);  // STL_PowerupRuntimeMap_AllocateBlankNode
    memory<u32>(esi + 4) = eax;
    memory<u8>(eax + 0x29) = u8(1);
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 8) = eax;
    memory<u32>(esi + 8) = 0;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// 950900 STL_CheckedVectorIteratorAdd_00950900
void enter_950900(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = memory<u32>(ecx);
    { const u32 result = u32(esi); zero = result == 0; }
    word8 = edi;
    edi = memory<u32>(ecx + 4);
    if (!zero) goto at950910;
    enter(c, entry - 8, 0xBF6713u, 0x950910u);  // LIBCRT_unmatched_00bf6713
at950910:
    eax = arg2;
    edi = edi + eax * 4;
    if (edi > memory<u32>(esi + 8)) goto at950921;
    if (edi >= memory<u32>(esi + 4)) goto at950926;
at950921:
    enter(c, entry - 8, 0xBF6713u, 0x950926u);  // LIBCRT_unmatched_00bf6713
at950926:
    eax = arg1;
    memory<u32>(eax + 4) = edi;
    edi = word8;
    memory<u32>(eax) = esi;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// A90840 STL_FillN_Dword_00a90840
void enter_A90840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    eax = arg2;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    ecx = arg1;
    if (carry || zero) goto atA90860;
    edx = arg3;
    word4 = esi;
atA90851:
    esi = memory<u32>(edx);
    memory<u32>(ecx) = esi;
    eax -= 1;
    ecx += 4;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (!carry && !zero) goto atA90851;
    esi = word4;
atA90860:
    c.esp = entry + 4; return;
}

// AAF720 STL_Vector_TidyDestroy_00aaf720
void enter_AAF720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto atAAF745;
    eax = word4;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    word10 = esi;
    enter(c, entry - 0x10, 0xAAF0E0u, 0xAAF739u);  // STL_inst_00aaf0e0
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0xAAF742u);  // _free
atAAF745:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// AAF7A0 STL_Vector_TidyDestroy_00aaf7a0
void enter_AAF7A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto atAAF7C5;
    eax = word4;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    word10 = esi;
    enter(c, entry - 0x10, 0xAAF120u, 0xAAF7B9u);  // STL_inst_00aaf120
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF65ACu, 0xAAF7C2u);  // _free
atAAF7C5:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// ACAB10 STL_Fill_Record20FloatVector_00acab10
void enter_ACAB10(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = arg2;
    word8 = esi;
    esi = arg1;
    if (esi == ebp) goto atACAB3D;
    wordC = ebx;
    word10 = edi;
    edi = arg3;
    ebx = edi + 4;
atACAB27:
    fpu.push(memory<float>(edi));
    word14 = ebx;
    ecx = esi + 4;
    memory<float>(esi) = float(fpu.pop());
    enter(c, entry - 0x14, 0xACA7E0u, 0xACAB34u);
    esi += 0x14u;
    if (esi != ebp) goto atACAB27;
    edi = word10;
    ebx = wordC;
atACAB3D:
    esi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// B699B0 STL_NativeStringSort_PopHeapWrapper_00b699b0
void enter_B699B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ecx;
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    word14 = 0;
    esi = (entry - 0x1C);
    edi = edx - 8;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = ecx;
    word4 = (entry - 0x1C);
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto atB699F9;
    eax = memory<u32>(edi);
    word20 = 1;
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, 0x41DD40u, 0xB699E1u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB699F9;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    word20 = ecx;
    word24 = edx;
    word28 = eax;
    enter(c, entry - 0x28, 0xBF7680u, 0xB699F6u);  // _memcpy
atB699F9:
    word20 = edi;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x20, 0xB695E0u, 0xB69A03u);
    edi = word10;
    esi = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 8; return;
}

// BD9BD0 STL_Allocate28ByteElements
void enter_BD9BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    if (!carry && !zero) goto atBD9BEF;
    ecx = 0;
atBD9BD9:
    edx = ecx + ecx * 4;
    edx += edx;
    edx += edx;
    edx += edx;
    word14 = edx;
    enter(c, entry - 0x14, 0xBF681Bu, 0xBD9BE8u);  // operator_new_00bf681b
    c.esp = entry + 4; return;
atBD9BEF:
    eax |= 0xFFFFFFFFu;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    if (eax >= 0x28u) goto atBD9BD9;
    eax = entry - 0x10;
    word14 = eax;
    ecx = entry - 0xC;
    word10 = 0;
    enter(c, entry - 0x14, 0xBF6340u, 0xBD9C10u);  // exception
    word14 = 0xE03CC0u;
    ecx = entry - 0xC;
    word18 = ecx;
    wordC = 0xD6923Cu;
    enter(c, entry - 0x18, 0xBF6885u, 0xBD9C27u);
    x32::trap(c, 0xBD9C27u); return;
}

x32::Rep rows[] = {
    {0x004130A0, "lanef_plain", "STL_allocate_16B_004130A0", enter_4130A0},
    {0x0041C0B0, "lanef_plain", "STL_List_BuyNode_0041c0b0", enter_41C0B0},
    {0x0041E290, "lanef_plain", "STL_List_Tidy_0041e290", enter_41E290},
    {0x0041F230, "lanef_plain", "STL_List_Tidy_0041f230", enter_41F230},
    {0x0042B100, "lanef_plain", "STL_OperatorDelete_0042B100", enter_42B100},
    {0x00432440, "lanef_plain", "STL_NativeStringVector_Tidy_00432440", enter_432440},
    {0x0043BF60, "lanef_plain", "STL_Record10h_CopyConstruct", enter_43BF60},
    {0x0043C0B0, "lanef_plain", "STL_Record10hRange_CopyBackward", enter_43C0B0},
    {0x0043CFE0, "lanef_plain", "STL_Record10hRange_Fill", enter_43CFE0},
    {0x0043D110, "lanef_plain", "STL_Record10hRange_UninitializedCopy", enter_43D110},
    {0x0043D330, "lanef_plain", "STL_Record10hRange_UninitializedFillN", enter_43D330},
    {0x00446A50, "lanef_plain", "STL_Pod32Range_Copy_00446A50", enter_446A50},
    {0x0044ECE0, "lanef_plain", "STL_PanelSequenceSlotVector_Tidy", enter_44ECE0},
    {0x00499280, "lanef_plain", "STL_BitVector_DefaultConstruct_00499280", enter_499280},
    {0x004D29D0, "lanef_plain", "STL_Vector_Tidy_004d29d0", enter_4D29D0},
    {0x004D9E40, "lanef_plain", "STL_TagDispatch_004d9e40", enter_4D9E40},
    {0x004DCA30, "lanef_plain", "STL_Vector_TidyDestroy_004dca30", enter_4DCA30},
    {0x00504E30, "lanef_plain", "STL_Vector_ThrowSubscript_00504e30", enter_504E30},
    {0x00559610, "lanef_plain", "STL_IntScalarTree_Clear_N18_00559610", enter_559610},
    {0x0056B250, "lanef_plain", "STL_CheckedEndpoint_0056b250", enter_56B250},
    {0x0056B540, "lanef_plain", "STL_WideSboString_DestroyAt4_0056b540", enter_56B540},
    {0x0056B5E0, "lanef_plain", "STL_WideSboString_DestroyAtC_0056b5e0", enter_56B5E0},
    {0x00570770, "lanef_plain", "STL_WideSboString_DestroyAtC_00570770", enter_570770},
    {0x00589A90, "lanef_plain", "STL_Tree_Buynode_N1C_00589a90", enter_589A90},
    {0x0058F420, "lanef_plain", "STL_MissionScalarTree_Destroy_0058f420", enter_58F420},
    {0x005EDAA0, "lanef_plain", "STL_CheckedVectorIterator_005edaa0", enter_5EDAA0},
    {0x0060FA60, "lanef_plain", "STL_HudScoreRowVector_TidyB", enter_60FA60},
    {0x00613CC0, "lanef_plain", "STL_VectorPair_Tidy_00613CC0", enter_613CC0},
    {0x0061D5B0, "lanef_plain", "STL_SwapDword_0061d5b0", enter_61D5B0},
    {0x0061DC90, "lanef_plain", "STL_TreeLowerBoundInt_0061dc90", enter_61DC90},
    {0x0061E1A0, "lanef_plain", "STL_AdjustHeapInt_0061e1a0", enter_61E1A0},
    {0x00625EC0, "lanef_plain", "STL_Vector_TidyDestroy_00625EC0", enter_625EC0},
    {0x00646170, "lanef_plain", "STL_FillN_00646170", enter_646170},
    {0x00647C90, "lanef_plain", "STL_Vector_TidyDestroy_00647C90", enter_647C90},
    {0x00657A70, "lanef_plain", "STL_ConstructDword_00657a70", enter_657A70},
    {0x00687A80, "lanef_plain", "STL_allocator_allocate_00687a80", enter_687A80},
    {0x006A6CE0, "lanef_plain", "STL_StringVectorVector_Tidy_006a6ce0", enter_6A6CE0},
    {0x006A7190, "lanef_plain", "STL_StringVectorGroupRange_Destroy_Thunk_006a7190", enter_6A7190},
    {0x006A7960, "lanef_plain", "STL_StringVectorGroupVector_Tidy_006a7960", enter_6A7960},
    {0x00717D50, "lanef_plain", "STL_String_Tidy_00717d50", enter_717D50},
    {0x00725920, "lanef_plain", "STL_Vector_Tidy_GeomMeshElement_00725920", enter_725920},
    {0x00752250, "lanef_plain", "STL_inst_00752250", enter_752250},
    {0x00752CA0, "lanef_plain", "STL_inst_00752ca0", enter_752CA0},
    {0x00753490, "lanef_plain", "STL_inst_00753490", enter_753490},
    {0x007C3200, "lanef_plain", "STL_UninitCopy_007c3200", enter_7C3200},
    {0x007FBB90, "lanef_plain", "STL_ProfileBonusVector_Tidy_007fbb90", enter_7FBB90},
    {0x00846A10, "lanef_plain", "STL_VectorShipyardStock_Tidy_00846A10", enter_846A10},
    {0x00846A20, "lanef_plain", "STL_VectorShipyardHangars_Tidy_00846A20", enter_846A20},
    {0x00877E50, "lanef_plain", "STL_Tree_Dec_00877E50", enter_877E50},
    {0x008E65A0, "lanef_plain", "STL_PowerupList36_Construct", enter_8E65A0},
    {0x008E65C0, "lanef_plain", "STL_PowerupList48_Construct", enter_8E65C0},
    {0x008EA750, "lanef_plain", "STL_PowerupRuntimeMap_Construct", enter_8EA750},
    {0x00950900, "lanef_plain", "STL_CheckedVectorIteratorAdd_00950900", enter_950900},
    {0x00A90840, "lanef_plain", "STL_FillN_Dword_00a90840", enter_A90840},
    {0x00AAF720, "lanef_plain", "STL_Vector_TidyDestroy_00aaf720", enter_AAF720},
    {0x00AAF7A0, "lanef_plain", "STL_Vector_TidyDestroy_00aaf7a0", enter_AAF7A0},
    {0x00ACAB10, "lanef_plain", "STL_Fill_Record20FloatVector_00acab10", enter_ACAB10},
    {0x00B699B0, "lanef_plain", "STL_NativeStringSort_PopHeapWrapper_00b699b0", enter_B699B0},
    {0x00BD9BD0, "lanef_plain", "STL_Allocate28ByteElements", enter_BD9BD0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_stl
