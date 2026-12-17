// xsharedb64780o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedb64780o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedb64780o {
namespace {
// B64780
// to be polished: plain form, because: plain form asked for
void enter_B64780(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    { const u32 bits = memory<u32>(edx); x0 = {}; x0.u[0] = bits; }
    eax = ecx;
    wordC = x0.u[0];
    fpu.push(part<float>(wordC, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word8, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(edx); x0 = {}; x0.u[0] = bits; }
    word4 = x0.u[0];
    fpu.push(part<float>(word4, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordC, 0) = float(fpu.pop());
    x0 = {};
    { const u32 bits = wordC; x1 = {}; x1.u[0] = bits; }
    { const u32 bits = word8; x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x3 = {}; x3.u[0] = bits; }
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 0x14) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    x3.f[0] -= x2.f[0];
    memory<u32>(eax + 4) = x2.u[0];
    memory<u32>(eax + 8) = x0.u[0];
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x3.u[0];
    memory<u32>(eax + 0x18) = x0.u[0];
    memory<u32>(eax + 0x1C) = x0.u[0];
    memory<u32>(eax + 0x20) = x0.u[0];
    memory<u32>(eax + 0x24) = x0.u[0];
    memory<u32>(eax + 0x28) = x1.u[0];
    memory<u32>(eax + 0x2C) = x0.u[0];
    memory<u32>(eax + 0x30) = x0.u[0];
    memory<u32>(eax + 0x34) = x0.u[0];
    memory<u32>(eax + 0x38) = x0.u[0];
    memory<u32>(eax + 0x3C) = x1.u[0];
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::matrix::buildRotationZ), "auto_mixed", "Matrix_BuildRotationZ", enter_B64780},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B64780 = &::game::xsharedb64780o::enter_B64780; extern "C" void k3_00B64780(x32::Cpu& c) { k3a_00B64780(c); }   // K3 direct target (batch 6: adapter of this module)
