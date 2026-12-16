// xsharedaf00aeo_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedaf00aeo_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedaf00aeo {
namespace {
// B3CC80
// to be polished: plain form, because: plain form asked for
void enter_B3CC80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &word10 = memory<u32>(entry - 0x10);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    eax = arg1;
    word24 = esi;
    esi = ecx;
    ecx = 0;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x2C) = eax;
    if (zero) goto atB3CCCE;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 4);
    word28 = eax;
    enter(c, entry - 0x28, edx, game::exe::fn::scene::describeSurface + 0x1B);
    eax = memory<u32>(esi + 0x2C);
    ecx = memory<u32>(eax);
    edx = entry - 0x20;
    word28 = edx;
    word2C = eax;
    eax = memory<u32>(ecx + 0x30);
    enter(c, entry - 0x2C, eax, game::exe::fn::scene::describeSurface + 0x2B);
    ecx = word20;
    edx = word8;
    eax = word4;
    memory<u32>(esi + 0x18) = ecx;
    ecx = word10;
    memory<u32>(esi + 0x1C) = edx;
    memory<u32>(esi + 0x20) = eax;
    memory<u32>(esi + 0x24) = ecx;
    esi = word24;
    c.esp = entry + 8; return;
atB3CCCE:
    memory<u32>(esi + 0x18) = ecx;
    memory<u32>(esi + 0x1C) = ecx;
    memory<u32>(esi + 0x20) = ecx;
    memory<u32>(esi + 0x28) = ecx;
    memory<u32>(esi + 0x24) = ecx;
    esi = word24;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::scene::describeSurface), "auto_mixed", "D3D9Surface_InitializeBinding", enter_B3CC80},
};
const bool installed = install(rows);
}  // namespace
}
