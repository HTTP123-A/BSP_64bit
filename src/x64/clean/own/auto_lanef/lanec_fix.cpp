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

// 42A0E0 STL_Pod10Vector_InsertN
void enter_42A0E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = 0xC5EAD0u;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    eax = arg4;
    edx = memory<u32>(eax + 4);
    word24 = ebx;
    word28 = esi;
    esi = ecx;
    ecx = memory<u32>(eax);
    setWord(eax, memory<u16>(eax + 8));
    word20 = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word2C = edi;
    word14 = (entry - 0x2C);
    word1C = edx;
    part<u16>(word18, 0) = u16(u16(eax));
    if (!zero) goto at42A124;
    ebx = 0;
    goto at42A13A;
at42A124:
    edx = memory<u32>(esi + 0xC);
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    ebx = edx;
    ebx = ebx >> 31;
    ebx += edx;
at42A13A:
    edi = arg3;
    if (edi == 0) goto at42A368;
    if (ecx != 0) goto at42A14D;
    eax = 0;
    goto at42A163;
at42A14D:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at42A163:
    edx = 0x19999999u;
    edx -= eax;
    if (edx >= edi) goto at42A173;
    enter(c, entry - 0x2C, 0x42A000u, 0x42A173u);
at42A173:
    if (ecx != 0) goto at42A17B;
    eax = 0;
    goto at42A191;
at42A17B:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at42A191:
    eax += edi;
    if (ebx >= eax) goto at42A2A1;
    eax = ebx;
    eax = eax >> 1;
    edx = 0x19999999u;
    edx -= eax;
    if (edx >= ebx) goto at42A1AE;
    ebx = 0;
    goto at42A1B0;
at42A1AE:
    ebx += eax;
at42A1B0:
    if (ecx != 0) goto at42A1B8;
    eax = 0;
    goto at42A1CE;
at42A1B8:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at42A1CE:
    eax += edi;
    if (ebx >= eax) goto at42A1DF;
    ecx = esi;
    enter(c, entry - 0x2C, 0x429340u, 0x42A1DBu);
    ebx = eax;
    ebx += edi;
at42A1DF:
    edx = 0;
    ecx = ebx;
    enter(c, entry - 0x2C, 0x429390u, 0x42A1E8u);
    ecx = memory<u32>(esi + 4);
    part<u8>(arg3, 0) = u8(0);
    edx = arg3;
    word30 = edx;
    arg4 = eax;
    edx = arg4;
    word34 = edx;
    edx = arg2;
    word38 = esi;
    word3C = eax;
    word8 = 0;
    enter(c, entry - 0x3C, 0x4299D0u, 0x42A20Bu);  // STL_Pod10Range_UninitializedCopy_004299D0
    ecx = entry - 0x20;
    word30 = ecx;
    word34 = edi;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, 0x429EB0u, 0x42A218u);
    edx = memory<u32>(esi + 8);
    part<u8>(arg3, 0) = u8(0);
    ecx = arg3;
    word30 = ecx;
    ecx = arg4;
    word34 = ecx;
    ecx = arg2;
    word38 = esi;
    word3C = eax;
    enter(c, entry - 0x3C, 0x4299D0u, 0x42A231u);  // STL_Pod10Range_UninitializedCopy_004299D0
    ecx = memory<u32>(esi + 4);
    if (ecx != 0) goto at42A23C;
    eax = 0;
    goto at42A252;
at42A23C:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at42A252:
    edi += eax;
    if (ecx == 0) goto at42A261;
    word30 = ecx;
    enter(c, entry - 0x30, 0xBF65ACu, 0x42A25Eu);  // _free
at42A261:
    eax = arg4;
    edx = ebx + ebx * 4;
    ecx = eax + edx * 2;
    edx = edi + edi * 4;
    memory<u32>(esi + 0xC) = ecx;
    ecx = eax + edx * 2;
    memory<u32>(esi + 8) = ecx;
    memory<u32>(esi + 4) = eax;
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 0x14; return;
at42A2A1:
    ecx = memory<u32>(esi + 8);
    ebx = arg2;
    edx = ecx;
    edx -= ebx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    { const u32 left = eax, right = edi, result = u32(left - right); carry = left < right; }
    arg4 = ecx;
    if (!carry) goto at42A331;
    eax = edi + edi * 4;
    eax += eax;
    arg4 = eax;
    eax += ebx;
    word30 = eax;
    word34 = ecx;
    word38 = ebx;
    ecx = esi;
    enter(c, entry - 0x38, 0x429FA0u, 0x42A2D7u);
    ecx = memory<u32>(esi + 8);
    edx = entry - 0x20;
    word30 = edx;
    edx = ecx;
    edx -= ebx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edi -= eax;
    word34 = edi;
    word38 = ecx;
    ecx = esi;
    word8 = 2;
    enter(c, entry - 0x38, 0x429EB0u, 0x42A305u);
    eax = arg4;
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = entry - 0x20;
    word30 = ecx;
    esi -= eax;
    word34 = esi;
    word38 = ebx;
    enter(c, entry - 0x38, 0x429C80u, 0x42A31Bu);  // STL_Pod10Range_Fill_00429C80
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 0x14; return;
at42A331:
    word30 = ecx;
    edi = edi + edi * 4;
    eax = ecx;
    edi += edi;
    eax -= edi;
    word34 = ecx;
    word38 = eax;
    ecx = esi;
    arg3 = eax;
    enter(c, entry - 0x38, 0x429FA0u, 0x42A347u);
    edx = arg4;
    memory<u32>(esi + 8) = eax;
    eax = arg3;
    word30 = edx;
    word34 = eax;
    word38 = ebx;
    enter(c, entry - 0x38, 0x429DB0u, 0x42A358u);
    ecx = entry - 0x20;
    word3C = ecx;
    edi += ebx;
    word40 = edi;
    word44 = ebx;
    enter(c, entry - 0x44, 0x429C80u, 0x42A365u);  // STL_Pod10Range_Fill_00429C80
at42A368:
    ecx = word10;
    edi = word2C;
    esi = word28;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

// 459CE0 STL_CheckedFloatVector_InsertCount
void enter_459CE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28);
    eax = arg4;
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    wordC = edi;
    arg4 = x0.u[0];
    if (!zero) goto at459CFE;
    edi = 0;
    goto at459D06;
at459CFE:
    edi = memory<u32>(esi + 0xC);
    edi -= ecx;
    edi = u32(s32(edi) >> 2);
at459D06:
    ebx = arg3;
    if (ebx == 0) goto at459E92;
    if (ecx != 0) goto at459D1A;
    eax = 0;
    goto at459D22;
at459D1A:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at459D22:
    edx = 0x3FFFFFFFu;
    edx -= eax;
    if (edx >= ebx) goto at459D32;
    enter(c, entry - 0xC, 0x41FCF0u, 0x459D32u);
at459D32:
    if (ecx != 0) goto at459D3A;
    eax = 0;
    goto at459D42;
at459D3A:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at459D42:
    eax += ebx;
    { const u32 left = edi, right = eax, result = u32(left - right); carry = left < right; }
    word10 = ebp;
    if (!carry) goto at459E00;
    eax = edi;
    eax = eax >> 1;
    edx = 0x3FFFFFFFu;
    edx -= eax;
    if (edx >= edi) goto at459D60;
    edi = 0;
    goto at459D62;
at459D60:
    edi += eax;
at459D62:
    if (ecx != 0) goto at459D6A;
    eax = 0;
    goto at459D72;
at459D6A:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at459D72:
    eax += ebx;
    if (edi >= eax) goto at459D8B;
    if (ecx != 0) goto at459D80;
    eax = 0;
    goto at459D88;
at459D80:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at459D88:
    edi = eax + ebx;
at459D8B:
    edx = 0;
    ecx = edi;
    enter(c, entry - 0x10, 0x412FD0u, 0x459D94u);  // STL_FloatVector_Allocate_00412FD0
    ecx = memory<u32>(esi + 4);
    ebp = eax;
    eax = arg2;
    word14 = ebp;
    word18 = eax;
    word1C = ecx;
    ecx = esi;
    enter(c, entry - 0x1C, 0x456CE0u, 0x459DA7u);  // STL_FloatRange_Copy_00456CE0
    edx = entry + 0x10;
    word14 = edx;
    word18 = ebx;
    word1C = eax;
    ecx = esi;
    enter(c, entry - 0x1C, 0x457F00u, 0x459DB5u);  // STL_FloatRange_UninitializedFill_00457F00
    ecx = arg2;
    word14 = eax;
    eax = memory<u32>(esi + 8);
    word18 = eax;
    word1C = ecx;
    ecx = esi;
    enter(c, entry - 0x1C, 0x456CE0u, 0x459DC6u);  // STL_FloatRange_Copy_00456CE0
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at459DD1;
    ecx = 0;
    goto at459DD9;
at459DD1:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
at459DD9:
    ebx += ecx;
    if (eax == 0) goto at459DE8;
    word14 = eax;
    enter(c, entry - 0x14, 0xBF65ACu, 0x459DE5u);  // _free
at459DE8:
    edx = ebp + edi * 4;
    eax = ebp + ebx * 4;
    memory<u32>(esi + 4) = ebp;
    ebp = word10;
    edi = wordC;
    memory<u32>(esi + 0xC) = edx;
    memory<u32>(esi + 8) = eax;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
at459E00:
    ebp = memory<u32>(esi + 8);
    edi = arg2;
    ecx = ebp;
    ecx -= edi;
    ecx = u32(s32(ecx) >> 2);
    eax = ebx * 4;
    { const u32 left = ecx, right = ebx, result = u32(left - right); carry = left < right; }
    arg3 = eax;
    ecx = esi;
    if (!carry) goto at459E65;
    eax += edi;
    word14 = eax;
    word18 = ebp;
    word1C = edi;
    enter(c, entry - 0x1C, 0x456CE0u, 0x459E29u);  // STL_FloatRange_Copy_00456CE0
    eax = memory<u32>(esi + 8);
    ecx = eax;
    ecx -= edi;
    ecx = u32(s32(ecx) >> 2);
    edx = entry + 0x10;
    word14 = edx;
    ebx -= ecx;
    word18 = ebx;
    word1C = eax;
    ecx = esi;
    enter(c, entry - 0x1C, 0x457F00u, 0x459E43u);  // STL_FloatRange_UninitializedFill_00457F00
    eax = arg3;
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    edx = entry + 0x10;
    word14 = edx;
    esi -= eax;
    word18 = esi;
    word1C = edi;
    enter(c, entry - 0x1C, 0x455830u, 0x459E5Bu);  // STL_FloatRange_Fill_00455830
    ebp = word10;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
at459E65:
    word14 = ebp;
    ebx = ebp;
    ebx -= eax;
    word18 = ebp;
    word1C = ebx;
    enter(c, entry - 0x1C, 0x456CE0u, 0x459E71u);  // STL_FloatRange_Copy_00456CE0
    word14 = ebp;
    word18 = ebx;
    word1C = edi;
    memory<u32>(esi + 8) = eax;
    enter(c, entry - 0x1C, 0x455850u, 0x459E7Cu);  // STL_FloatRange_CopyBackward_00455850
    ecx = arg3;
    eax = entry + 0x10;
    word20 = eax;
    ecx += edi;
    word24 = ecx;
    word28 = edi;
    enter(c, entry - 0x28, 0x455830u, 0x459E8Eu);  // STL_FloatRange_Fill_00455830
    ebp = word10;
at459E92:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
}

// 4951A0 STL_Vector_Assign_4951A0
void enter_4951A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = esi;
    word8 = edi;
    edi = arg1;
    esi = ecx;
    if (esi == edi) goto at4952BE;
    wordC = ebx;
    ebx = memory<u32>(edi + 4);
    { const u32 result = u32(ebx); zero = result == 0; }
    word10 = ebp;
    if (zero) goto at4951C5;
    ebp = memory<u32>(edi + 8);
    edx = ebp;
    edx -= ebx;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at4951D3;
at4951C5:
    enter(c, entry - 0x10, 0x48D010u, 0x4951CAu);
    ebp = word10;
    ebx = wordC;
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
at4951D3:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at4951DE;
    ecx = 0;
    goto at4951E6;
at4951DE:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
at4951E6:
    if (edx > ecx) goto at49522A;
    word14 = eax;
    word18 = ebp;
    word1C = ebx;
    enter(c, entry - 0x1C, 0x486500u, 0x4951F2u);
    eax = memory<u32>(edi + 4);
    if (eax != 0) goto at495210;
    eax = memory<u32>(esi + 4);
    ebp = word10;
    edi = 0;
    ecx = eax + edi * 4;
    ebx = wordC;
    edi = word8;
    memory<u32>(esi + 8) = ecx;
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
at495210:
    edi = memory<u32>(edi + 8);
    edi -= eax;
    eax = memory<u32>(esi + 4);
    ebp = word10;
    edi = u32(s32(edi) >> 2);
    ecx = eax + edi * 4;
    ebx = wordC;
    edi = word8;
    memory<u32>(esi + 8) = ecx;
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
at49522A:
    if (eax != 0) goto at495232;
    ecx = 0;
    goto at49523A;
at495232:
    ecx = memory<u32>(esi + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
at49523A:
    if (edx > ecx) goto at49527A;
    if (eax != 0) goto at495246;
    ecx = 0;
    goto at49524E;
at495246:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
at49524E:
    edx = ebx;
    word14 = eax;
    ebx = edx + ecx * 4;
    word18 = ebx;
    word1C = edx;
    enter(c, entry - 0x1C, 0x486500u, 0x49525Bu);
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(edi + 8);
    word14 = edx;
    word18 = eax;
    word1C = ebx;
    ecx = esi;
    enter(c, entry - 0x1C, 0x486540u, 0x49526Eu);
    ebp = word10;
    ebx = wordC;
    memory<u32>(esi + 8) = eax;
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
at49527A:
    if (eax == 0) goto at495287;
    word14 = eax;
    enter(c, entry - 0x14, 0xBF65ACu, 0x495284u);  // _free
at495287:
    ecx = memory<u32>(edi + 4);
    if (ecx != 0) goto at495292;
    eax = 0;
    goto at49529A;
at495292:
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at49529A:
    word14 = eax;
    ecx = esi;
    enter(c, entry - 0x14, 0x420750u, 0x4952A2u);
    if (u8(eax) == 0) goto at4952BC;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(edi + 8);
    eax = memory<u32>(edi + 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    ecx = esi;
    enter(c, entry - 0x1C, 0x486540u, 0x4952B9u);
    memory<u32>(esi + 8) = eax;
at4952BC:
    ebp = word10;
    ebx = wordC;
at4952BE:
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 4C4600 thunk_BSP_GameList_DestroyStorage
void enter_4C4600(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x4C1990u); return; }  // GameList_DestroyStorage
}

// 4C8BF0 thunk_BSP_GameParticipantPairs_DestroyStorage
void enter_4C8BF0(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0x4C5860u); return; }  // GameParticipantPairs_DestroyStorage
}

// 5E10F0 MultiGameLobbyScreen_CollectChildren
void enter_5E10F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    word8 = edi;
    edi = arg1;
    eax = esi + 0x14;
    wordC = eax;
    ecx = edi;
    enter(c, entry - 0xC, 0x4D6790u, 0x5E1103u);
    esi += 0x18u;
    wordC = esi;
    ecx = edi;
    enter(c, entry - 0xC, 0x4D6790u, 0x5E110Eu);
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6C71E0 function_6C71E0
void enter_6C71E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = esi + 0x14;
    enter(c, entry - 4, 0x6C1430u, 0x6C71EBu);  // STL_List_Clear_006c1430
    ecx = esi;
    enter(c, entry - 4, 0x695870u, 0x6C71F2u);  // CallbackOwner_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6C7202;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x6C71FFu);  // _free
at6C7202:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 73FF50 DecalBatch_EnsureVertexCapacity
void enter_73FF50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(esp + 0x10);
    ecx = memory<u32>(edi + 0x1C);
    ebx = 0;
    if (memory<u32>(ecx + 0x4C) == ebx) goto at740031;
    eax = memory<u32>(edi + 8);
    edx = memory<u32>(esp + 0x14);
    edx += eax;
    { const u32 left = memory<u32>(edi + 0xC), right = edx, result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x10) = eax;
    if (!carry) goto at74002B;
    eax = memory<u32>(edi + 0x18);
    eax = memory<u32>(eax + 0x14);
    eax = memory<u32>(eax + 8);
    ebx = memory<u32>(ecx + 0x3C);
    ecx = memory<u32>(0xF8D394u);
    esi = memory<u32>(ecx);
    push(c, ebp);
    push(c, eax);
    push(c, 1);
    push(c, edx);
    edx = memory<u32>(esi + 0x5C);
    enter(c, esp, edx, 0x73FF99u);
    esi = eax;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, 0x73FFAAu);
    push(c, 0);
    ebp = eax;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x10);
    push(c, 0);
    push(c, 0);
    ecx = ebx;
    enter(c, esp, edx, 0x73FFBBu);
    memory<u32>(esp + 0x18) = eax;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x24);
    ecx = ebx;
    enter(c, esp, edx, 0x73FFC8u);
    eax = memory<u32>(eax + 0xCC);
    eax *= memory<u32>(edi + 8);
    ecx = memory<u32>(esp + 0x18);
    push(c, eax);
    push(c, ecx);
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x73FFDEu);  // _memcpy
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x14);
    esp += 0xCu;
    ecx = ebx;
    enter(c, esp, eax, 0x73FFEAu);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    enter(c, esp, eax, 0x73FFF3u);
    ecx = memory<u32>(edi + 0x1C);
    enter(c, esp, 0xB86550u, 0x73FFFBu);  // DrawSection_ClearVertexStreams
    ecx = memory<u32>(edi + 0x1C);
    push(c, esi);
    enter(c, esp, 0xB85B80u, 0x740004u);  // DrawSection_AppendVertexStream
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x20);
    ecx = esi;
    enter(c, esp, eax, 0x74000Du);
    ecx = esi + 4;
    push(c, ecx);
    memory<u32>(edi + 0xC) = eax;
    enter(c, esp, memory<u32>(0xCE2220u), 0x74001Au);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = pop(c);
    if (!zero) goto at740027;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, 0x740027u);
at740027:
    eax = memory<u32>(esp + 0x10);
at74002B:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    c.esp = esp + 0xC; return;
at740031:
    edx = memory<u32>(edi + 0x18);
    eax = memory<u32>(edx + 0x14);
    eax = memory<u32>(eax + 8);
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x5C);
    push(c, eax);
    eax = memory<u32>(edi + 8);
    eax += memory<u32>(esp + 0x18);
    push(c, 1);
    push(c, eax);
    enter(c, esp, edx, 0x740052u);
    ecx = memory<u32>(edi + 0x1C);
    esi = eax;
    push(c, esi);
    enter(c, esp, 0xB85B80u, 0x74005Du);  // DrawSection_AppendVertexStream
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x20);
    ecx = esi;
    enter(c, esp, edx, 0x740066u);
    memory<u32>(edi + 0xC) = eax;
    eax = esi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0x740073u);
    if (eax != 0) goto at74007F;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, 0x74007Fu);
at74007F:
    edi = pop(c);
    esi = pop(c);
    eax = ebx;
    ebx = pop(c);
    c.esp = esp + 0xC; return;
}

// 740EE0 function_740EE0
void enter_740EE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = esi + 0x24;
    enter(c, entry - 4, 0x740140u, 0x740EEBu);  // List_Clear_00740140
    ecx = esi;
    enter(c, entry - 4, 0xBD30F0u, 0x740EF2u);  // RefCounted_DestroyBase_00bd30f0
    if ((part<u8>(arg1, 0) & 1) == 0) goto at740F02;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x740EFFu);  // _free
at740F02:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// A613E0 function_A613E0
void enter_A613E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word58 = memory<u32>(entry - 0x58), &word60 = memory<u32>(entry - 0x60), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    word4 = ebp;
    ebp = (entry - 4);
    word78 = ebx;
    word7C = esi;
    word80 = edi;
    edi = 1;
    edx = edi;
    esi = ecx;
    word10 = edi;
    enter(c, entry - 0x80, 0xA675A0u, 0xA613FAu);
    if (eax != 8) goto atA6140F;
    edx = edi;
    ecx = esi;
    wordC = edi;
    enter(c, entry - 0x80, 0xA67930u, 0xA6140Bu);
    ebx = eax;
    goto atA61418;
atA6140F:
    wordC = 0;
    ebx = esi;
atA61418:
    edi = wordC;
    edi += 2;
    edx = edi;
    ecx = esi;
    enter(c, entry - 0x80, 0xA67600u, 0xA61427u);
    if (eax == 0) goto atA61444;
    edx = edi;
    ecx = esi;
    enter(c, entry - 0x80, 0xA677A0u, 0xA61434u);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x80, 0xA673E0u, 0xA61442u);
    goto atA61450;
atA61444:
    eax = 0;
    setLow(eax, (esi == ebx) ? 1 : 0);
    word8 = eax;
    edi = eax;
atA61450:
    ecx = esi;
    enter(c, entry - 0x80, 0xA673D0u, 0xA61457u);
    ecx = wordC;
    if (eax != ecx) goto atA61467;
    word84 = 0;
    edx = 0xCE3A0Cu;
    goto atA61480;
atA61467:
    edx = ecx + 1;
    ecx = esi;
    enter(c, entry - 0x80, 0xA67630u, 0xA61471u);
    if (eax == 0) goto atA61611;
    word84 = 1;
    edx = 0xCE4390u;
atA61480:
    ecx = esi;
    enter(c, entry - 0x84, 0xA67A10u, 0xA61487u);
    word84 = 0x10u;
    edx = 0xD5718Cu;  // "stack traceback:"
    ecx = esi;
    enter(c, entry - 0x84, 0xA67A10u, 0xA61495u);
    ecx = entry - 0x74;
    word84 = ecx;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x84, 0xA6AB10u, 0xA614A2u);
    if (eax == 0) goto atA615FE;
    ebx = ebx;
atA614B0:
    edi += 1;
    { const u32 left = edi, right = 0xCu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = edi;
    if (less || zero) goto atA6152D;
    if (word10 == 0) goto atA6152D;
    edx = entry - 0x74;
    edi += 0xAu;
    word84 = edx;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x84, 0xA6AB10u, 0xA614D1u);
    if (eax != 0) goto atA614E4;
    word8 -= 1;
    edi = word8;
    word10 = eax;
    goto atA615E9;
atA614E4:
    word84 = 5;
    edx = 0xD57184u;
    ecx = esi;
    enter(c, entry - 0x84, 0xA67A10u, 0xA614F2u);
    eax = entry - 0x74;
    word84 = eax;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x84, 0xA6AB10u, 0xA614FFu);
    if (eax == 0) goto atA6151E;
atA61503:
    eax = word8;
    eax += 1;
    ecx = entry - 0x74;
    word84 = ecx;
    edx = eax + 0xA;
    ecx = ebx;
    word8 = eax;
    enter(c, entry - 0x84, 0xA6AB10u, 0xA6151Au);
    if (eax != 0) goto atA61503;
atA6151E:
    edi = word8;
    word10 = 0;
    goto atA615E9;
atA6152D:
    word84 = 2;
    edx = 0xD57180u;
    ecx = esi;
    enter(c, entry - 0x84, 0xA67A10u, 0xA6153Bu);
    edx = entry - 0x74;
    word84 = edx;
    edx = 0xD5717Cu;  // "Snl"
    ecx = ebx;
    enter(c, entry - 0x84, 0xA6B840u, 0xA6154Bu);
    eax = entry - 0x50;
    word84 = eax;
    word88 = 0xD57178u;  // "%s:"
    word8C = esi;
    enter(c, entry - 0x8C, 0xA67AF0u, 0xA6155Au);
    eax = word60;
    if (s32(eax) <= 0) goto atA61573;
    word84 = eax;
    word88 = 0xD57174u;  // "%d:"
    word8C = esi;
    enter(c, entry - 0x8C, 0xA67AF0u, 0xA61570u);
atA61573:
    ecx = word6C;
    if (memory<u8>(ecx) == 0) goto atA6158F;
    edx = word70;
    word84 = edx;
    word88 = 0xD57160u;  // " in function '%s'"
    word8C = esi;
    enter(c, entry - 0x8C, 0xA67AF0u, 0xA6158Au);
    goto atA615D6;
atA6158F:
    eax = word68;
    setLow(eax, memory<u8>(eax));
    if (u8(eax) != 0x6Du) goto atA615A8;
    word84 = 0xD57150u;  // " in main chunk"
    word88 = esi;
    enter(c, entry - 0x88, 0xA67AF0u, 0xA615A3u);
    goto atA615D6;
atA615A8:
    if (u8(eax) == 0x43u) goto atA615C8;
    if (u8(eax) == 0x74u) goto atA615C8;
    ecx = word58;
    word84 = ecx;
    edx = entry - 0x50;
    word88 = edx;
    word8C = 0xD57138u;  // " in function <%s:%d>"
    word90 = esi;
    enter(c, entry - 0x90, 0xA67AF0u, 0xA615C3u);
    goto atA615D6;
atA615C8:
    word84 = 2;
    edx = 0xD57134u;
    ecx = esi;
    enter(c, entry - 0x84, 0xA67A10u, 0xA615D6u);
atA615D6:
    ecx = esi;
    enter(c, entry - 0x80, 0xA673D0u, 0xA615DDu);
    edx = eax;
    edx -= wordC;
    ecx = esi;
    enter(c, entry - 0x80, 0xA683D0u, 0xA615E9u);
atA615E9:
    eax = entry - 0x74;
    word84 = eax;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x84, 0xA6AB10u, 0xA615F6u);
    if (eax != 0) goto atA614B0;
atA615FE:
    ecx = esi;
    enter(c, entry - 0x80, 0xA673D0u, 0xA61605u);
    edx = eax;
    edx -= wordC;
    ecx = esi;
    enter(c, entry - 0x80, 0xA683D0u, 0xA61611u);
atA61611:
    edi = word80;
    esi = word7C;
    eax = 1;
    ebx = word78;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A616D0 function_A616D0
void enter_A616D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    edx = 1;
    esi = ecx;
    enter(c, entry - 4, 0xA6A5A0u, 0xA616DDu);  // luaL_checknumber
    fpu[0] = std::cos(fpu[0]);  // cos
    ecx = esi;
    memory<double>(entry - 0xC) = fpu.pop();
    enter(c, entry - 0xC, 0xA679D0u, 0xA616EFu);
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// A645C0 function_A645C0
void enter_A645C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ebx;
    word10 = esi;
    word14 = edi;
    word18 = 0;
    edx = 1;
    esi = ecx;
    enter(c, entry - 0x18, 0xA6A4E0u, 0xA645D5u);
    word18 = 0;
    word1C = 0xD579B8u;
    edx = 2;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x1C, 0xA6A540u, 0xA645EAu);
    edx = 4;
    ecx = esi;
    word8 = eax;
    enter(c, entry - 0x14, 0xA68480u, 0xA645F9u);
    ebx = eax;
    word18 = 0xD5796Cu;  // "FILE*"
    edx = 0xFFFFD8F0u;
    ecx = esi;
    memory<u32>(ebx) = 0;
    enter(c, entry - 0x18, 0xA67C40u, 0xA64612u);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 0x14, 0xA67F70u, 0xA6461Eu);
    eax = word8;
    word18 = eax;
    word1C = edi;
    enter(c, entry - 0x1C, 0xBF838Eu, 0xA64628u);  // _fopen
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebx) = eax;
    if (!zero) goto atA64691;
    enter(c, entry - 0x14, 0xBFFB8Bu, 0xA64636u);  // LIBCRT_unmatched_00bffb8b
    ebx = memory<u32>(eax);
    ecx = esi;
    enter(c, entry - 0x14, 0xA679C0u, 0xA6463Fu);
    word18 = ebx;
    enter(c, entry - 0x18, 0xBFFA8Au, 0xA64645u);
    { const u32 result = u32(edi); zero = result == 0; }
    word1C = eax;
    if (zero) goto atA6466E;
    word20 = edi;
    word24 = 0xD57750u;  // "%s: %s"
    word28 = esi;
    enter(c, entry - 0x28, 0xA67AF0u, 0xA64656u);
    edx = ebx;
    ecx = esi;
    enter(c, entry - 0x14, 0xA679F0u, 0xA64662u);
    edi = word14;
    esi = word10;
    eax = 3;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atA6466E:
    word20 = 0xCEB484u;
    word24 = esi;
    enter(c, entry - 0x24, 0xA67AF0u, 0xA64679u);
    edx = ebx;
    ecx = esi;
    enter(c, entry - 0x14, 0xA679F0u, 0xA64685u);
    edi = word14;
    esi = word10;
    eax = 3;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
atA64691:
    edi = word14;
    esi = word10;
    eax = 1;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A64780 function_A64780
void enter_A64780(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = esi;
    word8 = edi;
    edx = 4;
    esi = ecx;
    enter(c, entry - 8, 0xA68480u, 0xA6478Eu);
    edi = eax;
    wordC = 0xD5796Cu;  // "FILE*"
    edx = 0xFFFFD8F0u;
    ecx = esi;
    memory<u32>(edi) = 0;
    enter(c, entry - 0xC, 0xA67C40u, 0xA647A7u);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 8, 0xA67F70u, 0xA647B3u);
    enter(c, entry - 8, 0xC0031Au, 0xA647B8u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(edi) = eax;
    if (!zero) goto atA647F2;
    enter(c, entry - 8, 0xBFFB8Bu, 0xA647C3u);  // LIBCRT_unmatched_00bffb8b
    edi = memory<u32>(eax);
    ecx = esi;
    enter(c, entry - 8, 0xA679C0u, 0xA647CCu);
    wordC = edi;
    enter(c, entry - 0xC, 0xBFFA8Au, 0xA647D2u);
    word10 = eax;
    word14 = 0xCEB484u;
    word18 = esi;
    enter(c, entry - 0x18, 0xA67AF0u, 0xA647DEu);
    edx = edi;
    ecx = esi;
    enter(c, entry - 8, 0xA679F0u, 0xA647EAu);
    edi = word8;
    eax = 3;
    esi = word4;
    c.esp = entry + 4; return;
atA647F2:
    edi = word8;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// A66850 function_A66850
void enter_A66850(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = 0;
    wordC = 0;
    edx = 1;
    esi = ecx;
    enter(c, entry - 0xC, 0xA6A540u, 0xA66861u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 4, 0xA69F60u, 0xA6686Au);  // luaL_loadfile
    if (eax != 0) goto atA66875;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
atA66875:
    ecx = esi;
    enter(c, entry - 4, 0xA679C0u, 0xA6687Cu);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 4, 0xA67470u, 0xA66888u);  // lua_insert
    eax = 2;
    esi = word4;
    c.esp = entry + 4; return;
}

// A8ECB0 DirectionalShadow_FitAndSubmitView_Unreferenced
void enter_A8ECB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4], &x5 = c.x[5];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word190 = memory<u32>(entry - 0x190), &word194 = memory<u32>(entry - 0x194);
    u32 &word198 = memory<u32>(entry - 0x198), &word19C = memory<u32>(entry - 0x19C), &word1A0 = memory<u32>(entry - 0x1A0), &word1A4 = memory<u32>(entry - 0x1A4);
    u32 &word1A8 = memory<u32>(entry - 0x1A8), &word1AC = memory<u32>(entry - 0x1AC), &word1B0 = memory<u32>(entry - 0x1B0), &word1B4 = memory<u32>(entry - 0x1B4);
    u32 &word1B8 = memory<u32>(entry - 0x1B8), &word1BC = memory<u32>(entry - 0x1BC), &word1C0 = memory<u32>(entry - 0x1C0), &word1C4 = memory<u32>(entry - 0x1C4);
    u32 &word1C8 = memory<u32>(entry - 0x1C8), &word1CC = memory<u32>(entry - 0x1CC), &word1D0 = memory<u32>(entry - 0x1D0), &word1D4 = memory<u32>(entry - 0x1D4);
    u32 &word1D8 = memory<u32>(entry - 0x1D8), &word1DC = memory<u32>(entry - 0x1DC), &word1E0 = memory<u32>(entry - 0x1E0), &word1E4 = memory<u32>(entry - 0x1E4);
    u32 &word1E8 = memory<u32>(entry - 0x1E8), &word1EC = memory<u32>(entry - 0x1EC), &word1F0 = memory<u32>(entry - 0x1F0), &word1F4 = memory<u32>(entry - 0x1F4);
    u32 &word1F8 = memory<u32>(entry - 0x1F8), &word1FC = memory<u32>(entry - 0x1FC), &word200 = memory<u32>(entry - 0x200), &word204 = memory<u32>(entry - 0x204);
    u32 &word208 = memory<u32>(entry - 0x208), &word20C = memory<u32>(entry - 0x20C), &word210 = memory<u32>(entry - 0x210), &word214 = memory<u32>(entry - 0x214);
    u32 &word218 = memory<u32>(entry - 0x218), &word21C = memory<u32>(entry - 0x21C), &word220 = memory<u32>(entry - 0x220), &word224 = memory<u32>(entry - 0x224);
    u32 &word228 = memory<u32>(entry - 0x228), &word22C = memory<u32>(entry - 0x22C), &word230 = memory<u32>(entry - 0x230), &word234 = memory<u32>(entry - 0x234);
    u32 &word238 = memory<u32>(entry - 0x238), &word23C = memory<u32>(entry - 0x23C), &word240 = memory<u32>(entry - 0x240), &word244 = memory<u32>(entry - 0x244);
    u32 &word248 = memory<u32>(entry - 0x248), &word24C = memory<u32>(entry - 0x24C), &word250 = memory<u32>(entry - 0x250), &word254 = memory<u32>(entry - 0x254);
    u32 &word258 = memory<u32>(entry - 0x258), &word25C = memory<u32>(entry - 0x25C), &word260 = memory<u32>(entry - 0x260), &word264 = memory<u32>(entry - 0x264);
    u32 &word268 = memory<u32>(entry - 0x268), &word26C = memory<u32>(entry - 0x26C), &word270 = memory<u32>(entry - 0x270), &word274 = memory<u32>(entry - 0x274);
    u32 &word278 = memory<u32>(entry - 0x278), &word27C = memory<u32>(entry - 0x27C), &word280 = memory<u32>(entry - 0x280), &word284 = memory<u32>(entry - 0x284);
    u32 &word288 = memory<u32>(entry - 0x288), &word28C = memory<u32>(entry - 0x28C), &word290 = memory<u32>(entry - 0x290), &word294 = memory<u32>(entry - 0x294);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCB653Bu;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word270 = ebx;
    word274 = ebp;
    word278 = esi;
    word27C = edi;
    edi = ecx;
    ecx = memory<u32>(edi + 0x30);
    enter(c, entry - 0x27C, 0xB6FC30u, 0xA8ECD9u);  // Camera_GetFovAspectProduct
    part<float>(word26C, 0) = float(fpu.pop());
    eax = memory<u32>(edi + 0x30);
    fpu.push(memory<float>(eax + 0x1C4));
    word280 = ecx;
    part<float>(word268, 0) = float(fpu.pop());
    fpu.push(part<float>(word26C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    part<float>(word26C, 0) = float(fpu.pop());
    fpu.push(part<float>(word26C, 0));
    part<float>(word280, 0) = float(fpu.pop());
    enter(c, entry - 0x280, 0x412E20u, 0xA8ED05u);  // Math_TangentX87Float
    part<float>(word26C, 0) = float(fpu.pop());
    word280 = ecx;
    fpu.push(part<float>(word268, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    part<float>(word268, 0) = float(fpu.pop());
    fpu.push(part<float>(word268, 0));
    part<float>(word280, 0) = float(fpu.pop());
    enter(c, entry - 0x280, 0x412E20u, 0xA8ED24u);  // Math_TangentX87Float
    part<float>(word268, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word26C, 0));
    { const u32 bits = arg1; x3 = {}; x3.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    x1 = x0;
    fpu.push(part<float>(arg1, 0));
    x2 = x0;
    { const double copy = fpu[0]; fpu.push(copy); }
    word1E4 = x3.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    word1D8 = x3.u[0];
    std::swap(fpu[0], fpu[1]);
    word1CC = x3.u[0];
    word1C0 = x3.u[0];
    part<float>(word26C, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    { const u32 bits = word26C; x4 = {}; x4.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    x1.f[0] -= x4.f[0];
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    word1EC = x1.u[0];
    std::swap(fpu[0], fpu[2]);
    word1C8 = x1.u[0];
    word1E0 = x4.u[0];
    part<float>(word260, 0) = float(fpu.pop());
    word1D4 = x4.u[0];
    fpu.push(part<float>(word268, 0));
    { const u32 bits = word260; x3 = {}; x3.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    x1 = x0;
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    x1.f[0] -= x3.f[0];
    word1BC = x1.u[0];
    word1B0 = x3.u[0];
    part<float>(word268, 0) = float(fpu.pop());
    word1A4 = x3.u[0];
    { const u32 bits = word268; x5 = {}; x5.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    x2.f[0] -= x5.f[0];
    word1E8 = x2.u[0];
    word1DC = x2.u[0];
    { const u32 bits = arg2; x2 = {}; x2.u[0] = bits; }
    part<float>(word264, 0) = float(fpu.pop());
    { const u32 bits = word264; x4 = {}; x4.u[0] = bits; }
    x0.f[0] -= x4.f[0];
    word1D0 = x5.u[0];
    word1C4 = x5.u[0];
    word1B8 = x0.u[0];
    word1B4 = x2.u[0];
    word1AC = x0.u[0];
    word1A8 = x2.u[0];
    word1A0 = x4.u[0];
    word19C = x2.u[0];
    word198 = x1.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    x0 = {};
    fpu[0] = fpu.sub(fpu[2], fpu[0]);
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    ecx = entry - 0x22C;
    word280 = ecx;
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    ecx = memory<u32>(edi + 0x30);
    edx = entry - 0xCC;
    word190 = x2.u[0];
    word284 = edx;
    word194 = x4.u[0];
    word22C = x1.u[0];
    word228 = x0.u[0];
    word224 = x0.u[0];
    word220 = x0.u[0];
    word21C = x0.u[0];
    word218 = x1.u[0];
    word214 = x0.u[0];
    word210 = x0.u[0];
    word20C = x0.u[0];
    word208 = x0.u[0];
    word200 = x1.u[0];
    word1FC = x0.u[0];
    word1F8 = x0.u[0];
    word1F0 = x0.u[0];
    std::swap(fpu[0], fpu[1]);
    part<float>(word26C, 0) = float(fpu.pop());
    { const u32 bits = word26C; x2 = {}; x2.u[0] = bits; }
    fpu[0] = -fpu[0];
    word204 = x2.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word26C, 0));
    part<float>(word1F4, 0) = float(fpu.pop());
    enter(c, entry - 0x284, 0xB6FCB0u, 0xA8EF2Du);  // Camera_GetViewMatrix
    ecx = eax;
    enter(c, entry - 0x284, 0x413920u, 0xA8EF34u);  // Matrix_Multiply4x4
    ebp = memory<u32>(edi + 0x30);
    setLow(ebx, 2);
    if ((memory<u8>(ebp + 0x5C) & u8(ebx)) != 0) goto atA8EF45;
    ecx = ebp;
    enter(c, entry - 0x27C, 0xB6DB70u, 0xA8EF45u);  // Transform_RefreshWorldMatrix
atA8EF45:
    esi = memory<u32>(edi + 0x30);
    if ((memory<u8>(esi + 0x5C) & u8(ebx)) != 0) goto atA8EF54;
    ecx = esi;
    enter(c, entry - 0x27C, 0xB6DB70u, 0xA8EF54u);  // Transform_RefreshWorldMatrix
atA8EF54:
    { const u32 bits = memory<u32>(esi + 0x110); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(ebp + 0x118); x1 = {}; x1.u[0] = bits; }
    word260 = x0.u[0];
    word25C = x0.u[0];
    x0 = {};
    ecx = entry - 0x25C;
    word268 = x1.u[0];
    word258 = x0.u[0];
    word254 = x1.u[0];
    enter(c, entry - 0x27C, 0x419440u, 0xA8EF8Eu);  // Vector3f_Length
    part<float>(word264, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word264, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atA8EFA8;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word26C, 0) = float(fpu.pop());
    goto atA8EFB3;
atA8EFA8:
    x0 = {};
     fpu.drop();
    word26C = x0.u[0];
atA8EFB3:
    fpu.push(part<float>(word260, 0));
    esi = memory<u32>(edi + 0x30);
    { const u8 result = u8(memory<u8>(esi + 0x5C) & u8(ebx)); zero = result == 0; }
    fpu.push(part<float>(word26C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word264, 0) = float(fpu.pop());
    fpu.push(memory<double>(0xD7A258u));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word260, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word268, 0));
    part<float>(word268, 0) = float(fpu.pop());
    if (!zero) goto atA8EFE8;
    ecx = esi;
    enter(c, entry - 0x27C, 0xB6DB70u, 0xA8EFE8u);  // Transform_RefreshWorldMatrix
atA8EFE8:
    fpu.push(memory<float>(esi + 0x120));
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    part<float>(word250, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x124); x0 = {}; x0.u[0] = bits; }
    fpu.push(0.0);
    word24C = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x128); x0 = {}; x0.u[0] = bits; }
    part<float>(word24C, 0) = float(fpu.pop());
    fpu.push(part<float>(word264, 0));
    word248 = x0.u[0];
    x0 = {};
    eax = (entry - 0x288);
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x1.u[0];
    memory<u32>(eax + 8) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], part<float>(word250, 0));
    eax = entry - 0x25C;
    word26C = (entry - 0x288);
    part<float>(word264, 0) = float(fpu.pop());
    word28C = eax;
    fpu.push(part<float>(word260, 0));
    edx = entry - 0x250;
    fpu[0] = fpu.add(fpu[0], part<float>(word24C, 0));
    ecx = entry - 0x14C;
    part<float>(word260, 0) = float(fpu.pop());
    fpu.push(part<float>(word248, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word268, 0));
    part<float>(word268, 0) = float(fpu.pop());
    fpu.push(part<float>(word264, 0));
    part<float>(word25C, 0) = float(fpu.pop());
    fpu.push(part<float>(word260, 0));
    part<float>(word258, 0) = float(fpu.pop());
    fpu.push(part<float>(word268, 0));
    part<float>(word254, 0) = float(fpu.pop());
    enter(c, entry - 0x28C, 0xB63F10u, 0xA8F087u);  // Matrix_BuildLookAt
    esi = entry - 0x1EC;
    ebx = 8;
    goto atA8F0A0;
atA8F0A0:
    edx = entry - 0xCC;
    ecx = esi;
    enter(c, entry - 0x27C, 0xA8AC90u, 0xA8F0AEu);  // ShadowMath_ProjectPoint
    esi += 0xCu;
    ebx -= 1;
    if (ebx != 0) goto atA8F0A0;
    fpu.push(memory<float>(0xCE3D08u));
    part<float>(word280, 0) = float(fpu.pop());
    ecx = entry - 0x10C;
    fpu.push(memory<float>(0xCE65D8u));
    part<float>(word284, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word288, 0) = float(fpu[0]);
    fpu.push(0.0);
    part<float>(word28C, 0) = float(fpu.pop());
    part<float>(word290, 0) = float(fpu.pop());
    fpu.push(memory<float>(0xD7A260u));
    part<float>(word294, 0) = float(fpu.pop());
    enter(c, entry - 0x294, 0xB62A10u, 0xA8F0F2u);  // Matrix_OrthoOffCenterLH
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    eax = (entry - 0x288);
    memory<u32>(eax + 8) = x1.u[0];
    { const u32 bits = memory<u32>(0xD7A260u); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    ecx = entry - 0x25C;
    word264 = (entry - 0x288);
    word28C = ecx;
    edx = entry - 0x238;
    ecx = entry - 0x18C;
    word25C = x0.u[0];
    word258 = x1.u[0];
    word254 = x0.u[0];
    word238 = x0.u[0];
    word234 = x0.u[0];
    word230 = x0.u[0];
    enter(c, entry - 0x28C, 0xB63F10u, 0xA8F155u);  // Matrix_BuildLookAt
    edx = entry - 0x10C;
    word280 = edx;
    eax = entry - 0x4C;
    word284 = eax;
    ecx = entry - 0x18C;
    word288 = ecx;
    edx = entry - 0x8C;
    word28C = edx;
    eax = entry - 0x22C;
    word290 = eax;
    ecx = entry - 0x1EC;
    word294 = ecx;
    ecx = entry - 0x14C;
    enter(c, entry - 0x294, 0x413920u, 0xA8F18Eu);  // Matrix_Multiply4x4
    ecx = eax;
    enter(c, entry - 0x28C, 0x413920u, 0xA8F195u);  // Matrix_Multiply4x4
    ecx = eax;
    enter(c, entry - 0x284, 0x413920u, 0xA8F19Cu);  // Matrix_Multiply4x4
    fpu.push(memory<float>(eax));
    ebp = arg3;
    edx = ebp;
    edx = edx << 6;
    esi = edx + edi;
    memory<float>(esi + 0x44) = float(fpu.pop());
    ecx = esi + 0x44;
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx + 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(ecx + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(ecx + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(ecx + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(ecx + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(ecx + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(ecx + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(ecx + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(ecx + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(ecx + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    edx = entry - 0x1EC;
    memory<float>(ecx + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(ecx + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(ecx + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    eax = esi + 0x244;
    word280 = eax;
    memory<float>(ecx + 0x3C) = float(fpu.pop());
    word284 = edx;
    enter(c, entry - 0x284, 0x413920u, 0xA8F221u);  // Matrix_Multiply4x4
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x144) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x148) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x14C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0x150) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(esi + 0x154) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(esi + 0x158) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(esi + 0x15C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(esi + 0x160) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(esi + 0x164) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esi + 0x168) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esi + 0x16C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(esi + 0x170) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esi + 0x174) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(esi + 0x178) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(esi + 0x17C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    eax = entry - 0x14C;
    memory<float>(esi + 0x180) = float(fpu.pop());
    ecx = memory<u32>(edi + ebp * 4 + 0x20);
    word280 = eax;
    enter(c, entry - 0x280, 0xB71490u, 0xA8F2C1u);  // Camera_SetViewMatrix
    ecx = entry - 0x10C;
    word280 = ecx;
    edx = entry - 0x1EC;
    word284 = edx;
    eax = entry - 0x18C;
    word288 = eax;
    ecx = entry - 0x8C;
    word28C = ecx;
    ecx = entry - 0x22C;
    enter(c, entry - 0x28C, 0x413920u, 0xA8F2EAu);  // Matrix_Multiply4x4
    ecx = eax;
    enter(c, entry - 0x284, 0x413920u, 0xA8F2F1u);  // Matrix_Multiply4x4
    ecx = memory<u32>(edi + ebp * 4 + 0x20);
    word280 = eax;
    enter(c, entry - 0x280, 0xB6FD60u, 0xA8F2FBu);  // Camera_SetProjectionMatrix
    esi = (entry - 0x284);
    word264 = (entry - 0x284);
    word288 = 1;
    memory<u8>(edi + ebp + 0x3A0) = u8(u8(ebx));
    word28C = 4;
    ecx = esi;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    enter(c, entry - 0x28C, 0x41DD40u, 0xA8F31Bu);  // NativeString_Resize
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto atA8F336;
    esi = memory<u32>(esi);
    esi += 1;
    word288 = esi;
    word28C = 0xD5B5D0u;  // "SHBU"
    word290 = eax;
    enter(c, entry - 0x290, 0xBF7680u, 0xA8F333u);  // _memcpy
atA8F336:
    word4 = ebx;
    enter(c, entry - 0x284, 0x4C11F0u, 0xA8F342u);  // RenderCommandQueue_GetSingleton
    edx = memory<u32>(edi + ebp * 4 + 0x4F0);
    ecx = memory<u32>(edi + ebp * 4 + 0x20);
    word288 = edx;
    edx = memory<u32>(edi + 0x34);
    word28C = ecx;
    word290 = edx;
    ecx = eax;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x290, 0xB1F4D0u, 0xA8F365u);  // RenderCommandQueue_SubmitScene
    eax = entry - 0x244;
    word280 = eax;
    word244 = ebx;
    word240 = 0x62u;
    word23C = 0x1Eu;
    enter(c, entry - 0x280, 0x4C11F0u, 0xA8F383u);  // RenderCommandQueue_GetSingleton
    ecx = eax;
    enter(c, entry - 0x280, 0xB1CB50u, 0xA8F38Au);  // RenderCommandQueue_SetLastCommandMetadata
    ecx = wordC;
    edi = word27C;
    esi = word278;
    ebp = word274;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word270;
    c.esp = entry + 0x10; return;
}

// AA34A0 STL_UnguardedPartition_WidgetByName
void enter_AA34A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word10 = ebx;
    word14 = ebp;
    word18 = esi;
    word1C = edi;
    edi = arg1;
    ebp = edx;
    eax = edi;
    eax -= ebp;
    eax = u32(s32(eax) >> 2);
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    esi = ebp + eax * 4;
    eax = arg2;
    word4 = ecx;
    word20 = eax;
    ecx = edi - 4;
    word24 = ecx;
    edx = esi;
    ecx = ebp;
    wordC = ebp;
    enter(c, entry - 0x24, 0xAA2D90u, 0xAA34D7u);  // STL_Median_WidgetByName_00aa2d90
    { const u32 left = ebp, right = esi, result = u32(left - right); carry = left < right; }
    ebx = esi + 4;
    arg2 = ebx;
    if (!carry) goto atAA3567;
atAA34E6:
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x28);
    enter(c, entry - 0x1C, eax, 0xAA34EFu);
    ecx = memory<u32>(esi - 4);
    edx = memory<u32>(ecx);
    edi = eax;
    eax = memory<u32>(edx + 0x28);
    enter(c, entry - 0x1C, eax, 0xAA34FBu);
    if (memory<u32>(eax) != 0) goto atAA3508;
    eax = memory<u32>(edi);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA351D;
atAA3508:
    if (memory<u32>(edi) == 0) goto atAA3521;
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA351Au);  // __stricmp
atAA351D:
    if (s32(eax) < 0) goto atAA3563;
atAA3521:
    ecx = memory<u32>(esi - 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA352Bu);
    ecx = memory<u32>(esi);
    edi = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA3536u);
    if (memory<u32>(eax) != 0) goto atAA3543;
    eax = memory<u32>(edi);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA3558;
atAA3543:
    if (memory<u32>(edi) == 0) goto atAA355C;
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA3555u);  // __stricmp
atAA3558:
    if (s32(eax) < 0) goto atAA3563;
atAA355C:
    esi += 0xFFFFFFFCu;
    if (ebp < esi) goto atAA34E6;
atAA3563:
    edi = arg1;
atAA3567:
    if (ebx >= edi) goto atAA35F1;
atAA3570:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA3579u);
    ecx = memory<u32>(ebx);
    edi = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA3584u);
    if (memory<u32>(eax) != 0) goto atAA3591;
    eax = memory<u32>(edi);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA35A6;
atAA3591:
    if (memory<u32>(edi) == 0) goto atAA35AA;
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA35A3u);  // __stricmp
atAA35A6:
    if (s32(eax) < 0) goto atAA35ED;
atAA35AA:
    ecx = memory<u32>(ebx);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA35B3u);
    ecx = memory<u32>(esi);
    edi = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA35BEu);
    if (memory<u32>(eax) != 0) goto atAA35CB;
    eax = memory<u32>(edi);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA35E0;
atAA35CB:
    if (memory<u32>(edi) == 0) goto atAA35E4;
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA35DDu);  // __stricmp
atAA35E0:
    if (s32(eax) < 0) goto atAA35ED;
atAA35E4:
    ebx += 4;
    if (ebx < arg1) goto atAA3570;
atAA35ED:
    arg2 = ebx;
atAA35F1:
    edi = ebx;
    ebp = esi;
atAA35F5:
    if (edi >= arg1) goto atAA369A;
atAA3600:
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA3609u);
    ecx = memory<u32>(esi);
    ebx = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA3614u);
    if (memory<u32>(eax) != 0) goto atAA3621;
    eax = memory<u32>(ebx);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA3636;
atAA3621:
    if (memory<u32>(ebx) == 0) goto atAA363A;
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA3633u);  // __stricmp
atAA3636:
    if (s32(eax) < 0) goto atAA3689;
atAA363A:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA3643u);
    ecx = memory<u32>(edi);
    ebx = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA364Eu);
    if (memory<u32>(eax) != 0) goto atAA365B;
    eax = memory<u32>(ebx);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA3670;
atAA365B:
    if (memory<u32>(ebx) == 0) goto atAA3674;
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA366Du);  // __stricmp
atAA3670:
    if (s32(eax) < 0) goto atAA3696;
atAA3674:
    ecx = arg2;
    edx = memory<u32>(edi);
    eax = ecx;
    ecx += 4;
    arg2 = ecx;
    ecx = memory<u32>(eax);
    memory<u32>(eax) = edx;
    memory<u32>(edi) = ecx;
atAA3689:
    edi += 4;
    if (edi < arg1) goto atAA3600;
atAA3696:
    ebx = arg2;
atAA369A:
    { const u32 left = ebp, right = wordC, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (carry || zero) goto atAA373D;
atAA36A4:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA36ADu);
    ecx = memory<u32>(ebp - 4);
    ebx = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA36B9u);
    if (memory<u32>(eax) != 0) goto atAA36C6;
    eax = memory<u32>(ebx);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA36DB;
atAA36C6:
    if (memory<u32>(ebx) == 0) goto atAA36DF;
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA36D8u);  // __stricmp
atAA36DB:
    if (s32(eax) < 0) goto atAA3728;
atAA36DF:
    ecx = memory<u32>(ebp - 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA36E9u);
    ecx = memory<u32>(esi);
    ebx = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 0x1C, edx, 0xAA36F4u);
    if (memory<u32>(eax) != 0) goto atAA3701;
    eax = memory<u32>(ebx);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atAA3716;
atAA3701:
    if (memory<u32>(ebx) == 0) goto atAA371A;
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(eax + 4);
    word20 = ecx;
    word24 = edx;
    enter(c, entry - 0x24, 0xBF7FBFu, 0xAA3713u);  // __stricmp
atAA3716:
    if (s32(eax) < 0) goto atAA3735;
atAA371A:
    ecx = memory<u32>(ebp - 4);
    eax = memory<u32>(esi - 4);
    esi -= 4;
    memory<u32>(esi) = ecx;
    memory<u32>(ebp - 4) = eax;
atAA3728:
    ebp += 0xFFFFFFFCu;
    if (wordC < ebp) goto atAA36A4;
atAA3735:
    ebx = arg2;
    { const u32 left = ebp, right = wordC, result = u32(left - right); zero = result == 0; }
atAA373D:
    if (!zero) goto atAA3777;
    if (edi == arg1) goto atAA37B8;
    if (ebx == edi) goto atAA3751;
    edx = memory<u32>(ebx);
    eax = memory<u32>(esi);
    memory<u32>(esi) = edx;
    memory<u32>(ebx) = eax;
atAA3751:
    ecx = esi;
    edx = memory<u32>(ecx);
    eax = edi;
    word8 = edx;
    edx = memory<u32>(eax);
    memory<u32>(ecx) = edx;
    ecx = word8;
    ebx += 4;
    esi += 4;
    arg2 = ebx;
    edi += 4;
    memory<u32>(eax) = ecx;
    goto atAA35F5;
atAA3777:
    ebp -= 4;
    if (edi != arg1) goto atAA37A6;
    esi -= 4;
    if (ebp == esi) goto atAA3791;
    edx = memory<u32>(esi);
    eax = memory<u32>(ebp);
    memory<u32>(ebp) = edx;
    memory<u32>(esi) = eax;
atAA3791:
    ecx = memory<u32>(ebx - 4);
    eax = memory<u32>(esi);
    ebx -= 4;
    memory<u32>(esi) = ecx;
    arg2 = ebx;
    memory<u32>(ebx) = eax;
    goto atAA35F5;
atAA37A6:
    eax = memory<u32>(edi);
    edx = memory<u32>(ebp);
    memory<u32>(edi) = edx;
    memory<u32>(ebp) = eax;
    edi += 4;
    goto atAA35F5;
atAA37B8:
    eax = word4;
    edi = word1C;
    memory<u32>(eax) = esi;
    esi = word18;
    ebp = word14;
    memory<u32>(eax + 4) = ebx;
    ebx = word10;
    c.esp = entry + 0xC; return;
}

// B669C0 LuaStateOwner_Panic
void enter_B669C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    word8 = 0;
    esi = ecx;
    enter(c, entry - 8, 0xA673D0u, 0xB669CAu);
    edx = eax;
    ecx = esi;
    enter(c, entry - 8, 0xA67810u, 0xB669D3u);
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// C41230 DynRing_TestPrevious
void enter_C41230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    edx = memory<u32>(ecx + 0x34);
    eax = memory<u32>(ecx + 8);
    eax = memory<u32>(eax);
    word4 = ebp;
    ebp = memory<u32>(ecx + 0xC);
    word8 = esi;
    esi = memory<u32>(ebp + edx * 4);
    wordC = edi;
    edi = memory<u32>(eax + esi * 8 + 4);
    esi = memory<u32>(eax + esi * 8);
    word10 = edi;
    word14 = esi;
    esi = memory<u32>(eax + edx * 8 + 4);
    word18 = esi;
    esi = memory<u32>(eax + edx * 8);
    word1C = esi;
    esi = memory<u32>(ecx + 0x18);
    esi = memory<u32>(esi + edx * 4);
    edi = memory<u32>(eax + esi * 8 + 4);
    eax = memory<u32>(eax + esi * 8);
    word20 = edi;
    word24 = eax;
    enter(c, entry - 0x24, 0xC377F0u, 0xC41268u);  // DynMath_Ccw_00C377F0
    if (eax != 0) goto atC41270;
    edi = wordC;
    esi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
atC41270:
    edi = memory<u32>(ecx + 0x18);
    edx = memory<u32>(edi + edx * 4);
    eax = memory<u32>(ecx + 8);
    eax = memory<u32>(eax);
    esi = memory<u32>(ecx + 0x30);
    word10 = ebx;
    ebx = memory<u32>(eax + edx * 8 + 4);
    edx = memory<u32>(eax + edx * 8);
    word14 = ebx;
    word18 = edx;
    edx = memory<u32>(eax + esi * 8 + 4);
    word1C = edx;
    edx = memory<u32>(eax + esi * 8);
    esi = memory<u32>(edi + esi * 4);
    word20 = edx;
    edx = memory<u32>(eax + esi * 8 + 4);
    eax = memory<u32>(eax + esi * 8);
    word24 = edx;
    word28 = eax;
    enter(c, entry - 0x28, 0xC377F0u, 0xC412A2u);  // DynMath_Ccw_00C377F0
    if (eax != 0) goto atC412AB;
    ebx = word10;
    edi = wordC;
    esi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
atC412AB:
    eax = memory<u32>(ecx + 0x34);
    ebx = memory<u32>(ecx + 0x30);
    word14 = eax;
    edx = edi;
    edx = memory<u32>(edx + eax * 4);
    eax = memory<u32>(ebp + ebx * 4);
    word18 = edx;
    word1C = edx;
    word20 = ecx;
    enter(c, entry - 0x20, 0xC410E0u, 0xC412C3u);  // DynRing_TriangleWalkClear_00C410E0
    ebx = word10;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    edi = wordC;
    eax = carry ? 0xFFFFFFFFu : 0;
    esi = word8;
    eax = 0 - eax;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C4D5A0 DynRing_ConstructOwner
void enter_C4D5A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCC82DBu;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg2;
    word28 = ebx;
    word2C = ebp;
    ebp = arg1;
    memory<u32>(ebp + 8) = eax;
    eax = 0;
    word30 = esi;
    word34 = edi;
    memory<u32>(ebp + 0xC) = eax;
    memory<u32>(ebp + 0x10) = eax;
    memory<u32>(ebp + 0x14) = eax;
    word4 = eax;
    memory<u32>(ebp + 0x18) = eax;
    memory<u32>(ebp + 0x1C) = eax;
    memory<u32>(ebp + 0x20) = eax;
    edi = ebp + 0x24;
    memory<u32>(edi) = eax;
    memory<u32>(edi + 4) = eax;
    memory<u32>(edi + 8) = eax;
    ebx = ebp + 0x38;
    memory<u32>(ebx) = eax;
    memory<u32>(ebx + 4) = eax;
    memory<u32>(ebx + 8) = eax;
    memory<u32>(ebp + 0x44) = eax;
    memory<u32>(ebp + 0x48) = eax;
    memory<u32>(ebp + 0x4C) = eax;
    esi = ebp;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x34, 0xC33510u, 0xC4D60Au);  // DynRing_InitializeIndices_00C33510
    { const u32 left = memory<u32>(ebp), right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 4) = 0;
    if (less) goto atC4D95B;
    arg2 = ebx;
atC4D620:
    esi = ebp;
    enter(c, entry - 0x34, 0xC4D370u, 0xC4D627u);  // DynRing_PrepareChain_00C4D370
    ebx = memory<u32>(ebp);
    ebx -= 3;
atC4D62D:
    { const u32 result = u32(ebx); zero = result == 0; }
    word24 = ebx;
    if (zero) goto atC4D841;
    ecx = ebp;
    enter(c, entry - 0x34, 0xC41230u, 0xC4D640u);  // DynRing_TestPrevious_00C41230
    if (eax == 0) goto atC4D735;
    ecx = memory<u32>(ebp + 0x34);
    edx = memory<u32>(ebp + 0x18);
    eax = memory<u32>(edx + ecx * 4);
    memory<u32>(ebp + 0x34) = eax;
    ecx = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(edi + 8);
    esi = ecx;
    esi -= ecx;
    esi = u32(s32(esi) >> 2);
    if (edx != eax) goto atC4D6F9;
    eax = eax + eax + 1;
    ecx = eax * 4;
    word38 = ecx;
    memory<u32>(edi + 8) = eax;
    enter(c, entry - 0x38, 0xBF55BEu, 0xC4D67Fu);  // operator_new
    ebx = eax;
    eax = 0;
    { const u32 result = u32(esi); carry = false; zero = result == 0; }
    if (carry || zero) goto atC4D6A5;
    ecx = ebx;
atC4D690:
    if (ecx == 0) goto atC4D69B;
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + eax * 4);
    memory<u32>(ecx) = edx;
atC4D69B:
    eax += 1;
    ecx += 4;
    if (eax < esi) goto atC4D690;
atC4D6A5:
    eax = ebx + esi * 4;
    if (eax == 0) goto atC4D6B1;
    ecx = memory<u32>(ebp + 0x34);
    memory<u32>(eax) = ecx;
atC4D6B1:
    if (esi >= memory<u32>(edi + 4)) goto atC4D6D8;
    ecx = 0xFFFFFFFCu;
    eax += 4;
    ecx -= ebx;
atC4D6C0:
    if (eax == 0) goto atC4D6CD;
    edx = memory<u32>(edi);
    edx += ecx;
    edx = memory<u32>(edx + eax);
    memory<u32>(eax) = edx;
atC4D6CD:
    esi += 1;
    eax += 4;
    if (esi < memory<u32>(edi + 4)) goto atC4D6C0;
atC4D6D8:
    eax = memory<u32>(edi);
    if (eax == 0) goto atC4D6E7;
    word38 = eax;
    enter(c, entry - 0x38, 0xBF6989u, 0xC4D6E4u);  // _free_00bf6989
atC4D6E7:
    memory<u32>(edi + 4) += 1;
    memory<u32>(edi) = ebx;
    ebx = word24;
    ebx -= 1;
    goto atC4D62D;
atC4D6F9:
    eax = ecx + edx * 4;
    if (eax == 0) goto atC4D705;
    ecx = memory<u32>(eax - 4);
    memory<u32>(eax) = ecx;
atC4D705:
    eax = memory<u32>(edi + 4);
    eax -= 1;
    if (eax <= esi) goto atC4D721;
atC4D710:
    edx = memory<u32>(edi);
    ecx = edx + eax * 4;
    edx = memory<u32>(ecx - 4);
    eax -= 1;
    { const u32 left = eax, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(ecx) = edx;
    if (!carry && !zero) goto atC4D710;
atC4D721:
    ecx = memory<u32>(ebp + 0x34);
    eax = memory<u32>(edi);
    memory<u32>(eax + esi * 4) = ecx;
    memory<u32>(edi + 4) += 1;
    ebx -= 1;
    goto atC4D62D;
atC4D735:
    ecx = ebp;
    enter(c, entry - 0x34, 0xC41190u, 0xC4D73Cu);  // DynRing_TestNext_00C41190
    if (eax == 0) goto atC4D7BA;
    edx = memory<u32>(ebp + 0x30);
    eax = memory<u32>(ebp + 0xC);
    ecx = memory<u32>(eax + edx * 4);
    memory<u32>(ebp + 0x30) = ecx;
    eax = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) != eax) goto atC4D79D;
    eax = eax + eax + 2;
    edx = eax * 4;
    word38 = edx;
    memory<u32>(edi + 8) = eax;
    enter(c, entry - 0x38, 0xBF55BEu, 0xC4D768u);  // operator_new
    esi = eax;
    eax = 0;
    if (memory<u32>(edi + 4) <= eax) goto atC4D78C;
    ecx = esi;
atC4D776:
    if (ecx == 0) goto atC4D781;
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + eax * 4);
    memory<u32>(ecx) = edx;
atC4D781:
    eax += 1;
    ecx += 4;
    if (eax < memory<u32>(edi + 4)) goto atC4D776;
atC4D78C:
    eax = memory<u32>(edi);
    if (eax == 0) goto atC4D79B;
    word38 = eax;
    enter(c, entry - 0x38, 0xBF6989u, 0xC4D798u);  // _free_00bf6989
atC4D79B:
    memory<u32>(edi) = esi;
atC4D79D:
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(edi);
    eax = ecx + eax * 4;
    if (eax == 0) goto atC4D7AE;
    edx = memory<u32>(ebp + 0x30);
    memory<u32>(eax) = edx;
atC4D7AE:
    memory<u32>(edi + 4) += 1;
    ebx -= 1;
    goto atC4D62D;
atC4D7BA:
    eax = memory<u32>(ebp + 0x30);
    ecx = memory<u32>(ebp + 0x34);
    word24 = eax;
    eax = memory<u32>(ebp + 0x4C);
    { const u32 left = memory<u32>(ebp + 0x48), right = eax, result = u32(left - right); zero = result == 0; }
    word14 = ecx;
    if (!zero) goto atC4D823;
    eax = eax + eax + 2;
    edx = eax * 8;
    word38 = edx;
    memory<u32>(ebp + 0x4C) = eax;
    enter(c, entry - 0x38, 0xBF55BEu, 0xC4D7E4u);  // operator_new
    esi = eax;
    eax = 0;
    if (memory<u32>(ebp + 0x48) <= eax) goto atC4D810;
    ecx = esi;
atC4D7F2:
    if (ecx == 0) goto atC4D805;
    edx = memory<u32>(ebp + 0x44);
    ebx = memory<u32>(edx + eax * 8);
    memory<u32>(ecx) = ebx;
    edx = memory<u32>(edx + eax * 8 + 4);
    memory<u32>(ecx + 4) = edx;
atC4D805:
    eax += 1;
    ecx += 8;
    if (eax < memory<u32>(ebp + 0x48)) goto atC4D7F2;
atC4D810:
    eax = memory<u32>(ebp + 0x44);
    if (eax == 0) goto atC4D820;
    word38 = eax;
    enter(c, entry - 0x38, 0xBF6989u, 0xC4D81Du);  // _free_00bf6989
atC4D820:
    memory<u32>(ebp + 0x44) = esi;
atC4D823:
    eax = memory<u32>(ebp + 0x48);
    ecx = memory<u32>(ebp + 0x44);
    eax = ecx + eax * 8;
    if (eax == 0) goto atC4D83D;
    edx = word14;
    ecx = word24;
    memory<u32>(eax) = edx;
    memory<u32>(eax + 4) = ecx;
atC4D83D:
    memory<u32>(ebp + 0x48) += 1;
atC4D841:
    eax = memory<u32>(ebp + 0xC);
    edx = memory<u32>(ebp + 0x34);
    ecx = memory<u32>(ebp + 0x30);
    memory<u32>(eax + edx * 4) = ecx;
    eax = memory<u32>(ebp + 0x18);
    ecx = memory<u32>(ebp + 0x34);
    edx = memory<u32>(ebp + 0x30);
    memory<u32>(eax + edx * 4) = ecx;
    ecx = arg2;
    eax = memory<u32>(ecx + 8);
    if (memory<u32>(ecx + 4) != eax) goto atC4D907;
    eax = eax + eax + 2;
    edx = eax + eax * 2;
    edx += edx;
    edx += edx;
    word38 = edx;
    memory<u32>(ecx + 8) = eax;
    enter(c, entry - 0x38, 0xBF55BEu, 0xC4D87Du);  // operator_new
    edx = arg2;
    esi = 0;
    { const u32 left = memory<u32>(edx + 4), right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = eax;
    word20 = ebx;
    word24 = esi;
    if (carry || zero) goto atC4D8EE;
atC4D895:
    eax = esi + esi * 2;
    eax += eax;
    eax += eax;
    ecx = eax + ebx;
    word1C = eax;
    word18 = ecx;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto atC4D8CB;
    ebx = memory<u32>(edx);
    ebx += eax;
    esi = ecx;
    enter(c, entry - 0x34, 0x40D7B0u, 0xC4D8BBu);  // DYN_Vector4_CopyConstruct_0040D7B0
    ebx = word20;
    eax = word1C;
    esi = word24;
    edx = arg2;
atC4D8CB:
    ecx = memory<u32>(edx);
    ecx += eax;
    ecx = memory<u32>(ecx);
    if (ecx == 0) goto atC4D8E2;
    word38 = ecx;
    enter(c, entry - 0x38, 0xBF6989u, 0xC4D8DBu);  // _free_00bf6989
    edx = arg2;
atC4D8E2:
    esi += 1;
    { const u32 left = esi, right = memory<u32>(edx + 4), result = u32(left - right); carry = left < right; }
    word24 = esi;
    if (carry) goto atC4D895;
atC4D8EE:
    eax = memory<u32>(edx);
    if (eax == 0) goto atC4D901;
    word38 = eax;
    enter(c, entry - 0x38, 0xBF6989u, 0xC4D8FAu);  // _free_00bf6989
    edx = arg2;
atC4D901:
    ecx = arg2;
    memory<u32>(edx) = ebx;
atC4D907:
    eax = memory<u32>(ecx + 4);
    edx = memory<u32>(ecx);
    eax = eax + eax * 2;
    esi = edx + eax * 4;
    word18 = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atC4D92A;
    ebx = edi;
    enter(c, entry - 0x34, 0x40D7B0u, 0xC4D926u);  // DYN_Vector4_CopyConstruct_0040D7B0
    ecx = arg2;
atC4D92A:
    part<u8>(word4, 0) = u8(4);
    memory<u32>(ecx + 4) += 1;
    eax = 2;
    eax -= memory<u32>(ebp + 0x28);
    memory<u32>(ebp) += eax;
    if (memory<u32>(edi + 4) == 0) goto atC4D94B;
    memory<u32>(edi + 4) = 0;
atC4D94B:
    ecx = memory<u32>(ebp + 0x30);
    memory<u32>(ebp + 4) = ecx;
    if (s32(memory<u32>(ebp)) >= 3) goto atC4D620;
atC4D95B:
    ecx = wordC;
    edi = word34;
    esi = word30;
    eax = ebp;
    ebp = word2C;
    ebx = word28;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// CE0AA0 function_CE0AA0
void enter_CE0AA0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8BE5Cu;
    { leaveTo(c, entry, 0xABC290u); return; }  // GuiCurvePool_Destroy
}

// CE0AB0 function_CE0AB0
void enter_CE0AB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8BEACu;
    { leaveTo(c, entry, 0xABEAA0u); return; }  // GuiSectionPool_Destroy
}

// CE0AC0 function_CE0AC0
void enter_CE0AC0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8BEFCu;
    { leaveTo(c, entry, 0xAC1DB0u); return; }  // GuiLinePool_Destroy
}

// CE0AD0 GuiObjectPool_DestroyGlobal
void enter_CE0AD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8BF50u;
    { leaveTo(c, entry, 0xAC4670u); return; }  // GuiObjectPool_Destroy
}

// CE0AE0 GuiGroupPool_DestroyGlobal
void enter_CE0AE0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8BFA0u;
    { leaveTo(c, entry, 0xAC71A0u); return; }  // GuiGroupPool_Destroy
}

// CE0AF0 function_CE0AF0
void enter_CE0AF0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C004u;
    { leaveTo(c, entry, 0xAC7FE0u); return; }  // GuiScrollbarPool_Destroy
}

// CE0B00 function_CE0B00
void enter_CE0B00(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C050u;
    { leaveTo(c, entry, 0xAC94C0u); return; }  // GuiGridPool_Destroy
}

// CE0B10 function_CE0B10
void enter_CE0B10(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C09Cu;
    { leaveTo(c, entry, 0xACBF70u); return; }  // GuiModelPool_Destroy
}

// CE0B20 function_CE0B20
void enter_CE0B20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C0ECu;
    { leaveTo(c, entry, 0xACD2F0u); return; }  // GuiSoundPool_Destroy
}

// CE0B30 function_CE0B30
void enter_CE0B30(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C13Cu;
    { leaveTo(c, entry, 0xACE3E0u); return; }  // GuiClipBoxPool_Destroy
}

// CE0B40 function_CE0B40
void enter_CE0B40(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C188u;
    { leaveTo(c, entry, 0xACF490u); return; }  // GuiFrameBoxPool_Destroy
}

// CE0B50 function_CE0B50
void enter_CE0B50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C1D4u;
    { leaveTo(c, entry, 0xAD31F0u); return; }  // GuiAnimIconPool_Destroy
}

// CE0B60 function_CE0B60
void enter_CE0B60(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C228u;
    { leaveTo(c, entry, 0xAE12F0u); return; }  // BushGroupModelPool_Destroy
}

// CE0B70 StaticNativeTracelinePool_DestroyAtExit
void enter_CE0B70(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8C288u;
    { leaveTo(c, entry, 0xAF1C70u); return; }  // NativeTracelinePool_Destroy
}

// CE0B90 Static_DestroyParticleModelPool
void enter_CE0B90(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8D2D0u;
    { leaveTo(c, entry, 0xAF5FF0u); return; }  // NativeParticleModelPool_Destroy
}

// CE0BE0 ParticleParameterPool_StaticDestroy
void enter_CE0BE0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8D344u;
    { leaveTo(c, entry, 0xB002C0u); return; }  // Pool128x16_Destroy
}

// CE0BF0 NativeMaterialPool_DestroyStatic
void enter_CE0BF0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8D3ACu;
    { leaveTo(c, entry, 0xB180D0u); return; }  // NativeMaterialPool_Destroy
}

// CE0C00 NativeMaterialParameterPool_DestroyStatic
void enter_CE0C00(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF8D3E4u;
    { leaveTo(c, entry, 0xB18470u); return; }  // NativeMaterialParameterPool_Destroy
}

// CE0C90 D3D9SurfacePool_StaticDestroy
void enter_CE0C90(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108DB00u;
    { leaveTo(c, entry, 0xB3E2B0u); return; }  // D3D9SurfacePool_Destroy
}

// CE0CA0 D3D9Texture2DPool_StaticDestroy
void enter_CE0CA0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108DB38u;
    { leaveTo(c, entry, 0xB3E430u); return; }  // D3D9Texture2DPool_Destroy
}

// CE0CB0 Static_DestroyCubeTexturePool
void enter_CE0CB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108DB70u;
    { leaveTo(c, entry, 0xB3E5B0u); return; }  // CubeTexturePool_Destroy
}

// CE0CC0 Static_DestroyVolumeTexturePool
void enter_CE0CC0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108DBA8u;
    { leaveTo(c, entry, 0xB3E2B0u); return; }  // D3D9SurfacePool_Destroy
}

// CE0CD0 MaterialPassPool_StaticShutdown
void enter_CE0CD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FBF8u;
    { leaveTo(c, entry, 0xB40980u); return; }  // MaterialPassPool_Destroy
}

// CE0CE0 VertexDeclarationPool_StaticShutdown
void enter_CE0CE0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FD38u;
    { leaveTo(c, entry, 0xB47DF0u); return; }  // VertexDeclarationPool_Destroy
}

// CE0CF0 HardwareVertexLayoutPool_StaticShutdown
void enter_CE0CF0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FD70u;
    { leaveTo(c, entry, 0xB47F70u); return; }  // HardwareVertexLayoutPool_Destroy
}

// CE0D00 PhysicalIndexBufferPool_StaticShutdown
void enter_CE0D00(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FDA8u;
    { leaveTo(c, entry, 0xB4A190u); return; }  // PhysicalBufferPool_Destroy
}

// CE0D10 PhysicalVertexBufferPool_StaticShutdown
void enter_CE0D10(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FDE0u;
    { leaveTo(c, entry, 0xB4A190u); return; }  // PhysicalBufferPool_Destroy
}

// CE0D20 LogicalVertexBufferPool_StaticShutdown
void enter_CE0D20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FE18u;
    { leaveTo(c, entry, 0xB4A310u); return; }  // LogicalVertexBufferPool_Destroy
}

// CE0D30 LogicalIndexBufferPool_StaticShutdown
void enter_CE0D30(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FE50u;
    { leaveTo(c, entry, 0xB4A490u); return; }  // LogicalIndexBufferPool_Destroy
}

// CE0D40 Static_DestroyHardwareLayoutPool
void enter_CE0D40(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FE9Cu;
    { leaveTo(c, entry, 0xB60270u); return; }  // HardwareVertexLayoutPool_Destroy_00b60270
}

// CE0D50 ShaderStateListPool_StaticShutdown
void enter_CE0D50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FEE4u;
    { leaveTo(c, entry, 0xB62500u); return; }  // ShaderStateListPool_Destroy
}

// CE0E20 Static_DestroyNodePool
void enter_CE0E20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FF58u;
    { leaveTo(c, entry, 0xB6E3D0u); return; }  // NativeNodePool_Destroy
}

// CE0E40 MeshObjectPool_DestroyStatic
void enter_CE0E40(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x108FFF8u;
    { leaveTo(c, entry, 0xB72CE0u); return; }  // MeshObjectPool_Destroy
}

// CE0E50 NativeModelPool_StaticDestroy
void enter_CE0E50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x1090054u;
    { leaveTo(c, entry, 0xB74690u); return; }  // NativeModelPool_Destroy
}

// CE0E60 ModelBase_DestroyStaticNodePool
void enter_CE0E60(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x109008Cu;
    { leaveTo(c, entry, 0xB6E3D0u); return; }  // NativeNodePool_Destroy
}

// CE0EA0 PointLightPool_DestroyStatic
void enter_CE0EA0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x109011Cu;
    { leaveTo(c, entry, 0xB7B110u); return; }  // PointLightPool_Destroy
}

// CE0EB0 DirectionalLightPool_AtExitDestroy
void enter_CE0EB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x1090154u;
    { leaveTo(c, entry, 0xB7B230u); return; }  // DirectionalLightPool_Destroy
}

// CE0EC0 DrawSectionPool_DestroyStatic
void enter_CE0EC0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x10901D4u;
    { leaveTo(c, entry, 0xB858F0u); return; }  // DrawSectionPool_Destroy
}

// CE0ED0 DestroyStaticNativeHierarchyPool
void enter_CE0ED0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x109022Cu;
    { leaveTo(c, entry, 0xB18470u); return; }  // NativeMaterialParameterPool_Destroy
}

// CE0F00 GroupPool_DestroyStatic
void enter_CE0F00(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x10902F4u;
    { leaveTo(c, entry, 0xB8EC80u); return; }  // GroupPool_Destroy
}

// CE0F90 Static_DestroyTracerPool
void enter_CE0F90(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x109049Cu;
    { leaveTo(c, entry, 0xBABDD0u); return; }  // NativeTracerPool_Destroy
}

// CE0FD0 function_CE0FD0
void enter_CE0FD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x10909BCu;
    { leaveTo(c, entry, 0xBC27C0u); return; }  // WaterdropsPool_Destroy
}

// CE0FE0 function_CE0FE0
void enter_CE0FE0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x10909F4u;
    { leaveTo(c, entry, 0xBC4FB0u); return; }  // CloudRenderModelPool_Destroy
}

// CE0FF0 function_CE0FF0
void enter_CE0FF0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x1090A2Cu;
    { leaveTo(c, entry, 0xBC5B20u); return; }  // CloudPlaneModelPool_Destroy
}

// CE1000 function_CE1000
void enter_CE1000(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x1090A68u;
    { leaveTo(c, entry, 0xBC6D10u); return; }  // LightningModelPool_Destroy
}

// CE1040 WeakHandlePool_DestroyStatic
void enter_CE1040(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0x109CE94u;
    { leaveTo(c, entry, 0xB002C0u); return; }  // Pool128x16_Destroy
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
    {0x0042A0E0, "lanef_plain", "STL_Pod10Vector_InsertN", enter_42A0E0},
    {0x00459CE0, "lanef_plain", "STL_CheckedFloatVector_InsertCount", enter_459CE0},
    {0x004951A0, "lanef_plain", "STL_Vector_Assign_4951A0", enter_4951A0},
    {0x004C4600, "lanef_plain", "thunk_BSP_GameList_DestroyStorage", enter_4C4600},
    {0x004C8BF0, "lanef_plain", "thunk_BSP_GameParticipantPairs_DestroyStorage", enter_4C8BF0},
    {0x005E10F0, "lanef_plain", "MultiGameLobbyScreen_CollectChildren", enter_5E10F0},
    {0x006C71E0, "lanef_plain", "function_6C71E0", enter_6C71E0},
    {0x0073FF50, "lanef_plain", "DecalBatch_EnsureVertexCapacity", enter_73FF50},
    {0x00740EE0, "lanef_plain", "function_740EE0", enter_740EE0},
    {0x00A613E0, "lanef_plain", "function_A613E0", enter_A613E0},
    {0x00A616D0, "lanef_plain", "function_A616D0", enter_A616D0},
    {0x00A645C0, "lanef_plain", "function_A645C0", enter_A645C0},
    {0x00A64780, "lanef_plain", "function_A64780", enter_A64780},
    {0x00A66850, "lanef_plain", "function_A66850", enter_A66850},
    {0x00A8ECB0, "lanef_plain", "DirectionalShadow_FitAndSubmitView_Unreferenced", enter_A8ECB0},
    {0x00AA34A0, "lanef_plain", "STL_UnguardedPartition_WidgetByName", enter_AA34A0},
    {0x00B669C0, "lanef_plain", "LuaStateOwner_Panic", enter_B669C0},
    {0x00C41230, "lanef_plain", "DynRing_TestPrevious", enter_C41230},
    {0x00C4D5A0, "lanef_plain", "DynRing_ConstructOwner", enter_C4D5A0},
    {0x00CE0AA0, "lanef_plain", "function_CE0AA0", enter_CE0AA0},
    {0x00CE0AB0, "lanef_plain", "function_CE0AB0", enter_CE0AB0},
    {0x00CE0AC0, "lanef_plain", "function_CE0AC0", enter_CE0AC0},
    {0x00CE0AD0, "lanef_plain", "GuiObjectPool_DestroyGlobal", enter_CE0AD0},
    {0x00CE0AE0, "lanef_plain", "GuiGroupPool_DestroyGlobal", enter_CE0AE0},
    {0x00CE0AF0, "lanef_plain", "function_CE0AF0", enter_CE0AF0},
    {0x00CE0B00, "lanef_plain", "function_CE0B00", enter_CE0B00},
    {0x00CE0B10, "lanef_plain", "function_CE0B10", enter_CE0B10},
    {0x00CE0B20, "lanef_plain", "function_CE0B20", enter_CE0B20},
    {0x00CE0B30, "lanef_plain", "function_CE0B30", enter_CE0B30},
    {0x00CE0B40, "lanef_plain", "function_CE0B40", enter_CE0B40},
    {0x00CE0B50, "lanef_plain", "function_CE0B50", enter_CE0B50},
    {0x00CE0B60, "lanef_plain", "function_CE0B60", enter_CE0B60},
    {0x00CE0B70, "lanef_plain", "StaticNativeTracelinePool_DestroyAtExit", enter_CE0B70},
    {0x00CE0B90, "lanef_plain", "Static_DestroyParticleModelPool", enter_CE0B90},
    {0x00CE0BE0, "lanef_plain", "ParticleParameterPool_StaticDestroy", enter_CE0BE0},
    {0x00CE0BF0, "lanef_plain", "NativeMaterialPool_DestroyStatic", enter_CE0BF0},
    {0x00CE0C00, "lanef_plain", "NativeMaterialParameterPool_DestroyStatic", enter_CE0C00},
    {0x00CE0C90, "lanef_plain", "D3D9SurfacePool_StaticDestroy", enter_CE0C90},
    {0x00CE0CA0, "lanef_plain", "D3D9Texture2DPool_StaticDestroy", enter_CE0CA0},
    {0x00CE0CB0, "lanef_plain", "Static_DestroyCubeTexturePool", enter_CE0CB0},
    {0x00CE0CC0, "lanef_plain", "Static_DestroyVolumeTexturePool", enter_CE0CC0},
    {0x00CE0CD0, "lanef_plain", "MaterialPassPool_StaticShutdown", enter_CE0CD0},
    {0x00CE0CE0, "lanef_plain", "VertexDeclarationPool_StaticShutdown", enter_CE0CE0},
    {0x00CE0CF0, "lanef_plain", "HardwareVertexLayoutPool_StaticShutdown", enter_CE0CF0},
    {0x00CE0D00, "lanef_plain", "PhysicalIndexBufferPool_StaticShutdown", enter_CE0D00},
    {0x00CE0D10, "lanef_plain", "PhysicalVertexBufferPool_StaticShutdown", enter_CE0D10},
    {0x00CE0D20, "lanef_plain", "LogicalVertexBufferPool_StaticShutdown", enter_CE0D20},
    {0x00CE0D30, "lanef_plain", "LogicalIndexBufferPool_StaticShutdown", enter_CE0D30},
    {0x00CE0D40, "lanef_plain", "Static_DestroyHardwareLayoutPool", enter_CE0D40},
    {0x00CE0D50, "lanef_plain", "ShaderStateListPool_StaticShutdown", enter_CE0D50},
    {0x00CE0E20, "lanef_plain", "Static_DestroyNodePool", enter_CE0E20},
    {0x00CE0E40, "lanef_plain", "MeshObjectPool_DestroyStatic", enter_CE0E40},
    {0x00CE0E50, "lanef_plain", "NativeModelPool_StaticDestroy", enter_CE0E50},
    {0x00CE0E60, "lanef_plain", "ModelBase_DestroyStaticNodePool", enter_CE0E60},
    {0x00CE0EA0, "lanef_plain", "PointLightPool_DestroyStatic", enter_CE0EA0},
    {0x00CE0EB0, "lanef_plain", "DirectionalLightPool_AtExitDestroy", enter_CE0EB0},
    {0x00CE0EC0, "lanef_plain", "DrawSectionPool_DestroyStatic", enter_CE0EC0},
    {0x00CE0ED0, "lanef_plain", "DestroyStaticNativeHierarchyPool", enter_CE0ED0},
    {0x00CE0F00, "lanef_plain", "GroupPool_DestroyStatic", enter_CE0F00},
    {0x00CE0F90, "lanef_plain", "Static_DestroyTracerPool", enter_CE0F90},
    {0x00CE0FD0, "lanef_plain", "function_CE0FD0", enter_CE0FD0},
    {0x00CE0FE0, "lanef_plain", "function_CE0FE0", enter_CE0FE0},
    {0x00CE0FF0, "lanef_plain", "function_CE0FF0", enter_CE0FF0},
    {0x00CE1000, "lanef_plain", "function_CE1000", enter_CE1000},
    {0x00CE1040, "lanef_plain", "WeakHandlePool_DestroyStatic", enter_CE1040},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_fix
extern "C" const x32::Fn k3a_0042A0E0 = game::lanef_plain_fix::enter_42A0E0; extern "C" void k3_0042A0E0(x32::Cpu& c) { k3a_0042A0E0(c); }   // K3 direct target (lane F 17.12)
extern "C" const x32::Fn k3a_004951A0 = game::lanef_plain_fix::enter_4951A0; extern "C" void k3_004951A0(x32::Cpu& c) { k3a_004951A0(c); }   // K3 direct target (lane F 17.12)
extern "C" const x32::Fn k3a_00AA34A0 = game::lanef_plain_fix::enter_AA34A0; extern "C" void k3_00AA34A0(x32::Cpu& c) { k3a_00AA34A0(c); }   // K3 direct target (lane F 17.12)
extern "C" const x32::Fn k3a_00C41230 = game::lanef_plain_fix::enter_C41230; extern "C" void k3_00C41230(x32::Cpu& c) { k3a_00C41230(c); }   // K3 direct target (lane F 17.12)
