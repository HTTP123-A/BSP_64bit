// xscriptb65ef0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb65ef0e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscriptb65ef0e {
namespace {
// B65EF0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B65EF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    word8 = edi;
    enter(c, entry - 8, game::exe::fn::other::fn_A673D0, game::exe::fn::mission::runText + 0xC);
    eax = arg2;
    edx = arg1;
    ecx = memory<u32>(esi + 4);
    wordC = game::exe::var::text::DoBuffer;  // "DoBuffer"
    word10 = eax;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A6A160, game::exe::fn::mission::runText + 0x22);
    if (eax != 0) goto atB65F38;
    ecx = memory<u32>(esi + 4);
    wordC = eax;
    word10 = 0xFFFFFFFFu;
    edx = 0;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A680E0, game::exe::fn::mission::runText + 0x33);
    if (eax != 0) goto atB65F38;
    ecx = memory<u32>(esi + 4);
    edi = 0;
    enter(c, entry - 8, game::exe::fn::other::fn_A673D0, game::exe::fn::mission::runText + 0x41);
    eax = edi;
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
atB65F38:
    ecx = memory<u32>(esi + 4);
    edi = 1;
    enter(c, entry - 8, game::exe::fn::other::fn_A673D0, game::exe::fn::mission::runText + 0x55);
    eax = edi;
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::runText), "auto_script", "LuaStateOwner_DoBufferProtected", enter_B65EF0},
};
const bool installed = install(rows);
}  // namespace
}
