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
    enter(c, esp, edx, game::exe::fn::shared::fn_7CCBE0 + 0x2A);
    ebp = eax;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x10);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::shared::fn_7CCBE0 + 0x35);
    edi = pop(c);
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; }
    ebp = pop(c);
    if (zero) goto at7CCC77;
    eax = 1;
    if ((memory<u8>(game::exe::var::data::data_F872E0) & u8(eax)) != 0) goto at7CCC4F;
    memory<u32>(game::exe::var::data::data_F872E0) |= eax;
    push(c, game::exe::fn::other::fn_CDDC90);
    memory<u32>(game::exe::var::data::data_F872D8) = 0;
    memory<u32>(game::exe::var::data::data_F872DC) = 0;
    enter(c, esp, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_7CCBE0 + 0x6C);
    esp += 4;
at7CCC4F:
    ecx = memory<u32>(esi + 0x9D4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    enter(c, esp, edx, game::exe::fn::shared::fn_7CCBE0 + 0x7C);
    push(c, eax);
    ecx = game::exe::var::data::data_F872D8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::shared::fn_7CCBE0 + 0x87);  // NativeString_AssignCString
    eax = memory<u32>(game::exe::var::data::data_F872DC);
    if (eax != 0) goto at7CCC99;
    eax = game::exe::var::data::data_F872D5;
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
    esi = game::exe::var::data::data_F872D5;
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
    {s32(game::exe::fn::shared::fn_7CCBE0), "auto_mixed", "sub_7CCBE0", enter_7CCBE0},
    {s32(game::exe::fn::shared::fn_7ED4B0), "auto_mixed", "sub_7ED4B0", enter_7ED4B0},
};
const bool installed = install(rows);
}  // namespace
}
