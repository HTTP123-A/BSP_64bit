// by hand: autocpp, 15.12.2026; Bink writes 60 bytes into the record
#include "ha4cc10_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha4cc10 {
namespace {
// A4CC10
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_A4CC10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    const u32 entry = c.esp;
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    word40 = esi;
    esi = ecx;
    { const u32 bits = memory<u32>(esi + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto atA4CC66;
    ecx = memory<u32>(esi + 4);
    word44 = 1;
    eax = entry - 0x38;
    word48 = eax;
    word4C = ecx;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::import::binkw32_BinkGetRealtime_12), game::exe::fn::app::BSP_MovieDecoder_EnsureFrameSeconds + 0x29);
    fpu.push(part<s32>(word34, 0));
    edx = word34;
    if (s32(edx) >= 0) goto atA4CC4B;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atA4CC4B:
    fpu.push(1.0);
    eax = word30;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    fpu.push(part<s32>(word30, 0));
    if (!less) goto atA4CC61;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atA4CC61:
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x1C) = float(fpu.pop());
atA4CC66:
    esi = word40;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_MovieDecoder_EnsureFrameSeconds), "auto_menu", "MovieDecoder_EnsureFrameSeconds", enter_A4CC10},
};
extern "C" const x32::Fn k3a_00A4CC10 = enter_A4CC10; extern "C" void k3_00A4CC10(x32::Cpu& c) { k3a_00A4CC10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
