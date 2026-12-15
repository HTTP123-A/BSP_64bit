// xsharedcd9e60_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9e60_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9e60_lc4 {
namespace {
// CD9E60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9E60(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = 0x4072D0u;
    word8 = 4;
    wordC = 0x1Cu;
    word10 = 0xE08278u;
    enter(c, entry - 0x10, 0xBF7C6Eu, 0xCD9E73u);
    c.esp = entry + 4; return;
}

// CD9E80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9E80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(0xE18A64u);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = 0xE18A60u;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, 0x4D1A50u, 0xCD9EA0u);  // RawStringTree_EraseRange_004d1a50
    ecx = memory<u32>(0xE18A64u);
    word10 = ecx;
    enter(c, entry - 0x10, 0xBF65ACu, 0xCD9EACu);  // _free
    eax = 0;
    memory<u32>(0xE18A64u) = eax;
    memory<u32>(0xE18A68u) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD9E60, "lanec_shared", "sub_CD9E60", enter_CD9E60},
    {0xCD9E80, "lanec_shared", "sub_CD9E80", enter_CD9E80},
};
const bool installed = install(rows);
}  // namespace
}
