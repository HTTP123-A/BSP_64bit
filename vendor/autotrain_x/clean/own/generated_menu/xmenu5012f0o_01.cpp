// xmenu5012f0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5012f0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5012f0o {
namespace {
// 5012F0
// to be polished: plain form, because: plain form asked for
void enter_5012F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC68C81u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x128u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    push(c, 1);
    memory<u32>(esp + 0x28) = esi;
    enter(c, esp, edx, 0x501329u);
    ebx = 0;
    memory<u32>(esp + 0x10) = ebx;
    goto at501335;
at501331:
    esi = memory<u32>(esp + 0x24);
at501335:
    eax = memory<u32>(esp + 0x10);
    ecx = memory<u32>(eax * 4 + 0xE084D8);
    push(c, ecx);
    edx = esp + 0x34;
    push(c, 0xCEB484u);
    push(c, edx);
    enter(c, esp, 0xBF7A6Au, 0x501350u);  // _sprintf
    ecx = memory<u32>(esi + 0xAC);
    esp += 0xCu;
    push(c, ebx);
    enter(c, esp, 0xAAB4C0u, 0x50135Fu);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    esi = eax;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, 0x41DD40u, 0x501376u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at501394;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEB474u);  // "MenuItem_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x501391u);  // _memcpy
    esp += 0xCu;
at501394:
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x144) = ebx;
    enter(c, esp, 0xAA7E00u, 0x5013A9u);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x13C) = 0xFFFFFFFFu;
    if (zero) goto at5013D5;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5013CEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5013D5u);  // SizedStoragePool_ReturnBlock
at5013D5:
    eax = memory<u32>(esp + 0x10);
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0x4260B0u, 0x5013E3u);  // NativeString_FromInt
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x2C);
    eax = esp + 0x28;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x140) = 1;
    enter(c, esp, edx, 0x5013FCu);
    eax = esp + 0x30;
    memory<u8>(esi + 0x77) = u8(u8(ebx));
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    edx = eax + 1;
    edi = edi;
at501410:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at501410;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, 0x41DD40u, 0x501427u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at501445;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    edx = esp + 0x34;
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x501442u);  // _memcpy
    esp += 0xCu;
at501445:
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    eax = esp + 0x24;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x148) = u8(2);
    enter(c, esp, 0xABB000u, 0x501465u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x13C) = u8(1);
    if (zero) goto at50148C;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x501485u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x50148Cu);  // SizedStoragePool_ReturnBlock
at50148C:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, 0x501497u);
    ecx = memory<u32>(esp + 0x24);
    ecx = memory<u32>(ecx + 0xB8);
    push(c, ebx);
    push(c, ebx);
    push(c, esi);
    enter(c, esp, 0xA9D750u, 0x5014A9u);  // GuiListbox_InsertRow
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x13C) = 0xFFFFFFFFu;
    if (zero) goto at5014D3;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5014CCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5014D3u);  // SizedStoragePool_ReturnBlock
at5014D3:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    { const u32 left = eax, right = 6, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = eax;
    if (less) goto at501331;
    edx = memory<u32>(esp + 0x24);
    ecx = memory<u32>(edx + 0xB8);
    push(c, 1);
    push(c, 1);
    enter(c, esp, 0xA9CF30u, 0x5014FAu);  // GuiListbox_ResetHighlight
    ecx = memory<u32>(esp + 0x134);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 509FB0
// to be polished: plain form, because: plain form asked for
void enter_509FB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    edx = memory<u32>(0xE198ACu);
    ecx = memory<u32>(edx + 0x70);
    { leaveTo(c, entry, 0x5072C0u); return; }  // TacticalLibraryPreview_OnModelLoaded
}

// 50C760
// to be polished: plain form, because: plain form asked for
void enter_50C760(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC69D9Cu);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x60Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    push(c, edi);
    ecx = esp + 0x150;
    memory<u32>(esp + 0x3C) = esi;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0xB66BD0u, 0x50C79Du);  // LuaStateOwner_Construct
    push(c, 4);
    ecx = esp + 0x154;
    memory<u32>(esp + 0x628) = ebx;
    enter(c, esp, 0xB6A020u, 0x50C7B2u);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x22u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, 0x41DD40u, 0x50C7C7u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at50C7E5;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEBB78u);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x50C7E2u);  // _memcpy
    esp += 0xCu;
at50C7E5:
    push(c, ebx);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esp + 0x158;
    memory<u8>(esp + 0x62C) = u8(1);
    enter(c, esp, 0xB69D40u, 0x50C7FFu);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x20);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x624) = u8(u8(ebx));
    if (zero) goto at50C825;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x50C81Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x50C825u);  // SizedStoragePool_ReturnBlock
at50C825:
    eax = esp + 0x128;
    push(c, eax);
    ecx = esp + 0x154;
    enter(c, esp, 0xB67980u, 0x50C839u);  // LuaStateOwner_GetGlobals
    push(c, 0xCEBB6Cu);  // "TutorialLib"
    ecx = esp + 0x104;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x62C) = u8(2);
    enter(c, esp, 0xB67800u, 0x50C855u);  // LuaObject_GetByName
    ecx = esp + 0x128;
    memory<u8>(esp + 0x624) = u8(4);
    enter(c, esp, 0xB67700u, 0x50C869u);  // LuaObject_Destruct
    ecx = esp + 0x114;
    enter(c, esp, 0xB65F50u, 0x50C875u);  // LuaObject_Construct
    esi += 0x358u;
    memory<u8>(esp + 0x624) = u8(5);
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x38) = esi;
at50C88B:
    eax = memory<u32>(esp + 0x24);
    eax += 1;
    push(c, eax);
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x108;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, 0xB67720u, 0x50C8A8u);  // LuaObject_GetByIndex
    push(c, 0xCE55C0u);  // "GroupName"
    eax = esp + 0x44;
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x62C) = u8(6);
    enter(c, esp, 0xB67800u, 0x50C8C3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(7);
    enter(c, esp, 0xB662B0u, 0x50C8D2u);  // LuaObject_GetString
    ebp = eax;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = ebp;
    if (zero) goto at50C8EF;
    edx = eax + 1;
at50C8E0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at50C8E0;
    eax -= edx;
    edi = eax;
    goto at50C8F1;
at50C8EF:
    edi = 0;
at50C8F1:
    ecx = memory<u32>(esi);
    if (edi == ecx) goto at50C958;
    if (edi != ebx) goto at50C91C;
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50C915;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x50C90Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x50C915u);  // SizedStoragePool_ReturnBlock
at50C915:
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi) = ebx;
    goto at50C958;
at50C91C:
    ebp = edi + 1;
    enter(c, esp, 0x419CC0u, 0x50C924u);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, ebp);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0x50C92Eu);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi);
    ebp = eax;
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50C94C;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x50C945u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x50C94Cu);  // SizedStoragePool_ReturnBlock
at50C94C:
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi) = edi;
    memory<u8>(edi + ebp) = u8(u8(ebx));
    ebp = memory<u32>(esp + 0x18);
at50C958:
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50C96C;
    ecx = memory<u32>(esi);
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x50C969u);  // _memcpy
    esp += 0xCu;
at50C96C:
    ecx = esp + 0x40;
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, 0xB67700u, 0x50C97Du);  // LuaObject_Destruct
    push(c, 1);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = esp + 0x74;
    enter(c, esp, 0xB67720u, 0x50C98Du);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(8);
    enter(c, esp, 0xB65FB0u, 0x50C99Cu);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x40;
    memory<u8>(esp + 0x13) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, 0xB67700u, 0x50C9B4u);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x13) == u8(ebx)) goto at50CDE5;
    memory<u32>(esp + 0x18) = 1;
at50C9C6:
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x80) = ebx;
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x0.u[0];
    memory<u32>(esp + 0x8C) = x1.u[0];
    memory<u32>(esp + 0x90) = x1.u[0];
    memory<u32>(esp + 0x94) = ebx;
    memory<u32>(esp + 0x98) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    memory<u32>(esp + 0xA0) = x1.u[0];
    memory<u32>(esp + 0xA4) = x1.u[0];
    memory<u32>(esp + 0xA8) = ebx;
    memory<u32>(esp + 0xAC) = ebx;
    memory<u32>(esp + 0xB0) = ebx;
    memory<u32>(esp + 0xB4) = ebx;
    memory<u32>(esp + 0xB8) = ebx;
    memory<u32>(esp + 0xBC) = ebx;
    memory<u32>(esp + 0xCC) = ebx;
    memory<u32>(esp + 0xD0) = ebx;
    memory<u32>(esp + 0xD4) = ebx;
    memory<u32>(esp + 0xD8) = ebx;
    memory<u32>(esp + 0xDC) = ebx;
    memory<u32>(esp + 0xE0) = ebx;
    memory<u32>(esp + 0xE4) = ebx;
    memory<u32>(esp + 0xE8) = ebx;
    edi = memory<u32>(esp + 0x3C);
    edx = esp + 0x80;
    edi += 0x404u;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x628) = u8(9);
    enter(c, esp, 0x50AD00u, 0x50CAAAu);
    ecx = esp + 0x80;
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, 0x4FD1D0u, 0x50CABEu);  // TacticalLibraryEntry_Destruct
    esi = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= esi) goto at50CACB;
    enter(c, esp, 0xBF6713u, 0x50CACBu);  // LIBCRT_unmatched_00bf6713
at50CACB:
    eax = esi - 0x6C;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x2C) = esi;
    if (!carry && !zero) goto at50CADC;
    if (eax >= memory<u32>(edi + 4)) goto at50CAE1;
at50CADC:
    enter(c, esp, 0xBF6713u, 0x50CAE1u);  // LIBCRT_unmatched_00bf6713
at50CAE1:
    esi += 0xFFFFFF94u;
    if (esi < memory<u32>(edi + 8)) goto at50CAEE;
    enter(c, esp, 0xBF6713u, 0x50CAEEu);  // LIBCRT_unmatched_00bf6713
at50CAEE:
    eax = memory<u32>(esp + 0x18);
    push(c, eax);
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x74;
    enter(c, esp, 0xB67720u, 0x50CB01u);  // LuaObject_GetByIndex
    esp -= 0x14u;
    edx = esp + 0x6C;
    ecx = esp;
    memory<u32>(esp + 0x3C) = esp;
    push(c, edx);
    memory<u8>(esp + 0x63C) = u8(0xAu);
    edi = esi + 0x28;
    ebp = 0xCE8ED0u;  // "Name"
    enter(c, esp, 0xB66FA0u, 0x50CB24u);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, 0x4FDF20u, 0x50CB2Du);  // LuaObject_ReadStringField_004fdf20
    eax = esp + 0x58;
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, 0xB66FA0u, 0x50CB3Bu);  // LuaObject_CopyConstruct
    push(c, 0xCE55B4u);  // "Index"
    ecx = esp + 0xF0;
    push(c, ecx);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x62C) = u8(0xBu);
    enter(c, esp, 0xB67800u, 0x50CB59u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(0xCu);
    enter(c, esp, 0xB66290u, 0x50CB68u);  // LuaObject_GetInteger
    ecx = esp + 0xEC;
    memory<u32>(esi + 0x48) = eax;
    memory<u8>(esp + 0x624) = u8(0xBu);
    enter(c, esp, 0xB67700u, 0x50CB7Fu);  // LuaObject_Destruct
    ecx = esp + 0x40;
    memory<u8>(esp + 0x624) = u8(0xAu);
    enter(c, esp, 0xB67700u, 0x50CB90u);  // LuaObject_Destruct
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    esp -= 0x14u;
    edx = esp + 0x6C;
    ecx = esp;
    memory<u32>(esp + 0x3C) = esp;
    push(c, edx);
    memory<u8>(esp + 0x63C) = u8(0xDu);
    edi = esp + 0x48;
    ebp = 0xCEBB64u;  // "Movie"
    enter(c, esp, 0xB66FA0u, 0x50CBBCu);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, 0x4FE130u, 0x50CBC5u);  // LuaObject_ReadStringField_004fe130
    edi = esi + 0x30;
    eax = esp + 0x30;
    if (edi == eax) goto at50CBF6;
    ebp = memory<u32>(esp + 0x30);
    push(c, 1);
    push(c, ebp);
    ecx = edi;
    enter(c, esp, 0x41DD40u, 0x50CBDEu);  // NativeString_Resize
    if (ebp == ebx) goto at50CBF6;
    eax = memory<u32>(edi);
    ecx = memory<u32>(esp + 0x34);
    edx = memory<u32>(edi + 4);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0x50CBF3u);  // _memcpy
    esp += 0xCu;
at50CBF6:
    push(c, 0xCEBB58u);  // "LuaCommand"
    eax = esp + 0x140;
    push(c, eax);
    ecx = esp + 0x60;
    memory<u8>(esi + 0x44) = u8(1);
    enter(c, esp, 0xB67800u, 0x50CC10u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(0xEu);
    enter(c, esp, 0xB65FB0u, 0x50CC1Fu);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at50CC2E;
    ebp = 0xCE3A0Cu;
    memory<u32>(esp + 0x28) = ebp;
    goto at50CC5E;
at50CC2E:
    push(c, 0xCEBB58u);  // "LuaCommand"
    ecx = esp + 0xF0;
    push(c, ecx);
    ecx = esp + 0x60;
    enter(c, esp, 0xB67800u, 0x50CC44u);  // LuaObject_GetByName
    memory<u32>(esp + 0x14) |= 1;
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(0xFu);
    enter(c, esp, 0xB662B0u, 0x50CC58u);  // LuaObject_GetString
    memory<u32>(esp + 0x28) = eax;
    ebp = eax;
at50CC5E:
    if (ebp == ebx) goto at50CC76;
    eax = ebp;
    edx = eax + 1;
at50CC67:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at50CC67;
    eax -= edx;
    edi = eax;
    goto at50CC78;
at50CC76:
    edi = 0;
at50CC78:
    ecx = memory<u32>(esi + 0x38);
    if (edi == ecx) goto at50CCE3;
    if (edi != ebx) goto at50CCA5;
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at50CC9D;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x50CC96u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x50CC9Du);  // SizedStoragePool_ReturnBlock
at50CC9D:
    memory<u32>(esi + 0x3C) = ebx;
    memory<u32>(esi + 0x38) = ebx;
    goto at50CCE3;
at50CCA5:
    ebp = edi + 1;
    enter(c, esp, 0x419CC0u, 0x50CCADu);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, ebp);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0x50CCB7u);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi + 0x38);
    ebp = eax;
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at50CCD6;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x50CCCFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x50CCD6u);  // SizedStoragePool_ReturnBlock
at50CCD6:
    memory<u32>(esi + 0x3C) = ebp;
    memory<u32>(esi + 0x38) = edi;
    memory<u8>(edi + ebp) = u8(u8(ebx));
    ebp = memory<u32>(esp + 0x28);
at50CCE3:
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at50CCF8;
    ecx = memory<u32>(esi + 0x38);
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x50CCF5u);  // _memcpy
    esp += 0xCu;
at50CCF8:
    { const u8 result = u8(memory<u8>(esp + 0x14) & 1); zero = result == 0; }
    memory<u32>(esp + 0x624) = 0xEu;
    if (zero) goto at50CD1B;
    memory<u32>(esp + 0x14) &= 0xFFFFFFFEu;
    ecx = esp + 0xEC;
    enter(c, esp, 0xB67700u, 0x50CD1Bu);  // LuaObject_Destruct
at50CD1B:
    ecx = esp + 0x13C;
    memory<u8>(esp + 0x624) = u8(0xDu);
    enter(c, esp, 0xB67700u, 0x50CD2Fu);  // LuaObject_Destruct
    edx = memory<u32>(esp + 0x24);
    esp -= 0x14u;
    eax = esp + 0x6C;
    ecx = esp;
    memory<u32>(esp + 0x3C) = esp;
    memory<u32>(esi + 0x40) = edx;
    memory<u8>(esi + 0x44) = u8(1);
    push(c, eax);
    esi += 0x5Cu;
    edi = 0xCEBB4Cu;  // "Description"
    enter(c, esp, 0xB66FA0u, 0x50CD55u);  // LuaObject_CopyConstruct
    edx = esi;
    ecx = edi;
    enter(c, esp, 0x4FE080u, 0x50CD5Eu);  // LuaObject_ReadStringField_004fe080
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x624) = u8(0xAu);
    if (zero) goto at50CD85;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x50CD7Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x50CD85u);  // SizedStoragePool_ReturnBlock
at50CD85:
    ecx = esp + 0x58;
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, 0xB67700u, 0x50CD96u);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x18);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = esp + 0x74;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, 0xB67720u, 0x50CDB0u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(8);
    enter(c, esp, 0xB65FB0u, 0x50CDBFu);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x40;
    memory<u8>(esp + 0x13) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, 0xB67700u, 0x50CDD7u);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x13) != u8(ebx)) goto at50C9C6;
    esi = memory<u32>(esp + 0x38);
at50CDE5:
    ecx = esp + 0x6C;
    memory<u8>(esp + 0x624) = u8(5);
    enter(c, esp, 0xB67700u, 0x50CDF6u);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x1C);
    esi += 8;
    { const u32 left = eax, right = 0xDu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x24) = eax;
    memory<u32>(esp + 0x38) = esi;
    if (less) goto at50C88B;
    ecx = esp + 0x114;
    memory<u8>(esp + 0x624) = u8(4);
    enter(c, esp, 0xB67700u, 0x50CE22u);  // LuaObject_Destruct
    ecx = esp + 0x100;
    memory<u8>(esp + 0x624) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x50CE35u);  // LuaObject_Destruct
    ecx = esp + 0x150;
    memory<u32>(esp + 0x624) = 0xFFFFFFFFu;
    enter(c, esp, 0xB669A0u, 0x50CE4Cu);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x61C);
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
    {0x5012F0, "auto_menu", "TacticalLibraryScreen_BuildAchievementsList", enter_5012F0},
    {0x509FB0, "auto_menu", "sub_509FB0", enter_509FB0},
    {0x50C760, "auto_menu", "TacticalLibraryScreen_LoadTutorialLib", enter_50C760},
};
const bool installed = install(rows);
}  // namespace
}
