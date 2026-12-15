// xmenu5966f0c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5966f0c_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5966f0c {
namespace {
// 5966F0
// to be polished: plain form, because: plain form asked for
void enter_5966F0(Cpu& c) {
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
    eax = memory<u32>(x32::g_fs);
    push(c, 0xC711D0u);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x74u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(esi + 0x1B0);
    push(c, edi);
    enter(c, esp, 0xA9C990u, 0x59671Fu);  // GuiListbox_GetSelectedData
    ebx = eax;
    eax = memory<u32>(0xE08874u);
    if (eax != 1) goto at596762;
    eax = memory<u32>(ebx * 4 + 0xE087D4);
    push(c, eax);
    ecx = esp + 0x34;
    memory<u32>(0xE194C4u) = ebx;
    enter(c, esp, 0x41E870u, 0x596742u);  // NativeString_Assign
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = memory<u32>(0xE1930Cu);
    memory<u32>(esp + 0x90) = 0;
    enter(c, esp, 0x54A0C0u, 0x59675Du);  // MainMenuCommandBar_SetHelpLine
    goto at59782B;
at596762:
    if (eax != 2) goto at59679E;
    edx = memory<u32>(ebx * 4 + 0xE08808);
    push(c, edx);
    ecx = esp + 0x34;
    memory<u32>(0xE194C8u) = ebx;
    enter(c, esp, 0x41E870u, 0x59677Eu);  // NativeString_Assign
    ecx = memory<u32>(0xE1930Cu);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0x90) = 1;
    enter(c, esp, 0x54A0C0u, 0x596799u);  // MainMenuCommandBar_SetHelpLine
    goto at59782B;
at59679E:
    if (eax != 3) goto at5967DA;
    ecx = memory<u32>(ebx * 4 + 0xE08828);
    push(c, ecx);
    ecx = esp + 0x34;
    memory<u32>(0xE194CCu) = ebx;
    enter(c, esp, 0x41E870u, 0x5967BAu);  // NativeString_Assign
    ecx = memory<u32>(0xE1930Cu);
    edx = esp + 0x30;
    push(c, edx);
    memory<u32>(esp + 0x90) = 2;
    enter(c, esp, 0x54A0C0u, 0x5967D5u);  // MainMenuCommandBar_SetHelpLine
    goto at59782B;
at5967DA:
    if (eax == 4) goto at596D80;
    if (eax == 5) goto at596D80;
    if (eax == 8) goto at596D80;
    if (eax == 7) goto at596D80;
    if (eax == 6) goto at596D80;
    if (eax == 9) goto at597855;
    if (eax != 0xBu) goto at59686D;
    eax = memory<u32>(ebx * 4 + 0xE0884C);
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x596826u);  // NativeString_Assign
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = memory<u32>(0xE1930Cu);
    memory<u32>(esp + 0x90) = 0x19u;
    enter(c, esp, 0x54A0C0u, 0x596841u);  // MainMenuCommandBar_SetHelpLine
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x596855u);  // NativeString_DestroyStorage
    ecx = memory<u32>(esp + 0x84);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at59686D:
    if (eax != 0xCu) goto at597855;
    edx = memory<u32>(esi + 0x280);
    if (edx == 0) goto at5968D0;
    ecx = memory<u32>(esi + 0x27C);
    ecx = memory<u32>(ecx);
    eax = esi + 0x278;
    edi = 0;
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x34) = ecx;
    memory<u32>(esp + 0x30) = eax;
    if (carry || zero) goto at5968D0;
    ebp = esi + 0x258;
at5968A2:
    ecx = esp + 0x30;
    enter(c, esp, 0x582130u, 0x5968ABu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ebp);
    enter(c, esp, eax, 0x5968B5u);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = esp + 0x38;
    enter(c, esp, 0x582160u, 0x5968C5u);
    edi += 1;
    if (edi < memory<u32>(esi + 0x280)) goto at5968A2;
at5968D0:
    edx = memory<u32>(esi + 0x298);
    if (edx == 0) goto at59692E;
    ecx = memory<u32>(esi + 0x294);
    ecx = memory<u32>(ecx);
    eax = esi + 0x290;
    edi = 0;
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x34) = ecx;
    memory<u32>(esp + 0x30) = eax;
    if (carry || zero) goto at59692E;
    ebp = esi + 0x258;
    esp = esp;
at596900:
    ecx = esp + 0x30;
    enter(c, esp, 0x582130u, 0x596909u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ebp);
    enter(c, esp, eax, 0x596913u);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = esp + 0x38;
    enter(c, esp, 0x582160u, 0x596923u);
    edi += 1;
    if (edi < memory<u32>(esi + 0x298)) goto at596900;
at59692E:
    edx = memory<u32>(esi + 0x2A4);
    if (edx == 0) goto at59698E;
    ecx = memory<u32>(esi + 0x2A0);
    ecx = memory<u32>(ecx);
    eax = esi + 0x29C;
    edi = 0;
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x34) = ecx;
    memory<u32>(esp + 0x30) = eax;
    if (carry || zero) goto at59698E;
    ebp = esi + 0x258;
    ebx = ebx;
at596960:
    ecx = esp + 0x30;
    enter(c, esp, 0x582130u, 0x596969u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ebp);
    enter(c, esp, eax, 0x596973u);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = esp + 0x38;
    enter(c, esp, 0x582160u, 0x596983u);
    edi += 1;
    if (edi < memory<u32>(esi + 0x2A4)) goto at596960;
at59698E:
    edx = memory<u32>(esi + 0x5C);
    if (s32(ebx) >= s32(edx)) goto at596A10;
    if (memory<u32>(esi + 0x280) == 0) goto at596A10;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    ecx = memory<u32>(esi + 0x27C);
    edx = memory<u32>(ecx);
    eax = esi + 0x278;
    memory<u32>(esp + 0x2C) = edx;
    memory<u32>(esp + 0x28) = eax;
    if (less || zero) goto at5969D5;
    edi = ebx;
    ebx = ebx;
at5969C0:
    push(c, 0);
    eax = esp + 0x74;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, 0x582160u, 0x5969D0u);
    edi -= 1;
    if (edi != 0) goto at5969C0;
at5969D5:
    ecx = esp + 0x28;
    enter(c, esp, 0x582130u, 0x5969DEu);
    ecx = esp + 0x28;
    enter(c, esp, 0x582130u, 0x5969E7u);
    ecx = memory<u32>(eax);
    push(c, ecx);
    ecx = esi - 8;
    enter(c, esp, 0x580820u, 0x5969F2u);  // MainMenu_PositionHighlight
    ecx = esp + 0x28;
    enter(c, esp, 0x582130u, 0x5969FBu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esi + 0x268;
    push(c, eax);
    enter(c, esp, edx, 0x596A0Bu);
    goto at596AE7;
at596A10:
    ecx = memory<u32>(esi + 0x60);
    eax = ebx;
    eax -= edx;
    if (s32(eax) >= s32(ecx)) goto at596A5E;
    if (memory<u32>(esi + 0x298) == 0) goto at596A5E;
    edx = memory<u32>(esi + 0x294);
    edx = memory<u32>(edx);
    ecx = esi + 0x290;
    edi = 0;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esp + 0x2C) = edx;
    memory<u32>(esp + 0x28) = ecx;
    if (less || zero) goto at596AB1;
at596A40:
    push(c, 0);
    eax = esp + 0x74;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, 0x582160u, 0x596A50u);
    ecx = ebx;
    ecx -= memory<u32>(esi + 0x5C);
    edi += 1;
    if (s32(edi) < s32(ecx)) goto at596A40;
    goto at596AB1;
at596A5E:
    eax = ebx;
    eax -= ecx;
    eax -= edx;
    if (s32(eax) >= s32(memory<u32>(esi + 0x64))) goto at596AE7;
    if (memory<u32>(esi + 0x2A4) == 0) goto at596AE7;
    edx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(edx);
    ecx = esi + 0x29C;
    edi = 0;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esp + 0x2C) = edx;
    memory<u32>(esp + 0x28) = ecx;
    if (less || zero) goto at596AB1;
at596A92:
    push(c, 0);
    eax = esp + 0x74;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, 0x582160u, 0x596AA2u);
    ecx = ebx;
    ecx -= memory<u32>(esi + 0x5C);
    edi += 1;
    ecx -= memory<u32>(esi + 0x60);
    if (s32(edi) < s32(ecx)) goto at596A92;
at596AB1:
    ecx = esp + 0x28;
    enter(c, esp, 0x582130u, 0x596ABAu);
    ecx = esp + 0x28;
    enter(c, esp, 0x582130u, 0x596AC3u);
    edx = memory<u32>(eax);
    push(c, edx);
    ecx = esi - 8;
    enter(c, esp, 0x580820u, 0x596ACEu);  // MainMenu_PositionHighlight
    ecx = esp + 0x28;
    enter(c, esp, 0x582130u, 0x596AD7u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esi + 0x268;
    push(c, edx);
    enter(c, esp, eax, 0x596AE7u);
at596AE7:
    eax = memory<u32>(esi + 0x60);
    ecx = memory<u32>(esi + 0x5C);
    edx = eax + ecx;
    edx += memory<u32>(esi + 0x64);
    if (ebx == edx) goto at596D1C;
    eax += ecx;
    if (s32(ebx) >= s32(eax)) goto at596B92;
    eax = memory<u32>(esi + 0x58);
    edi = esi + 0x2C4;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x519DC0u, 0x596B16u);  // STL_inst_00519dc0
    fpu.push(memory<float>(0xCE3E18u));
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x596B2Eu);  // SceneNode_SetVisibilityFactor
    ecx = memory<u32>(esi + 0x58);
    ebp = esi + 0x2D4;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x519DC0u, 0x596B3Fu);  // STL_inst_00519dc0
    fpu.push(memory<float>(0xCE3E18u));
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x596B57u);  // SceneNode_SetVisibilityFactor
    push(c, ebx);
    ecx = edi;
    enter(c, esp, 0x519DC0u, 0x596B5Fu);  // STL_inst_00519dc0
    fpu.push(1.0);
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x596B73u);  // SceneNode_SetVisibilityFactor
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, 0x519DC0u, 0x596B7Bu);  // STL_inst_00519dc0
    fpu.push(1.0);
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x596B8Fu);  // SceneNode_SetVisibilityFactor
    memory<u32>(esi + 0x58) = ebx;
at596B92:
    eax = memory<u32>(esi + 0x5C);
    if (s32(ebx) >= s32(eax)) goto at596BC2;
    if (memory<u32>(esi + 0x280) == 0) goto at596BC2;
    edx = memory<u32>(0xE08868u);
    push(c, edx);
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x596BB2u);  // NativeString_Assign
    memory<u32>(esp + 0x8C) = 0x1Au;
    goto at596D35;
at596BC2:
    ecx = memory<u32>(esi + 0x60);
    edx = ebx;
    edx -= eax;
    if (s32(edx) >= s32(ecx)) goto at596BFA;
    if (memory<u32>(esi + 0x298) == 0) goto at596BFA;
    eax = memory<u32>(0xE0886Cu);
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x596BE5u);  // NativeString_Assign
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0x1Bu;
    push(c, ecx);
    goto at596D3A;
at596BFA:
    edx = ebx;
    edx -= ecx;
    edx -= eax;
    if (s32(edx) >= s32(memory<u32>(esi + 0x64))) goto at596D59;
    if (memory<u32>(esi + 0x2A4) == 0) goto at596D59;
    ecx = esi - 8;
    enter(c, esp, 0x5806A0u, 0x596C1Eu);  // MainMenu_GetSelectedMission
    edi = eax;
    ecx = edi;
    enter(c, esp, 0x5C27E0u, 0x596C27u);  // MissionRecord_SideIndex
    eax = eax * 0x154u;
    ebx -= memory<u32>(esi + 0x5C);
    eax = eax + edi + 0xB8;
    ebp = eax + 0x44;
    edi = ebx;
    edi -= memory<u32>(esi + 0x60);
    ecx = ebp;
    enter(c, esp, 0x427AC0u, 0x596C46u);  // NativeStringVector_Size
    if (edi >= eax) goto at596C60;
    push(c, edi);
    ecx = ebp;
    enter(c, esp, 0x47BC00u, 0x596C52u);
    ecx = memory<u32>(0xE1930Cu);
    push(c, eax);
    enter(c, esp, 0x54A0C0u, 0x596C5Eu);  // MainMenuCommandBar_SetHelpLine
    goto at596C9D;
at596C60:
    push(c, 0xCEFDD0u);  // "Hidden objective hint, pls fill it in Missiontree.lua"
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x596C6Eu);  // NativeString_Assign
    ecx = memory<u32>(0xE1930Cu);
    eax = esp + 0x40;
    push(c, eax);
    memory<u32>(esp + 0x90) = 0x1Cu;
    enter(c, esp, 0x54A0C0u, 0x596C89u);  // MainMenuCommandBar_SetHelpLine
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x596C9Du);  // NativeString_DestroyStorage
at596C9D:
    ecx = memory<u32>(esi + 0x5C);
    ecx += memory<u32>(esi + 0x60);
    eax = memory<u32>(esi + 0x58);
    if (s32(eax) >= s32(ecx)) goto at596D59;
    push(c, eax);
    ecx = esi + 0x2C4;
    enter(c, esp, 0x519DC0u, 0x596CBAu);  // STL_inst_00519dc0
    fpu.push(memory<float>(0xCE3800u));
    eax = memory<u32>(eax);
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x596CD0u);  // SceneNode_SetVisibilityFactor
    edx = memory<u32>(esi + 0x58);
    push(c, edx);
    ecx = esi + 0x2D4;
    enter(c, esp, 0x519DC0u, 0x596CDFu);  // STL_inst_00519dc0
    fpu.push(memory<float>(0xCE3800u));
    eax = memory<u32>(eax);
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x596CF5u);  // SceneNode_SetVisibilityFactor
    ecx = memory<u32>(esi + 0x1B0);
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xAA6BC0u, 0x596D04u);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esp + 0x84);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at596D1C:
    push(c, 0xCEB3A8u);  // "globals.back"
    ecx = esp + 0x44;
    enter(c, esp, 0x41E870u, 0x596D2Au);  // NativeString_Assign
    memory<u32>(esp + 0x8C) = 0x1Du;
at596D35:
    eax = esp + 0x40;
    push(c, eax);
at596D3A:
    ecx = memory<u32>(0xE1930Cu);
    enter(c, esp, 0x54A0C0u, 0x596D45u);  // MainMenuCommandBar_SetHelpLine
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x596D59u);  // NativeString_DestroyStorage
at596D59:
    ecx = memory<u32>(esi + 0x1B0);
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xAA6BC0u, 0x596D68u);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esp + 0x84);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at596D80:
    if (ebx != 0xFFFFFFFFu) goto at596D87;
    ebx = 0;
at596D87:
    ecx = esi - 8;
    push(c, ebx);
    enter(c, esp, 0x580650u, 0x596D90u);
    ecx = eax;
    ecx += 0x24u;
    enter(c, esp, 0x57D4A0u, 0x596D9Au);
    x0 = {};
    ebp = eax;
    eax = memory<u32>(ebp + 0xA0);
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2EC);
    push(c, eax);
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<u32>(esp + 0x7C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x0.u[0];
    enter(c, esp, 0xAB2690u, 0x596DE2u);  // GUI_SetStateTextureAndUV
    ecx = memory<u32>(esi + 0x2EC);
    edi = memory<u32>(ecx);
    push(c, 0);
    edx = esp + 0x74;
    push(c, edx);
    edi += 0x58u;
    enter(c, esp, 0xAB27A0u, 0x596DF9u);  // GuiIcon_StateTextureSize
    ecx = memory<u32>(esi + 0x2EC);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, 0x596E04u);
    push(c, 1);
    ecx = ebp + 8;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2FC);
    enter(c, esp, 0xABAED0u, 0x596E15u);  // GuiText_SetLocalisedSource
    fpu.push(0.0);
    edx = memory<u32>(esi + 0x32C);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2FC);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAC0820u, 0x596E2Cu);  // GuiWidget_FitRelativeToSource
    ecx = memory<u32>(esi + 0x32C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x596E3Bu);
    ecx = memory<u32>(ebp + 0x68);
    edx = memory<u32>(ebp + 0x64);
    push(c, ecx);
    push(c, edx);
    edx = memory<u32>(ebp + 0x60);
    ecx = esp + 0x48;
    enter(c, esp, 0x43BC30u, 0x596E4Fu);  // MainMenu_BuildLocalizedDate
    ecx = memory<u32>(esi + 0x300);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0x94) = 3;
    enter(c, esp, 0xABAED0u, 0x596E68u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at596E92;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x596E8Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x596E92u);  // SizedStoragePool_ReturnBlock
at596E92:
    ecx = memory<u32>(esi + 0x304);
    push(c, 1);
    ebp += 0x18u;
    push(c, ebp);
    enter(c, esp, 0xABAED0u, 0x596EA3u);  // GuiText_SetLocalisedSource
    memory<u32>(esi + 0x108) = 0;
    eax = memory<u32>(0xE08874u);
    if (eax != 4) goto at596EC5;
    eax = memory<u32>(esi + 0x30C);
    memory<u32>(esi + 0x108) = eax;
    goto at596F01;
at596EC5:
    if (eax == 5) goto at596EF5;
    if (eax != 8) goto at596EDD;
    edx = memory<u32>(esi + 0x318);
    memory<u32>(esi + 0x108) = edx;
    goto at596F01;
at596EDD:
    if (eax != 6) goto at596EF0;
    eax = memory<u32>(esi + 0x30C);
    memory<u32>(esi + 0x108) = eax;
    goto at596F01;
at596EF0:
    if (eax != 7) goto at596F01;
at596EF5:
    ecx = memory<u32>(esi + 0x308);
    memory<u32>(esi + 0x108) = ecx;
at596F01:
    { const u32 result = u32(ebx); zero = result == 0; }
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x1B4);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    if (!zero) goto at596F35;
    memory<u8>(esi + 0x1BD) = u8(u8(ebx));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, eax, 0x596F23u);
    fpu.push(memory<float>(0xCE54A0u));
    ecx = memory<u32>(esi + 0x1B4);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    goto at596F3C;
at596F35:
    memory<u8>(esi + 0x1BD) = u8(1);
at596F3C:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    enter(c, esp, eax, 0x596F43u);
    ecx = memory<u32>(esi + 0x1B0);
    eax = memory<u32>(ecx + 0x104);
    eax += 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (zero) goto at596F72;
    if (less || zero) goto at596F67;
    edx = ebx + 1;
    push(c, edx);
    enter(c, esp, 0xA9BE00u, 0x596F61u);  // STL_inst_00a9be00
    if (memory<u8>(eax + 0x77) != 0) goto at596F72;
at596F67:
    fpu.push(1.0);
    memory<u8>(esi + 0x1BC) = u8(1);
    goto at596F99;
at596F72:
    ecx = memory<u32>(esi + 0x1B8);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esi + 0x1BC) = u8(0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, 0);
    push(c, 0);
    enter(c, esp, edx, 0x596F93u);
    fpu.push(memory<float>(0xCE54A0u));
at596F99:
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, 0x596FAAu);
    push(c, 0xCED1BCu);  // "_Icon"
    ecx = esp + 0x2C;
    enter(c, esp, 0x41E870u, 0x596FB8u);  // NativeString_Assign
    push(c, 0xCEFBA4u);  // "mission_mappoint_"
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x90) = 4;
    enter(c, esp, 0x41E870u, 0x596FD1u);  // NativeString_Assign
    ecx = ebx + 1;
    push(c, ecx);
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(5);
    enter(c, esp, 0x4263B0u, 0x596FE9u);  // NativeString_ConcatInt
    ecx = esp + 0x28;
    push(c, ecx);
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(6);
    enter(c, esp, 0x4261A0u, 0x597002u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x108);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(7);
    enter(c, esp, 0xAA7E00u, 0x597018u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x328) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(6);
    if (zero) goto at597045;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x59703Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x597045u);  // SizedStoragePool_ReturnBlock
at597045:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(5);
    if (zero) goto at59706C;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x597065u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59706Cu);  // SizedStoragePool_ReturnBlock
at59706C:
    ecx = memory<u32>(esp + 0x1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at597093;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x59708Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x597093u);  // SizedStoragePool_ReturnBlock
at597093:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at5970BD;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5970B6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5970BDu);  // SizedStoragePool_ReturnBlock
at5970BD:
    ecx = esi - 8;
    memory<u32>(esp + 0x18) = 1;
    enter(c, esp, 0x580650u, 0x5970CDu);
    edi = memory<u32>(eax + 0x28);
    eax += 0x24u;
    { const u32 left = edi, right = memory<u32>(eax + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x10) = eax;
    if (carry || zero) goto at5970E1;
    enter(c, esp, 0xBF6713u, 0x5970E1u);  // LIBCRT_unmatched_00bf6713
at5970E1:
    memory<u32>(esp + 0x2C) = edi;
at5970E5:
    eax = memory<u32>(0xE198ACu);
    ebp = memory<u32>(eax + 0x5C);
    eax = memory<u32>(ebp + 0x18);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = memory<u32>(0xE194D8u);
    if (zero) goto at597114;
    ecx = memory<u32>(ebp + 0x1C);
    ecx -= eax;
    eax = 0x4EC4EC4Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at597119;
at597114:
    enter(c, esp, 0xBF6713u, 0x597119u);  // LIBCRT_unmatched_00bf6713
at597119:
    edi = edi * 0x34u;
    edi += memory<u32>(ebp + 0x18);
    ebp = memory<u32>(edi + 0x2C);
    edi += 0x24u;
    if (memory<u32>(edi + 4) <= ebp) goto at59712F;
    enter(c, esp, 0xBF6713u, 0x59712Fu);  // LIBCRT_unmatched_00bf6713
at59712F:
    if (memory<u32>(esp + 0x10) == edi) goto at59713A;
    enter(c, esp, 0xBF6713u, 0x59713Au);  // LIBCRT_unmatched_00bf6713
at59713A:
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebp) goto at597414;
    ecx = memory<u32>(esp + 0x10);
    if (eax < memory<u32>(ecx + 8)) goto at597154;
    enter(c, esp, 0xBF6713u, 0x597154u);  // LIBCRT_unmatched_00bf6713
at597154:
    push(c, 0xCED1BCu);  // "_Icon"
    ecx = esp + 0x3C;
    enter(c, esp, 0x41E870u, 0x597162u);  // NativeString_Assign
    push(c, 0xCEFBA4u);  // "mission_mappoint_"
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x90) = 8;
    enter(c, esp, 0x41E870u, 0x59717Bu);  // NativeString_Assign
    ebp = memory<u32>(esp + 0x18);
    push(c, ebp);
    edx = esp + 0x54;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(9);
    enter(c, esp, 0x4263B0u, 0x597194u);  // NativeString_ConcatInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(0xAu);
    enter(c, esp, 0x4261A0u, 0x5971ADu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x108);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(0xBu);
    enter(c, esp, 0xAA7E00u, 0x5971C3u);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xAu);
    if (zero) goto at5971EC;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5971E5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5971ECu);  // SizedStoragePool_ReturnBlock
at5971EC:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(9);
    if (zero) goto at597213;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x59720Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x597213u);  // SizedStoragePool_ReturnBlock
at597213:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(8);
    if (zero) goto at59723A;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x597233u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59723Au);  // SizedStoragePool_ReturnBlock
at59723A:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at597264;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x59725Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x597264u);  // SizedStoragePool_ReturnBlock
at597264:
    { const u32 left = edi, right = memory<u32>(esi + 0x328), result = u32(left - right); zero = result == 0; }
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    if (!zero) goto at597296;
    edx = memory<u32>(esp + 0x34);
    eax = memory<u32>(edi);
    eax = memory<u32>(eax + 0x88);
    ecx = 0;
    setLow(ecx, (memory<u8>(edx + 0x360) != u8(ecx)) ? 1 : 0);
    ecx = ecx + ecx + 1;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, eax, 0x597294u);
    goto at5972B4;
at597296:
    eax = memory<u32>(esp + 0x34);
    setLow(ecx, memory<u8>(eax + 0x360));
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x88);
    { const u8 old = u8(ecx), result = u8(0 - old); setLow(ecx, result); carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    ecx &= 2;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, edx, 0x5972B4u);
at5972B4:
    eax = ebp - 1;
    if (ebx != eax) goto at5972C5;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    goto at5972CD;
at5972C5:
    { const u32 bits = memory<u32>(0xCE7804u); x0 = {}; x0.u[0] = bits; }
at5972CD:
    push(c, 0xCED1BCu);  // "_Icon"
    ecx = esp + 0x44;
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x5972E1u);  // NativeString_Assign
    push(c, 0xCEFB90u);  // "mission_mapflag_"
    ecx = esp + 0x74;
    memory<u32>(esp + 0x90) = 0xCu;
    enter(c, esp, 0x41E870u, 0x5972FAu);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(0xDu);
    enter(c, esp, 0x4263B0u, 0x59730Fu);  // NativeString_ConcatInt
    edx = esp + 0x40;
    push(c, edx);
    ecx = esp + 0x64;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(0xEu);
    enter(c, esp, 0x4261A0u, 0x597328u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x108);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(0xFu);
    enter(c, esp, 0xAA7E00u, 0x59733Eu);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x14));
    edx = memory<u32>(eax);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    eax = memory<u32>(edx + 0x4C);
    enter(c, esp, eax, 0x59734Fu);
    eax = memory<u32>(esp + 0x64);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xEu);
    if (zero) goto at597376;
    ecx = memory<u32>(esp + 0x60);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x59736Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x597376u);  // SizedStoragePool_ReturnBlock
at597376:
    ecx = memory<u32>(esp + 0x6C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xDu);
    if (zero) goto at59739D;
    eax = memory<u32>(esp + 0x68);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x597396u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59739Du);  // SizedStoragePool_ReturnBlock
at59739D:
    ecx = memory<u32>(esp + 0x74);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xCu);
    if (zero) goto at5973C4;
    eax = memory<u32>(esp + 0x70);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5973BDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5973C4u);  // SizedStoragePool_ReturnBlock
at5973C4:
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at5973EE;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5973E7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5973EEu);  // SizedStoragePool_ReturnBlock
at5973EE:
    edx = memory<u32>(esp + 0x10);
    eax = memory<u32>(esp + 0x2C);
    if (eax < memory<u32>(edx + 8)) goto at597400;
    enter(c, esp, 0xBF6713u, 0x597400u);  // LIBCRT_unmatched_00bf6713
at597400:
    memory<u32>(esp + 0x2C) += 0x434u;
    ebp += 1;
    memory<u32>(esp + 0x18) = ebp;
    goto at5970E5;
at597414:
    edi = esi - 8;
    ecx = edi;
    memory<u32>(0xE194DCu) = ebx;
    enter(c, esp, 0x594B60u, 0x597424u);  // MainMenu_UpdateMissionMedal
    ecx = edi;
    enter(c, esp, 0x5806A0u, 0x59742Bu);  // MainMenu_GetSelectedMission
    ecx = memory<u32>(0xE198ACu);
    ecx = memory<u32>(ecx + 0x5C);
    push(c, eax);
    enter(c, esp, 0x5C35D0u, 0x59743Au);  // MissionTree_SelectById
    edx = memory<u32>(esi + 0x2F4);
    ecx = memory<u32>(0xE188A8u);
    edi = memory<u32>(edx);
    ebp = memory<u32>(esp + 0x20);
    ecx += 0x650u;
    push(c, ebp);
    edi += 0x34u;
    enter(c, esp, 0x7F8D60u, 0x59745Bu);
    ecx = memory<u32>(esi + 0x2F4);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, 0x597466u);
    edx = memory<u32>(esi + 0x2F8);
    ecx = memory<u32>(0xE188A8u);
    edi = memory<u32>(edx);
    ecx += 0x650u;
    push(c, ebp);
    edi += 0x34u;
    enter(c, esp, 0x7F8D60u, 0x597483u);
    ecx = memory<u32>(esi + 0x2F8);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, 0x59748Eu);
    ecx = memory<u32>(0xE188A8u);
    ecx += 0x650u;
    push(c, ebp);
    enter(c, esp, 0x7FC370u, 0x5974A0u);  // PlayerProfile_CheckpointVehicleClassValid
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = 0xCEFDBCu;  // "FE.main_checkpoint"
    if (!zero) goto at5974AE;
    eax = 0xCEFDA4u;  // "FE.main_checkpoint_dlc"
at5974AE:
    ecx = memory<u32>(esi + 0x2F8);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x5974BCu);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2F4);
    enter(c, esp, 0xAA6740u, 0x5974C7u);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x2F8);
    fpu.push(memory<float>(ecx + 0x114));
    ecx = memory<u32>(esi + 0x2F4);
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEC380u));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x70;
    push(c, eax);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x110));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<u32>(esp + 0x78) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x74) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x59751Eu);
    eax = memory<u32>(0xE194E0u);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less) goto at59753A;
    if (memory<u8>(esi + 0x1BC) == 0) goto at597538;
    ecx = memory<u32>(esi + 0x1B8);
    goto at59754B;
at597538:
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
at59753A:
    if (less || zero) goto at597563;
    if (memory<u8>(esi + 0x1BD) == 0) goto at597563;
    ecx = memory<u32>(esi + 0x1B4);
at59754B:
    fpu.push(memory<float>(0xD7A2F0u));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x84);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 2);
    enter(c, esp, edx, 0x597563u);
at597563:
    push(c, 0);
    memory<u32>(0xE194E0u) = ebx;
    ecx = memory<u32>(esi + 0x1B0);
    push(c, 0);
    enter(c, esp, 0xAA6BC0u, 0x597578u);  // GuiWidget_SetListenerFields
    edi = esi + 0x1CC;
    push(c, 0);
    ecx = edi;
    enter(c, esp, 0x683790u, 0x597587u);  // GuiScroller_AttachContent
    ecx = memory<u32>(esi + 0x304);
    enter(c, esp, 0xAB6BD0u, 0x597592u);  // TextContext_GetNormalizedTextHeight
    memory<double>(esp + 0x70) = fpu.pop();
    ecx = memory<u32>(esi + 0x300);
    enter(c, esp, 0xAB6BD0u, 0x5975A1u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x70));
    ecx = memory<u32>(esi + 0x228);
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEED60u));
    memory<double>(esp + 0x70) = fpu.pop();
    enter(c, esp, 0xAA6740u, 0x5975BAu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x74), fpu[0]);
    ecx = edi;
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x5975D4u);  // GuiScroller_SetScrollRange
    setLow(eax, memory<u8>(esi + 0x226));
    setLow(ecx, u8(eax));
    { const u8 old = u8(ecx), result = u8(0 - old); setLow(ecx, result); carry = old != 0; }
    setLow(ecx, carry ? 0xFFFFFFFFu : 0);
    setLow(ecx, u8(ecx) & 0xB2u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x18) = u8(u8(ecx));
    eax = 0xCEB3FCu;  // "globals.scroll_menu"
    if (!zero) goto at5975F5;
    eax = 0xCE3A0Cu;
at5975F5:
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, 0x41E870u, 0x5975FFu);  // NativeString_Assign
    { const u8 left = memory<u8>(0xF88A30u), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0x10u;
    push(c, 0xCEB3A8u);  // "globals.back"
    ecx = esp + 0x24;
    if (zero) goto at597705;
    enter(c, esp, 0x41E870u, 0x597625u);  // NativeString_Assign
    push(c, 0xCEB394u);  // "globals.navigate"
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x90) = u8(0x11u);
    enter(c, esp, 0x41E870u, 0x59763Bu);  // NativeString_Assign
    push(c, 0xCEFD9Cu);  // "FE.zoom"
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x90) = u8(0x12u);
    enter(c, esp, 0x41E870u, 0x597651u);  // NativeString_Assign
    setLow(ebx, 0x13u);
    push(c, 0xCEB3ECu);  // "globals.select"
    ecx = esp + 0x44;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x597668u);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x18);
    push(c, 2);
    edx = esp + 0x24;
    push(c, edx);
    push(c, 0xFFFFFFA3u);
    push(c, 1);
    eax = esp + 0x40;
    push(c, eax);
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    push(c, 0xFFFFFFB3u);
    push(c, 1);
    eax = esp + 0x60;
    push(c, eax);
    push(c, 9);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = memory<u32>(0xE1930Cu);
    push(c, 0xFFFFFFA2u);
    memory<u8>(esp + 0xC8) = u8(0x14u);
    enter(c, esp, 0x54B530u, 0x5976ABu);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at5976D1;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5976CAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5976D1u);  // SizedStoragePool_ReturnBlock
at5976D1:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x12u);
    if (zero) goto at5976F8;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5976F1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5976F8u);  // SizedStoragePool_ReturnBlock
at5976F8:
    memory<u8>(esp + 0x8C) = u8(0x11u);
    goto at5977E5;
at597705:
    enter(c, esp, 0x41E870u, 0x59770Au);  // NativeString_Assign
    push(c, 0xCEB394u);  // "globals.navigate"
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x90) = u8(0x15u);
    enter(c, esp, 0x41E870u, 0x597720u);  // NativeString_Assign
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x90) = u8(0x16u);
    enter(c, esp, 0x41E870u, 0x597736u);  // NativeString_Assign
    setLow(ebx, 0x17u);
    push(c, 0xCEB3ECu);  // "globals.select"
    ecx = esp + 0x44;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x59774Du);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x18);
    push(c, 2);
    edx = esp + 0x24;
    push(c, edx);
    push(c, 0xFFFFFFA3u);
    push(c, 1);
    eax = esp + 0x40;
    push(c, eax);
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    push(c, 0xFFFFFFB3u);
    push(c, 1);
    eax = esp + 0x60;
    push(c, eax);
    push(c, 0);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = memory<u32>(0xE1930Cu);
    push(c, 0xFFFFFFA2u);
    memory<u8>(esp + 0xC8) = u8(0x18u);
    enter(c, esp, 0x54B530u, 0x597790u);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at5977B6;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5977AFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5977B6u);  // SizedStoragePool_ReturnBlock
at5977B6:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x16u);
    if (zero) goto at5977DD;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5977D6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5977DDu);  // SizedStoragePool_ReturnBlock
at5977DD:
    memory<u8>(esp + 0x8C) = u8(0x15u);
at5977E5:
    ecx = memory<u32>(esp + 0x2C);
    if (ecx == 0) goto at597804;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5977FDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x597804u);  // SizedStoragePool_ReturnBlock
at597804:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x10u);
    if (zero) goto at59782B;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x597824u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x59782Bu);  // SizedStoragePool_ReturnBlock
at59782B:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at597855;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x59784Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x597855u);  // SizedStoragePool_ReturnBlock
at597855:
    ecx = memory<u32>(esp + 0x84);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {0x5966F0, "auto_menu", "MainMenuListboxListener_Current08", enter_5966F0},
};
const bool installed = install(rows);
}  // namespace
}
