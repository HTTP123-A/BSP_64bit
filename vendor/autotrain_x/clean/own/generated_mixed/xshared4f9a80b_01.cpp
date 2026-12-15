// xshared4f9a80b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4f9a80b_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4f9a80b {
namespace {
// 4FDBA0
// to be polished: plain form, because: plain form asked for
void enter_4FDBA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC68808u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    esi = ecx;
    word18 = edi;
    word10 = esi;
    edi = 0;
    memory<u32>(esi) = 0xCEB198u;
    setLow(ecx, 1);
    word4 = edi;
    memory<u32>(esi + 4) = edi;
    memory<u32>(esi + 8) = edi;
    enter(c, entry - 0x18, 0xBD1970u, 0x4FDBD7u);  // Event_Create
    ecx = wordC;
    memory<u32>(esi + 0xC) = eax;
    memory<u32>(esi + 0x10) = edi;
    memory<u32>(esi + 0x14) = edi;
    memory<u32>(esi + 0x18) = edi;
    memory<u32>(esi + 0x1C) = edi;
    edi = word18;
    eax = esi;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x4FDBA0, "auto_mixed", "LoadingQueue_Construct", enter_4FDBA0},
};
const bool installed = install(rows);
}  // namespace
}
