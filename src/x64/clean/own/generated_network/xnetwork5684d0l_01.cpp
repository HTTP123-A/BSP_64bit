// xnetwork5684d0l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5684d0l_calls.h"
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
    enter(c, esp, 0xAA6750u, 0x5684E7u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esi + 0x260));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<u32>(esp + 0xC) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x56850Cu);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x94);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x568526u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0x94);
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    enter(c, esp, 0xAAB4C0u, 0x568543u);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xAA8240u, 0x568579u);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xC0);
    push(c, 1);
    push(c, 0xCEED44u);  // "FE.multi_createrankmin"
    enter(c, esp, 0xABBE50u, 0x56858Bu);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xC0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x56859Au);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x124);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    push(c, ecx);
    ecx = memory<u32>(esi + 0xA4);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, 0xAAB4C0u, 0x5685B8u);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xAA8240u, 0x5685EAu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0x94);
    push(c, eax);
    enter(c, esp, 0xAAB4C0u, 0x5685FCu);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xAA8240u, 0x56862Eu);  // GuiWidget_SetResolvedPosition
    push(c, 1);
    ecx = memory<u32>(esi + 0xC4);
    push(c, 0xCEED40u);
    enter(c, esp, 0xABBE50u, 0x568640u);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x56864Fu);
    ecx = memory<u32>(esi + 0xC4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x56865Eu);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x124);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, 0xAAB4C0u, 0x56867Cu);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xAA8240u, 0x5686AEu);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xC8);
    push(c, 1);
    push(c, 0xCEED28u);  // "FE.multi_createrankmax"
    enter(c, esp, 0xABBE50u, 0x5686C0u);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xC8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x5686CFu);
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0xA4);
    push(c, eax);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, 0xAAB4C0u, 0x5686EDu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x124);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<u32>(esi + 0xE0) = eax;
    enter(c, esp, 0xAAB4C0u, 0x568705u);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xAA8240u, 0x56873Bu);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xCC);
    eax = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x56876Bu);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xCC);
    push(c, 1);
    push(c, 0xCEED40u);
    enter(c, esp, 0xABBE50u, 0x56877Du);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xE0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x56878Cu);
    ecx = memory<u32>(esi + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x56879Bu);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x124);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, 0xAAB4C0u, 0x5687B9u);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xAA8240u, 0x5687EBu);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xD4);
    push(c, 1);
    push(c, 0xCEED10u);  // "FE.multi_createdroprate"
    enter(c, esp, 0xABBE50u, 0x5687FDu);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esi + 0xD4);
    ecx = memory<u32>(0xF8A2FCu);
    edx = memory<u32>(ecx);
    edi = memory<u32>(eax);
    eax = memory<u32>(edx + 0x198);
    enter(c, esp, eax, 0x568815u);
    ecx = memory<u32>(esi + 0xD4);
    edx = memory<u32>(edi + 0x34);
    push(c, eax);
    enter(c, esp, edx, 0x568821u);
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    eax = memory<u32>(esi + 0x124);
    ecx = memory<u32>(esi + 0xA4);
    push(c, eax);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, 0xAAB4C0u, 0x56883Fu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x124);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x94);
    memory<u32>(esi + 0xE4) = eax;
    enter(c, esp, 0xAAB4C0u, 0x568857u);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xAA8240u, 0x56888Du);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xD8);
    eax = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x5688BDu);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xD8);
    push(c, 1);
    push(c, 0xCEED40u);
    enter(c, esp, 0xABBE50u, 0x5688CFu);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xE4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x5688DEu);
    ecx = memory<u32>(esi + 0xD8);
    edi = memory<u32>(ecx);
    ecx = memory<u32>(0xF8A2FCu);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x198);
    enter(c, esp, eax, 0x5688F6u);
    ecx = memory<u32>(esi + 0xD8);
    edx = memory<u32>(edi + 0x34);
    push(c, eax);
    enter(c, esp, edx, 0x568902u);
    fpu.push(memory<float>(esp + 8));
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCEED08u));
    push(c, ecx);
    ecx = esi + 0x188;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x568923u);  // GuiScroller_SetScrollRange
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
    push(c, 0xC710CFu);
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
    enter(c, esp, 0x5806A0u, 0x594C23u);  // MainMenu_GetSelectedMission
    edi = eax;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x6B4);
    push(c, edi);
    memory<u32>(esp + 0x28) = edi;
    enter(c, esp, 0x594A70u, 0x594C3Au);  // STL_MissionScoreMap_Index_00594a70
    ecx = edi + 8;
    push(c, ecx);
    edx = 0;
    push(c, 0);
    ecx = edx + 0xA;
    memory<u32>(esp + 0xCC) = eax;
    enter(c, esp, 0x518D60u, 0x594C51u);  // FrontEndFrame_Select
    memory<u32>(0xE08874u) = 0xCu;
    ecx = memory<u32>(esi + 0x2F0);
    memory<u32>(esi + 0x60) = 0;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x594C71u);
    ecx = memory<u32>(esi + 0x244);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x594C80u);
    ecx = memory<u32>(esi + 0x248);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x594C8Fu);
    ecx = esi;
    enter(c, esp, 0x58F5B0u, 0x594C96u);  // MainMenu_BindObjectiveGroups
    ecx = memory<u32>(esi + 0x2EC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x594CA5u);
    ecx = edi;
    enter(c, esp, 0x5C27E0u, 0x594CACu);  // MissionRecord_SideIndex
    eax = eax * 0x154u;
    ecx = eax + edi + 0xB8;
    memory<u32>(esp + 0x5C) = ecx;
    ecx = memory<u32>(esi + 0x33C);
    enter(c, esp, 0xAAC8E0u, 0x594CC8u);  // GuiMovie_IsPlaying
    if (u8(eax) == 0) goto at594CD7;
    ecx = memory<u32>(esi + 0x33C);
    enter(c, esp, 0xAAC870u, 0x594CD7u);  // GuiMovie_Stop
at594CD7:
    edi = memory<u32>(esi + 0x2D0);
    { const u32 left = edi, right = memory<u32>(esi + 0x2D4), result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = esi + 0x2CC;
    if (carry || zero) goto at594CF0;
    enter(c, esp, 0xBF6713u, 0x594CF0u);  // LIBCRT_unmatched_00bf6713
at594CF0:
    ebp = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= ebp) goto at594CFD;
    enter(c, esp, 0xBF6713u, 0x594CFDu);  // LIBCRT_unmatched_00bf6713
at594CFD:
    if (ebx == ebx) goto at594D06;
    enter(c, esp, 0xBF6713u, 0x594D06u);  // LIBCRT_unmatched_00bf6713
at594D06:
    if (edi == ebp) goto at594D39;
    if (edi < memory<u32>(ebx + 8)) goto at594D14;
    enter(c, esp, 0xBF6713u, 0x594D14u);  // LIBCRT_unmatched_00bf6713
at594D14:
    edx = memory<u32>(edi);
    fpu.push(memory<float>(0xCE3800u));
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x594D2Au);  // SceneNode_SetVisibilityFactor
    if (edi < memory<u32>(ebx + 8)) goto at594D34;
    enter(c, esp, 0xBF6713u, 0x594D34u);  // LIBCRT_unmatched_00bf6713
at594D34:
    edi += 4;
    goto at594CF0;
at594D39:
    ebp = memory<u32>(esi + 0x2E0);
    { const u32 left = ebp, right = memory<u32>(esi + 0x2E4), result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0x2DC;
    if (carry || zero) goto at594D52;
    enter(c, esp, 0xBF6713u, 0x594D52u);  // LIBCRT_unmatched_00bf6713
at594D52:
    eax = memory<u32>(edi + 8);
    { const u32 left = memory<u32>(edi + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (carry || zero) goto at594D63;
    enter(c, esp, 0xBF6713u, 0x594D63u);  // LIBCRT_unmatched_00bf6713
at594D63:
    if (edi == edi) goto at594D6C;
    enter(c, esp, 0xBF6713u, 0x594D6Cu);  // LIBCRT_unmatched_00bf6713
at594D6C:
    if (ebp == memory<u32>(esp + 0x20)) goto at594DA2;
    if (ebp < memory<u32>(edi + 8)) goto at594D7C;
    enter(c, esp, 0xBF6713u, 0x594D7Cu);  // LIBCRT_unmatched_00bf6713
at594D7C:
    eax = memory<u32>(ebp);
    fpu.push(memory<float>(0xCE3800u));
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x594D93u);  // SceneNode_SetVisibilityFactor
    if (ebp < memory<u32>(edi + 8)) goto at594D9D;
    enter(c, esp, 0xBF6713u, 0x594D9Du);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0xBF6713u, 0x594DBDu);  // LIBCRT_unmatched_00bf6713
at594DBD:
    ecx = memory<u32>(ebx + 4);
    ecx = memory<u32>(ecx + ebp * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x594DCCu);
    eax = memory<u32>(edi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u32>(esi + 0x60);
    if (zero) goto at594DE2;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebp < ecx) goto at594DE7;
at594DE2:
    enter(c, esp, 0xBF6713u, 0x594DE7u);  // LIBCRT_unmatched_00bf6713
at594DE7:
    ecx = memory<u32>(edi + 4);
    ecx = memory<u32>(ecx + ebp * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x594DF6u);
    eax = memory<u32>(ebx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u32>(esi + 0x60);
    if (zero) goto at594E0C;
    ecx = memory<u32>(ebx + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebp < ecx) goto at594E11;
at594E0C:
    enter(c, esp, 0xBF6713u, 0x594E11u);  // LIBCRT_unmatched_00bf6713
at594E11:
    ecx = memory<u32>(ebx + 4);
    fpu.push(1.0);
    edx = memory<u32>(ecx + ebp * 4);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x594E27u);  // SceneNode_SetVisibilityFactor
    eax = memory<u32>(edi + 4);
    ebx = memory<u32>(esi + 0x60);
    ebp = 0;
    if (eax == ebp) goto at594E3F;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebx < ecx) goto at594E44;
at594E3F:
    enter(c, esp, 0xBF6713u, 0x594E44u);  // LIBCRT_unmatched_00bf6713
at594E44:
    eax = memory<u32>(edi + 4);
    fpu.push(1.0);
    ecx = memory<u32>(eax + ebx * 4);
    ecx = memory<u32>(ecx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x594E5Au);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, ebp);
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x5C) = ebp;
    memory<u32>(esp + 0x60) = ebp;
    enter(c, esp, 0x41DD40u, 0x594E6Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x58);
    if (eax == ebp) goto at594E8C;
    edx = memory<u32>(esp + 0x54);
    edx += 1;
    push(c, edx);
    push(c, 0xCE3A0Cu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x594E89u);  // _memcpy
    esp += 0xCu;
at594E8C:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x68;
    memory<u32>(esp + 0x124) = ebp;
    memory<u32>(esp + 0x68) = ebp;
    memory<u32>(esp + 0x6C) = ebp;
    enter(c, esp, 0x41DD40u, 0x594EA8u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x64);
    if (eax == ebp) goto at594EC6;
    ecx = memory<u32>(esp + 0x60);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEB3A8u);  // "globals.back"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x594EC3u);  // _memcpy
    esp += 0xCu;
at594EC6:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x124) = u8(1);
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x34) = ebp;
    enter(c, esp, 0x41DD40u, 0x594EE3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebp) goto at594F01;
    edx = memory<u32>(esp + 0x28);
    edx += 1;
    push(c, edx);
    push(c, 0xCEB394u);  // "globals.navigate"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x594EFEu);  // _memcpy
    esp += 0xCu;
at594F01:
    push(c, 1);
    ebx = 2;
    push(c, 8);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x124) = u8(u8(ebx));
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0x3C) = ebp;
    enter(c, esp, 0x41DD40u, 0x594F22u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebp) goto at594F40;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEFD90u);  // "FE.naval"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x594F3Du);  // _memcpy
    esp += 0xCu;
at594F40:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x124) = u8(3);
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, 0x41DD40u, 0x594F5Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebp) goto at594F7B;
    edx = memory<u32>(esp + 0x18);
    edx += 1;
    push(c, edx);
    push(c, 0xCEB460u);  // "globals.continue"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x594F78u);  // _memcpy
    esp += 0xCu;
at594F7B:
    push(c, 1);
    eax = esp + 0x58;
    push(c, eax);
    push(c, ebp);
    push(c, ebx);
    ecx = esp + 0x70;
    push(c, ecx);
    push(c, 0xFFFFFFA3u);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    push(c, 0xFFFFFFB3u);
    push(c, 1);
    eax = esp + 0x58;
    push(c, eax);
    push(c, 0xFFFFFFA7u);
    push(c, ebp);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = memory<u32>(0xE1930Cu);
    push(c, 0xFFFFFFA2u);
    memory<u8>(esp + 0x158) = u8(4);
    enter(c, esp, 0x54B530u, 0x594FB8u);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(3);
    if (zero) goto at594FDF;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x594FD8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x594FDFu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x594FFEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595005u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595025u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59502Cu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x59504Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595053u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595075u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59507Cu);  // SizedStoragePool_ReturnBlock
at59507C:
    ecx = memory<u32>(esi + 0x3DC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x59508Au);
    ecx = memory<u32>(esi + 0x1B8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x595098u);
    ecx = memory<u32>(esi + 0x41C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x5950A6u);
    ecx = memory<u32>(esi + 0x1B8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x5950B5u);
    ecx = memory<u32>(esi + 0x1B8);
    enter(c, esp, 0xA9BEC0u, 0x5950C0u);  // GuiListbox_ClearRows
    ecx = memory<u32>(esi + 0x1B8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 1);
    enter(c, esp, eax, 0x5950CFu);
    ecx = memory<u32>(esi + 0x24C);
    push(c, ebp);
    enter(c, esp, 0xAAB4C0u, 0x5950DBu);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x20;
    memory<u32>(esi + 0x2B8) = eax;
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, 0x41DD40u, 0x5950F6u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebp) goto at595114;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEFD78u);  // "GuiFontBilinear.mshd"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x595111u);  // _memcpy
    esp += 0xCu;
at595114:
    ecx = memory<u32>(esi + 0x2B8);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x120) = 5;
    enter(c, esp, 0xAB8E70u, 0x59512Fu);  // GuiText_SetShaderNameAndInvalidateCache
    ecx = memory<u32>(esp + 0x1C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = edi;
    if (zero) goto at595155;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x59514Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595155u);  // SizedStoragePool_ReturnBlock
at595155:
    ecx = memory<u32>(esi + 0x2B8);
    push(c, 1);
    push(c, 0xCEFD68u);  // "globals.obj_pri"
    enter(c, esp, 0xABBE50u, 0x595167u);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2B8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x595176u);
    { const u32 left = memory<u32>(esi + 0x64), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    x0 = {};
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x10) = ebp;
    if (less || zero) goto at5957AC;
    esp = esp;
at595190:
    ecx = memory<u32>(esi + 0x238);
    push(c, 0);
    enter(c, esp, 0xAAB4C0u, 0x59519Du);  // GuiWidget_CloneSubtree
    edi = eax;
    eax = memory<u32>(esp + 0x10);
    push(c, 0);
    push(c, 0);
    memory<u32>(edi + 0xD8) = eax;
    memory<u8>(edi + 0x78) = u8(0);
    ecx = memory<u32>(esi + 0x1B8);
    push(c, edi);
    enter(c, esp, 0xA9D750u, 0x5951BDu);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x258);
    push(c, 0);
    enter(c, esp, 0xAAB4C0u, 0x5951CAu);  // GuiWidget_CloneSubtree
    ebp = eax;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, 0x5951DCu);
    push(c, 0);
    eax = esi + 0x40;
    push(c, eax);
    ecx = ebp;
    memory<u8>(ebp + 0x78) = u8(1);
    enter(c, esp, 0xAA6BC0u, 0x5951EDu);  // GuiWidget_SetListenerFields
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
    enter(c, esp, 0x5823B0u, 0x59521Du);  // STL_ObjectiveWidgetList_AllocateNode_005823b0
    push(c, 1);
    ecx = esi + 0x280;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, 0x5896F0u, 0x59522Eu);  // STL_xlen_throw_005896f0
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
    enter(c, esp, 0x41DD40u, 0x595274u);  // NativeString_Resize
    if (memory<u32>(esp + 0x34) == 0) goto at595295;
    edx = memory<u32>(esp + 0x30);
    eax = memory<u32>(esp + 0x34);
    edx += 1;
    push(c, edx);
    push(c, 0xCE4300u);  // ". |"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x595292u);  // _memcpy
    esp += 0xCu;
at595295:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x84;
    memory<u32>(esp + 0x120) = 6;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, 0x4260B0u, 0x5952B8u);  // NativeString_FromInt
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0xB4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(7);
    enter(c, esp, 0x4261A0u, 0x5952D4u);  // NativeString_Concat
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
    enter(c, esp, 0xBF6713u, 0x5952FAu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0x4261A0u, 0x595318u);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(9);
    enter(c, esp, 0xABAED0u, 0x59532Au);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(8);
    if (zero) goto at595351;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x59534Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595351u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595379u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595380u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5953A6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5953ADu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5953D0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5953D7u);  // SizedStoragePool_ReturnBlock
at5953D7:
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = edi;
    memory<u32>(esp + 0x24) = edi;
    enter(c, esp, 0x41DD40u, 0x5953ECu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == edi) goto at59540A;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE4300u);  // ". |"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x595407u);  // _memcpy
    esp += 0xCu;
at59540A:
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    ecx = esp + 0x9C;
    memory<u32>(esp + 0x120) = 0xAu;
    enter(c, esp, 0x4260B0u, 0x595426u);  // NativeString_FromInt
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0xAC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0xBu);
    enter(c, esp, 0x4261A0u, 0x595442u);  // NativeString_Concat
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
    enter(c, esp, 0xBF6713u, 0x595466u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0x4261A0u, 0x595485u);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x124) = u8(0xDu);
    enter(c, esp, 0xABAED0u, 0x595497u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x94);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xCu);
    if (zero) goto at5954C4;
    ecx = memory<u32>(esp + 0x90);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5954BDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5954C4u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5954EAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5954F1u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595517u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59551Eu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595541u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595548u);  // SizedStoragePool_ReturnBlock
at595548:
    ecx = esp + 0x68;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, 0xAA6750u, 0x595558u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xEC;
    push(c, edx);
    memory<u32>(esp + 0x64) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x595576u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x54) = float(fpu.pop());
    eax = esp + 0xF8;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x595590u);  // GuiWidget_GetResolvedPosition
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
    enter(c, esp, 0x41DD40u, 0x5955DFu);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x3C);
    if (ebx == 0) goto at5955FD;
    edx = memory<u32>(esp + 0x38);
    edx += 1;
    push(c, edx);
    push(c, 0xCEFD54u);  // ". primary Objective"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x5955FAu);  // _memcpy
    esp += 0xCu;
at5955FD:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x8C;
    memory<u32>(esp + 0x120) = 0xEu;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, 0x4260B0u, 0x595620u);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0xA4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0xFu);
    enter(c, esp, 0x4261A0u, 0x59563Cu);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x10u);
    enter(c, esp, 0xABAED0u, 0x59564Eu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0xFu);
    if (zero) goto at59567B;
    ecx = memory<u32>(esp + 0xA0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x595674u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59567Bu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5956A1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5956A8u);  // SizedStoragePool_ReturnBlock
at5956A8:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at5956CE;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x5956C7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5956CEu);  // SizedStoragePool_ReturnBlock
at5956CE:
    push(c, 1);
    push(c, 0xCEFD34u);  // "Primary Objective Placeholder"
    ecx = ebp;
    enter(c, esp, 0xABBE50u, 0x5956DCu);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x258);
    eax = esp + 0xE0;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x5956EFu);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xD4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x59570Du);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = esp + 0xC8;
    push(c, edx);
    enter(c, esp, 0xAA6750u, 0x595727u);  // GuiWidget_GetResolvedPosition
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
    enter(c, esp, 0xAA8240u, 0x595755u);  // GuiWidget_SetResolvedPosition
    ecx = ebp;
    enter(c, esp, 0xAB6BD0u, 0x59575Cu);  // TextContext_GetNormalizedTextHeight
    fpu.push(memory<float>(esi + 0x2B4));
    { const u32 left = memory<u32>(esp + 0x10), right = 0, result = u32(left - right); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (!zero) goto at59578A;
    push(c, ebp);
    ecx = esi;
    enter(c, esp, 0x580820u, 0x59577Bu);  // MainMenu_PositionHighlight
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
    enter(c, esp, edx, 0x59579Bu);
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
    enter(c, esp, 0xAAB4C0u, 0x5957C7u);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esi + 0x2BC) = eax;
    eax = esp + 0xC8;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x5957E0u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xD4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esp + 0x64) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x5957FEu);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x24C);
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = esp + 0xE0;
    push(c, edx);
    enter(c, esp, 0xAA6750u, 0x595818u);  // GuiWidget_GetResolvedPosition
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
    enter(c, esp, 0xAA8240u, 0x59584Du);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x2BC);
    push(c, 1);
    push(c, 0xCEFD24u);  // "globals.obj_sec"
    enter(c, esp, 0xABBE50u, 0x59585Fu);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2BC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x59586Eu);
    ecx = memory<u32>(esi + 0x2BC);
    enter(c, esp, 0xAB6BD0u, 0x595879u);  // TextContext_GetNormalizedTextHeight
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
    enter(c, esp, 0xAAB4C0u, 0x5958ADu);  // GuiWidget_CloneSubtree
    ebp = eax;
    eax = memory<u32>(esi + 0x64);
    eax += memory<u32>(esp + 0x10);
    push(c, 0);
    push(c, 0);
    memory<u32>(ebp + 0xD8) = eax;
    memory<u8>(ebp + 0x78) = u8(0);
    ecx = memory<u32>(esi + 0x1B8);
    push(c, ebp);
    enter(c, esp, 0xA9D750u, 0x5958D0u);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x258);
    push(c, 0);
    enter(c, esp, 0xAAB4C0u, 0x5958DDu);  // GuiWidget_CloneSubtree
    edi = eax;
    push(c, 0);
    eax = esi + 0x40;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x30) = edi;
    memory<u8>(edi + 0x78) = u8(1);
    enter(c, esp, 0xAA6BC0u, 0x5958F4u);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx + 0x104);
    eax += 0xFFFFFFFFu;
    memory<u32>(edi + 0xD8) = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, 0x595914u);
    edx = memory<u32>(edi);
    eax = esi + 0x260;
    push(c, eax);
    eax = memory<u32>(edx + 0x50);
    ecx = edi;
    enter(c, esp, eax, 0x595924u);
    ebx = memory<u32>(esi + 0x29C);
    edx = memory<u32>(ebx + 4);
    ecx = esp + 0x28;
    push(c, ecx);
    push(c, edx);
    push(c, ebx);
    ecx = esi + 0x298;
    enter(c, esp, 0x5823B0u, 0x59593Fu);  // STL_ObjectiveWidgetList_AllocateNode_005823b0
    push(c, 1);
    ecx = esi + 0x298;
    memory<u32>(esp + 0x2C) = eax;
    enter(c, esp, 0x5896F0u, 0x595950u);  // STL_xlen_throw_005896f0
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
    enter(c, esp, 0x41DD40u, 0x595998u);  // NativeString_Resize
    if (memory<u32>(esp + 0x1C) == 0) goto at5959B9;
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE4300u);  // ". |"
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0x5959B6u);  // _memcpy
    esp += 0xCu;
at5959B9:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x9C;
    memory<u32>(esp + 0x120) = 0x11u;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, 0x4260B0u, 0x5959DCu);  // NativeString_FromInt
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0xA4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x12u);
    enter(c, esp, 0x4261A0u, 0x5959F8u);  // NativeString_Concat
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
    enter(c, esp, 0xBF6713u, 0x595A1Eu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0x4261A0u, 0x595A43u);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x124) = u8(0x14u);
    enter(c, esp, 0xABAED0u, 0x595A55u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x13u);
    if (zero) goto at595A82;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x595A7Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595A82u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595AAAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595AB1u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595AD7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595ADEu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595B01u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595B08u);  // SizedStoragePool_ReturnBlock
at595B08:
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = ebp;
    memory<u32>(esp + 0x44) = ebp;
    enter(c, esp, 0x41DD40u, 0x595B1Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebp) goto at595B3B;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE4300u);  // ". |"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x595B38u);  // _memcpy
    esp += 0xCu;
at595B3B:
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    ecx = esp + 0x84;
    memory<u32>(esp + 0x120) = 0x15u;
    enter(c, esp, 0x4260B0u, 0x595B57u);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x94;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x16u);
    enter(c, esp, 0x4261A0u, 0x595B73u);  // NativeString_Concat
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
    enter(c, esp, 0xBF6713u, 0x595B97u);  // LIBCRT_unmatched_00bf6713
at595B97:
    eax = memory<u32>(ebx + 0x28);
    eax += memory<u32>(esp + 0x60);
    ecx = ebp;
    push(c, eax);
    eax = esp + 0xAC;
    push(c, eax);
    enter(c, esp, 0x4261A0u, 0x595BAEu);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x18u);
    enter(c, esp, 0xABAED0u, 0x595BC0u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xAC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x17u);
    if (zero) goto at595BED;
    ecx = memory<u32>(esp + 0xA8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x595BE6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595BEDu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595C13u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595C1Au);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595C40u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595C47u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595C6Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595C71u);  // SizedStoragePool_ReturnBlock
at595C71:
    ecx = esp + 0xC8;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, 0xAA6750u, 0x595C84u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xD4;
    push(c, edx);
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x595CA2u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x28) = float(fpu.pop());
    eax = esp + 0xE0;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x595CBCu);  // GuiWidget_GetResolvedPosition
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
    push(c, 0xCEFD10u);  // "Secondary Objective"
    ecx = ebp;
    enter(c, esp, 0xABBE50u, 0x595CF6u);  // GuiText_SetLocalisedCString
    push(c, 1);
    ebp = 0;
    push(c, 0x15u);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, 0x41DD40u, 0x595D0Du);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x50);
    if (ebx == ebp) goto at595D2B;
    edx = memory<u32>(esp + 0x4C);
    edx += 1;
    push(c, edx);
    push(c, 0xCEFCF8u);  // ". secondary Objective"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x595D28u);  // _memcpy
    esp += 0xCu;
at595D2B:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0xBC;
    memory<u32>(esp + 0x120) = 0x19u;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, 0x4260B0u, 0x595D4Eu);  // NativeString_FromInt
    ecx = esp + 0x4C;
    push(c, ecx);
    edx = esp + 0xB4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x1Au);
    enter(c, esp, 0x4261A0u, 0x595D6Au);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x1Bu);
    enter(c, esp, 0xABAED0u, 0x595D7Cu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xB4);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Au);
    if (zero) goto at595DA9;
    ecx = memory<u32>(esp + 0xB0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x595DA2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595DA9u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x595DCFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595DD6u);  // SizedStoragePool_ReturnBlock
at595DD6:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (zero) goto at595DFC;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x595DF5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x595DFCu);  // SizedStoragePool_ReturnBlock
at595DFC:
    ecx = memory<u32>(esi + 0x258);
    eax = esp + 0xF8;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x595E0Fu);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x595E2Du);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = esp + 0x104;
    push(c, edx);
    enter(c, esp, 0xAA6750u, 0x595E47u);  // GuiWidget_GetResolvedPosition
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
    enter(c, esp, 0xAA8240u, 0x595E75u);  // GuiWidget_SetResolvedPosition
    ecx = edi;
    enter(c, esp, 0xAB6BD0u, 0x595E7Cu);  // TextContext_GetNormalizedTextHeight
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
    enter(c, esp, 0xAAB4C0u, 0x595EB9u);  // GuiWidget_CloneSubtree
    ecx = esp + 0x104;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    memory<u32>(esi + 0x2C0) = eax;
    enter(c, esp, 0xAA6750u, 0x595ED2u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xC8;
    push(c, edx);
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x595EF0u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x24C);
    memory<float>(esp + 0x30) = float(fpu.pop());
    eax = esp + 0xD4;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x595F0Au);  // GuiWidget_GetResolvedPosition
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
    enter(c, esp, 0xAA8240u, 0x595F3Cu);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x2C0);
    push(c, 1);
    push(c, 0xCEFCE8u);  // "globals.obj_hid"
    enter(c, esp, 0xABBE50u, 0x595F4Eu);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2C0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x595F5Du);
    ecx = memory<u32>(esi + 0x2C0);
    enter(c, esp, 0xAB6BD0u, 0x595F68u);  // TextContext_GetNormalizedTextHeight
    fpu.push(memory<float>(esi + 0x2B0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    ecx = esp + 0x40;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    enter(c, esp, 0x582630u, 0x595F81u);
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
    enter(c, esp, 0x5C27E0u, 0x595FB5u);  // MissionRecord_SideIndex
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
    enter(c, esp, 0x58F100u, 0x596013u);  // STL_MissionObjectiveTree_EraseRange
    push(c, ebx);
    ecx = esp + 0x44;
    enter(c, esp, 0x58F1D0u, 0x59601Du);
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
    enter(c, esp, 0xAAB4C0u, 0x59604Du);  // GuiWidget_CloneSubtree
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
    enter(c, esp, 0xA9D750u, 0x596073u);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x258);
    push(c, 0);
    enter(c, esp, 0xAAB4C0u, 0x596080u);  // GuiWidget_CloneSubtree
    edi = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    memory<u32>(esp + 0x28) = edi;
    enter(c, esp, eax, 0x596091u);
    push(c, 0);
    eax = esi + 0x40;
    push(c, eax);
    ecx = edi;
    memory<u8>(edi + 0x78) = u8(1);
    enter(c, esp, 0xAA6BC0u, 0x5960A2u);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx + 0x104);
    eax += 0xFFFFFFFFu;
    memory<u32>(edi + 0xD8) = eax;
    edx = memory<u32>(edi);
    eax = esi + 0x260;
    push(c, eax);
    eax = memory<u32>(edx + 0x50);
    ecx = edi;
    enter(c, esp, eax, 0x5960C7u);
    ebx = memory<u32>(esi + 0x2A8);
    edx = memory<u32>(ebx + 4);
    ecx = esp + 0x24;
    push(c, ecx);
    push(c, edx);
    push(c, ebx);
    ecx = esi + 0x2A4;
    enter(c, esp, 0x5823B0u, 0x5960E2u);  // STL_ObjectiveWidgetList_AllocateNode_005823b0
    push(c, 1);
    ecx = esi + 0x2A4;
    memory<u32>(esp + 0x28) = eax;
    enter(c, esp, 0x5896F0u, 0x5960F3u);  // STL_xlen_throw_005896f0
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
    enter(c, esp, 0xBF6713u, 0x59613Eu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0xABAED0u, 0x596157u);  // GuiText_SetLocalisedSource
    if (memory<u32>(esp + 0x48) != 0) goto at59625B;
    push(c, 1);
    ebp = 0;
    push(c, 0x17u);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, 0x41DD40u, 0x596179u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x50);
    if (ebx == ebp) goto at596197;
    edx = memory<u32>(esp + 0x4C);
    edx += 1;
    push(c, edx);
    push(c, 0xCEFCD0u);  // ". |globals.obj_hid_mask"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x596194u);  // _memcpy
    esp += 0xCu;
at596197:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x8C;
    memory<u8>(esp + 0x120) = u8(0x1Du);
    enter(c, esp, 0x4260B0u, 0x5961B3u);  // NativeString_FromInt
    ecx = esp + 0x4C;
    push(c, ecx);
    edx = esp + 0xBC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x1Eu);
    enter(c, esp, 0x4261A0u, 0x5961CFu);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x1Fu);
    enter(c, esp, 0xABAED0u, 0x5961E1u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xBC);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x1Eu);
    if (zero) goto at59620E;
    ecx = memory<u32>(esp + 0xB8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x596207u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59620Eu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x596234u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59623Bu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0xBF6713u, 0x59626Du);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0x41DD40u, 0x596294u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x1C);
    if (ebx == ebp) goto at5962B2;
    edx = memory<u32>(esp + 0x18);
    edx += 1;
    push(c, edx);
    push(c, 0xCEFCD0u);  // ". |globals.obj_hid_mask"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x5962AFu);  // _memcpy
    esp += 0xCu;
at5962B2:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    push(c, eax);
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x120) = u8(0x20u);
    enter(c, esp, 0x4260B0u, 0x5962CEu);  // NativeString_FromInt
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x9C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x21u);
    enter(c, esp, 0x4261A0u, 0x5962EAu);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x22u);
    enter(c, esp, 0xABAED0u, 0x5962FCu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x9C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x21u);
    if (zero) goto at596329;
    ecx = memory<u32>(esp + 0x98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x596322u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x596329u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x59634Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x596356u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x41DD40u, 0x596389u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebp) goto at5963A7;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE4300u);  // ". |"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5963A4u);  // _memcpy
    esp += 0xCu;
at5963A7:
    ebp = memory<u32>(esp + 0x10);
    edx = ebp + 1;
    push(c, edx);
    ecx = esp + 0xB4;
    memory<u8>(esp + 0x120) = u8(0x23u);
    enter(c, esp, 0x4260B0u, 0x5963C3u);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x84;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x124) = u8(0x24u);
    enter(c, esp, 0x4261A0u, 0x5963DFu);  // NativeString_Concat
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
    enter(c, esp, 0xBF6713u, 0x596403u);  // LIBCRT_unmatched_00bf6713
at596403:
    eax = memory<u32>(ebx + 0x38);
    ecx = ebp * 8;
    eax += ecx;
    ecx = memory<u32>(esp + 0x24);
    push(c, eax);
    eax = esp + 0x94;
    push(c, eax);
    enter(c, esp, 0x4261A0u, 0x596421u);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x124) = u8(0x26u);
    enter(c, esp, 0xABAED0u, 0x596433u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x94);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(0x25u);
    if (zero) goto at596460;
    ecx = memory<u32>(esp + 0x90);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x596459u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x596460u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x596486u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59648Du);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5964B3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5964BAu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5964DAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5964E1u);  // SizedStoragePool_ReturnBlock
at5964E1:
    ecx = esp + 0x104;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, 0xAA6750u, 0x5964F4u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xC8;
    push(c, edx);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x596512u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x258);
    memory<float>(esp + 0x24) = float(fpu.pop());
    eax = esp + 0xD4;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x59652Cu);  // GuiWidget_GetResolvedPosition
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
    push(c, 0xCEFCBCu);  // "Hidden objective"
    ecx = ebp;
    enter(c, esp, 0xABBE50u, 0x596566u);  // GuiText_SetLocalisedCString
    push(c, 1);
    push(c, 0xCEFD10u);  // "Secondary Objective"
    ecx = edi;
    enter(c, esp, 0xABBE50u, 0x596574u);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x258);
    edx = esp + 0xE0;
    push(c, edx);
    enter(c, esp, 0xAA6750u, 0x596587u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x258);
    eax = esp + 0xF8;
    push(c, eax);
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x5965A5u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = esp + 0xEC;
    memory<float>(esp + 0x24) = float(fpu.pop());
    push(c, ecx);
    ecx = memory<u32>(esi + 0x258);
    enter(c, esp, 0xAA6750u, 0x5965BFu);  // GuiWidget_GetResolvedPosition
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
    enter(c, esp, 0xAA8240u, 0x5965EDu);  // GuiWidget_SetResolvedPosition
    ecx = edi;
    enter(c, esp, 0xAB6BD0u, 0x5965F4u);  // TextContext_GetNormalizedTextHeight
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
    enter(c, esp, 0xA9C7C0u, 0x596625u);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x80);
    push(c, 1);
    enter(c, esp, edx, 0x596637u);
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
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE47A0u));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x70) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x74) = float(fpu.pop());
    enter(c, esp, 0xAA8240u, 0x596689u);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x1B8);
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xAA6BC0u, 0x596698u);  // GuiWidget_SetListenerFields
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
    enter(c, esp, 0x58F100u, 0x5966C2u);  // STL_MissionObjectiveTree_EraseRange
    edx = memory<u32>(esp + 0x44);
    push(c, edx);
    enter(c, esp, 0xBF65ACu, 0x5966CCu);  // _free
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
    {0x5684D0, "auto_network", "MultiSessionBrowserScreen_BuildCreateOptions", enter_5684D0},
    {0x594BF0, "auto_network", "MainMenu_BuildObjectiveRows", enter_594BF0},
};
const bool installed = install(rows);
}  // namespace
}
