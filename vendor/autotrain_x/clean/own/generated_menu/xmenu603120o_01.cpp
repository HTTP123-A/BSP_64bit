// xmenu603120o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu603120o_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu603120o {
namespace {
// 603120
// to be polished: plain form, because: plain form asked for
void enter_603120(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC76F88u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word5C = ebx;
    word60 = ebp;
    word64 = esi;
    word68 = edi;
    word6C = 1;
    esi = ecx;
    ebx = 0;
    word70 = 0xDu;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, 0x41DD40u, 0x603155u);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at603173;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = 0xCF1DE4u;  // "ingame.paused"
    word74 = eax;
    enter(c, entry - 0x74, 0xBF7680u, 0x603170u);  // _memcpy
at603173:
    edx = entry - 0x50;
    word6C = edx;
    word70 = ebx;
    edx = 0;
    ecx = 0;
    word4 = ebx;
    enter(c, entry - 0x70, 0x518D60u, 0x603186u);  // FrontEndFrame_Select
    ecx = word4C;
    ebp |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at6031AC;
    eax = word50;
    word6C = 1;
    eax += 1;
    word70 = eax;
    word74 = ecx;
    enter(c, entry - 0x74, 0x419CC0u, 0x6031A5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, 0xBD1510u, 0x6031ACu);  // SizedStoragePool_ReturnBlock
at6031AC:
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0x64);
    if (memory<u8>(ecx + 0x81) != 0) goto at6031C6;
    if (memory<u8>(ecx + 0x82) == 0) goto at6031CB;
at6031C6:
    enter(c, entry - 0x68, 0x5F9520u, 0x6031CBu);  // HudOrderScreen_Close
at6031CB:
    ecx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(ecx + 0x78);
    if (memory<u8>(ecx + 0x156) != 0) goto at6031E6;
    if (memory<u8>(ecx + 0x157) == 0) goto at6031EB;
at6031E6:
    enter(c, entry - 0x68, 0x64A2F0u, 0x6031EBu);  // HudShipScreen_CloseOrderMenu
at6031EB:
    edx = memory<u32>(0xE198C4u);
    eax = memory<u32>(edx + 0x60);
    word6C = 1;
    word70 = 0xCu;
    ecx = entry - 0x50;
    memory<u8>(eax + 4) = u8(0);
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, 0x41DD40u, 0x60320Du);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at60322B;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = 0xCEB334u;  // "Main_Listbox"
    word74 = eax;
    enter(c, entry - 0x74, 0xBF7680u, 0x603228u);  // _memcpy
at60322B:
    ecx = memory<u32>(esi + 0x14);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 1;
    enter(c, entry - 0x70, 0xAA7E00u, 0x603242u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x13C) = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at60326B;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, 0x419CC0u, 0x603264u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, 0xBD1510u, 0x60326Bu);  // SizedStoragePool_ReturnBlock
at60326B:
    word6C = 1;
    word70 = 0xEu;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, 0x41DD40u, 0x603280u);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at60329E;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = 0xCF1DB8u;  // "felki_bal_Icon"
    word74 = eax;
    enter(c, entry - 0x74, 0xBF7680u, 0x60329Bu);  // _memcpy
at60329E:
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 2;
    enter(c, entry - 0x70, 0xAA7E00u, 0x6032B8u);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5C) = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at6032DE;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, 0x419CC0u, 0x6032D7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, 0xBD1510u, 0x6032DEu);  // SizedStoragePool_ReturnBlock
at6032DE:
    word6C = 1;
    word70 = 0xFu;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, 0x41DD40u, 0x6032F3u);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at603311;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = 0xCF1DA8u;  // "felki_jobb_Icon"
    word74 = eax;
    enter(c, entry - 0x74, 0xBF7680u, 0x60330Eu);  // _memcpy
at603311:
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 3;
    enter(c, entry - 0x70, 0xAA7E00u, 0x60332Bu);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x60) = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at603351;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, 0x419CC0u, 0x60334Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, 0xBD1510u, 0x603351u);  // SizedStoragePool_ReturnBlock
at603351:
    ecx = memory<u32>(esi + 0x5C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    enter(c, entry - 0x6C, edx, 0x60335Cu);
    ecx = memory<u32>(esi + 0x60);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    enter(c, entry - 0x6C, edx, 0x603367u);
    ecx = memory<u32>(esi + 0x18);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    enter(c, entry - 0x6C, edx, 0x603372u);
    ecx = memory<u32>(esi + 0x13C);
    enter(c, entry - 0x68, 0xA9BF90u, 0x60337Du);  // GuiListbox_ClearItems
    word6C = 1;
    word70 = 0x10u;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, 0x41DD40u, 0x603392u);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at6033B0;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = 0xCEC040u;  // "MainListbox_Text"
    word74 = eax;
    enter(c, entry - 0x74, 0xBF7680u, 0x6033ADu);  // _memcpy
at6033B0:
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 4;
    enter(c, entry - 0x70, 0xAA7E00u, 0x6033CAu);  // GuiWidget_FindChildByName
    edi = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at6033EF;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, 0x419CC0u, 0x6033E8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, 0xBD1510u, 0x6033EFu);  // SizedStoragePool_ReturnBlock
at6033EF:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, edx, 0x6033F9u);
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x603401u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x140) = eax;
    ecx = memory<u32>(0xE08C40u);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, 0xABBE50u, 0x603417u);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x140);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, 0xA9D750u, 0x60342Bu);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x603433u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x15C) = eax;
    ecx = memory<u32>(0xE08C44u);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, 0xABBE50u, 0x603449u);  // GuiText_SetLocalisedCString
    enter(c, entry - 0x68, 0x4E1CA0u, 0x60344Eu);  // AwardTracker_GetSingleton
    ecx = memory<u32>(esi + 0x15C);
    edx = memory<u32>(ecx);
    { const u32 left = memory<u32>(eax + 0x9C), right = ebx, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x7C);
    if (zero) goto at603464;
    word6C = ebx;
    goto at603466;
at603464:
    word6C = 1;
at603466:
    enter(c, entry - 0x6C, eax, 0x603468u);
    ecx = memory<u32>(esi + 0x15C);
    word6C = ebx;
    word70 = ebx;
    word74 = ecx;
    ecx = memory<u32>(esi + 0x13C);
    enter(c, entry - 0x74, 0xA9D750u, 0x60347Cu);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x603484u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x14C) = eax;
    edx = memory<u32>(0xE08C48u);
    word6C = 1;
    word70 = edx;
    ecx = eax;
    enter(c, entry - 0x70, 0xABBE50u, 0x60349Au);  // GuiText_SetLocalisedCString
    eax = memory<u32>(0xE188A8u);
    if (memory<u8>(eax + 0x218C) != 0) goto at6034B4;
    if (memory<u32>(eax + 0x1FE4) != ebx) goto at6034B4;
    word6C = 1;
    goto at6034B5;
at6034B4:
    word6C = ebx;
at6034B5:
    ecx = memory<u32>(esi + 0x14C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x7C);
    enter(c, entry - 0x6C, edx, 0x6034C2u);
    eax = memory<u32>(esi + 0x14C);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = eax;
    enter(c, entry - 0x74, 0xA9D750u, 0x6034D6u);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x6034DEu);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x148) = eax;
    ecx = memory<u32>(0xE08C4Cu);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, 0xABBE50u, 0x6034F4u);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x148);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, 0xA9D750u, 0x603508u);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x603510u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x150) = eax;
    ecx = memory<u32>(0xE08C50u);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, 0xABBE50u, 0x603526u);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x150);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, 0xA9D750u, 0x60353Au);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x603542u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x154) = eax;
    ecx = memory<u32>(0xE08C54u);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, 0xABBE50u, 0x603558u);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x154);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, 0xA9D750u, 0x60356Cu);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x603574u);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x158) = eax;
    ecx = memory<u32>(0xE08C58u);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, 0xABBE50u, 0x60358Au);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x158);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, 0xA9D750u, 0x60359Eu);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x13C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    word6C = 1;
    enter(c, entry - 0x6C, edx, 0x6035ADu);
    eax = memory<u32>(0xE19660u);
    ecx = memory<u32>(esi + 0x13C);
    word6C = eax;
    enter(c, entry - 0x6C, 0xA9C7C0u, 0x6035BEu);  // GuiListbox_SelectIndex
    ecx = esi + 8;
    word6C = ecx;
    ecx = memory<u32>(esi + 0x13C);
    enter(c, entry - 0x6C, 0xA9AC40u, 0x6035CDu);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x13C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x80);
    word6C = 1;
    enter(c, entry - 0x6C, eax, 0x6035DFu);
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    word70 = 1;
    enter(c, entry - 0x70, 0xA9CF30u, 0x6035EEu);  // GuiListbox_ResetHighlight
    ecx = memory<u32>(esi + 0x15C);
    fpu.push(memory<float>(ecx + 0x114));
    edx = entry - 0x24;
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEC380u));
    word6C = edx;
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEE6C8u));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    part<float>(word30, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, 0xAA6750u, 0x603632u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x5C);
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xD7A318u));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xD7A258u));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    eax = entry - 0x48;
    fpu[0] = fpu.sub(fpu[0], part<float>(word30, 0));
    word6C = eax;
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word40, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, 0xAA8240u, 0x603673u);  // GuiWidget_SetResolvedPosition
    fpu.push(part<float>(word58, 0));
    ecx = entry - 0x18;
    word6C = ecx;
    part<float>(word30, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x15C);
    enter(c, entry - 0x6C, 0xAA6750u, 0x60368Bu);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xD7A318u));
    ecx = memory<u32>(esi + 0x60);
    edx = entry - 0x3C;
    word6C = edx;
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A258u));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], part<float>(word30, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word34, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, 0xAA8240u, 0x6036CCu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(0xE1930Cu);
    memory<u8>(eax + 4) = u8(1);
    ecx = memory<u32>(esi + 0x30);
    enter(c, entry - 0x68, 0xA9BF90u, 0x6036DDu);  // GuiListbox_ClearItems
    ecx = memory<u32>(esi + 0x34);
    enter(c, entry - 0x68, 0xA9BF90u, 0x6036E5u);  // GuiListbox_ClearItems
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    ecx = memory<u32>(eax + ecx * 4 + 0x21A4);
    enter(c, entry - 0x68, 0x8DA180u, 0x6036FCu);
    ebp = eax;
    edx = memory<u32>(ebp + 4);
    ebx = memory<u32>(edx);
at603703:
    if (ebx == memory<u32>(ebp + 4)) goto at6037AF;
    edi = memory<u32>(ebx + 8);
    ecx = edi;
    enter(c, entry - 0x68, 0x8DA130u, 0x603716u);  // Objective_IsActive
    if (u8(eax) == 0) goto at60379E;
    eax = memory<u32>(edi + 0x18);
    if (eax != 0) goto at60375D;
    ecx = memory<u32>(esi + 0x30);
    if (s32(memory<u32>(ecx + 0x104)) >= 3) goto at60375D;
    ecx = memory<u32>(esi + 0x50);
    word6C = eax;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x60373Au);  // GuiWidget_CloneSubtree
    word6C = 1;
    edi += 0xCu;
    word70 = edi;
    ecx = eax;
    memory<u32>(esi + 0x160) = eax;
    enter(c, entry - 0x70, 0xABAED0u, 0x60374Du);  // GuiText_SetLocalisedSource
    edx = memory<u32>(esi + 0x160);
    ecx = memory<u32>(esi + 0x30);
    word6C = 0;
    word70 = 0;
    word74 = edx;
    goto at603799;
at60375D:
    if (eax != 1) goto at60379E;
    eax = memory<u32>(esi + 0x34);
    if (s32(memory<u32>(eax + 0x104)) >= 3) goto at60379E;
    ecx = memory<u32>(esi + 0x50);
    word6C = 0;
    enter(c, entry - 0x6C, 0xAAB4C0u, 0x603778u);  // GuiWidget_CloneSubtree
    word6C = 1;
    edi += 0xCu;
    word70 = edi;
    ecx = eax;
    memory<u32>(esi + 0x160) = eax;
    enter(c, entry - 0x70, 0xABAED0u, 0x60378Bu);  // GuiText_SetLocalisedSource
    ecx = memory<u32>(esi + 0x160);
    word6C = 0;
    word70 = 0;
    word74 = ecx;
    ecx = memory<u32>(esi + 0x34);
at603799:
    enter(c, entry - 0x74, 0xA9D750u, 0x60379Eu);  // GuiListbox_InsertRow
at60379E:
    if (ebx != memory<u32>(ebp + 4)) goto at6037A8;
    enter(c, entry - 0x68, 0xBF6713u, 0x6037A8u);  // LIBCRT_unmatched_00bf6713
at6037A8:
    ebx = memory<u32>(ebx);
    goto at603703;
at6037AF:
    ecx = memory<u32>(esi + 0x1C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word6C = 1;
    enter(c, entry - 0x6C, eax, 0x6037BBu);
    ecx = wordC;
    edi = word68;
    esi = word64;
    ebp = word60;
    ebx = word5C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x603120, "auto_menu", "HudPauseScreen_Enter", enter_603120},
};
const bool installed = install(rows);
}  // namespace
}
