// xsharedbe2c70b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbe2c70b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedbe2c70b {
namespace {
// BE2C70
// to be polished: plain form, because: plain form asked for
void enter_BE2C70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool overflow = false;
    eax = memory<u32>(esp + 4);
    push(c, esi);
    push(c, edi);
    esi = ecx;
    edi = 0;
    memory<u32>(esi + 0x18) = edi;
    push(c, 0x13880u);
    memory<u32>(esi + 0x1C) = edi;
    eax += 0xFFFFFFFFu;
    ecx = esi + 0x24;
    push(c, edi);
    memory<u32>(esi + 0x14) = eax;
    memory<u32>(esi + 0x20) = edi;
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memset, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0x28);  // _memset
    edx = memory<u32>(esi + 0x14);
    esp += 0xCu;
    if (s32(edx) <= 0) goto atBE2D93;
    eax = memory<u32>(esi + 0x14);
    ecx = 0;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    push(c, ebx);
    ecx = 0 - ecx;
    ecx |= eax;
    push(c, ecx);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0x50);  // operator_new
    memory<u32>(esi + 4) = eax;
    eax = memory<u32>(esi + 0x14);
    ecx = 0;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    push(c, ecx);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0x6C);  // operator_new
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(esi + 0x14);
    ecx = 0;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    push(c, ecx);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0x88);  // operator_new
    memory<u32>(esi + 0xC) = eax;
    eax = memory<u32>(esi + 0x14);
    ecx = 0;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    push(c, ecx);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0xA4);  // operator_new
    memory<u32>(esi + 0x10) = eax;
    eax = memory<u32>(esi + 0x14);
    esp += 0x10u;
    ebx = 0;
    if (s32(eax) <= 0) goto atBE2D92;
    push(c, ebp);
    ebp = memory<u32>(game::exe::var::import::kernel32_CreateThread);
    ebx = ebx;
atBE2D30:
    setLow(ecx, 1);
    edi = ebx * 4;
    enter(c, esp, game::exe::fn::other::BSP_Event_Create, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0xCE);  // Event_Create
    ecx = memory<u32>(esi + 0xC);
    memory<u32>(edi + ecx) = eax;
    setLow(ecx, 1);
    enter(c, esp, game::exe::fn::other::BSP_Event_Create, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0xDB);  // Event_Create
    edx = memory<u32>(esi + 0x10);
    memory<u32>(edi + edx) = eax;
    eax = memory<u32>(esi + 0x10);
    ecx = memory<u32>(edi + eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    enter(c, esp, eax, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0xEE);
    ecx = memory<u32>(esi + 8);
    ecx += edi;
    push(c, ecx);
    push(c, 4);
    push(c, esi);
    push(c, game::exe::fn::app::BSP_FrameJobPool_ThreadEntry);
    push(c, 0);
    push(c, 0);
    enter(c, esp, ebp, game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0x102);
    edx = memory<u32>(esi + 4);
    memory<u32>(edi + edx) = eax;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + edi);
    push(c, 2);
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_SetThreadPriority), game::exe::fn::app::BSP_FrameJobPool_CreateWorkers + 0x117);
    edx = memory<u32>(esi + 0x14);
    ebx += 1;
    if (s32(ebx) < s32(edx)) goto atBE2D30;
    ebp = pop(c);
atBE2D92:
    ebx = pop(c);
atBE2D93:
    edi = pop(c);
    esi = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::app::BSP_FrameJobPool_CreateWorkers), "auto_mixed", "FrameJobPool_CreateWorkers", enter_BE2C70},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BE2C70 = &::game::xsharedbe2c70b::enter_BE2C70; extern "C" void k3_00BE2C70(x32::Cpu& c) { k3a_00BE2C70(c); }   // K3 direct target (batch 6: adapter of this module)
