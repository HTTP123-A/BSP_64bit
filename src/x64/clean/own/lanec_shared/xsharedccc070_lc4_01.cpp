// xsharedccc070_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc070_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc070_lc4 {
namespace {
// CCC070
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC070(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB0E0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC07Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC4A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC4A0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCDB480u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCC4AAu);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCC070, "lanec_shared", "sub_CCC070", enter_CCC070},
    {0xCCC4A0, "lanec_shared", "sub_CCC4A0", enter_CCC4A0},
};
const bool installed = install(rows);
}  // namespace
}
