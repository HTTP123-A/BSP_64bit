// xmenu6878f0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu6878f0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu6878f0b {
namespace {
// 6878F0
// to be polished: plain form, because: plain form asked for
void enter_6878F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, edi);
    enter(c, esp, edx, 0x6878FCu);
    edi = memory<u32>(esi + 0x40);
    ebx = 0;
    if (memory<u8>(edi + 5) == u8(ebx)) goto at68790F;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, 0x68790Fu);
at68790F:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, 0x4F83B0u, 0x68791Cu);  // FrontEndScreen_CommitVisibility
    edi = memory<u32>(esi + 0x44);
    if (memory<u8>(edi + 5) == u8(ebx)) goto at68792D;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, 0x68792Du);
at68792D:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, 0x4F83B0u, 0x68793Au);  // FrontEndScreen_CommitVisibility
    edi = memory<u32>(esi + 0x48);
    if (memory<u8>(edi + 5) == u8(ebx)) goto at68794B;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, 0x68794Bu);
at68794B:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, 0x4F83B0u, 0x687958u);  // FrontEndScreen_CommitVisibility
    edi = memory<u32>(esi + 0x4C);
    if (memory<u8>(edi + 5) == u8(ebx)) goto at687969;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, 0x687969u);
at687969:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, 0x4F83B0u, 0x687976u);  // FrontEndScreen_CommitVisibility
    ecx = memory<u32>(esi + 0x40);
    if (ecx == ebx) goto at687989;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, 0x687986u);
    memory<u32>(esi + 0x40) = ebx;
at687989:
    ecx = memory<u32>(esi + 0x44);
    if (ecx == ebx) goto at68799C;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, 0x687999u);
    memory<u32>(esi + 0x44) = ebx;
at68799C:
    ecx = memory<u32>(esi + 0x48);
    if (ecx == ebx) goto at6879AF;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, 0x6879ACu);
    memory<u32>(esi + 0x48) = ebx;
at6879AF:
    ecx = memory<u32>(esi + 0x4C);
    if (ecx == ebx) goto at6879C2;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, 0x6879BFu);
    memory<u32>(esi + 0x4C) = ebx;
at6879C2:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x6878F0, "auto_menu", "FrontEndManager_DeactivateAndHideScreens", enter_6878F0},
};
const bool installed = install(rows);
}  // namespace
}
