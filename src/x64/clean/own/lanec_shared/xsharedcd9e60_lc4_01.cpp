// xsharedcd9e60_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9e60_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9e60_lc4 {
namespace {
// CD9E60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9E60(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = game::exe::fn::other::BSP_LegacySboString_Destroy;
    word8 = 4;
    wordC = 0x1Cu;
    word10 = game::exe::var::data::data_E08278;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7C6E, game::exe::fn::shared::fn_CD9E60 + 0x13);
    c.esp = entry + 4; return;
}

// CD9E80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9E80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(game::exe::var::data::data_E18A64);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = game::exe::var::data::data_E18A60;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::rawStringTree::eraseRange, game::exe::fn::shared::fn_CD9E80 + 0x20);  // RawStringTree_EraseRange_004d1a50
    ecx = memory<u32>(game::exe::var::data::data_E18A64);
    word10 = ecx;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CD9E80 + 0x2C);  // _free
    eax = 0;
    memory<u32>(game::exe::var::data::data_E18A64) = eax;
    memory<u32>(game::exe::var::data::data_E18A68) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD9E60), "lanec_shared", "sub_CD9E60", enter_CD9E60},
    {s32(game::exe::fn::shared::fn_CD9E80), "lanec_shared", "sub_CD9E80", enter_CD9E80},
};
const bool installed = install(rows);
}  // namespace
}
