// xsharedcd9e30_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9e30_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9e30_lc4 {
namespace {
// CD9E30
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9E30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(game::exe::var::data::data_E1899C);
    if (ecx == 0) goto atCD9E52;
    eax = memory<u32>(game::exe::var::data::data_E18998);
    word4 = 1;
    eax += 1;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_CD9E30 + 0x1B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_CD9E30 + 0x22);  // SizedStoragePool_ReturnBlock
atCD9E52:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD9E30), "lanec_shared", "sub_CD9E30", enter_CD9E30},
};
const bool installed = install(rows);
}  // namespace
}
