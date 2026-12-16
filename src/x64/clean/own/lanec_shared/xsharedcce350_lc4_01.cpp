// xsharedcce350_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce350_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce350_lc4 {
namespace {
// CCE350
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE350(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_E199B0;
    enter(c, entry, game::exe::fn::render::BSP_FogCloudModelPool_Construct, game::exe::fn::shared::fn_CCE350 + 0xA);  // FogCloudModelPool_Construct
    word4 = game::exe::fn::shared::fn_CDC5D0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE350 + 0x14);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE350), "lanec_shared", "sub_CCE350", enter_CCE350},
};
const bool installed = install(rows);
}  // namespace
}
