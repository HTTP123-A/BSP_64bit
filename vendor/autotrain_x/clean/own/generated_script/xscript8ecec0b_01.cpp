// xscript8ecec0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8ecec0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8ecec0b {
namespace {
// 8ECEC0
// to be polished: plain form, because: plain form asked for
void enter_8ECEC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCA4480u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ecx);
    eax = 0x1510u;
    esp -= eax;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    memory<u32>(esp + 0x44) = ecx;
    push(c, edi);
    ecx = esp + 0xA8;
    enter(c, esp, 0xB66BD0u, 0x8ECEFAu);  // LuaStateOwner_Construct
    ebp = 0;
    push(c, 4);
    ecx = esp + 0xAC;
    memory<u32>(esp + 0x1530) = ebp;
    enter(c, esp, 0xB6A020u, 0x8ECF11u);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x25u);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebp;
    memory<u32>(esp + 0x1C) = ebp;
    enter(c, esp, 0x41DD40u, 0x8ECF26u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebp) goto at8ECF44;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD16248u);  // "Scripts/datatables/PowerupClasses.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x8ECF41u);  // _memcpy
    esp += 0xCu;
at8ECF44:
    push(c, ebp);
    edx = esp + 0x14;
    push(c, edx);
    ecx = esp + 0xB0;
    memory<u8>(esp + 0x1534) = u8(1);
    enter(c, esp, 0xB69D40u, 0x8ECF5Eu);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0);
    if (zero) goto at8ECF85;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x8ECF7Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8ECF85u);  // SizedStoragePool_ReturnBlock
at8ECF85:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, 0x41DD40u, 0x8ECF9Au);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == ebp) goto at8ECFB8;
    ecx = memory<u32>(esp + 0x4C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD16244u);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x8ECFB5u);  // _memcpy
    esp += 0xCu;
at8ECFB8:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x1534) = u8(2);
    memory<u32>(esp + 0x5C) = ebp;
    memory<u32>(esp + 0x60) = ebp;
    enter(c, esp, 0x41DD40u, 0x8ECFD5u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x58);
    if (eax == ebp) goto at8ECFF3;
    edx = memory<u32>(esp + 0x54);
    edx += 1;
    push(c, edx);
    push(c, 0xD16240u);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x8ECFF0u);  // _memcpy
    esp += 0xCu;
at8ECFF3:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x64;
    memory<u8>(esp + 0x1534) = u8(3);
    memory<u32>(esp + 0x64) = ebp;
    memory<u32>(esp + 0x68) = ebp;
    enter(c, esp, 0x41DD40u, 0x8ED010u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x60);
    if (eax == ebp) goto at8ED02E;
    ecx = memory<u32>(esp + 0x5C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD1623Cu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x8ED02Bu);  // _memcpy
    esp += 0xCu;
at8ED02E:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x6C;
    memory<u8>(esp + 0x1534) = u8(4);
    memory<u32>(esp + 0x6C) = ebp;
    memory<u32>(esp + 0x70) = ebp;
    enter(c, esp, 0x41DD40u, 0x8ED04Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x68);
    if (eax == ebp) goto at8ED069;
    edx = memory<u32>(esp + 0x64);
    edx += 1;
    push(c, edx);
    push(c, 0xD16238u);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x8ED066u);  // _memcpy
    esp += 0xCu;
at8ED069:
    eax = esp + 0x94;
    push(c, eax);
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x1530) = u8(5);
    enter(c, esp, 0xB67980u, 0x8ED085u);  // LuaStateOwner_GetGlobals
    push(c, 0xCEBAE0u);  // "PowerupClasses"
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1534) = u8(6);
    enter(c, esp, 0xB67800u, 0x8ED0A1u);  // LuaObject_GetByName
    ecx = esp + 0x94;
    memory<u8>(esp + 0x152C) = u8(8);
    enter(c, esp, 0xB67700u, 0x8ED0B5u);  // LuaObject_Destruct
    esp -= 0x14u;
    edx = esp + 0x94;
    ecx = esp;
    memory<u32>(esp + 0x2C) = esp;
    push(c, edx);
    enter(c, esp, 0xB66FA0u, 0x8ED0CBu);  // LuaObject_CopyConstruct
    ecx = esp + 0x80;
    enter(c, esp, 0x4425C0u, 0x8ED0D7u);  // LuaReader_Construct
    eax += 4;
    esi = 0xCE44FCu;
    push(c, eax);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x1530) = u8(0xAu);
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, 0x44DA70u, 0x8ED0F5u);  // STL_inst_0044da70
    memory<u32>(esp + 0x6C) = esi;
    ecx = esp + 0x70;
    memory<u8>(esp + 0x152C) = u8(0xDu);
    enter(c, esp, 0x441210u, 0x8ED10Au);  // LuaObjectVector_Tidy
    esi = 1;
    eax = esp + 0x4C;
    memory<u8>(esp + 0x152C) = u8(0xCu);
    memory<u32>(esp + 0x6C) = 0xCE374Cu;
    memory<u32>(esp + 0x40) = esi;
    memory<u32>(esp + 0x38) = eax;
    goto at8ED130;
at8ED130:
    esp -= 8;
    eax = esp;
    ecx = esp + 0x24;
    memory<u32>(esp + 0x20) = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = esi;
    enter(c, esp, 0xBD8E20u, 0x8ED14Bu);  // LuaReader_EnterKey
    eax = esp + 0xD48;
    ecx = 0xF9u;
    goto at8ED160;
at8ED160:
    memory<u32>(eax) = 0xFFFFFFFFu;
    eax += 8;
    ecx -= 1;
    if (s32(ecx) >= 0) goto at8ED160;
    ecx = esp + 0xD48;
    push(c, ecx);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x151C) = ebp;
    enter(c, esp, 0xBD5F50u, 0x8ED186u);  // LuaReader_EnumerateKeys
    { const u32 left = memory<u32>(esp + 0x1518), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x18) = ebp;
    if (less || zero) goto at8ED3E6;
    edx = esp + 0xD4C;
    memory<u32>(esp + 0x3C) = edx;
at8ED1A2:
    eax = memory<u32>(esp + 0x3C);
    esi = memory<u32>(eax);
    eax = esi;
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x34) = ebp;
    edx = eax + 1;
at8ED1B5:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at8ED1B5;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, 0x41DD40u, 0x8ED1CCu);  // NativeString_Resize
    edi = memory<u32>(esp + 0x34);
    if (edi == ebp) goto at8ED1E6;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x8ED1E3u);  // _memcpy
    esp += 0xCu;
at8ED1E6:
    esp -= 8;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    eax = esp;
    memory<u8>(esp + 0x1534) = u8(0xEu);
    memory<u32>(esp + 0x4C) = esp;
    memory<u32>(eax) = ebp;
    ecx = edi;
    if (!zero) goto at8ED204;
    ecx = 0xF88C34u;
at8ED204:
    memory<u32>(eax + 4) = ecx;
    ecx = esp + 0x24;
    enter(c, esp, 0xBD8E20u, 0x8ED210u);  // LuaReader_EnterKey
    eax = esp + 0x570;
    ecx = 0xF9u;
    esp = esp;
at8ED220:
    memory<u32>(eax) = 0xFFFFFFFFu;
    eax += 8;
    ecx -= 1;
    if (s32(ecx) >= 0) goto at8ED220;
    edx = esp + 0x570;
    push(c, edx);
    ecx = esp + 0x20;
    memory<u32>(esp + 0xD44) = ebp;
    enter(c, esp, 0xBD5F50u, 0x8ED246u);  // LuaReader_EnumerateKeys
    { const u32 left = memory<u32>(esp + 0xD40), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x44) = ebp;
    if (less || zero) goto at8ED399;
    ebx = esp + 0x570;
    edi = edi;
at8ED260:
    esi = memory<u32>(ebx + 4);
    eax = esi;
    memory<u32>(esp + 0x10) = ebp;
    memory<u32>(esp + 0x14) = ebp;
    edx = eax + 1;
at8ED270:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at8ED270;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0x41DD40u, 0x8ED287u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x14);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x10);
    if (zero) goto at8ED2A1;
    eax = ebp + 1;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x8ED29Eu);  // _memcpy
    esp += 0xCu;
at8ED2A1:
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x4C);
    ecx += 0x14u;
    memory<u8>(esp + 0x1530) = u8(0xFu);
    enter(c, esp, 0x8EB4A0u, 0x8ED2BAu);  // PowerupClassMap_LookupOrInsert
    esi = eax;
    edx = esp + 0x10;
    if (esi == edx) goto at8ED2E2;
    push(c, 1);
    push(c, ebp);
    ecx = esi;
    enter(c, esp, 0x41DD40u, 0x8ED2CEu);  // NativeString_Resize
    if (ebp == 0) goto at8ED2E2;
    eax = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(esi + 4);
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x8ED2DFu);  // _memcpy
    esp += 0xCu;
at8ED2E2:
    ecx = memory<u32>(esp + 0x40);
    memory<u32>(esi + 8) = ecx;
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(ebx);
    push(c, edx);
    edx = memory<u32>(esp + 0x20);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esp + 0x24;
    enter(c, esp, eax, 0x8ED2FDu);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x8E7350u, 0x8ED309u);  // PowerupClass_LoadLua
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 8);
    ecx = esp + 0x1C;
    enter(c, esp, eax, 0x8ED316u);
    if (memory<u8>(esi + 0xCC) == 0) goto at8ED359;
    esi = memory<u32>(esp + 0x48);
    ecx = esp + 0x10;
    push(c, ecx);
    edx = esp + 0x34;
    esi += 0x1B8u;
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x8EC460u, 0x8ED33Au);  // PowerupRandomNameMap_LookupOrInsert
    ecx = eax;
    enter(c, esp, 0x450540u, 0x8ED341u);  // STL_CheckedNativeStringVector_Append_00450540
    ecx = memory<u32>(esp + 0x38);
    eax = esp + 0x10;
    push(c, eax);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x8EC460u, 0x8ED352u);  // PowerupRandomNameMap_LookupOrInsert
    ecx = eax;
    enter(c, esp, 0x450540u, 0x8ED359u);  // STL_CheckedNativeStringVector_Append_00450540
at8ED359:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0xEu);
    if (zero) goto at8ED378;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x8ED371u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8ED378u);  // SizedStoragePool_ReturnBlock
at8ED378:
    eax = memory<u32>(esp + 0x44);
    eax += 1;
    ebx += 8;
    ebp = 0;
    { const u32 left = eax, right = memory<u32>(esp + 0xD40), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x44) = eax;
    if (less) goto at8ED260;
    edi = memory<u32>(esp + 0x34);
at8ED399:
    ecx = esp + 0x1C;
    enter(c, esp, 0xBD7A20u, 0x8ED3A2u);  // LuaReader_LeaveKeyThunk
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0xCu);
    if (zero) goto at8ED3C5;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x8ED3BEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8ED3C5u);  // SizedStoragePool_ReturnBlock
at8ED3C5:
    eax = memory<u32>(esp + 0x18);
    memory<u32>(esp + 0x3C) += 8;
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esp + 0x1518), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x18) = eax;
    if (less) goto at8ED1A2;
    esi = memory<u32>(esp + 0x40);
at8ED3E6:
    ecx = esp + 0x1C;
    enter(c, esp, 0xBD7A20u, 0x8ED3EFu);  // LuaReader_LeaveKeyThunk
    memory<u32>(esp + 0x38) += 8;
    esi += 1;
    { const u32 left = esi, right = 3, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x40) = esi;
    if (less || zero) goto at8ED130;
    memory<u32>(esp + 0x1C) = 0xCE44FCu;
    esi = memory<u32>(esp + 0x24);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0x10u);
    if (zero) goto at8ED43F;
    edi = memory<u32>(esp + 0x28);
    if (esi == edi) goto at8ED436;
at8ED424:
    ecx = esi;
    enter(c, esp, 0xB67700u, 0x8ED42Bu);  // LuaObject_Destruct
    esi += 0x14u;
    if (esi != edi) goto at8ED424;
    esi = memory<u32>(esp + 0x24);
at8ED436:
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x8ED43Cu);  // _free
    esp += 4;
at8ED43F:
    ecx = esp + 0x80;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x1C) = 0xCE374Cu;
    memory<u8>(esp + 0x152C) = u8(5);
    enter(c, esp, 0xB67700u, 0x8ED467u);  // LuaObject_Destruct
    push(c, 0x41DD20u);
    push(c, 4);
    push(c, 8);
    edx = esp + 0x58;
    push(c, edx);
    memory<u8>(esp + 0x153C) = u8(0);
    enter(c, esp, 0xBF7C6Eu, 0x8ED482u);
    ecx = esp + 0xA8;
    memory<u32>(esp + 0x152C) = 0xFFFFFFFFu;
    enter(c, esp, 0xB669A0u, 0x8ED499u);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x1524);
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
    {0x8ECEC0, "auto_script", "PowerupConfig_LoadLua", enter_8ECEC0},
};
const bool installed = install(rows);
}  // namespace
}
