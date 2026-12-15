// xshared494850o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared494850o_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared494850o {
namespace {
// 4B7F70
// to be polished: plain form, because: plain form asked for
void enter_4B7F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg2;
    edx = arg1;
    eax = entry + 0xC;
    word4 = eax;
    word8 = ecx;
    wordC = 0x200u;
    word10 = edx;
    enter(c, entry - 0x10, 0xBF7289u, 0x4B7F89u);
    c.esp = entry + 4; return;
}

// 4B8490
// to be polished: plain form, because: plain form asked for
void enter_4B8490(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg2;
    edx = arg1;
    eax = entry + 0xC;
    word4 = eax;
    word8 = ecx;
    wordC = 0x100u;
    word10 = edx;
    enter(c, entry - 0x10, 0xBF7289u, 0x4B84A9u);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x4B7F70, "auto_mixed", "FormatString512", enter_4B7F70},
    {0x4B8490, "auto_mixed", "FormatString256", enter_4B8490},
};
const bool installed = install(rows);
}  // namespace
}
