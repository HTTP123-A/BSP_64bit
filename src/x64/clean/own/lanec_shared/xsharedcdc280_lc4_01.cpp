// xsharedcdc280_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc280_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc280_lc4 {
namespace {
// CDC280
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(game::exe::var::data::data_E19978);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = game::exe::var::data::data_E19974;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::shared::fn_6DB020, game::exe::fn::shared::fn_CDC280 + 0x20);
    ecx = memory<u32>(game::exe::var::data::data_E19978);
    word10 = ecx;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDC280 + 0x2C);  // _free
    eax = 0;
    memory<u32>(game::exe::var::data::data_E19978) = eax;
    memory<u32>(game::exe::var::data::data_E1997C) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDC280), "lanec_shared", "sub_CDC280", enter_CDC280},
};
const bool installed = install(rows);
}  // namespace
}
