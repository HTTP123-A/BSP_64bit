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
    ecx = 0xE199B0u;
    enter(c, entry, 0x6F0700u, 0xCCE35Au);  // FogCloudModelPool_Construct
    word4 = 0xCDC5D0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE364u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE350, "lanec_shared", "sub_CCE350", enter_CCE350},
};
const bool installed = install(rows);
}  // namespace
}
