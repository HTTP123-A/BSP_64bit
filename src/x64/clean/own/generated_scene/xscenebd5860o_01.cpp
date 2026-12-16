// xscenebd5860o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebd5860o_calls.h"
#include "../auto/plain_support.h"

namespace game::xscenebd5860o {
namespace {
// BD5860
// to be polished: plain form, because: plain form asked for
void enter_BD5860(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0xC);
    word8 = eax;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D68340;
    enter(c, entry - 8, game::exe::fn::mission::closeFile, game::exe::fn::files::BSP_StdioFileStream_Destroy + 0x12);
    memory<u32>(esi) = game::exe::var::rdata::rdata_CE3784;
    esi = word4;
    c.esp = entry + 4; return;
}

// BD5D20
// to be polished: plain form, because: plain form asked for
void enter_BD5D20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0xC);
    word8 = eax;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D68340;
    enter(c, entry - 8, game::exe::fn::mission::closeFile, game::exe::fn::scene::fn_BD5D20 + 0x12);
    { const u8 result = u8(part<u8>(arg1, 0) & 1); zero = result == 0; }
    memory<u32>(esi) = game::exe::var::rdata::rdata_CE3784;
    if (zero) goto atBD5D4B;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::fn_BD5D20 + 0x28);  // _free
atBD5D4B:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_StdioFileStream_Destroy), "auto_scene", "StdioFileStream_Destroy", enter_BD5860},
    {s32(game::exe::fn::scene::fn_BD5D20), "auto_scene", "sub_BD5D20", enter_BD5D20},
};
const bool installed = install(rows);
}  // namespace
}
