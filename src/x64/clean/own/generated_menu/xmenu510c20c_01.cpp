// xmenu510c20c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu510c20c_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    push(c, game::exe::fn::eh::BSP_TacticalLibraryScreen_RefreshEntryDetail);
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
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_Sleep), game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x65);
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
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB5);
    ecx = memory<u32>(esi + 0x50C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC4);
    ecx = memory<u32>(esi + 0x510);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD3);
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
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xF8);
    ecx = memory<u32>(esi + 0x50C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x107);
    ecx = memory<u32>(esi + 0x510);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x116);
    goto at510DAC;
at510D38:
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::fn_4F92E0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x11F);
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
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x159);
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x168);
    push(c, 0);
    goto at510D9F;
at510D8C:
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x16E);
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x17D);
    push(c, 1);
at510D9F:
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x18C);
at510DAC:
    ecx = memory<u32>(esi + 0x508);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x199);
    if (u8(eax) == 0) goto at510F20;
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x1AE);  // TacticalLibraryView_PreviousEntry
    ecx = edi;
    ebx = eax;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x1B7);  // TacticalLibraryView_PreviousEntry
    ebx = memory<u32>(ebx);
    ebp = eax;
    ebp += 0x14u;
    if (ebx == 0) goto at510E1F;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x1C9);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x580);
    eax += 4;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x1DB);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x580);
    eax = esp + 0x10;
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x1FF);
at510E1F:
    ebx = memory<u32>(ebp);
    if (ebx == 0) goto at510EB0;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x211);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x57C);
    eax += 0x18u;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x223);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x57C);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x247);
    if (memory<u32>(esi + 0x584) == 0) goto at510EB0;
    ebp = memory<u32>(ebp);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x25A);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x584);
    eax += 0x18u;
    push(c, eax);
    push(c, ebp);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x26C);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x584);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x290);
at510EB0:
    if (memory<u32>(esi + 0x94) != 6) goto at510EEE;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x2A0);  // TacticalLibraryView_PreviousEntry
    if (memory<u8>(eax + 0x46) != 0) goto at510EEE;
    eax = memory<u32>(esi + 0x580);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticGrey, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x2B3);  // Color_StaticGrey
    ecx = memory<u32>(esi + 0x580);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x2BF);
    eax = memory<u32>(esi + 0x57C);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticGrey, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x2CC);  // Color_StaticGrey
    goto at510F14;
at510EEE:
    eax = memory<u32>(esi + 0x580);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticWhite, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x2DB);  // Color_StaticWhite
    ecx = memory<u32>(esi + 0x580);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x2E7);
    eax = memory<u32>(esi + 0x57C);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticWhite, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x2F4);  // Color_StaticWhite
at510F14:
    ecx = memory<u32>(esi + 0x57C);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x300);
at510F20:
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x30D);
    if (u8(eax) == 0) goto at511094;
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x322);
    ecx = edi;
    ebx = eax;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x32B);
    ebx = memory<u32>(ebx);
    ebp = eax;
    ebp += 0x14u;
    if (ebx == 0) goto at510F93;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x33D);
    ecx = memory<u32>(esi + 0x58C);
    eax += 4;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x34F);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x58C);
    eax = esp + 0x10;
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x373);
at510F93:
    ebx = memory<u32>(ebp);
    if (ebx == 0) goto at511024;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x385);
    ecx = memory<u32>(esi + 0x588);
    eax += 0x18u;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x397);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x588);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x3BB);
    if (memory<u32>(esi + 0x590) == 0) goto at511024;
    ebp = memory<u32>(ebp);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x3CE);
    ecx = memory<u32>(esi + 0x590);
    eax += 0x18u;
    push(c, eax);
    push(c, ebp);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x3E0);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x590);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x404);
at511024:
    if (memory<u32>(esi + 0x94) != 6) goto at511062;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x414);
    if (memory<u8>(eax + 0x46) != 0) goto at511062;
    eax = memory<u32>(esi + 0x58C);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticGrey, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x427);  // Color_StaticGrey
    ecx = memory<u32>(esi + 0x58C);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x433);
    eax = memory<u32>(esi + 0x588);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticGrey, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x440);  // Color_StaticGrey
    goto at511088;
at511062:
    eax = memory<u32>(esi + 0x58C);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticWhite, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x44F);  // Color_StaticWhite
    ecx = memory<u32>(esi + 0x58C);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x45B);
    eax = memory<u32>(esi + 0x588);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticWhite, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x468);  // Color_StaticWhite
at511088:
    ecx = memory<u32>(esi + 0x588);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x474);
at511094:
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x481);
    if (u8(eax) == 0) goto at511208;
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x496);  // TacticalLibraryView_NextEntry
    ecx = edi;
    ebx = eax;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x49F);  // TacticalLibraryView_NextEntry
    ebx = memory<u32>(ebx);
    ebp = eax;
    ebp += 0x14u;
    if (ebx == 0) goto at511107;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x4B1);  // TacticalLibraryView_NextEntry
    ecx = memory<u32>(esi + 0x598);
    eax += 4;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x4C3);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x598);
    eax = esp + 0x10;
    push(c, eax);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x4E7);
at511107:
    ebx = memory<u32>(ebp);
    if (ebx == 0) goto at511198;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x4F9);  // TacticalLibraryView_NextEntry
    ecx = memory<u32>(esi + 0x594);
    eax += 0x18u;
    push(c, eax);
    push(c, ebx);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x50B);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x594);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x52F);
    if (memory<u32>(esi + 0x59C) == 0) goto at511198;
    ebp = memory<u32>(ebp);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x542);  // TacticalLibraryView_NextEntry
    ecx = memory<u32>(esi + 0x59C);
    eax += 0x18u;
    push(c, eax);
    push(c, ebp);
    push(c, 0);
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x554);  // GUI_SetStateTextureAndUV
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBDC8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x59C);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_AA86B0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x578);
at511198:
    if (memory<u32>(esi + 0x94) != 6) goto at5111D6;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x588);  // TacticalLibraryView_NextEntry
    if (memory<u8>(eax + 0x46) != 0) goto at5111D6;
    eax = memory<u32>(esi + 0x598);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticGrey, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x59B);  // Color_StaticGrey
    ecx = memory<u32>(esi + 0x598);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x5A7);
    eax = memory<u32>(esi + 0x594);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticGrey, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x5B4);  // Color_StaticGrey
    goto at5111FC;
at5111D6:
    eax = memory<u32>(esi + 0x598);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticWhite, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x5C3);  // Color_StaticWhite
    ecx = memory<u32>(esi + 0x598);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x5CF);
    eax = memory<u32>(esi + 0x594);
    edx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticWhite, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x5DC);  // Color_StaticWhite
at5111FC:
    ecx = memory<u32>(esi + 0x594);
    edx = memory<u32>(edx + 0x50);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x5E8);
at511208:
    { const u8 left = memory<u8>(esi + 0x560), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x574);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    ebx = 2;
    if (zero) goto at511337;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x609);
    ecx = memory<u32>(esi + 0x574);
    ebp = 0;
    push(c, ebp);
    edi = esi + 0x68;
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x61B);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x62A);
    ecx = memory<u32>(esi + 0x578);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x637);  // GuiWidget_SetListenerFields
    { const u32 left = memory<u32>(esi + 0x434), right = ebp, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x574);
    eax = memory<u32>(ecx);
    if (zero) goto at51129C;
    edx = memory<u32>(eax + 0x94);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x64F);
    if (s16(u16(eax)) < 1) goto at51128A;
    ecx = memory<u32>(esi + 0x574);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x94);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x665);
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
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x68D);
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
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x6CF);
    if (s16(u16(eax)) < 1) goto at51130A;
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x94);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x6E5);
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
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x702);
    goto at51136A;
at511324:
    fpu.push(1.0);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebp);
    push(c, 3);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x715);
    goto at51136A;
at511337:
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x71B);
    ecx = memory<u32>(esi + 0x574);
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x72A);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x739);
    ecx = memory<u32>(esi + 0x578);
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x748);  // GuiWidget_SetListenerFields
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
    default: x32::trap(c, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x759); return;
    }
at511380:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x76D);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x77A);  // NativeString_CopyConstruct
    ecx = esp + 0x18;
    memory<u32>(esp + 0xC4) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ToUpperAscii, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x78A);  // NativeString_ToUpperAscii
    push(c, game::exe::var::rdata::rdata_CEBDBC);  // "|. |####|"
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x798);  // NativeString_Assign
    eax = esp + 0x10;
    push(c, eax);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = esp + 0x20;
    memory<u8>(esp + 0xCC) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x7B3);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x7C3);
    eax += 0x5Cu;
    push(c, eax);
    edx = esp + 0x6C;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x7D3);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(3);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x7E9);  // GuiText_SetLocalisedSource
    ecx = esp + 0x68;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x7F9);  // NativeString_DestroyStorage
    ecx = esp + 0x48;
    memory<u8>(esp + 0xC4) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x80A);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x81B);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    goto at511AF0;
at511444:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x831);
    ecx = memory<u32>(game::exe::var::mission::awards);
    eax += 0x28u;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x843);  // AwardTable_FindRecord
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x84D);  // NativeString_CopyConstruct
    ecx = esp + 0x18;
    memory<u32>(esp + 0xC4) = 4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ToUpperAscii, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x861);  // NativeString_ToUpperAscii
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x868);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = 5;
    if (zero) goto at5114BA;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x87A);
    if (memory<u32>(eax + 0x40) != ebx) goto at5114BA;
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, game::exe::var::text::FE_achievement_secret_desc);  // "FE.achievement_secret_desc"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x891);  // GuiText_SetLocalisedCString
    ecx = esp + 0x18;
    goto at511AF0;
at5114BA:
    push(c, game::exe::var::rdata::rdata_CEBDBC);  // "|. |####|"
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x8A8);  // NativeString_Assign
    eax = esp + 0x10;
    push(c, eax);
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x20;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x8C2);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(6);
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x8D3);
    ecx = memory<u32>(game::exe::var::mission::awards);
    eax += 0x28u;
    push(c, eax);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x8E5);  // AwardTable_FindRecord
    eax += 0xCu;
    push(c, eax);
    edx = esp + 0x9C;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x8F8);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(7);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x90E);  // GuiText_SetLocalisedSource
    ecx = esp + 0x98;
    memory<u8>(esp + 0xC4) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x922);  // NativeString_DestroyStorage
    ecx = esp + 0x58;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x932);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x943);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    goto at511AF0;
at51156C:
    ecx = esi + 0x444;
    enter(c, esp, game::exe::fn::other::fn_4F92E0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x957);
    if (eax == 0) goto at511B00;
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    edi = esi + 0x434;
    ecx = edi;
    memory<u32>(esp + 0xC4) = 8;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x97F);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x98C);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(9);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ToUpperAscii, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x99D);  // NativeString_ToUpperAscii
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x9A4);
    eax += 0x38u;
    if (memory<u32>(eax) == ebp) goto at51163D;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x9B2);
    eax += 0x38u;
    eax = memory<u32>(eax + 4);
    if (eax != ebp) goto at5115E1;
    eax = game::exe::var::data::emptyText;
at5115E1:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x1A08);
    ecx = memory<u32>(edx + 4);
    push(c, ebx);
    push(c, ebp);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::script::BSP_LuaMachine_RunString, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x9D9);  // LuaMachine_RunString
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = edi;
    if (zero) goto at51161B;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0x9E4);
    eax += 0x38u;
    eax = memory<u32>(eax + 4);
    if (eax != ebp) goto at511613;
    eax = game::exe::var::data::emptyText;
at511613:
    push(c, eax);
    push(c, game::exe::var::text::Nem_sikerult_vegrehajtani_a_s_lua_paranc);
    goto at511635;
at51161B:
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xA00);
    eax += 0x38u;
    eax = memory<u32>(eax + 4);
    if (eax != ebp) goto at51162F;
    eax = game::exe::var::data::emptyText;
at51162F:
    push(c, eax);
    push(c, game::exe::var::text::s_lua_parancs_vegrehajtva_a_Tutorialban);  // "%s lua parancs vegrehajtva a Tutorialban."
at511635:
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xA1A);
    esp += 8;
at51163D:
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xA24);
    eax += 0x5Cu;
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xA31);  // NativeString_CopyConstruct
    { const u8 left = memory<u8>(game::exe::var::data::gamepadPresent), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0xAu);
    if (!zero) goto at511729;
    push(c, game::exe::var::text::pc);  // "_pc"
    ecx = esp + 0x8C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xA57);  // NativeString_Assign
    push(c, eax);
    eax = esp + 0x34;
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0xCC) = u8(0xBu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xA6E);  // NativeString_Concat
    ecx = esp + 0x88;
    memory<u8>(esp + 0xC4) = u8(0xDu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xA82);  // NativeString_DestroyStorage
    memory<u32>(esp + 0x28) = ebp;
    memory<u32>(esp + 0x2C) = ebp;
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::translator);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u8>(esp + 0xCC) = u8(0xEu);
    enter(c, esp, game::exe::fn::mission::translate, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xAA7);  // Localization_ResolveKeyList
    eax = memory<u32>(esp + 0x2C);
    if (eax != ebp) goto at5116D4;
    eax = game::exe::var::data::data_E18D7C;
at5116D4:
    push(c, eax);
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xABE);  // NativeString_ConstructFromWideLowBytes
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xACA);  // NativeString_NotEqualCaseInsensitive
    ecx = esp + 0x38;
    setLow(ebx, u8(eax));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xAD5);  // NativeString_DestroyStorage
    if (u8(ebx) == 0) goto at511707;
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignHeader, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xAE7);  // NativeString_AssignHeader
at511707:
    ecx = esp + 0x28;
    memory<u8>(esp + 0xC4) = u8(0xDu);
    enter(c, esp, game::exe::fn::other::BSP_WideString_Destruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xAF8);  // WideString_Destruct
    ecx = esp + 0x30;
    memory<u8>(esp + 0xC4) = u8(0xAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB09);  // NativeString_DestroyStorage
at511729:
    push(c, game::exe::var::rdata::rdata_CEBDBC);  // "|. |####|"
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB17);  // NativeString_Assign
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x7C;
    push(c, ecx);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB32);  // NativeString_Concat
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xAC;
    push(c, ecx);
    setLow(ebx, 0x10u);
    ecx = eax;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB4F);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x11u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB65);  // GuiText_SetLocalisedSource
    ecx = esp + 0xA8;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB78);  // NativeString_DestroyStorage
    ecx = esp + 0x78;
    memory<u8>(esp + 0xC4) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB89);  // NativeString_DestroyStorage
    ecx = esp + 0x28;
    memory<u8>(esp + 0xC4) = u8(0xAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xB9A);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    memory<u8>(esp + 0xC4) = u8(9);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xBAB);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u8>(esp + 0xC4) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xBBC);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    goto at511AF0;
at5117E5:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xBD2);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xBDF);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u32>(esp + 0xC4) = 0x12u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ToUpperAscii, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xBF3);  // NativeString_ToUpperAscii
    push(c, game::exe::var::rdata::rdata_CEBDBC);  // "|. |####|"
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC01);  // NativeString_Assign
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x54;
    setLow(ebx, 0x13u);
    push(c, eax);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC1D);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(0x14u);
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC2E);
    eax += 0x5Cu;
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC3E);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x15u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC54);  // GuiText_SetLocalisedSource
    ecx = esp + 0x40;
    memory<u8>(esp + 0xC4) = u8(0x14u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC65);  // NativeString_DestroyStorage
    ecx = esp + 0x50;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC75);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    memory<u8>(esp + 0xC4) = u8(0x12u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC86);  // NativeString_DestroyStorage
    goto at511AEC;
at5118AB:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xC98);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xCA5);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u32>(esp + 0xC4) = 0x16u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ToUpperAscii, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xCB9);  // NativeString_ToUpperAscii
    push(c, game::exe::var::rdata::rdata_CEBDBC);  // "|. |####|"
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xCC7);  // NativeString_Assign
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x74;
    setLow(ebx, 0x17u);
    push(c, eax);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xCE3);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(0x18u);
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xCF4);
    eax += 0x5Cu;
    push(c, eax);
    ecx = esp + 0x64;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD04);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x19u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD1A);  // GuiText_SetLocalisedSource
    ecx = esp + 0x60;
    memory<u8>(esp + 0xC4) = u8(0x18u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD2B);  // NativeString_DestroyStorage
    ecx = esp + 0x70;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD3B);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    memory<u8>(esp + 0xC4) = u8(0x16u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD4C);  // NativeString_DestroyStorage
    goto at511AEC;
at511971:
    edi = esi + 0x434;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD5E);
    eax += 0x28u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD6B);  // NativeString_CopyConstruct
    ecx = esp + 0x10;
    memory<u32>(esp + 0xC4) = 0x1Au;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ToUpperAscii, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD7F);  // NativeString_ToUpperAscii
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4FA890, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD86);
    edx = memory<u32>(eax);
    push(c, game::exe::var::rdata::rdata_CEBDBC);  // "|. |####|"
    ecx = esp + 0x1C;
    memory<u32>(esi + 0x4B0) = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xD9C);  // NativeString_Assign
    push(c, game::exe::var::rdata::rdata_CEBDBC);  // "|. |####|"
    ecx = esp + 0x24;
    memory<u8>(esp + 0xC8) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xDB2);  // NativeString_Assign
    eax = esp + 0x20;
    push(c, eax);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = esp + 0x18;
    memory<u8>(esp + 0xCC) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xDD0);  // NativeString_Concat
    ebp = eax;
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(0x1Du);
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xDE1);
    eax += 0x5Cu;
    push(c, eax);
    edx = esp + 0xA4;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xDF4);  // NativeString_Concat
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x94;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xCC) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE10);  // NativeString_Concat
    ebp = eax;
    setLow(ebx, 0x1Fu);
    ecx = edi;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE22);
    eax += 0x64u;
    push(c, eax);
    eax = esp + 0x84;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE35);  // NativeString_Concat
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xCC) = u8(0x20u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE4B);  // GuiText_SetLocalisedSource
    ecx = esp + 0x80;
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE5E);  // NativeString_DestroyStorage
    ecx = esp + 0x90;
    memory<u8>(esp + 0xC4) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE72);  // NativeString_DestroyStorage
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xC4) = u8(0x1Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE86);  // NativeString_DestroyStorage
    ecx = esp + 0xB0;
    memory<u8>(esp + 0xC4) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xE9A);  // NativeString_DestroyStorage
    memory<u8>(esp + 0xC4) = u8(0x1Bu);
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xEAB);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    memory<u8>(esp + 0xC4) = u8(0x1Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xEBC);  // NativeString_DestroyStorage
    if (memory<u32>(esi + 0x90) != 1) goto at511AEC;
    ecx = esi;
    enter(c, esp, game::exe::fn::models::BSP_TacticalLibraryPreview_LoadVehicleModel, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xECC);  // TacticalLibraryPreview_LoadVehicleModel
at511AEC:
    ecx = esp + 0x10;
at511AF0:
    memory<u32>(esp + 0xC4) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail + 0xEE0);  // NativeString_DestroyStorage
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
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail), "auto_menu", "TacticalLibraryScreen_RefreshEntryDetail", enter_510C20},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00510C20 = &::game::xmenu510c20c::enter_510C20; extern "C" void k3_00510C20(x32::Cpu& c) { k3a_00510C20(c); }   // K3 direct target (batch 6: adapter of this module)
