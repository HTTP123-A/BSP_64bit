// xmenu6878f0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu6878f0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0xC);
    edi = memory<u32>(esi + 0x40);
    ebx = 0;
    if (memory<u8>(edi + 5) == u8(ebx)) goto at68790F;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x1F);
at68790F:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::screen::commitVisibility, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x2C);  // FrontEndScreen_CommitVisibility
    edi = memory<u32>(esi + 0x44);
    if (memory<u8>(edi + 5) == u8(ebx)) goto at68792D;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x3D);
at68792D:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::screen::commitVisibility, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x4A);  // FrontEndScreen_CommitVisibility
    edi = memory<u32>(esi + 0x48);
    if (memory<u8>(edi + 5) == u8(ebx)) goto at68794B;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x5B);
at68794B:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::screen::commitVisibility, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x68);  // FrontEndScreen_CommitVisibility
    edi = memory<u32>(esi + 0x4C);
    if (memory<u8>(edi + 5) == u8(ebx)) goto at687969;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x1C);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x79);
at687969:
    ecx = edi;
    memory<u8>(edi + 4) = u8(u8(ebx));
    memory<u8>(edi + 5) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::screen::commitVisibility, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x86);  // FrontEndScreen_CommitVisibility
    ecx = memory<u32>(esi + 0x40);
    if (ecx == ebx) goto at687989;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0x96);
    memory<u32>(esi + 0x40) = ebx;
at687989:
    ecx = memory<u32>(esi + 0x44);
    if (ecx == ebx) goto at68799C;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0xA9);
    memory<u32>(esi + 0x44) = ebx;
at68799C:
    ecx = memory<u32>(esi + 0x48);
    if (ecx == ebx) goto at6879AF;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0xBC);
    memory<u32>(esi + 0x48) = ebx;
at6879AF:
    ecx = memory<u32>(esi + 0x4C);
    if (ecx == ebx) goto at6879C2;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006 + 0xCF);
    memory<u32>(esi + 0x4C) = ebx;
at6879C2:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_FrontEndManager_DeactivateAndHideScreens_006), "auto_menu", "FrontEndManager_DeactivateAndHideScreens", enter_6878F0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006878F0 = &::game::xmenu6878f0b::enter_6878F0; extern "C" void k3_006878F0(x32::Cpu& c) { k3a_006878F0(c); }   // K3 direct target (batch 6: adapter of this module)
