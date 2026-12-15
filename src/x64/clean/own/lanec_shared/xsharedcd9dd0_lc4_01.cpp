// xsharedcd9dd0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9dd0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9dd0_lc4 {
namespace {
// CD9DD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9DD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    eax = memory<u32>(0xE18A78u);
    if (eax == 0) goto atCD9DFD;
    push(c, esi);
    esi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0xCD9DE6u);
    if (eax != 0) goto atCD9DF2;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esi;
    enter(c, esp, edx, 0xCD9DF2u);
atCD9DF2:
    memory<u32>(0xE18A78u) = 0;
    esi = pop(c);
atCD9DFD:
    c.esp = esp + 4; return;
}

// CD9E00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9E00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(0xE18994u);
    if (ecx == 0) goto atCD9E22;
    eax = memory<u32>(0xE18990u);
    word4 = 1;
    eax += 1;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, 0x419CC0u, 0xCD9E1Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, 0xBD1510u, 0xCD9E22u);  // SizedStoragePool_ReturnBlock
atCD9E22:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD9DD0, "lanec_shared", "sub_CD9DD0", enter_CD9DD0},
    {0xCD9E00, "lanec_shared", "sub_CD9E00", enter_CD9E00},
};
const bool installed = install(rows);
}  // namespace
}
