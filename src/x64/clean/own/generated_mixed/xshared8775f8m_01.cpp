// xshared8775f8m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared8775f8m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared8775f8m {
namespace {
// 8775F8
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_8775F8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = edx;
    eax -= ecx;
    word4 = esi;
    esi = arg3;
    eax = u32(s32(eax) >> 2);
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    eax = esi + eax * 4;
    if (zero) goto at87761D;
    esi -= ecx;
    word8 = edi;
    edi = edi;
at877610:
    edi = memory<u32>(ecx);
    memory<u32>(esi + ecx) = edi;
    ecx += 4;
    if (ecx != edx) goto at877610;
    edi = word8;
at87761D:
    esi = word4;
    c.esp = entry + 4; return;
}

// 877678
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_877678(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = ecx;
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    eax += eax;
    eax += eax;
    word4 = esi;
    esi = arg3;
    word8 = edi;
    edi = eax;
    eax = esi;
    eax -= edi;
    if (edx == ecx) goto at8776A2;
    esi -= ecx;
at877695:
    edi = memory<u32>(ecx - 4);
    ecx -= 4;
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + ecx) = edi;
    if (!zero) goto at877695;
at8776A2:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_8775F8), "auto_mixed", "sub_8775F8", enter_8775F8},
    {s32(game::exe::fn::shared::fn_877678), "auto_mixed", "sub_877678", enter_877678},
};
const bool installed = install(rows);
}  // namespace
}
