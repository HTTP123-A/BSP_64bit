// xsharedcdaa70_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdaa70_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdaa70_lc4 {
namespace {
// CDAA70
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAA70(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::menu::loadingTexts;
    { leaveTo(c, entry, game::exe::fn::script::BSP_Game_ClearPendingMissionName); return; }  // Game_ClearPendingMissionName
}

// CDAAC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAAC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(game::exe::var::data::data_E194E8);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = game::exe::var::data::queue;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::shared::fn_58B720, game::exe::fn::shared::fn_CDAAC0 + 0x20);
    ecx = memory<u32>(game::exe::var::data::data_E194E8);
    word10 = ecx;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDAAC0 + 0x2C);  // _free
    eax = 0;
    memory<u32>(game::exe::var::data::data_E194E8) = eax;
    memory<u32>(game::exe::var::data::data_E194EC) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDAA70), "lanec_shared", "sub_CDAA70", enter_CDAA70},
    {s32(game::exe::fn::shared::fn_CDAAC0), "lanec_shared", "sub_CDAAC0", enter_CDAAC0},
};
const bool installed = install(rows);
}  // namespace
}
