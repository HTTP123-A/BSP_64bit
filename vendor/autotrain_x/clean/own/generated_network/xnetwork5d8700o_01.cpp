// xnetwork5d8700o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d8700o_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5d8700o {
namespace {
// 5E51D0
// to be polished: plain form, because: plain form asked for
void enter_5E51D0(Cpu& c) {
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
    push(c, 0xC750B0u);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    eax = memory<u32>(0xF8A2FCu);
    esp -= 0x44u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    push(c, edi);
    edi = ecx;
    if (zero) goto at5E5202;
    memory<u8>(eax + 0x75) = u8(u8(ebx));
at5E5202:
    ecx = memory<u32>(0xE198B4u);
    push(c, ebx);
    push(c, 4);
    enter(c, esp, 0x687860u, 0x5E5210u);  // MenuManager_HasScreen
    if (u8(eax) != 0) goto at5E534B;
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x40;
    enter(c, esp, 0x41E870u, 0x5E5226u);  // NativeString_Assign
    eax = memory<u32>(0xE188A8u);
    { const u8 left = memory<u8>(eax + 0x218C), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = ebx;
    if (zero) goto at5E5245;
    push(c, 0xCF2554u);  // "FE.main_skirmish_title|. - |"
    ecx = esp + 0x40;
    enter(c, esp, 0x41E350u, 0x5E5245u);  // NativeString_AssignCString
at5E5245:
    ecx = memory<u32>(0xE19564u);
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x1C) = 2;
    enter(c, esp, 0x576B10u, 0x5E525Cu);  // MultiLobbyOptionRegistry_GetSingleton
    edx = esp + 0x14;
    push(c, edx);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax + 0x10;
    enter(c, esp, 0x575E80u, 0x5E526Eu);
    ecx = eax;
    enter(c, esp, 0x5732C0u, 0x5E5275u);
    edx = memory<u32>(eax);
    push(c, edx);
    ecx = esp + 0x38;
    enter(c, esp, 0x41E870u, 0x5E5281u);  // NativeString_Assign
    esi = memory<u32>(esp + 0x34);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x5C) = u8(1);
    if (zero) goto at5E52B7;
    eax = memory<u32>(esp + 0x3C);
    ebp = eax;
    push(c, 1);
    eax += esi;
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, 0x41DD40u, 0x5E52A2u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x38);
    ecx = memory<u32>(esp + 0x40);
    push(c, esi);
    push(c, eax);
    ecx += ebp;
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0x5E52B4u);  // _memcpy
    esp += 0xCu;
at5E52B7:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x5C) = u8(u8(ebx));
    if (zero) goto at5E52D6;
    push(c, 1);
    esi += 1;
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E52CFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E52D6u);  // SizedStoragePool_ReturnBlock
at5E52D6:
    ebp = memory<u32>(esp + 0x40);
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    eax = ebp;
    if (!zero) goto at5E52E5;
    eax = 0xE19605u;
at5E52E5:
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, 0x41E870u, 0x5E52EFu);  // NativeString_Assign
    edx = esp + 0x34;
    push(c, edx);
    edx = 0;
    push(c, ebx);
    ecx = edx + 0xA;
    memory<u8>(esp + 0x64) = u8(2);
    enter(c, esp, 0x518D60u, 0x5E5304u);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x5C) = u8(u8(ebx));
    if (zero) goto at5E5327;
    ecx = memory<u32>(esp + 0x34);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E5320u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E5327u);  // SizedStoragePool_ReturnBlock
at5E5327:
    esi |= 0xFFFFFFFFu;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = esi;
    if (zero) goto at5E534E;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x5E5342u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E5349u);  // SizedStoragePool_ReturnBlock
    goto at5E534E;
at5E534B:
    esi |= 0xFFFFFFFFu;
at5E534E:
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edi + 0x130);
    edx = memory<u32>(ecx);
    { const u8 left = memory<u8>(eax + 0x218C), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (!zero) goto at5E536D;
    push(c, 1);
    enter(c, esp, eax, 0x5E536Au);
    push(c, ebx);
    goto at5E5372;
at5E536D:
    push(c, ebx);
    enter(c, esp, eax, 0x5E5370u);
    push(c, 1);
at5E5372:
    ecx = memory<u32>(edi + 0xB0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, 0x5E537Fu);
    ecx = memory<u32>(0xE198B4u);
    ecx = memory<u32>(ecx + 0x54);
    enter(c, esp, 0x5CE750u, 0x5E538Du);
    eax = memory<u32>(0xE188A8u);
    if (memory<u8>(eax + 0x218C) == u8(ebx)) goto at5E53B0;
    ecx = memory<u32>(eax + 0x18C8);
    push(c, 1);
    push(c, 1);
    push(c, ecx);
    ecx = eax + 0x1EF0;
    enter(c, esp, 0x771DD0u, 0x5E53B0u);  // Session_RequestPlayerReady
at5E53B0:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebx;
    memory<u32>(esp + 0x30) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E53C5u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebx) goto at5E53E3;
    edx = memory<u32>(esp + 0x24);
    edx += 1;
    push(c, edx);
    push(c, 0xCF21C0u);  // "Players_Listbox"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E53E0u);  // _memcpy
    esp += 0xCu;
at5E53E3:
    ecx = memory<u32>(edi + 0x14);
    push(c, 1);
    eax = esp + 0x28;
    push(c, eax);
    memory<u32>(esp + 0x64) = 3;
    enter(c, esp, 0xAA7E00u, 0x5E53FAu);  // GuiWidget_FindChildByName
    memory<u32>(edi + 0xA8) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = esi;
    if (zero) goto at5E5423;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E541Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E5423u);  // SizedStoragePool_ReturnBlock
at5E5423:
    eax = memory<u32>(edi + 0xA8);
    fpu.push(memory<float>(0xCF2550u));
    { const u32 bits = memory<u32>(0xCF254Cu); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x149) = u8(u8(ebx));
    eax = memory<u32>(edi + 0xA8);
    memory<u32>(eax + 0x12C) = x0.u[0];
    { const u32 bits = memory<u32>(0xCF2548u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x130) = x0.u[0];
    x0 = {};
    push(c, ebx);
    push(c, ecx);
    memory<u32>(eax + 0x134) = x0.u[0];
    memory<float>(esp) = float(fpu.pop());
    ecx = memory<u32>(edi + 0xA8);
    enter(c, esp, 0xA9CEB0u, 0x5E5476u);  // GuiListbox_SetField124
    eax = memory<u32>(edi + 0xA8);
    { const u32 bits = memory<u32>(0xCF2548u); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x34;
    memory<u32>(eax + 0x128) = x0.u[0];
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x38) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E54A1u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebx) goto at5E54BF;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2538u);  // "Player1_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E54BCu);  // _memcpy
    esp += 0xCu;
at5E54BF:
    ecx = memory<u32>(edi + 0xA8);
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    memory<u32>(esp + 0x64) = 4;
    enter(c, esp, 0xAA7E00u, 0x5E54D9u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = esi;
    if (zero) goto at5E54FE;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E54F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E54FEu);  // SizedStoragePool_ReturnBlock
at5E54FE:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, 0x5E550Au);
    memory<u32>(esp + 0x14) = ebx;
    esi = edi + 0x250;
at5E5514:
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, 0xAAB4C0u, 0x5E551Cu);  // GuiWidget_CloneSubtree
    ecx = ebp;
    memory<u32>(esi) = eax;
    enter(c, esp, 0xAA6740u, 0x5E5525u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = ebp;
    fpu.push(memory<s32>(esp + 0x14));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<double>(0xD7A258u));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x1C) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x20));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, 0xAA67F0u, 0x5E5563u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(esp + 0x1C));
    ecx = memory<u32>(esi);
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = esp + 0x44;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    push(c, eax);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0xAA7DC0u, 0x5E55A7u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esi);
    { const u32 bits = memory<u32>(0xCF2534u); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x78) = u8(1);
    eax = memory<u32>(esi);
    push(c, 1);
    memory<u32>(eax + 0x30) = x0.u[0];
    x0 = {};
    push(c, 0x10u);
    ecx = esp + 0x3C;
    memory<u32>(eax + 0x34) = x0.u[0];
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E55D9u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x38);
    if (eax == ebx) goto at5E55F7;
    ecx = memory<u32>(esp + 0x34);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2108u);  // "player_name_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E55F4u);  // _memcpy
    esp += 0xCu;
at5E55F7:
    ecx = memory<u32>(esi);
    push(c, ebx);
    push(c, 0xCE3A0Cu);
    push(c, 1);
    edx = esp + 0x40;
    push(c, edx);
    memory<u32>(esp + 0x6C) = 5;
    enter(c, esp, 0xAA7E00u, 0x5E5613u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABBE50u, 0x5E561Au);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E5641;
    ecx = memory<u32>(esp + 0x34);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E563Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E5641u);  // SizedStoragePool_ReturnBlock
at5E5641:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebx;
    memory<u32>(esp + 0x48) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E5656u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebx) goto at5E5674;
    ecx = memory<u32>(esp + 0x3C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF211Cu);  // "player_tag_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E5671u);  // _memcpy
    esp += 0xCu;
at5E5674:
    ecx = memory<u32>(esi);
    push(c, ebx);
    push(c, 0xCE3A0Cu);
    push(c, 1);
    edx = esp + 0x48;
    push(c, edx);
    memory<u32>(esp + 0x6C) = 6;
    enter(c, esp, 0xAA7E00u, 0x5E5690u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABBE50u, 0x5E5697u);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esp + 0x40);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E56BE;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E56B7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E56BEu);  // SizedStoragePool_ReturnBlock
at5E56BE:
    eax = memory<u32>(esi);
    ecx = memory<u32>(edi + 0xA8);
    push(c, ebx);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, 0xA9D750u, 0x5E56CEu);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi);
    push(c, 1);
    eax = edi + 0xC;
    push(c, eax);
    enter(c, esp, 0xAA6BC0u, 0x5E56DBu);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esp + 0x14);
    eax = memory<u32>(esi);
    memory<u32>(eax + 0xD8) = ecx;
    ecx += 1;
    esi += 4;
    { const u32 left = ecx, right = 8, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = ecx;
    if (less) goto at5E5514;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, eax, 0x5E5705u);
    ecx = memory<u32>(edi + 0xA8);
    push(c, ebx);
    enter(c, esp, 0xA9C7C0u, 0x5E5711u);  // GuiListbox_SelectIndex
    ecx = memory<u32>(edi + 0xA8);
    push(c, ebx);
    enter(c, esp, 0xA9AC40u, 0x5E571Du);  // GuiListbox_SetListener
    fpu.push(1.0);
    eax = memory<u32>(edi + 0xA8);
    memory<u8>(eax + 0x14A) = u8(u8(ebx));
    ecx = memory<u32>(0xE198B4u);
    edx = memory<u32>(ecx + 0x54);
    ecx = memory<u32>(edi + 0x144);
    eax = memory<u32>(ecx);
    { const u8 left = memory<u8>(edx + 0x8C), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    if (zero) goto at5E577C;
    push(c, ebx);
    enter(c, esp, edx, 0x5E5752u);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x148);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 2);
    enter(c, esp, edx, 0x5E576Bu);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x14C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 2);
    goto at5E57A6;
at5E577C:
    push(c, 2);
    enter(c, esp, edx, 0x5E5780u);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x148);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, edx, 0x5E5798u);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x14C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, ebx);
at5E57A6:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    enter(c, esp, edx, 0x5E57B0u);
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x5E57BBu);  // Game_GetEffectiveGameMode
    { const u32 left = eax, right = 3, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(0xE19564u) = eax;
    if (!carry && !zero) goto at5E57CA;
    memory<u32>(0xE19568u) = eax;
at5E57CA:
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x60C);
    { const u32 bits = memory<u32>(0xCF208Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(0xE19594u) = ecx;
    ebp = 1;
    memory<u32>(edi + 0x278) = ebp;
    memory<u8>(edi + 0x280) = u8(u8(ebx));
    memory<u8>(edi + 0x281) = u8(u8(ebx));
    memory<u32>(0xE08958u) = 0xFFFFFFFFu;
    memory<u32>(edi + 0x2D0) = x0.u[0];
    edx = memory<u32>(0xE188A8u);
    if (memory<u32>(edx + 0x1FE4) != ebp) goto at5E5821;
    ecx = edi;
    enter(c, esp, 0x5E20A0u, 0x5E5821u);  // MultiGameLobby_CurrentMapName
at5E5821:
    ecx = edi;
    memory<u32>(edi + 0x10) = ebx;
    enter(c, esp, 0x5E3580u, 0x5E582Bu);  // MultiGameLobbyScreen_RefreshSettingRows
    push(c, ebx);
    ecx = edi;
    enter(c, esp, 0x5D5870u, 0x5E5833u);  // MultiGameLobbyScreen_SetEditable
    eax = memory<u32>(edi + 0x1C);
    if (eax != ebx) goto at5E5840;
    eax = memory<u32>(edi + 0xA4);
at5E5840:
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x5D67E0u, 0x5E5848u);  // MultiGameLobby_SetFocus
    ecx = memory<u32>(0xE188A8u);
    if (memory<u32>(ecx + 0x1FE4) != ebp) goto at5E58DC;
    enter(c, esp, 0x4BCA50u, 0x5E585Fu);  // Game_GetEffectiveGameMode
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x5DF510u, 0x5E5867u);  // MultiGameLobby_ReadVehicleClassTypes
    memory<u32>(edi + 0x2C8) = eax;
    memory<u32>(edi + 0x2CC) = edx;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x5E587Eu);  // Game_GetEffectiveGameMode
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x5D9C50u, 0x5E5886u);  // MultiGameLobby_SelectedMapNumberMask
    ecx = memory<u32>(edi + 0x2CC);
    memory<u32>(edi + 0x2C0) = eax;
    eax = memory<u32>(edi + 0x2C8);
    eax |= memory<u32>(edi + 0x2C0);
    memory<u32>(edi + 0x2C4) = edx;
    ecx |= edx;
    edx = memory<u32>(0xE188A8u);
    memory<u32>(edx + 0x2060) = eax;
    eax = memory<u32>(0xE188A8u);
    memory<u32>(eax + 0x2064) = ecx;
    ecx = memory<u32>(0xE188A8u);
    if (memory<u32>(ecx + 0x1FE4) != ebp) goto at5E58DC;
    ecx = memory<u32>(0xF8A2FCu);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x174);
    push(c, ebp);
    enter(c, esp, eax, 0x5E58DCu);
at5E58DC:
    push(c, ebx);
    enter(c, esp, 0x4C1710u, 0x5E58E2u);
    ecx = eax;
    enter(c, esp, 0xA4C2D0u, 0x5E58E9u);
    ecx = memory<u32>(0xE188A8u);
    setLow(eax, memory<u8>(ecx + 0x2164));
    { const u8 left = u8(eax), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    memory<u8>(edi + 0x282) = u8(u8(eax));
    if (zero) goto at5E5925;
    edx = memory<u32>(0xE19698u);
    memory<u8>(edx + 4) = u8(1);
    ecx = memory<u32>(edi + 0xA8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    push(c, ebx);
    enter(c, esp, edx, 0x5E5917u);
    ecx = memory<u32>(edi + 0x94);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    push(c, ebx);
    enter(c, esp, edx, 0x5E5925u);
at5E5925:
    eax = memory<u32>(0xE188A8u);
    eax = memory<u32>(eax + 0x18EC);
    if (s32(eax) < s32(ebx)) goto at5E5940;
    if (s32(eax) > 7) goto at5E5940;
    ecx = edi;
    enter(c, esp, 0x5D6C10u, 0x5E5940u);  // MultiGameLobbyScreen_RefreshMapAvailabilityIcon
at5E5940:
    memory<u32>(edi + 0x2D4) = ebx;
    memory<u32>(edi + 0x10) = ebp;
    ecx = memory<u32>(0xE1930Cu);
    push(c, ebx);
    enter(c, esp, 0x549620u, 0x5E5955u);  // MainMenuCommandOwner_SetHelpVariant
    push(c, ebp);
    push(c, 0xDu);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebx;
    memory<u32>(esp + 0x48) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E5969u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebx) goto at5E5986;
    ecx = memory<u32>(esp + 0x3C);
    ecx += ebp;
    push(c, ecx);
    push(c, 0xCEB288u);  // "noseart_Group"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E5983u);  // _memcpy
    esp += 0xCu;
at5E5986:
    ecx = memory<u32>(edi + 0x14);
    push(c, ebp);
    edx = esp + 0x40;
    push(c, edx);
    memory<u32>(esp + 0x64) = 7;
    enter(c, esp, 0xAA7E00u, 0x5E599Cu);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x40);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E59C4;
    ecx = memory<u32>(esp + 0x3C);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E59BDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E59C4u);  // SizedStoragePool_ReturnBlock
at5E59C4:
    push(c, ebp);
    push(c, 0xAu);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E59D8u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x38);
    if (eax == ebx) goto at5E59F6;
    ecx = memory<u32>(esp + 0x34);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2334u);  // "New_5_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E59F3u);  // _memcpy
    esp += 0xCu;
at5E59F6:
    push(c, ebp);
    edx = esp + 0x38;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x64) = 8;
    enter(c, esp, 0xAA7E00u, 0x5E5A0Bu);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E5A33;
    ecx = memory<u32>(esp + 0x34);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E5A2Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E5A33u);  // SizedStoragePool_ReturnBlock
at5E5A33:
    push(c, ebp);
    push(c, 0xCE3A90u);
    ecx = esi;
    enter(c, esp, 0xABBE50u, 0x5E5A40u);  // GuiText_SetLocalisedCString
    push(c, ebp);
    push(c, 0x16u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E5A54u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5E5A72;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF231Cu);  // "FE.multi_lobby_noseart"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E5A6Fu);  // _memcpy
    esp += 0xCu;
at5E5A72:
    fpu.push(memory<float>(0xCF2318u));
    push(c, ebp);
    push(c, ecx);
    edx = esp + 0x1C;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x68) = 9;
    enter(c, esp, 0xABB000u, 0x5E5A91u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E5AB7;
    ecx = memory<u32>(esp + 0x14);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E5AB0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E5AB7u);  // SizedStoragePool_ReturnBlock
at5E5AB7:
    ecx = edi;
    enter(c, esp, 0x5D5340u, 0x5E5ABEu);  // MultiGameLobby_ResetSlotsOnEnter
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BB3E0u, 0x5E5AC9u);  // Game_ResetLobbySlotsForMode
    ecx = memory<u32>(esp + 0x54);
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
    {0x5E51D0, "auto_network", "MultiGameLobbyScreen_Enter", enter_5E51D0},
};
const bool installed = install(rows);
}  // namespace
}
