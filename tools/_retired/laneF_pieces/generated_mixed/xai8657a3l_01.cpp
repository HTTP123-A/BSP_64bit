// xai8657a3l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai8657a3l_calls.h"
#include "../auto/plain_support.h"

namespace game::xai8657a3l {
namespace {
// 877C18
// to be polished: plain form, because: plain form asked for
void enter_877C18(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at877C2A;
    memory<u32>(esi + 0x2E8) = 0xFFFFFFFFu;
at877C2A:
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) == 2) goto at877CB7;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x1B0);
    enter(c, esp, eax, game::exe::fn::shared::fn_877C18 + 0x2A);
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x1FE4) != 1) goto at877CB7;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::health, game::exe::fn::shared::fn_877C18 + 0x40);  // UnitInstance_GetHealth
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D0DEE0));
    eax = truncated(fpu.pop());  // to a whole number
    if (s32(eax) >= 0) goto at877C6B;
    eax = 0;
    goto at877C77;
at877C6B:
    if (s32(eax) <= 255) goto at877C77;
    eax = 0xFFu;
at877C77:
    if (memory<u32>(esi + 0x374) == eax) goto at877CB7;
    push(c, eax);
    ecx = esp + 8;
    memory<u32>(esi + 0x374) = eax;
    enter(c, esp, game::exe::fn::other::BSP_UnitHealthMessageD2_Construct, game::exe::fn::shared::fn_877C18 + 0x77);  // UnitHealthMessageD2_Construct
    push(c, 0);
    push(c, 4);
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x38) = 0;
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::shared::fn_877C18 + 0x8B);  // Session_RouteMessage
    esi = pop(c);
    ecx = memory<u32>(esp + 0x20);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x2Cu;
    c.esp = esp + 8; return;
at877CB7:
    ecx = memory<u32>(esp + 0x24);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x2Cu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_877C18), "auto_mixed", "sub_877C18", enter_877C18},
};
const bool installed = install(rows);
}  // namespace
}
