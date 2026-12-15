// xsharedcc9c90_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9c90_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9c90_lc4 {
namespace {
// CC9C90
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9C90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = 1;
    word8 = 3;
    ecx = 0xE18998u;
    enter(c, entry - 8, 0x41DD40u, 0xCC9C9Eu);  // NativeString_Resize
    eax = memory<u32>(0xE1899Cu);
    if (eax == 0) goto atCC9CBF;
    ecx = memory<u32>(0xE18998u);
    ecx += 1;
    word4 = ecx;
    word8 = 0xCE8308u;  // "cap"
    wordC = eax;
    enter(c, entry - 0xC, 0xBF7680u, 0xCC9CBCu);  // _memcpy
atCC9CBF:
    word4 = 0xCD9E30u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9CC9u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9C90, "lanec_shared", "sub_CC9C90", enter_CC9C90},
};
const bool installed = install(rows);
}  // namespace
}
