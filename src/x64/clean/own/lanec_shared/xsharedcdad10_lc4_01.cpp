// xsharedcdad10_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdad10_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdad10_lc4 {
namespace {
// CDAD10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAD10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(game::exe::var::data::data_E19540);
    if (ecx == 0) goto atCDAD33;
    eax = memory<u32>(game::exe::var::data::paddedMessageText);
    word4 = 1;
    eax = eax + eax + 2;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_CDAD10 + 0x1C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_CDAD10 + 0x23);  // SizedStoragePool_ReturnBlock
atCDAD33:
    c.esp = entry + 4; return;
}

// CDAE10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAE10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(game::exe::var::data::data_E195C0);
    if (ecx == 0) goto atCDAE32;
    eax = memory<u32>(game::exe::var::data::data_E195BC);
    word4 = 1;
    eax += 1;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_CDAE10 + 0x1B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_CDAE10 + 0x22);  // SizedStoragePool_ReturnBlock
atCDAE32:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDAD10), "lanec_shared", "sub_CDAD10", enter_CDAD10},
    {s32(game::exe::fn::shared::fn_CDAE10), "lanec_shared", "sub_CDAE10", enter_CDAE10},
};
const bool installed = install(rows);
}  // namespace
}
