// xshared51354dl_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared51354dl_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared51354dl {
namespace {
// 51354D
// to be polished: plain form, because: plain form asked for
void enter_51354D(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    goto at51354D;
at51283B:
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x512847u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51284Eu);  // SizedStoragePool_ReturnBlock
    goto at51380C;
at51354D:
    push(c, 0xCEBEA8u);  // "FE.taclib_noseart_title"
    ecx = esp + 0x120;
    memory<u32>(esp + 0x28) = edx;
    enter(c, esp, 0x41E870u, 0x513562u);  // NativeString_Assign
    eax = esp + 0x11C;
    push(c, eax);
    push(c, ebp);
    edx = 0;
    ecx = edi;
    memory<u32>(esp + 0x1D4) = 0x2Fu;
    enter(c, esp, 0x518D60u, 0x51357Fu);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x120);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at5135AB;
    ecx = memory<u32>(esp + 0x11C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5135A4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5135ABu);  // SizedStoragePool_ReturnBlock
at5135AB:
    push(c, 0xCEBE90u);  // "FE.taclib_noseart_help"
    ecx = esp + 0x130;
    enter(c, esp, 0x41E870u, 0x5135BCu);  // NativeString_Assign
    ecx = esp + 0x12C;
    push(c, ecx);
    ecx = memory<u32>(0xE1930Cu);
    memory<u32>(esp + 0x1D0) = 0x30u;
    enter(c, esp, 0x54A0C0u, 0x5135DAu);  // MainMenuCommandBar_SetHelpLine
    ecx = memory<u32>(esp + 0x130);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513606;
    eax = memory<u32>(esp + 0x12C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5135FFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513606u);  // SizedStoragePool_ReturnBlock
at513606:
    ecx = esi;
    enter(c, esp, 0x500640u, 0x51360Du);  // TacticalLibraryScreen_BuildNoseArtList
    push(c, 0xCEB220u);  // "INFO_box_Group"
    ecx = esp + 0x140;
    enter(c, esp, 0x41E870u, 0x51361Eu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x4DC);
    push(c, 1);
    edx = esp + 0x140;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x31u;
    enter(c, esp, 0xAA7E00u, 0x51363Eu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x513648u);
    eax = memory<u32>(esp + 0x140);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513674;
    ecx = memory<u32>(esp + 0x13C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51366Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513674u);  // SizedStoragePool_ReturnBlock
at513674:
    push(c, 0xCEBE80u);  // "globals.cancel"
    ecx = esp + 0x30;
    enter(c, esp, 0x41E870u, 0x513682u);  // NativeString_Assign
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x180;
    memory<u32>(esp + 0x1D0) = 0x32u;
    enter(c, esp, 0x41E870u, 0x51369Eu);  // NativeString_Assign
    push(c, 0xCEB394u);  // "globals.navigate"
    ecx = esp + 0x170;
    memory<u8>(esp + 0x1D0) = u8(0x33u);
    enter(c, esp, 0x41E870u, 0x5136B7u);  // NativeString_Assign
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x160;
    memory<u8>(esp + 0x1D0) = u8(0x34u);
    enter(c, esp, 0x41E870u, 0x5136D0u);  // NativeString_Assign
    setLow(ebx, 0x35u);
    push(c, 0xCEB3ECu);  // "globals.select"
    ecx = esp + 0x150;
    memory<u8>(esp + 0x1D0) = u8(u8(ebx));
    enter(c, esp, 0x41E870u, 0x5136EAu);  // NativeString_Assign
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    push(c, 0xFFFFFFA3u);
    push(c, 1);
    edx = esp + 0x18C;
    push(c, edx);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x188;
    push(c, eax);
    push(c, 0xFFFFFFB3u);
    push(c, 1);
    ecx = esp + 0x184;
    push(c, ecx);
    ecx = memory<u32>(0xE1930Cu);
    push(c, 0);
    push(c, 0);
    edx = esp + 0x180;
    push(c, edx);
    push(c, 0xFFFFFFA2u);
    memory<u8>(esp + 0x208) = u8(0x36u);
    enter(c, esp, 0x54B530u, 0x513736u);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x150);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1CC) = u8(u8(ebx));
    if (zero) goto at513762;
    ecx = memory<u32>(esp + 0x14C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51375Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513762u);  // SizedStoragePool_ReturnBlock
at513762:
    ecx = memory<u32>(esp + 0x160);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1CC) = u8(0x34u);
    if (zero) goto at51378F;
    eax = memory<u32>(esp + 0x15C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x513788u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51378Fu);  // SizedStoragePool_ReturnBlock
at51378F:
    ecx = memory<u32>(esp + 0x170);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1CC) = u8(0x33u);
    if (zero) goto at5137BC;
    eax = memory<u32>(esp + 0x16C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5137B5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5137BCu);  // SizedStoragePool_ReturnBlock
at5137BC:
    ecx = memory<u32>(esp + 0x180);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1CC) = u8(0x32u);
    if (zero) goto at5137E9;
    eax = memory<u32>(esp + 0x17C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5137E2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5137E9u);  // SizedStoragePool_ReturnBlock
at5137E9:
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at51380C;
    eax = memory<u32>(esp + 0x2C);
    goto at51283B;
at51380C:
    ebx = 0;
    if (memory<u8>(esi + 0x560) != u8(ebx)) goto at51384C;
    ecx = memory<u32>(esi + 0x574);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, 0x513824u);
    ecx = memory<u32>(esi + 0x574);
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, 0xAA6BC0u, 0x513831u);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, 0x51383Fu);
    ecx = memory<u32>(esi + 0x578);
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, 0xAA6BC0u, 0x51384Cu);  // GuiWidget_SetListenerFields
at51384C:
    edi = memory<u32>(esp + 0x24);
    if (edi == ebx) goto at5145E2;
    push(c, ebx);
    ecx = edi;
    enter(c, esp, 0xAAB4C0u, 0x513860u);  // GuiWidget_CloneSubtree
    push(c, ebx);
    ecx = edi;
    memory<u32>(esi + 0x508) = eax;
    enter(c, esp, 0xAAB4C0u, 0x51386Eu);  // GuiWidget_CloneSubtree
    push(c, ebx);
    ecx = edi;
    memory<u32>(esi + 0x50C) = eax;
    enter(c, esp, 0xAAB4C0u, 0x51387Cu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x508);
    memory<u32>(esi + 0x510) = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x513891u);
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x5138A0u);
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x5138AFu);
    ecx = memory<u32>(esi + 0x508);
    eax = memory<u32>(ecx);
    { const u32 bits = memory<u32>(0xCE3800u); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, eax, 0x5138D5u);
    ecx = memory<u32>(esi + 0x50C);
    edx = memory<u32>(ecx);
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(edx + 0x48);
    eax = esp + 0x2C;
    push(c, eax);
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, edx, 0x5138FBu);
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    { const u32 bits = memory<u32>(0xCE3800u); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, eax, 0x513921u);
    { const u32 bits = memory<u32>(0xCEBE7Cu); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x50C);
    memory<u32>(esi + 0x43C) = x0.u[0];
    enter(c, esp, 0xAA67F0u, 0x51393Cu);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x43C));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x508);
    memory<u32>(esi + 0x440) = x0.u[0];
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78D0u, 0x51396Fu);  // GuiWidget_SetLocalX
    fpu.push(memory<float>(esi + 0x440));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78D0u, 0x513984u);  // GuiWidget_SetLocalX
    fpu.push(memory<float>(esi + 0x440));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x43C));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x510);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78D0u, 0x5139A7u);  // GuiWidget_SetLocalX
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5139BCu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5139DA;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE70u);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5139D7u);  // _memcpy
    esp += 0xCu;
at5139DA:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x37u;
    enter(c, esp, 0xAA7E00u, 0x5139F7u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x580) = eax;
    eax = memory<u32>(esp + 0x18);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513A26;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513A1Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513A26u);  // SizedStoragePool_ReturnBlock
at513A26:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513A3Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513A59;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE70u);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513A56u);  // _memcpy
    esp += 0xCu;
at513A59:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x38u;
    enter(c, esp, 0xAA7E00u, 0x513A76u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x58C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513AA2;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513A9Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513AA2u);  // SizedStoragePool_ReturnBlock
at513AA2:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513AB7u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513AD5;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE70u);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513AD2u);  // _memcpy
    esp += 0xCu;
at513AD5:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x39u;
    enter(c, esp, 0xAA7E00u, 0x513AF2u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x598) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513B1E;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513B17u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513B1Eu);  // SizedStoragePool_ReturnBlock
at513B1E:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513B33u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513B51;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE5Cu);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513B4Eu);  // _memcpy
    esp += 0xCu;
at513B51:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Au;
    enter(c, esp, 0xAA7E00u, 0x513B6Eu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x57C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513B9A;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513B93u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513B9Au);  // SizedStoragePool_ReturnBlock
at513B9A:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513BAFu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513BCD;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE5Cu);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513BCAu);  // _memcpy
    esp += 0xCu;
at513BCD:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Bu;
    enter(c, esp, 0xAA7E00u, 0x513BEAu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x588) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513C16;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513C0Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513C16u);  // SizedStoragePool_ReturnBlock
at513C16:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513C2Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513C49;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE5Cu);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513C46u);  // _memcpy
    esp += 0xCu;
at513C49:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Cu;
    enter(c, esp, 0xAA7E00u, 0x513C66u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x594) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513C92;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513C8Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513C92u);  // SizedStoragePool_ReturnBlock
at513C92:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513CA7u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513CC5;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE48u);  // "icon_big_BG2_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513CC2u);  // _memcpy
    esp += 0xCu;
at513CC5:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Du;
    enter(c, esp, 0xAA7E00u, 0x513CE1u);  // GuiWidget_FindChildByName
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x584) = eax;
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513D0D;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x513D06u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513D0Du);  // SizedStoragePool_ReturnBlock
at513D0D:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513D22u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513D40;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE48u);  // "icon_big_BG2_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513D3Du);  // _memcpy
    esp += 0xCu;
at513D40:
    ecx = memory<u32>(esi + 0x50C);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Eu;
    enter(c, esp, 0xAA7E00u, 0x513D5Cu);  // GuiWidget_FindChildByName
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x590) = eax;
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513D88;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x513D81u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513D88u);  // SizedStoragePool_ReturnBlock
at513D88:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513D9Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513DBB;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE48u);  // "icon_big_BG2_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513DB8u);  // _memcpy
    esp += 0xCu;
at513DBB:
    ecx = memory<u32>(esi + 0x510);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Fu;
    enter(c, esp, 0xAA7E00u, 0x513DD7u);  // GuiWidget_FindChildByName
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x59C) = eax;
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513E03;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x513DFCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513E03u);  // SizedStoragePool_ReturnBlock
at513E03:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513E18u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513E36;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513E33u);  // _memcpy
    esp += 0xCu;
at513E36:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x40u;
    enter(c, esp, 0xAA7E00u, 0x513E52u);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x18);
    ebp |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at513E7D;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513E76u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513E7Du);  // SizedStoragePool_ReturnBlock
at513E7D:
    if (edi == ebx) goto at514026;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513E9Au);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513EB8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513EB5u);  // _memcpy
    esp += 0xCu;
at513EB8:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x41u;
    enter(c, esp, 0xAA7E00u, 0x513ED5u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5A0) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at513F01;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513EFAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513F01u);  // SizedStoragePool_ReturnBlock
at513F01:
    ecx = memory<u32>(esi + 0x5A0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x513F10u);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513F25u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513F43;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513F40u);  // _memcpy
    esp += 0xCu;
at513F43:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x42u;
    enter(c, esp, 0xAA7E00u, 0x513F60u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5A4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at513F8C;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x513F85u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x513F8Cu);  // SizedStoragePool_ReturnBlock
at513F8C:
    ecx = memory<u32>(esi + 0x5A4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x513F9Bu);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x513FB0u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513FCE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x513FCBu);  // _memcpy
    esp += 0xCu;
at513FCE:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x43u;
    enter(c, esp, 0xAA7E00u, 0x513FEBu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5A8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514017;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514010u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514017u);  // SizedStoragePool_ReturnBlock
at514017:
    ecx = memory<u32>(esi + 0x5A8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x514026u);
at514026:
    eax = memory<u32>(esi + 0x94);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x540) = ebx;
    memory<u32>(esi + 0x544) = ebx;
    memory<u32>(esi + 0x548) = ebx;
    memory<u32>(esi + 0x54C) = ebx;
    memory<u32>(esi + 0x550) = ebx;
    memory<u32>(esi + 0x554) = ebx;
    if (!zero) goto at5141C2;
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x51406Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51408B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE2Cu);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514088u);  // _memcpy
    esp += 0xCu;
at51408B:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x44u;
    enter(c, esp, 0xAA7E00u, 0x5140A8u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x540) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at5140D4;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5140CDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5140D4u);  // SizedStoragePool_ReturnBlock
at5140D4:
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5140E9u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514107;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE2Cu);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514104u);  // _memcpy
    esp += 0xCu;
at514107:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x45u;
    enter(c, esp, 0xAA7E00u, 0x514124u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x544) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514150;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514149u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514150u);  // SizedStoragePool_ReturnBlock
at514150:
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x514165u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514183;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE2Cu);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514180u);  // _memcpy
    esp += 0xCu;
at514183:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x46u;
    enter(c, esp, 0xAA7E00u, 0x5141A0u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x548) = eax;
at5141A6:
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at5145E2;
    ecx = memory<u32>(esp + 0x14);
    goto at5145CF;
at5141C2:
    if (eax != 4) goto at5144D1;
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5141E0u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5141FE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE20u);  // "video_Movie"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5141FBu);  // _memcpy
    esp += 0xCu;
at5141FE:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x47u;
    enter(c, esp, 0xAA7E00u, 0x51421Bu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x51C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514247;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514240u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514247u);  // SizedStoragePool_ReturnBlock
at514247:
    eax = memory<u32>(esi + 0x51C);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u8>(eax + 0xF4) = u8(0);
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x514269u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514287;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE70u);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514284u);  // _memcpy
    esp += 0xCu;
at514287:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x1D8) = 0x48u;
    enter(c, esp, 0xAA7E00u, 0x5142A5u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAAB4C0u, 0x5142ACu);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x528) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at5142D8;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5142D1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5142D8u);  // SizedStoragePool_ReturnBlock
at5142D8:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5142EDu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51430B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE20u);  // "video_Movie"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514308u);  // _memcpy
    esp += 0xCu;
at51430B:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x49u;
    enter(c, esp, 0xAA7E00u, 0x514328u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x520) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514354;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51434Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514354u);  // SizedStoragePool_ReturnBlock
at514354:
    eax = memory<u32>(esi + 0x520);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u8>(eax + 0xF4) = u8(0);
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x514376u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514394;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE70u);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514391u);  // _memcpy
    esp += 0xCu;
at514394:
    ecx = memory<u32>(esi + 0x50C);
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x1D8) = 0x4Au;
    enter(c, esp, 0xAA7E00u, 0x5143B2u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAAB4C0u, 0x5143B9u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x52C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at5143E5;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5143DEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5143E5u);  // SizedStoragePool_ReturnBlock
at5143E5:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5143FAu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514418;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE20u);  // "video_Movie"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514415u);  // _memcpy
    esp += 0xCu;
at514418:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x4Bu;
    enter(c, esp, 0xAA7E00u, 0x514435u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x524) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514461;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51445Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514461u);  // SizedStoragePool_ReturnBlock
at514461:
    eax = memory<u32>(esi + 0x524);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u8>(eax + 0xF4) = u8(0);
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x514483u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5144A1;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE70u);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51449Eu);  // _memcpy
    esp += 0xCu;
at5144A1:
    ecx = memory<u32>(esi + 0x510);
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x1D8) = 0x4Cu;
    enter(c, esp, 0xAA7E00u, 0x5144BFu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAAB4C0u, 0x5144C6u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x530) = eax;
    goto at5141A6;
at5144D1:
    if (eax != 3) goto at5145E2;
    push(c, 0xCEBE10u);  // "pic_Hide_Icon"
    ecx = esp + 0x30;
    enter(c, esp, 0x41E870u, 0x5144E8u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0x1D4) = 0x4Du;
    enter(c, esp, 0xAA7E00u, 0x514505u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x54C) = eax;
    eax = memory<u32>(esp + 0x30);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at514534;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51452Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514534u);  // SizedStoragePool_ReturnBlock
at514534:
    push(c, 0xCEBE10u);  // "pic_Hide_Icon"
    ecx = esp + 0x30;
    enter(c, esp, 0x41E870u, 0x514542u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<u32>(esp + 0x1D4) = 0x4Eu;
    enter(c, esp, 0xAA7E00u, 0x51455Fu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x550) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at51458B;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514584u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51458Bu);  // SizedStoragePool_ReturnBlock
at51458B:
    push(c, 0xCEBE10u);  // "pic_Hide_Icon"
    ecx = esp + 0x30;
    enter(c, esp, 0x41E870u, 0x514599u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x4Fu;
    enter(c, esp, 0xAA7E00u, 0x5145B6u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x554) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at5145E2;
    ecx = memory<u32>(esp + 0x2C);
at5145CF:
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5145DBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5145E2u);  // SizedStoragePool_ReturnBlock
at5145E2:
    eax = memory<u32>(esi + 0x94);
    if (eax > 8) goto at51466D;
    switch (eax) {
    case 0: goto at514608;
    case 1: goto at514620;
    case 2: goto at514630;
    case 3: goto at5145F8;
    case 4: goto at514610;
    case 5: goto at514638;
    case 6: goto at514648;
    case 7: goto at51466D;
    case 8: goto at514658;
    default: x32::trap(c, 0x5145F1u); return;
    }
at5145F8:
    eax = esi + 0x444;
    push(c, eax);
    ecx = esi + 0x3C4;
    push(c, ecx);
    goto at514666;
at514608:
    eax = esi + 0x3D4;
    goto at51465E;
at514610:
    ecx = esi + 0x444;
    push(c, ecx);
    edx = esi + 0x404;
    push(c, edx);
    goto at514666;
at514620:
    eax = esi + 0x444;
    push(c, eax);
    ecx = esi + 0x3E4;
    push(c, ecx);
    goto at514666;
at514630:
    eax = esi + 0x3F4;
    goto at51465E;
at514638:
    ecx = esi + 0x444;
    push(c, ecx);
    edx = esi + 0x3F4;
    push(c, edx);
    goto at514666;
at514648:
    eax = esi + 0x444;
    push(c, eax);
    ecx = esi + 0x3F4;
    push(c, ecx);
    goto at514666;
at514658:
    eax = esi + 0x414;
at51465E:
    edx = esi + 0x444;
    push(c, edx);
    push(c, eax);
at514666:
    ecx = esi;
    enter(c, esp, 0x50D900u, 0x51466Du);  // TacticalLibraryScreen_ClearList
at51466D:
    eax = memory<u32>(esi + 0x3C0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (zero) goto at51467C;
    push(c, eax);
    goto at51467D;
at51467C:
    push(c, ebx);
at51467D:
    enter(c, esp, 0x511BF0u, 0x514682u);  // TacticalLibraryScreen_SelectOrderOfBattleSide
    eax = memory<u32>(esi + 0x94);
    if (eax != 8) goto at514696;
    ecx = esi;
    enter(c, esp, 0x4FC8C0u, 0x514694u);  // TacticalLibraryScreen_SelectInitialEntry
    goto at5146A4;
at514696:
    if (eax != 6) goto at5146A4;
    push(c, 1);
    ecx = esi;
    enter(c, esp, 0x4FBE90u, 0x5146A4u);  // TacticalLibraryScreen_SetMapsAvailable
at5146A4:
    if (memory<u32>(esi + 0x508) == ebx) goto at51470C;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5146C1u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5146DF;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5146DCu);  // _memcpy
    esp += 0xCu;
at5146DF:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x50u;
    memory<u32>(esp + 0x40) = 1;
    enter(c, esp, 0xAA7E00u, 0x514703u);  // GuiWidget_FindChildByName
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x2B) = u8(1);
    if (!zero) goto at514711;
at51470C:
    memory<u8>(esp + 0x2B) = u8(0);
at514711:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(memory<u8>(esp + 0x38) & 1); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at514741;
    ecx = memory<u32>(esp + 0x18);
    if (ecx == ebx) goto at514741;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51473Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514741u);  // SizedStoragePool_ReturnBlock
at514741:
    if (memory<u8>(esp + 0x2B) == 0) goto at514BB1;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x514761u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51477F;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51477Cu);  // _memcpy
    esp += 0xCu;
at51477F:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x51u;
    enter(c, esp, 0xAA7E00u, 0x51479Cu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5A0) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at5147C8;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5147C1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5147C8u);  // SizedStoragePool_ReturnBlock
at5147C8:
    ecx = memory<u32>(esi + 0x5A0);
    edi = memory<u32>(ecx);
    edi += 0x58u;
    enter(c, esp, 0xAA6740u, 0x5147D8u);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x5A0);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, 0x5147E3u);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5147F8u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514816;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE5Cu);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514813u);  // _memcpy
    esp += 0xCu;
at514816:
    ecx = memory<u32>(esi + 0x508);
    edx = esp + 0x17C;
    push(c, edx);
    push(c, ebx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x1D8) = 0x52u;
    enter(c, esp, 0xAA7E00u, 0x51483Au);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x514841u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    fpu.push(0.0);
    ecx = esp + 0x2C;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x5A0);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 4));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A210u));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA8240u, 0x514889u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x18);
    ebp |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at5148B2;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5148ABu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5148B2u);  // SizedStoragePool_ReturnBlock
at5148B2:
    ecx = memory<u32>(esi + 0x5A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x5148C1u);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5148D6u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5148F4;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5148F1u);  // _memcpy
    esp += 0xCu;
at5148F4:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x53u;
    enter(c, esp, 0xAA7E00u, 0x514911u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5A4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at51493D;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514936u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51493Du);  // SizedStoragePool_ReturnBlock
at51493D:
    ecx = memory<u32>(esi + 0x5A4);
    edi = memory<u32>(ecx);
    edi += 0x58u;
    enter(c, esp, 0xAA6740u, 0x51494Du);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x5A4);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, 0x514958u);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x51496Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51498B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE5Cu);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514988u);  // _memcpy
    esp += 0xCu;
at51498B:
    ecx = memory<u32>(esi + 0x50C);
    edx = esp + 0x17C;
    push(c, edx);
    push(c, ebx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x1D8) = 0x54u;
    enter(c, esp, 0xAA7E00u, 0x5149AFu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x5149B6u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    fpu.push(0.0);
    ecx = esp + 0x2C;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x5A4);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 4));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A210u));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA8240u, 0x5149FEu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514A24;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514A1Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514A24u);  // SizedStoragePool_ReturnBlock
at514A24:
    ecx = memory<u32>(esi + 0x5A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x514A33u);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x514A48u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514A66;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE38u);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514A63u);  // _memcpy
    esp += 0xCu;
at514A66:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x55u;
    enter(c, esp, 0xAA7E00u, 0x514A83u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5A8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514AAF;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514AA8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514AAFu);  // SizedStoragePool_ReturnBlock
at514AAF:
    ecx = memory<u32>(esi + 0x5A8);
    edi = memory<u32>(ecx);
    edi += 0x58u;
    enter(c, esp, 0xAA6740u, 0x514ABFu);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x5A8);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, 0x514ACAu);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x64;
    memory<u32>(esp + 0x64) = ebx;
    memory<u32>(esp + 0x68) = ebx;
    enter(c, esp, 0x41DD40u, 0x514ADFu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x60);
    if (eax == ebx) goto at514AFD;
    ecx = memory<u32>(esp + 0x5C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE5Cu);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x514AFAu);  // _memcpy
    esp += 0xCu;
at514AFD:
    ecx = memory<u32>(esi + 0x510);
    edx = esp + 0x1B4;
    push(c, edx);
    push(c, ebx);
    eax = esp + 0x64;
    push(c, eax);
    memory<u32>(esp + 0x1D8) = 0x56u;
    enter(c, esp, 0xAA7E00u, 0x514B21u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x514B28u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    fpu.push(0.0);
    ecx = esp + 0x1A8;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x5A8);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 4));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A210u));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x1AC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x1B0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x1B4) = float(fpu.pop());
    enter(c, esp, 0xAA8240u, 0x514B7Cu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x60);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514BA2;
    ecx = memory<u32>(esp + 0x5C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x514B9Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x514BA2u);  // SizedStoragePool_ReturnBlock
at514BA2:
    ecx = memory<u32>(esi + 0x5A8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x514BB1u);
at514BB1:
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esp + 0x1C4);
    memory<u32>(esi + 0x5B4) = x0.u[0];
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 51CDE0
// to be polished: plain form, because: plain form asked for
void enter_51CDE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC6ACF8u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x64u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    ecx = 3;
    enter(c, esp, 0x518DA0u, 0x51CE0Eu);  // FrontEndFrame_SetSelection
    ecx = memory<u32>(esi + 0x14);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    ebp = 1;
    push(c, ebp);
    enter(c, esp, edx, 0x51CE1Eu);
    ebx = 0;
    push(c, ebp);
    push(c, 8);
    ecx = esp + 0x20;
    memory<u32>(esi + 0x54) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x51CE37u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at51CE54;
    ecx = memory<u32>(esp + 0x18);
    ecx += ebp;
    push(c, ecx);
    push(c, 0xCEC8E0u);  // "BRIEFING"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51CE51u);  // _memcpy
    esp += 0xCu;
at51CE54:
    ecx = esp + 0x18;
    memory<u32>(esp + 0x7C) = ebx;
    enter(c, esp, 0x5189B0u, 0x51CE61u);  // FrontEndFrame_SetTitle
    ecx = memory<u32>(esp + 0x1C);
    edi |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CE86;
    eax = memory<u32>(esp + 0x18);
    push(c, ebp);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51CE7Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51CE86u);  // SizedStoragePool_ReturnBlock
at51CE86:
    edx = esi + 0xD8;
    push(c, edx);
    ecx = esi + 0x12C;
    enter(c, esp, 0x51CC90u, 0x51CE98u);  // STL_BriefingPageMap_Index_0051cc90
    eax = memory<u32>(eax);
    memory<u32>(esi + 0x28) = eax;
    if (memory<u8>(0xE18D91u) != 0) goto at51D13E;
    push(c, 0xCEC8D4u);  // "Duel_Group"
    ecx = esp + 0x3C;
    enter(c, esp, 0x41E870u, 0x51CEB8u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x28);
    push(c, ebp);
    eax = esp + 0x3C;
    push(c, eax);
    memory<u32>(esp + 0x84) = ebp;
    enter(c, esp, 0xAA7E00u, 0x51CECDu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x51CED7u);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CEF9;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51CEF2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51CEF9u);  // SizedStoragePool_ReturnBlock
at51CEF9:
    push(c, 0xCEC8C4u);  // "Escort_Group"
    ecx = esp + 0x3C;
    enter(c, esp, 0x41E870u, 0x51CF07u);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 2;
    enter(c, esp, 0xAA7E00u, 0x51CF20u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x51CF2Au);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CF4C;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51CF45u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51CF4Cu);  // SizedStoragePool_ReturnBlock
at51CF4C:
    push(c, 0xCEC8B8u);  // "Siege_Group"
    ecx = esp + 0x3C;
    enter(c, esp, 0x41E870u, 0x51CF5Au);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 3;
    enter(c, esp, 0xAA7E00u, 0x51CF73u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x51CF7Du);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CF9F;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51CF98u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51CF9Fu);  // SizedStoragePool_ReturnBlock
at51CF9F:
    push(c, 0xCEC8A4u);  // "Competitive_Group"
    ecx = esp + 0x3C;
    enter(c, esp, 0x41E870u, 0x51CFADu);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 4;
    enter(c, esp, 0xAA7E00u, 0x51CFC6u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x51CFD0u);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CFF2;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51CFEBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51CFF2u);  // SizedStoragePool_ReturnBlock
at51CFF2:
    push(c, 0xCEC88Cu);  // "Island_Capture_Group"
    ecx = esp + 0x3C;
    enter(c, esp, 0x41E870u, 0x51D000u);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 5;
    enter(c, esp, 0xAA7E00u, 0x51D019u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x51D023u);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51D045;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51D03Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D045u);  // SizedStoragePool_ReturnBlock
at51D045:
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x51D050u);  // Game_GetEffectiveGameMode
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    ecx = esp + 0x38;
    if (!zero) goto at51D076;
    push(c, 0xCEC8D4u);  // "Duel_Group"
    enter(c, esp, 0x41E870u, 0x51D063u);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 6;
    push(c, ecx);
    goto at51D0B8;
at51D076:
    if (eax != 5) goto at51D098;
    push(c, 0xCEC8C4u);  // "Escort_Group"
    enter(c, esp, 0x41E870u, 0x51D085u);  // NativeString_Assign
    push(c, ebp);
    edx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 7;
    push(c, edx);
    goto at51D0B8;
at51D098:
    if (eax != 6) goto at51D0E7;
    push(c, 0xCEC8B8u);  // "Siege_Group"
    enter(c, esp, 0x41E870u, 0x51D0A7u);  // NativeString_Assign
    push(c, ebp);
    eax = esp + 0x3C;
    memory<u32>(esp + 0x80) = 8;
    push(c, eax);
at51D0B8:
    ecx = memory<u32>(esi + 0x28);
    enter(c, esp, 0xAA7E00u, 0x51D0C0u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x20) = eax;
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51D141;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51D0DEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D0E5u);  // SizedStoragePool_ReturnBlock
    goto at51D141;
at51D0E7:
    if (eax != 7) goto at51D109;
    push(c, 0xCEC8A4u);  // "Competitive_Group"
    enter(c, esp, 0x41E870u, 0x51D0F6u);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 9;
    push(c, ecx);
    goto at51D124;
at51D109:
    push(c, 0xCEC88Cu);  // "Island_Capture_Group"
    enter(c, esp, 0x41E870u, 0x51D113u);  // NativeString_Assign
    push(c, ebp);
    edx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 0xAu;
    push(c, edx);
at51D124:
    ecx = memory<u32>(esi + 0x28);
    enter(c, esp, 0xAA7E00u, 0x51D12Cu);  // GuiWidget_FindChildByName
    ecx = esp + 0x38;
    memory<u32>(esi + 0x20) = eax;
    memory<u32>(esp + 0x7C) = edi;
    enter(c, esp, 0x41DD20u, 0x51D13Cu);  // NativeString_DestroyStorage
    goto at51D141;
at51D13E:
    memory<u32>(esi + 0x20) = eax;
at51D141:
    push(c, ebp);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x51D155u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at51D173;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEC880u);  // "BG_01_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D170u);  // _memcpy
    esp += 0xCu;
at51D173:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebp);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x84) = 0xBu;
    enter(c, esp, 0xAA7E00u, 0x51D18Cu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x24) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51D1B1;
    ecx = memory<u32>(esp + 0x18);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51D1AAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D1B1u);  // SizedStoragePool_ReturnBlock
at51D1B1:
    ecx = memory<u32>(esi + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, 0x51D1BCu);
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, 0x51D1C7u);
    fpu.push(1.0);
    eax = memory<u32>(esi + 0x20);
    ecx = memory<u32>(eax + 0x4C);
    push(c, ebp);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x51D1D9u);  // SceneNode_SetVisibilityFactor
    push(c, ebp);
    push(c, 0x15u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x51D1EDu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at51D20B;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEC868u);  // "1_pri_objective_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D208u);  // _memcpy
    esp += 0xCu;
at51D20B:
    push(c, ebp);
    push(c, 0xBu);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x84) = 0xCu;
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, 0x41DD40u, 0x51D22Au);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at51D248;
    edx = memory<u32>(esp + 0x28);
    edx += 1;
    push(c, edx);
    push(c, 0xCEC85Cu);  // "1_pri_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D245u);  // _memcpy
    esp += 0xCu;
at51D248:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebx);
    eax = esp + 0x24;
    push(c, eax);
    memory<u8>(esp + 0x84) = u8(0xDu);
    memory<u32>(esi + 0x4C) = ebp;
    enter(c, esp, 0xAA7E00u, 0x51D261u);  // GuiWidget_FindChildByName
    ebp = eax;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = ebp;
    if (zero) goto at51D557;
at51D270:
    push(c, 1);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, 0xAA7E00u, 0x51D27Fu);  // GuiWidget_FindChildByName
    ebx = eax;
    eax = memory<u32>(esi + 0x30);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = ebx;
    if (!zero) goto at51D290;
    edx = 0;
    goto at51D298;
at51D290:
    edx = memory<u32>(esi + 0x34);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at51D298:
    if (eax == 0) goto at51D2B5;
    ecx = memory<u32>(esi + 0x38);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at51D2B5;
    eax = memory<u32>(esi + 0x34);
    memory<u32>(eax) = ebp;
    eax += 4;
    memory<u32>(esi + 0x34) = eax;
    goto at51D2D5;
at51D2B5:
    edi = memory<u32>(esi + 0x34);
    if (eax <= edi) goto at51D2C1;
    enter(c, esp, 0xBF6713u, 0x51D2C1u);  // LIBCRT_unmatched_00bf6713
at51D2C1:
    edx = esp + 0x10;
    push(c, edx);
    push(c, edi);
    ecx = esi + 0x2C;
    push(c, ecx);
    eax = esp + 0x6C;
    push(c, eax);
    enter(c, esp, 0x51C5F0u, 0x51D2D5u);
at51D2D5:
    edx = memory<u32>(esi + 0x40);
    if (edx != 0) goto at51D2E0;
    ecx = 0;
    goto at51D2E8;
at51D2E0:
    ecx = memory<u32>(esi + 0x44);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at51D2E8:
    if (edx == 0) goto at51D305;
    eax = memory<u32>(esi + 0x48);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at51D305;
    eax = memory<u32>(esi + 0x44);
    memory<u32>(eax) = ebx;
    eax += 4;
    memory<u32>(esi + 0x44) = eax;
    goto at51D325;
at51D305:
    edi = memory<u32>(esi + 0x44);
    if (edx <= edi) goto at51D311;
    enter(c, esp, 0xBF6713u, 0x51D311u);  // LIBCRT_unmatched_00bf6713
at51D311:
    ecx = esp + 0x18;
    push(c, ecx);
    push(c, edi);
    ecx = esi + 0x3C;
    push(c, ecx);
    edx = esp + 0x74;
    push(c, edx);
    enter(c, esp, 0x51C5F0u, 0x51D325u);
at51D325:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, 0x51D331u);
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebx;
    enter(c, esp, edx, 0x51D33Cu);
    memory<u32>(esi + 0x4C) += 1;
    push(c, 1);
    edi = 0;
    push(c, 0x14u);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, 0x41DD40u, 0x51D357u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x34);
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x30);
    if (zero) goto at51D375;
    eax = ebp + 1;
    push(c, eax);
    push(c, 0xCEC844u);  // "_pri_objective_Group"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x51D372u);  // _memcpy
    esp += 0xCu;
at51D375:
    ecx = memory<u32>(esi + 0x4C);
    push(c, ecx);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x80) = u8(0xEu);
    enter(c, esp, 0x4260B0u, 0x51D38Au);  // NativeString_FromInt
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0xFu);
    enter(c, esp, 0x4261A0u, 0x51D3A3u);  // NativeString_Concat
    edi = eax;
    edx = esp + 0x20;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x10u);
    if (zero) goto at51D3D9;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, 0x41DD40u, 0x51D3BEu);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D3D9;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x24);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0x51D3D6u);  // _memcpy
    esp += 0xCu;
at51D3D9:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xFu);
    if (zero) goto at51D3FD;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D3F6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D3FDu);  // SizedStoragePool_ReturnBlock
at51D3FD:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xEu);
    if (zero) goto at51D421;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D41Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D421u);  // SizedStoragePool_ReturnBlock
at51D421:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D43D;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x51D436u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D43Du);  // SizedStoragePool_ReturnBlock
at51D43D:
    eax = 0;
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    enter(c, esp, 0x41DD40u, 0x51D454u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = memory<u32>(esp + 0x38);
    if (zero) goto at51D472;
    eax = ebp + 1;
    push(c, eax);
    push(c, 0xCEC838u);  // "_pri_Group"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x51D46Fu);  // _memcpy
    esp += 0xCu;
at51D472:
    ecx = memory<u32>(esi + 0x4C);
    push(c, ecx);
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x80) = u8(0x11u);
    enter(c, esp, 0x4260B0u, 0x51D487u);  // NativeString_FromInt
    edx = esp + 0x38;
    push(c, edx);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x12u);
    enter(c, esp, 0x4261A0u, 0x51D4A0u);  // NativeString_Concat
    edi = eax;
    edx = esp + 0x28;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x13u);
    if (zero) goto at51D4D6;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, 0x41DD40u, 0x51D4BBu);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D4D6;
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x2C);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0x51D4D3u);  // _memcpy
    esp += 0xCu;
at51D4D6:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x12u);
    if (zero) goto at51D4FA;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D4F3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D4FAu);  // SizedStoragePool_ReturnBlock
at51D4FA:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x11u);
    if (zero) goto at51D51E;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D517u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D51Eu);  // SizedStoragePool_ReturnBlock
at51D51E:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D53A;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x51D533u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D53Au);  // SizedStoragePool_ReturnBlock
at51D53A:
    ecx = memory<u32>(esi + 0x20);
    push(c, 0);
    eax = esp + 0x24;
    push(c, eax);
    enter(c, esp, 0xAA7E00u, 0x51D549u);  // GuiWidget_FindChildByName
    ebp = eax;
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x10) = ebp;
    if (!zero) goto at51D270;
at51D557:
    memory<u32>(esi + 0x4C) += 0xFFFFFFFFu;
    ebx = 0;
    push(c, ebx);
    push(c, 0x15u);
    ecx = esp + 0x28;
    enter(c, esp, 0x41DD40u, 0x51D569u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at51D584;
    ecx = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, 0xCEC820u);  // "1_sec_objective_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D581u);  // _memcpy
    esp += 0xCu;
at51D584:
    push(c, ebx);
    push(c, 0xBu);
    ecx = esp + 0x30;
    enter(c, esp, 0x41DD40u, 0x51D590u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at51D5AB;
    edx = memory<u32>(esp + 0x28);
    push(c, edx);
    push(c, 0xCEC814u);  // "1_sec_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D5A8u);  // _memcpy
    esp += 0xCu;
at51D5AB:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebx);
    eax = esp + 0x24;
    push(c, eax);
    memory<u32>(esi + 0x50) = 1;
    enter(c, esp, 0xAA7E00u, 0x51D5C0u);  // GuiWidget_FindChildByName
    edi = eax;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = edi;
    if (zero) goto at51D8BF;
at51D5CE:
    push(c, 1);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, 0xAA7E00u, 0x51D5DDu);  // GuiWidget_FindChildByName
    edx = memory<u32>(edi);
    ebp = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    memory<u32>(esp + 0x1C) = ebp;
    enter(c, esp, eax, 0x51D5EEu);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, 0x51D5FAu);
    eax = memory<u32>(esi + 0x30);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = esi + 0x2C;
    if (!zero) goto at51D608;
    edx = 0;
    goto at51D610;
at51D608:
    edx = memory<u32>(ebx + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at51D610:
    if (eax == 0) goto at51D62D;
    ecx = memory<u32>(ebx + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at51D62D;
    eax = memory<u32>(ebx + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(ebx + 8) = eax;
    goto at51D64C;
at51D62D:
    edi = memory<u32>(ebx + 8);
    if (eax <= edi) goto at51D639;
    enter(c, esp, 0xBF6713u, 0x51D639u);  // LIBCRT_unmatched_00bf6713
at51D639:
    ecx = esp + 0x10;
    push(c, ecx);
    push(c, edi);
    push(c, ebx);
    edx = esp + 0x74;
    push(c, edx);
    ecx = ebx;
    enter(c, esp, 0x51C5F0u, 0x51D64Cu);
at51D64C:
    edx = memory<u32>(esi + 0x40);
    { const u32 result = u32(edx); zero = result == 0; }
    ebx = esi + 0x3C;
    if (!zero) goto at51D65A;
    ecx = 0;
    goto at51D662;
at51D65A:
    ecx = memory<u32>(ebx + 8);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at51D662:
    if (edx == 0) goto at51D67F;
    eax = memory<u32>(ebx + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at51D67F;
    eax = memory<u32>(ebx + 8);
    memory<u32>(eax) = ebp;
    eax += 4;
    memory<u32>(ebx + 8) = eax;
    goto at51D69E;
at51D67F:
    edi = memory<u32>(ebx + 8);
    if (edx <= edi) goto at51D68B;
    enter(c, esp, 0xBF6713u, 0x51D68Bu);  // LIBCRT_unmatched_00bf6713
at51D68B:
    eax = esp + 0x18;
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x51C5F0u, 0x51D69Eu);
at51D69E:
    memory<u32>(esi + 0x50) += 1;
    push(c, 1);
    edi = 0;
    push(c, 0x14u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = edi;
    memory<u32>(esp + 0x44) = edi;
    enter(c, esp, 0x41DD40u, 0x51D6B9u);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x38);
    if (zero) goto at51D6D7;
    edx = ebx + 1;
    push(c, edx);
    push(c, 0xCEC7FCu);  // "_sec_objective_Group"
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x51D6D4u);  // _memcpy
    esp += 0xCu;
at51D6D7:
    eax = memory<u32>(esi + 0x50);
    push(c, eax);
    ecx = esp + 0x54;
    memory<u8>(esp + 0x80) = u8(0x14u);
    enter(c, esp, 0x4260B0u, 0x51D6ECu);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x5C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x15u);
    enter(c, esp, 0x4261A0u, 0x51D705u);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x20;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x16u);
    if (zero) goto at51D73D;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, 0x41DD40u, 0x51D722u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D73D;
    ecx = memory<u32>(esp + 0x20);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x24);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D73Au);  // _memcpy
    esp += 0xCu;
at51D73D:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x15u);
    if (zero) goto at51D761;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D75Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D761u);  // SizedStoragePool_ReturnBlock
at51D761:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x14u);
    if (zero) goto at51D785;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D77Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D785u);  // SizedStoragePool_ReturnBlock
at51D785:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D7A1;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x51D79Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D7A1u);  // SizedStoragePool_ReturnBlock
at51D7A1:
    push(c, 1);
    edi = 0;
    push(c, 0xAu);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, 0x41DD40u, 0x51D7B8u);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x34);
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x30);
    if (zero) goto at51D7D6;
    ecx = ebx + 1;
    push(c, ecx);
    push(c, 0xCEC7F0u);  // "_sec_Group"
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x51D7D3u);  // _memcpy
    esp += 0xCu;
at51D7D6:
    edx = memory<u32>(esi + 0x4C);
    push(c, edx);
    ecx = esp + 0x44;
    memory<u8>(esp + 0x80) = u8(0x17u);
    enter(c, esp, 0x4260B0u, 0x51D7EBu);  // NativeString_FromInt
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x18u);
    enter(c, esp, 0x4261A0u, 0x51D804u);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x28;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x19u);
    if (zero) goto at51D83C;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, 0x41DD40u, 0x51D821u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D83C;
    ecx = memory<u32>(esp + 0x28);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x2C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D839u);  // _memcpy
    esp += 0xCu;
at51D83C:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x18u);
    if (zero) goto at51D860;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D859u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D860u);  // SizedStoragePool_ReturnBlock
at51D860:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x17u);
    if (zero) goto at51D884;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51D87Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D884u);  // SizedStoragePool_ReturnBlock
at51D884:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D8A0;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x51D899u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D8A0u);  // SizedStoragePool_ReturnBlock
at51D8A0:
    push(c, 0);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, 0xAA7E00u, 0x51D8AFu);  // GuiWidget_FindChildByName
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x10) = edi;
    if (!zero) goto at51D5CE;
    ebx = 0;
at51D8BF:
    ecx = memory<u32>(esi + 0x18);
    memory<u32>(esi + 0x50) += 0xFFFFFFFFu;
    enter(c, esp, 0xA9BEC0u, 0x51D8CBu);  // GuiListbox_ClearRows
    ecx = memory<u32>(esi + 0x18);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 1);
    enter(c, esp, eax, 0x51D8D7u);
    ebp = 0;
    if (s32(memory<u32>(esi + 0x4C)) <= s32(ebx)) goto at51DAF1;
at51D8E2:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, 0xAAB4C0u, 0x51D8EBu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xA9D750u, 0x51D8F8u);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, 0xCEC7DCu);  // "PRIMARY OBJECTIVE"
    ecx = edi;
    enter(c, esp, 0xABBE50u, 0x51D906u);  // GuiText_SetLocalisedCString
    if (ebp != ebx) goto at51D9EA;
    eax = memory<u32>(esi + 0x30);
    if (eax == ebx) goto at51D91F;
    ecx = memory<u32>(esi + 0x34);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at51D924;
at51D91F:
    enter(c, esp, 0xBF6713u, 0x51D924u);  // LIBCRT_unmatched_00bf6713
at51D924:
    edx = memory<u32>(esi + 0x30);
    fpu.push(1.0);
    eax = memory<u32>(edx);
    ecx = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x51D939u);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    enter(c, esp, 0x41DD40u, 0x51D94Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebx) goto at51D96C;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEC778u);  // "Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51D969u);  // _memcpy
    esp += 0xCu;
at51D96C:
    eax = memory<u32>(esi + 0x30);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x1Au);
    if (zero) goto at51D982;
    edx = memory<u32>(esi + 0x34);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at51D987;
at51D982:
    enter(c, esp, 0xBF6713u, 0x51D987u);  // LIBCRT_unmatched_00bf6713
at51D987:
    eax = memory<u32>(esi + 0x30);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(eax);
    enter(c, esp, 0xAAA2B0u, 0x51D996u);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x51D9A1u);
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D9C5;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51D9BEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51D9C5u);  // SizedStoragePool_ReturnBlock
at51D9C5:
    eax = memory<u32>(esi + 0x40);
    if (eax == ebx) goto at51D9D6;
    ecx = memory<u32>(esi + 0x44);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at51D9DB;
at51D9D6:
    enter(c, esp, 0xBF6713u, 0x51D9DBu);  // LIBCRT_unmatched_00bf6713
at51D9DB:
    edx = memory<u32>(esi + 0x40);
    fpu.push(1.0);
    eax = memory<u32>(edx);
    ecx = memory<u32>(eax + 0x4C);
    goto at51DADA;
at51D9EA:
    ecx = memory<u32>(esi + 0x30);
    if (ecx == ebx) goto at51D9FD;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at51DA02;
at51D9FD:
    enter(c, esp, 0xBF6713u, 0x51DA02u);  // LIBCRT_unmatched_00bf6713
at51DA02:
    ecx = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(0xCE3800u));
    edi = ebp * 4;
    edx = memory<u32>(edi + ecx);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x51DA23u);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, 0x41DD40u, 0x51DA38u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at51DA56;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEC778u);  // "Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51DA53u);  // _memcpy
    esp += 0xCu;
at51DA56:
    ecx = memory<u32>(esi + 0x30);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x1Bu);
    if (zero) goto at51DA6E;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at51DA73;
at51DA6E:
    enter(c, esp, 0xBF6713u, 0x51DA73u);  // LIBCRT_unmatched_00bf6713
at51DA73:
    eax = memory<u32>(esi + 0x30);
    ecx = memory<u32>(eax + edi);
    eax += edi;
    edx = esp + 0x30;
    push(c, edx);
    enter(c, esp, 0xAAA2B0u, 0x51DA85u);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x51DA8Fu);
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51DAB3;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51DAACu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51DAB3u);  // SizedStoragePool_ReturnBlock
at51DAB3:
    ecx = memory<u32>(esi + 0x40);
    if (ecx == ebx) goto at51DAC6;
    eax = memory<u32>(esi + 0x44);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at51DACB;
at51DAC6:
    enter(c, esp, 0xBF6713u, 0x51DACBu);  // LIBCRT_unmatched_00bf6713
at51DACB:
    ecx = memory<u32>(esi + 0x40);
    fpu.push(memory<float>(0xCE3800u));
    edx = memory<u32>(ecx + edi);
    ecx = memory<u32>(edx + 0x4C);
at51DADA:
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x51DAE5u);  // SceneNode_SetVisibilityFactor
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x4C))) goto at51D8E2;
at51DAF1:
    ebp = 0;
    if (s32(memory<u32>(esi + 0x50)) <= s32(ebx)) goto at51DC33;
    esp = esp;
at51DB00:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, 0xAAB4C0u, 0x51DB09u);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xA9D750u, 0x51DB16u);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, 0xCEC7C8u);  // "SECONDARY OBJECTIVE"
    ecx = edi;
    enter(c, esp, 0xABBE50u, 0x51DB24u);  // GuiText_SetLocalisedCString
    edi = memory<u32>(esi + 0x4C);
    ecx = memory<u32>(esi + 0x30);
    edi += ebp;
    if (ecx == ebx) goto at51DB3C;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at51DB41;
at51DB3C:
    enter(c, esp, 0xBF6713u, 0x51DB41u);  // LIBCRT_unmatched_00bf6713
at51DB41:
    eax = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(0xCE3800u));
    ecx = memory<u32>(eax + edi * 4);
    ecx = memory<u32>(ecx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x51DB5Bu);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, 0x41DD40u, 0x51DB70u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at51DB8E;
    edx = memory<u32>(esp + 0x30);
    edx += 1;
    push(c, edx);
    push(c, 0xCEC778u);  // "Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x51DB8Bu);  // _memcpy
    esp += 0xCu;
at51DB8E:
    edi = memory<u32>(esi + 0x4C);
    ecx = memory<u32>(esi + 0x30);
    edi += ebp;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x1Cu);
    if (zero) goto at51DBAB;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at51DBB0;
at51DBAB:
    enter(c, esp, 0xBF6713u, 0x51DBB0u);  // LIBCRT_unmatched_00bf6713
at51DBB0:
    eax = memory<u32>(esi + 0x30);
    ecx = esp + 0x30;
    eax = eax + edi * 4;
    push(c, ecx);
    ecx = memory<u32>(eax);
    enter(c, esp, 0xAAA2B0u, 0x51DBC2u);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x51DBCCu);
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51DBF0;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51DBE9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51DBF0u);  // SizedStoragePool_ReturnBlock
at51DBF0:
    edi = memory<u32>(esi + 0x4C);
    ecx = memory<u32>(esi + 0x40);
    edi += ebp;
    if (ecx == ebx) goto at51DC08;
    eax = memory<u32>(esi + 0x44);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at51DC0D;
at51DC08:
    enter(c, esp, 0xBF6713u, 0x51DC0Du);  // LIBCRT_unmatched_00bf6713
at51DC0D:
    ecx = memory<u32>(esi + 0x40);
    fpu.push(memory<float>(0xCE3800u));
    edx = memory<u32>(ecx + edi * 4);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB6DA70u, 0x51DC27u);  // SceneNode_SetVisibilityFactor
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x50))) goto at51DB00;
at51DC33:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, 0xAAB4C0u, 0x51DC3Cu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xA9D750u, 0x51DC49u);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, 0xCEC7C0u);  // "BACK"
    ecx = edi;
    enter(c, esp, 0xABBE50u, 0x51DC57u);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x18);
    push(c, 1);
    enter(c, esp, 0xA9CC50u, 0x51DC61u);  // GuiListbox_ScrollBy
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    enter(c, esp, 0xA9C7C0u, 0x51DC6Au);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x18);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x80);
    push(c, 1);
    enter(c, esp, edx, 0x51DC79u);
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xCu);
    if (zero) goto at51DC9D;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x51DC96u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51DC9Du);  // SizedStoragePool_ReturnBlock
at51DC9D:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = 0xFFFFFFFFu;
    if (zero) goto at51DCC4;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x51DCBDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x51DCC4u);  // SizedStoragePool_ReturnBlock
at51DCC4:
    ecx = memory<u32>(esp + 0x74);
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
    {0x51354D, "auto_mixed", "sub_51354D", enter_51354D},
    {0x51CDE0, "auto_mixed", "BriefingScreen_Enter", enter_51CDE0},
};
const bool installed = install(rows);
}  // namespace
}
