// xshared656d61m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared656d61m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared656d61m {
namespace {
// 656D61
// to be polished: plain form, because: stack at ret
void enter_656D61(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    esi = ecx;
    eax = memory<u32>(esi);
    { const u32 result = u32(eax); zero = result == 0; }
    push(c, edi);
    edi = memory<u32>(esp + 0xC);
    if (zero) goto at656D72;
    if (eax == memory<u32>(edi)) goto at656D77;
at656D72:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_656D61 + 0x16);  // LIBCRT_unmatched_00bf6713
at656D77:
    eax = memory<u32>(esi + 4);
    ecx = 0;
    { const u32 left = eax, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    edi = pop(c);
    setLow(ecx, (!zero) ? 1 : 0);
    setLow(eax, u8(ecx));
    esi = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_656D61), "auto_mixed", "sub_656D61", enter_656D61},
};
const bool installed = install(rows);
}  // namespace
}
