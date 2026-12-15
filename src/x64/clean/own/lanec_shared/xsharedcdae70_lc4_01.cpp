// xsharedcdae70_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdae70_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdae70_lc4 {
namespace {
// CDAE70
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAE70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(0xE195D0u);
    if (ecx == 0) goto atCDAE92;
    eax = memory<u32>(0xE195CCu);
    word4 = 1;
    eax += 1;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, 0x419CC0u, 0xCDAE8Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, 0xBD1510u, 0xCDAE92u);  // SizedStoragePool_ReturnBlock
atCDAE92:
    c.esp = entry + 4; return;
}

// CDAEA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAEA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(0xE195D8u);
    if (ecx == 0) goto atCDAEC2;
    eax = memory<u32>(0xE195D4u);
    word4 = 1;
    eax += 1;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, 0x419CC0u, 0xCDAEBBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, 0xBD1510u, 0xCDAEC2u);  // SizedStoragePool_ReturnBlock
atCDAEC2:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDAE70, "lanec_shared", "sub_CDAE70", enter_CDAE70},
    {0xCDAEA0, "lanec_shared", "sub_CDAEA0", enter_CDAEA0},
};
const bool installed = install(rows);
}  // namespace
}
