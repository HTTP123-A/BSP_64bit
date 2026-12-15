// xphysicsc5c710_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc5c710_lc2_calls.h"
#include "../auto/plain_support.h"

namespace game::xphysicsc5c710_lc2 {
namespace {
// C5C710
// to be polished: plain form, because: instruction rdtsc
void enter_C5C710(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ecx;
    word8 = ebx;
    wordC = ebp;
    word10 = esi;
    ebx = eax;
    eax = memory<u32>(0x109E9F8u);
    { const u32 left = memory<u32>(eax + 0x74), right = 0, result = u32(left - right); zero = result == 0; }
    word14 = edi;
    edi = eax + 0x74;
    if (!zero) goto atC5C73B;
    esi = memory<u32>(eax + 4);
    word18 = 0x1Au;
    word1C = 0xD79F04u;  // "SolveConstraints"
    enter(c, entry - 0x1C, 0xC50390u, 0xC5C734u);  // Dyn_ProfileNode_AppendChild_00C50390
    memory<u32>(edi) = eax;
    eax = memory<u32>(0x109E9F8u);
atC5C73B:
    esi = memory<u32>(edi);
    ecx = memory<u32>(eax + 4);
    memory<u32>(esi) = ecx;
    memory<u32>(eax + 4) = esi;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    ebp = edx;
    edx = memory<u32>(ebx);
    edi = eax;
    eax = memory<u32>(edx + 0x38);
    if (s32(eax) <= 0) goto atC5C76A;
    word4 = eax;
atC5C758:
    word18 = ebx;
    enter(c, entry - 0x18, 0xC431D0u, 0xC5C75Eu);  // Dyn_LCPSolver2_SolveNormalRows
    enter(c, entry - 0x14, 0xC42ED0u, 0xC5C763u);  // Dyn_LCPSolver2_SolveFrictionRows
    { const u32 left = word4, right = 1, result = u32(left - right); word4 = result; zero = result == 0; }
    if (!zero) goto atC5C758;
atC5C76A:
    edx = ebx;
    enter(c, entry - 0x14, 0xC37C40u, 0xC5C771u);  // Dyn_LCPSolver2_WriteBackVelocities
    word18 = ebx;
    enter(c, entry - 0x18, 0xC350C0u, 0xC5C777u);  // Dyn_LCPSolver2_StoreContactImpulses
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    { const u32 left = eax, right = edi, result = u32(left - right); eax = result; carry = left < right; }
    edx = edx - ebp - u32(carry);
    { const u32 left = memory<u32>(esi + 0x38), right = eax, result = u32(left + right); memory<u32>(esi + 0x38) = result; carry = result < left; }
    memory<u32>(esi + 0x30) = eax;
    eax = memory<u32>(0x109E9F8u);
    memory<u32>(esi + 0x3C) = memory<u32>(esi + 0x3C) + edx + u32(carry);
    memory<u32>(esi + 0x34) = edx;
    memory<u32>(esi + 0x40) += 1;
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    edi = word14;
    esi = word10;
    ebp = wordC;
    memory<u32>(eax + 4) = edx;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xC5C710, "lanec_physics", "Dyn_LCPSolver_SolveGroupConstraints", enter_C5C710},
};
const bool installed = install(rows);
}  // namespace
}
