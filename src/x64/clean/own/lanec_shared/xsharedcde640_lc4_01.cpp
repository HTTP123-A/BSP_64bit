// xsharedcde640_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcde640_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcde640_lc4 {
namespace {
// CDE640
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDE640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xF87560u);
    if (eax == 0) goto atCDE652;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCDE64Fu);  // _free
atCDE652:
    memory<u32>(0xF87560u) = 0;
    memory<u32>(0xF87564u) = 0;
    memory<u32>(0xF87568u) = 0;
    c.esp = entry + 4; return;
}

// CDE680
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDE680(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(0xF87554u);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = 0xF87550u;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, 0x850860u, 0xCDE6A0u);
    ecx = memory<u32>(0xF87554u);
    word10 = ecx;
    enter(c, entry - 0x10, 0xBF65ACu, 0xCDE6ACu);  // _free
    eax = 0;
    memory<u32>(0xF87554u) = eax;
    memory<u32>(0xF87558u) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDE640, "lanec_shared", "sub_CDE640", enter_CDE640},
    {0xCDE680, "lanec_shared", "sub_CDE680", enter_CDE680},
};
const bool installed = install(rows);
}  // namespace
}
