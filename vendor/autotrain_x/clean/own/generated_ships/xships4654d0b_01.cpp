// xships4654d0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4654d0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships4654d0b {
namespace {
// 4654D0
// to be polished: plain form, because: plain form asked for
void enter_4654D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = arg1;
    { const u32 result = u32(esi); zero = result == 0; }
    word8 = edi;
    edi = ecx;
    if (zero) goto at465565;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    wordC = 8;
    ecx = esi;
    enter(c, entry - 0xC, edx, 0x4654EBu);
    if (u8(eax) == 0) goto at465565;
    edi += 0x2Cu;
    wordC = 0xCE5490u;  // "Surface"
    ecx = edi;
    enter(c, entry - 0xC, 0x425850u, 0x4654FEu);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at465510;
    wordC = 0;
    ecx = esi;
    enter(c, entry - 0xC, 0x8528B0u, 0x46550Bu);  // SubmarineUnit_SetDepthLevel
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at465510:
    wordC = 0xCE5418u;  // "Periscope"
    ecx = edi;
    enter(c, entry - 0xC, 0x425850u, 0x46551Cu);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at46552E;
    wordC = 1;
    ecx = esi;
    enter(c, entry - 0xC, 0x8528B0u, 0x465529u);  // SubmarineUnit_SetDepthLevel
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at46552E:
    wordC = 0xCE5484u;  // "Underwater"
    ecx = edi;
    enter(c, entry - 0xC, 0x425850u, 0x46553Au);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at46554C;
    wordC = 2;
    ecx = esi;
    enter(c, entry - 0xC, 0x8528B0u, 0x465547u);  // SubmarineUnit_SetDepthLevel
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at46554C:
    wordC = 0xCE5478u;  // "Maxdepth"
    ecx = edi;
    enter(c, entry - 0xC, 0x425850u, 0x465558u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at465565;
    wordC = 3;
    ecx = esi;
    enter(c, entry - 0xC, 0x8528B0u, 0x465565u);  // SubmarineUnit_SetDepthLevel
at465565:
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x4654D0, "auto_ships", "EntityCommand_SetSubmarineDepth", enter_4654D0},
};
const bool installed = install(rows);
}  // namespace
}
