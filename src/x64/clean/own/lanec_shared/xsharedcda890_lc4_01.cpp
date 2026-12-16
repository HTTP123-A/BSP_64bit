// xsharedcda890_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcda890_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcda890_lc4 {
namespace {
// CDA890
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDA890(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = game::exe::fn::other::fn_41CB90;
    word8 = 3;
    wordC = 0x10u;
    word10 = game::exe::var::data::data_E19434;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7C6E, game::exe::fn::shared::fn_CDA890 + 0x13);
    c.esp = entry + 4; return;
}

// CDA8B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDA8B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto atCDA8B0;
at562FF0:
    word4 = ebx;
    ebx = ecx;
    word8 = esi;
    esi = memory<u32>(ebx + 4);
    if (esi == 0) goto at56301E;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    if (esi == edi) goto at563011;
at563003:
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_LeaderboardRow_Destroy, game::exe::fn::other::STL_LeaderboardRowVector_EraseRange_00562f80 + 0x8A);  // LeaderboardRow_Destroy
    esi += 0x40u;
    if (esi != edi) goto at563003;
at563011:
    eax = memory<u32>(ebx + 4);
    word10 = eax;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::other::STL_LeaderboardRowVector_EraseRange_00562f80 + 0x9A);  // _free
    edi = wordC;
at56301E:
    esi = word8;
    memory<u32>(ebx + 4) = 0;
    memory<u32>(ebx + 8) = 0;
    memory<u32>(ebx + 0xC) = 0;
    ebx = word4;
    c.esp = entry + 4; return;
atCDA8B0:
    ecx = game::exe::var::data::data_E19464;
    goto at562FF0;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDA890), "lanec_shared", "sub_CDA890", enter_CDA890},
    {s32(game::exe::fn::shared::fn_CDA8B0), "lanec_shared", "sub_CDA8B0", enter_CDA8B0},
};
const bool installed = install(rows);
}  // namespace
}
