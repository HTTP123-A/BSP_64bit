// xsharedcccf80_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcccf80_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcccf80_lc4 {
namespace {
// CCCF80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCCF80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE19898u;
    enter(c, entry, 0x6842F0u, 0xCCCF8Au);
    memory<u32>(0xE1989Cu) = eax;
    memory<u8>(eax + 0x11) = u8(1);
    eax = memory<u32>(0xE1989Cu);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(0xE1989Cu);
    memory<u32>(eax) = eax;
    eax = memory<u32>(0xE1989Cu);
    memory<u32>(eax + 8) = eax;
    word4 = 0xCDBBB0u;
    memory<u32>(0xE198A0u) = 0;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCCFBEu);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCDCF0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCDCF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xE19974u;
    enter(c, entry, 0x6D86B0u, 0xCCDCFAu);
    memory<u32>(0xE19978u) = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = memory<u32>(0xE19978u);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(0xE19978u);
    memory<u32>(eax) = eax;
    eax = memory<u32>(0xE19978u);
    memory<u32>(eax + 8) = eax;
    word4 = 0xCDC280u;
    memory<u32>(0xE1997Cu) = 0;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCDD2Eu);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCCF80, "lanec_shared", "sub_CCCF80", enter_CCCF80},
    {0xCCDCF0, "lanec_shared", "sub_CCDCF0", enter_CCDCF0},
};
const bool installed = install(rows);
}  // namespace
}
