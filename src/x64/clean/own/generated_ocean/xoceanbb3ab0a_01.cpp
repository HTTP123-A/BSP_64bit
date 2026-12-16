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
    push(c, game::exe::fn::eh::BSP_OceanHeightGenerator_ConstructDerived);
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
    enter(c, esp, game::exe::fn::ocean::BSP_OceanHeightGenerator_Construct, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x3B);  // OceanHeightGenerator_Construct
    fpu.push(0.0);
    ecx = memory<u32>(esi + 0x70);
    push(c, 1);
    push(c, ecx);
    memory<u32>(esi) = game::exe::vtable::Heights;
    memory<float>(esp) = float(fpu.pop());
    ebp = memory<u32>(game::exe::var::mission::renderer);
    ebx = memory<u32>(ebp);
    edi = ecx;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x20);
    push(c, 0);
    push(c, 0x4Bu);
    memory<u32>(esp + 0x2C) = 0;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x6A);
    edx = memory<u32>(edi);
    push(c, eax);
    eax = memory<u32>(edx + 0x1C);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x74);
    edx = memory<u32>(ebx + 0x94);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x7F);
    push(c, 0x40u);
    edi = eax;
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x88);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x30) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1C) = u8(1);
    if (zero) goto atBB3B51;
    ecx = eax;
    enter(c, esp, game::exe::fn::render::startTargets, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x9F);  // FrameTargets_Construct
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
    enter(c, esp, game::exe::fn::render::colourTarget, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0xB8);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(esi + 0x40);
    push(c, edi);
    enter(c, esp, game::exe::fn::render::depthTarget, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0xC1);  // FrameTargets_SetDepthSurface
    push(c, 0x40u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0xC8);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x30) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1C) = u8(2);
    if (zero) goto atBB3B91;
    ecx = eax;
    enter(c, esp, game::exe::fn::render::startTargets, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0xDF);  // FrameTargets_Construct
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
    enter(c, esp, game::exe::fn::render::colourTarget, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0xF8);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(esi + 0x5C);
    push(c, edi);
    enter(c, esp, game::exe::fn::render::depthTarget, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x101);  // FrameTargets_SetDepthSurface
    push(c, 0x40u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x108);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x30) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1C) = u8(3);
    if (zero) goto atBB3BD1;
    ecx = eax;
    enter(c, esp, game::exe::fn::render::startTargets, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x11F);  // FrameTargets_Construct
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
    enter(c, esp, game::exe::fn::render::colourTarget, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x138);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(esi + 0x2C);
    push(c, edi);
    enter(c, esp, game::exe::fn::render::depthTarget, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x141);  // FrameTargets_SetDepthSurface
    if (edi == 0) goto atBB3C0B;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x14F);
    if (eax != 0) goto atBB3C0B;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived + 0x15B);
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
    {s32(game::exe::fn::ocean::BSP_OceanHeightGenerator_ConstructDerived), "auto_ocean", "OceanHeightGenerator_ConstructDerived", enter_BB3AB0},
};
const bool installed = install(rows);
}  // namespace
}
