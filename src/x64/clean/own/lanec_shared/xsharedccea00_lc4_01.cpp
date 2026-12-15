// xsharedccea00_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccea00_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccea00_lc4 {
namespace {
// CCEA00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEA00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F98u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F9Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCEA21u);  // CommandList_Append
    word4 = 0xCDCBA0u;
    memory<u32>(0xE08F98u) = 0xCFB5DCu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCEA35u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCEA40
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEA40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08FA0u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08FA4u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCEA61u);  // CommandList_Append
    word4 = 0xCDCBE0u;
    memory<u32>(0xE08FA0u) = 0xCFB600u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCEA75u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCEA00, "lanec_shared", "sub_CCEA00", enter_CCEA00},
    {0xCCEA40, "lanec_shared", "sub_CCEA40", enter_CCEA40},
};
const bool installed = install(rows);
}  // namespace
}
