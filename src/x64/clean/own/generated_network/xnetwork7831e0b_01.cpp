// xnetwork7831e0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7831e0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork7831e0b {
namespace {
// 7831E0
// to be polished: plain form, because: plain form asked for
void enter_7831E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = memory<u32>(ecx + 0xD54);
    ecx = memory<u32>(eax + 0x10);
    fpu.push(memory<float>(eax + 0x14));
    edx = memory<u32>(eax + 0xC);
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + ecx * 4));
    x0.f[0] = float(s32(arg1));
    ecx = edx + ecx * 4;
    memory<float>(eax + 0x14) = float(fpu.pop());
    memory<u32>(ecx) = x0.u[0];
    ecx = memory<u32>(eax + 0x10);
    edx = memory<u32>(eax + 0xC);
    fpu.push(memory<float>(edx + ecx * 4));
    ecx += 1;
    { const u32 left = ecx, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x14));
    memory<u32>(eax + 0x10) = ecx;
    memory<float>(eax + 0x14) = float(fpu.pop());
    if (!zero) goto at783223;
    memory<u32>(eax + 0x10) = 0;
at783223:
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ai::BSP_SessionTargetHistory_AppendSigned), "auto_network", "SessionTargetHistory_AppendSigned", enter_7831E0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007831E0 = &::game::xnetwork7831e0b::enter_7831E0; extern "C" void k3_007831E0(x32::Cpu& c) { k3a_007831E0(c); }   // K3 direct target (batch 6: adapter of this module)
