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
    ecx = 0xE0879Cu;
    { leaveTo(c, entry, 0x4D2A80u); return; }  // Game_ClearPendingMissionName
}

x32::Rep rows[] = {
    {0xCDAA60, "lanec_shared", "sub_CDAA60", enter_CDAA60},
};
const bool installed = install(rows);
}  // namespace
}
