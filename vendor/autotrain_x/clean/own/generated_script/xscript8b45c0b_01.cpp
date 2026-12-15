// xscript8b45c0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8b45c0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8b45c0b {
namespace {
// 8C3CE0
// to be polished: plain form, because: plain form asked for
void enter_8C3CE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word500 = memory<u32>(entry - 0x500);
    u32 &word504 = memory<u32>(entry - 0x504), &word508 = memory<u32>(entry - 0x508), &word50C = memory<u32>(entry - 0x50C), &word510 = memory<u32>(entry - 0x510);
    u32 &word514 = memory<u32>(entry - 0x514), &word518 = memory<u32>(entry - 0x518), &word51C = memory<u32>(entry - 0x51C), &word520 = memory<u32>(entry - 0x520);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCA0BEFu;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word508 = ebx;
    word50C = ebp;
    word510 = esi;
    word514 = edi;
    word518 = 1;
    ebx = ecx;
    ebp = 0;
    word51C = 0x1Du;
    ecx = entry - 0x504;
    word504 = ebp;
    word500 = ebp;
    enter(c, entry - 0x51C, 0x41DD40u, 0x8C3D18u);  // NativeString_Resize
    edi = word500;
    if (edi == ebp) goto at8C3D46;
    esi = word504;
    esi += 1;
    word518 = esi;
    word51C = 0xD14E54u;  // "luaMW_ReloadTorpedoes failed:"
    word520 = edi;
    enter(c, entry - 0x520, 0xBF7680u, 0x8C3D33u);  // _memcpy
    word518 = 1;
    word51C = esi;
    word520 = edi;
    enter(c, entry - 0x520, 0x419CC0u, 0x8C3D3Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x520, 0xBD1510u, 0x8C3D46u);  // SizedStoragePool_ReturnBlock
at8C3D46:
    if ((memory<u8>(0xF886D4u) & 1) != 0) goto at8C3D9B;
    memory<u32>(0xF886D4u) |= 1;
    word518 = 0xD11294u;  // "luakod"
    ecx = entry - 0x504;
    word4 = ebp;
    enter(c, entry - 0x518, 0x41E870u, 0x8C3D6Bu);  // NativeString_Assign
    ecx = word500;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xF886D0u) = ebp;
    if (zero) goto at8C3D90;
    eax = word504;
    word518 = 1;
    eax += 1;
    word51C = eax;
    word520 = ecx;
    enter(c, entry - 0x520, 0x419CC0u, 0x8C3D89u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x520, 0xBD1510u, 0x8C3D90u);  // SizedStoragePool_ReturnBlock
at8C3D90:
    word4 = 0xFFFFFFFFu;
at8C3D9B:
    word518 = ebx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x518, 0xB66C00u, 0x8C3DA5u);  // LuaStateOwner_ConstructBorrowed
    eax = entry - 0x4FC;
    word518 = eax;
    ecx = entry - 0x4D4;
    word4 = 1;
    enter(c, entry - 0x518, 0xB679B0u, 0x8C3DBEu);  // LuaObject_OpenCallFrame
    word518 = ebp;
    ecx = entry - 0x4E8;
    word51C = ecx;
    setLow(ebx, 2);
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x51C, 0xB677E0u, 0x8C3DD6u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x514, 0x888AA0u, 0x8C3DE5u);  // ObjectHandle_FromLuaTable
    ecx = entry - 0x4E8;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x514, 0xB67700u, 0x8C3DF7u);  // LuaObject_Destruct
    esi = memory<u32>(esi + 0x48);
    if (esi == ebp) goto at8C3E49;
    edi = edi;
at8C3E00:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word518 = 0x20u;
    ecx = esi;
    enter(c, entry - 0x518, eax, 0x8C3E0Bu);
    if (u8(eax) == 0) goto at8C3E42;
    ecx = memory<u32>(esi + 0x3F4);
    if (memory<u32>(ecx + 0x80) != 7) goto at8C3E42;
    edi = 0;
    if (s32(memory<u32>(esi + 0x448)) <= s32(ebp)) goto at8C3E42;
at8C3E28:
    fpu.push(0.0);
    word518 = ebp;
    word51C = ecx;
    part<float>(word51C, 0) = float(fpu.pop());
    word520 = edi;
    ecx = esi;
    enter(c, entry - 0x520, 0x72CF00u, 0x8C3E37u);  // Gun_SetBarrelReloadTimer
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x448))) goto at8C3E28;
at8C3E42:
    esi = memory<u32>(esi + 0x44);
    if (esi != ebp) goto at8C3E00;
at8C3E49:
    ecx = entry - 0x4FC;
    enter(c, entry - 0x514, 0xB66400u, 0x8C3E52u);  // LuaObject_ResultCount
    ecx = entry - 0x4FC;
    esi = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x514, 0xB67700u, 0x8C3E65u);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x514, 0xB669A0u, 0x8C3E79u);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word514;
    eax = esi;
    esi = word510;
    ebp = word50C;
    ebx = word508;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x8C3CE0, "auto_script", "LuaBinding_ReloadTorpedoes", enter_8C3CE0},
};
const bool installed = install(rows);
}  // namespace
}
