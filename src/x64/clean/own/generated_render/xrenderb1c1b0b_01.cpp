// xrenderb1c1b0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb1c1b0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb1c1b0b {
namespace {
// B1C1B0
// to be polished: plain form, because: plain form asked for
void enter_B1C1B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool less = false;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    edi = edx;
    eax = edi - 1;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    esi = eax;
    esi = u32(s32(esi) >> 1);
    { const u32 left = memory<u32>(esp + 0x10), right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = ecx;
    if (!less) goto atB1C1FF;
    push(c, ebp);
    ebp = memory<u32>(esp + 0x18);
    esp = esp;
atB1C1D0:
    ecx = memory<u32>(ebx + esi * 4);
    edx = ebp;
    enter(c, esp, memory<u32>(esp + 0x1C), game::exe::fn::render::BSP_RenderEntries_PushHeap + 0x29);
    if (u8(eax) == 0) goto atB1C1F5;
    eax = memory<u32>(ebx + esi * 4);
    memory<u32>(ebx + edi * 4) = eax;
    eax = esi - 1;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    edi = esi;
    eax = u32(s32(eax) >> 1);
    { const u32 left = memory<u32>(esp + 0x14), right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    esi = eax;
    if (less) goto atB1C1D0;
atB1C1F5:
    memory<u32>(ebx + edi * 4) = ebp;
    ebp = pop(c);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    c.esp = esp + 0x10; return;
atB1C1FF:
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(ebx + edi * 4) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    c.esp = esp + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_RenderEntries_PushHeap), "auto_render", "RenderEntries_PushHeap", enter_B1C1B0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B1C1B0 = &::game::xrenderb1c1b0b::enter_B1C1B0; extern "C" void k3_00B1C1B0(x32::Cpu& c) { k3a_00B1C1B0(c); }   // K3 direct target (batch 6: adapter of this module)
