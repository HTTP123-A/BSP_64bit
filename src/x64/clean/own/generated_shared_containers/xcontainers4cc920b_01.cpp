// xcontainers4cc920b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers4cc920b_calls.h"
#include "../auto/plain_support.h"

namespace game::xcontainers4cc920b {
namespace {
// 4CC920
// to be polished: plain form, because: plain form asked for
void enter_4CC920(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    word8 = ebp;
    ebp = arg3;
    wordC = esi;
    esi = arg2;
    word10 = edi;
    edi = arg1;
    ecx = esi;
    ecx -= edi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 2;
    eax = eax << 5;
    ebx = ebp;
    ebx -= eax;
    if (edi == esi) goto at4CC965;
    ebp -= esi;
at4CC955:
    esi -= 0x60u;
    word14 = esi;
    ecx = esi + ebp;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_LocalisedEntry_Assign, game::exe::fn::network::fn_4CC920 + 0x41);  // LocalisedEntry_Assign
    if (esi != edi) goto at4CC955;
at4CC965:
    edi = word10;
    esi = wordC;
    ebp = word8;
    eax = ebx;
    ebx = word4;
    c.esp = entry + 4; return;
}


x32::Rep rows[] = {
    {s32(game::exe::fn::network::fn_4CC920), "auto_shared_containers", "LocalisedEntryRange_CopyBackward", enter_4CC920},
};
const bool installed = install(rows);
}  // namespace
}
