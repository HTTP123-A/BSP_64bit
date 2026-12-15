// xmenu5bb130b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5bb130b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5bb130b {
namespace {
// 5BB130
// to be polished: plain form, because: plain form asked for
void enter_5BB130(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC72578u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x53Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    enter(c, esp, 0x4F71D0u, 0x5BB15Cu);  // FrontEndScreen_Register
    push(c, 1);
    esi = 0;
    push(c, 0xCu);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = esi;
    memory<u32>(esp + 0x34) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB173u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == esi) goto at5BB191;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF113Cu);  // "GUI_blackout"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB18Eu);  // _memcpy
    esp += 0xCu;
at5BB191:
    memory<u32>(esp + 0x554) = esi;
    enter(c, esp, 0x4C12B0u, 0x5BB19Du);  // GuiManager_GetOrCreate
    push(c, esi);
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xAA5840u, 0x5BB1ACu);  // GuiManager_LoadPage
    memory<u32>(ebp + 0x20) = eax;
    eax = memory<u32>(esp + 0x2C);
    ebx |= 0xFFFFFFFFu;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB1D8;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB1D1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB1D8u);  // SizedStoragePool_ReturnBlock
at5BB1D8:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = esi;
    memory<u32>(esp + 0x34) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB1EDu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == esi) goto at5BB20B;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF112Cu);  // "Warnings_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB208u);  // _memcpy
    esp += 0xCu;
at5BB20B:
    ecx = memory<u32>(ebp + 0x20);
    push(c, 1);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x55C) = 1;
    enter(c, esp, 0xAA7E00u, 0x5BB225u);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB24D;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB246u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB24Du);  // SizedStoragePool_ReturnBlock
at5BB24D:
    push(c, 1);
    push(c, 0x18u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB262u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == esi) goto at5BB280;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF1110u);  // "MessageBoxTemplate_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB27Du);  // _memcpy
    esp += 0xCu;
at5BB280:
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x55C) = 2;
    enter(c, esp, 0xAA7E00u, 0x5BB299u);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0x2C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB2C2;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB2BBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB2C2u);  // SizedStoragePool_ReturnBlock
at5BB2C2:
    ecx = ebp + 8;
    enter(c, esp, 0x7026F0u, 0x5BB2CAu);  // VoiceSlot_Stop
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x1C;
    memory<u8>(ebp + 0x60) = u8(0);
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB2E3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == esi) goto at5BB301;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF1100u);  // "GUI_subtitle"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB2FEu);  // _memcpy
    esp += 0xCu;
at5BB301:
    memory<u32>(esp + 0x554) = 3;
    enter(c, esp, 0x4C12B0u, 0x5BB311u);  // GuiManager_GetOrCreate
    push(c, esi);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xAA5840u, 0x5BB320u);  // GuiManager_LoadPage
    memory<u32>(ebp + 0x28) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB349;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB342u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB349u);  // SizedStoragePool_ReturnBlock
at5BB349:
    push(c, 1);
    push(c, 0x12u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB35Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == esi) goto at5BB37C;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF10ECu);  // "textbox_main_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB379u);  // _memcpy
    esp += 0xCu;
at5BB37C:
    ecx = memory<u32>(ebp + 0x28);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x55C) = 4;
    enter(c, esp, 0xAA7E00u, 0x5BB396u);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0x30) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB3BF;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB3B8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB3BFu);  // SizedStoragePool_ReturnBlock
at5BB3BF:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB3D4u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == esi) goto at5BB3F2;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF10D8u);  // "textbox_main_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB3EFu);  // _memcpy
    esp += 0xCu;
at5BB3F2:
    ecx = memory<u32>(ebp + 0x30);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x55C) = 5;
    enter(c, esp, 0xAA7E00u, 0x5BB40Cu);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0x34) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB435;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB42Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB435u);  // SizedStoragePool_ReturnBlock
at5BB435:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB44Au);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == esi) goto at5BB468;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF10D8u);  // "textbox_main_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB465u);  // _memcpy
    esp += 0xCu;
at5BB468:
    ecx = memory<u32>(ebp + 0x30);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x55C) = 6;
    enter(c, esp, 0xAA7E00u, 0x5BB482u);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0x38) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB4AB;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB4A4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB4ABu);  // SizedStoragePool_ReturnBlock
at5BB4AB:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB4C0u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == esi) goto at5BB4DE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF10C0u);  // "textbox_main_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB4DBu);  // _memcpy
    esp += 0xCu;
at5BB4DE:
    ecx = memory<u32>(ebp + 0x30);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x55C) = 7;
    enter(c, esp, 0xAA7E00u, 0x5BB4F8u);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0x3C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB521;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB51Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB521u);  // SizedStoragePool_ReturnBlock
at5BB521:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x41DD40u, 0x5BB536u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == esi) goto at5BB554;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF10ACu);  // "textbox_main_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB551u);  // _memcpy
    esp += 0xCu;
at5BB554:
    ecx = memory<u32>(ebp + 0x30);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x55C) = 8;
    enter(c, esp, 0xAA7E00u, 0x5BB56Eu);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0x40) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB597;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB590u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB597u);  // SizedStoragePool_ReturnBlock
at5BB597:
    ecx = memory<u32>(ebp + 0x34);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x54);
    edx = esp + 0x14;
    push(c, edx);
    enter(c, esp, eax, 0x5BB5A6u);
    ecx = memory<u32>(eax);
    memory<u32>(ebp + 0x44) = ecx;
    edx = memory<u32>(eax + 4);
    memory<u32>(ebp + 0x48) = edx;
    ecx = memory<u32>(eax + 8);
    memory<u32>(ebp + 0x4C) = ecx;
    edx = memory<u32>(eax + 0xC);
    ebx = ebp + 0x90;
    memory<u32>(ebp + 0x50) = edx;
    esi = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= esi) goto at5BB5D0;
    enter(c, esp, 0xBF6713u, 0x5BB5D0u);  // LIBCRT_unmatched_00bf6713
at5BB5D0:
    edi = memory<u32>(ebx + 4);
    if (edi <= memory<u32>(ebx + 8)) goto at5BB5DD;
    enter(c, esp, 0xBF6713u, 0x5BB5DDu);  // LIBCRT_unmatched_00bf6713
at5BB5DD:
    push(c, esi);
    push(c, ebx);
    push(c, edi);
    push(c, ebx);
    eax = esp + 0x24;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x5B8E10u, 0x5BB5EDu);
    esp -= 0x34u;
    edi = esp;
    ecx = 0xDu;
    esi = esp + 0x80;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    push(c, 1);
    ecx = ebx;
    enter(c, esp, 0x5BA6D0u, 0x5BB609u);
    esi = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= esi) goto at5BB616;
    enter(c, esp, 0xBF6713u, 0x5BB616u);  // LIBCRT_unmatched_00bf6713
at5BB616:
    eax = esi - 0x34;
    { const u32 left = eax, right = memory<u32>(ebx + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x34) = esi;
    if (!carry && !zero) goto at5BB627;
    if (eax >= memory<u32>(ebx + 4)) goto at5BB62C;
at5BB627:
    enter(c, esp, 0xBF6713u, 0x5BB62Cu);  // LIBCRT_unmatched_00bf6713
at5BB62C:
    esi += 0xFFFFFFCCu;
    if (esi < memory<u32>(ebx + 8)) goto at5BB639;
    enter(c, esp, 0xBF6713u, 0x5BB639u);  // LIBCRT_unmatched_00bf6713
at5BB639:
    ecx = memory<u32>(ebp + 0x30);
    push(c, 1);
    memory<u32>(esi) = ecx;
    edi = 0;
    push(c, 0x15u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, 0x41DD40u, 0x5BB655u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at5BB673;
    edx = memory<u32>(esp + 0x14);
    edx += 1;
    push(c, edx);
    push(c, 0xCF10C0u);  // "textbox_main_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB670u);  // _memcpy
    esp += 0xCu;
at5BB673:
    ecx = memory<u32>(ebp + 0x30);
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    memory<u32>(esp + 0x55C) = 9;
    enter(c, esp, 0xAA7E00u, 0x5BB68Du);  // GuiWidget_FindChildByName
    memory<u32>(esi + 4) = eax;
    eax = memory<u32>(esp + 0x18);
    ebx |= 0xFFFFFFFFu;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB6B9;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB6B2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB6B9u);  // SizedStoragePool_ReturnBlock
at5BB6B9:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, 0x41DD40u, 0x5BB6CEu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at5BB6EC;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF10D8u);  // "textbox_main_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB6E9u);  // _memcpy
    esp += 0xCu;
at5BB6EC:
    ecx = memory<u32>(ebp + 0x30);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x55C) = 0xAu;
    enter(c, esp, 0xAA7E00u, 0x5BB706u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x554) = ebx;
    if (zero) goto at5BB72F;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB728u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB72Fu);  // SizedStoragePool_ReturnBlock
at5BB72F:
    eax = memory<u32>(ebp + 0x44);
    x0 = {};
    memory<u32>(esi + 0x10) = eax;
    ecx = memory<u32>(ebp + 0x48);
    memory<u32>(esi + 0x14) = ecx;
    edx = memory<u32>(ebp + 0x4C);
    memory<u32>(esi + 0x18) = edx;
    eax = memory<u32>(ebp + 0x50);
    ecx = esp + 0x80;
    memory<u32>(esi + 0x1C) = eax;
    memory<u32>(esi + 0xC) = x0.u[0];
    memory<u8>(esi + 0x20) = u8(1);
    memory<u32>(esi + 0x24) = edi;
    memory<u32>(esi + 0x28) = edi;
    memory<u32>(esi + 0x2C) = x0.u[0];
    memory<u32>(esi + 0x30) = ebx;
    enter(c, esp, 0xB66BD0u, 0x5BB76Du);  // LuaStateOwner_Construct
    ebx = 0xBu;
    push(c, 1);
    ecx = esp + 0x84;
    memory<u32>(esp + 0x558) = ebx;
    enter(c, esp, 0xB6A020u, 0x5BB787u);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x24u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, 0x41DD40u, 0x5BB79Cu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at5BB7BA;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE4B8Cu);  // "Scripts/datatables/DialogGlobals.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB7B7u);  // _memcpy
    esp += 0xCu;
at5BB7BA:
    push(c, edi);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x88;
    memory<u8>(esp + 0x55C) = u8(0xCu);
    enter(c, esp, 0xB69D40u, 0x5BB7D4u);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    if (zero) goto at5BB7FA;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5BB7F3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB7FAu);  // SizedStoragePool_ReturnBlock
at5BB7FA:
    eax = esp + 0x38;
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67980u, 0x5BB80Bu);  // LuaStateOwner_GetGlobals
    push(c, 0xCF109Cu);  // "DialogFadeTime"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x55C) = u8(0xDu);
    enter(c, esp, 0xB67800u, 0x5BB824u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x554) = u8(0xEu);
    enter(c, esp, 0xB66270u, 0x5BB833u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x78) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x554) = u8(0xDu);
    enter(c, esp, 0xB67700u, 0x5BB847u);  // LuaObject_Destruct
    ecx = esp + 0x38;
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x5BB857u);  // LuaObject_Destruct
    x0 = {};
    edx = esp + 0x14;
    esi |= 0xFFFFFFFFu;
    push(c, edx);
    ecx = esp + 0x84;
    memory<u32>(ebp + 0x88) = x0.u[0];
    memory<u32>(ebp + 0x84) = esi;
    enter(c, esp, 0xB67980u, 0x5BB87Cu);  // LuaStateOwner_GetGlobals
    push(c, 0xCF108Cu);  // "TempCharWait"
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x55C) = u8(0xFu);
    enter(c, esp, 0xB67800u, 0x5BB895u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x554) = u8(0x10u);
    enter(c, esp, 0xB66270u, 0x5BB8A4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x7C) = float(fpu.pop());
    ecx = esp + 0x38;
    memory<u8>(esp + 0x554) = u8(0xFu);
    enter(c, esp, 0xB67700u, 0x5BB8B8u);  // LuaObject_Destruct
    ecx = esp + 0x14;
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x5BB8C8u);  // LuaObject_Destruct
    edx = esp + 0x14;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67980u, 0x5BB8D9u);  // LuaStateOwner_GetGlobals
    push(c, 0xCF107Cu);  // "TempWaitBase"
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x55C) = u8(0x11u);
    enter(c, esp, 0xB67800u, 0x5BB8F2u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x554) = u8(0x12u);
    enter(c, esp, 0xB66270u, 0x5BB901u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x80) = float(fpu.pop());
    ecx = esp + 0x38;
    memory<u8>(esp + 0x554) = u8(0x11u);
    enter(c, esp, 0xB67700u, 0x5BB918u);  // LuaObject_Destruct
    ecx = esp + 0x14;
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x5BB928u);  // LuaObject_Destruct
    x0 = {};
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(ebp + 0x8C) = x0.u[0];
    memory<u32>(ebp + 0x70) = esi;
    memory<u32>(ebp + 0x74) = edi;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, 0x41DD40u, 0x5BB94Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at5BB96C;
    edx = memory<u32>(esp + 0x14);
    edx += 1;
    push(c, edx);
    push(c, 0xCF106Cu);  // "Blackout_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB969u);  // _memcpy
    esp += 0xCu;
at5BB96C:
    ecx = memory<u32>(ebp + 0x20);
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    memory<u8>(esp + 0x55C) = u8(0x13u);
    enter(c, esp, 0xAA7E00u, 0x5BB983u);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0xBC) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    if (zero) goto at5BB9AF;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BB9A8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BB9AFu);  // SizedStoragePool_ReturnBlock
at5BB9AF:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, 0x41DD40u, 0x5BB9C4u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at5BB9E2;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF105Cu);  // "GUI_narrative"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BB9DFu);  // _memcpy
    esp += 0xCu;
at5BB9E2:
    memory<u8>(esp + 0x554) = u8(0x14u);
    enter(c, esp, 0x4C12B0u, 0x5BB9EFu);  // GuiManager_GetOrCreate
    push(c, edi);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xAA5840u, 0x5BB9FEu);  // GuiManager_LoadPage
    memory<u32>(ebp + 0x24) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    if (zero) goto at5BBA27;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BBA20u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BBA27u);  // SizedStoragePool_ReturnBlock
at5BBA27:
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, 0x41DD40u, 0x5BBA3Cu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at5BBA5A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF1044u);  // "MissionInfoTitle_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BBA57u);  // _memcpy
    esp += 0xCu;
at5BBA5A:
    ecx = memory<u32>(ebp + 0x24);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u8>(esp + 0x55C) = u8(0x15u);
    enter(c, esp, 0xAA7E00u, 0x5BBA71u);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0xAC) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    if (zero) goto at5BBA9D;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BBA96u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BBA9Du);  // SizedStoragePool_ReturnBlock
at5BBA9D:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, 0x41DD40u, 0x5BBAB2u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at5BBAD0;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF1030u);  // "textbox_obj_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BBACDu);  // _memcpy
    esp += 0xCu;
at5BBAD0:
    ecx = memory<u32>(ebp + 0xAC);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u8>(esp + 0x55C) = u8(0x16u);
    enter(c, esp, 0xAA7E00u, 0x5BBAEAu);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0xB0) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    if (zero) goto at5BBB16;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BBB0Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BBB16u);  // SizedStoragePool_ReturnBlock
at5BBB16:
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, 0x41DD40u, 0x5BBB2Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == edi) goto at5BBB49;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF1018u);  // "textbox_obj_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5BBB46u);  // _memcpy
    esp += 0xCu;
at5BBB49:
    ecx = memory<u32>(ebp + 0xAC);
    push(c, 1);
    edx = esp + 0x34;
    push(c, edx);
    memory<u8>(esp + 0x55C) = u8(0x17u);
    enter(c, esp, 0xAA7E00u, 0x5BBB63u);  // GuiWidget_FindChildByName
    memory<u32>(ebp + 0xB4) = eax;
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x554) = u8(u8(ebx));
    if (zero) goto at5BBB8F;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5BBB88u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5BBB8Fu);  // SizedStoragePool_ReturnBlock
at5BBB8F:
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(ebp + 0xBC);
    memory<u32>(ebp + 0xD8) = x1.u[0];
    { const u32 bits = memory<u32>(0xCE3918u); x1 = {}; x1.u[0] = bits; }
    memory<u32>(ebp + 0xD4) = x0.u[0];
    memory<u32>(ebp + 0xDC) = x1.u[0];
    memory<u32>(ebp + 0xC8) = x0.u[0];
    memory<u32>(ebp + 0xC4) = x0.u[0];
    memory<u32>(ebp + 0xC0) = x0.u[0];
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x5BBBE0u);
    ecx = esp + 0x80;
    memory<u8>(ebp + 4) = u8(1);
    memory<u32>(esp + 0x554) = esi;
    enter(c, esp, 0xB669A0u, 0x5BBBF7u);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x54C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 5C49C0
// to be polished: plain form, because: plain form asked for
void enter_5C49C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = memory<u32>(ecx + 4);
    eax = memory<u32>(edx + 4);
    { const u8 left = memory<u8>(eax + 0x15), right = 0, result = u8(left - right); zero = result == 0; }
    word14 = ebx;
    ebx = arg1;
    word18 = esi;
    word1C = edi;
    if (!zero) goto at5C49EC;
    esi = memory<u32>(ebx);
at5C49D8:
    if (s32(memory<u32>(eax + 0xC)) >= s32(esi)) goto at5C49E2;
    eax = memory<u32>(eax + 8);
    goto at5C49E6;
at5C49E2:
    edx = eax;
    eax = memory<u32>(eax);
at5C49E6:
    if (memory<u8>(eax + 0x15) == 0) goto at5C49D8;
at5C49EC:
    { const u32 left = edx, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    edi = edx;
    esi = ecx;
    if (zero) goto at5C49FC;
    eax = memory<u32>(ebx);
    if (s32(eax) >= s32(memory<u32>(edx + 0xC))) goto at5C4A1D;
at5C49FC:
    edx = memory<u32>(ebx);
    eax = entry - 0x10;
    word20 = eax;
    word24 = edi;
    word10 = edx;
    word28 = esi;
    edx = entry - 8;
    word2C = edx;
    part<u8>(wordC, 0) = u8(0);
    enter(c, entry - 0x2C, 0x5C4800u, 0x5C4A18u);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
at5C4A1D:
    if (esi != 0) goto at5C4A26;
    enter(c, entry - 0x1C, 0xBF6713u, 0x5C4A26u);  // LIBCRT_unmatched_00bf6713
at5C4A26:
    if (edi != memory<u32>(esi + 4)) goto at5C4A30;
    enter(c, entry - 0x1C, 0xBF6713u, 0x5C4A30u);  // LIBCRT_unmatched_00bf6713
at5C4A30:
    eax = edi + 0x10;
    edi = word1C;
    esi = word18;
    ebx = word14;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x5BB130, "auto_menu", "HudNarrativeScreen_Register", enter_5BB130},
    {0x5C49C0, "auto_menu", "sub_5C49C0", enter_5C49C0},
};
const bool installed = install(rows);
}  // namespace
}
