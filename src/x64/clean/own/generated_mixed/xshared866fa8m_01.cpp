// xshared866fa8m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared866fa8m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared866fa8m {
namespace {
// 866FA8
// to be polished: plain form, because: stack at ret
void enter_866FA8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    goto at866FA8;
at866FA0:
    ecx = memory<u32>(ebx);
    if (memory<u8>(ecx + 0x10) == 0) goto at867017;
at866FA8:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::shared::fn_866FA8 + 0x8);
    esi = eax;
    memory<u32>(esp + 0x18) = esi;
    eax = memory<u32>(ebp + 0xC);
    eax += memory<u32>(esp + 0x10);
    memory<u32>(esp + 0x24) = 0;
    edi = memory<u32>(eax);
    if (edi == esi) goto at866FF5;
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(eax) = esi;
    if (zero) goto at866FDB;
    eax = esi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::shared::fn_866FA8 + 0x33);
at866FDB:
    if (edi == 0) goto at866FF5;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::shared::fn_866FA8 + 0x41);
    if (eax != 0) goto at866FF5;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::shared::fn_866FA8 + 0x4D);
at866FF5:
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0xFFFFFFFFu;
    if (zero) goto at867017;
    ecx = esi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::shared::fn_866FA8 + 0x63);
    if (eax != 0) goto at867017;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_866FA8 + 0x6F);
at867017:
    memory<u32>(esp + 0x10) += 4;
    ebx += 4;
    if (ebx != memory<u32>(esp + 0x14)) goto at866FA0;
    edi = pop(c);
    esi = pop(c);
    ecx = memory<u32>(esp + 0x14);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x18u;
    c.esp = esp + 4; return;
}

// 86B69F
// to be polished: plain form, because: stack at ret
void enter_86B69F(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    ecx = esp + 0x10;
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(ecx + 4);
    edi = pop(c);
    memory<u32>(eax) = edx;
    memory<u32>(eax + 4) = ecx;
    esi = pop(c);
    esp += 0x10u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_866FA8), "auto_mixed", "sub_866FA8", enter_866FA8},
    {s32(game::exe::fn::shared::fn_86B69F), "auto_mixed", "sub_86B69F", enter_86B69F},
};
const bool installed = install(rows);
}  // namespace
}
