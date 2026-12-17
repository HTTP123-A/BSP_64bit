// own/auto_lanef/lanec_fix.cpp - lane F 17.12: lane C rows whose typed text differs from the exe on the o4fs18 judge, in their plain form (autocpp/plain.py,
// written from the machine code). The typed lane C text is pinned off at these addresses (ADDR:lanec_*=0); module lanef_plain.
#include "own/auto/plain_support.h"

namespace game::lanef_plain_fix {
namespace {
using x32::Cpu;
// 403850 Dyn_Scene_LCPSolver2Task_vslot0
void enter_403850(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCC893Bu);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ecx);
    eax = 0xEAC8u;
    esp -= eax;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    eax = 0;
    esi = ecx;
    ecx = memory<u32>(esi + 8);
    push(c, edi);
    memory<u32>(esp + 0xEA7C) = eax;
    memory<u32>(esp + 0xEA80) = eax;
    memory<u32>(esp + 0x10) = ecx;
    memory<u32>(esp + 0xEA88) = eax;
    memory<u32>(esp + 0xEA84) = eax;
    memory<u32>(esp + 0xEAE4) = eax;
    ebx = memory<u32>(esi + 0xC);
    if (s32(ebx) > s32(memory<u32>(esi + 0x10))) goto at40390D;
    ebp = ebx + ebx * 2;
    ebp += ebp;
    ebp += ebp;
at4038B7:
    eax = memory<u32>(esi + 8);
    fpu.push(memory<float>(esi + 0x14));
    push(c, ecx);
    ecx = memory<u32>(eax + 0x44C);
    memory<float>(esp) = float(fpu.pop());
    ecx += ebp;
    push(c, ecx);
    edi = esp + 0x18;
    enter(c, esp, 0xC5C7A0u, 0x4038D3u);  // Dyn_LCPSolver_PreStepGroup
    eax = edi;
    enter(c, esp, 0xC5C710u, 0x4038DAu);  // Dyn_LCPSolver_SolveGroupConstraints
    ebx += 1;
    ebp += 0xCu;
    if (s32(ebx) <= s32(memory<u32>(esi + 0x10))) goto at4038B7;
    eax = memory<u32>(esp + 0xEA84);
    if (eax == 0) goto at4038F9;
    push(c, eax);
    enter(c, esp, 0xBF65ACu, 0x4038F6u);  // _free
    esp += 4;
at4038F9:
    eax = memory<u32>(esp + 0xEA7C);
    if (eax == 0) goto at40390D;
    push(c, eax);
    enter(c, esp, 0xBF6989u, 0x40390Au);  // _free_00bf6989
    esp += 4;
at40390D:
    ecx = memory<u32>(esp + 0xEADC);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 4313D0 Entity_SetName
void enter_4313D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    word8 = edi;
    edi = arg1;
    esi = ecx + 0x15C;
    if (esi == edi) goto at431404;
    eax = memory<u32>(edi);
    wordC = 1;
    word10 = eax;
    ecx = esi;
    enter(c, entry - 0x10, 0x41DD40u, 0x4313ECu);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at431404;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    wordC = ecx;
    word10 = edx;
    word14 = eax;
    enter(c, entry - 0x14, 0xBF7680u, 0x431401u);  // _memcpy
at431404:
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// 44C770 STL_NativeStringRange_Fill
void enter_44C770(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg2;
    word8 = esi;
    esi = arg1;
    if (esi == ebx) goto at44C7B3;
    wordC = edi;
    edi = arg3;
at44C783:
    if (esi == edi) goto at44C7AB;
    eax = memory<u32>(edi);
    word10 = 1;
    word14 = eax;
    ecx = esi;
    enter(c, entry - 0x14, 0x41DD40u, 0x44C793u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at44C7AB;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, 0xBF7680u, 0x44C7A8u);  // _memcpy
at44C7AB:
    esi += 8;
    if (esi != ebx) goto at44C783;
    edi = wordC;
at44C7B3:
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 923B80 Entity_SetPartyRace
void enter_923B80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    eax = memory<u32>(esp + 8);
    push(c, ebx);
    ebx = memory<u32>(esp + 8);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    esi = memory<u32>(edi + 0x48);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(edi + 0x54) = ebx;
    memory<u32>(edi + 0x58) = eax;
    if (zero) goto at923BC8;
    push(c, ebp);
    ebp = memory<u32>(esp + 0x1C);
at923B9F:
    edx = memory<u32>(esi);
    eax = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x5C);
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x923BACu);
    if (u8(eax) != 0) goto at923BC0;
    ecx = memory<u32>(esp + 0x18);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x2C);
    push(c, ebp);
    push(c, ecx);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, edx, 0x923BC0u);
at923BC0:
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at923B9F;
    ebp = pop(c);
at923BC8:
    push(c, ebx);
    edx = 6;
    ecx = edi;
    enter(c, esp, 0x696350u, 0x923BD5u);  // Observer_NotifySlot0C
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    c.esp = esp + 0x10; return;
}

// A61640 function_A61640
void enter_A61640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    edx = 1;
    esi = ecx;
    enter(c, entry - 4, 0xA6A5A0u, 0xA6164Du);  // luaL_checknumber
    fpu[0] = std::fabs(fpu[0]);
    ecx = esi;
    memory<double>(entry - 0xC) = fpu.pop();
    enter(c, entry - 0xC, 0xA679D0u, 0xA6165Cu);
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// A61AB0 function_A61AB0
void enter_A61AB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    edx = 1;
    esi = ecx;
    enter(c, entry - 4, 0xA6A5A0u, 0xA61ABDu);  // luaL_checknumber
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD57318u));
    ecx = esi;
    memory<double>(entry - 0xC) = fpu.pop();
    enter(c, entry - 0xC, 0xA679D0u, 0xA61AD0u);
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// BCF140 gen_codes__prov
void enter_BCF140(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word24 = esi;
    esi = entry - 0x1E;
    ecx = 0;
    eax = 1;
    edx -= esi;
atBCF151:
    esi = edx + eax * 2;
    setWord(esi, memory<u16>(entry + esi - 0x20));
    setWord(esi, u16(esi) + u16(ecx));
    setWord(esi, u16(esi) + u16(esi));
    ecx = u16(esi);
    memory<u16>(entry + eax * 2 - 0x20) = u16(u16(ecx));
    eax += 1;
    if (s32(eax) <= 15) goto atBCF151;
    esi = 0;
    if (s32(ebx) < 0) goto atBCF1B1;
    word28 = ebp;
atBCF176:
    edx = memory<u16>(edi + esi * 4 + 2);
    if (edx == 0) goto atBCF1A9;
    eax = memory<u16>(entry + edx * 2 - 0x20);
    ecx = u16(eax);
    eax += 1;
    memory<u16>(entry + edx * 2 - 0x20) = u16(u16(eax));
    eax = 0;
atBCF191:
    ebp = ecx;
    ebp &= 1;
    eax |= ebp;
    edx -= 1;
    ecx = ecx >> 1;
    eax += eax;
    if (s32(edx) > 0) goto atBCF191;
    eax = eax >> 1;
    memory<u16>(edi + esi * 4) = u16(u16(eax));
atBCF1A9:
    esi += 1;
    if (s32(esi) <= s32(ebx)) goto atBCF176;
    ebp = word28;
atBCF1B1:
    esi = word24;
    c.esp = entry + 4; return;
}

// C5A8B0 Dyn_SAPRadixBroadPhaseManager_vslot3
void enter_C5A8B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCC8506u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ecx);
    eax = 0x10A0u;
    esp -= eax;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    ebx = memory<u32>(edi + 8);
    eax = 0;
    { const u32 left = ebx, right = 4, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x24) = ebx;
    if (less) goto atC5A9AD;
    esi = ebx - 3;
atC5A8F1:
    ecx = memory<u32>(edi + 4);
    ebp = memory<u32>(ecx + eax * 8 + 4);
    edx = memory<u32>(edi + 0x28);
    fpu.push(memory<float>(ebp + edx * 4 + 4));
    ecx = ecx + eax * 8;
    memory<float>(ecx) = float(fpu.pop());
    edx = memory<u32>(ecx);
    ebp = edx;
    ebp = ebp >> 31;
    ebp = ~ebp;
    ebp += 1;
    ebp |= 0x80000000u;
    ebp ^= edx;
    memory<u32>(ecx) = ebp;
    ecx = memory<u32>(edi + 4);
    ebp = memory<u32>(ecx + eax * 8 + 0xC);
    edx = memory<u32>(edi + 0x28);
    fpu.push(memory<float>(ebp + edx * 4 + 4));
    ecx = ecx + eax * 8;
    memory<float>(ecx + 8) = float(fpu.pop());
    edx = memory<u32>(ecx + 8);
    ebp = edx;
    ebp = ebp >> 31;
    ebp = ~ebp;
    ebp += 1;
    ebp |= 0x80000000u;
    ebp ^= edx;
    memory<u32>(ecx + 8) = ebp;
    ecx = memory<u32>(edi + 4);
    ebp = memory<u32>(ecx + eax * 8 + 0x14);
    edx = memory<u32>(edi + 0x28);
    fpu.push(memory<float>(ebp + edx * 4 + 4));
    eax += 4;
    memory<float>(ecx + eax * 8 - 0x10) = float(fpu.pop());
    edx = memory<u32>(ecx + eax * 8 - 0x10);
    ebp = edx;
    ebp = ebp >> 31;
    ebp = ~ebp;
    ebp += 1;
    ebp |= 0x80000000u;
    ebp ^= edx;
    memory<u32>(ecx + eax * 8 - 0x10) = ebp;
    ecx = memory<u32>(edi + 4);
    ebp = memory<u32>(ecx + eax * 8 - 4);
    edx = memory<u32>(edi + 0x28);
    { const u32 bits = memory<u32>(ebp + edx * 4 + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + eax * 8 - 8) = x0.u[0];
    edx = memory<u32>(ecx + eax * 8 - 8);
    ebp = edx;
    ebp = ebp >> 31;
    ebp = ~ebp;
    ebp += 1;
    ebp |= 0x80000000u;
    ebp ^= edx;
    { const u32 left = eax, right = esi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ecx + eax * 8 - 8) = ebp;
    if (less) goto atC5A8F1;
atC5A9AD:
    if (s32(eax) >= s32(ebx)) goto atC5A9E5;
atC5A9B1:
    ecx = memory<u32>(edi + 4);
    esi = memory<u32>(ecx + eax * 8 + 4);
    edx = memory<u32>(edi + 0x28);
    { const u32 bits = memory<u32>(esi + edx * 4 + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + eax * 8) = x0.u[0];
    edx = memory<u32>(ecx + eax * 8);
    esi = edx;
    esi = esi >> 31;
    esi = ~esi;
    esi += 1;
    esi |= 0x80000000u;
    esi ^= edx;
    memory<u32>(ecx + eax * 8) = esi;
    eax += 1;
    if (s32(eax) < s32(ebx)) goto atC5A9B1;
atC5A9E5:
    if (ebx <= memory<u32>(edi + 0x14)) goto atC5AA3E;
    if (ebx <= memory<u32>(edi + 0x18)) goto atC5AA3E;
    eax = ebx * 8;
    push(c, eax);
    memory<u32>(edi + 0x18) = ebx;
    enter(c, esp, 0xBF55BEu, 0xC5A9FFu);  // operator_new
    esi = eax;
    eax = 0;
    esp += 4;
    if (memory<u32>(edi + 0x14) <= eax) goto atC5AA2B;
    ecx = esi;
atC5AA0D:
    if (ecx == 0) goto atC5AA20;
    edx = memory<u32>(edi + 0x10);
    ebp = memory<u32>(edx + eax * 8);
    memory<u32>(ecx) = ebp;
    edx = memory<u32>(edx + eax * 8 + 4);
    memory<u32>(ecx + 4) = edx;
atC5AA20:
    eax += 1;
    ecx += 8;
    if (eax < memory<u32>(edi + 0x14)) goto atC5AA0D;
atC5AA2B:
    eax = memory<u32>(edi + 0x10);
    if (eax == 0) goto atC5AA3B;
    push(c, eax);
    enter(c, esp, 0xBF6989u, 0xC5AA38u);  // _free_00bf6989
    esp += 4;
atC5AA3B:
    memory<u32>(edi + 0x10) = esi;
atC5AA3E:
    eax = memory<u32>(0x109E9F8u);
    ebp = eax + 0x30;
    memory<u32>(edi + 0x14) = ebx;
    if (memory<u32>(ebp) != 0) goto atC5AA66;
    esi = memory<u32>(eax + 4);
    push(c, 9);
    push(c, 0xD79C80u);  // "SAPSort"
    enter(c, esp, 0xC50390u, 0xC5AA5Eu);  // Dyn_ProfileNode_AppendChild_00C50390
    memory<u32>(ebp) = eax;
    eax = memory<u32>(0x109E9F8u);
atC5AA66:
    ebp = memory<u32>(ebp);
    ecx = memory<u32>(eax + 4);
    memory<u32>(ebp) = ecx;
    memory<u32>(eax + 4) = ebp;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    esi = memory<u32>(edi + 4);
    push(c, 0x1000u);
    memory<u32>(esp + 0x54) = eax;
    memory<u32>(esp + 0x58) = edx;
    edx = memory<u32>(edi + 0x10);
    eax = esp + 0xB4;
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0x24) = edx;
    enter(c, esp, 0xBF79F0u, 0xC5AA9Au);  // _memset
    esp += 0xCu;
    ecx = 0;
    if (s32(ebx) <= 0) goto atC5AB0E;
atC5AAA3:
    eax = memory<u32>(esi + ecx * 8);
    edx = eax;
    edx &= 0xFFu;
    edx = edx << 4;
    memory<u32>(esp + edx + 0xB0) += 1;
    edx = esp + edx + 0xB0;
    edx = high(eax);
    edx = edx << 4;
    memory<u32>(esp + edx + 0xB4) += 1;
    edx = esp + edx + 0xB4;
    edx = eax;
    edx = edx >> 16;
    edx &= 0xFFu;
    eax = eax >> 24;
    edx = edx << 4;
    memory<u32>(esp + edx + 0xB8) += 1;
    eax = eax << 4;
    memory<u32>(esp + eax + 0xBC) += 1;
    edx = esp + edx + 0xB8;
    eax = esp + eax + 0xBC;
    ecx += 1;
    if (s32(ecx) < s32(ebx)) goto atC5AAA3;
atC5AB0E:
    ecx = 0;
    ebx = 0;
    memory<u32>(esp + 0x20) = ecx;
    memory<u32>(esp + 0x28) = ecx;
    eax = esp + 0xB4;
    memory<u32>(esp + 0x14) = 0x100u;
    goto atC5AB34;
atC5AB30:
    ebx = memory<u32>(esp + 0x1C);
atC5AB34:
    edx = memory<u32>(eax - 4);
    memory<u32>(eax - 4) = ecx;
    ecx += edx;
    edx = memory<u32>(eax);
    memory<u32>(eax) = ebx;
    ebx += edx;
    edx = memory<u32>(eax + 4);
    memory<u32>(esp + 0x1C) = ebx;
    ebx = memory<u32>(esp + 0x20);
    memory<u32>(eax + 4) = ebx;
    ebx += edx;
    edx = memory<u32>(eax + 8);
    memory<u32>(esp + 0x20) = ebx;
    ebx = memory<u32>(esp + 0x28);
    memory<u32>(eax + 8) = ebx;
    ebx += edx;
    eax += 0x10u;
    { const u32 left = memory<u32>(esp + 0x14), right = 1, result = u32(left - right); memory<u32>(esp + 0x14) = result; zero = result == 0; }
    memory<u32>(esp + 0x28) = ebx;
    if (!zero) goto atC5AB30;
    ebx = memory<u32>(esp + 0x24);
    if (s32(ebx) <= 0) goto atC5ABB4;
    eax = esi;
    memory<u32>(esp + 0x14) = ebx;
    edi = edi;
atC5AB80:
    ecx = memory<u8>(eax);
    ecx = ecx << 4;
    edx = esp + ecx + 0xB0;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    ebx = memory<u32>(eax);
    edx = memory<u32>(esp + 0x18);
    memory<u32>(edx + ecx * 8) = ebx;
    ebx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = memory<u32>(esp + 0x14), right = 1, result = u32(left - right); memory<u32>(esp + 0x14) = result; zero = result == 0; }
    memory<u32>(edx + ecx * 8 + 4) = ebx;
    if (!zero) goto atC5AB80;
    ebx = memory<u32>(esp + 0x24);
    goto atC5ABB8;
atC5ABB4:
    edx = memory<u32>(esp + 0x18);
atC5ABB8:
    if (s32(ebx) <= 0) goto atC5AC80;
    eax = edx;
    memory<u32>(esp + 0x14) = ebx;
    goto atC5ABD0;
atC5ABD0:
    ecx = memory<u8>(eax + 1);
    ecx = ecx << 4;
    edx = esp + ecx + 0xB4;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(esi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = memory<u32>(esp + 0x14), right = 1, result = u32(left - right); memory<u32>(esp + 0x14) = result; zero = result == 0; }
    memory<u32>(esi + ecx * 8 + 4) = edx;
    if (!zero) goto atC5ABD0;
    ebx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    edx = memory<u32>(esp + 0x18);
    if (less || zero) goto atC5AC80;
    ecx = esi;
    memory<u32>(esp + 0x14) = ebx;
atC5AC0D:
    eax = memory<u32>(ecx);
    eax = eax >> 16;
    eax &= 0xFFu;
    eax = eax << 4;
    edx = esp + eax + 0xB8;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    ebx = memory<u32>(ecx);
    edx = memory<u32>(esp + 0x18);
    memory<u32>(edx + eax * 8) = ebx;
    ebx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = memory<u32>(esp + 0x14), right = 1, result = u32(left - right); memory<u32>(esp + 0x14) = result; zero = result == 0; }
    memory<u32>(edx + eax * 8 + 4) = ebx;
    if (!zero) goto atC5AC0D;
    ebx = memory<u32>(esp + 0x24);
    if (s32(ebx) <= 0) goto atC5AC80;
    eax = edx;
    memory<u32>(esp + 0x14) = ebx;
atC5AC50:
    ecx = memory<u32>(eax);
    ecx = ecx >> 24;
    ecx = ecx << 4;
    edx = esp + ecx + 0xBC;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(esi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = memory<u32>(esp + 0x14), right = 1, result = u32(left - right); memory<u32>(esp + 0x14) = result; zero = result == 0; }
    memory<u32>(esi + ecx * 8 + 4) = edx;
    if (!zero) goto atC5AC50;
    ebx = memory<u32>(esp + 0x24);
atC5AC80:
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    { const u32 left = eax, right = memory<u32>(esp + 0x50), result = u32(left - right); eax = result; carry = left < right; }
    edx = edx - memory<u32>(esp + 0x54) - u32(carry);
    { const u32 left = memory<u32>(ebp + 0x38), right = eax, result = u32(left + right); memory<u32>(ebp + 0x38) = result; carry = result < left; }
    memory<u32>(ebp + 0x30) = eax;
    eax = memory<u32>(0x109E9F8u);
    memory<u32>(ebp + 0x3C) = memory<u32>(ebp + 0x3C) + edx + u32(carry);
    memory<u32>(ebp + 0x34) = edx;
    memory<u32>(ebp + 0x40) += 1;
    ecx = memory<u32>(eax + 4);
    esi = memory<u32>(ecx);
    ebp = eax + 0x34;
    memory<u32>(eax + 4) = esi;
    if (memory<u32>(ebp) != 0) goto atC5ACC4;
    push(c, 0xAu);
    push(c, 0xD79C88u);  // "SAPSweep"
    enter(c, esp, 0xC50390u, 0xC5ACBCu);  // Dyn_ProfileNode_AppendChild_00C50390
    memory<u32>(ebp) = eax;
    eax = memory<u32>(0x109E9F8u);
atC5ACC4:
    ebp = memory<u32>(ebp);
    edx = memory<u32>(eax + 4);
    memory<u32>(ebp) = edx;
    memory<u32>(esp + 0x90) = ebp;
    memory<u32>(eax + 4) = ebp;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    memory<u32>(esp + 0x84) = edx;
    memory<u32>(esp + 0x80) = eax;
    ebp = 0;
    memory<u32>(esp + 0x10BC) = ebp;
    if (memory<u32>(edi + 0x20) == ebp) goto atC5ACF8;
    memory<u32>(edi + 0x20) = ebp;
atC5ACF8:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    x0 = {};
    memory<u32>(esp + 0x44) = x0.u[0];
    memory<u32>(esp + 0x48) = x0.u[0];
    memory<u32>(esp + 0x4C) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u32>(esp + 0x40) = x0.u[0];
    memory<u32>(esp + 0x28) = ebp;
    if (less || zero) goto atC5B0C4;
    eax = memory<u32>(0x109E9F8u);
atC5AD30:
    { const u32 left = memory<u32>(eax + 0x38), right = 0, result = u32(left - right); zero = result == 0; }
    ebx = eax + 0x38;
    if (!zero) goto atC5AD4F;
    esi = memory<u32>(eax + 4);
    push(c, 0xBu);
    push(c, 0xD79C94u);  // "SAPObjectNum"
    enter(c, esp, 0xC50390u, 0xC5AD48u);  // Dyn_ProfileNode_AppendChild_00C50390
    memory<u32>(ebx) = eax;
    eax = memory<u32>(0x109E9F8u);
atC5AD4F:
    ecx = memory<u32>(ebx);
    edx = memory<u32>(eax + 4);
    memory<u32>(ecx) = edx;
    memory<u32>(esp + 0x78) = ecx;
    memory<u32>(eax + 4) = ecx;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    memory<u32>(esp + 0x6C) = edx;
    memory<u32>(esp + 0x68) = eax;
    memory<u8>(esp + 0x10BC) = u8(1);
    eax = memory<u32>(edi + 4);
    eax = memory<u32>(eax + ebp * 8 + 4);
    memory<u16>(eax + 0x20) = u16(u16(ebp));
    eax = memory<u32>(edi + 4);
    ebx = memory<u32>(eax + ebp * 8 + 4);
    fpu.push(memory<float>(ebx + 4));
    ebx += 4;
    fpu[0] = fpu.add(fpu[0], memory<float>(ebx + 0xC));
    ebp += 1;
    { const u32 left = ebp, right = memory<u32>(esp + 0x24), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x18) = ebp;
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebx + 4));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebx + 8));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<double>(0xD7A280u));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<u32>(esp + 0x20) = ebp;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x38));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x40) = float(fpu.pop());
    if (!less) goto atC5B083;
    edx = memory<u32>(0x109E9F8u);
atC5AE30:
    esi = memory<u32>(esp + 0x18);
    eax = memory<u32>(edi + 4);
    eax = memory<u32>(eax + esi * 8 + 4);
    esi = memory<u32>(edi + 0x28);
    fpu.push(memory<float>(ebx + esi * 4 + 0xC));
    eax += 4;
    fpu.push(memory<float>(eax + esi * 4));
    memory<u32>(esp + 0x1C) = eax;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC5B083;
    { const u32 left = memory<u32>(edx + 0x3C), right = 0, result = u32(left - right); zero = result == 0; }
    ebp = edx + 0x3C;
    if (!zero) goto atC5AE77;
    esi = memory<u32>(edx + 4);
    push(c, 0xCu);
    push(c, 0xD79CA4u);  // "SAPPossiblePairNum"
    enter(c, esp, 0xC50390u, 0xC5AE6Eu);  // Dyn_ProfileNode_AppendChild_00C50390
    edx = memory<u32>(0x109E9F8u);
    memory<u32>(ebp) = eax;
atC5AE77:
    ebp = memory<u32>(ebp);
    ecx = memory<u32>(edx + 4);
    memory<u32>(ebp) = ecx;
    memory<u32>(esp + 0x60) = ebp;
    memory<u32>(edx + 4) = ebp;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    ecx = eax;
    memory<u32>(esp + 0x54) = edx;
    memory<u32>(esp + 0x50) = ecx;
    edx = memory<u32>(esp + 0x1C);
    memory<u8>(esp + 0x10BC) = u8(2);
    fpu.push(memory<float>(ebx + 0xC));
    fpu.push(memory<float>(edx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC5B03C;
    fpu.push(memory<float>(ebx + 0x10));
    fpu.push(memory<float>(edx + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC5B03C;
    fpu.push(memory<float>(ebx + 0x14));
    fpu.push(memory<float>(edx + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC5B03C;
    fpu.push(memory<float>(edx + 0xC));
    fpu.push(memory<float>(ebx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC5B03C;
    fpu.push(memory<float>(edx + 0x10));
    fpu.push(memory<float>(ebx + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC5B03C;
    fpu.push(memory<float>(edx + 0x14));
    fpu.push(memory<float>(ebx + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC5B03C;
    eax = memory<u32>(0x109E9F8u);
    { const u32 left = memory<u32>(eax + 0x40), right = 0, result = u32(left - right); zero = result == 0; }
    ecx = eax + 0x40;
    memory<u32>(esp + 0x14) = ecx;
    if (!zero) goto atC5AF2B;
    esi = memory<u32>(eax + 4);
    push(c, 0xDu);
    push(c, 0xD79CB8u);  // "SAPPairNum"
    enter(c, esp, 0xC50390u, 0xC5AF1Eu);  // Dyn_ProfileNode_AppendChild_00C50390
    edx = memory<u32>(esp + 0x14);
    memory<u32>(edx) = eax;
    eax = memory<u32>(0x109E9F8u);
    ecx = edx;
atC5AF2B:
    esi = memory<u32>(ecx);
    ecx = memory<u32>(eax + 4);
    memory<u32>(esi) = ecx;
    memory<u32>(esp + 0xA8) = esi;
    memory<u32>(eax + 4) = esi;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    memory<u32>(esp + 0x9C) = edx;
    memory<u32>(esp + 0x98) = eax;
    edx = memory<u32>(esp + 0x18);
    ecx = memory<u32>(esp + 0x28);
    memory<u8>(esp + 0x10BC) = u8(3);
    eax = memory<u32>(edi + 4);
    edx = memory<u32>(eax + edx * 8 + 4);
    eax = memory<u32>(eax + ecx * 8 + 4);
    if (eax >= edx) goto atC5AF75;
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x30) = edx;
    goto atC5AF7D;
atC5AF75:
    memory<u32>(esp + 0x30) = eax;
    memory<u32>(esp + 0x2C) = edx;
atC5AF7D:
    eax = memory<u32>(edi + 0x24);
    if (memory<u32>(edi + 0x20) != eax) goto atC5AFED;
    eax = eax + eax + 2;
    edx = eax * 8;
    push(c, edx);
    memory<u32>(edi + 0x24) = eax;
    enter(c, esp, 0xBF55BEu, 0xC5AF99u);  // operator_new
    memory<u32>(esp + 0x18) = eax;
    eax = 0;
    esp += 4;
    if (memory<u32>(edi + 0x20) <= eax) goto atC5AFD6;
    ecx = memory<u32>(esp + 0x14);
    goto atC5AFB0;
atC5AFB0:
    if (ecx == 0) goto atC5AFCB;
    edx = memory<u32>(edi + 0x1C);
    memory<u32>(esp + 0x1C) = edx;
    edx = memory<u32>(edx + eax * 8);
    memory<u32>(ecx) = edx;
    edx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(edx + eax * 8 + 4);
    memory<u32>(ecx + 4) = edx;
atC5AFCB:
    eax += 1;
    ecx += 8;
    if (eax < memory<u32>(edi + 0x20)) goto atC5AFB0;
atC5AFD6:
    eax = memory<u32>(edi + 0x1C);
    if (eax == 0) goto atC5AFE6;
    push(c, eax);
    enter(c, esp, 0xBF6989u, 0xC5AFE3u);  // _free_00bf6989
    esp += 4;
atC5AFE6:
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0x1C) = eax;
atC5AFED:
    ecx = memory<u32>(edi + 0x20);
    edx = memory<u32>(edi + 0x1C);
    eax = edx + ecx * 8;
    if (eax == 0) goto atC5B007;
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x30);
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = edx;
atC5B007:
    memory<u32>(edi + 0x20) += 1;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    { const u32 left = eax, right = memory<u32>(esp + 0x98), result = u32(left - right); eax = result; carry = left < right; }
    edx = edx - memory<u32>(esp + 0x9C) - u32(carry);
    { const u32 left = memory<u32>(esi + 0x38), right = eax, result = u32(left + right); memory<u32>(esi + 0x38) = result; carry = result < left; }
    memory<u32>(esi + 0x30) = eax;
    eax = memory<u32>(0x109E9F8u);
    memory<u32>(esi + 0x3C) = memory<u32>(esi + 0x3C) + edx + u32(carry);
    memory<u32>(esi + 0x34) = edx;
    memory<u32>(esi + 0x40) += 1;
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = memory<u32>(esp + 0x50);
    memory<u32>(eax + 4) = edx;
atC5B03C:
    memory<u8>(esp + 0x10BC) = u8(1);
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    { const u32 left = eax, right = ecx, result = u32(left - right); eax = result; carry = left < right; }
    edx = edx - memory<u32>(esp + 0x54) - u32(carry);
    { const u32 left = memory<u32>(ebp + 0x38), right = eax, result = u32(left + right); memory<u32>(ebp + 0x38) = result; carry = result < left; }
    memory<u32>(ebp + 0x30) = eax;
    memory<u32>(ebp + 0x34) = edx;
    memory<u32>(ebp + 0x3C) = memory<u32>(ebp + 0x3C) + edx + u32(carry);
    memory<u32>(ebp + 0x40) += 1;
    edx = memory<u32>(0x109E9F8u);
    eax = memory<u32>(edx + 4);
    ecx = memory<u32>(eax);
    eax = memory<u32>(esp + 0x18);
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esp + 0x24), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(edx + 4) = ecx;
    ecx = memory<u32>(esp + 0x78);
    memory<u32>(esp + 0x18) = eax;
    if (less) goto atC5AE30;
atC5B083:
    memory<u8>(esp + 0x10BC) = u8(0);
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    { const u32 left = eax, right = memory<u32>(esp + 0x68), result = u32(left - right); eax = result; carry = left < right; }
    ebp = memory<u32>(esp + 0x20);
    edx = edx - memory<u32>(esp + 0x6C) - u32(carry);
    { const u32 left = memory<u32>(ecx + 0x38), right = eax, result = u32(left + right); memory<u32>(ecx + 0x38) = result; carry = result < left; }
    memory<u32>(ecx + 0x30) = eax;
    eax = memory<u32>(0x109E9F8u);
    memory<u32>(ecx + 0x3C) = memory<u32>(ecx + 0x3C) + edx + u32(carry);
    memory<u32>(ecx + 0x34) = edx;
    memory<u32>(ecx + 0x40) += 1;
    { const u32 left = ebp, right = memory<u32>(esp + 0x24), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    edx = memory<u32>(eax + 4);
    ecx = memory<u32>(edx);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x28) = ebp;
    if (less) goto atC5AD30;
atC5B0C4:
    fpu.push(memory<float>(esp + 0x44));
    memory<u32>(edi + 0x28) = 0;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x38), fpu[0]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x3C), fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x40), fpu[0]);
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(esp + 0x30));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC5B110;
    memory<u32>(edi + 0x28) = 1;
atC5B110:
    fpu.push(memory<float>(esp + 0x34));
    edx = memory<u32>(edi + 0x28);
    fpu.push(memory<float>(esp + edx * 4 + 0x2C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC5B12A;
    memory<u32>(edi + 0x28) = 2;
atC5B12A:
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    { const u32 left = eax, right = memory<u32>(esp + 0x80), result = u32(left - right); eax = result; carry = left < right; }
    edi = pop(c);
    edx = edx - memory<u32>(esp + 0x80) - u32(carry);
    ecx = eax;
    eax = memory<u32>(esp + 0x8C);
    { const u32 left = memory<u32>(eax + 0x38), right = ecx, result = u32(left + right); memory<u32>(eax + 0x38) = result; carry = result < left; }
    memory<u32>(eax + 0x30) = ecx;
    memory<u32>(eax + 0x34) = edx;
    memory<u32>(eax + 0x3C) = memory<u32>(eax + 0x3C) + edx + u32(carry);
    memory<u32>(eax + 0x40) += 1;
    eax = memory<u32>(0x109E9F8u);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = memory<u32>(esp + 0x10B0);
    memory<u32>(eax + 4) = edx;
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x00403850, "lanef_plain", "Dyn_Scene_LCPSolver2Task_vslot0", enter_403850},
    {0x004313D0, "lanef_plain", "Entity_SetName", enter_4313D0},
    {0x0044C770, "lanef_plain", "STL_NativeStringRange_Fill", enter_44C770},
    {0x00923B80, "lanef_plain", "Entity_SetPartyRace", enter_923B80},
    {0x00A61640, "lanef_plain", "function_A61640", enter_A61640},
    {0x00A61AB0, "lanef_plain", "function_A61AB0", enter_A61AB0},
    {0x00BCF140, "lanef_plain", "gen_codes__prov", enter_BCF140},
    {0x00C5A8B0, "lanef_plain", "Dyn_SAPRadixBroadPhaseManager_vslot3", enter_C5A8B0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_fix
