// xrenderb33ea0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb33ea0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb33ea0b {
namespace {
// B33EA0
// to be polished: plain form, because: plain form asked for
void enter_B33EA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x3C);
    { leaveTo(c, entry, edx); return; }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_texture_tail_slot3c_00b33ea0), "auto_render", "texture_tail_slot3c", enter_B33EA0},
};
const bool installed = install(rows);
}  // namespace
}
