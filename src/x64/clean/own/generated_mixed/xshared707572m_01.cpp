// xshared707572m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared707572m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared707572m {
namespace {
// 707572
// to be polished: plain form, because: stack at ret
void enter_707572(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, game::exe::fn::eh::fn_707572);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ecx);
    push(c, esi);
    esi = ecx;
    memory<u32>(esp + 4) = esi;
    memory<u32>(esi) = game::exe::var::rdata::rdata_CFD3A8;
    ecx = memory<u32>(esi + 0x184);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x10) = 0;
    if (zero) goto at7075AD;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_707572 + 0x3B);
at7075AD:
    ecx = esi;
    memory<u32>(esp + 0x10) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::effects::endModel, game::exe::fn::shared::fn_707572 + 0x4A);  // Model_Destroy
    ecx = memory<u32>(esp + 8);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x10u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_707572), "auto_mixed", "sub_707572", enter_707572},
};
const bool installed = install(rows);
}  // namespace
}
