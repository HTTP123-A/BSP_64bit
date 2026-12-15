// xnetwork5e3580f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5e3580f_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5e3580f {
namespace {
// 5E3580
// to be polished: plain form, because: plain form asked for
void enter_5E3580(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, 0xC74FFBu);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x94u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebp = 0;
    { const u8 result = u8(memory<u8>(esi + 0x10) & 1); zero = result == 0; }
    push(c, edi);
    if (zero) goto at5E35C6;
    ecx = memory<u32>(esi + 0x94);
    push(c, ebp);
    enter(c, esp, 0xA9AC40u, 0x5E35BBu);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x94);
    enter(c, esp, 0xA9BEC0u, 0x5E35C6u);  // GuiListbox_ClearRows
at5E35C6:
    ecx = memory<u32>(esi + 0x228);
    push(c, ebp);
    enter(c, esp, 0xA9AC40u, 0x5E35D2u);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x228);
    enter(c, esp, 0xA9BEC0u, 0x5E35DDu);  // GuiListbox_ClearRows
    ecx = esi;
    enter(c, esp, 0x5D8A70u, 0x5E35E4u);  // MultiGameLobbyScreen_DeleteRowObjects
    x0 = {};
    ecx = memory<u32>(esi + 0x218);
    eax = esp + 0x94;
    push(c, eax);
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, 0xAA6750u, 0x5E3600u);  // GuiWidget_GetResolvedPosition
    x0 = {};
    ecx = memory<u32>(esi + 0x21C);
    memory<u32>(esp + 0x44) = x0.u[0];
    enter(c, esp, 0xAB6BD0u, 0x5E3614u);  // TextContext_GetNormalizedTextHeight
    memory<float>(esp + 0x14) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x218);
    enter(c, esp, 0xAB6BD0u, 0x5E3623u);  // TextContext_GetNormalizedTextHeight
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    eax = esp + 0x14;
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E363D;
    eax = esp + 0x34;
at5E363D:
    fpu.push(memory<float>(eax));
    edi = memory<u32>(0xE188A8u);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCF2510u));
    ebx |= 0xFFFFFFFFu;
    { const u32 left = memory<u32>(edi + 0x5FC), right = ebp, result = u32(left - right); zero = result == 0; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (zero) goto at5E368A;
    ecx = memory<u32>(edi + 0x5FC);
    edx = memory<u32>(ecx + 0x1098);
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x5D5930u, 0x5E366Eu);  // MultiGameLobbyScreen_FindSettingRow
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x34) = eax;
    if (zero) goto at5E3690;
    ecx = esi;
    enter(c, esp, 0x5D8B80u, 0x5E367Du);  // LobbyLayout_RefreshSelection
    if (memory<u32>(eax) != ebp) goto at5E36D5;
    ecx = esi;
    enter(c, esp, 0x5D8FC0u, 0x5E3688u);  // LobbyLayout_SelectDefault
    goto at5E36D5;
at5E368A:
    memory<u32>(esp + 0x34) = ebp;
    goto at5E3696;
at5E3690:
    edi = memory<u32>(0xE188A8u);
at5E3696:
    push(c, ebp);
    edi += 0x600u;
    push(c, ebp);
    ecx = edi;
    enter(c, esp, 0x41DD40u, 0x5E36A5u);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == ebp) goto at5E36BD;
    edi = memory<u32>(edi);
    push(c, edi);
    push(c, 0xCE3A0Cu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E36BAu);  // _memcpy
    esp += 0xCu;
at5E36BD:
    memory<u32>(esi + 0x2FC) = ebx;
    memory<u32>(esi + 0x2F8) = ebx;
    memory<u32>(esi + 0x2F4) = ebx;
    memory<u32>(esi + 0x2F0) = ebx;
at5E36D5:
    ebx = 0;
    memory<u32>(esp + 0x14) = ebx;
    goto at5E36E0;
at5E36E0:
    if (ebx != 0xDu) goto at5E36F0;
    if (s32(memory<u32>(esp + 0x34)) < 2) goto at5E3B7B;
at5E36F0:
    if ((memory<u8>(esi + 0x10) & 1) == 0) goto at5E375A;
    if (ebx != 1) goto at5E375A;
    if (memory<u32>(esi + 0x20C) == ebp) goto at5E375A;
    edx = ebx;
    ecx = esp + 0x8C;
    enter(c, esp, 0x5E2320u, 0x5E3711u);  // LobbySettings_FormatOptionLabel
    ecx = memory<u32>(esi + 0x20C);
    push(c, ebx);
    eax = esp + 0x90;
    push(c, eax);
    memory<u32>(esp + 0xB4) = ebp;
    enter(c, esp, 0xABAED0u, 0x5E372Cu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x90);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xAC) = 0xFFFFFFFFu;
    if (zero) goto at5E375A;
    ecx = memory<u32>(esp + 0x8C);
    push(c, ebx);
    ecx += ebx;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E3753u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E375Au);  // SizedStoragePool_ReturnBlock
at5E375A:
    ecx = ebx;
    enter(c, esp, 0x5D5500u, 0x5E3761u);  // LobbySettings_MenuRowForSlot
    if (s32(eax) < 0) goto at5E3B7B;
    if ((memory<u8>(esi + 0x10) & 1) == 0) goto at5E392F;
    if (s32(ebx) <= 1) goto at5E392F;
    ecx = memory<u32>(esi + 0x214);
    push(c, ebp);
    enter(c, esp, 0xAAB4C0u, 0x5E3788u);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x94);
    edi = eax;
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAAA5A0u, 0x5E3797u);  // GuiWidget_AttachChild
    push(c, 0xCEEE20u);  // "setting_Text"
    ecx = esp + 0x2C;
    enter(c, esp, 0x41E870u, 0x5E37A5u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xB4) = 1;
    enter(c, esp, 0xAA7E00u, 0x5E37BEu);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x40) = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xAC) = 0xFFFFFFFFu;
    if (zero) goto at5E37EC;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E37E5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E37ECu);  // SizedStoragePool_ReturnBlock
at5E37EC:
    push(c, 0xCEEE0Cu);  // "setting_var_Text"
    ecx = esp + 0x68;
    enter(c, esp, 0x41E870u, 0x5E37FAu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x68;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xB4) = 2;
    enter(c, esp, 0xAA7E00u, 0x5E3813u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x68);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xAC) = 0xFFFFFFFFu;
    if (zero) goto at5E383F;
    ecx = memory<u32>(esp + 0x64);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E3838u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E383Fu);  // SizedStoragePool_ReturnBlock
at5E383F:
    eax = memory<u32>(ebx * 4 + 0xE088C0);
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0x41E870u, 0x5E3850u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    ecx = esp + 0x74;
    memory<float>(esp) = float(fpu.pop());
    push(c, ecx);
    ecx = memory<u32>(esp + 0x4C);
    memory<u32>(esp + 0xB8) = 3;
    enter(c, esp, 0xABB000u, 0x5E3875u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xAC) = 0xFFFFFFFFu;
    if (zero) goto at5E389F;
    ecx = memory<u32>(esp + 0x6C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E3898u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E389Fu);  // SizedStoragePool_ReturnBlock
at5E389F:
    edx = ebx;
    ecx = esp + 0x84;
    enter(c, esp, 0x5E2320u, 0x5E38ADu);  // LobbySettings_FormatOptionLabel
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xB4) = 4;
    enter(c, esp, 0xABAED0u, 0x5E38C2u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x88);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xAC) = 0xFFFFFFFFu;
    if (zero) goto at5E38F2;
    ecx = memory<u32>(esp + 0x84);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E38EBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E38F2u);  // SizedStoragePool_ReturnBlock
at5E38F2:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, 0x5E38FDu);
    ecx = memory<u32>(esi + 0x94);
    push(c, 0);
    push(c, 0);
    push(c, edi);
    enter(c, esp, 0xA9D750u, 0x5E390Du);  // GuiListbox_InsertRow
    ecx = ebp;
    enter(c, esp, 0xAB6BD0u, 0x5E3914u);  // TextContext_GetNormalizedTextHeight
    memory<double>(esp + 0x18) = fpu.pop();
    ecx = memory<u32>(esp + 0x40);
    enter(c, esp, 0xAB6BD0u, 0x5E3921u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x18));
    ebp = 0;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x50) = float(fpu.pop());
at5E392F:
    ecx = memory<u32>(esi + 0x218);
    push(c, ebp);
    enter(c, esp, 0xAAB4C0u, 0x5E393Bu);  // GuiWidget_CloneSubtree
    edi = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    memory<u32>(esp + 0x44) = edi;
    enter(c, esp, eax, 0x5E394Cu);
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    enter(c, esp, 0x41DD40u, 0x5E3961u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebp) goto at5E397F;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEFBDCu);  // "|.:"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E397Cu);  // _memcpy
    esp += 0xCu;
at5E397F:
    edx = memory<u32>(esp + 0x14);
    ebx = memory<u32>(edx * 4 + 0xE088C0);
    eax = 0;
    memory<u32>(esp + 0x38) = eax;
    memory<u32>(esp + 0x3C) = eax;
    eax = ebx;
    memory<u32>(esp + 0xAC) = 5;
    edx = eax + 1;
at5E39A4:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at5E39A4;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0x41DD40u, 0x5E39BBu);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    if (ebp == 0) goto at5E39D5;
    eax = memory<u32>(esp + 0x38);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x5E39D2u);  // _memcpy
    esp += 0xCu;
at5E39D5:
    ecx = esp + 0x48;
    push(c, ecx);
    edx = esp + 0x78;
    push(c, edx);
    ecx = esp + 0x40;
    memory<u8>(esp + 0xB4) = u8(6);
    enter(c, esp, 0x4261A0u, 0x5E39F0u);  // NativeString_Concat
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0xB8) = u8(7);
    enter(c, esp, 0xABB000u, 0x5E3A0Cu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x78);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xAC) = u8(6);
    if (zero) goto at5E3A33;
    ecx = memory<u32>(esp + 0x74);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E3A2Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E3A33u);  // SizedStoragePool_ReturnBlock
at5E3A33:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0xAC) = u8(5);
    if (zero) goto at5E3A56;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x5E3A4Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E3A56u);  // SizedStoragePool_ReturnBlock
at5E3A56:
    ecx = memory<u32>(esp + 0x4C);
    ebp |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xAC) = ebp;
    if (zero) goto at5E3A7F;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5E3A78u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E3A7Fu);  // SizedStoragePool_ReturnBlock
at5E3A7F:
    eax = esp + 0x40;
    push(c, eax);
    ecx = esi + 0x230;
    enter(c, esp, 0x5DAD40u, 0x5E3A8Fu);
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0xAA8240u, 0x5E3A9Eu);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 0x98));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    ecx = memory<u32>(esi + 0x21C);
    push(c, 0);
    memory<float>(esp + 0x9C) = float(fpu.pop());
    enter(c, esp, 0xAAB4C0u, 0x5E3ABDu);  // GuiWidget_CloneSubtree
    { const u32 bits = memory<u32>(0xCF250Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    edi = eax;
    edx = esp + 0x54;
    memory<u32>(esp + 0x58) = x0.u[0];
    x0 = {};
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x60) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x5E3AEEu);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    memory<float>(esp + 0x48) = float(fpu.pop());
    enter(c, esp, edx, 0x5E3B05u);
    ebx = memory<u32>(esp + 0x14);
    edx = ebx;
    ecx = esp + 0x7C;
    enter(c, esp, 0x5E2320u, 0x5E3B14u);  // LobbySettings_FormatOptionLabel
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xB4) = 8;
    enter(c, esp, 0xABAED0u, 0x5E3B29u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x80);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xAC) = ebp;
    if (zero) goto at5E3B52;
    ecx = memory<u32>(esp + 0x7C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E3B4Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E3B52u);  // SizedStoragePool_ReturnBlock
at5E3B52:
    eax = memory<u32>(esi + 0x228);
    ecx = memory<u32>(eax + 0x104);
    push(c, 0);
    push(c, 0);
    memory<u32>(esi + ecx * 4 + 0x1BC) = ebx;
    ecx = memory<u32>(esi + 0x228);
    push(c, edi);
    enter(c, esp, 0xA9D750u, 0x5E3B75u);  // GuiListbox_InsertRow
    ebx = memory<u32>(esp + 0x14);
    ebp = 0;
at5E3B7B:
    ebx += 1;
    { const u32 left = ebx, right = 0xEu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = ebx;
    if (less) goto at5E36E0;
    fpu.push(memory<float>(0xCF2508u));
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x228);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xA9CEB0u, 0x5E3BA2u);  // GuiListbox_SetField124
    if ((memory<u8>(esi + 0x10) & 1) == 0) goto at5E3BC9;
    edx = memory<u32>(esi + 0x274);
    ecx = memory<u32>(esi + 0x94);
    push(c, edx);
    enter(c, esp, 0xA9C7C0u, 0x5E3BBAu);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x94);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x5E3BC9u);
at5E3BC9:
    eax = memory<u32>(esi + 0x274);
    ecx = memory<u32>(esi + 0x228);
    push(c, eax);
    enter(c, esp, 0xA9C7C0u, 0x5E3BDBu);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x228);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x5E3BEAu);
    ecx = memory<u32>(esi + 0x228);
    edi = esi + 8;
    push(c, edi);
    enter(c, esp, 0xA9AC40u, 0x5E3BF9u);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x228);
    edx = memory<u32>(esi + 0x274);
    ebp = memory<u32>(edi);
    push(c, ecx);
    push(c, edx);
    ebp += 8;
    enter(c, esp, 0xA9BE00u, 0x5E3C11u);  // STL_inst_00a9be00
    push(c, eax);
    eax = memory<u32>(ebp);
    ecx = edi;
    enter(c, esp, eax, 0x5E3C19u);
    if ((memory<u8>(esi + 0x10) & 1) == 0) goto at5E3C61;
    ecx = memory<u32>(esi + 0x94);
    if (memory<u8>(ecx + 0x85) != 0) goto at5E3C33;
    enter(c, esp, 0xA9CDC0u, 0x5E3C33u);  // GuiListbox_Clear
at5E3C33:
    fpu.push(memory<float>(esp + 0x50));
    ecx = memory<u32>(esi + 0xA0);
    memory<double>(esp + 0x18) = fpu.pop();
    enter(c, esp, 0xAA6740u, 0x5E3C46u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x1C), fpu[0]);
    ecx = esi + 0x30;
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x5E3C61u);  // GuiScroller_SetScrollRange
at5E3C61:
    ebp = 0;
    goto at5E3C70;
at5E3C70:
    ecx = memory<u32>(esi + 0x1F8);
    if (ecx == 0) goto at5E4440;
    eax = memory<u32>(esi + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at5E4440;
    ecx = memory<u32>(0xE19594u);
    edi = 0;
    enter(c, esp, 0x5D7070u, 0x5E3C9Eu);  // MenuRecords_FindForEntryKind
    { const u8 result = u8(memory<u8>(esi + 0x10) & 1); zero = result == 0; }
    ebx = eax;
    if (zero) goto at5E3CDA;
    ecx = memory<u32>(esi + 0x1F8);
    if (ecx == 0) goto at5E3CBF;
    eax = memory<u32>(esi + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E3CC4;
at5E3CBF:
    enter(c, esp, 0xBF6713u, 0x5E3CC4u);  // LIBCRT_unmatched_00bf6713
at5E3CC4:
    ecx = memory<u32>(esi + 0x1F8);
    ecx = memory<u32>(ecx + ebp * 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (ebx == ebp) ? 1 : 0);
    push(c, eax);
    enter(c, esp, edx, 0x5E3CDAu);
at5E3CDA:
    ecx = memory<u32>(esi + 0x244);
    if (ecx == 0) goto at5E3CF3;
    eax = memory<u32>(esi + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E3CF8;
at5E3CF3:
    enter(c, esp, 0xBF6713u, 0x5E3CF8u);  // LIBCRT_unmatched_00bf6713
at5E3CF8:
    eax = memory<u32>(esi + 0x244);
    ecx = memory<u32>(eax + ebp * 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (ebx == ebp) ? 1 : 0);
    push(c, eax);
    enter(c, esp, edx, 0x5E3D0Eu);
    if (ebx != ebp) goto at5E4438;
    eax = memory<u32>(0xE19564u);
    if (eax > 3) goto at5E3E25;
    eax = memory<u32>(0xE19568u);
    if (eax > 3) goto at5E4039;
    switch (eax) {
    case 0: goto at5E3D39;
    case 1: goto at5E3D74;
    case 2: goto at5E3DAF;
    case 3: goto at5E3DEA;
    default: x32::trap(c, 0x5E3D32u); return;
    }
at5E3D39:
    ecx = esi;
    enter(c, esp, 0x5D86B0u, 0x5E3D40u);
    { const u32 bits = memory<u32>(eax + 0x364); x0 = {}; x0.u[0] = bits; }
    eax += 0x364u;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x5D86B0u, 0x5E3D65u);
    eax += 0x370u;
    edi = 6;
    goto at5E4024;
at5E3D74:
    ecx = esi;
    enter(c, esp, 0x5D86B0u, 0x5E3D7Bu);
    { const u32 bits = memory<u32>(eax + 0x37C); x0 = {}; x0.u[0] = bits; }
    eax += 0x37Cu;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x5D86B0u, 0x5E3DA0u);
    eax += 0x388u;
    edi = 5;
    goto at5E4024;
at5E3DAF:
    ecx = esi;
    enter(c, esp, 0x5D86B0u, 0x5E3DB6u);
    { const u32 bits = memory<u32>(eax + 0x394); x0 = {}; x0.u[0] = bits; }
    eax += 0x394u;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x5D86B0u, 0x5E3DDBu);
    eax += 0x3A0u;
    edi = 4;
    goto at5E4024;
at5E3DEA:
    ecx = esi;
    enter(c, esp, 0x5D86B0u, 0x5E3DF1u);
    { const u32 bits = memory<u32>(eax + 0x3AC); x0 = {}; x0.u[0] = bits; }
    eax += 0x3ACu;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x5D86B0u, 0x5E3E16u);
    eax += 0x3B8u;
    edi = 3;
    goto at5E4024;
at5E3E25:
    if (eax != 4) goto at5E3EEF;
    eax = memory<u32>(0xE198ACu);
    ebx = memory<u32>(eax + 0x5C);
    ecx = memory<u32>(0xE19594u);
    ebx += 0x24u;
    enter(c, esp, 0x5D7070u, 0x5E3E44u);  // MenuRecords_FindForEntryKind
    edi = eax;
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at5E3E67;
    ecx = memory<u32>(ebx + 8);
    ecx -= eax;
    eax = 0x79D06A97u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 9);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at5E3E6C;
at5E3E67:
    enter(c, esp, 0xBF6713u, 0x5E3E6Cu);  // LIBCRT_unmatched_00bf6713
at5E3E6C:
    ecx = memory<u32>(ebx + 4);
    edi = edi * 0x434u;
    { const u32 bits = memory<u32>(edi + ecx + 0x3F4); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(0xE198ACu);
    edi = edi + ecx + 0x3F4;
    ecx = memory<u32>(0xE19594u);
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(edi + 8); x0 = {}; x0.u[0] = bits; }
    edi = memory<u32>(edx + 0x5C);
    memory<u32>(esp + 0x30) = x0.u[0];
    edi += 0x24u;
    enter(c, esp, 0x5D7070u, 0x5E3EADu);  // MenuRecords_FindForEntryKind
    ebx = eax;
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at5E3ED0;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x79D06A97u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 9);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at5E3ED5;
at5E3ED0:
    enter(c, esp, 0xBF6713u, 0x5E3ED5u);  // LIBCRT_unmatched_00bf6713
at5E3ED5:
    eax = memory<u32>(edi + 4);
    ebx = ebx * 0x434u;
    eax = ebx + eax + 0x400;
    edi = 1;
    goto at5E4024;
at5E3EEF:
    if (eax != 5) goto at5E3FB6;
    ecx = memory<u32>(0xE198ACu);
    ebx = memory<u32>(ecx + 0x5C);
    ecx = memory<u32>(0xE19594u);
    ebx += 0x24u;
    enter(c, esp, 0x5D7070u, 0x5E3F0Fu);  // MenuRecords_FindForEntryKind
    edi = eax;
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at5E3F32;
    ecx = memory<u32>(ebx + 8);
    ecx -= eax;
    eax = 0x79D06A97u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 9);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at5E3F37;
at5E3F32:
    enter(c, esp, 0xBF6713u, 0x5E3F37u);  // LIBCRT_unmatched_00bf6713
at5E3F37:
    edx = memory<u32>(ebx + 4);
    edi = edi * 0x434u;
    { const u32 bits = memory<u32>(edi + edx + 0x40C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(0xE19594u);
    eax = edi + edx + 0x40C;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(0xE198ACu);
    edi = memory<u32>(eax + 0x5C);
    memory<u32>(esp + 0x30) = x0.u[0];
    edi += 0x24u;
    enter(c, esp, 0x5D7070u, 0x5E3F77u);  // MenuRecords_FindForEntryKind
    ebx = eax;
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at5E3F9A;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x79D06A97u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 9);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at5E3F9F;
at5E3F9A:
    enter(c, esp, 0xBF6713u, 0x5E3F9Fu);  // LIBCRT_unmatched_00bf6713
at5E3F9F:
    ecx = memory<u32>(edi + 4);
    ebx = ebx * 0x434u;
    eax = ebx + ecx + 0x418;
    edi = 2;
    goto at5E4024;
at5E3FB6:
    { const u32 left = eax, right = 6, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (!zero) goto at5E3FF3;
    enter(c, esp, 0x5D86B0u, 0x5E3FC2u);
    { const u32 bits = memory<u32>(eax + 0x3C4); x0 = {}; x0.u[0] = bits; }
    eax += 0x3C4u;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x5D86B0u, 0x5E3FE7u);
    eax += 0x3D0u;
    edi = 7;
    goto at5E4024;
at5E3FF3:
    enter(c, esp, 0x5D86B0u, 0x5E3FF8u);
    { const u32 bits = memory<u32>(eax + 0x3DC); x0 = {}; x0.u[0] = bits; }
    eax += 0x3DCu;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0x5D86B0u, 0x5E401Du);
    eax += 0x3E8u;
    edi = 0;
at5E4024:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
at5E4039:
    { const u8 result = u8(memory<u8>(esi + 0x10) & 1); zero = result == 0; }
    fpu.push(0.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<double>(0xCEF1D0u));
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    fpu.push(memory<double>(0xCEF1C8u));
    fpu[2] = fpu.div(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    fpu[0] = fpu.div(fpu[0], fpu[3]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[6] = fpu.mul(fpu[6], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[5]);
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    memory<float>(esp + 0x60) = float(fpu.pop());
    ebx = memory<u32>(esp + 0x60);
    std::swap(fpu[0], fpu[3]);
    fpu[0] = fpu.sub(fpu[0], fpu[5]);
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[5]);
    fpu[0] = fpu.div(fpu[0], fpu[3]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], fpu[7]);
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[5] = fpu.sub(fpu[0], fpu[5]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = std::fabs(fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = std::fabs(fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (zero) goto at5E4294;
    ecx = memory<u32>(esi + 0x1F8);
    if (ecx == 0) goto at5E4116;
    eax = memory<u32>(esi + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E411B;
at5E4116:
    enter(c, esp, 0xBF6713u, 0x5E411Bu);  // LIBCRT_unmatched_00bf6713
at5E411B:
    edx = memory<u32>(esi + 0x1F8);
    fpu.push(1.0);
    ecx = memory<u32>(edx + ebp * 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edi);
    enter(c, esp, edx, 0x5E4137u);
    ecx = memory<u32>(esi + 0x1F8);
    if (ecx == 0) goto at5E4150;
    eax = memory<u32>(esi + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E4155;
at5E4150:
    enter(c, esp, 0xBF6713u, 0x5E4155u);  // LIBCRT_unmatched_00bf6713
at5E4155:
    eax = memory<u32>(esi + 0x1F8);
    ecx = memory<u32>(eax + ebp * 4);
    edx = memory<u32>(esp + 0x54);
    eax = memory<u32>(esp + 0x58);
    memory<u32>(ecx + 0x118) = edx;
    edx = memory<u32>(esp + 0x5C);
    memory<u32>(ecx + 0x11C) = eax;
    eax = memory<u32>(ecx);
    memory<u32>(ecx + 0x120) = edx;
    edx = memory<u32>(eax + 0x8C);
    memory<u32>(ecx + 0x124) = ebx;
    enter(c, esp, edx, 0x5E418Cu);
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    ecx = memory<u32>(esi + 0x1F8);
    if (carry || zero) goto at5E41F4;
    if (ecx == 0) goto at5E41B8;
    eax = memory<u32>(esi + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E41BD;
at5E41B8:
    enter(c, esp, 0xBF6713u, 0x5E41BDu);  // LIBCRT_unmatched_00bf6713
at5E41BD:
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(esi + 0x1F8);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3DD8u));
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 bits = memory<u32>(0xCEF1B0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x80) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEC380u));
    eax = esp + 0x7C;
    memory<float>(esp + 0x7C) = float(fpu.pop());
    goto at5E428C;
at5E41F4:
    if (!(x0.f[0] > x1.f[0])) goto at5E4242;
    if (ecx == 0) goto at5E420C;
    eax = memory<u32>(esi + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E4211;
at5E420C:
    enter(c, esp, 0xBF6713u, 0x5E4211u);  // LIBCRT_unmatched_00bf6713
at5E4211:
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(esi + 0x1F8);
    fpu[0] = fpu.div(memory<double>(0xCE3DD8u), fpu[0]);
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 bits = memory<u32>(0xCEF1C0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x74) = x0.u[0];
    eax = esp + 0x74;
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEF1B8u));
    memory<float>(esp + 0x78) = float(fpu.pop());
    goto at5E428C;
at5E4242:
    if (ecx == 0) goto at5E4255;
    eax = memory<u32>(esi + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E425A;
at5E4255:
    enter(c, esp, 0xBF6713u, 0x5E425Au);  // LIBCRT_unmatched_00bf6713
at5E425A:
    eax = memory<u32>(esi + 0x1F8);
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 bits = memory<u32>(0xCEF1C0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x84) = x0.u[0];
    { const u32 bits = memory<u32>(0xCEF1B0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x88) = x0.u[0];
    eax = esp + 0x84;
at5E428C:
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    push(c, eax);
    enter(c, esp, edx, 0x5E4294u);
at5E4294:
    ecx = memory<u32>(esi + 0x244);
    if (ecx == 0) goto at5E42AD;
    eax = memory<u32>(esi + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E42B2;
at5E42AD:
    enter(c, esp, 0xBF6713u, 0x5E42B2u);  // LIBCRT_unmatched_00bf6713
at5E42B2:
    eax = memory<u32>(esi + 0x244);
    fpu.push(1.0);
    ecx = memory<u32>(eax + ebp * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edi);
    enter(c, esp, eax, 0x5E42CEu);
    ecx = memory<u32>(esi + 0x244);
    if (ecx == 0) goto at5E42E7;
    eax = memory<u32>(esi + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E42EC;
at5E42E7:
    enter(c, esp, 0xBF6713u, 0x5E42ECu);  // LIBCRT_unmatched_00bf6713
at5E42EC:
    ecx = memory<u32>(esi + 0x244);
    ecx = memory<u32>(ecx + ebp * 4);
    edx = memory<u32>(esp + 0x54);
    eax = memory<u32>(esp + 0x58);
    memory<u32>(ecx + 0x118) = edx;
    edx = memory<u32>(esp + 0x5C);
    memory<u32>(ecx + 0x11C) = eax;
    eax = memory<u32>(ecx);
    memory<u32>(ecx + 0x120) = edx;
    edx = memory<u32>(eax + 0x8C);
    memory<u32>(ecx + 0x124) = ebx;
    enter(c, esp, edx, 0x5E4323u);
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    ecx = memory<u32>(esi + 0x244);
    if (carry || zero) goto at5E4393;
    if (ecx == 0) goto at5E434F;
    eax = memory<u32>(esi + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E4354;
at5E434F:
    enter(c, esp, 0xBF6713u, 0x5E4354u);  // LIBCRT_unmatched_00bf6713
at5E4354:
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(esi + 0x244);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3DD8u));
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 bits = memory<u32>(0xCEF1B0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x70) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEC380u));
    eax = esp + 0x6C;
    push(c, eax);
    memory<float>(esp + 0x70) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x5E438Bu);
    ebp += 1;
    goto at5E3C70;
at5E4393:
    if (!(x0.f[0] > x1.f[0])) goto at5E43EF;
    if (ecx == 0) goto at5E43AB;
    eax = memory<u32>(esi + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E43B0;
at5E43AB:
    enter(c, esp, 0xBF6713u, 0x5E43B0u);  // LIBCRT_unmatched_00bf6713
at5E43B0:
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(esi + 0x244);
    fpu[0] = fpu.div(memory<double>(0xCE3DD8u), fpu[0]);
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 bits = memory<u32>(0xCEF1C0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
    eax = esp + 0x64;
    push(c, eax);
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEF1B8u));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x5E43E7u);
    ebp += 1;
    goto at5E3C70;
at5E43EF:
    if (ecx == 0) goto at5E4402;
    eax = memory<u32>(esi + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E4407;
at5E4402:
    enter(c, esp, 0xBF6713u, 0x5E4407u);  // LIBCRT_unmatched_00bf6713
at5E4407:
    eax = memory<u32>(esi + 0x244);
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 bits = memory<u32>(0xCEF1C0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x0.u[0];
    { const u32 bits = memory<u32>(0xCEF1B0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x38;
    push(c, eax);
    enter(c, esp, edx, 0x5E4438u);
at5E4438:
    ebp += 1;
    goto at5E3C70;
at5E4440:
    if ((memory<u8>(esi + 0x10) & 1) == 0) goto at5E444D;
    ecx = esi;
    enter(c, esp, 0x5D98E0u, 0x5E444Du);  // MultiGameLobby_RefreshMapAvailability
at5E444D:
    memory<u32>(esi + 0x10) = 0;
    esi = memory<u32>(esi + 0x94);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x70);
    ecx = esi;
    enter(c, esp, edx, 0x5E4463u);
    ecx = memory<u32>(esp + 0xA4);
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
    {0x5E3580, "auto_network", "MultiGameLobbyScreen_RefreshSettingRows", enter_5E3580},
};
const bool installed = install(rows);
}  // namespace
}
