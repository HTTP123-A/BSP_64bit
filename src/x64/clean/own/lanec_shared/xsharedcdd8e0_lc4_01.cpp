// xsharedcdd8e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdd8e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdd8e0_lc4 {
namespace {
// CDD8E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDD8E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    goto atCDD8E0;
at4C4900:
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 8) = 0;
    if (zero) goto at4C4933;
    word8 = edi;
    ecx = ecx;
at4C4920:
    edi = memory<u32>(eax);
    wordC = eax;
    enter(c, entry - 0xC, 0xBF65ACu, 0x4C4928u);  // _free
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    eax = edi;
    if (!zero) goto at4C4920;
    edi = word8;
at4C4933:
    eax = memory<u32>(esi + 4);
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0x4C493Cu);  // _free
    memory<u32>(esi + 4) = 0;
    esi = word4;
    c.esp = entry + 4; return;
atCDD8E0:
    ecx = 0xF87194u;
    goto at4C4900;
}

// CDD8F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDD8F0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = 0xF871A0u;
    { leaveTo(c, entry, 0x780860u); return; }  // SessionDeferred_DestroyStorage
}

x32::Rep rows[] = {
    {0xCDD8E0, "lanec_shared", "sub_CDD8E0", enter_CDD8E0},
    {0xCDD8F0, "lanec_shared", "sub_CDD8F0", enter_CDD8F0},
};
const bool installed = install(rows);
}  // namespace
}
