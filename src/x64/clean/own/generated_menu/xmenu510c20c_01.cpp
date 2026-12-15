// xmenu510c20c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu510c20c_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu510c20c {
namespace {
// 510C20
// to be polished: plain form, because: plain form asked for
void enter_510C20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, 0xC6A236u);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xACu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    edi = memory<u32>(esi + 0x508);
    if (edi == 0) goto at511B00;
    eax = memory<u32>(esi + 0x448);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = esi + 0x444;
    if (zero) goto at510C7D;
    ecx = memory<u32>(ebp + 8);
    ecx -= eax;
    eax = 0x4BDA12F7u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax != 0) goto at510C9B;
at510C7D:
    push(c, 1);
    enter(c, esp, memory<u32>(0xCE2230u), 0x510C85u);
    ecx = memory<u32>(esp + 0xBC);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at510C9B:
    if (memory<u32>(esi + 0x90) != 0) goto at511208;
    eax = memory<u32>(ebp + 4);
    if (eax == 0) goto at510CF8;
    ecx = memory<u32>(ebp + 8);
    ecx -= eax;
    eax = 0x4BDA12F7u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax != 1) goto at510CF8;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    ecx = edi;
    enter(c, esp, eax, 0x510CD5u);
    ecx = memory<u32>(esi + 0x50C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x510CE4u);
    ecx = memory<u32>(esi + 0x510);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x510CF3u);
    goto at510DAC;
at510CF8:
    { const u32 bits = memory<u32>(esi + 0x438); x0 = {}; x0.u[0] = bits; }
    ecx = truncated(x0.f[0]);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x30) = x0.u[0];
    if (!zero) goto at510D38;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, eax, 0x510D18u);
    ecx = memory<u32>(esi + 0x50C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x510D27u);
    ecx = memory<u32>(esi + 0x510);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x510D36u);
    goto at510DAC;
at510D38:
    ecx = ebp;
    enter(c, esp, 0x4F92E0u, 0x510D3Fu);
    fpu.push(memory<float>(esp + 0x30));
    ecx = eax;
    memory<u16>(esp + 0x30) = c.cw;
    eax = memory<u16>(esp + 0x30);
    eax |= 0xC00u;
    memory<u32>(esp + 0x28) = eax;
    eax = memory<u32>(edi);
    c.cw = memory<u16>(esp + 0x28);
    ecx -= 1;
    push(c, 1);
    memory<u64>(esp + 0x24) = fpu.whole64(fpu.pop());
    edx = memory<u32>(esp + 0x24);
    { const u32 left = edx, right = ecx, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(eax + 0x34);
    ecx = edi;
    c.cw = memory<u16>(esp + 0x34);
    if (!zero) goto at510D8C;
    enter(c, esp, edx, 0x510D79u);
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x510D88u);
    push(c, 0);
    goto at510D9F;
at510D8C:
    enter(c, esp, edx, 0x510D8Eu);
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x510D9Du);
    push(c, 1);
at510D9F:
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    enter(c, esp, edx, 0x510DACu);
at510DAC:
    ecx = memory<u32>(esi + 0x508);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, 0x510DB9u);
    if (u8(eax) == 0) goto at510F20;
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FA8F0u, 0x510DCEu);  // TacticalLibraryView_PreviousEntry
    ecx = edi;
    ebx = eax;
    enter(c, esp, 0x4FA8F0u, 0x510DD7u);  // TacticalLibraryView_PreviousEntry
    ebx = memory<u32>(ebx);
    ebp = eax;
    ebp += 0x14u;
    if (ebx == 0) goto at510E1F;
    ecx = edi;
    enter(c, esp, 0x4FA8F0u, 0x510DE9u);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x580);
    eax += 4;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x510DFBu);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x580);
    eax = esp + 0x10;
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x510E1Fu);
at510E1F:
    ebx = memory<u32>(ebp);
    if (ebx == 0) goto at510EB0;
    ecx = edi;
    enter(c, esp, 0x4FA8F0u, 0x510E31u);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x57C);
    eax += 0x18u;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x510E43u);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x57C);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x510E67u);
    if (memory<u32>(esi + 0x584) == 0) goto at510EB0;
    ebp = memory<u32>(ebp);
    ecx = edi;
    enter(c, esp, 0x4FA8F0u, 0x510E7Au);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x584);
    eax += 0x18u;
    push(c, eax);
    push(c, ebp);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x510E8Cu);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x584);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x510EB0u);
at510EB0:
    if (memory<u32>(esi + 0x94) != 6) goto at510EEE;
    ecx = edi;
    enter(c, esp, 0x4FA8F0u, 0x510EC0u);  // TacticalLibraryView_PreviousEntry
    if (memory<u8>(eax + 0x46) != 0) goto at510EEE;
    eax = memory<u32>(esi + 0x580);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D80u, 0x510ED3u);  // Color_StaticGrey
    ecx = memory<u32>(esi + 0x580);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x510EDFu);
    eax = memory<u32>(esi + 0x57C);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D80u, 0x510EECu);  // Color_StaticGrey
    goto at510F14;
at510EEE:
    eax = memory<u32>(esi + 0x580);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D30u, 0x510EFBu);  // Color_StaticWhite
    ecx = memory<u32>(esi + 0x580);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x510F07u);
    eax = memory<u32>(esi + 0x57C);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D30u, 0x510F14u);  // Color_StaticWhite
at510F14:
    ecx = memory<u32>(esi + 0x57C);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x510F20u);
at510F20:
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, 0x510F2Du);
    if (u8(eax) == 0) goto at511094;
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FA960u, 0x510F42u);
    ecx = edi;
    ebx = eax;
    enter(c, esp, 0x4FA960u, 0x510F4Bu);
    ebx = memory<u32>(ebx);
    ebp = eax;
    ebp += 0x14u;
    if (ebx == 0) goto at510F93;
    ecx = edi;
    enter(c, esp, 0x4FA960u, 0x510F5Du);
    ecx = memory<u32>(esi + 0x58C);
    eax += 4;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x510F6Fu);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x58C);
    eax = esp + 0x10;
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x510F93u);
at510F93:
    ebx = memory<u32>(ebp);
    if (ebx == 0) goto at511024;
    ecx = edi;
    enter(c, esp, 0x4FA960u, 0x510FA5u);
    ecx = memory<u32>(esi + 0x588);
    eax += 0x18u;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x510FB7u);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x588);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x510FDBu);
    if (memory<u32>(esi + 0x590) == 0) goto at511024;
    ebp = memory<u32>(ebp);
    ecx = edi;
    enter(c, esp, 0x4FA960u, 0x510FEEu);
    ecx = memory<u32>(esi + 0x590);
    eax += 0x18u;
    push(c, eax);
    push(c, ebp);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x511000u);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x590);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x511024u);
at511024:
    if (memory<u32>(esi + 0x94) != 6) goto at511062;
    ecx = edi;
    enter(c, esp, 0x4FA960u, 0x511034u);
    if (memory<u8>(eax + 0x46) != 0) goto at511062;
    eax = memory<u32>(esi + 0x58C);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D80u, 0x511047u);  // Color_StaticGrey
    ecx = memory<u32>(esi + 0x58C);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x511053u);
    eax = memory<u32>(esi + 0x588);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D80u, 0x511060u);  // Color_StaticGrey
    goto at511088;
at511062:
    eax = memory<u32>(esi + 0x58C);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D30u, 0x51106Fu);  // Color_StaticWhite
    ecx = memory<u32>(esi + 0x58C);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x51107Bu);
    eax = memory<u32>(esi + 0x588);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D30u, 0x511088u);  // Color_StaticWhite
at511088:
    ecx = memory<u32>(esi + 0x588);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x511094u);
at511094:
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, 0x5110A1u);
    if (u8(eax) == 0) goto at511208;
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FAA00u, 0x5110B6u);  // TacticalLibraryView_NextEntry
    ecx = edi;
    ebx = eax;
    enter(c, esp, 0x4FAA00u, 0x5110BFu);  // TacticalLibraryView_NextEntry
    ebx = memory<u32>(ebx);
    ebp = eax;
    ebp += 0x14u;
    if (ebx == 0) goto at511107;
    ecx = edi;
    enter(c, esp, 0x4FAA00u, 0x5110D1u);  // TacticalLibraryView_NextEntry
    ecx = memory<u32>(esi + 0x598);
    eax += 4;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x5110E3u);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x598);
    eax = esp + 0x10;
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x511107u);
at511107:
    ebx = memory<u32>(ebp);
    if (ebx == 0) goto at511198;
    ecx = edi;
    enter(c, esp, 0x4FAA00u, 0x511119u);  // TacticalLibraryView_NextEntry
    ecx = memory<u32>(esi + 0x594);
    eax += 0x18u;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x51112Bu);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x594);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x51114Fu);
    if (memory<u32>(esi + 0x59C) == 0) goto at511198;
    ebp = memory<u32>(ebp);
    ecx = edi;
    enter(c, esp, 0x4FAA00u, 0x511162u);  // TacticalLibraryView_NextEntry
    ecx = memory<u32>(esi + 0x59C);
    eax += 0x18u;
    push(c, eax);
    push(c, ebp);
    push(c, 0);
    enter(c, esp, 0xAB2690u, 0x511174u);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(0xCEBDC8u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x59C);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, 0xAA86B0u, 0x511198u);
at511198:
    if (memory<u32>(esi + 0x94) != 6) goto at5111D6;
    ecx = edi;
    enter(c, esp, 0x4FAA00u, 0x5111A8u);  // TacticalLibraryView_NextEntry
    if (memory<u8>(eax + 0x46) != 0) goto at5111D6;
    eax = memory<u32>(esi + 0x598);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D80u, 0x5111BBu);  // Color_StaticGrey
    ecx = memory<u32>(esi + 0x598);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x5111C7u);
    eax = memory<u32>(esi + 0x594);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D80u, 0x5111D4u);  // Color_StaticGrey
    goto at5111FC;
at5111D6:
    eax = memory<u32>(esi + 0x598);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D30u, 0x5111E3u);  // Color_StaticWhite
    ecx = memory<u32>(esi + 0x598);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x5111EFu);
    eax = memory<u32>(esi + 0x594);
    edx = memory<u32>(eax);
    enter(c, esp, 0x4F9D30u, 0x5111FCu);  // Color_StaticWhite
at5111FC:
    ecx = memory<u32>(esi + 0x594);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, 0x511208u);
at511208:
    { const u8 left = memory<u8>(esi + 0x560), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x574);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    ebx = 2;
    if (zero) goto at511337;
    push(c, 1);
    enter(c, esp, edx, 0x511229u);
    ecx = memory<u32>(esi + 0x574);
    ebp = 0;
    push(c, ebp);
    edi = esi + 0x68;
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x51123Bu);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x51124Au);
    ecx = memory<u32>(esi + 0x578);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x511257u);  // GuiWidget_SetListenerFields
    { const u32 left = memory<u32>(esi + 0x434), right = ebp, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x574);
    eax = memory<u32>(ecx);
    if (zero) goto at51129C;
    edx = memory<u32>(eax + 0x94);
    enter(c, esp, edx, 0x51126Fu);
    if (s16(u16(eax)) < 1) goto at51128A;
    ecx = memory<u32>(esi + 0x574);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x94);
    enter(c, esp, edx, 0x511285u);
    if (s16(u16(eax)) <= s16(u16(ebx))) goto at5112AD;
at51128A:
    ecx = memory<u32>(esi + 0x574);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebp);
    push(c, ebp);
    goto at5112A5;
at51129C:
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebp);
    push(c, 3);
at5112A5:
    edx = memory<u32>(eax + 0x88);
    enter(c, esp, edx, 0x5112ADu);
at5112AD:
    eax = memory<u32>(esi + 0x448);
    if (eax != ebp) goto at5112BB;
    eax = 0;
    goto at5112D4;
at5112BB:
    ecx = memory<u32>(esi + 0x44C);
    ecx -= eax;
    eax = 0x4BDA12F7u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at5112D4:
    ecx = memory<u32>(esi + 0x578);
    eax += 0xFFFFFFFFu;
    { const u32 left = memory<u32>(esi + 0x434), right = eax, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(ecx);
    if (zero) goto at511324;
    edx = memory<u32>(eax + 0x94);
    enter(c, esp, edx, 0x5112EFu);
    if (s16(u16(eax)) < 1) goto at51130A;
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x94);
    enter(c, esp, edx, 0x511305u);
    if (s16(u16(eax)) <= s16(u16(ebx))) goto at51136A;
at51130A:
    ecx = memory<u32>(esi + 0x578);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebp);
    push(c, ebp);
    enter(c, esp, edx, 0x511322u);
    goto at51136A;
at511324:
    fpu.push(1.0);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebp);
    push(c, 3);
    enter(c, esp, edx, 0x511335u);
    goto at51136A;
at511337:
    push(c, 0);
    enter(c, esp, edx, 0x51133Bu);
    ecx = memory<u32>(esi + 0x574);
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xAA6BC0u, 0x51134Au);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x511359u);
    ecx = memory<u32>(esi + 0x578);
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0xAA6BC0u, 0x511368u);  // GuiWidget_SetListenerFields
    ebp = 0;
at51136A:
    eax = memory<u32>(esi + 0x94);
    if (eax > 8) goto at511B00;
    switch (eax) {
    case 0: goto at511444;
    case 1: goto at5117E5;
    case 2: case 5: case 6: goto at511971;
    case 3: goto at511380;
    case 4: goto at51156C;
    case 7: goto at511B00;
    case 8: goto at5118AB;
    default: x32::trap(c, 0x511379u); return;
    }
at511380:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x51138Du);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, 0x426060u, 0x51139Au);  // NativeString_CopyConstruct
    ecx = esp + 0x18;
    memory<u32>(esp + 0xC4) = ebp;
    enter(c, esp, 0x4FB1F0u, 0x5113AAu);  // NativeString_ToUpperAscii
    push(c, 0xCEBDBCu);  // "|. |####|"
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x5113B8u);  // NativeString_Assign
    eax = esp + 0x10;
    push(c, eax);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = esp + 0x20;
    memory<u8>(esp + 0xCC) = u8(1);
    enter(c, esp, 0x4261A0u, 0x5113D3u);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x4FA9C0u, 0x5113E3u);
    eax += 0x5Cu;
    push(c, eax);
    edx = esp + 0x6C;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0x4261A0u, 0x5113F3u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(3);
    enter(c, esp, 0xABAED0u, 0x511409u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x68;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x511419u);  // NativeString_DestroyStorage
    ecx = esp + 0x48;
    memory<u8>(esp + 0xC4) = u8(1);
    enter(c, esp, 0x41DD20u, 0x51142Au);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(0);
    enter(c, esp, 0x41DD20u, 0x51143Bu);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    goto at511AF0;
at511444:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x511451u);
    ecx = memory<u32>(0xE19900u);
    eax += 0x28u;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x511463u);  // AwardTable_FindRecord
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, 0x426060u, 0x51146Du);  // NativeString_CopyConstruct
    ecx = esp + 0x18;
    memory<u32>(esp + 0xC4) = 4;
    enter(c, esp, 0x4FB1F0u, 0x511481u);  // NativeString_ToUpperAscii
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x511488u);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = 5;
    if (zero) goto at5114BA;
    ecx = edi;
    enter(c, esp, 0x4FA960u, 0x51149Au);
    if (memory<u32>(eax + 0x40) != ebx) goto at5114BA;
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, 0xCEBDA0u);  // "FE.achievement_secret_desc"
    enter(c, esp, 0xABBE50u, 0x5114B1u);  // GuiText_SetLocalisedCString
    ecx = esp + 0x18;
    goto at511AF0;
at5114BA:
    push(c, 0xCEBDBCu);  // "|. |####|"
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x5114C8u);  // NativeString_Assign
    eax = esp + 0x10;
    push(c, eax);
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x20;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x5114E2u);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(6);
    enter(c, esp, 0x4FA9C0u, 0x5114F3u);
    ecx = memory<u32>(0xE19900u);
    eax += 0x28u;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x511505u);  // AwardTable_FindRecord
    eax += 0xCu;
    push(c, eax);
    edx = esp + 0x9C;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0x4261A0u, 0x511518u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(7);
    enter(c, esp, 0xABAED0u, 0x51152Eu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x98;
    memory<u8>(esp + 0xC4) = u8(6);
    enter(c, esp, 0x41DD20u, 0x511542u);  // NativeString_DestroyStorage
    ecx = esp + 0x58;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x511552u);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(4);
    enter(c, esp, 0x41DD20u, 0x511563u);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    goto at511AF0;
at51156C:
    ecx = esi + 0x444;
    enter(c, esp, 0x4F92E0u, 0x511577u);
    if (eax == 0) goto at511B00;
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    edi = esi + 0x434;
    ecx = edi;
    memory<u32>(esp + 0xC4) = 8;
    enter(c, esp, 0x4FA9C0u, 0x51159Fu);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, 0x426060u, 0x5115ACu);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(9);
    enter(c, esp, 0x4FB1F0u, 0x5115BDu);  // NativeString_ToUpperAscii
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x5115C4u);
    eax += 0x38u;
    if (memory<u32>(eax) == ebp) goto at51163D;
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x5115D2u);
    eax += 0x38u;
    eax = memory<u32>(eax + 4);
    if (eax != ebp) goto at5115E1;
    eax = 0xE18D78u;
at5115E1:
    ecx = memory<u32>(0xE188A8u);
    edx = memory<u32>(ecx + 0x1A08);
    ecx = memory<u32>(edx + 4);
    push(c, ebx);
    push(c, ebp);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0x6B8AD0u, 0x5115F9u);  // LuaMachine_RunString
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = edi;
    if (zero) goto at51161B;
    enter(c, esp, 0x4FA9C0u, 0x511604u);
    eax += 0x38u;
    eax = memory<u32>(eax + 4);
    if (eax != ebp) goto at511613;
    eax = 0xE18D78u;
at511613:
    push(c, eax);
    push(c, 0xCEBD60u);
    goto at511635;
at51161B:
    enter(c, esp, 0x4FA9C0u, 0x511620u);
    eax += 0x38u;
    eax = memory<u32>(eax + 4);
    if (eax != ebp) goto at51162F;
    eax = 0xE18D78u;
at51162F:
    push(c, eax);
    push(c, 0xCEBD34u);  // "%s lua parancs vegrehajtva a Tutorialban."
at511635:
    enter(c, esp, 0x4254B0u, 0x51163Au);
    esp += 8;
at51163D:
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x511644u);
    eax += 0x5Cu;
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, 0x426060u, 0x511651u);  // NativeString_CopyConstruct
    { const u8 left = memory<u8>(0xF88A30u), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0xAu);
    if (!zero) goto at511729;
    push(c, 0xCEBD30u);  // "_pc"
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x511677u);  // NativeString_Assign
    push(c, eax);
    eax = esp + 0x34;
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0xCC) = u8(0xBu);
    enter(c, esp, 0x4261A0u, 0x51168Eu);  // NativeString_Concat
    ecx = esp + 0x88;
    memory<u8>(esp + 0xC4) = u8(0xDu);
    enter(c, esp, 0x41DD20u, 0x5116A2u);  // NativeString_DestroyStorage
    memory<u32>(esp + 0x28) = ebp;
    memory<u32>(esp + 0x2C) = ebp;
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = memory<u32>(0xF8BC4Cu);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u8>(esp + 0xCC) = u8(0xEu);
    enter(c, esp, 0xA9FAD0u, 0x5116C7u);  // Localization_ResolveKeyList
    eax = memory<u32>(esp + 0x2C);
    if (eax != ebp) goto at5116D4;
    eax = 0xE18D7Cu;
at5116D4:
    push(c, eax);
    ecx = esp + 0x3C;
    enter(c, esp, 0x436630u, 0x5116DEu);  // NativeString_ConstructFromWideLowBytes
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x449AF0u, 0x5116EAu);  // NativeString_NotEqualCaseInsensitive
    ecx = esp + 0x38;
    setLow(ebx, u8(eax));
    enter(c, esp, 0x41DD20u, 0x5116F5u);  // NativeString_DestroyStorage
    if (u8(ebx) == 0) goto at511707;
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, 0x425F40u, 0x511707u);  // NativeString_AssignHeader
at511707:
    ecx = esp + 0x28;
    memory<u8>(esp + 0xC4) = u8(0xDu);
    enter(c, esp, 0x436430u, 0x511718u);  // WideString_Destruct
    ecx = esp + 0x30;
    memory<u8>(esp + 0xC4) = u8(0xAu);
    enter(c, esp, 0x41DD20u, 0x511729u);  // NativeString_DestroyStorage
at511729:
    push(c, 0xCEBDBCu);  // "|. |####|"
    ecx = esp + 0x2C;
    enter(c, esp, 0x41E870u, 0x511737u);  // NativeString_Assign
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x7C;
    push(c, ecx);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(0xFu);
    enter(c, esp, 0x4261A0u, 0x511752u);  // NativeString_Concat
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xAC;
    push(c, ecx);
    setLow(ebx, 0x10u);
    ecx = eax;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x51176Fu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x11u);
    enter(c, esp, 0xABAED0u, 0x511785u);  // GuiText_SetLocalisedSource
    ecx = esp + 0xA8;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x511798u);  // NativeString_DestroyStorage
    ecx = esp + 0x78;
    memory<u8>(esp + 0xC4) = u8(0xFu);
    enter(c, esp, 0x41DD20u, 0x5117A9u);  // NativeString_DestroyStorage
    ecx = esp + 0x28;
    memory<u8>(esp + 0xC4) = u8(0xAu);
    enter(c, esp, 0x41DD20u, 0x5117BAu);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    memory<u8>(esp + 0xC4) = u8(9);
    enter(c, esp, 0x41DD20u, 0x5117CBu);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(8);
    enter(c, esp, 0x41DD20u, 0x5117DCu);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    goto at511AF0;
at5117E5:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x5117F2u);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, 0x426060u, 0x5117FFu);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u32>(esp + 0xC4) = 0x12u;
    enter(c, esp, 0x4FB1F0u, 0x511813u);  // NativeString_ToUpperAscii
    push(c, 0xCEBDBCu);  // "|. |####|"
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x511821u);  // NativeString_Assign
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x54;
    setLow(ebx, 0x13u);
    push(c, eax);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x51183Du);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(0x14u);
    enter(c, esp, 0x4FA9C0u, 0x51184Eu);
    eax += 0x5Cu;
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x4261A0u, 0x51185Eu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x15u);
    enter(c, esp, 0xABAED0u, 0x511874u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x40;
    memory<u8>(esp + 0xC4) = u8(0x14u);
    enter(c, esp, 0x41DD20u, 0x511885u);  // NativeString_DestroyStorage
    ecx = esp + 0x50;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x511895u);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    memory<u8>(esp + 0xC4) = u8(0x12u);
    enter(c, esp, 0x41DD20u, 0x5118A6u);  // NativeString_DestroyStorage
    goto at511AEC;
at5118AB:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x5118B8u);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, 0x426060u, 0x5118C5u);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u32>(esp + 0xC4) = 0x16u;
    enter(c, esp, 0x4FB1F0u, 0x5118D9u);  // NativeString_ToUpperAscii
    push(c, 0xCEBDBCu);  // "|. |####|"
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x5118E7u);  // NativeString_Assign
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x74;
    setLow(ebx, 0x17u);
    push(c, eax);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x511903u);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(0x18u);
    enter(c, esp, 0x4FA9C0u, 0x511914u);
    eax += 0x5Cu;
    push(c, eax);
    ecx = esp + 0x64;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x4261A0u, 0x511924u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x19u);
    enter(c, esp, 0xABAED0u, 0x51193Au);  // GuiText_SetLocalisedSource
    ecx = esp + 0x60;
    memory<u8>(esp + 0xC4) = u8(0x18u);
    enter(c, esp, 0x41DD20u, 0x51194Bu);  // NativeString_DestroyStorage
    ecx = esp + 0x70;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x51195Bu);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    memory<u8>(esp + 0xC4) = u8(0x16u);
    enter(c, esp, 0x41DD20u, 0x51196Cu);  // NativeString_DestroyStorage
    goto at511AEC;
at511971:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, 0x4FA9C0u, 0x51197Eu);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, 0x426060u, 0x51198Bu);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u32>(esp + 0xC4) = 0x1Au;
    enter(c, esp, 0x4FB1F0u, 0x51199Fu);  // NativeString_ToUpperAscii
    ecx = edi;
    enter(c, esp, 0x4FA890u, 0x5119A6u);
    edx = memory<u32>(eax);
    push(c, 0xCEBDBCu);  // "|. |####|"
    ecx = esp + 0x1C;
    memory<u32>(esi + 0x4B0) = edx;
    enter(c, esp, 0x41E870u, 0x5119BCu);  // NativeString_Assign
    push(c, 0xCEBDBCu);  // "|. |####|"
    ecx = esp + 0x24;
    memory<u8>(esp + 0xC8) = u8(0x1Bu);
    enter(c, esp, 0x41E870u, 0x5119D2u);  // NativeString_Assign
    eax = esp + 0x20;
    push(c, eax);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(0x1Cu);
    enter(c, esp, 0x4261A0u, 0x5119F0u);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(0x1Du);
    enter(c, esp, 0x4FA9C0u, 0x511A01u);
    eax += 0x5Cu;
    push(c, eax);
    edx = esp + 0xA4;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0x4261A0u, 0x511A14u);  // NativeString_Concat
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x94;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xCC) = u8(0x1Eu);
    enter(c, esp, 0x4261A0u, 0x511A30u);  // NativeString_Concat
    ebp = eax;
    setLow(ebx, 0x1Fu);
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x4FA9C0u, 0x511A42u);
    eax += 0x64u;
    push(c, eax);
    eax = esp + 0x84;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, 0x4261A0u, 0x511A55u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x20u);
    enter(c, esp, 0xABAED0u, 0x511A6Bu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x80;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x511A7Eu);  // NativeString_DestroyStorage
    ecx = esp + 0x90;
    memory<u8>(esp + 0xC4) = u8(0x1Eu);
    enter(c, esp, 0x41DD20u, 0x511A92u);  // NativeString_DestroyStorage
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xC4) = u8(0x1Du);
    enter(c, esp, 0x41DD20u, 0x511AA6u);  // NativeString_DestroyStorage
    ecx = esp + 0xB0;
    memory<u8>(esp + 0xC4) = u8(0x1Cu);
    enter(c, esp, 0x41DD20u, 0x511ABAu);  // NativeString_DestroyStorage
    memory<u8>(esp + 0xC4) = u8(0x1Bu);
    ecx = esp + 0x20;
    enter(c, esp, 0x41DD20u, 0x511ACBu);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    memory<u8>(esp + 0xC4) = u8(0x1Au);
    enter(c, esp, 0x41DD20u, 0x511ADCu);  // NativeString_DestroyStorage
    if (memory<u32>(esi + 0x90) != 1) goto at511AEC;
    ecx = esi;
    enter(c, esp, 0x50AA10u, 0x511AECu);  // TacticalLibraryPreview_LoadVehicleModel
at511AEC:
    ecx = esp + 0x10;
at511AF0:
    memory<u32>(esp + 0xC4) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x511B00u);  // NativeString_DestroyStorage
at511B00:
    ecx = memory<u32>(esp + 0xBC);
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
    {0x510C20, "auto_menu", "TacticalLibraryScreen_RefreshEntryDetail", enter_510C20},
};
const bool installed = install(rows);
}  // namespace
}
