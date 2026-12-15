// xsharedcdc280_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc280_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc280_lc4 {
namespace {
// CDC280
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(0xE19978u);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = 0xE19974u;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, 0x6DB020u, 0xCDC2A0u);
    ecx = memory<u32>(0xE19978u);
    word10 = ecx;
    enter(c, entry - 0x10, 0xBF65ACu, 0xCDC2ACu);  // _free
    eax = 0;
    memory<u32>(0xE19978u) = eax;
    memory<u32>(0xE1997Cu) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDC280, "lanec_shared", "sub_CDC280", enter_CDC280},
};
const bool installed = install(rows);
}  // namespace
}
