// xsharedc2f920b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc2f920b_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedc2f920b {
namespace {
// C2F920
// to be polished: plain form, because: plain form asked for
void enter_C2F920(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = edi;
    edi = eax;
    word8 = 0x2Du;
    wordC = edi;
    enter(c, entry - 0xC, 0xBF86F0u, 0xC2F92Bu);  // _strchr
    if (eax == 0) goto atC2F935;
    edi = eax + 1;
atC2F935:
    word8 = 0xCE7890u;
    wordC = 0xCE3A70u;
    edx = edi;
    ecx = esi;
    enter(c, entry - 0xC, 0xA6A820u, 0xC2F948u);
    word8 = eax;
    wordC = 0xD79940u;  // "luaopen_%s"
    word10 = esi;
    enter(c, entry - 0x10, 0xA67AF0u, 0xC2F954u);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    edi = eax;
    enter(c, entry - 4, 0xA67430u, 0xC2F965u);
    eax = edi;
    edi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xC2F920, "auto_mixed", "sub_C2F920", enter_C2F920},
};
const bool installed = install(rows);
}  // namespace
}
