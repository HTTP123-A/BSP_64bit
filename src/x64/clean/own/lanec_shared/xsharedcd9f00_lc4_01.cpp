// xsharedcd9f00_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9f00_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9f00_lc4 {
namespace {
// CD9F00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9F00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(0xE18A70u);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = 0xE18A6Cu;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, 0x4D23D0u, 0xCD9F20u);
    ecx = memory<u32>(0xE18A70u);
    word10 = ecx;
    enter(c, entry - 0x10, 0xBF65ACu, 0xCD9F2Cu);  // _free
    eax = 0;
    memory<u32>(0xE18A70u) = eax;
    memory<u32>(0xE18A74u) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

// CDA010
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDA010(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = 0x4F7E50u;
    word8 = 6;
    wordC = 0x10u;
    word10 = 0xE18CE8u;
    enter(c, entry - 0x10, 0xBF7C6Eu, 0xCDA023u);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD9F00, "lanec_shared", "sub_CD9F00", enter_CD9F00},
    {0xCDA010, "lanec_shared", "sub_CDA010", enter_CDA010},
};
const bool installed = install(rows);
}  // namespace
}
