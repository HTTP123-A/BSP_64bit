// xshared884b64l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared884b64l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared884b64l {
namespace {
// 884B64
// to be polished: plain form, because: plain form asked for
void enter_884B64(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    push(c, ebp);
    ebp = ecx;
    ecx = memory<u32>(esp + 0x18);
    push(c, esi);
    esi = memory<u32>(ebp + 8);
    eax = memory<u32>(esi + 4);
    push(c, edi);
    edi = memory<u32>(eax);
    memory<u32>(esp + 0x18) = edi;
    memory<u32>(esp + 0x14) = esi;
    memory<u32>(esp + 0x10) = ecx;
at884B81:
    { const u32 result = u32(esi); zero = result == 0; }
    eax = memory<u32>(ebp + 8);
    ebx = memory<u32>(eax + 4);
    if (zero) goto at884B8F;
    if (esi == eax) goto at884B94;
at884B8F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_884B64 + 0x30);  // LIBCRT_unmatched_00bf6713
at884B94:
    if (edi == ebx) goto at884BCC;
    if (esi != 0) goto at884BA1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_884B64 + 0x3D);  // LIBCRT_unmatched_00bf6713
at884BA1:
    if (edi != memory<u32>(esi + 4)) goto at884BAB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_884B64 + 0x47);  // LIBCRT_unmatched_00bf6713
at884BAB:
    fpu.push(memory<float>(edi + 0x24));
    edx = memory<u32>(esp + 0x10);
    ecx = esp + 0x14;
    memory<float>(edx) = float(fpu.pop());
    enter(c, esp, game::exe::fn::script::BSP_MissionLuaVariant_AdvancePair, game::exe::fn::shared::fn_884B64 + 0x59);  // MissionLuaVariant_AdvancePair
    memory<u32>(esp + 0x10) += 4;
    edi = memory<u32>(esp + 0x18);
    esi = memory<u32>(esp + 0x14);
    goto at884B81;
at884BCC:
    eax = memory<u32>(esp + 0x20);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_884B64), "auto_mixed", "sub_884B64", enter_884B64},
};
const bool installed = install(rows);
}  // namespace
}
