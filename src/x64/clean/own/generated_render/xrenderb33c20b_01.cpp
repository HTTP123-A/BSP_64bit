// xrenderb33c20b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb33c20b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb33c20b {
namespace {
// B33DA0
// to be polished: plain form, because: plain form asked for
void enter_B33DA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    x0 = {};
    push(c, esi);
    esi = ecx;
    push(c, edi);
    edi = esi + 0x14;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D5F1F0;
    memory<u8>(esi + 4) = u8(0);
    memory<u8>(esi + 5) = u8(0);
    memory<u32>(esi + 8) = 0;
    memory<u32>(edi) = 0;
    setLow(ecx, 0);
    memory<u32>(game::exe::var::data::data_108D6E4) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Event_Create, game::exe::fn::render::BSP_RendererControlWorker_Construct + 0x34);  // Event_Create
    setLow(ecx, 0);
    memory<u32>(esi + 0xC) = eax;
    enter(c, esp, game::exe::fn::other::BSP_Event_Create, game::exe::fn::render::BSP_RendererControlWorker_Construct + 0x3E);  // Event_Create
    push(c, edi);
    push(c, 4);
    push(c, esi);
    push(c, game::exe::fn::render::BSP_RendererControlWorker_Thread);
    push(c, 0);
    push(c, 0);
    memory<u32>(esi + 0x10) = eax;
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_CreateThread), game::exe::fn::render::BSP_RendererControlWorker_Construct + 0x54);
    push(c, u32(-2));
    push(c, eax);
    memory<u32>(esi + 8) = eax;
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_SetThreadPriority), game::exe::fn::render::BSP_RendererControlWorker_Construct + 0x60);
    eax = memory<u32>(esi + 8);
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::shared::resumeThread), game::exe::fn::render::BSP_RendererControlWorker_Construct + 0x6A);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_RendererControlWorker_Construct), "auto_render", "RendererControlWorker_Construct", enter_B33DA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B33DA0 = &::game::xrenderb33c20b::enter_B33DA0; extern "C" void k3_00B33DA0(x32::Cpu& c) { k3a_00B33DA0(c); }   // K3 direct target (batch 6: adapter of this module)
