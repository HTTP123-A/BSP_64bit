// xscripta6b640_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta6b640_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xscripta6b640_lc5 {
namespace {
// A6B6D0
// to be polished: plain form, because: plain form asked for
void enter_A6B6D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    goto atA6B6D0;
atA69330:
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x70);
    if (eax == 0) goto atA6934B;
    memory<u32>(eax + 0x44) = edx;
    eax = memory<u32>(esi + 0x70);
    push(c, 1);
    eax += 4;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_C03570, game::exe::fn::other::resetstack + 0x9B);
atA6934B:
    ecx = memory<u32>(esi + 0x10);
    memory<u8>(esi + 6) = u8(u8(edx));
    if (memory<u32>(ecx + 0x58) == 0) goto atA69367;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::resetstack, game::exe::fn::other::resetstack + 0xAD);  // resetstack
    edx = memory<u32>(esi + 0x10);
    eax = memory<u32>(edx + 0x58);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::resetstack + 0xB7);
atA69367:
    push(c, 1);
    enter(c, esp, game::exe::fn::other::fn_BFBDBB, game::exe::fn::other::resetstack + 0xBE);
    x32::trap(c, game::exe::fn::other::resetstack + 0xBE); return;
atA6B640:
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x74);
    if (eax == 0) goto atA6B6B5;
    push(c, edi);
    edi = memory<u32>(esi + 0x20);
    edi += eax;
    if (memory<u32>(edi + 8) == 6) goto atA6B660;
    edx = 5;
    enter(c, esp, game::exe::fn::other::fn_A69330, game::exe::fn::script::luaG_errormsg + 0x20);
atA6B660:
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(eax - 0x10);
    memory<u32>(eax) = ecx;
    edx = memory<u32>(eax - 0xC);
    memory<u32>(eax + 4) = edx;
    ecx = memory<u32>(eax - 8);
    memory<u32>(eax + 8) = ecx;
    eax = memory<u32>(esi + 8);
    edx = memory<u32>(edi);
    eax -= 0x10u;
    memory<u32>(eax) = edx;
    ecx = memory<u32>(edi + 4);
    memory<u32>(eax + 4) = ecx;
    edx = memory<u32>(edi + 8);
    memory<u32>(eax + 8) = edx;
    eax = memory<u32>(esi + 0x1C);
    eax -= memory<u32>(esi + 8);
    edi = pop(c);
    if (s32(eax) > 16) goto atA6B6A2;
    edx = 1;
    ecx = esi;
    enter(c, esp, game::exe::fn::script::luaD_growstack, game::exe::fn::script::luaG_errormsg + 0x62);  // luaD_growstack
atA6B6A2:
    memory<u32>(esi + 8) += 0x10u;
    eax = memory<u32>(esi + 8);
    push(c, 1);
    edx = eax - 0x20;
    ecx = esi;
    enter(c, esp, game::exe::fn::script::fn_A69580, game::exe::fn::script::luaG_errormsg + 0x75);
atA6B6B5:
    ecx = esi;
    edx = 2;
    esi = pop(c);
    goto atA69330;
atA6B6D0:
    push(c, ebp);
    ebp = esp;
    edx = memory<u32>(ebp + 0xC);
    push(c, edi);
    edi = memory<u32>(ebp + 8);
    eax = ebp + 0x10;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::luaO_pushvfstring, game::exe::fn::script::fn_A6B6D0 + 0x15);  // luaO_pushvfstring
    push(c, eax);
    enter(c, esp, game::exe::fn::other::addinfo, game::exe::fn::script::fn_A6B6D0 + 0x1B);  // addinfo
    ecx = edi;
    edi = pop(c);
    ebp = pop(c);
    goto atA6B640;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::fn_A6B6D0), "lanec_script", "sub_A6B6D0", enter_A6B6D0},
};
const bool installed = install(rows);
}  // namespace
}
