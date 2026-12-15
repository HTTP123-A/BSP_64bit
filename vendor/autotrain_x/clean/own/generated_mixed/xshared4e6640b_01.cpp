// xshared4e6640b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4e6640b_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4e6640b {
namespace {
// 4E6640
// to be polished: plain form, because: plain form asked for
void enter_4E6640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x10u;
    goto at4E6950;
at4E6950:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x4E58E0u, 0x4E6958u);  // CameraPath_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at4E6968;
    word8 = esi;
    enter(c, entry - 8, 0xBF6989u, 0x4E6965u);  // _free_00bf6989
at4E6968:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x4E6640, "auto_mixed", "sub_4E6640", enter_4E6640},
};
const bool installed = install(rows);
}  // namespace
}
