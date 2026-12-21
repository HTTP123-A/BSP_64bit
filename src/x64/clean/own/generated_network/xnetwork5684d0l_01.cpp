// xnetwork5684d0l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5684d0l_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout5684d0l {
namespace {
// 5684D0
// to be polished: plain form, because: plain form asked for
void enter_5684D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    esp -= 0x1Cu;
    push(c, esi);
    push(c, edi);
    esi = ecx;
    ecx = memory<u32>(esi + 0x94);
    eax = esp + 0x18;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x17);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esi + 0x260));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<u32>(esp + 0xC) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x3C);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x94);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x56);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0x94);
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x73);  // GuiWidget_CloneSubtree
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x18;
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = eax;
    memory<u32>(esi + 0xC0) = eax;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0xA9);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xC0);
    push(c, 1);
    push(c, game::exe::var::text::FE_multi_createrankmin);  // "FE.multi_createrankmin"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0xBB);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xC0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0xCA);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x124);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    push(c, ecx);
    ecx = memory<u32>(esi + 0xA4);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0xE8);  // GuiWidget_CloneSubtree
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 8));
    edx = esp + 0x18;
    memory<float>(esp + 0x1C) = float(fpu.pop());
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = eax;
    memory<u32>(esi + 0xDC) = eax;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x11A);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0x94);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x12C);  // GuiWidget_CloneSubtree
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = eax;
    memory<u32>(esi + 0xC4) = eax;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x15E);  // GuiWidget_SetResolvedPosition
    push(c, 1);
    ecx = memory<u32>(esi + 0xC4);
    push(c, game::exe::var::rdata::rdata_CEED40);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x170);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x17F);
    ecx = memory<u32>(esi + 0xC4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x18E);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x124);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x1AC);  // GuiWidget_CloneSubtree
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 8));
    edx = esp + 0x18;
    memory<float>(esp + 0x1C) = float(fpu.pop());
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = eax;
    memory<u32>(esi + 0xC8) = eax;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x1DE);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xC8);
    push(c, 1);
    push(c, game::exe::var::text::FE_multi_createrankmax);  // "FE.multi_createrankmax"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x1F0);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xC8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x1FF);
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0xA4);
    push(c, eax);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x21D);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x124);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<u32>(esi + 0xE0) = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x235);  // GuiWidget_CloneSubtree
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xE0);
    edx = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    memory<u32>(esi + 0xCC) = eax;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x26B);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xCC);
    eax = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x29B);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xCC);
    push(c, 1);
    push(c, game::exe::var::rdata::rdata_CEED40);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x2AD);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xE0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x2BC);
    ecx = memory<u32>(esi + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x2CB);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x124);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x2E9);  // GuiWidget_CloneSubtree
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 8));
    edx = esp + 0x18;
    memory<float>(esp + 0x1C) = float(fpu.pop());
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = eax;
    memory<u32>(esi + 0xD4) = eax;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x31B);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xD4);
    push(c, 1);
    push(c, game::exe::var::text::FE_multi_createdroprate);  // "FE.multi_createdroprate"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x32D);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esi + 0xD4);
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    edi = memory<u32>(eax);
    eax = memory<u32>(edx + 0x198);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x345);
    ecx = memory<u32>(esi + 0xD4);
    edx = memory<u32>(edi + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x351);
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0xA4);
    push(c, eax);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x36F);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x124);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<u32>(esi + 0xE4) = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x387);  // GuiWidget_CloneSubtree
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xE4);
    edx = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    memory<u32>(esi + 0xD8) = eax;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x3BD);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xD8);
    eax = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x3ED);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xD8);
    push(c, 1);
    push(c, game::exe::var::rdata::rdata_CEED40);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x3FF);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xE4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x40E);
    ecx = memory<u32>(esi + 0xD8);
    edi = memory<u32>(ecx);
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x198);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x426);
    ecx = memory<u32>(esi + 0xD8);
    edx = memory<u32>(edi + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x432);
    fpu.push(memory<float>(esp + 8));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEED08));
    push(c, ecx);
    ecx = esi + 0x188;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions + 0x453);  // GuiScroller_SetScrollRange
    edi = pop(c);
    esi = pop(c);
    esp += 0x1Cu;
    c.esp = esp + 4; return;
}


x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions), "auto_network", "MultiSessionBrowserScreen_BuildCreateOptions", enter_5684D0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005684D0 = &::game::xlayout5684d0l::enter_5684D0; extern "C" void k3_005684D0(x32::Cpu& c) { k3a_005684D0(c); }   // K3 direct target (batch 6: adapter of this module)
