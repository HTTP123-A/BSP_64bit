// xsharedcd9dd0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9dd0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9dd0_lc4 {
namespace {
// CD9DD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9DD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    eax = memory<u32>(game::exe::var::data::data_E18A78);
    if (eax == 0) goto atCD9DFD;
    push(c, esi);
    esi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::shared::fn_CD9DD0 + 0x16);
    if (eax != 0) goto atCD9DF2;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_CD9DD0 + 0x22);
atCD9DF2:
    memory<u32>(game::exe::var::data::data_E18A78) = 0;
    esi = pop(c);
atCD9DFD:
    c.esp = esp + 4; return;
}

// CD9E00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9E00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(game::exe::var::data::data_E18994);
    if (ecx == 0) goto atCD9E22;
    eax = memory<u32>(game::exe::var::data::data_E18990);
    word4 = 1;
    eax += 1;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_CD9E00 + 0x1B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_CD9E00 + 0x22);  // SizedStoragePool_ReturnBlock
atCD9E22:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD9DD0), "lanec_shared", "sub_CD9DD0", enter_CD9DD0},
    {s32(game::exe::fn::shared::fn_CD9E00), "lanec_shared", "sub_CD9E00", enter_CD9E00},
};
const bool installed = install(rows);
}  // namespace
}
