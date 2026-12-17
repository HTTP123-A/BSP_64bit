// xshared877b18m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared877b18m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared877b18m {
namespace {
// 877B18
// to be polished: plain form, because: stack at ret
void enter_877B18(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(esp + 0x3C);
    esi = ecx;
    if (memory<u32>(esi + 0x358) == edi) goto at877B7B;
    push(c, edi);
    enter(c, esp, game::exe::fn::unit::setLook, game::exe::fn::shared::fn_877B18 + 0x16);  // UnitInstance_SetModelGroupState
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) != 1) goto at877B7B;
    push(c, 0x56u);
    ecx = esp + 0xC;
    enter(c, esp, game::exe::fn::message::construct, game::exe::fn::shared::fn_877B18 + 0x2F);  // SessionMessage_ConstructBase
    eax = 0;
    memory<u16>(esp + 0x20) = u16(u16(eax));
    memory<u8>(esp + 0x22) = u8(u8(eax));
    memory<u32>(esp + 0xC) = 1;
    memory<u8>(esp + 0x24) = u8(u8(eax));
    memory<u32>(esp + 8) = game::exe::var::rdata::rdata_D02D6C;
    memory<u32>(esp + 0x28) = edi;
    push(c, eax);
    ecx = esp + 0xC;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x3C) = eax;
    enter(c, esp, game::exe::fn::unit::sendToOthers, game::exe::fn::shared::fn_877B18 + 0x63);  // SessionOwner_BroadcastMessage
at877B7B:
    ecx = memory<u32>(esp + 0x2C);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x30u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_877B18), "auto_mixed", "sub_877B18", enter_877B18},
};
const bool installed = install(rows);
}  // namespace
}
