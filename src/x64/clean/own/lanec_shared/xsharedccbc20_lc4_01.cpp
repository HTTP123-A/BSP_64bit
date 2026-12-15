// xsharedccbc20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccbc20_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccbc20_lc4 {
namespace {
// CCBC20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCBC20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = 1;
    word8 = 0;
    ecx = 0xE195BCu;
    enter(c, entry - 8, 0x41DD40u, 0xCCBC2Eu);  // NativeString_Resize
    eax = memory<u32>(0xE195C0u);
    if (eax == 0) goto atCCBC4F;
    ecx = memory<u32>(0xE195BCu);
    ecx += 1;
    word4 = ecx;
    word8 = 0xCE3A0Cu;
    wordC = eax;
    enter(c, entry - 0xC, 0xBF7680u, 0xCCBC4Cu);  // _memcpy
atCCBC4F:
    word4 = 0xCDAE10u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCBC59u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCBC60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCBC60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = 1;
    word8 = 0;
    ecx = 0xE195C4u;
    enter(c, entry - 8, 0x41DD40u, 0xCCBC6Eu);  // NativeString_Resize
    eax = memory<u32>(0xE195C8u);
    if (eax == 0) goto atCCBC8F;
    ecx = memory<u32>(0xE195C4u);
    ecx += 1;
    word4 = ecx;
    word8 = 0xCE3A0Cu;
    wordC = eax;
    enter(c, entry - 0xC, 0xBF7680u, 0xCCBC8Cu);  // _memcpy
atCCBC8F:
    word4 = 0xCDAE40u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCCBC99u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCBC20, "lanec_shared", "sub_CCBC20", enter_CCBC20},
    {0xCCBC60, "lanec_shared", "sub_CCBC60", enter_CCBC60},
};
const bool installed = install(rows);
}  // namespace
}
