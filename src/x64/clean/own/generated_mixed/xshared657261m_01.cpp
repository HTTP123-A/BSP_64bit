// xshared657261m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared657261m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared657261m {
namespace {
// 657261
// to be polished: plain form, because: stack at ret
void enter_657261(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    esi = ecx;
    if (memory<u32>(esi) != 0) goto at65726D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_657261 + 0xC);  // LIBCRT_unmatched_00bf6713
at65726D:
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    if (ecx != memory<u32>(eax + 4)) goto at65727C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_65726F + 0xD);  // LIBCRT_unmatched_00bf6713
at65727C:
    eax = memory<u32>(esi + 4);
    eax += 8;
    esi = pop(c);
    c.esp = esp + 4; return;
}

// 65726F
// to be polished: plain form, because: stack at ret
void enter_65726F(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    ecx = memory<u32>(esi + 4);
    if (ecx != memory<u32>(eax + 4)) goto at65727C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_65726F + 0xD);  // LIBCRT_unmatched_00bf6713
at65727C:
    eax = memory<u32>(esi + 4);
    eax += 8;
    esi = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_657261), "auto_mixed", "sub_657261", enter_657261},
    {s32(game::exe::fn::shared::fn_65726F), "auto_mixed", "sub_65726F", enter_65726F},
};
const bool installed = install(rows);
}  // namespace
}
