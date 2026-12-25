// xsharedcdaa60_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdaa60_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdaa60_lc4 {
namespace {
// CDAA60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAA60(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::menu::nextLoadingTexts;
    { leaveTo(c, entry, game::exe::fn::script::BSP_Game_ClearPendingMissionName); return; }  // Game_ClearPendingMissionName
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDAA60), "lanec_shared", "sub_CDAA60", enter_CDAA60},
};
const bool installed = install(rows);
}  // namespace
}
