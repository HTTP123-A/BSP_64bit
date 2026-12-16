// xsharedcd9470_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9470_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9470_lc4 {
namespace {
// CD9470
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9470(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::data::data_E177D8);
    if (ecx == 0) goto atCD949E;
    eax = word4;
    edx = memory<u32>(game::exe::var::data::data_E177DC);
    word8 = eax;
    wordC = game::exe::var::data::data_E177D4;
    enter(c, entry - 0xC, game::exe::fn::scene::fn_43D410, game::exe::fn::shared::fn_CD9470 + 0x1F);
    ecx = memory<u32>(game::exe::var::data::data_E177D8);
    word8 = ecx;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CD9470 + 0x2B);  // _free
atCD949E:
    memory<u32>(game::exe::var::data::data_E177D8) = 0;
    memory<u32>(game::exe::var::data::data_E177DC) = 0;
    memory<u32>(game::exe::var::data::data_E177E0) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD9740
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9740(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::data_E18514;
    { leaveTo(c, entry, game::exe::fn::enumNodePool::destroy14h); return; }  // EnumNodePool_Destroy14h
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD9470), "lanec_shared", "sub_CD9470", enter_CD9470},
    {s32(game::exe::fn::shared::fn_CD9740), "lanec_shared", "sub_CD9740", enter_CD9740},
};
const bool installed = install(rows);
}  // namespace
}
