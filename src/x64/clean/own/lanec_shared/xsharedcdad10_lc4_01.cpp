// xsharedcdad10_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdad10_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdad10_lc4 {
namespace {
// CDAD10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAD10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(0xE19540u);
    if (ecx == 0) goto atCDAD33;
    eax = memory<u32>(0xE1953Cu);
    word4 = 1;
    eax = eax + eax + 2;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, 0x419CC0u, 0xCDAD2Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, 0xBD1510u, 0xCDAD33u);  // SizedStoragePool_ReturnBlock
atCDAD33:
    c.esp = entry + 4; return;
}

// CDAE10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDAE10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    ecx = memory<u32>(0xE195C0u);
    if (ecx == 0) goto atCDAE32;
    eax = memory<u32>(0xE195BCu);
    word4 = 1;
    eax += 1;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, 0x419CC0u, 0xCDAE2Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, 0xBD1510u, 0xCDAE32u);  // SizedStoragePool_ReturnBlock
atCDAE32:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDAD10, "lanec_shared", "sub_CDAD10", enter_CDAD10},
    {0xCDAE10, "lanec_shared", "sub_CDAE10", enter_CDAE10},
};
const bool installed = install(rows);
}  // namespace
}
