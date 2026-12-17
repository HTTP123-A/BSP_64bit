// xnetwork5684d0l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5684d0l_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork5684d0l {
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

// 594BF0
// to be polished: plain form, because: plain form asked for
void enter_594BF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_MainMenu_BuildObjectiveRows);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x104u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    memory<u8>(esi + 0x2C4) = u8(1);
    enter(c, esp, game::exe::fn::script::BSP_MainMenu_GetSelectedMission, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x33);  // MainMenu_GetSelectedMission
    edi = eax;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x6B4);
    push(c, edi);
    memory<u32>(esp + 0x28) = edi;
    enter(c, esp, game::exe::fn::script::STL_MissionScoreMap_Index_00594a70, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x4A);  // STL_MissionScoreMap_Index_00594a70
    ecx = edi + 8;
    push(c, ecx);
    edx = 0;
    push(c, 0);
    ecx = edx + 0xA;
    memory<u32>(esp + 0xCC) = eax;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x61);  // FrontEndFrame_Select
    memory<u32>(game::exe::var::menu::menuState) = 0xCu;
    ecx = memory<u32>(esi + 0x2F0);
    memory<u32>(esi + 0x60) = 0;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x81);
    ecx = memory<u32>(esi + 0x244);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x90);
    ecx = memory<u32>(esi + 0x248);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x9F);
    ecx = esi;
    enter(c, esp, game::exe::fn::script::BSP_MainMenu_BindObjectiveGroups, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xA6);  // MainMenu_BindObjectiveGroups
    ecx = memory<u32>(esi + 0x2EC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xB5);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::BSP_MissionRecord_SideIndex, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xBC);  // MissionRecord_SideIndex
    eax = eax * 0x154u;
    ecx = eax + edi + 0xB8;
    memory<u32>(esp + 0x5C) = ecx;
    ecx = memory<u32>(esi + 0x33C);
    enter(c, esp, game::exe::fn::menu::moviePlays, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xD8);  // GuiMovie_IsPlaying
    if (u8(eax) == 0) goto at594CD7;
    ecx = memory<u32>(esi + 0x33C);
    enter(c, esp, game::exe::fn::menu::stopMovie, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xE7);  // GuiMovie_Stop
at594CD7:
    edi = memory<u32>(esi + 0x2D0);
    { const u32 left = edi, right = memory<u32>(esi + 0x2D4), result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = esi + 0x2CC;
    if (carry || zero) goto at594CF0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x100);  // LIBCRT_unmatched_00bf6713
at594CF0:
    ebp = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= ebp) goto at594CFD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x10D);  // LIBCRT_unmatched_00bf6713
at594CFD:
    if (ebx == ebx) goto at594D06;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x116);  // LIBCRT_unmatched_00bf6713
at594D06:
    if (edi == ebp) goto at594D39;
    if (edi < memory<u32>(ebx + 8)) goto at594D14;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x124);  // LIBCRT_unmatched_00bf6713
at594D14:
    edx = memory<u32>(edi);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x13A);  // SceneNode_SetVisibilityFactor
    if (edi < memory<u32>(ebx + 8)) goto at594D34;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x144);  // LIBCRT_unmatched_00bf6713
at594D34:
    edi += 4;
    goto at594CF0;
at594D39:
    ebp = memory<u32>(esi + 0x2E0);
    { const u32 left = ebp, right = memory<u32>(esi + 0x2E4), result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0x2DC;
    if (carry || zero) goto at594D52;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x162);  // LIBCRT_unmatched_00bf6713
at594D52:
    eax = memory<u32>(edi + 8);
    { const u32 left = memory<u32>(edi + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (carry || zero) goto at594D63;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x173);  // LIBCRT_unmatched_00bf6713
at594D63:
    if (edi == edi) goto at594D6C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x17C);  // LIBCRT_unmatched_00bf6713
at594D6C:
    if (ebp == memory<u32>(esp + 0x20)) goto at594DA2;
    if (ebp < memory<u32>(edi + 8)) goto at594D7C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x18C);  // LIBCRT_unmatched_00bf6713
at594D7C:
    eax = memory<u32>(ebp);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1A3);  // SceneNode_SetVisibilityFactor
    if (ebp < memory<u32>(edi + 8)) goto at594D9D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1AD);  // LIBCRT_unmatched_00bf6713
at594D9D:
    ebp += 4;
    goto at594D52;
at594DA2:
    ecx = memory<u32>(ebx + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = memory<u32>(esi + 0x60);
    if (zero) goto at594DB8;
    eax = memory<u32>(ebx + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at594DBD;
at594DB8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1CD);  // LIBCRT_unmatched_00bf6713
at594DBD:
    ecx = memory<u32>(ebx + 4);
    ecx = memory<u32>(ecx + ebp * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1DC);
    eax = memory<u32>(edi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u32>(esi + 0x60);
    if (zero) goto at594DE2;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebp < ecx) goto at594DE7;
at594DE2:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1F7);  // LIBCRT_unmatched_00bf6713
at594DE7:
    ecx = memory<u32>(edi + 4);
    ecx = memory<u32>(ecx + ebp * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x206);
    eax = memory<u32>(ebx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u32>(esi + 0x60);
    if (zero) goto at594E0C;
    ecx = memory<u32>(ebx + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebp < ecx) goto at594E11;
at594E0C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x221);  // LIBCRT_unmatched_00bf6713
at594E11:
    ecx = memory<u32>(ebx + 4);
    fpu.push(1.0);
    edx = memory<u32>(ecx + ebp * 4);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x237);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(edi + 4);
    ebx = memory<u32>(esi + 0x60);
    ebp = 0;
    if (eax == ebp) goto at594E3F;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebx < ecx) goto at594E44;
at594E3F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x254);  // LIBCRT_unmatched_00bf6713
at594E44:
    eax = memory<u32>(edi + 4);
    fpu.push(1.0);
    ecx = memory<u32>(eax + ebx * 4);
    ecx = memory<u32>(ecx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x26A);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, ebp);
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x5C) = ebp;
    memory<u32>(esp + 0x60) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x27E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x58);
    if (eax == ebp) goto at594E8C;
    edx = memory<u32>(esp + 0x54);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::strings::empty);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x299);  // _memcpy
    esp += 0xCu;
at594E8C:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x68;
    memory<u32>(esp + 0x124) = ebp;
    memory<u32>(esp + 0x68) = ebp;
    memory<u32>(esp + 0x6C) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x2B8);  // NativeString_Resize
    eax = memory<u32>(esp + 0x64);
    if (eax == ebp) goto at594EC6;
    ecx = memory<u32>(esp + 0x60);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::globals_back);  // "globals.back"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x2D3);  // _memcpy
    esp += 0xCu;
at594EC6:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x124) = u8(1);
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x34) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x2F3);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebp) goto at594F01;
    edx = memory<u32>(esp + 0x28);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::globals_navigate);  // "globals.navigate"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x30E);  // _memcpy
    esp += 0xCu;
at594F01:
    push(c, 1);
    ebx = 2;
    push(c, 8);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x124) = u8(u8(ebx));
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0x3C) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x332);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebp) goto at594F40;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::FE_naval);  // "FE.naval"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x34D);  // _memcpy
    esp += 0xCu;
at594F40:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x124) = u8(3);
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x36D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebp) goto at594F7B;
    edx = memory<u32>(esp + 0x18);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::globals_continue);  // "globals.continue"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x388);  // _memcpy
    esp += 0xCu;
at594F7B:
    push(c, 1);
    eax = esp + 0x58;
    push(c, eax);
    push(c, ebp);
    push(c, ebx);
    ecx = esp + 0x70;
    push(c, ecx);
    push(c, u32(-93));
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    push(c, u32(-77));
    push(c, 1);
    eax = esp + 0x58;
    push(c, eax);
    push(c, u32(-89));
    push(c, ebp);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::helpBar);
    push(c, u32(-94));
    memory<u8>(esp + 0x158) = u8(4);
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x3C8);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(3);
    if (zero) goto at594FDF;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x3E8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x3EF);  // SizedStoragePool_ReturnBlock
at594FDF:
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(u8(ebx));
    if (zero) goto at595005;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x40E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x415);  // SizedStoragePool_ReturnBlock
at595005:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(1);
    if (zero) goto at59502C;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x435);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x43C);  // SizedStoragePool_ReturnBlock
at59502C:
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0);
    if (zero) goto at595053;
    eax = memory<u32>(esp + 0x60);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x45C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x463);  // SizedStoragePool_ReturnBlock
at595053:
    ecx = memory<u32>(esp + 0x58);
    edi |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = edi;
    if (zero) goto at59507C;
    eax = memory<u32>(esp + 0x54);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x485);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x48C);  // SizedStoragePool_ReturnBlock
at59507C:
    ecx = memory<u32>(esi + 0x3DC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x49A);
    ecx = memory<u32>(esi + 0x1B8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x4A8);
    ecx = memory<u32>(esi + 0x41C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x4B6);
    ecx = memory<u32>(esi + 0x1B8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x4C5);
    ecx = memory<u32>(esi + 0x1B8);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_ClearRows, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x4D0);  // GuiListbox_ClearRows
    ecx = memory<u32>(esi + 0x1B8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x4DF);
    ecx = memory<u32>(esi + 0x24C);
    push(c, ebp);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x4EB);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x20;
    memory<u32>(esi + 0x2B8) = eax;
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x506);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebp) goto at595114;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::GuiFontBilinear_mshd);  // "GuiFontBilinear.mshd"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x521);  // _memcpy
    esp += 0xCu;
at595114:
    ecx = memory<u32>(esi + 0x2B8);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x120) = 5;
    enter(c, esp, game::exe::fn::menu::setShaderName, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x53F);  // GuiText_SetShaderNameAndInvalidateCache
    ecx = memory<u32>(esp + 0x1C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = edi;
    if (zero) goto at595155;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x55E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x565);  // SizedStoragePool_ReturnBlock
at595155:
    ecx = memory<u32>(esi + 0x2B8);
    push(c, 1);
    push(c, game::exe::var::text::globals_obj_pri);  // "globals.obj_pri"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x577);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2B8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x586);
    { const u32 left = memory<u32>(esi + 0x64), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    x0 = {};
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x10) = ebp;
    if (less || zero) goto at5957AC;
    esp = esp;
at595190:
    ecx = memory<u32>(esi + 0x238);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x5AD);  // GuiWidget_CloneSubtree
    edi = eax;
    eax = memory<u32>(esp + 0x10);
    push(c, 0);
    push(c, 0);
    memory<u32>(edi + 0xD8) = eax;
    memory<u8>(edi + 0x78) = u8(0);
    ecx = memory<u32>(esi + 0x1B8);
    push(c, edi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x5CD);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x258);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x5DA);  // GuiWidget_CloneSubtree
    ebp = eax;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x5EC);
    push(c, 0);
    eax = esi + 0x40;
    push(c, eax);
    ecx = ebp;
    memory<u8>(ebp + 0x78) = u8(1);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x5FD);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx + 0x104);
    eax += 0xFFFFFFFFu;
    memory<u32>(ebp + 0xD8) = eax;
    ebx = memory<u32>(esi + 0x284);
    eax = memory<u32>(ebx + 4);
    edx = esp + 0x20;
    push(c, edx);
    push(c, eax);
    push(c, ebx);
    ecx = esi + 0x280;
    enter(c, esp, game::exe::fn::script::STL_ObjectiveWidgetList_AllocateNode_005823b0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x62D);  // STL_ObjectiveWidgetList_AllocateNode_005823b0
    push(c, 1);
    ecx = esi + 0x280;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::STL_xlen_throw_005896f0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x63E);  // STL_xlen_throw_005896f0
    eax = memory<u32>(esp + 0x20);
    memory<u32>(ebx + 4) = eax;
    ecx = memory<u32>(eax + 4);
    memory<u32>(ecx) = eax;
    ecx = memory<u32>(esp + 0x5C);
    eax = memory<u32>(ecx + 0x18);
    if (eax == 0) goto at5955C8;
    ebx = ecx;
    ecx = memory<u32>(ebx + 0x1C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (ecx <= memory<u32>(esp + 0x10)) goto at5955C8;
    eax = 0;
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = eax;
    memory<u32>(esp + 0x3C) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x684);  // NativeString_Resize
    if (memory<u32>(esp + 0x34) == 0) goto at595295;
    edx = memory<u32>(esp + 0x30);
    eax = memory<u32>(esp + 0x34);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::rdata::rdata_CE4300);  // ". |"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x6A2);  // _memcpy
    esp += 0xCu;
at595295:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x84;
    memory<u32>(esp + 0x120) = 6;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x6C8);  // NativeString_FromInt
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0xB4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(7);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x6E4);  // NativeString_Concat
    memory<u32>(esp + 0x54) = eax;
    eax = memory<u32>(ebx + 0x18);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(8);
    if (zero) goto at5952F5;
    ecx = memory<u32>(ebx + 0x1C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (memory<u32>(esp + 0x10) < ecx) goto at5952FA;
at5952F5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x70A);  // LIBCRT_unmatched_00bf6713
at5952FA:
    ecx = memory<u32>(esp + 0x10);
    eax = memory<u32>(ebx + 0x18);
    ecx += ecx;
    ecx += ecx;
    ecx += ecx;
    eax += ecx;
    ecx = memory<u32>(esp + 0x54);
    push(c, eax);
    eax = esp + 0x50;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x728);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(9);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x73A);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(8);
    if (zero) goto at595351;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x75A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x761);  // SizedStoragePool_ReturnBlock
at595351:
    ecx = memory<u32>(esp + 0xB4);
    edi = 0;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(7);
    if (zero) goto at595380;
    eax = memory<u32>(esp + 0xB0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x789);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x790);  // SizedStoragePool_ReturnBlock
at595380:
    ecx = memory<u32>(esp + 0x84);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(6);
    if (zero) goto at5953AD;
    eax = memory<u32>(esp + 0x80);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x7B6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x7BD);  // SizedStoragePool_ReturnBlock
at5953AD:
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at5953D7;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x7E0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x7E7);  // SizedStoragePool_ReturnBlock
at5953D7:
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = edi;
    memory<u32>(esp + 0x24) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x7FC);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == edi) goto at59540A;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CE4300);  // ". |"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x817);  // _memcpy
    esp += 0xCu;
at59540A:
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    ecx = esp + 0x9C;
    memory<u32>(esp + 0x120) = 0xAu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x836);  // NativeString_FromInt
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0xAC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0xBu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x852);  // NativeString_Concat
    edi = eax;
    eax = memory<u32>(ebx + 0x18);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xCu);
    if (zero) goto at595461;
    ecx = memory<u32>(ebx + 0x1C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (memory<u32>(esp + 0x10) < ecx) goto at595466;
at595461:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x876);  // LIBCRT_unmatched_00bf6713
at595466:
    ecx = memory<u32>(esp + 0x10);
    eax = memory<u32>(ebx + 0x18);
    ecx += ecx;
    ecx += ecx;
    ecx += ecx;
    eax += ecx;
    push(c, eax);
    eax = esp + 0x94;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x895);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x124) = u8(0xDu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x8A7);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x94);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xCu);
    if (zero) goto at5954C4;
    ecx = memory<u32>(esp + 0x90);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x8CD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x8D4);  // SizedStoragePool_ReturnBlock
at5954C4:
    ecx = memory<u32>(esp + 0xAC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xBu);
    if (zero) goto at5954F1;
    eax = memory<u32>(esp + 0xA8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x8FA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x901);  // SizedStoragePool_ReturnBlock
at5954F1:
    ecx = memory<u32>(esp + 0x9C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xAu);
    if (zero) goto at59551E;
    eax = memory<u32>(esp + 0x98);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x927);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x92E);  // SizedStoragePool_ReturnBlock
at59551E:
    ecx = memory<u32>(esp + 0x1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at595548;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x951);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x958);  // SizedStoragePool_ReturnBlock
at595548:
    ecx = esp + 0x68;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x968);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xEC;
    push(c, edx);
    memory<u32>(esp + 0x64) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x986);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x54) = float(fpu.pop());
    eax = esp + 0xF8;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x9A0);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x54));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<u32>(esp + 0xB8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xB8;
    memory<float>(esp + 0xBC) = float(fpu.pop());
    memory<u32>(esp + 0xC0) = x0.u[0];
    push(c, ecx);
    goto at59574E;
at5955C8:
    eax = 0;
    push(c, 1);
    push(c, 0x13u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x9EF);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x3C);
    if (ebx == 0) goto at5955FD;
    edx = memory<u32>(esp + 0x38);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::primary_Objective);  // ". primary Objective"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xA0A);  // _memcpy
    esp += 0xCu;
at5955FD:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x8C;
    memory<u32>(esp + 0x120) = 0xEu;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xA30);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0xA4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xA4C);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x10u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xA5E);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xFu);
    if (zero) goto at59567B;
    ecx = memory<u32>(esp + 0xA0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xA84);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xA8B);  // SizedStoragePool_ReturnBlock
at59567B:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xEu);
    if (zero) goto at5956A8;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xAB1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xAB8);  // SizedStoragePool_ReturnBlock
at5956A8:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at5956CE;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xAD7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xADE);  // SizedStoragePool_ReturnBlock
at5956CE:
    push(c, 1);
    push(c, game::exe::var::text::Primary_Objective_Placeholder);  // "Primary Objective Placeholder"
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xAEC);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x258);
    eax = esp + 0xE0;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xAFF);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xD4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xB1D);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = esp + 0xC8;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xB37);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x54));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<u32>(esp + 0x74) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x74;
    memory<float>(esp + 0x78) = float(fpu.pop());
    memory<u32>(esp + 0x7C) = x0.u[0];
    push(c, eax);
at59574E:
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xB65);  // GuiWidget_SetResolvedPosition
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xB6C);  // TextContext_GetNormalizedTextHeight
    fpu.push(memory<float>(esi + 0x2B4));
    { const u32 left = memory<u32>(esp + 0x10), right = 0, result = u32(left - right); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (!zero) goto at59578A;
    push(c, ebp);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_MainMenu_PositionHighlight, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xB8B);  // MainMenu_PositionHighlight
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x50);
    eax = esi + 0x270;
    push(c, eax);
    goto at595797;
at59578A:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x50);
    ecx = esi + 0x260;
    push(c, ecx);
at595797:
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xBAB);
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = memory<u32>(esi + 0x64), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = eax;
    if (less) goto at595190;
at5957AC:
    fpu.push(memory<float>(esi + 0x2B0));
    ecx = memory<u32>(esi + 0x24C);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    push(c, 0);
    memory<float>(esp + 0x18) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xBD7);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esi + 0x2BC) = eax;
    eax = esp + 0xC8;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xBF0);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xD4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esp + 0x64) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xC0E);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x24C);
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = esp + 0xE0;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xC28);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x28));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x2BC);
    eax = esp + 0x74;
    memory<u32>(esp + 0x74) = x0.u[0];
    memory<float>(esp + 0x78) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    memory<u32>(esp + 0x80) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xC5D);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x2BC);
    push(c, 1);
    push(c, game::exe::var::text::globals_obj_sec);  // "globals.obj_sec"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xC6F);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2BC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xC7E);
    ecx = memory<u32>(esi + 0x2BC);
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xC89);  // TextContext_GetNormalizedTextHeight
    fpu.push(memory<float>(esi + 0x2B0));
    { const u32 left = memory<u32>(esi + 0x68), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<u32>(esp + 0x10) = 0;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (less || zero) goto at595E9D;
    goto at5958A0;
at5958A0:
    ecx = memory<u32>(esi + 0x238);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xCBD);  // GuiWidget_CloneSubtree
    ebp = eax;
    eax = memory<u32>(esi + 0x64);
    eax += memory<u32>(esp + 0x10);
    push(c, 0);
    push(c, 0);
    memory<u32>(ebp + 0xD8) = eax;
    memory<u8>(ebp + 0x78) = u8(0);
    ecx = memory<u32>(esi + 0x1B8);
    push(c, ebp);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xCE0);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x258);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xCED);  // GuiWidget_CloneSubtree
    edi = eax;
    push(c, 0);
    eax = esi + 0x40;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x30) = edi;
    memory<u8>(edi + 0x78) = u8(1);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xD04);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx + 0x104);
    eax += 0xFFFFFFFFu;
    memory<u32>(edi + 0xD8) = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xD24);
    edx = memory<u32>(edi);
    eax = esi + 0x260;
    push(c, eax);
    eax = memory<u32>(edx + 0x50);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xD34);
    ebx = memory<u32>(esi + 0x29C);
    edx = memory<u32>(ebx + 4);
    ecx = esp + 0x28;
    push(c, ecx);
    push(c, edx);
    push(c, ebx);
    ecx = esi + 0x298;
    enter(c, esp, game::exe::fn::script::STL_ObjectiveWidgetList_AllocateNode_005823b0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xD4F);  // STL_ObjectiveWidgetList_AllocateNode_005823b0
    push(c, 1);
    ecx = esi + 0x298;
    memory<u32>(esp + 0x2C) = eax;
    enter(c, esp, game::exe::fn::other::STL_xlen_throw_005896f0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xD60);  // STL_xlen_throw_005896f0
    eax = memory<u32>(esp + 0x28);
    memory<u32>(ebx + 4) = eax;
    ecx = memory<u32>(eax + 4);
    memory<u32>(ecx) = eax;
    eax = memory<u32>(esp + 0x5C);
    eax = memory<u32>(eax + 0x28);
    if (eax == 0) goto at595CE8;
    ebx = memory<u32>(esp + 0x5C);
    ecx = memory<u32>(ebx + 0x2C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (ecx <= memory<u32>(esp + 0x10)) goto at595CE8;
    eax = 0;
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xDA8);  // NativeString_Resize
    if (memory<u32>(esp + 0x1C) == 0) goto at5959B9;
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CE4300);  // ". |"
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xDC6);  // _memcpy
    esp += 0xCu;
at5959B9:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x9C;
    memory<u32>(esp + 0x120) = 0x11u;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xDEC);  // NativeString_FromInt
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0xA4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x12u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xE08);  // NativeString_Concat
    memory<u32>(esp + 0x28) = eax;
    eax = memory<u32>(ebx + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x13u);
    if (zero) goto at595A19;
    ecx = memory<u32>(ebx + 0x2C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (memory<u32>(esp + 0x10) < ecx) goto at595A1E;
at595A19:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xE2E);  // LIBCRT_unmatched_00bf6713
at595A1E:
    ecx = memory<u32>(esp + 0x10);
    eax = memory<u32>(ebx + 0x28);
    ecx += ecx;
    ecx += ecx;
    ecx += ecx;
    eax += ecx;
    push(c, eax);
    eax = esp + 0x8C;
    memory<u32>(esp + 0x64) = ecx;
    ecx = memory<u32>(esp + 0x2C);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xE53);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x124) = u8(0x14u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xE65);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x13u);
    if (zero) goto at595A82;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xE8B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xE92);  // SizedStoragePool_ReturnBlock
at595A82:
    ecx = memory<u32>(esp + 0xA4);
    ebp = 0;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x12u);
    if (zero) goto at595AB1;
    eax = memory<u32>(esp + 0xA0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xEBA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xEC1);  // SizedStoragePool_ReturnBlock
at595AB1:
    ecx = memory<u32>(esp + 0x9C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x11u);
    if (zero) goto at595ADE;
    eax = memory<u32>(esp + 0x98);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xEE7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xEEE);  // SizedStoragePool_ReturnBlock
at595ADE:
    ecx = memory<u32>(esp + 0x1C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at595B08;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xF11);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xF18);  // SizedStoragePool_ReturnBlock
at595B08:
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = ebp;
    memory<u32>(esp + 0x44) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xF2D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebp) goto at595B3B;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CE4300);  // ". |"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xF48);  // _memcpy
    esp += 0xCu;
at595B3B:
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    ecx = esp + 0x84;
    memory<u32>(esp + 0x120) = 0x15u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xF67);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x94;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x16u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xF83);  // NativeString_Concat
    ebp = eax;
    eax = memory<u32>(ebx + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x17u);
    if (zero) goto at595B92;
    ecx = memory<u32>(ebx + 0x2C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (memory<u32>(esp + 0x10) < ecx) goto at595B97;
at595B92:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xFA7);  // LIBCRT_unmatched_00bf6713
at595B97:
    eax = memory<u32>(ebx + 0x28);
    eax += memory<u32>(esp + 0x60);
    ecx = ebp;
    push(c, eax);
    eax = esp + 0xAC;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xFBE);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x18u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xFD0);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xAC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x17u);
    if (zero) goto at595BED;
    ecx = memory<u32>(esp + 0xA8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xFF6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0xFFD);  // SizedStoragePool_ReturnBlock
at595BED:
    ecx = memory<u32>(esp + 0x94);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x16u);
    if (zero) goto at595C1A;
    eax = memory<u32>(esp + 0x90);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1023);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x102A);  // SizedStoragePool_ReturnBlock
at595C1A:
    ecx = memory<u32>(esp + 0x84);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x15u);
    if (zero) goto at595C47;
    eax = memory<u32>(esp + 0x80);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1050);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1057);  // SizedStoragePool_ReturnBlock
at595C47:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at595C71;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x107A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1081);  // SizedStoragePool_ReturnBlock
at595C71:
    ecx = esp + 0xC8;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1094);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xD4;
    push(c, edx);
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x10B2);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x28) = float(fpu.pop());
    eax = esp + 0xE0;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x10CC);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x28));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<u32>(esp + 0x74) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x74;
    memory<float>(esp + 0x78) = float(fpu.pop());
    memory<u32>(esp + 0x7C) = x0.u[0];
    push(c, ecx);
    goto at595E6E;
at595CE8:
    push(c, 1);
    push(c, game::exe::var::text::Secondary_Objective);  // "Secondary Objective"
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1106);  // GuiText_SetLocalisedCString
    push(c, 1);
    ebp = 0;
    push(c, 0x15u);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x111D);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x50);
    if (ebx == ebp) goto at595D2B;
    edx = memory<u32>(esp + 0x4C);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::secondary_Objective);  // ". secondary Objective"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1138);  // _memcpy
    esp += 0xCu;
at595D2B:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0xBC;
    memory<u32>(esp + 0x120) = 0x19u;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x115E);  // NativeString_FromInt
    ecx = esp + 0x4C;
    push(c, ecx);
    edx = esp + 0xB4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x1Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x117A);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x118C);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xB4);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Au);
    if (zero) goto at595DA9;
    ecx = memory<u32>(esp + 0xB0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x11B2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x11B9);  // SizedStoragePool_ReturnBlock
at595DA9:
    ecx = memory<u32>(esp + 0xBC);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x19u);
    if (zero) goto at595DD6;
    eax = memory<u32>(esp + 0xB8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x11DF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x11E6);  // SizedStoragePool_ReturnBlock
at595DD6:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at595DFC;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1205);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x120C);  // SizedStoragePool_ReturnBlock
at595DFC:
    ecx = memory<u32>(esi + 0x258);
    eax = esp + 0xF8;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x121F);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x123D);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = esp + 0x104;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1257);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x28));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x68;
    memory<float>(esp + 0x6C) = float(fpu.pop());
    memory<u32>(esp + 0x70) = x0.u[0];
    push(c, eax);
at595E6E:
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1285);  // GuiWidget_SetResolvedPosition
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x128C);  // TextContext_GetNormalizedTextHeight
    fpu.push(memory<float>(esi + 0x2B4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = memory<u32>(esi + 0x68), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = eax;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (less) goto at5958A0;
at595E9D:
    fpu.push(memory<float>(esi + 0x2B0));
    ecx = memory<u32>(esi + 0x24C);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    ebp = 0;
    push(c, ebp);
    memory<float>(esp + 0x18) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x12C9);  // GuiWidget_CloneSubtree
    ecx = esp + 0x104;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esi + 0x2C0) = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x12E2);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xC8;
    push(c, edx);
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1300);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x24C);
    memory<float>(esp + 0x30) = float(fpu.pop());
    eax = esp + 0xD4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x131A);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x30));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    ecx = esp + 0x68;
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x6C) = float(fpu.pop());
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2C0);
    memory<u32>(esp + 0x74) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x134C);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x2C0);
    push(c, 1);
    push(c, game::exe::var::text::globals_obj_hid);  // "globals.obj_hid"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x135E);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2C0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x136D);
    ecx = memory<u32>(esi + 0x2C0);
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1378);  // TextContext_GetNormalizedTextHeight
    fpu.push(memory<float>(esi + 0x2B0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    ecx = esp + 0x40;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::fn_582630, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1391);
    memory<u32>(esp + 0x44) = eax;
    memory<u8>(eax + 0x21) = u8(1);
    eax = memory<u32>(esp + 0x44);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esp + 0x44);
    memory<u32>(eax) = eax;
    eax = memory<u32>(esp + 0x44);
    memory<u32>(eax + 8) = eax;
    memory<u32>(esp + 0x48) = ebp;
    ecx = memory<u32>(esp + 0x24);
    memory<u32>(esp + 0x11C) = 0x1Cu;
    enter(c, esp, game::exe::fn::script::BSP_MissionRecord_SideIndex, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x13C5);  // MissionRecord_SideIndex
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = memory<u32>(esp + 0xC4);
    if (!zero) goto at595FE4;
    ebx += 0x21Cu;
    ecx = esp + 0x40;
    if (ecx == ebx) goto at59601D;
    eax = memory<u32>(esp + 0x44);
    edx = memory<u32>(eax);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    edi = ecx;
    push(c, edi);
    edx = esp + 0xC8;
    push(c, edx);
    goto at59600A;
at595FE4:
    ebx += 0x240u;
    eax = esp + 0x40;
    if (eax == ebx) goto at59601D;
    eax = memory<u32>(esp + 0x44);
    edx = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    edi = ecx;
    push(c, edx);
    push(c, edi);
    ecx = esp + 0xC8;
    push(c, ecx);
at59600A:
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::script::STL_MissionObjectiveTree_EraseRange, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1423);  // STL_MissionObjectiveTree_EraseRange
    push(c, ebx);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::fn_58F1D0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x142D);
at59601D:
    { const u32 left = memory<u32>(esi + 0x6C), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    edx = memory<u32>(esp + 0x44);
    eax = memory<u32>(edx);
    memory<u32>(esp + 0xA4) = eax;
    memory<u32>(esp + 0x10) = ebp;
    if (less || zero) goto at596618;
    goto at596040;
at596040:
    ecx = memory<u32>(esi + 0x238);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x145D);  // GuiWidget_CloneSubtree
    ebp = eax;
    eax = memory<u32>(esi + 0x68);
    eax += memory<u32>(esp + 0x10);
    push(c, 0);
    eax += memory<u32>(esi + 0x64);
    push(c, 0);
    memory<u32>(ebp + 0xD8) = eax;
    memory<u8>(ebp + 0x78) = u8(0);
    ecx = memory<u32>(esi + 0x1B8);
    push(c, ebp);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1483);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x258);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1490);  // GuiWidget_CloneSubtree
    edi = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    memory<u32>(esp + 0x28) = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x14A1);
    push(c, 0);
    eax = esi + 0x40;
    push(c, eax);
    ecx = edi;
    memory<u8>(edi + 0x78) = u8(1);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x14B2);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx + 0x104);
    eax += 0xFFFFFFFFu;
    memory<u32>(edi + 0xD8) = eax;
    edx = memory<u32>(edi);
    eax = esi + 0x260;
    push(c, eax);
    eax = memory<u32>(edx + 0x50);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x14D7);
    ebx = memory<u32>(esi + 0x2A8);
    edx = memory<u32>(ebx + 4);
    ecx = esp + 0x24;
    push(c, ecx);
    push(c, edx);
    push(c, ebx);
    ecx = esi + 0x2A4;
    enter(c, esp, game::exe::fn::script::STL_ObjectiveWidgetList_AllocateNode_005823b0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x14F2);  // STL_ObjectiveWidgetList_AllocateNode_005823b0
    push(c, 1);
    ecx = esi + 0x2A4;
    memory<u32>(esp + 0x28) = eax;
    enter(c, esp, game::exe::fn::other::STL_xlen_throw_005896f0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1503);  // STL_xlen_throw_005896f0
    eax = memory<u32>(esp + 0x24);
    memory<u32>(ebx + 4) = eax;
    ecx = memory<u32>(eax + 4);
    memory<u32>(ecx) = eax;
    eax = memory<u32>(esp + 0x5C);
    eax = memory<u32>(eax + 0x38);
    if (eax == 0) goto at596558;
    ebx = memory<u32>(esp + 0x5C);
    ecx = memory<u32>(ebx + 0x3C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (ecx <= memory<u32>(esp + 0x10)) goto at596558;
    ecx = memory<u32>(ebx + 0x38);
    if (ecx == 0) goto at596139;
    eax = memory<u32>(ebx + 0x3C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (memory<u32>(esp + 0x10) < eax) goto at59613E;
at596139:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x154E);  // LIBCRT_unmatched_00bf6713
at59613E:
    eax = memory<u32>(esp + 0x10);
    ecx = memory<u32>(ebx + 0x38);
    eax += eax;
    eax += eax;
    eax += eax;
    ecx += eax;
    push(c, 1);
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1567);  // GuiText_SetLocalisedSource
    if (memory<u32>(esp + 0x48) != 0) goto at59625B;
    push(c, 1);
    ebp = 0;
    push(c, 0x17u);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1589);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x50);
    if (ebx == ebp) goto at596197;
    edx = memory<u32>(esp + 0x4C);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::globals_obj_hid_mask);  // ". |globals.obj_hid_mask"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x15A4);  // _memcpy
    esp += 0xCu;
at596197:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x8C;
    memory<u8>(esp + 0x120) = u8(0x1Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x15C3);  // NativeString_FromInt
    ecx = esp + 0x4C;
    push(c, ecx);
    edx = esp + 0xBC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x15DF);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x15F1);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xBC);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Eu);
    if (zero) goto at59620E;
    ecx = memory<u32>(esp + 0xB8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1617);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x161E);  // SizedStoragePool_ReturnBlock
at59620E:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Du);
    if (zero) goto at59623B;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1644);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x164B);  // SizedStoragePool_ReturnBlock
at59623B:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Cu);
    if (zero) goto at5964E1;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    goto at5964D5;
at59625B:
    eax = memory<u32>(esp + 0xA4);
    if (eax != memory<u32>(esp + 0x44)) goto at59626D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x167D);  // LIBCRT_unmatched_00bf6713
at59626D:
    ecx = memory<u32>(esp + 0xA4);
    ebp = 0;
    { const u32 left = memory<u32>(ecx + 0x1C), right = ebp, result = u32(left - right); zero = result == 0; }
    push(c, 1);
    if (!zero) goto at596376;
    push(c, 0x17u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x16A4);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x1C);
    if (ebx == ebp) goto at5962B2;
    edx = memory<u32>(esp + 0x18);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::globals_obj_hid_mask);  // ". |globals.obj_hid_mask"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x16BF);  // _memcpy
    esp += 0xCu;
at5962B2:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x120) = u8(0x20u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x16DE);  // NativeString_FromInt
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x9C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x21u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x16FA);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x22u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x170C);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x9C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x21u);
    if (zero) goto at596329;
    ecx = memory<u32>(esp + 0x98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1732);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1739);  // SizedStoragePool_ReturnBlock
at596329:
    ecx = memory<u32>(esp + 0xAC);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x20u);
    if (zero) goto at596356;
    eax = memory<u32>(esp + 0xA8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x175F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1766);  // SizedStoragePool_ReturnBlock
at596356:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Cu);
    if (zero) goto at5964E1;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    goto at5964D5;
at596376:
    push(c, 3);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = ebp;
    memory<u32>(esp + 0x44) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1799);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebp) goto at5963A7;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CE4300);  // ". |"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x17B4);  // _memcpy
    esp += 0xCu;
at5963A7:
    ebp = memory<u32>(esp + 0x10);
    edx = ebp + 1;
    push(c, edx);
    ecx = esp + 0xB4;
    memory<u8>(esp + 0x120) = u8(0x23u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x17D3);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x84;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x24u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x17EF);  // NativeString_Concat
    memory<u32>(esp + 0x24) = eax;
    eax = memory<u32>(ebx + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x25u);
    if (zero) goto at5963FE;
    ecx = memory<u32>(ebx + 0x3C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (ebp < ecx) goto at596403;
at5963FE:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1813);  // LIBCRT_unmatched_00bf6713
at596403:
    eax = memory<u32>(ebx + 0x38);
    ecx = ebp * 8;
    eax += ecx;
    ecx = memory<u32>(esp + 0x24);
    push(c, eax);
    eax = esp + 0x94;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1831);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x26u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1843);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x94);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x25u);
    if (zero) goto at596460;
    ecx = memory<u32>(esp + 0x90);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1869);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1870);  // SizedStoragePool_ReturnBlock
at596460:
    ecx = memory<u32>(esp + 0x84);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x24u);
    if (zero) goto at59648D;
    eax = memory<u32>(esp + 0x80);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1896);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x189D);  // SizedStoragePool_ReturnBlock
at59648D:
    ecx = memory<u32>(esp + 0xB4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x23u);
    if (zero) goto at5964BA;
    eax = memory<u32>(esp + 0xB0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x18C3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x18CA);  // SizedStoragePool_ReturnBlock
at5964BA:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Cu);
    if (zero) goto at5964E1;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
at5964D5:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x18EA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x18F1);  // SizedStoragePool_ReturnBlock
at5964E1:
    ecx = esp + 0x104;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1904);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xC8;
    push(c, edx);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1922);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x24) = float(fpu.pop());
    eax = esp + 0xD4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x193C);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x68;
    memory<float>(esp + 0x6C) = float(fpu.pop());
    memory<u32>(esp + 0x70) = x0.u[0];
    push(c, ecx);
    goto at5965E6;
at596558:
    push(c, 1);
    push(c, game::exe::var::text::Hidden_objective);  // "Hidden objective"
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1976);  // GuiText_SetLocalisedCString
    push(c, 1);
    push(c, game::exe::var::text::Secondary_Objective);  // "Secondary Objective"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1984);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xE0;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1997);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    eax = esp + 0xF8;
    push(c, eax);
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x19B5);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = esp + 0xEC;
    memory<float>(esp + 0x24) = float(fpu.pop());
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x19CF);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<u32>(esp + 0x74) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x74;
    memory<float>(esp + 0x78) = float(fpu.pop());
    memory<u32>(esp + 0x7C) = x0.u[0];
    push(c, edx);
at5965E6:
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x19FD);  // GuiWidget_SetResolvedPosition
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1A04);  // TextContext_GetNormalizedTextHeight
    fpu.push(memory<float>(esi + 0x2B4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esi + 0x6C), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(esp + 0x10) = eax;
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (less) goto at596040;
at596618:
    ecx = memory<u32>(esi + 0x1B8);
    push(c, 0);
    enter(c, esp, game::exe::fn::listbox::selectRow, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1A35);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x80);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1A47);
    fpu.push(memory<float>(esi + 0x558));
    fpu.push(0.0);
    ecx = memory<u32>(esi + 0x1B8);
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    eax = esp + 0x68;
    std::swap(fpu[0], fpu[1]);
    push(c, eax);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x55C));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x560));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x70) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x74) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1A99);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x1B8);
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1AA8);  // GuiWidget_SetListenerFields
    eax = memory<u32>(esp + 0x44);
    edx = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    esi = ecx;
    push(c, edx);
    push(c, esi);
    ecx = esp + 0xC8;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x130) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::script::STL_MissionObjectiveTree_EraseRange, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1AD2);  // STL_MissionObjectiveTree_EraseRange
    edx = memory<u32>(esp + 0x44);
    push(c, edx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows + 0x1ADC);  // _free
    ecx = memory<u32>(esp + 0x118);
    esp += 4;
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions), "auto_network", "MultiSessionBrowserScreen_BuildCreateOptions", enter_5684D0},
    {s32(game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows), "auto_network", "MainMenu_BuildObjectiveRows", enter_594BF0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005684D0 = &::game::xnetwork5684d0l::enter_5684D0; extern "C" void k3_005684D0(x32::Cpu& c) { k3a_005684D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00594BF0 = &::game::xnetwork5684d0l::enter_594BF0; extern "C" void k3_00594BF0(x32::Cpu& c) { k3a_00594BF0(c); }   // K3 direct target (batch 6: adapter of this module)
