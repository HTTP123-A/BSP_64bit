// xsharedcca0e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcca0e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcca0e0_lc4 {
namespace {
// CCA0E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCA0E0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = game::exe::fn::shared::fn_4F7E50;
    word8 = game::exe::fn::shared::fn_4F81C0;
    wordC = 6;
    word10 = 0x10u;
    word14 = game::exe::var::menu::priorityLists;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF7CD1, game::exe::fn::shared::fn_CCA0E0 + 0x18);
    word4 = game::exe::fn::shared::fn_CDA010;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCA0E0 + 0x22);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCA890
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCA890(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = game::exe::fn::other::BSP_NativeString_DestroyStorage;
    word8 = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
    wordC = 0x12u;
    word10 = 8;
    word14 = game::exe::var::data::repeatKey;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF7CD1, game::exe::fn::shared::fn_CCA890 + 0x18);
    word4 = game::exe::fn::shared::fn_CDA3F0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCA890 + 0x22);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCA0E0), "lanec_shared", "sub_CCA0E0", enter_CCA0E0},
    {s32(game::exe::fn::shared::fn_CCA890), "lanec_shared", "sub_CCA890", enter_CCA890},
};
const bool installed = install(rows);
}  // namespace
}
