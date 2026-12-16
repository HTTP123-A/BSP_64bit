// xsharedcde640_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcde640_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcde640_lc4 {
namespace {
// CDE640
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDE640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_F87560);
    if (eax == 0) goto atCDE652;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDE640 + 0xF);  // _free
atCDE652:
    memory<u32>(game::exe::var::data::data_F87560) = 0;
    memory<u32>(game::exe::var::data::data_F87564) = 0;
    memory<u32>(game::exe::var::data::data_F87568) = 0;
    c.esp = entry + 4; return;
}

// CDE680
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDE680(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(game::exe::var::data::data_F87554);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = game::exe::var::data::data_F87550;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::shared::fn_850860, game::exe::fn::shared::fn_CDE680 + 0x20);
    ecx = memory<u32>(game::exe::var::data::data_F87554);
    word10 = ecx;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDE680 + 0x2C);  // _free
    eax = 0;
    memory<u32>(game::exe::var::data::data_F87554) = eax;
    memory<u32>(game::exe::var::data::data_F87558) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDE640), "lanec_shared", "sub_CDE640", enter_CDE640},
    {s32(game::exe::fn::shared::fn_CDE680), "lanec_shared", "sub_CDE680", enter_CDE680},
};
const bool installed = install(rows);
}  // namespace
}
