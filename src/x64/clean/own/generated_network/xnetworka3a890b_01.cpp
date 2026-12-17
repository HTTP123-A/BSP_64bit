// xnetworka3a890b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3a890b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3a890b {
namespace {
// A3A890
// to be polished: plain form, because: plain form asked for
void enter_A3A890(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    fpu.push(part<float>(arg2, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(arg3, 0));
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    eax = eax + eax * 4;
    eax = ecx + eax * 4 + 8;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = arg4; x0 = {}; x0.u[0] = bits; }
    memory<float>(eax + 8) = float(fpu.pop());
    memory<u32>(eax + 0xC) = x0.u[0];
    { const u32 bits = arg5; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x10) = x0.u[0];
    c.esp = entry + 0x18; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_NetworkConsoleSend_SetLatencyProfile), "auto_network", "NetworkConsoleSend_SetLatencyProfile", enter_A3A890},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3A890 = &::game::xnetworka3a890b::enter_A3A890; extern "C" void k3_00A3A890(x32::Cpu& c) { k3a_00A3A890(c); }   // K3 direct target (batch 6: adapter of this module)
