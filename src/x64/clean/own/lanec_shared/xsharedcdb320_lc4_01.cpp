// xsharedcdb320_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb320_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb320_lc4 {
namespace {
// CDB320
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB320(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::mission::lastMissionName;
    { leaveTo(c, entry, game::exe::fn::other::BSP_NativeStringPair_DestroyStorage_0061F210); return; }  // NativeStringPair_DestroyStorage_0061F210
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDB320), "lanec_shared", "sub_CDB320", enter_CDB320},
};
const bool installed = install(rows);
}  // namespace
}
