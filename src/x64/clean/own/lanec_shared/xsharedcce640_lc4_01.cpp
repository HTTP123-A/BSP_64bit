// xsharedcce640_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce640_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce640_lc4 {
namespace {
// CCE640
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F20u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F24u) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE661u);  // CommandList_Append
    word4 = 0xCDC7E0u;
    memory<u32>(0xE08F20u) = 0xCFB41Cu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE675u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE680
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE680(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A68u);
    eax += 1;
    word4 = 0xE08F28u;
    ecx = 0xE19A6Cu;
    memory<u32>(0xE19A68u) = eax;
    memory<u32>(0xE08F2Cu) = eax;
    enter(c, entry - 4, 0x6F7D40u, 0xCCE6A1u);  // CommandList_Append
    word4 = 0xCDC820u;
    memory<u32>(0xE08F28u) = 0xCFB43Cu;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCE6B5u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCE640, "lanec_shared", "sub_CCE640", enter_CCE640},
    {0xCCE680, "lanec_shared", "sub_CCE680", enter_CCE680},
};
const bool installed = install(rows);
}  // namespace
}
