// xoceanbb3ab0a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanbb3ab0a_calls.h"
#include "../auto/plain_support.h"

namespace game::xoceanbb3ab0a {
namespace {
// BB3AB0
// to be polished: plain form, because: plain form asked for
void enter_BB3AB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCC42A9u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ecx);
    eax = memory<u32>(esp + 0x20);
    edx = memory<u32>(esp + 0x18);
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    esi = ecx;
    ecx = memory<u32>(esp + 0x2C);
    push(c, eax);
    eax = memory<u32>(esp + 0x28);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0xBA94F0u, 0xBB3AEBu);  // OceanHeightGenerator_Construct
    fpu.push(0.0);
    ecx = memory<u32>(esi + 0x70);
    push(c, 1);
    push(c, ecx);
    memory<u32>(esi) = 0xD64168u;
    memory<float>(esp) = float(fpu.pop());
    ebp = memory<u32>(0xF8D394u);
    ebx = memory<u32>(ebp);
    edi = ecx;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x20);
    push(c, 0);
    push(c, 0x4Bu);
    memory<u32>(esp + 0x2C) = 0;
    enter(c, esp, eax, 0xBB3B1Au);
    edx = memory<u32>(edi);
    push(c, eax);
    eax = memory<u32>(edx + 0x1C);
    ecx = edi;
    enter(c, esp, eax, 0xBB3B24u);
    edx = memory<u32>(ebx + 0x94);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, 0xBB3B2Fu);
    push(c, 0x40u);
    edi = eax;
    enter(c, esp, 0xBF681Bu, 0xBB3B38u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x30) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1C) = u8(1);
    if (zero) goto atBB3B51;
    ecx = eax;
    enter(c, esp, 0xB1FBB0u, 0xBB3B4Fu);  // FrameTargets_Construct
    goto atBB3B53;
atBB3B51:
    eax = 0;
atBB3B53:
    ecx = memory<u32>(esi + 0x70);
    push(c, ecx);
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0x24) = u8(0);
    memory<u32>(esi + 0x40) = eax;
    enter(c, esp, 0xB1FAB0u, 0xBB3B68u);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(esi + 0x40);
    push(c, edi);
    enter(c, esp, 0xB1FB00u, 0xBB3B71u);  // FrameTargets_SetDepthSurface
    push(c, 0x40u);
    enter(c, esp, 0xBF681Bu, 0xBB3B78u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x30) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1C) = u8(2);
    if (zero) goto atBB3B91;
    ecx = eax;
    enter(c, esp, 0xB1FBB0u, 0xBB3B8Fu);  // FrameTargets_Construct
    goto atBB3B93;
atBB3B91:
    eax = 0;
atBB3B93:
    edx = memory<u32>(esi + 0x48);
    push(c, edx);
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0x24) = u8(0);
    memory<u32>(esi + 0x5C) = eax;
    enter(c, esp, 0xB1FAB0u, 0xBB3BA8u);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(esi + 0x5C);
    push(c, edi);
    enter(c, esp, 0xB1FB00u, 0xBB3BB1u);  // FrameTargets_SetDepthSurface
    push(c, 0x40u);
    enter(c, esp, 0xBF681Bu, 0xBB3BB8u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x30) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1C) = u8(3);
    if (zero) goto atBB3BD1;
    ecx = eax;
    enter(c, esp, 0xB1FBB0u, 0xBB3BCFu);  // FrameTargets_Construct
    goto atBB3BD3;
atBB3BD1:
    eax = 0;
atBB3BD3:
    ecx = memory<u32>(esi + 0x74);
    push(c, ecx);
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0x24) = u8(0);
    memory<u32>(esi + 0x2C) = eax;
    enter(c, esp, 0xB1FAB0u, 0xBB3BE8u);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(esi + 0x2C);
    push(c, edi);
    enter(c, esp, 0xB1FB00u, 0xBB3BF1u);  // FrameTargets_SetDepthSurface
    if (edi == 0) goto atBB3C0B;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(0xCE2220u), 0xBB3BFFu);
    if (eax != 0) goto atBB3C0B;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0xBB3C0Bu);
atBB3C0B:
    ecx = memory<u32>(esp + 0x14);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x10u;
    c.esp = esp + 0x14; return;
}

x32::Rep rows[] = {
    {0xBB3AB0, "auto_ocean", "OceanHeightGenerator_ConstructDerived", enter_BB3AB0},
};
const bool installed = install(rows);
}  // namespace
}
