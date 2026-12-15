// xshared7ccbe0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared7ccbe0m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared7ccbe0m {
namespace {
// 7CCBE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_7CCBE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, esi);
    esi = ecx;
    if (memory<u32>(esi + 0x15C) != 0) goto at7CCC80;
    if (memory<u32>(esi + 0x9D4) == 0) goto at7CCC77;
    ecx = memory<u32>(esi + 0x9D4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, ebp);
    push(c, edi);
    edi = ecx;
    enter(c, esp, edx, 0x7CCC0Au);
    ebp = eax;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x10);
    ecx = edi;
    enter(c, esp, edx, 0x7CCC15u);
    edi = pop(c);
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; }
    ebp = pop(c);
    if (zero) goto at7CCC77;
    eax = 1;
    if ((memory<u8>(0xF872E0u) & u8(eax)) != 0) goto at7CCC4F;
    memory<u32>(0xF872E0u) |= eax;
    push(c, 0xCDDC90u);
    memory<u32>(0xF872D8u) = 0;
    memory<u32>(0xF872DCu) = 0;
    enter(c, esp, 0xBF6FF5u, 0x7CCC4Cu);
    esp += 4;
at7CCC4F:
    ecx = memory<u32>(esi + 0x9D4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    enter(c, esp, edx, 0x7CCC5Cu);
    push(c, eax);
    ecx = 0xF872D8u;
    enter(c, esp, 0x41E350u, 0x7CCC67u);  // NativeString_AssignCString
    eax = memory<u32>(0xF872DCu);
    if (eax != 0) goto at7CCC99;
    eax = 0xF872D5u;
    esi = pop(c);
    c.esp = esp + 4; return;
at7CCC77:
    if (memory<u32>(esi + 0x15C) == 0) goto at7CCC88;
at7CCC80:
    esi = memory<u32>(esi + 0x160);
    goto at7CCC8E;
at7CCC88:
    esi = memory<u32>(esi + 0x158);
at7CCC8E:
    if (esi != 0) goto at7CCC97;
    esi = 0xF872D5u;
at7CCC97:
    eax = esi;
at7CCC99:
    esi = pop(c);
    c.esp = esp + 4; return;
}

// 7ED4B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_7ED4B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 0x3D0);
    if (ecx == 0) goto at7ED4C4;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC0);
    { leaveTo(c, entry, edx); return; }
at7ED4C4:
    eax = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x7CCBE0, "auto_mixed", "sub_7CCBE0", enter_7CCBE0},
    {0x7ED4B0, "auto_mixed", "sub_7ED4B0", enter_7ED4B0},
};
const bool installed = install(rows);
}  // namespace
}
