// xsceneae5550a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneae5550a_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneae5550a {
namespace {
// AE5550
// to be polished: plain form, because: plain form asked for
void enter_AE5550(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_FoliageQuadNode_Read);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x28u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    push(c, edi);
    memory<u32>(esp + 0x24) = esi;
    memory<u32>(esi + 0x14) = ebx;
    memory<u32>(esi + 0x18) = ebx;
    memory<u32>(esi + 0x1C) = ebx;
    eax = memory<u32>(esp + 0x4C);
    fpu.push(memory<float>(eax));
    edi = memory<u32>(esp + 0x48);
    memory<float>(esi) = float(fpu.pop());
    push(c, ebx);
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<float>(esi + 4) = float(fpu.pop());
    memory<u32>(esp + 0x44) = ebx;
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0xC) = float(fpu.pop());
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x59);
    ebp = eax;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x38);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x65);
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x48) = eax;
    memory<u32>(esi + 0x54) = ebx;
    memory<u32>(esi + 0x24) = ebx;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x38);
    push(c, ebx);
    ecx = edi;
    if (zero) goto atAE55EB;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x7C);
    memory<u32>(esi + 0x4C) = eax;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x44);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x89);
    memory<float>(esi + 0x40) = float(fpu.pop());
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x44);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x96);
    goto atAE584F;
atAE55EB:
    fpu.push(memory<float>(esi + 0xC));
    { const u32 bits = memory<u32>(esi + 4); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu.push(memory<float>(esi + 8));
    memory<u32>(esp + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(esi); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    memory<u32>(esp + 0x4C) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x4C));
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    fpu.push(memory<float>(esp + 0x14));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x18) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0xFA);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = 1;
    if (zero) goto atAE56BB;
    memory<u32>(esi + 0x24) += ebp;
    push(c, 0x58u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x10D);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x4C) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x40) = u8(1);
    if (zero) goto atAE56B0;
    { const u32 bits = memory<u32>(esi + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x28;
    push(c, ecx);
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    ecx = eax;
    memory<u32>(esp + 0x30) = x1.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    enter(c, esp, game::exe::fn::ocean::BSP_FoliageQuadNode_Read, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x157);  // FoliageQuadNode_Read
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x2C) = eax;
    goto atAE56BE;
atAE56B0:
    eax = 0;
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x2C) = eax;
    goto atAE56BE;
atAE56BB:
    memory<u32>(esi + 0x2C) = ebx;
atAE56BE:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x38);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x178);
    if (eax == 0) goto atAE5735;
    memory<u32>(esi + 0x24) += ebp;
    push(c, 0x58u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x186);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x4C) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x40) = u8(2);
    if (zero) goto atAE572A;
    { const u32 bits = memory<u32>(esi + 8); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x10); x2 = {}; x2.u[0] = bits; }
    ecx = esp + 0x28;
    push(c, ecx);
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    ecx = eax;
    memory<u32>(esp + 0x30) = x2.u[0];
    memory<u32>(esp + 0x34) = x1.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    enter(c, esp, game::exe::fn::ocean::BSP_FoliageQuadNode_Read, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x1D1);  // FoliageQuadNode_Read
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x30) = eax;
    goto atAE5738;
atAE572A:
    eax = 0;
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x30) = eax;
    goto atAE5738;
atAE5735:
    memory<u32>(esi + 0x30) = ebx;
atAE5738:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x38);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x1F2);
    if (eax == 0) goto atAE57AF;
    memory<u32>(esi + 0x24) += ebp;
    push(c, 0x58u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x200);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x4C) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x40) = u8(3);
    if (zero) goto atAE57A4;
    { const u32 bits = memory<u32>(esp + 0x10); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0xC); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 8); x1 = {}; x1.u[0] = bits; }
    ecx = esp + 0x28;
    push(c, ecx);
    memory<u32>(esp + 0x2C) = x2.u[0];
    { const u32 bits = memory<u32>(esp + 0x18); x2 = {}; x2.u[0] = bits; }
    push(c, edi);
    ecx = eax;
    memory<u32>(esp + 0x34) = x2.u[0];
    memory<u32>(esp + 0x38) = x1.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    enter(c, esp, game::exe::fn::ocean::BSP_FoliageQuadNode_Read, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x24B);  // FoliageQuadNode_Read
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x34) = eax;
    goto atAE57B2;
atAE57A4:
    eax = 0;
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x34) = eax;
    goto atAE57B2;
atAE57AF:
    memory<u32>(esi + 0x34) = ebx;
atAE57B2:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x38);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x26C);
    if (eax == 0) goto atAE5828;
    memory<u32>(esi + 0x24) += ebp;
    push(c, 0x58u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x27A);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x4C) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x40) = u8(4);
    if (zero) goto atAE581D;
    { const u32 bits = memory<u32>(esi); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x14); x1 = {}; x1.u[0] = bits; }
    ecx = esp + 0x28;
    push(c, ecx);
    memory<u32>(esp + 0x30) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x14); x1 = {}; x1.u[0] = bits; }
    push(c, edi);
    ecx = eax;
    memory<u32>(esp + 0x38) = x1.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    enter(c, esp, game::exe::fn::ocean::BSP_FoliageQuadNode_Read, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x2C4);  // FoliageQuadNode_Read
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x38) = eax;
    goto atAE582B;
atAE581D:
    eax = 0;
    memory<u8>(esp + 0x40) = u8(u8(ebx));
    memory<u32>(esi + 0x38) = eax;
    goto atAE582B;
atAE5828:
    memory<u32>(esi + 0x38) = ebx;
atAE582B:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x38);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x2E5);
    memory<u32>(esi + 0x4C) = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x44);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x2F2);
    memory<float>(esi + 0x40) = float(fpu.pop());
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x44);
    push(c, ebx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_FoliageQuadNode_Read + 0x2FF);
atAE584F:
    ecx = memory<u32>(esp + 0x38);
    memory<float>(esi + 0x44) = float(fpu.pop());
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x34u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ocean::BSP_FoliageQuadNode_Read), "auto_scene", "FoliageQuadNode_Read", enter_AE5550},
};
const bool installed = install(rows);
}  // namespace
}
// k3_00AE5550 moved to scene/foliage.cpp (17/12 lane A: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
