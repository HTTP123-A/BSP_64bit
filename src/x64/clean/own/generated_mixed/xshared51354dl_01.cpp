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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_Enter + 0x907);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_Enter + 0x90E);  // SizedStoragePool_ReturnBlock
    goto at51380C;
at51354D:
    push(c, game::exe::var::text::FE_taclib_noseart_title);  // "FE.taclib_noseart_title"
    ecx = esp + 0x120;
    memory<u32>(esp + 0x28) = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x15);  // NativeString_Assign
    eax = esp + 0x11C;
    push(c, eax);
    push(c, ebp);
    edx = 0;
    ecx = edi;
    memory<u32>(esp + 0x1D4) = 0x2Fu;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::shared::fn_51354D + 0x32);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x120);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at5135AB;
    ecx = memory<u32>(esp + 0x11C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x57);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x5E);  // SizedStoragePool_ReturnBlock
at5135AB:
    push(c, game::exe::var::text::FE_taclib_noseart_help);  // "FE.taclib_noseart_help"
    ecx = esp + 0x130;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x6F);  // NativeString_Assign
    ecx = esp + 0x12C;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::helpBar);
    memory<u32>(esp + 0x1D0) = 0x30u;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::shared::fn_51354D + 0x8D);  // MainMenuCommandBar_SetHelpLine
    ecx = memory<u32>(esp + 0x130);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513606;
    eax = memory<u32>(esp + 0x12C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xB2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xB9);  // SizedStoragePool_ReturnBlock
at513606:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildNoseArtList, game::exe::fn::shared::fn_51354D + 0xC0);  // TacticalLibraryScreen_BuildNoseArtList
    push(c, game::exe::var::text::INFO_box_Group);  // "INFO_box_Group"
    ecx = esp + 0x140;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0xD1);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x4DC);
    push(c, 1);
    edx = esp + 0x140;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x31u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xF1);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0xFB);
    eax = memory<u32>(esp + 0x140);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = edi;
    if (zero) goto at513674;
    ecx = memory<u32>(esp + 0x13C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x120);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x127);  // SizedStoragePool_ReturnBlock
at513674:
    push(c, game::exe::var::text::globals_cancel);  // "globals.cancel"
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x135);  // NativeString_Assign
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x180;
    memory<u32>(esp + 0x1D0) = 0x32u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x151);  // NativeString_Assign
    push(c, game::exe::var::text::globals_navigate);  // "globals.navigate"
    ecx = esp + 0x170;
    memory<u8>(esp + 0x1D0) = u8(0x33u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x16A);  // NativeString_Assign
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x160;
    memory<u8>(esp + 0x1D0) = u8(0x34u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x183);  // NativeString_Assign
    setLow(ebx, 0x35u);
    push(c, game::exe::var::text::globals_select);  // "globals.select"
    ecx = esp + 0x150;
    memory<u8>(esp + 0x1D0) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x19D);  // NativeString_Assign
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    push(c, u32(-93));
    push(c, 1);
    edx = esp + 0x18C;
    push(c, edx);
    push(c, 0);
    push(c, 1);
    eax = esp + 0x188;
    push(c, eax);
    push(c, u32(-77));
    push(c, 1);
    ecx = esp + 0x184;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::helpBar);
    push(c, 0);
    push(c, 0);
    edx = esp + 0x180;
    push(c, edx);
    push(c, u32(-94));
    memory<u8>(esp + 0x208) = u8(0x36u);
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, game::exe::fn::shared::fn_51354D + 0x1E9);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x150);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1CC) = u8(u8(ebx));
    if (zero) goto at513762;
    ecx = memory<u32>(esp + 0x14C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x20E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x215);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x23B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x242);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x268);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x26F);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x295);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x29C);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0x2D7);
    ecx = memory<u32>(esi + 0x574);
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::shared::fn_51354D + 0x2E4);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esi + 0x578);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0x2F2);
    ecx = memory<u32>(esi + 0x578);
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::shared::fn_51354D + 0x2FF);  // GuiWidget_SetListenerFields
at51384C:
    edi = memory<u32>(esp + 0x24);
    if (edi == ebx) goto at5145E2;
    push(c, ebx);
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_51354D + 0x313);  // GuiWidget_CloneSubtree
    push(c, ebx);
    ecx = edi;
    memory<u32>(esi + 0x508) = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_51354D + 0x321);  // GuiWidget_CloneSubtree
    push(c, ebx);
    ecx = edi;
    memory<u32>(esi + 0x50C) = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_51354D + 0x32F);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x508);
    memory<u32>(esi + 0x510) = eax;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0x344);
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0x353);
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0x362);
    ecx = memory<u32>(esi + 0x508);
    eax = memory<u32>(ecx);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x388);
    ecx = memory<u32>(esi + 0x50C);
    edx = memory<u32>(ecx);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(edx + 0x48);
    eax = esp + 0x2C;
    push(c, eax);
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0x3AE);
    ecx = memory<u32>(esi + 0x510);
    eax = memory<u32>(ecx);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x3D4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEBE7C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x50C);
    memory<u32>(esi + 0x43C) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_51354D + 0x3EF);  // GuiWidget_GetLocalPosition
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
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::shared::fn_51354D + 0x422);  // GuiWidget_SetLocalX
    fpu.push(memory<float>(esi + 0x440));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::shared::fn_51354D + 0x437);  // GuiWidget_SetLocalX
    fpu.push(memory<float>(esi + 0x440));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x43C));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x510);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::shared::fn_51354D + 0x45A);  // GuiWidget_SetLocalX
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x46F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5139DA;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::pic_BG_Icon);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x48A);  // _memcpy
    esp += 0xCu;
at5139DA:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x37u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x4AA);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x4D2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x4D9);  // SizedStoragePool_ReturnBlock
at513A26:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x4EE);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513A59;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::pic_BG_Icon);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x509);  // _memcpy
    esp += 0xCu;
at513A59:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x38u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x529);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x54E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x555);  // SizedStoragePool_ReturnBlock
at513AA2:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x56A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513AD5;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::pic_BG_Icon);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x585);  // _memcpy
    esp += 0xCu;
at513AD5:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x39u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x5A5);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x5CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x5D1);  // SizedStoragePool_ReturnBlock
at513B1E:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x5E6);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513B51;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x601);  // _memcpy
    esp += 0xCu;
at513B51:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Au;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x621);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x646);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x64D);  // SizedStoragePool_ReturnBlock
at513B9A:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x662);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513BCD;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x67D);  // _memcpy
    esp += 0xCu;
at513BCD:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Bu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x69D);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x6C2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x6C9);  // SizedStoragePool_ReturnBlock
at513C16:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x6DE);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513C49;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x6F9);  // _memcpy
    esp += 0xCu;
at513C49:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Cu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x719);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x73E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x745);  // SizedStoragePool_ReturnBlock
at513C92:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x75A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513CC5;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG2_Icon);  // "icon_big_BG2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x775);  // _memcpy
    esp += 0xCu;
at513CC5:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Du;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x794);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x7B9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x7C0);  // SizedStoragePool_ReturnBlock
at513D0D:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x7D5);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513D40;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG2_Icon);  // "icon_big_BG2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x7F0);  // _memcpy
    esp += 0xCu;
at513D40:
    ecx = memory<u32>(esi + 0x50C);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Eu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x80F);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x834);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x83B);  // SizedStoragePool_ReturnBlock
at513D88:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x850);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513DBB;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG2_Icon);  // "icon_big_BG2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x86B);  // _memcpy
    esp += 0xCu;
at513DBB:
    ecx = memory<u32>(esi + 0x510);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x3Fu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x88A);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x8AF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x8B6);  // SizedStoragePool_ReturnBlock
at513E03:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x8CB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513E36;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x8E6);  // _memcpy
    esp += 0xCu;
at513E36:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x40u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x905);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x929);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x930);  // SizedStoragePool_ReturnBlock
at513E7D:
    if (edi == ebx) goto at514026;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x94D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513EB8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x968);  // _memcpy
    esp += 0xCu;
at513EB8:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x41u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x988);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x9AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x9B4);  // SizedStoragePool_ReturnBlock
at513F01:
    ecx = memory<u32>(esi + 0x5A0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0x9C3);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x9D8);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513F43;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x9F3);  // _memcpy
    esp += 0xCu;
at513F43:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x42u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xA13);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xA38);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xA3F);  // SizedStoragePool_ReturnBlock
at513F8C:
    ecx = memory<u32>(esi + 0x5A4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0xA4E);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xA63);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at513FCE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xA7E);  // _memcpy
    esp += 0xCu;
at513FCE:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x43u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xA9E);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xAC3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xACA);  // SizedStoragePool_ReturnBlock
at514017:
    ecx = memory<u32>(esi + 0x5A8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_51354D + 0xAD9);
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xB20);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51408B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::lock_Icon);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xB3B);  // _memcpy
    esp += 0xCu;
at51408B:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x44u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xB5B);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xB80);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xB87);  // SizedStoragePool_ReturnBlock
at5140D4:
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xB9C);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514107;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::lock_Icon);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xBB7);  // _memcpy
    esp += 0xCu;
at514107:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x45u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xBD7);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xBFC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xC03);  // SizedStoragePool_ReturnBlock
at514150:
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xC18);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514183;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::lock_Icon);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xC33);  // _memcpy
    esp += 0xCu;
at514183:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x46u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xC53);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xC93);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5141FE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::video_Movie);  // "video_Movie"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xCAE);  // _memcpy
    esp += 0xCu;
at5141FE:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x47u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xCCE);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xCF3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xCFA);  // SizedStoragePool_ReturnBlock
at514247:
    eax = memory<u32>(esi + 0x51C);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u8>(eax + 0xF4) = u8(0);
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xD1C);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514287;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::pic_BG_Icon);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xD37);  // _memcpy
    esp += 0xCu;
at514287:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x1D8) = 0x48u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xD58);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_51354D + 0xD5F);  // GuiWidget_CloneSubtree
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xD84);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xD8B);  // SizedStoragePool_ReturnBlock
at5142D8:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xDA0);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51430B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::video_Movie);  // "video_Movie"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xDBB);  // _memcpy
    esp += 0xCu;
at51430B:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x49u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xDDB);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xE00);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xE07);  // SizedStoragePool_ReturnBlock
at514354:
    eax = memory<u32>(esi + 0x520);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u8>(eax + 0xF4) = u8(0);
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xE29);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514394;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::pic_BG_Icon);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xE44);  // _memcpy
    esp += 0xCu;
at514394:
    ecx = memory<u32>(esi + 0x50C);
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x1D8) = 0x4Au;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xE65);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_51354D + 0xE6C);  // GuiWidget_CloneSubtree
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xE91);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xE98);  // SizedStoragePool_ReturnBlock
at5143E5:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xEAD);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514418;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::video_Movie);  // "video_Movie"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xEC8);  // _memcpy
    esp += 0xCu;
at514418:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x4Bu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xEE8);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xF0D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xF14);  // SizedStoragePool_ReturnBlock
at514461:
    eax = memory<u32>(esi + 0x524);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u8>(eax + 0xF4) = u8(0);
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0xF36);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5144A1;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::pic_BG_Icon);  // "pic_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0xF51);  // _memcpy
    esp += 0xCu;
at5144A1:
    ecx = memory<u32>(esi + 0x510);
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x1D8) = 0x4Cu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xF72);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_51354D + 0xF79);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x530) = eax;
    goto at5141A6;
at5144D1:
    if (eax != 3) goto at5145E2;
    push(c, game::exe::var::text::pic_Hide_Icon);  // "pic_Hide_Icon"
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0xF9B);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0x1D4) = 0x4Du;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0xFB8);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0xFE0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0xFE7);  // SizedStoragePool_ReturnBlock
at514534:
    push(c, game::exe::var::text::pic_Hide_Icon);  // "pic_Hide_Icon"
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0xFF5);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<u32>(esp + 0x1D4) = 0x4Eu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x1012);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x1037);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x103E);  // SizedStoragePool_ReturnBlock
at51458B:
    push(c, game::exe::var::text::pic_Hide_Icon);  // "pic_Hide_Icon"
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_51354D + 0x104C);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x4Fu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x1069);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x108E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x1095);  // SizedStoragePool_ReturnBlock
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
    default: x32::trap(c, game::exe::fn::shared::fn_51354D + 0x10A4); return;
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
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryScreen_ClearList, game::exe::fn::shared::fn_51354D + 0x1120);  // TacticalLibraryScreen_ClearList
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
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid, game::exe::fn::shared::fn_51354D + 0x1135);  // TacticalLibraryScreen_SelectOrderOfBattleSide
    eax = memory<u32>(esi + 0x94);
    if (eax != 8) goto at514696;
    ecx = esi;
    enter(c, esp, game::exe::fn::app::BSP_TacticalLibraryScreen_SelectInitialEntry, game::exe::fn::shared::fn_51354D + 0x1147);  // TacticalLibraryScreen_SelectInitialEntry
    goto at5146A4;
at514696:
    if (eax != 6) goto at5146A4;
    push(c, 1);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryScreen_SetMapsAvailable, game::exe::fn::shared::fn_51354D + 0x1157);  // TacticalLibraryScreen_SetMapsAvailable
at5146A4:
    if (memory<u32>(esi + 0x508) == ebx) goto at51470C;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x1174);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5146DF;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x118F);  // _memcpy
    esp += 0xCu;
at5146DF:
    ecx = memory<u32>(esi + 0x508);
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x50u;
    memory<u32>(esp + 0x40) = 1;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x11B6);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x11ED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x11F4);  // SizedStoragePool_ReturnBlock
at514741:
    if (memory<u8>(esp + 0x2B) == 0) goto at514BB1;
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x1214);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51477F;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x122F);  // _memcpy
    esp += 0xCu;
at51477F:
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x51u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x124F);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x1274);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x127B);  // SizedStoragePool_ReturnBlock
at5147C8:
    ecx = memory<u32>(esi + 0x5A0);
    edi = memory<u32>(ecx);
    edi += 0x58u;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_51354D + 0x128B);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x5A0);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x1296);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x12AB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514816;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x12C6);  // _memcpy
    esp += 0xCu;
at514816:
    ecx = memory<u32>(esi + 0x508);
    edx = esp + 0x17C;
    push(c, edx);
    push(c, ebx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x1D8) = 0x52u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x12ED);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_51354D + 0x12F4);  // GuiWidget_GetResolvedPosition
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_51354D + 0x133C);  // GuiWidget_SetResolvedPosition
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x135E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x1365);  // SizedStoragePool_ReturnBlock
at5148B2:
    ecx = memory<u32>(esi + 0x5A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x1374);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x1389);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5148F4;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x13A4);  // _memcpy
    esp += 0xCu;
at5148F4:
    ecx = memory<u32>(esi + 0x50C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x53u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x13C4);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x13E9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x13F0);  // SizedStoragePool_ReturnBlock
at51493D:
    ecx = memory<u32>(esi + 0x5A4);
    edi = memory<u32>(ecx);
    edi += 0x58u;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_51354D + 0x1400);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x5A4);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x140B);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x1420);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at51498B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x143B);  // _memcpy
    esp += 0xCu;
at51498B:
    ecx = memory<u32>(esi + 0x50C);
    edx = esp + 0x17C;
    push(c, edx);
    push(c, ebx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x1D8) = 0x54u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x1462);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_51354D + 0x1469);  // GuiWidget_GetResolvedPosition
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_51354D + 0x14B1);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514A24;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x14D0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x14D7);  // SizedStoragePool_ReturnBlock
at514A24:
    ecx = memory<u32>(esi + 0x5A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x14E6);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x14FB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at514A66;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x1516);  // _memcpy
    esp += 0xCu;
at514A66:
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1D4) = 0x55u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x1536);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x155B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x1562);  // SizedStoragePool_ReturnBlock
at514AAF:
    ecx = memory<u32>(esi + 0x5A8);
    edi = memory<u32>(ecx);
    edi += 0x58u;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_51354D + 0x1572);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x5A8);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x157D);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x64;
    memory<u32>(esp + 0x64) = ebx;
    memory<u32>(esp + 0x68) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_51354D + 0x1592);  // NativeString_Resize
    eax = memory<u32>(esp + 0x60);
    if (eax == ebx) goto at514AFD;
    ecx = memory<u32>(esp + 0x5C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_51354D + 0x15AD);  // _memcpy
    esp += 0xCu;
at514AFD:
    ecx = memory<u32>(esi + 0x510);
    edx = esp + 0x1B4;
    push(c, edx);
    push(c, ebx);
    eax = esp + 0x64;
    push(c, eax);
    memory<u32>(esp + 0x1D8) = 0x56u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_51354D + 0x15D4);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_51354D + 0x15DB);  // GuiWidget_GetResolvedPosition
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
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x1AC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x1B0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x1B4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_51354D + 0x162F);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x60);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1CC) = ebp;
    if (zero) goto at514BA2;
    ecx = memory<u32>(esp + 0x5C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_51354D + 0x164E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_51354D + 0x1655);  // SizedStoragePool_ReturnBlock
at514BA2:
    ecx = memory<u32>(esi + 0x5A8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_51354D + 0x1664);
at514BB1:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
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
    push(c, game::exe::fn::eh::BSP_BriefingScreen_Enter);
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
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_SetSelection, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2E);  // FrontEndFrame_SetSelection
    ecx = memory<u32>(esi + 0x14);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    ebp = 1;
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3E);
    ebx = 0;
    push(c, ebp);
    push(c, 8);
    ecx = esp + 0x20;
    memory<u32>(esi + 0x54) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x57);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at51CE54;
    ecx = memory<u32>(esp + 0x18);
    ecx += ebp;
    push(c, ecx);
    push(c, game::exe::var::text::BRIEFING);  // "BRIEFING"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x71);  // _memcpy
    esp += 0xCu;
at51CE54:
    ecx = esp + 0x18;
    memory<u32>(esp + 0x7C) = ebx;
    enter(c, esp, game::exe::fn::frontEndFrame::setTitle, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x81);  // FrontEndFrame_SetTitle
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA6);  // SizedStoragePool_ReturnBlock
at51CE86:
    edx = esi + 0xD8;
    push(c, edx);
    ecx = esi + 0x12C;
    enter(c, esp, game::exe::fn::other::STL_BriefingPageMap_Index_0051cc90, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB8);  // STL_BriefingPageMap_Index_0051cc90
    eax = memory<u32>(eax);
    memory<u32>(esi + 0x28) = eax;
    if (memory<u8>(game::exe::var::data::allLayersShowOnePage) != 0) goto at51D13E;
    push(c, game::exe::var::text::Duel_Group);  // "Duel_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD8);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x28);
    push(c, ebp);
    eax = esp + 0x3C;
    push(c, eax);
    memory<u32>(esp + 0x84) = ebp;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xED);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xF7);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CEF9;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x112);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x119);  // SizedStoragePool_ReturnBlock
at51CEF9:
    push(c, game::exe::var::text::Escort_Group);  // "Escort_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x127);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 2;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x140);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x14A);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CF4C;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x165);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x16C);  // SizedStoragePool_ReturnBlock
at51CF4C:
    push(c, game::exe::var::text::Siege_Group);  // "Siege_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x17A);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 3;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x193);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x19D);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CF9F;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1BF);  // SizedStoragePool_ReturnBlock
at51CF9F:
    push(c, game::exe::var::text::Competitive_Group);  // "Competitive_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1CD);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1E6);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1F0);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CFF2;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x20B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x212);  // SizedStoragePool_ReturnBlock
at51CFF2:
    push(c, game::exe::var::text::Island_Capture_Group);  // "Island_Capture_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x220);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 5;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x239);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x243);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51D045;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x25E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x265);  // SizedStoragePool_ReturnBlock
at51D045:
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x270);  // Game_GetEffectiveGameMode
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    ecx = esp + 0x38;
    if (!zero) goto at51D076;
    push(c, game::exe::var::text::Duel_Group);  // "Duel_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x283);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 6;
    push(c, ecx);
    goto at51D0B8;
at51D076:
    if (eax != 5) goto at51D098;
    push(c, game::exe::var::text::Escort_Group);  // "Escort_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2A5);  // NativeString_Assign
    push(c, ebp);
    edx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 7;
    push(c, edx);
    goto at51D0B8;
at51D098:
    if (eax != 6) goto at51D0E7;
    push(c, game::exe::var::text::Siege_Group);  // "Siege_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2C7);  // NativeString_Assign
    push(c, ebp);
    eax = esp + 0x3C;
    memory<u32>(esp + 0x80) = 8;
    push(c, eax);
at51D0B8:
    ecx = memory<u32>(esi + 0x28);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2E0);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x305);  // SizedStoragePool_ReturnBlock
    goto at51D141;
at51D0E7:
    if (eax != 7) goto at51D109;
    push(c, game::exe::var::text::Competitive_Group);  // "Competitive_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x316);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 9;
    push(c, ecx);
    goto at51D124;
at51D109:
    push(c, game::exe::var::text::Island_Capture_Group);  // "Island_Capture_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x333);  // NativeString_Assign
    push(c, ebp);
    edx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 0xAu;
    push(c, edx);
at51D124:
    ecx = memory<u32>(esi + 0x28);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x34C);  // GuiWidget_FindChildByName
    ecx = esp + 0x38;
    memory<u32>(esi + 0x20) = eax;
    memory<u32>(esp + 0x7C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x35C);  // NativeString_DestroyStorage
    goto at51D141;
at51D13E:
    memory<u32>(esi + 0x20) = eax;
at51D141:
    push(c, ebp);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x375);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at51D173;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::BG_01_Group);  // "BG_01_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x390);  // _memcpy
    esp += 0xCu;
at51D173:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebp);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x84) = 0xBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3AC);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3D1);  // SizedStoragePool_ReturnBlock
at51D1B1:
    ecx = memory<u32>(esi + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3DC);
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3E7);
    fpu.push(1.0);
    eax = memory<u32>(esi + 0x20);
    ecx = memory<u32>(eax + 0x4C);
    push(c, ebp);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3F9);  // SceneNode_SetVisibilityFactor
    push(c, ebp);
    push(c, 0x15u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x40D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at51D20B;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::n1_pri_objective_Group);  // "1_pri_objective_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x428);  // _memcpy
    esp += 0xCu;
at51D20B:
    push(c, ebp);
    push(c, 0xBu);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x84) = 0xCu;
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x44A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at51D248;
    edx = memory<u32>(esp + 0x28);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::n1_pri_Group);  // "1_pri_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x465);  // _memcpy
    esp += 0xCu;
at51D248:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebx);
    eax = esp + 0x24;
    push(c, eax);
    memory<u8>(esp + 0x84) = u8(0xDu);
    memory<u32>(esi + 0x4C) = ebp;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x481);  // GuiWidget_FindChildByName
    ebp = eax;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = ebp;
    if (zero) goto at51D557;
at51D270:
    push(c, 1);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x49F);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x4E1);  // LIBCRT_unmatched_00bf6713
at51D2C1:
    edx = esp + 0x10;
    push(c, edx);
    push(c, edi);
    ecx = esi + 0x2C;
    push(c, ecx);
    eax = esp + 0x6C;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x4F5);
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x531);  // LIBCRT_unmatched_00bf6713
at51D311:
    ecx = esp + 0x18;
    push(c, ecx);
    push(c, edi);
    ecx = esi + 0x3C;
    push(c, ecx);
    edx = esp + 0x74;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x545);
at51D325:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x551);
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x55C);
    memory<u32>(esi + 0x4C) += 1;
    push(c, 1);
    edi = 0;
    push(c, 0x14u);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x577);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x34);
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x30);
    if (zero) goto at51D375;
    eax = ebp + 1;
    push(c, eax);
    push(c, game::exe::var::text::pri_objective_Group);  // "_pri_objective_Group"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x592);  // _memcpy
    esp += 0xCu;
at51D375:
    ecx = memory<u32>(esi + 0x4C);
    push(c, ecx);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x80) = u8(0xEu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5AA);  // NativeString_FromInt
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5C3);  // NativeString_Concat
    edi = eax;
    edx = esp + 0x20;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x10u);
    if (zero) goto at51D3D9;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5DE);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D3D9;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x24);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5F6);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x616);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x61D);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x63A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x641);  // SizedStoragePool_ReturnBlock
at51D421:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D43D;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x656);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x65D);  // SizedStoragePool_ReturnBlock
at51D43D:
    eax = 0;
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x674);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = memory<u32>(esp + 0x38);
    if (zero) goto at51D472;
    eax = ebp + 1;
    push(c, eax);
    push(c, game::exe::var::text::pri_Group);  // "_pri_Group"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x68F);  // _memcpy
    esp += 0xCu;
at51D472:
    ecx = memory<u32>(esi + 0x4C);
    push(c, ecx);
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x80) = u8(0x11u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6A7);  // NativeString_FromInt
    edx = esp + 0x38;
    push(c, edx);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x12u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6C0);  // NativeString_Concat
    edi = eax;
    edx = esp + 0x28;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x13u);
    if (zero) goto at51D4D6;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6DB);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D4D6;
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x2C);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6F3);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x713);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x71A);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x737);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x73E);  // SizedStoragePool_ReturnBlock
at51D51E:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D53A;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x753);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x75A);  // SizedStoragePool_ReturnBlock
at51D53A:
    ecx = memory<u32>(esi + 0x20);
    push(c, 0);
    eax = esp + 0x24;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x769);  // GuiWidget_FindChildByName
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x789);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at51D584;
    ecx = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, game::exe::var::text::n1_sec_objective_Group);  // "1_sec_objective_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7A1);  // _memcpy
    esp += 0xCu;
at51D584:
    push(c, ebx);
    push(c, 0xBu);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7B0);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at51D5AB;
    edx = memory<u32>(esp + 0x28);
    push(c, edx);
    push(c, game::exe::var::text::n1_sec_Group);  // "1_sec_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7C8);  // _memcpy
    esp += 0xCu;
at51D5AB:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebx);
    eax = esp + 0x24;
    push(c, eax);
    memory<u32>(esi + 0x50) = 1;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7E0);  // GuiWidget_FindChildByName
    edi = eax;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = edi;
    if (zero) goto at51D8BF;
at51D5CE:
    push(c, 1);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7FD);  // GuiWidget_FindChildByName
    edx = memory<u32>(edi);
    ebp = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    memory<u32>(esp + 0x1C) = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x80E);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x81A);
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x859);  // LIBCRT_unmatched_00bf6713
at51D639:
    ecx = esp + 0x10;
    push(c, ecx);
    push(c, edi);
    push(c, ebx);
    edx = esp + 0x74;
    push(c, edx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x86C);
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8AB);  // LIBCRT_unmatched_00bf6713
at51D68B:
    eax = esp + 0x18;
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8BE);
at51D69E:
    memory<u32>(esi + 0x50) += 1;
    push(c, 1);
    edi = 0;
    push(c, 0x14u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = edi;
    memory<u32>(esp + 0x44) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8D9);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x38);
    if (zero) goto at51D6D7;
    edx = ebx + 1;
    push(c, edx);
    push(c, game::exe::var::text::sec_objective_Group);  // "_sec_objective_Group"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8F4);  // _memcpy
    esp += 0xCu;
at51D6D7:
    eax = memory<u32>(esi + 0x50);
    push(c, eax);
    ecx = esp + 0x54;
    memory<u8>(esp + 0x80) = u8(0x14u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x90C);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x5C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x15u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x925);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x20;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x16u);
    if (zero) goto at51D73D;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x942);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D73D;
    ecx = memory<u32>(esp + 0x20);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x24);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x95A);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x97A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x981);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x99E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9A5);  // SizedStoragePool_ReturnBlock
at51D785:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D7A1;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9BA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9C1);  // SizedStoragePool_ReturnBlock
at51D7A1:
    push(c, 1);
    edi = 0;
    push(c, 0xAu);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9D8);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x34);
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x30);
    if (zero) goto at51D7D6;
    ecx = ebx + 1;
    push(c, ecx);
    push(c, game::exe::var::text::sec_Group);  // "_sec_Group"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9F3);  // _memcpy
    esp += 0xCu;
at51D7D6:
    edx = memory<u32>(esi + 0x4C);
    push(c, edx);
    ecx = esp + 0x44;
    memory<u8>(esp + 0x80) = u8(0x17u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA0B);  // NativeString_FromInt
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x18u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA24);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x28;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x19u);
    if (zero) goto at51D83C;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA41);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D83C;
    ecx = memory<u32>(esp + 0x28);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x2C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA59);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA79);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA80);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA9D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAA4);  // SizedStoragePool_ReturnBlock
at51D884:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D8A0;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAB9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAC0);  // SizedStoragePool_ReturnBlock
at51D8A0:
    push(c, 0);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xACF);  // GuiWidget_FindChildByName
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x10) = edi;
    if (!zero) goto at51D5CE;
    ebx = 0;
at51D8BF:
    ecx = memory<u32>(esi + 0x18);
    memory<u32>(esi + 0x50) += 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_ClearRows, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAEB);  // GuiListbox_ClearRows
    ecx = memory<u32>(esi + 0x18);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAF7);
    ebp = 0;
    if (s32(memory<u32>(esi + 0x4C)) <= s32(ebx)) goto at51DAF1;
at51D8E2:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB0B);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB18);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, game::exe::var::text::PRIMARY_OBJECTIVE);  // "PRIMARY OBJECTIVE"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB26);  // GuiText_SetLocalisedCString
    if (ebp != ebx) goto at51D9EA;
    eax = memory<u32>(esi + 0x30);
    if (eax == ebx) goto at51D91F;
    ecx = memory<u32>(esi + 0x34);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at51D924;
at51D91F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB44);  // LIBCRT_unmatched_00bf6713
at51D924:
    edx = memory<u32>(esi + 0x30);
    fpu.push(1.0);
    eax = memory<u32>(edx);
    ecx = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB59);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB6E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebx) goto at51D96C;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Text);  // "Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB89);  // _memcpy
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBA7);  // LIBCRT_unmatched_00bf6713
at51D987:
    eax = memory<u32>(esi + 0x30);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBB6);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBC1);
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D9C5;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBDE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBE5);  // SizedStoragePool_ReturnBlock
at51D9C5:
    eax = memory<u32>(esi + 0x40);
    if (eax == ebx) goto at51D9D6;
    ecx = memory<u32>(esi + 0x44);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at51D9DB;
at51D9D6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBFB);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC22);  // LIBCRT_unmatched_00bf6713
at51DA02:
    ecx = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    edi = ebp * 4;
    edx = memory<u32>(edi + ecx);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC43);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC58);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at51DA56;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Text);  // "Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC73);  // _memcpy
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC93);  // LIBCRT_unmatched_00bf6713
at51DA73:
    eax = memory<u32>(esi + 0x30);
    ecx = memory<u32>(eax + edi);
    eax += edi;
    edx = esp + 0x30;
    push(c, edx);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCA5);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCAF);
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51DAB3;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCCC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCD3);  // SizedStoragePool_ReturnBlock
at51DAB3:
    ecx = memory<u32>(esi + 0x40);
    if (ecx == ebx) goto at51DAC6;
    eax = memory<u32>(esi + 0x44);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at51DACB;
at51DAC6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCEB);  // LIBCRT_unmatched_00bf6713
at51DACB:
    ecx = memory<u32>(esi + 0x40);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    edx = memory<u32>(ecx + edi);
    ecx = memory<u32>(edx + 0x4C);
at51DADA:
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD05);  // SceneNode_SetVisibilityFactor
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x4C))) goto at51D8E2;
at51DAF1:
    ebp = 0;
    if (s32(memory<u32>(esi + 0x50)) <= s32(ebx)) goto at51DC33;
    esp = esp;
at51DB00:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD29);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD36);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, game::exe::var::text::SECONDARY_OBJECTIVE);  // "SECONDARY OBJECTIVE"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD44);  // GuiText_SetLocalisedCString
    edi = memory<u32>(esi + 0x4C);
    ecx = memory<u32>(esi + 0x30);
    edi += ebp;
    if (ecx == ebx) goto at51DB3C;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at51DB41;
at51DB3C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD61);  // LIBCRT_unmatched_00bf6713
at51DB41:
    eax = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    ecx = memory<u32>(eax + edi * 4);
    ecx = memory<u32>(ecx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD7B);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD90);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at51DB8E;
    edx = memory<u32>(esp + 0x30);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Text);  // "Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDAB);  // _memcpy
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDD0);  // LIBCRT_unmatched_00bf6713
at51DBB0:
    eax = memory<u32>(esi + 0x30);
    ecx = esp + 0x30;
    eax = eax + edi * 4;
    push(c, ecx);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDE2);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDEC);
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51DBF0;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE09);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE10);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE2D);  // LIBCRT_unmatched_00bf6713
at51DC0D:
    ecx = memory<u32>(esi + 0x40);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    edx = memory<u32>(ecx + edi * 4);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE47);  // SceneNode_SetVisibilityFactor
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x50))) goto at51DB00;
at51DC33:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE5C);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE69);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, game::exe::var::text::BACK);  // "BACK"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE77);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x18);
    push(c, 1);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_ScrollBy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE81);  // GuiListbox_ScrollBy
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    enter(c, esp, game::exe::fn::listbox::selectRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE8A);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x18);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x80);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE99);
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xCu);
    if (zero) goto at51DC9D;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEB6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEBD);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEDD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEE4);  // SizedStoragePool_ReturnBlock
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
    {s32(game::exe::fn::shared::fn_51354D), "auto_mixed", "sub_51354D", enter_51354D},
    {s32(game::exe::fn::other::BSP_BriefingScreen_Enter), "auto_mixed", "BriefingScreen_Enter", enter_51CDE0},
};
const bool installed = install(rows);
}  // namespace
}
