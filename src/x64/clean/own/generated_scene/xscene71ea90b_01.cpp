// xscene71ea90b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene71ea90b_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene71ea90b {
namespace {
// 71EA90
// to be polished: plain form, because: plain form asked for
void enter_71EA90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ecx);
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    esp -= 8;
    eax = esp;
    esi = esp + 0x14;
    memory<u32>(eax + 4) = esi;
    esi = memory<u32>(esp + 0x1C);
    edi = ecx;
    edx = game::exe::var::text::followMode;  // "followMode"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::PathFollowParams_Read_0071ea90 + 0x2E);
    eax = memory<u32>(esp + 0xC);
    memory<u32>(edi) = eax;
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::startMode;  // "startMode"
    ecx = 0;
    ebx = esp + 0x1C;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::PathFollowParams_Read_0071ea90 + 0x58);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(edi + 4) = eax;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::PathFollowParams_Read_0071ea90), "auto_scene", "PathFollowParams_Read", enter_71EA90},
};
const bool installed = install(rows);
}  // namespace
}
