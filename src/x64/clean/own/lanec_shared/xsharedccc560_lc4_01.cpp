// xsharedccc560_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc560_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc560_lc4 {
namespace {
// CCC560
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC560(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB660u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC56Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC570
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC570(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB320u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC57Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCC560, "lanec_shared", "sub_CCC560", enter_CCC560},
    {0xCCC570, "lanec_shared", "sub_CCC570", enter_CCC570},
};
const bool installed = install(rows);
}  // namespace
}
