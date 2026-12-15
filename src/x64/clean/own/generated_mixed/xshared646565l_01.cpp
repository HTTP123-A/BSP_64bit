// xshared646565l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared646565l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared646565l {
namespace {
// 646565
// to be polished: plain form, because: plain form asked for
void enter_646565(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x64656Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646576u);  // SizedStoragePool_ReturnBlock
    ecx = memory<u32>(esi + 0x100);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, 0x646584u);
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646599u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6465B7;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCED994u);  // "GUI_unit"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x6465B4u);  // _memcpy
    esp += 0xCu;
at6465B7:
    memory<u32>(esp + 0x4C) = 3;
    enter(c, esp, 0x4C12B0u, 0x6465C4u);  // GuiManager_GetOrCreate
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xAA5840u, 0x6465D3u);  // GuiManager_LoadPage
    memory<u32>(esi + 0x2C) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at6465F9;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6465F2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6465F9u);  // SizedStoragePool_ReturnBlock
at6465F9:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x64660Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at64662C;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCED824u);  // "unit_name_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x646629u);  // _memcpy
    esp += 0xCu;
at64662C:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 4;
    enter(c, esp, 0xAA7E00u, 0x646643u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x34) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646669;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646662u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646669u);  // SizedStoragePool_ReturnBlock
at646669:
    eax = memory<u32>(esi + 0x34);
    memory<u8>(eax + 0xFC) = u8(u8(ebx));
    ecx = memory<u32>(esi + 0x34);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x64667Fu);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEC390u));
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x34);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCEC8F8u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A258u));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x40) = float(fpu.pop());
    enter(c, esp, 0xAA8240u, 0x6466CEu);  // GuiWidget_SetResolvedPosition
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x6466E3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646701;
    edx = memory<u32>(esp + 0x18);
    edx += 1;
    push(c, edx);
    push(c, 0xCED818u);  // "FlagJP_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x6466FEu);  // _memcpy
    esp += 0xCu;
at646701:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x54) = 5;
    enter(c, esp, 0xAA7E00u, 0x646718u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x64) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at64673E;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646737u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x64673Eu);  // SizedStoragePool_ReturnBlock
at64673E:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646753u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646771;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCED80Cu);  // "FlagUS_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x64676Eu);  // _memcpy
    esp += 0xCu;
at646771:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 6;
    enter(c, esp, 0xAA7E00u, 0x646788u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x68) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at6467AE;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6467A7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6467AEu);  // SizedStoragePool_ReturnBlock
at6467AE:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x6467C3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6467E1;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCED7F8u);  // "unit_payload_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x6467DEu);  // _memcpy
    esp += 0xCu;
at6467E1:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 7;
    enter(c, esp, 0xAA7E00u, 0x6467F8u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x50) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at64681E;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646817u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x64681Eu);  // SizedStoragePool_ReturnBlock
at64681E:
    push(c, 1);
    push(c, 0x13u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646833u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646851;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCED7E4u);  // "unit_HP_damage_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x64684Eu);  // _memcpy
    esp += 0xCu;
at646851:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 8;
    enter(c, esp, 0xAA7E00u, 0x646868u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x7C) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at64688E;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646887u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x64688Eu);  // SizedStoragePool_ReturnBlock
at64688E:
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x6468A3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6468C1;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCED7CCu);  // "unit_HP_healthy_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x6468BEu);  // _memcpy
    esp += 0xCu;
at6468C1:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 9;
    enter(c, esp, 0xAA7E00u, 0x6468D8u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x80) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646901;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6468FAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646901u);  // SizedStoragePool_ReturnBlock
at646901:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646916u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646934;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCED7B8u);  // "unit_command_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x646931u);  // _memcpy
    esp += 0xCu;
at646934:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xAu;
    enter(c, esp, 0xAA7E00u, 0x64694Bu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x84) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646974;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x64696Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646974u);  // SizedStoragePool_ReturnBlock
at646974:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646989u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6469A7;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF5A38u);  // "GUI_selector"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x6469A4u);  // _memcpy
    esp += 0xCu;
at6469A7:
    memory<u32>(esp + 0x4C) = 0xBu;
    enter(c, esp, 0x4C12B0u, 0x6469B4u);  // GuiManager_GetOrCreate
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xAA5840u, 0x6469C3u);  // GuiManager_LoadPage
    memory<u32>(esi + 0x28) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at6469E9;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6469E2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6469E9u);  // SizedStoragePool_ReturnBlock
at6469E9:
    ecx = memory<u32>(esi + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, 0x6469F4u);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646A09u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646A27;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF5A2Cu);  // "Units_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x646A24u);  // _memcpy
    esp += 0xCu;
at646A27:
    ecx = memory<u32>(esi + 0x28);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xCu;
    enter(c, esp, 0xAA7E00u, 0x646A3Eu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x30) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646A64;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646A5Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646A64u);  // SizedStoragePool_ReturnBlock
at646A64:
    push(c, 1);
    push(c, 0x13u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646A79u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646A97;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF5A18u);  // "ClosedUnitHUD_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x646A94u);  // _memcpy
    esp += 0xCu;
at646A97:
    ecx = memory<u32>(esi + 0x30);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xDu;
    enter(c, esp, 0xAA7E00u, 0x646AAEu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x40) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646AD4;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646ACDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646AD4u);  // SizedStoragePool_ReturnBlock
at646AD4:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646AE9u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646B07;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF5A0Cu);  // "Medal_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x646B04u);  // _memcpy
    esp += 0xCu;
at646B07:
    ecx = memory<u32>(esi + 0x40);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xEu;
    enter(c, esp, 0xAA7E00u, 0x646B1Eu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5C) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646B44;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646B3Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646B44u);  // SizedStoragePool_ReturnBlock
at646B44:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x646B59u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646B77;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF5A00u);  // "Medal_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x646B74u);  // _memcpy
    esp += 0xCu;
at646B77:
    ecx = memory<u32>(esi + 0x40);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xFu;
    enter(c, esp, 0xAA7E00u, 0x646B8Eu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x60) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646BB4;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646BADu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646BB4u);  // SizedStoragePool_ReturnBlock
at646BB4:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x646BC9u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at646BE7;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF59F0u);  // "WeaponInfo_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x646BE4u);  // _memcpy
    esp += 0xCu;
at646BE7:
    ecx = memory<u32>(esi + 0x28);
    push(c, 1);
    edx = esp + 0x24;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0x10u;
    enter(c, esp, 0xAA7E00u, 0x646BFEu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x3C) = eax;
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646C24;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x646C1Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x646C24u);  // SizedStoragePool_ReturnBlock
at646C24:
    ecx = memory<u32>(esi + 0x40);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x646C30u);
    ecx = memory<u32>(esp + 0x44);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 65D220
// to be polished: plain form, because: plain form asked for
void enter_65D220(Cpu& c) {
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
    push(c, 0xC7B0FEu);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x8Cu;
    push(c, ebx);
    push(c, ebp);
    ebx = ecx;
    ecx = memory<u32>(ebx + 0x138);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, esi);
    push(c, edi);
    push(c, 1);
    memory<u32>(esp + 0x64) = ebx;
    enter(c, esp, edx, 0x65D25Au);
    { const u32 bits = memory<u32>(ebx + 0x2A8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    esi = ebx + 0x9C;
    memory<u32>(esp + 0x7C) = 4;
    edi = 0;
    goto at65D282;
at65D280:
    ebx = ecx;
at65D282:
    ecx = memory<u32>(ebx + 0x138);
    push(c, edi);
    enter(c, esp, 0xAAB4C0u, 0x65D28Eu);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x38;
    memory<u32>(esi - 0x20) = eax;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, 0x41DD40u, 0x65D2A6u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == edi) goto at65D2C4;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DDCu);  // "icon_L_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D2C1u);  // _memcpy
    esp += 0xCu;
at65D2C4:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x34;
    push(c, edx);
    memory<u32>(esp + 0xAC) = edi;
    enter(c, esp, 0xAA7E00u, 0x65D2DAu);  // GuiWidget_FindChildByName
    memory<u32>(esi - 0x10) = eax;
    eax = memory<u32>(esp + 0x34);
    ebp |= 0xFFFFFFFFu;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D306;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D2FFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D306u);  // SizedStoragePool_ReturnBlock
at65D306:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x74;
    memory<u32>(esp + 0x74) = edi;
    memory<u32>(esp + 0x78) = edi;
    enter(c, esp, 0x41DD40u, 0x65D31Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x70);
    if (eax == edi) goto at65D339;
    ecx = memory<u32>(esp + 0x6C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DC0u);  // "circle_HL_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D336u);  // _memcpy
    esp += 0xCu;
at65D339:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x70;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 1;
    enter(c, esp, 0xAA7E00u, 0x65D353u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x30) = eax;
    eax = memory<u32>(esp + 0x70);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D37C;
    ecx = memory<u32>(esp + 0x6C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D375u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D37Cu);  // SizedStoragePool_ReturnBlock
at65D37C:
    ecx = memory<u32>(esi + 0x30);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x65D387u);
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, 0x41DD40u, 0x65D39Cu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == edi) goto at65D3BA;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DA8u);  // "circle_small_01_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D3B7u);  // _memcpy
    esp += 0xCu;
at65D3BA:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 2;
    enter(c, esp, 0xAA7E00u, 0x65D3D4u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x6C) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D3FD;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D3F6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D3FDu);  // SizedStoragePool_ReturnBlock
at65D3FD:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = edi;
    memory<u32>(esp + 0x70) = edi;
    enter(c, esp, 0x41DD40u, 0x65D412u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x68);
    if (eax == edi) goto at65D430;
    ecx = memory<u32>(esp + 0x64);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4D90u);  // "circle_small_02_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D42Du);  // _memcpy
    esp += 0xCu;
at65D430:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x68;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 3;
    enter(c, esp, 0xAA7E00u, 0x65D44Au);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x7C) = eax;
    eax = memory<u32>(esp + 0x68);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D473;
    ecx = memory<u32>(esp + 0x64);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D46Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D473u);  // SizedStoragePool_ReturnBlock
at65D473:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x58;
    memory<u32>(esp + 0x58) = edi;
    memory<u32>(esp + 0x5C) = edi;
    enter(c, esp, 0x41DD40u, 0x65D488u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x54);
    if (eax == edi) goto at65D4A6;
    ecx = memory<u32>(esp + 0x50);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DD0u);  // "number_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D4A3u);  // _memcpy
    esp += 0xCu;
at65D4A6:
    ecx = memory<u32>(esi - 0x10);
    push(c, 1);
    edx = esp + 0x54;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 4;
    enter(c, esp, 0xAA7E00u, 0x65D4C0u);  // GuiWidget_FindChildByName
    memory<u32>(esi) = eax;
    eax = memory<u32>(esp + 0x54);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D4E8;
    ecx = memory<u32>(esp + 0x50);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D4E1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D4E8u);  // SizedStoragePool_ReturnBlock
at65D4E8:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x65D4F2u);
    ecx = memory<u32>(esi + 0x6C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x65D4FDu);
    ecx = memory<u32>(esi + 0x7C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x65D508u);
    fpu.push(memory<float>(ebx + 0x2A4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    ecx = memory<u32>(esi - 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    memory<float>(esp + 0x10) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, 0x65D528u);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x6C);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x2A4));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, 0x65D548u);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x7C);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x2A4));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, 0x65D568u);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi - 0x10);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x2A4));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, 0x65D588u);
    ecx = memory<u32>(ebx + 0x138);
    push(c, edi);
    enter(c, esp, 0xAAB4C0u, 0x65D594u);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x20;
    memory<u32>(esi + 0x10) = eax;
    memory<u32>(esp + 0x20) = edi;
    memory<u32>(esp + 0x24) = edi;
    enter(c, esp, 0x41DD40u, 0x65D5ACu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == edi) goto at65D5CA;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DA8u);  // "circle_small_01_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D5C7u);  // _memcpy
    esp += 0xCu;
at65D5CA:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 5;
    enter(c, esp, 0xAA7E00u, 0x65D5E4u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x65D5EEu);
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D614;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D60Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D614u);  // SizedStoragePool_ReturnBlock
at65D614:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, 0x41DD40u, 0x65D629u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at65D647;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4D90u);  // "circle_small_02_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D644u);  // _memcpy
    esp += 0xCu;
at65D647:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x24;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 6;
    enter(c, esp, 0xAA7E00u, 0x65D661u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x65D66Bu);
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D691;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D68Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D691u);  // SizedStoragePool_ReturnBlock
at65D691:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = edi;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, 0x41DD40u, 0x65D6A6u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == edi) goto at65D6C4;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DDCu);  // "icon_L_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D6C1u);  // _memcpy
    esp += 0xCu;
at65D6C4:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 7;
    enter(c, esp, 0xAA7E00u, 0x65D6DEu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x20) = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D707;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D700u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D707u);  // SizedStoragePool_ReturnBlock
at65D707:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = edi;
    memory<u32>(esp + 0x44) = edi;
    enter(c, esp, 0x41DD40u, 0x65D71Cu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == edi) goto at65D73A;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DD0u);  // "number_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D737u);  // _memcpy
    esp += 0xCu;
at65D73A:
    ecx = memory<u32>(esi + 0x20);
    push(c, 1);
    edx = esp + 0x3C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 8;
    enter(c, esp, 0xAA7E00u, 0x65D754u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x65D75Eu);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D784;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D77Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D784u);  // SizedStoragePool_ReturnBlock
at65D784:
    fpu.push(memory<float>(ebx + 0x2A4));
    ecx = memory<u32>(esi + 0x10);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, 0x65D7A4u);
    fpu.push(memory<float>(ebx + 0x2A4));
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(ecx);
    fpu[0] = -fpu[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    eax = memory<u32>(edx + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, 0x65D7C6u);
    ecx = memory<u32>(esi + 0x20);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 3);
    enter(c, esp, eax, 0x65D7DCu);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = edi;
    memory<u32>(esp + 0x54) = edi;
    enter(c, esp, 0x41DD40u, 0x65D7F1u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == edi) goto at65D80F;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DC0u);  // "circle_HL_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D80Cu);  // _memcpy
    esp += 0xCu;
at65D80F:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x4C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 9;
    enter(c, esp, 0xAA7E00u, 0x65D829u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x40) = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D852;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D84Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D852u);  // SizedStoragePool_ReturnBlock
at65D852:
    ecx = memory<u32>(esi + 0x40);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x65D85Du);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x60;
    memory<u32>(esp + 0x60) = edi;
    memory<u32>(esp + 0x64) = edi;
    enter(c, esp, 0x41DD40u, 0x65D872u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x5C);
    if (eax == edi) goto at65D890;
    ecx = memory<u32>(esp + 0x58);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4DD0u);  // "number_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x65D88Du);  // _memcpy
    esp += 0xCu;
at65D890:
    ecx = memory<u32>(esi + 0x20);
    push(c, 1);
    edx = esp + 0x5C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 0xAu;
    enter(c, esp, 0xAA7E00u, 0x65D8AAu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x65D8B4u);
    eax = memory<u32>(esp + 0x5C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D8DA;
    ecx = memory<u32>(esp + 0x58);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D8D3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D8DAu);  // SizedStoragePool_ReturnBlock
at65D8DA:
    ebx = 0;
at65D8DC:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x7C) = edi;
    memory<u32>(esp + 0x80) = edi;
    enter(c, esp, 0x41DD40u, 0x65D8F4u);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x78);
    if (ebp == edi) goto at65D912;
    ecx = memory<u32>(esp + 0x74);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF4C5Cu);  // "_Section"
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x65D90Fu);  // _memcpy
    esp += 0xCu;
at65D912:
    push(c, ebx);
    ecx = esp + 0x94;
    memory<u32>(esp + 0xA8) = 0xBu;
    enter(c, esp, 0x4260B0u, 0x65D92Au);  // NativeString_FromInt
    push(c, eax);
    edx = 0xCF4C4Cu;  // "circle_full_"
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xA8) = u8(0xCu);
    enter(c, esp, 0x43C130u, 0x65D944u);  // NativeString_ConstructPrefixedHeader
    edx = esp + 0x74;
    push(c, edx);
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xAC) = u8(0xDu);
    enter(c, esp, 0x4261A0u, 0x65D960u);  // NativeString_Concat
    eax = memory<u32>(esp + 0x8C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xA4) = u8(0xFu);
    if (zero) goto at65D98D;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65D986u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D98Du);  // SizedStoragePool_ReturnBlock
at65D98D:
    ecx = memory<u32>(esp + 0x94);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xA4) = u8(0x10u);
    if (zero) goto at65D9BA;
    eax = memory<u32>(esp + 0x90);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x65D9B3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D9BAu);  // SizedStoragePool_ReturnBlock
at65D9BA:
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xA4) = u8(0x11u);
    if (zero) goto at65D9DD;
    eax = memory<u32>(esp + 0x74);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x65D9D6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65D9DDu);  // SizedStoragePool_ReturnBlock
at65D9DD:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x84;
    push(c, edx);
    enter(c, esp, 0xAA7E00u, 0x65D9EFu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x65D9F9u);
    push(c, 1);
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x10);
    enter(c, esp, 0xAA7E00u, 0x65DA0Bu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x65DA15u);
    eax = memory<u32>(esp + 0x84);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = 0xFFFFFFFFu;
    if (zero) goto at65DA45;
    ecx = memory<u32>(esp + 0x80);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x65DA3Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x65DA45u);  // SizedStoragePool_ReturnBlock
at65DA45:
    ebx += 1;
    if (s32(ebx) < 4) goto at65D8DC;
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esp + 0x60);
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x2A8));
    esi += 4;
    { const u32 left = memory<u32>(esp + 0x7C), right = 1, result = u32(left - right); memory<u32>(esp + 0x7C) = result; zero = result == 0; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (!zero) goto at65D280;
    edx = ecx;
    ecx = memory<u32>(edx + 0x138);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x65DA81u);
    ecx = memory<u32>(esp + 0x9C);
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
    {0x646565, "auto_mixed", "sub_646565", enter_646565},
    {0x65D220, "auto_mixed", "HudSupportManager_RebindSlots", enter_65D220},
};
const bool installed = install(rows);
}  // namespace
}
