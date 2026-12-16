// xphysicsc5c7a0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc5c7a0_lc2_calls.h"
#include "../auto/plain_support.h"

namespace game::xphysicsc5c7a0_lc2 {
namespace {
// C5C7A0
// to be polished: plain form, because: instruction rdtsc
void enter_C5C7A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, overflow = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word18 = memory<u32>(entry - 0x18), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::Dyn_LCPSolver_PreStepGroup;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::data::data_109E9F8);
    { const u32 left = memory<u32>(eax + 0x70), right = 0, result = u32(left - right); zero = result == 0; }
    word2C = ebx;
    ebx = eax + 0x70;
    word30 = ebp;
    word34 = esi;
    if (!zero) goto atC5C7DF;
    esi = memory<u32>(eax + 4);
    word38 = 0x19u;
    word3C = game::exe::var::text::SolverPreStep;  // "SolverPreStep"
    enter(c, entry - 0x3C, game::exe::fn::other::Dyn_ProfileNode_AppendChild_00C50390, game::exe::fn::other::Dyn_LCPSolver_PreStepGroup + 0x38);  // Dyn_ProfileNode_AppendChild_00C50390
    memory<u32>(ebx) = eax;
    eax = memory<u32>(game::exe::var::data::data_109E9F8);
atC5C7DF:
    ebp = memory<u32>(ebx);
    ecx = memory<u32>(eax + 4);
    memory<u32>(ebp) = ecx;
    word18 = ebp;
    memory<u32>(eax + 4) = ebp;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    ebx = eax;
    word24 = edx;
    word28 = ebx;
    edx = arg1;
    word4 = 0;
    esi = edi;
    memory<u32>(edi + 0xEA68) = edx;
    enter(c, entry - 0x34, game::exe::fn::other::Dyn_LCPSolver2_SizeManifoldRowBlock, game::exe::fn::other::Dyn_LCPSolver_PreStepGroup + 0x73);  // Dyn_LCPSolver2_SizeManifoldRowBlock
    fpu.push(part<float>(arg2, 0));
    word38 = ecx;
    part<float>(word38, 0) = float(fpu.pop());
    word3C = edi;
    enter(c, entry - 0x3C, game::exe::fn::other::Dyn_LCPSolver2_BuildConstraintRows, game::exe::fn::other::Dyn_LCPSolver_PreStepGroup + 0x81);  // Dyn_LCPSolver2_BuildConstraintRows
    esi = memory<u32>(edi + 4);
    memory<u32>(edi + 0xEAC0) = esi;
    if (s32(esi) <= s32(memory<u32>(edi + 0xEA70))) goto atC5C86C;
    eax = memory<u32>(edi + 0xEA6C);
    if (eax == 0) goto atC5C845;
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::crt::free, game::exe::fn::other::Dyn_LCPSolver_PreStepGroup + 0xA2);  // _free_00bf6989
atC5C845:
    ecx = 0;
    eax = esi;
    edx = 0x30u;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    word38 = ecx;
    enter(c, entry - 0x38, game::exe::fn::memory::takeBytes, game::exe::fn::other::Dyn_LCPSolver_PreStepGroup + 0xBD);  // operator_new
    memory<u32>(edi + 0xEA6C) = eax;
    memory<u32>(edi + 0xEA70) = esi;
atC5C86C:
    eax = memory<u32>(edi + 0xEA70);
    edx = 0;
    if (s32(eax) <= 0) goto atC5C8F3;
    x0 = {};
    ecx = 0;
    ecx = ecx;
atC5C880:
    eax = memory<u32>(edi + 0xEA6C);
    memory<u32>(eax + ecx + 8) = x0.u[0];
    memory<u32>(eax + ecx + 4) = x0.u[0];
    memory<u32>(eax + ecx) = x0.u[0];
    eax += ecx;
    eax = memory<u32>(edi + 0xEA6C);
    memory<u32>(eax + ecx + 0x14) = x0.u[0];
    memory<u32>(eax + ecx + 0x10) = x0.u[0];
    memory<u32>(eax + ecx + 0xC) = x0.u[0];
    eax = eax + ecx + 0xC;
    eax = memory<u32>(edi + 0xEA6C);
    eax = eax + ecx + 0x24;
    memory<u32>(eax + 8) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(eax) = x0.u[0];
    eax = memory<u32>(edi + 0xEA6C);
    eax = eax + ecx + 0x18;
    edx += 1;
    memory<u32>(eax + 8) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(eax) = x0.u[0];
    ecx += 0x30u;
    if (s32(edx) < s32(memory<u32>(edi + 0xEA70))) goto atC5C880;
atC5C8F3:
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::other::Dyn_LCPSolver2_ApplyWarmStart, game::exe::fn::other::Dyn_LCPSolver_PreStepGroup + 0x15A);  // Dyn_LCPSolver2_ApplyWarmStart
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    { const u32 left = eax, right = ebx, result = u32(left - right); eax = result; carry = left < right; }
    edx = edx - word24 - u32(carry);
    { const u32 left = memory<u32>(ebp + 0x38), right = eax, result = u32(left + right); memory<u32>(ebp + 0x38) = result; carry = result < left; }
    memory<u32>(ebp + 0x30) = eax;
    eax = memory<u32>(game::exe::var::data::data_109E9F8);
    memory<u32>(ebp + 0x3C) = memory<u32>(ebp + 0x3C) + edx + u32(carry);
    memory<u32>(ebp + 0x34) = edx;
    memory<u32>(ebp + 0x40) += 1;
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = wordC;
    esi = word34;
    ebp = word30;
    memory<u32>(eax + 4) = edx;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word2C;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Dyn_LCPSolver_PreStepGroup), "lanec_physics", "Dyn_LCPSolver_PreStepGroup", enter_C5C7A0},
};
const bool installed = install(rows);
}  // namespace
}
