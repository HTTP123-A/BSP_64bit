// xeffects4e60e0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects4e60e0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffects4e60e0o {
namespace {
// 4E60E0
// to be polished: plain form, because: plain form asked for
void enter_4E60E0(Cpu& c) {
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
    wordC = 0x40u;
    word10 = edx;
    enter(c, entry - 0x10, 0xBF7289u, 0x4E60F6u);
    c.esp = entry + 4; return;
}

// 4F9A80
// to be polished: plain form, because: plain form asked for
void enter_4F9A80(Cpu& c) {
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
    wordC = 0x80u;
    word10 = edx;
    enter(c, entry - 0x10, 0xBF7289u, 0x4F9A99u);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x4E60E0, "auto_effects", "FormatString64", enter_4E60E0},
    {0x4F9A80, "auto_effects", "FormatString128", enter_4F9A80},
};
const bool installed = install(rows);
}  // namespace
}
