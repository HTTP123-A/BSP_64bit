// xnetwork5db050c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5db050c_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5db050c {
namespace {
// 5DB050
// to be polished: plain form, because: plain form asked for
void enter_5DB050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC74967u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x20Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebx = ecx;
    push(c, 1);
    ebp = 0;
    push(c, 0xDu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB092u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB0B0;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF23A0u);  // "players_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB0ADu);  // _memcpy
    esp += 0xCu;
at5DB0B0:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x22C) = ebp;
    enter(c, esp, 0xAA7E00u, 0x5DB0C6u);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x20);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB0F1;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB0EAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB0F1u);  // SizedStoragePool_ReturnBlock
at5DB0F1:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB106u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebp) goto at5DB124;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF238Cu);  // "box_players_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB121u);  // _memcpy
    esp += 0xCu;
at5DB124:
    push(c, 1);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 1;
    enter(c, esp, 0xAA7E00u, 0x5DB13Du);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x210) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB169;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB162u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB169u);  // SizedStoragePool_ReturnBlock
at5DB169:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB17Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebp) goto at5DB19C;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2378u);  // "players_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB199u);  // _memcpy
    esp += 0xCu;
at5DB19C:
    push(c, 1);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 2;
    enter(c, esp, 0xAA7E00u, 0x5DB1B5u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xA4) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB1E1;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB1DAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB1E1u);  // SizedStoragePool_ReturnBlock
at5DB1E1:
    eax = memory<u32>(ebx + 0xA4);
    push(c, 1);
    memory<u8>(eax + 0x78) = u8(1);
    ecx = memory<u32>(ebx + 0xA4);
    edi = ebx + 0xC;
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DB1FCu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x5C) = ebp;
    memory<u32>(esp + 0x60) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB211u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x58);
    if (eax == ebp) goto at5DB22F;
    ecx = memory<u32>(esp + 0x54);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEE78u);  // "settings_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB22Cu);  // _memcpy
    esp += 0xCu;
at5DB22F:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x58;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 3;
    enter(c, esp, 0xAA7E00u, 0x5DB249u);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x58);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = esi;
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB27C;
    ecx = memory<u32>(esp + 0x54);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB275u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB27Cu);  // SizedStoragePool_ReturnBlock
at5DB27C:
    push(c, 1);
    push(c, 0x12u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB291u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB2AF;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEDF8u);  // "game_mode_var_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB2ACu);  // _memcpy
    esp += 0xCu;
at5DB2AF:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 4;
    enter(c, esp, 0xAA7E00u, 0x5DB2C8u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x20C) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB2F8;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB2F1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB2F8u);  // SizedStoragePool_ReturnBlock
at5DB2F8:
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB30Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB32B;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEE3Cu);  // "setting_template_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB328u);  // _memcpy
    esp += 0xCu;
at5DB32B:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 5;
    enter(c, esp, 0xAA7E00u, 0x5DB344u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x214) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB374;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB36Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB374u);  // SizedStoragePool_ReturnBlock
at5DB374:
    ecx = memory<u32>(ebx + 0x214);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, 0x5DB382u);
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB397u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB3B5;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEE64u);  // "settings_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB3B2u);  // _memcpy
    esp += 0xCu;
at5DB3B5:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 6;
    enter(c, esp, 0xAA7E00u, 0x5DB3CEu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x8C) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB3FE;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB3F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB3FEu);  // SizedStoragePool_ReturnBlock
at5DB3FE:
    ecx = memory<u32>(ebx + 0x8C);
    push(c, 1);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DB40Cu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB421u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB43F;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEA84u);  // "scroll_up2_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB43Cu);  // _memcpy
    esp += 0xCu;
at5DB43F:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 7;
    enter(c, esp, 0xAA7E00u, 0x5DB458u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x98) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB488;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB481u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB488u);  // SizedStoragePool_ReturnBlock
at5DB488:
    ecx = memory<u32>(ebx + 0x98);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DB495u);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB4AAu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB4C8;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEA70u);  // "scroll_down2_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB4C5u);  // _memcpy
    esp += 0xCu;
at5DB4C8:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 8;
    enter(c, esp, 0xAA7E00u, 0x5DB4E1u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x9C) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB511;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB50Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB511u);  // SizedStoragePool_ReturnBlock
at5DB511:
    ecx = memory<u32>(ebx + 0x9C);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DB51Eu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x17u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB533u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB551;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEED80u);  // "scroll_slider2_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB54Eu);  // _memcpy
    esp += 0xCu;
at5DB551:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 9;
    enter(c, esp, 0xAA7E00u, 0x5DB56Au);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x90) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB59A;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB593u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB59Au);  // SizedStoragePool_ReturnBlock
at5DB59A:
    ecx = memory<u32>(ebx + 0x90);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DB5A7u);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB5BCu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB5DA;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEE54u);  // "setting_Clipbox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB5D7u);  // _memcpy
    esp += 0xCu;
at5DB5DA:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0xAu;
    enter(c, esp, 0xAA7E00u, 0x5DB5F3u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xA0) = eax;
    eax = memory<u32>(esp + 0x20);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB622;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB61Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB622u);  // SizedStoragePool_ReturnBlock
at5DB622:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB637u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB655;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEB200u);  // "textbox_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB652u);  // _memcpy
    esp += 0xCu;
at5DB655:
    ecx = memory<u32>(ebx + 0xA0);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0xBu;
    enter(c, esp, 0xAA7E00u, 0x5DB672u);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB69A;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB693u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB69Au);  // SizedStoragePool_ReturnBlock
at5DB69A:
    edi = ebx + 0x30;
    push(c, esi);
    ecx = edi;
    enter(c, esp, 0x683790u, 0x5DB6A5u);  // GuiScroller_AttachContent
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB6BAu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebp) goto at5DB6D8;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEE604u);  // "Settings_Listbox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB6D5u);  // _memcpy
    esp += 0xCu;
at5DB6D8:
    push(c, 1);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0xCu;
    enter(c, esp, 0xAA7E00u, 0x5DB6F1u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x94) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB721;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB71Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB721u);  // SizedStoragePool_ReturnBlock
at5DB721:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB736u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB754;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEDCCu);  // "scroll_back2_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB751u);  // _memcpy
    esp += 0xCu;
at5DB754:
    ecx = memory<u32>(esp + 0xA4);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0xDu;
    enter(c, esp, 0xAA7E00u, 0x5DB772u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6740u, 0x5DB779u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    eax = memory<u32>(ebx + 0x9C);
    memory<double>(esp + 0xA8) = fpu.pop();
    ecx = memory<u32>(ebx + 0x98);
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x90);
    enter(c, esp, 0xAA6740u, 0x5DB79Cu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xB0), fpu[0]);
    edx = memory<u32>(ebx + 0x90);
    push(c, ecx);
    ecx = edi;
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    enter(c, esp, 0x683380u, 0x5DB7C0u);  // GuiScroller_AttachScrollBar
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB7EA;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DB7E3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB7EAu);  // SizedStoragePool_ReturnBlock
at5DB7EA:
    eax = memory<u32>(0xE198ACu);
    esi = memory<u32>(eax + 0x5C);
    edi = memory<u32>(esi + 0x28);
    esi += 0x24u;
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x38) = 1;
    if (carry || zero) goto at5DB80A;
    enter(c, esp, 0xBF6713u, 0x5DB80Au);  // LIBCRT_unmatched_00bf6713
at5DB80A:
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = edi;
at5DB812:
    ecx = memory<u32>(0xE198ACu);
    esi = memory<u32>(ecx + 0x5C);
    edi = memory<u32>(esi + 0x2C);
    esi += 0x24u;
    if (memory<u32>(esi + 4) <= edi) goto at5DB82B;
    enter(c, esp, 0xBF6713u, 0x5DB82Bu);  // LIBCRT_unmatched_00bf6713
at5DB82B:
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebp) goto at5DB837;
    if (eax == esi) goto at5DB83C;
at5DB837:
    enter(c, esp, 0xBF6713u, 0x5DB83Cu);  // LIBCRT_unmatched_00bf6713
at5DB83C:
    { const u32 left = memory<u32>(esp + 0x20), right = edi, result = u32(left - right); zero = result == 0; }
    push(c, 1);
    push(c, 0xCu);
    if (zero) goto at5DC8F1;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebp;
    memory<u32>(esp + 0x48) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB85Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebp) goto at5DB879;
    edx = memory<u32>(esp + 0x3C);
    edx += 1;
    push(c, edx);
    push(c, 0xCF2098u);  // "map_001_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DB876u);  // _memcpy
    esp += 0xCu;
at5DB879:
    ecx = memory<u32>(esp + 0xA4);
    push(c, ecx);
    push(c, 1);
    eax = esp + 0x44;
    push(c, eax);
    memory<u32>(esp + 0x230) = 0xEu;
    enter(c, esp, 0xAA7E00u, 0x5DB898u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAAB4C0u, 0x5DB89Fu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(ebx + 0x1F8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = ebx + 0x1F4;
    memory<u32>(esp + 0x5C) = eax;
    if (!zero) goto at5DB8B7;
    edi = 0;
    goto at5DB8BF;
at5DB8B7:
    edi = memory<u32>(esi + 8);
    edi -= ecx;
    edi = u32(s32(edi) >> 2);
at5DB8BF:
    if (ecx == ebp) goto at5DB8DC;
    edx = memory<u32>(esi + 0xC);
    edx -= ecx;
    edx = u32(s32(edx) >> 2);
    if (edi >= edx) goto at5DB8DC;
    ecx = memory<u32>(esi + 8);
    memory<u32>(ecx) = eax;
    ecx += 4;
    memory<u32>(esi + 8) = ecx;
    goto at5DB8FE;
at5DB8DC:
    edi = memory<u32>(esi + 8);
    if (ecx <= edi) goto at5DB8E8;
    enter(c, esp, 0xBF6713u, 0x5DB8E8u);  // LIBCRT_unmatched_00bf6713
at5DB8E8:
    ecx = esp + 0x5C;
    push(c, ecx);
    push(c, edi);
    push(c, esi);
    edx = esp + 0x210;
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x43DB60u, 0x5DB8FEu);
at5DB8FE:
    ecx = memory<u32>(esp + 0x40);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB928;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DB921u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DB928u);  // SizedStoragePool_ReturnBlock
at5DB928:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at5DB935;
    enter(c, esp, 0xBF6713u, 0x5DB935u);  // LIBCRT_unmatched_00bf6713
at5DB935:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi;
    memory<u32>(esp + 0x60) = edi;
    if (!carry && !zero) goto at5DB948;
    if (eax >= memory<u32>(esi + 4)) goto at5DB94D;
at5DB948:
    enter(c, esp, 0xBF6713u, 0x5DB94Du);  // LIBCRT_unmatched_00bf6713
at5DB94D:
    esi = edi - 4;
    if (esi < memory<u32>(ebp + 8)) goto at5DB95A;
    enter(c, esp, 0xBF6713u, 0x5DB95Au);  // LIBCRT_unmatched_00bf6713
at5DB95A:
    ebx = memory<u32>(esi);
    push(c, 1);
    ebp = 0;
    push(c, 8);
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = ebp;
    memory<u32>(esp + 0x70) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DB973u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x68);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x64);
    if (zero) goto at5DB991;
    eax = edi + 1;
    push(c, eax);
    push(c, 0xCEEDECu);  // "map_Icon"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DB98Eu);  // _memcpy
    esp += 0xCu;
at5DB991:
    ecx = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = esp + 0x130;
    memory<u32>(esp + 0x228) = 0xFu;
    enter(c, esp, 0x4260B0u, 0x5DB9ADu);  // NativeString_FromInt
    edx = esp + 0x64;
    push(c, edx);
    ecx = esp + 0xF8;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x10u);
    enter(c, esp, 0x4261A0u, 0x5DB9C9u);  // NativeString_Concat
    edx = memory<u32>(ebx);
    push(c, eax);
    eax = memory<u32>(edx + 0x2C);
    ecx = ebx;
    memory<u8>(esp + 0x228) = u8(0x11u);
    enter(c, esp, eax, 0x5DB9DBu);
    eax = memory<u32>(esp + 0xF8);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x10u);
    if (zero) goto at5DBA08;
    ecx = memory<u32>(esp + 0xF4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DBA01u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBA08u);  // SizedStoragePool_ReturnBlock
at5DBA08:
    ecx = memory<u32>(esp + 0x130);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0xFu);
    if (zero) goto at5DBA35;
    eax = memory<u32>(esp + 0x12C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DBA2Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBA35u);  // SizedStoragePool_ReturnBlock
at5DBA35:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DBA57;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DBA50u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBA57u);  // SizedStoragePool_ReturnBlock
at5DBA57:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DBA6Cu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DBA8A;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2098u);  // "map_001_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DBA87u);  // _memcpy
    esp += 0xCu;
at5DBA8A:
    ecx = memory<u32>(esp + 0xA4);
    edx = esp + 0x20C;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x34;
    push(c, eax);
    memory<u32>(esp + 0x230) = 0x12u;
    enter(c, esp, 0xAA7E00u, 0x5DBAB0u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x5DBAB7u);  // GuiWidget_GetResolvedPosition
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0xAA8240u, 0x5DBABFu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DBAE9;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DBAE2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBAE9u);  // SizedStoragePool_ReturnBlock
at5DBAE9:
    push(c, 1);
    esi = 0;
    push(c, 1);
    ecx = esp + 0xA4;
    memory<u32>(esp + 0xA4) = esi;
    memory<u32>(esp + 0xA8) = esi;
    enter(c, esp, 0x41DD40u, 0x5DBB09u);  // NativeString_Resize
    edi = memory<u32>(esp + 0xA0);
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x9C);
    if (zero) goto at5DBB2D;
    ecx = ebp + 1;
    push(c, ecx);
    push(c, 0xCE7898u);
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x5DBB2Au);  // _memcpy
    esp += 0xCu;
at5DBB2D:
    esi = memory<u32>(esp + 0x1C);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0x13u;
    if (!zero) goto at5DBB45;
    enter(c, esp, 0xBF6713u, 0x5DBB45u);  // LIBCRT_unmatched_00bf6713
at5DBB45:
    edx = memory<u32>(esp + 0x20);
    if (edx < memory<u32>(esi + 8)) goto at5DBB53;
    enter(c, esp, 0xBF6713u, 0x5DBB53u);  // LIBCRT_unmatched_00bf6713
at5DBB53:
    eax = memory<u32>(esp + 0x20);
    if (eax < memory<u32>(esi + 8)) goto at5DBB61;
    enter(c, esp, 0xBF6713u, 0x5DBB61u);  // LIBCRT_unmatched_00bf6713
at5DBB61:
    esi = memory<u32>(esp + 0x20);
    push(c, 0x7FFFFFFFu);
    push(c, 0x7FFFFFFFu);
    ecx = esp + 0xA4;
    esi += 0x20u;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x467CF0u, 0x5DBB81u);  // NativeString_ReverseFindHeader
    eax += 1;
    push(c, eax);
    edx = esp + 0x2C;
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x469840u, 0x5DBB91u);  // NativeString_Substring
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBBB0;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x5DBBA9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBBB0u);  // SizedStoragePool_ReturnBlock
at5DBBB0:
    eax = memory<u32>(esp + 0x28);
    if (eax == 0) goto at5DBBD0;
    push(c, 0xCE7888u);  // ".scn"
    push(c, eax);
    enter(c, esp, 0xBF9440u, 0x5DBBC3u);  // _strstr
    esp += 8;
    if (eax == 0) goto at5DBBD0;
    eax -= memory<u32>(esp + 0x28);
    goto at5DBBD3;
at5DBBD0:
    eax |= 0xFFFFFFFFu;
at5DBBD3:
    push(c, eax);
    ebp = 0;
    push(c, ebp);
    eax = esp + 0xCC;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, 0x469840u, 0x5DBBE8u);  // NativeString_Substring
    esi = eax;
    ecx = esp + 0x24;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x16u);
    if (zero) goto at5DBC1E;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0x41DD40u, 0x5DBC04u);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto at5DBC1E;
    edx = memory<u32>(esp + 0x24);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esp + 0x28);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0x5DBC1Bu);  // _memcpy
    esp += 0xCu;
at5DBC1E:
    ecx = memory<u32>(esp + 0xC8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBC4B;
    eax = memory<u32>(esp + 0xC4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DBC44u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBC4Bu);  // SizedStoragePool_ReturnBlock
at5DBC4B:
    push(c, 1);
    push(c, 0x17u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DBC60u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DBC7E;
    edx = memory<u32>(esp + 0x14);
    edx += 1;
    push(c, edx);
    push(c, 0xCF2360u);  // "guidefault_noalpha.mshd"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DBC7Bu);  // _memcpy
    esp += 0xCu;
at5DBC7E:
    eax = esp + 0x14;
    push(c, eax);
    ecx = ebx;
    memory<u8>(esp + 0x228) = u8(0x17u);
    enter(c, esp, 0xAB4630u, 0x5DBC92u);  // GuiIcon_SetShaderName
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBCB9;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DBCB2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBCB9u);  // SizedStoragePool_ReturnBlock
at5DBCB9:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x7C) = ebp;
    memory<u32>(esp + 0x80) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DBCD1u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x78);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x74);
    if (zero) goto at5DBCEF;
    ecx = edi + 1;
    push(c, ecx);
    push(c, 0xCEF0B0u);  // "_C.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DBCECu);  // _memcpy
    esp += 0xCu;
at5DBCEF:
    push(c, 0x14u);
    push(c, ebp);
    edx = esp + 0x15C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x18u);
    enter(c, esp, 0x469840u, 0x5DBD0Bu);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0xD8;
    memory<u8>(esp + 0x228) = u8(0x19u);
    enter(c, esp, 0x43C130u, 0x5DBD25u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x74;
    push(c, ecx);
    edx = esp + 0x180;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x1Au);
    enter(c, esp, 0x4261A0u, 0x5DBD41u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1A4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1AC) = x0.u[0];
    memory<u32>(esp + 0x1B0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, ebp);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x1Bu);
    memory<u32>(esp + 0x1B8) = x0.u[0];
    memory<u32>(esp + 0x1BC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DBD89u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x180);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Au);
    if (zero) goto at5DBDB6;
    ecx = memory<u32>(esp + 0x17C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DBDAFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBDB6u);  // SizedStoragePool_ReturnBlock
at5DBDB6:
    ecx = memory<u32>(esp + 0xD8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x19u);
    if (zero) goto at5DBDE3;
    eax = memory<u32>(esp + 0xD4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DBDDCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBDE3u);  // SizedStoragePool_ReturnBlock
at5DBDE3:
    ecx = memory<u32>(esp + 0x158);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x18u);
    if (zero) goto at5DBE10;
    eax = memory<u32>(esp + 0x154);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DBE09u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBE10u);  // SizedStoragePool_ReturnBlock
at5DBE10:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBE2F;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DBE28u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBE2Fu);  // SizedStoragePool_ReturnBlock
at5DBE2F:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x9C;
    memory<u32>(esp + 0x9C) = ebp;
    memory<u32>(esp + 0xA0) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DBE4Du);  // NativeString_Resize
    esi = memory<u32>(esp + 0x98);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x94);
    if (zero) goto at5DBE71;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCEF098u);  // "_D.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DBE6Eu);  // _memcpy
    esp += 0xCu;
at5DBE71:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0xBC;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x1Cu);
    enter(c, esp, 0x469840u, 0x5DBE8Du);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x178;
    memory<u8>(esp + 0x228) = u8(0x1Du);
    enter(c, esp, 0x43C130u, 0x5DBEA7u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x94;
    push(c, ecx);
    edx = esp + 0xE8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x1Eu);
    enter(c, esp, 0x4261A0u, 0x5DBEC6u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1E4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1EC) = x0.u[0];
    memory<u32>(esp + 0x1F0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x1Fu);
    memory<u32>(esp + 0x1F8) = x0.u[0];
    memory<u32>(esp + 0x1FC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DBF0Fu);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xE8);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Eu);
    if (zero) goto at5DBF3C;
    ecx = memory<u32>(esp + 0xE4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DBF35u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBF3Cu);  // SizedStoragePool_ReturnBlock
at5DBF3C:
    ecx = memory<u32>(esp + 0x178);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Du);
    if (zero) goto at5DBF69;
    eax = memory<u32>(esp + 0x174);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DBF62u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBF69u);  // SizedStoragePool_ReturnBlock
at5DBF69:
    ecx = memory<u32>(esp + 0xB8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Cu);
    if (zero) goto at5DBF96;
    eax = memory<u32>(esp + 0xB4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DBF8Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBF96u);  // SizedStoragePool_ReturnBlock
at5DBF96:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBFB5;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DBFAEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DBFB5u);  // SizedStoragePool_ReturnBlock
at5DBFB5:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x8C;
    memory<u32>(esp + 0x8C) = ebp;
    memory<u32>(esp + 0x90) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DBFD3u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x88);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x84);
    if (zero) goto at5DBFF7;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCEF090u);  // "_E.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DBFF4u);  // _memcpy
    esp += 0xCu;
at5DBFF7:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x154;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x20u);
    enter(c, esp, 0x469840u, 0x5DC013u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x108;
    memory<u8>(esp + 0x228) = u8(0x21u);
    enter(c, esp, 0x43C130u, 0x5DC02Du);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x84;
    push(c, ecx);
    edx = esp + 0x148;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x22u);
    enter(c, esp, 0x4261A0u, 0x5DC04Cu);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1C4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1CC) = x0.u[0];
    memory<u32>(esp + 0x1D0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 2);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x23u);
    memory<u32>(esp + 0x1D8) = x0.u[0];
    memory<u32>(esp + 0x1DC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DC095u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x148);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x22u);
    if (zero) goto at5DC0C2;
    ecx = memory<u32>(esp + 0x144);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DC0BBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC0C2u);  // SizedStoragePool_ReturnBlock
at5DC0C2:
    ecx = memory<u32>(esp + 0x108);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x21u);
    if (zero) goto at5DC0EF;
    eax = memory<u32>(esp + 0x104);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC0E8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC0EFu);  // SizedStoragePool_ReturnBlock
at5DC0EF:
    ecx = memory<u32>(esp + 0x150);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x20u);
    if (zero) goto at5DC11C;
    eax = memory<u32>(esp + 0x14C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC115u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC11Cu);  // SizedStoragePool_ReturnBlock
at5DC11C:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC13B;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DC134u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC13Bu);  // SizedStoragePool_ReturnBlock
at5DC13B:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DC150u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x50);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x4C);
    if (zero) goto at5DC16E;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCEF084u);  // "_ICH.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DC16Bu);  // _memcpy
    esp += 0xCu;
at5DC16E:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x12C;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x24u);
    enter(c, esp, 0x469840u, 0x5DC18Au);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x160;
    memory<u8>(esp + 0x228) = u8(0x25u);
    enter(c, esp, 0x43C130u, 0x5DC1A4u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x4C;
    push(c, ecx);
    edx = esp + 0x118;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x26u);
    enter(c, esp, 0x4261A0u, 0x5DC1C0u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x194;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x19C) = x0.u[0];
    memory<u32>(esp + 0x1A0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 3);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x27u);
    memory<u32>(esp + 0x1A8) = x0.u[0];
    memory<u32>(esp + 0x1AC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DC209u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x118);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x26u);
    if (zero) goto at5DC236;
    ecx = memory<u32>(esp + 0x114);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DC22Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC236u);  // SizedStoragePool_ReturnBlock
at5DC236:
    ecx = memory<u32>(esp + 0x160);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x25u);
    if (zero) goto at5DC263;
    eax = memory<u32>(esp + 0x15C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC25Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC263u);  // SizedStoragePool_ReturnBlock
at5DC263:
    ecx = memory<u32>(esp + 0x128);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x24u);
    if (zero) goto at5DC290;
    eax = memory<u32>(esp + 0x124);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC289u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC290u);  // SizedStoragePool_ReturnBlock
at5DC290:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC2AF;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DC2A8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC2AFu);  // SizedStoragePool_ReturnBlock
at5DC2AF:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x74;
    memory<u32>(esp + 0x74) = ebp;
    memory<u32>(esp + 0x78) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DC2C4u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x70);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x6C);
    if (zero) goto at5DC2E2;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCEF078u);  // "_ICL.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DC2DFu);  // _memcpy
    esp += 0xCu;
at5DC2E2:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x144;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x28u);
    enter(c, esp, 0x469840u, 0x5DC2FEu);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x138;
    memory<u8>(esp + 0x228) = u8(0x29u);
    enter(c, esp, 0x43C130u, 0x5DC318u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x6C;
    push(c, ecx);
    edx = esp + 0x170;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x2Au);
    enter(c, esp, 0x4261A0u, 0x5DC334u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1B4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1BC) = x0.u[0];
    memory<u32>(esp + 0x1C0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 4);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x2Bu);
    memory<u32>(esp + 0x1C8) = x0.u[0];
    memory<u32>(esp + 0x1CC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DC37Du);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x170);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Au);
    if (zero) goto at5DC3AA;
    ecx = memory<u32>(esp + 0x16C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DC3A3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC3AAu);  // SizedStoragePool_ReturnBlock
at5DC3AA:
    ecx = memory<u32>(esp + 0x138);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x29u);
    if (zero) goto at5DC3D7;
    eax = memory<u32>(esp + 0x134);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC3D0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC3D7u);  // SizedStoragePool_ReturnBlock
at5DC3D7:
    ecx = memory<u32>(esp + 0x140);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x28u);
    if (zero) goto at5DC404;
    eax = memory<u32>(esp + 0x13C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC3FDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC404u);  // SizedStoragePool_ReturnBlock
at5DC404:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC423;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DC41Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC423u);  // SizedStoragePool_ReturnBlock
at5DC423:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x84;
    memory<u32>(esp + 0x84) = ebp;
    memory<u32>(esp + 0x88) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DC441u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x80);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x7C);
    if (zero) goto at5DC462;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCEF06Cu);  // "_ICM.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DC45Fu);  // _memcpy
    esp += 0xCu;
at5DC462:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0xD4;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x2Cu);
    enter(c, esp, 0x469840u, 0x5DC47Eu);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x228) = u8(0x2Du);
    enter(c, esp, 0x43C130u, 0x5DC498u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x7C;
    push(c, ecx);
    edx = esp + 0x168;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x2Eu);
    enter(c, esp, 0x4261A0u, 0x5DC4B4u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1D4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1DC) = x0.u[0];
    memory<u32>(esp + 0x1E0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 5);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x2Fu);
    memory<u32>(esp + 0x1E8) = x0.u[0];
    memory<u32>(esp + 0x1EC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DC4FDu);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x168);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Eu);
    if (zero) goto at5DC52A;
    ecx = memory<u32>(esp + 0x164);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DC523u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC52Au);  // SizedStoragePool_ReturnBlock
at5DC52A:
    ecx = memory<u32>(esp + 0xC0);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Du);
    if (zero) goto at5DC557;
    eax = memory<u32>(esp + 0xBC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC550u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC557u);  // SizedStoragePool_ReturnBlock
at5DC557:
    ecx = memory<u32>(esp + 0xD0);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Cu);
    if (zero) goto at5DC584;
    eax = memory<u32>(esp + 0xCC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC57Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC584u);  // SizedStoragePool_ReturnBlock
at5DC584:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC5A3;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DC59Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC5A3u);  // SizedStoragePool_ReturnBlock
at5DC5A3:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x94;
    memory<u32>(esp + 0x94) = ebp;
    memory<u32>(esp + 0x98) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DC5C1u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x90);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x8C);
    if (zero) goto at5DC5E5;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCEF060u);  // "_ICS.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DC5E2u);  // _memcpy
    esp += 0xCu;
at5DC5E5:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x104;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x30u);
    enter(c, esp, 0x469840u, 0x5DC601u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0xF0;
    memory<u8>(esp + 0x228) = u8(0x31u);
    enter(c, esp, 0x43C130u, 0x5DC61Bu);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x8C;
    push(c, ecx);
    edx = esp + 0xE0;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x32u);
    enter(c, esp, 0x4261A0u, 0x5DC63Au);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1F4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1FC) = x0.u[0];
    memory<u32>(esp + 0x200) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 6);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x33u);
    memory<u32>(esp + 0x208) = x0.u[0];
    memory<u32>(esp + 0x20C) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DC683u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xE0);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x32u);
    if (zero) goto at5DC6B0;
    ecx = memory<u32>(esp + 0xDC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DC6A9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC6B0u);  // SizedStoragePool_ReturnBlock
at5DC6B0:
    ecx = memory<u32>(esp + 0xF0);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x31u);
    if (zero) goto at5DC6DD;
    eax = memory<u32>(esp + 0xEC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC6D6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC6DDu);  // SizedStoragePool_ReturnBlock
at5DC6DD:
    ecx = memory<u32>(esp + 0x100);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x30u);
    if (zero) goto at5DC70A;
    eax = memory<u32>(esp + 0xFC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC703u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC70Au);  // SizedStoragePool_ReturnBlock
at5DC70A:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC729;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DC722u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC729u);  // SizedStoragePool_ReturnBlock
at5DC729:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x4C;
    memory<u32>(esp + 0x4C) = ebp;
    memory<u32>(esp + 0x50) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DC73Eu);  // NativeString_Resize
    esi = memory<u32>(esp + 0x48);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x44);
    if (zero) goto at5DC75C;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCEF058u);  // "_S.tga"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x5DC759u);  // _memcpy
    esp += 0xCu;
at5DC75C:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0xB0;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x34u);
    enter(c, esp, 0x469840u, 0x5DC778u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x120;
    memory<u8>(esp + 0x228) = u8(0x35u);
    enter(c, esp, 0x43C130u, 0x5DC792u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x44;
    push(c, ecx);
    edx = esp + 0x110;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x36u);
    enter(c, esp, 0x4261A0u, 0x5DC7AEu);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x184;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x18C) = x0.u[0];
    memory<u32>(esp + 0x190) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 7);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x37u);
    memory<u32>(esp + 0x198) = x0.u[0];
    memory<u32>(esp + 0x19C) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DC7F7u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x110);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x36u);
    if (zero) goto at5DC824;
    ecx = memory<u32>(esp + 0x10C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DC81Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC824u);  // SizedStoragePool_ReturnBlock
at5DC824:
    ecx = memory<u32>(esp + 0x120);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x35u);
    if (zero) goto at5DC851;
    eax = memory<u32>(esp + 0x11C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC84Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC851u);  // SizedStoragePool_ReturnBlock
at5DC851:
    ecx = memory<u32>(esp + 0xAC);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x34u);
    if (zero) goto at5DC87E;
    eax = memory<u32>(esp + 0xA8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC877u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC87Eu);  // SizedStoragePool_ReturnBlock
at5DC87E:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC89D;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x5DC896u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC89Du);  // SizedStoragePool_ReturnBlock
at5DC89D:
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DC8C7;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DC8C0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC8C7u);  // SizedStoragePool_ReturnBlock
at5DC8C7:
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(esp + 0x20);
    if (eax < memory<u32>(edx + 8)) goto at5DC8D9;
    enter(c, esp, 0xBF6713u, 0x5DC8D9u);  // LIBCRT_unmatched_00bf6713
at5DC8D9:
    memory<u32>(esp + 0x20) += 0x434u;
    memory<u32>(esp + 0x38) += 1;
    ebx = memory<u32>(esp + 0x34);
    ebp = 0;
    goto at5DB812;
at5DC8F1:
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DC902u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DC920;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2098u);  // "map_001_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DC91Du);  // _memcpy
    esp += 0xCu;
at5DC920:
    ecx = memory<u32>(esp + 0xA4);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x38u;
    enter(c, esp, 0xAA7E00u, 0x5DC93Eu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x5DC948u);
    eax = memory<u32>(esp + 0x18);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DC971;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DC96Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DC971u);  // SizedStoragePool_ReturnBlock
at5DC971:
    esi = 0;
at5DC973:
    ecx = memory<u32>(ebx + 0x1F8);
    if (ecx == ebp) goto at5DC9BA;
    eax = memory<u32>(ebx + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at5DC9BA;
    if (ecx == ebp) goto at5DC99F;
    eax = memory<u32>(ebx + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5DC9A4;
at5DC99F:
    enter(c, esp, 0xBF6713u, 0x5DC9A4u);  // LIBCRT_unmatched_00bf6713
at5DC9A4:
    ecx = memory<u32>(ebx + 0x1F8);
    ecx = memory<u32>(ecx + esi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x5DC9B5u);
    esi += 1;
    goto at5DC973;
at5DC9BA:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DC9CFu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DC9ED;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2350u);  // "unlock_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DC9EAu);  // _memcpy
    esp += 0xCu;
at5DC9ED:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x39u;
    enter(c, esp, 0xAA7E00u, 0x5DCA07u);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCA2F;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCA28u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCA2Fu);  // SizedStoragePool_ReturnBlock
at5DCA2F:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCA44u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCA62;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2340u);  // "unlock_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCA5Fu);  // _memcpy
    esp += 0xCu;
at5DCA62:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0x3Au;
    enter(c, esp, 0xAA7E00u, 0x5DCA7Bu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x20) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCAA4;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCA9Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCAA4u);  // SizedStoragePool_ReturnBlock
at5DCAA4:
    ecx = memory<u32>(ebx + 0x20);
    push(c, 1);
    eax = ebx + 0xC;
    push(c, eax);
    enter(c, esp, 0xAA6BC0u, 0x5DCAB2u);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCAC7u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCAE5;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBE2Cu);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCAE2u);  // _memcpy
    esp += 0xCu;
at5DCAE5:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0x3Bu;
    enter(c, esp, 0xAA7E00u, 0x5DCAFEu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x24) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCB27;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCB20u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCB27u);  // SizedStoragePool_ReturnBlock
at5DCB27:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCB3Cu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCB5A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEB288u);  // "noseart_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCB57u);  // _memcpy
    esp += 0xCu;
at5DCB5A:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x3Cu;
    enter(c, esp, 0xAA7E00u, 0x5DCB74u);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCBA0;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCB99u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCBA0u);  // SizedStoragePool_ReturnBlock
at5DCBA0:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCBB5u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCBD3;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2334u);  // "New_5_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCBD0u);  // _memcpy
    esp += 0xCu;
at5DCBD3:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x22C) = 0x3Du;
    enter(c, esp, 0xAA7E00u, 0x5DCBECu);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCC18;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCC11u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCC18u);  // SizedStoragePool_ReturnBlock
at5DCC18:
    push(c, 1);
    push(c, 0xCE3A90u);
    ecx = esi;
    enter(c, esp, 0xABBE50u, 0x5DCC26u);  // GuiText_SetLocalisedCString
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebp;
    memory<u32>(esp + 0x48) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCC3Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebp) goto at5DCC59;
    ecx = memory<u32>(esp + 0x3C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF231Cu);  // "FE.multi_lobby_noseart"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCC56u);  // _memcpy
    esp += 0xCu;
at5DCC59:
    fpu.push(memory<float>(0xCF2318u));
    push(c, 1);
    push(c, ecx);
    edx = esp + 0x44;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x230) = 0x3Eu;
    enter(c, esp, 0xABB000u, 0x5DCC7Cu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x40);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCCA6;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCC9Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCCA6u);  // SizedStoragePool_ReturnBlock
at5DCCA6:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCCBBu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCCD9;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2304u);  // "noseart_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCCD6u);  // _memcpy
    esp += 0xCu;
at5DCCD9:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x22C) = 0x3Fu;
    enter(c, esp, 0xAA7E00u, 0x5DCCF2u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x28) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCD1F;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCD18u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCD1Fu);  // SizedStoragePool_ReturnBlock
at5DCD1F:
    ecx = memory<u32>(ebx + 0x28);
    push(c, 1);
    esi = ebx + 0xC;
    push(c, esi);
    enter(c, esp, 0xAA6BC0u, 0x5DCD2Du);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCD42u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCD60;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF22F4u);  // "noseart_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCD5Du);  // _memcpy
    esp += 0xCu;
at5DCD60:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x22C) = 0x40u;
    enter(c, esp, 0xAA7E00u, 0x5DCD79u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x2C) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCDA6;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCD9Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCDA6u);  // SizedStoragePool_ReturnBlock
at5DCDA6:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCDBBu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCDD9;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF22E8u);  // "chat_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCDD6u);  // _memcpy
    esp += 0xCu;
at5DCDD9:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x41u;
    enter(c, esp, 0xAA7E00u, 0x5DCDF3u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x130) = eax;
    eax = memory<u32>(esp + 0x18);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCE22;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCE1Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCE22u);  // SizedStoragePool_ReturnBlock
at5DCE22:
    push(c, 1);
    push(c, 0x13u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCE37u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCE55;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF22D4u);  // "ChatModeGlobal_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCE52u);  // _memcpy
    esp += 0xCu;
at5DCE55:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x42u;
    enter(c, esp, 0xAA7E00u, 0x5DCE72u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x144) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCE9E;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCE97u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCE9Eu);  // SizedStoragePool_ReturnBlock
at5DCE9E:
    ecx = memory<u32>(ebx + 0x144);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, 0xAA6BC0u, 0x5DCEABu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCEC0u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCEDE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF22C0u);  // "ChatModeUSA_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCEDBu);  // _memcpy
    esp += 0xCu;
at5DCEDE:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x43u;
    enter(c, esp, 0xAA7E00u, 0x5DCEFBu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x148) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCF27;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCF20u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCF27u);  // SizedStoragePool_ReturnBlock
at5DCF27:
    ecx = memory<u32>(ebx + 0x148);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, 0xAA6BC0u, 0x5DCF34u);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCF49u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCF67;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF22ACu);  // "ChatModeIJN_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCF64u);  // _memcpy
    esp += 0xCu;
at5DCF67:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x44u;
    enter(c, esp, 0xAA7E00u, 0x5DCF84u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x14C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCFB0;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DCFA9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DCFB0u);  // SizedStoragePool_ReturnBlock
at5DCFB0:
    ecx = memory<u32>(ebx + 0x14C);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, 0xAA6BC0u, 0x5DCFBDu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DCFD2u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCFF0;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF229Cu);  // "chat_Clipbox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DCFEDu);  // _memcpy
    esp += 0xCu;
at5DCFF0:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x45u;
    enter(c, esp, 0xAA7E00u, 0x5DD00Du);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x1B8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD039;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD032u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD039u);  // SizedStoragePool_ReturnBlock
at5DD039:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD04Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD06C;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEB200u);  // "textbox_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD069u);  // _memcpy
    esp += 0xCu;
at5DD06C:
    ecx = memory<u32>(ebx + 0x1B8);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x46u;
    enter(c, esp, 0xAA7E00u, 0x5DD089u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x134) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD0B5;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD0AEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD0B5u);  // SizedStoragePool_ReturnBlock
at5DD0B5:
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD0CAu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD0E8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF1AACu);  // "MessageTemplate_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD0E5u);  // _memcpy
    esp += 0xCu;
at5DD0E8:
    ecx = memory<u32>(ebx + 0x134);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x47u;
    enter(c, esp, 0xAA7E00u, 0x5DD105u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x1B4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD131;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD12Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD131u);  // SizedStoragePool_ReturnBlock
at5DD131:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD146u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD164;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF228Cu);  // "chat_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD161u);  // _memcpy
    esp += 0xCu;
at5DD164:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x48u;
    enter(c, esp, 0xAA7E00u, 0x5DD181u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x150) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD1AD;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD1A6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD1ADu);  // SizedStoragePool_ReturnBlock
at5DD1AD:
    ecx = memory<u32>(ebx + 0x150);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, 0xAA6BC0u, 0x5DD1BAu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD1CFu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD1ED;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2278u);  // "scroll_back_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD1EAu);  // _memcpy
    esp += 0xCu;
at5DD1ED:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x49u;
    enter(c, esp, 0xAA7E00u, 0x5DD20Au);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x140) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD236;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD22Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD236u);  // SizedStoragePool_ReturnBlock
at5DD236:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD24Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD269;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEE5E0u);  // "scroll_up_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD266u);  // _memcpy
    esp += 0xCu;
at5DD269:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Au;
    enter(c, esp, 0xAA7E00u, 0x5DD286u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x138) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD2B2;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD2ABu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD2B2u);  // SizedStoragePool_ReturnBlock
at5DD2B2:
    ecx = memory<u32>(ebx + 0x138);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, 0xAA6BC0u, 0x5DD2BFu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD2D4u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD2F2;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEE5CCu);  // "scroll_down_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD2EFu);  // _memcpy
    esp += 0xCu;
at5DD2F2:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Bu;
    enter(c, esp, 0xAA7E00u, 0x5DD30Fu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x13C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD33B;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD334u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD33Bu);  // SizedStoragePool_ReturnBlock
at5DD33B:
    ecx = memory<u32>(ebx + 0x13C);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, 0xAA6BC0u, 0x5DD348u);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD35Du);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD37B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2260u);  // "scroll_slider_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD378u);  // _memcpy
    esp += 0xCu;
at5DD37B:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Cu;
    enter(c, esp, 0xAA7E00u, 0x5DD398u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x154) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD3C4;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD3BDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD3C4u);  // SizedStoragePool_ReturnBlock
at5DD3C4:
    ecx = memory<u32>(ebx + 0x154);
    push(c, ebp);
    edi = ebx + 0xC;
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DD3D4u);  // GuiWidget_SetListenerFields
    eax = memory<u32>(ebx + 0x134);
    esi = ebx + 0x158;
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x683790u, 0x5DD3E8u);  // GuiScroller_AttachContent
    ecx = memory<u32>(ebx + 0x140);
    enter(c, esp, 0xAA6740u, 0x5DD3F3u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x154);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x5DD405u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x13C);
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    edx = memory<u32>(ebx + 0x138);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x5C));
    eax = memory<u32>(ebx + 0x154);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    enter(c, esp, 0x683380u, 0x5DD43Cu);  // GuiScroller_AttachScrollBar
    ecx = memory<u32>(ebx + 0x134);
    enter(c, esp, 0xAA6740u, 0x5DD447u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x1B8);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x5DD459u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x38));
    ecx = esi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x5DD47Bu);  // GuiScroller_SetScrollRange
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD490u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD4AE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2254u);  // "event_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD4ABu);  // _memcpy
    esp += 0xCu;
at5DD4AE:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Du;
    enter(c, esp, 0xAA7E00u, 0x5DD4C8u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xB0) = eax;
    eax = memory<u32>(esp + 0x18);
    esi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD4F7;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD4F0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD4F7u);  // SizedStoragePool_ReturnBlock
at5DD4F7:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD50Cu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD52A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2244u);  // "event_Clipbox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD527u);  // _memcpy
    esp += 0xCu;
at5DD52A:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Eu;
    enter(c, esp, 0xAA7E00u, 0x5DD547u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x12C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD573;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD56Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD573u);  // SizedStoragePool_ReturnBlock
at5DD573:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD588u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD5A6;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEB200u);  // "textbox_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD5A3u);  // _memcpy
    esp += 0xCu;
at5DD5A6:
    ecx = memory<u32>(ebx + 0x12C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Fu;
    enter(c, esp, 0xAA7E00u, 0x5DD5C3u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xB4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD5EF;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD5E8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD5EFu);  // SizedStoragePool_ReturnBlock
at5DD5EF:
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD604u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD622;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF1AACu);  // "MessageTemplate_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD61Fu);  // _memcpy
    esp += 0xCu;
at5DD622:
    ecx = memory<u32>(ebx + 0xB4);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x50u;
    enter(c, esp, 0xAA7E00u, 0x5DD63Fu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x128) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD66B;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD664u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD66Bu);  // SizedStoragePool_ReturnBlock
at5DD66B:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD680u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD69E;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2234u);  // "event_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD69Bu);  // _memcpy
    esp += 0xCu;
at5DD69E:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x51u;
    enter(c, esp, 0xAA7E00u, 0x5DD6BBu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xC4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD6E7;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD6E0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD6E7u);  // SizedStoragePool_ReturnBlock
at5DD6E7:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD6FCu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD71A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2278u);  // "scroll_back_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD717u);  // _memcpy
    esp += 0xCu;
at5DD71A:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x52u;
    enter(c, esp, 0xAA7E00u, 0x5DD737u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xC0) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD763;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD75Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD763u);  // SizedStoragePool_ReturnBlock
at5DD763:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD778u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD796;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEE5E0u);  // "scroll_up_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD793u);  // _memcpy
    esp += 0xCu;
at5DD796:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x53u;
    enter(c, esp, 0xAA7E00u, 0x5DD7B3u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xB8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD7DF;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD7D8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD7DFu);  // SizedStoragePool_ReturnBlock
at5DD7DF:
    ecx = memory<u32>(ebx + 0xB8);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DD7ECu);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD801u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD81F;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEE5CCu);  // "scroll_down_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD81Cu);  // _memcpy
    esp += 0xCu;
at5DD81F:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x54u;
    enter(c, esp, 0xAA7E00u, 0x5DD83Cu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xBC) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD868;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD861u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD868u);  // SizedStoragePool_ReturnBlock
at5DD868:
    ecx = memory<u32>(ebx + 0xBC);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DD875u);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD88Au);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD8A8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2260u);  // "scroll_slider_FrameBox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD8A5u);  // _memcpy
    esp += 0xCu;
at5DD8A8:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x55u;
    enter(c, esp, 0xAA7E00u, 0x5DD8C5u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xC8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD8F1;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DD8EAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DD8F1u);  // SizedStoragePool_ReturnBlock
at5DD8F1:
    ecx = memory<u32>(ebx + 0xC8);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DD8FEu);  // GuiWidget_SetListenerFields
    eax = memory<u32>(ebx + 0xB4);
    esi = ebx + 0xCC;
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x683790u, 0x5DD912u);  // GuiScroller_AttachContent
    ecx = memory<u32>(ebx + 0xC0);
    enter(c, esp, 0xAA6740u, 0x5DD91Du);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0xC8);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x5DD92Fu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0xBC);
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    edx = memory<u32>(ebx + 0xB8);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x5C));
    eax = memory<u32>(ebx + 0xC8);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    enter(c, esp, 0x683380u, 0x5DD966u);  // GuiScroller_AttachScrollBar
    ecx = memory<u32>(ebx + 0xB4);
    enter(c, esp, 0xAA6740u, 0x5DD971u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x12C);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x5DD983u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x38));
    ecx = esi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x5DD9A5u);  // GuiScroller_SetScrollRange
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DD9BAu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD9D8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEE604u);  // "Settings_Listbox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DD9D5u);  // _memcpy
    esp += 0xCu;
at5DD9D8:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x56u;
    enter(c, esp, 0xAA7E00u, 0x5DD9F2u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x228) = eax;
    eax = memory<u32>(esp + 0x18);
    esi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDA21;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDA1Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDA21u);  // SizedStoragePool_ReturnBlock
at5DDA21:
    ecx = memory<u32>(ebx + 0x228);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DDA2Eu);  // GuiWidget_SetListenerFields
    eax = memory<u32>(ebx + 0x228);
    { const u32 bits = memory<u32>(0xCEF0B8u); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x141) = u8(1);
    eax = memory<u32>(ebx + 0x228);
    memory<u32>(eax + 0x12C) = x0.u[0];
    { const u32 bits = memory<u32>(0xCEE600u); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    memory<u32>(eax + 0x130) = x0.u[0];
    x0 = {};
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(eax + 0x134) = x0.u[0];
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DDA81u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDA9F;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEF0ECu);  // "setting_name_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DDA9Cu);  // _memcpy
    esp += 0xCu;
at5DDA9F:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x57u;
    enter(c, esp, 0xAA7E00u, 0x5DDAB9u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x218) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDAE5;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDADEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDAE5u);  // SizedStoragePool_ReturnBlock
at5DDAE5:
    ecx = memory<u32>(ebx + 0x218);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, 0x5DDAF3u);
    push(c, 1);
    push(c, 0x12u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DDB08u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDB26;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEEFDCu);  // "setting_value_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DDB23u);  // _memcpy
    esp += 0xCu;
at5DDB26:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x58u;
    enter(c, esp, 0xAA7E00u, 0x5DDB40u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x21C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDB6C;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDB65u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDB6Cu);  // SizedStoragePool_ReturnBlock
at5DDB6C:
    ecx = memory<u32>(ebx + 0x21C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, 0x5DDB7Au);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DDB8Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDBAD;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEF0BCu);  // "scroll_left_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DDBAAu);  // _memcpy
    esp += 0xCu;
at5DDBAD:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x59u;
    enter(c, esp, 0xAA7E00u, 0x5DDBC7u);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x220) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDBF3;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDBECu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDBF3u);  // SizedStoragePool_ReturnBlock
at5DDBF3:
    ecx = memory<u32>(ebx + 0x220);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, 0xAA6BC0u, 0x5DDC00u);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, 0x41DD40u, 0x5DDC15u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDC33;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEF0D0u);  // "scroll_right_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DDC30u);  // _memcpy
    esp += 0xCu;
at5DDC33:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x5Au;
    enter(c, esp, 0xAA7E00u, 0x5DDC4Du);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x224) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDC79;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDC72u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDC79u);  // SizedStoragePool_ReturnBlock
at5DDC79:
    ecx = memory<u32>(ebx + 0x224);
    push(c, ebp);
    eax = ebx + 0xC;
    push(c, eax);
    enter(c, esp, 0xAA6BC0u, 0x5DDC89u);  // GuiWidget_SetListenerFields
    eax = memory<u32>(0xE198ACu);
    esi = memory<u32>(eax + 0x5C);
    edi = memory<u32>(esi + 0x28);
    esi += 0x24u;
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x38) = 1;
    if (carry || zero) goto at5DDCA9;
    enter(c, esp, 0xBF6713u, 0x5DDCA9u);  // LIBCRT_unmatched_00bf6713
at5DDCA9:
    memory<u32>(esp + 0x14) = esi;
    memory<u32>(esp + 0x18) = edi;
at5DDCB1:
    ecx = memory<u32>(0xE198ACu);
    esi = memory<u32>(ecx + 0x5C);
    edi = memory<u32>(esi + 0x2C);
    esi += 0x24u;
    if (memory<u32>(esi + 4) <= edi) goto at5DDCCA;
    enter(c, esp, 0xBF6713u, 0x5DDCCAu);  // LIBCRT_unmatched_00bf6713
at5DDCCA:
    eax = memory<u32>(esp + 0x14);
    if (eax == ebp) goto at5DDCD6;
    if (eax == esi) goto at5DDCDB;
at5DDCD6:
    enter(c, esp, 0xBF6713u, 0x5DDCDBu);  // LIBCRT_unmatched_00bf6713
at5DDCDB:
    push(c, 0xCF2098u);  // "map_001_Icon"
    ecx = esp + 0x48;
    enter(c, esp, 0x41E870u, 0x5DDCE9u);  // NativeString_Assign
    if (memory<u32>(esp + 0x18) == edi) goto at5DEB89;
    ecx = memory<u32>(ebx + 0x18);
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x4C;
    push(c, edx);
    memory<u32>(esp + 0x230) = 0x5Bu;
    enter(c, esp, 0xAA7E00u, 0x5DDD0Eu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAAB4C0u, 0x5DDD15u);  // GuiWidget_CloneSubtree
    memory<u32>(esp + 0x34) = eax;
    eax = esp + 0x34;
    esi = ebx + 0x240;
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x43DCA0u, 0x5DDD2Bu);
    eax = memory<u32>(esp + 0x48);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DDD55;
    ecx = memory<u32>(esp + 0x44);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDD4Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDD55u);  // SizedStoragePool_ReturnBlock
at5DDD55:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at5DDD62;
    enter(c, esp, 0xBF6713u, 0x5DDD62u);  // LIBCRT_unmatched_00bf6713
at5DDD62:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi;
    memory<u32>(esp + 0x208) = edi;
    if (!carry && !zero) goto at5DDD78;
    if (eax >= memory<u32>(esi + 4)) goto at5DDD7D;
at5DDD78:
    enter(c, esp, 0xBF6713u, 0x5DDD7Du);  // LIBCRT_unmatched_00bf6713
at5DDD7D:
    esi = edi - 4;
    if (esi < memory<u32>(ebp + 8)) goto at5DDD8A;
    enter(c, esp, 0xBF6713u, 0x5DDD8Au);  // LIBCRT_unmatched_00bf6713
at5DDD8A:
    esi = memory<u32>(esi);
    push(c, 0xCEEDECu);  // "map_Icon"
    ecx = esp + 0x90;
    enter(c, esp, 0x41E870u, 0x5DDD9Du);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = esp + 0x120;
    memory<u32>(esp + 0x228) = 0x5Cu;
    enter(c, esp, 0x4260B0u, 0x5DDDB9u);  // NativeString_FromInt
    edx = esp + 0x8C;
    push(c, edx);
    ecx = esp + 0xAC;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x5Du);
    enter(c, esp, 0x4261A0u, 0x5DDDD8u);  // NativeString_Concat
    edx = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(edx + 0x2C);
    ecx = esi;
    memory<u8>(esp + 0x228) = u8(0x5Eu);
    enter(c, esp, eax, 0x5DDDEAu);
    eax = memory<u32>(esp + 0xAC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x5Du);
    if (zero) goto at5DDE17;
    ecx = memory<u32>(esp + 0xA8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDE10u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDE17u);  // SizedStoragePool_ReturnBlock
at5DDE17:
    ecx = memory<u32>(esp + 0x120);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x5Cu);
    if (zero) goto at5DDE44;
    eax = memory<u32>(esp + 0x11C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DDE3Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDE44u);  // SizedStoragePool_ReturnBlock
at5DDE44:
    ecx = memory<u32>(esp + 0x90);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DDE73;
    eax = memory<u32>(esp + 0x8C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DDE6Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDE73u);  // SizedStoragePool_ReturnBlock
at5DDE73:
    push(c, 0xCF2098u);  // "map_001_Icon"
    ecx = esp + 0x80;
    enter(c, esp, 0x41E870u, 0x5DDE84u);  // NativeString_Assign
    ecx = esp + 0x20C;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x84;
    push(c, edx);
    memory<u32>(esp + 0x230) = 0x5Fu;
    enter(c, esp, 0xAA7E00u, 0x5DDEA9u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x5DDEB0u);  // GuiWidget_GetResolvedPosition
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0xAA8240u, 0x5DDEB8u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x80);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DDEE1;
    ecx = memory<u32>(esp + 0x7C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDEDAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDEE1u);  // SizedStoragePool_ReturnBlock
at5DDEE1:
    push(c, 0xCE7898u);
    ecx = esp + 0x70;
    enter(c, esp, 0x41E870u, 0x5DDEEFu);  // NativeString_Assign
    edi = memory<u32>(esp + 0x14);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0x60u;
    if (!zero) goto at5DDF07;
    enter(c, esp, 0xBF6713u, 0x5DDF07u);  // LIBCRT_unmatched_00bf6713
at5DDF07:
    ebp = memory<u32>(esp + 0x18);
    if (ebp < memory<u32>(edi + 8)) goto at5DDF1F;
    enter(c, esp, 0xBF6713u, 0x5DDF15u);  // LIBCRT_unmatched_00bf6713
    if (ebp < memory<u32>(edi + 8)) goto at5DDF1F;
    enter(c, esp, 0xBF6713u, 0x5DDF1Fu);  // LIBCRT_unmatched_00bf6713
at5DDF1F:
    push(c, 0x7FFFFFFFu);
    push(c, 0x7FFFFFFFu);
    eax = esp + 0x74;
    edi = ebp + 0x20;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x467CF0u, 0x5DDF38u);  // NativeString_ReverseFindHeader
    eax += 1;
    push(c, eax);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x469840u, 0x5DDF48u);  // NativeString_Substring
    eax = memory<u32>(esp + 0x70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DDF6F;
    ecx = memory<u32>(esp + 0x6C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DDF68u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DDF6Fu);  // SizedStoragePool_ReturnBlock
at5DDF6F:
    eax = memory<u32>(esp + 0x28);
    if (eax == 0) goto at5DDF8F;
    push(c, 0xCE7888u);  // ".scn"
    push(c, eax);
    enter(c, esp, 0xBF9440u, 0x5DDF82u);  // _strstr
    esp += 8;
    if (eax == 0) goto at5DDF8F;
    eax -= memory<u32>(esp + 0x28);
    goto at5DDF92;
at5DDF8F:
    eax |= 0xFFFFFFFFu;
at5DDF92:
    push(c, eax);
    push(c, 0);
    edx = esp + 0x114;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, 0x469840u, 0x5DDFA6u);  // NativeString_Substring
    edi = eax;
    eax = esp + 0x24;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x63u);
    if (zero) goto at5DDFE1;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0x41DD40u, 0x5DDFC6u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at5DDFE1;
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x28);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5DDFDEu);  // _memcpy
    esp += 0xCu;
at5DDFE1:
    ecx = memory<u32>(esp + 0x110);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE00E;
    eax = memory<u32>(esp + 0x10C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE007u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE00Eu);  // SizedStoragePool_ReturnBlock
at5DE00E:
    push(c, 0xCF2360u);  // "guidefault_noalpha.mshd"
    ecx = esp + 0x50;
    enter(c, esp, 0x41E870u, 0x5DE01Cu);  // NativeString_Assign
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0x228) = u8(0x64u);
    enter(c, esp, 0xAB4630u, 0x5DE030u);  // GuiIcon_SetShaderName
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE057;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE050u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE057u);  // SizedStoragePool_ReturnBlock
at5DE057:
    push(c, 0xCEF0B0u);  // "_C.tga"
    ecx = esp + 0x88;
    enter(c, esp, 0x41E870u, 0x5DE068u);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0xE4;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x65u);
    enter(c, esp, 0x469840u, 0x5DE085u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0xF0;
    memory<u8>(esp + 0x228) = u8(0x66u);
    enter(c, esp, 0x43C130u, 0x5DE09Fu);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x84;
    push(c, ecx);
    edx = esp + 0x100;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x67u);
    enter(c, esp, 0x4261A0u, 0x5DE0BEu);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x184;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x18C) = x0.u[0];
    memory<u32>(esp + 0x190) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x68u);
    memory<u32>(esp + 0x198) = x0.u[0];
    memory<u32>(esp + 0x19C) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DE107u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x100);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x67u);
    if (zero) goto at5DE134;
    ecx = memory<u32>(esp + 0xFC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE12Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE134u);  // SizedStoragePool_ReturnBlock
at5DE134:
    ecx = memory<u32>(esp + 0xF0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x66u);
    if (zero) goto at5DE161;
    eax = memory<u32>(esp + 0xEC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE15Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE161u);  // SizedStoragePool_ReturnBlock
at5DE161:
    ecx = memory<u32>(esp + 0xE0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x65u);
    if (zero) goto at5DE18E;
    eax = memory<u32>(esp + 0xDC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE187u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE18Eu);  // SizedStoragePool_ReturnBlock
at5DE18E:
    ecx = memory<u32>(esp + 0x88);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE1BB;
    eax = memory<u32>(esp + 0x84);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE1B4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE1BBu);  // SizedStoragePool_ReturnBlock
at5DE1BB:
    push(c, 0xCEF098u);  // "_D.tga"
    ecx = esp + 0x98;
    enter(c, esp, 0x41E870u, 0x5DE1CCu);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x16C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x69u);
    enter(c, esp, 0x469840u, 0x5DE1E9u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x228) = u8(0x6Au);
    enter(c, esp, 0x43C130u, 0x5DE203u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x94;
    push(c, ecx);
    edx = esp + 0xD0;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x6Bu);
    enter(c, esp, 0x4261A0u, 0x5DE222u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1F4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1FC) = x0.u[0];
    memory<u32>(esp + 0x200) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x6Cu);
    memory<u32>(esp + 0x208) = x0.u[0];
    memory<u32>(esp + 0x20C) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DE26Bu);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xD0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Bu);
    if (zero) goto at5DE298;
    ecx = memory<u32>(esp + 0xCC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE291u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE298u);  // SizedStoragePool_ReturnBlock
at5DE298:
    ecx = memory<u32>(esp + 0xC0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Au);
    if (zero) goto at5DE2C5;
    eax = memory<u32>(esp + 0xBC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE2BEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE2C5u);  // SizedStoragePool_ReturnBlock
at5DE2C5:
    ecx = memory<u32>(esp + 0x168);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x69u);
    if (zero) goto at5DE2F2;
    eax = memory<u32>(esp + 0x164);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE2EBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE2F2u);  // SizedStoragePool_ReturnBlock
at5DE2F2:
    ecx = memory<u32>(esp + 0x98);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE31F;
    eax = memory<u32>(esp + 0x94);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE318u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE31Fu);  // SizedStoragePool_ReturnBlock
at5DE31F:
    push(c, 0xCEF090u);  // "_E.tga"
    ecx = esp + 0x78;
    enter(c, esp, 0x41E870u, 0x5DE32Du);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x6Du);
    enter(c, esp, 0x469840u, 0x5DE34Au);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x138;
    memory<u8>(esp + 0x228) = u8(0x6Eu);
    enter(c, esp, 0x43C130u, 0x5DE364u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x74;
    push(c, ecx);
    edx = esp + 0x140;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x6Fu);
    enter(c, esp, 0x4261A0u, 0x5DE380u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1D4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1DC) = x0.u[0];
    memory<u32>(esp + 0x1E0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 2);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x70u);
    memory<u32>(esp + 0x1E8) = x0.u[0];
    memory<u32>(esp + 0x1EC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DE3C9u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x140);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Fu);
    if (zero) goto at5DE3F6;
    ecx = memory<u32>(esp + 0x13C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE3EFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE3F6u);  // SizedStoragePool_ReturnBlock
at5DE3F6:
    ecx = memory<u32>(esp + 0x138);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Eu);
    if (zero) goto at5DE423;
    eax = memory<u32>(esp + 0x134);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE41Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE423u);  // SizedStoragePool_ReturnBlock
at5DE423:
    ecx = memory<u32>(esp + 0x170);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Du);
    if (zero) goto at5DE450;
    eax = memory<u32>(esp + 0x16C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE449u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE450u);  // SizedStoragePool_ReturnBlock
at5DE450:
    ecx = memory<u32>(esp + 0x78);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE477;
    eax = memory<u32>(esp + 0x74);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE470u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE477u);  // SizedStoragePool_ReturnBlock
at5DE477:
    push(c, 0xCEF084u);  // "_ICH.tga"
    ecx = esp + 0xA0;
    enter(c, esp, 0x41E870u, 0x5DE488u);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x11C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x71u);
    enter(c, esp, 0x469840u, 0x5DE4A5u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x160;
    memory<u8>(esp + 0x228) = u8(0x72u);
    enter(c, esp, 0x43C130u, 0x5DE4BFu);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x9C;
    push(c, ecx);
    edx = esp + 0x128;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x73u);
    enter(c, esp, 0x4261A0u, 0x5DE4DEu);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1B4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1BC) = x0.u[0];
    memory<u32>(esp + 0x1C0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 3);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x74u);
    memory<u32>(esp + 0x1C8) = x0.u[0];
    memory<u32>(esp + 0x1CC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DE527u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x128);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x73u);
    if (zero) goto at5DE554;
    ecx = memory<u32>(esp + 0x124);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE54Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE554u);  // SizedStoragePool_ReturnBlock
at5DE554:
    ecx = memory<u32>(esp + 0x160);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x72u);
    if (zero) goto at5DE581;
    eax = memory<u32>(esp + 0x15C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE57Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE581u);  // SizedStoragePool_ReturnBlock
at5DE581:
    ecx = memory<u32>(esp + 0x118);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x71u);
    if (zero) goto at5DE5AE;
    eax = memory<u32>(esp + 0x114);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE5A7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE5AEu);  // SizedStoragePool_ReturnBlock
at5DE5AE:
    ecx = memory<u32>(esp + 0xA0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE5DB;
    eax = memory<u32>(esp + 0x9C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE5D4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE5DBu);  // SizedStoragePool_ReturnBlock
at5DE5DB:
    push(c, 0xCEF078u);  // "_ICL.tga"
    ecx = esp + 0x68;
    enter(c, esp, 0x41E870u, 0x5DE5E9u);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x14C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x75u);
    enter(c, esp, 0x469840u, 0x5DE606u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x108;
    memory<u8>(esp + 0x228) = u8(0x76u);
    enter(c, esp, 0x43C130u, 0x5DE620u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x64;
    push(c, ecx);
    edx = esp + 0x150;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x77u);
    enter(c, esp, 0x4261A0u, 0x5DE63Cu);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x194;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x19C) = x0.u[0];
    memory<u32>(esp + 0x1A0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 4);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x78u);
    memory<u32>(esp + 0x1A8) = x0.u[0];
    memory<u32>(esp + 0x1AC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DE685u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x150);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x77u);
    if (zero) goto at5DE6B2;
    ecx = memory<u32>(esp + 0x14C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE6ABu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE6B2u);  // SizedStoragePool_ReturnBlock
at5DE6B2:
    ecx = memory<u32>(esp + 0x108);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x76u);
    if (zero) goto at5DE6DF;
    eax = memory<u32>(esp + 0x104);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE6D8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE6DFu);  // SizedStoragePool_ReturnBlock
at5DE6DF:
    ecx = memory<u32>(esp + 0x148);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x75u);
    if (zero) goto at5DE70C;
    eax = memory<u32>(esp + 0x144);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE705u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE70Cu);  // SizedStoragePool_ReturnBlock
at5DE70C:
    ecx = memory<u32>(esp + 0x68);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE733;
    eax = memory<u32>(esp + 0x64);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE72Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE733u);  // SizedStoragePool_ReturnBlock
at5DE733:
    push(c, 0xCEF06Cu);  // "_ICM.tga"
    ecx = esp + 0x30;
    enter(c, esp, 0x41E870u, 0x5DE741u);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0xEC;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x79u);
    enter(c, esp, 0x469840u, 0x5DE75Eu);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x178;
    memory<u8>(esp + 0x228) = u8(0x7Au);
    enter(c, esp, 0x43C130u, 0x5DE778u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x2C;
    push(c, ecx);
    edx = esp + 0xB8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x7Bu);
    enter(c, esp, 0x4261A0u, 0x5DE794u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1C4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1CC) = x0.u[0];
    memory<u32>(esp + 0x1D0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 5);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x7Cu);
    memory<u32>(esp + 0x1D8) = x0.u[0];
    memory<u32>(esp + 0x1DC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DE7DDu);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xB8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Bu);
    if (zero) goto at5DE80A;
    ecx = memory<u32>(esp + 0xB4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE803u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE80Au);  // SizedStoragePool_ReturnBlock
at5DE80A:
    ecx = memory<u32>(esp + 0x178);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Au);
    if (zero) goto at5DE837;
    eax = memory<u32>(esp + 0x174);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE830u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE837u);  // SizedStoragePool_ReturnBlock
at5DE837:
    ecx = memory<u32>(esp + 0xE8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x79u);
    if (zero) goto at5DE864;
    eax = memory<u32>(esp + 0xE4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE85Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE864u);  // SizedStoragePool_ReturnBlock
at5DE864:
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE88B;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE884u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE88Bu);  // SizedStoragePool_ReturnBlock
at5DE88B:
    push(c, 0xCEF060u);  // "_ICS.tga"
    ecx = esp + 0x40;
    enter(c, esp, 0x41E870u, 0x5DE899u);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x184;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x7Du);
    enter(c, esp, 0x469840u, 0x5DE8B6u);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0xD8;
    memory<u8>(esp + 0x228) = u8(0x7Eu);
    enter(c, esp, 0x43C130u, 0x5DE8D0u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x3C;
    push(c, ecx);
    edx = esp + 0x158;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x7Fu);
    enter(c, esp, 0x4261A0u, 0x5DE8ECu);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1E4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1EC) = x0.u[0];
    memory<u32>(esp + 0x1F0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 6);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x80u);
    memory<u32>(esp + 0x1F8) = x0.u[0];
    memory<u32>(esp + 0x1FC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DE935u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x158);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Fu);
    if (zero) goto at5DE962;
    ecx = memory<u32>(esp + 0x154);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DE95Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE962u);  // SizedStoragePool_ReturnBlock
at5DE962:
    ecx = memory<u32>(esp + 0xD8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Eu);
    if (zero) goto at5DE98F;
    eax = memory<u32>(esp + 0xD4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE988u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE98Fu);  // SizedStoragePool_ReturnBlock
at5DE98F:
    ecx = memory<u32>(esp + 0x180);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Du);
    if (zero) goto at5DE9BC;
    eax = memory<u32>(esp + 0x17C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE9B5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE9BCu);  // SizedStoragePool_ReturnBlock
at5DE9BC:
    ecx = memory<u32>(esp + 0x40);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE9E3;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DE9DCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DE9E3u);  // SizedStoragePool_ReturnBlock
at5DE9E3:
    push(c, 0xCEF058u);  // "_S.tga"
    ecx = esp + 0x58;
    enter(c, esp, 0x41E870u, 0x5DE9F1u);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0xFC;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x81u);
    enter(c, esp, 0x469840u, 0x5DEA0Eu);  // NativeString_Substring
    push(c, eax);
    edx = 0xCEF0A0u;  // "gui/radarshots/"
    ecx = esp + 0x130;
    memory<u8>(esp + 0x228) = u8(0x82u);
    enter(c, esp, 0x43C130u, 0x5DEA28u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x54;
    push(c, ecx);
    edx = esp + 0xC8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x83u);
    enter(c, esp, 0x4261A0u, 0x5DEA44u);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1A4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1AC) = x0.u[0];
    memory<u32>(esp + 0x1B0) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 7);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x84u);
    memory<u32>(esp + 0x1B8) = x0.u[0];
    memory<u32>(esp + 0x1BC) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x5DEA8Du);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xC8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x83u);
    if (zero) goto at5DEABA;
    ecx = memory<u32>(esp + 0xC4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DEAB3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DEABAu);  // SizedStoragePool_ReturnBlock
at5DEABA:
    ecx = memory<u32>(esp + 0x130);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x82u);
    if (zero) goto at5DEAE7;
    eax = memory<u32>(esp + 0x12C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DEAE0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DEAE7u);  // SizedStoragePool_ReturnBlock
at5DEAE7:
    ecx = memory<u32>(esp + 0xF8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x81u);
    if (zero) goto at5DEB14;
    eax = memory<u32>(esp + 0xF4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DEB0Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DEB14u);  // SizedStoragePool_ReturnBlock
at5DEB14:
    ecx = memory<u32>(esp + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DEB3B;
    eax = memory<u32>(esp + 0x54);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DEB34u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DEB3Bu);  // SizedStoragePool_ReturnBlock
at5DEB3B:
    ecx = memory<u32>(esp + 0x28);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DEB65;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5DEB5Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DEB65u);  // SizedStoragePool_ReturnBlock
at5DEB65:
    edx = memory<u32>(esp + 0x14);
    if (ebp < memory<u32>(edx + 8)) goto at5DEB73;
    enter(c, esp, 0xBF6713u, 0x5DEB73u);  // LIBCRT_unmatched_00bf6713
at5DEB73:
    memory<u32>(esp + 0x38) += 1;
    ebp += 0x434u;
    memory<u32>(esp + 0x18) = ebp;
    ebp = 0;
    goto at5DDCB1;
at5DEB89:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    eax = esp + 0x48;
    push(c, eax);
    memory<u32>(esp + 0x22C) = 0x85u;
    enter(c, esp, 0xAA7E00u, 0x5DEBA3u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x5DEBADu);
    eax = memory<u32>(esp + 0x48);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DEBD6;
    ecx = memory<u32>(esp + 0x44);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DEBCFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DEBD6u);  // SizedStoragePool_ReturnBlock
at5DEBD6:
    esi = 0;
    goto at5DEBE0;
at5DEBE0:
    ecx = memory<u32>(ebx + 0x244);
    if (ecx == ebp) goto at5DEC27;
    eax = memory<u32>(ebx + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at5DEC27;
    if (ecx == ebp) goto at5DEC0C;
    eax = memory<u32>(ebx + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5DEC11;
at5DEC0C:
    enter(c, esp, 0xBF6713u, 0x5DEC11u);  // LIBCRT_unmatched_00bf6713
at5DEC11:
    ecx = memory<u32>(ebx + 0x244);
    ecx = memory<u32>(ecx + esi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, 0x5DEC22u);
    esi += 1;
    goto at5DEBE0;
at5DEC27:
    push(c, 0xCF2218u);  // "selected_description_Text"
    ecx = esp + 0x50;
    enter(c, esp, 0x41E870u, 0x5DEC35u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x18);
    memory<u32>(esp + 0x22C) = 0x86u;
    enter(c, esp, 0xAA7E00u, 0x5DEC4Fu);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x22C) = eax;
    eax = memory<u32>(esp + 0x50);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DEC7B;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5DEC74u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5DEC7Bu);  // SizedStoragePool_ReturnBlock
at5DEC7B:
    ecx = memory<u32>(esp + 0x21C);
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
    {0x5DB050, "auto_network", "MultiGameLobbyScreen_BindWidgets", enter_5DB050},
};
const bool installed = install(rows);
}  // namespace
}
