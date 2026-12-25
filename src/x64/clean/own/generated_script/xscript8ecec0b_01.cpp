// xscript8ecec0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8ecec0b_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/named_keys.h"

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
    push(c, game::exe::fn::eh::BSP_PowerupConfig_LoadLua);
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
    enter(c, esp, game::exe::fn::mission::constructScripts, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x3A);  // LuaStateOwner_Construct
    ebp = 0;
    push(c, 4);
    ecx = esp + 0xAC;
    memory<u32>(esp + 0x1530) = ebp;
    enter(c, esp, game::exe::fn::mission::openScripts, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x51);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x25u);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebp;
    memory<u32>(esp + 0x1C) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x66);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebp) goto at8ECF44;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_datatables_PowerupClasses_lua);  // "Scripts/datatables/PowerupClasses.lua"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x81);  // _memcpy
    esp += 0xCu;
at8ECF44:
    push(c, ebp);
    edx = esp + 0x14;
    push(c, edx);
    ecx = esp + 0xB0;
    memory<u8>(esp + 0x1534) = u8(1);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x9E);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0);
    if (zero) goto at8ECF85;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0xBE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0xC5);  // SizedStoragePool_ReturnBlock
at8ECF85:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0xDA);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == ebp) goto at8ECFB8;
    ecx = memory<u32>(esp + 0x4C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_D16244);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0xF5);  // _memcpy
    esp += 0xCu;
at8ECFB8:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x1534) = u8(2);
    memory<u32>(esp + 0x5C) = ebp;
    memory<u32>(esp + 0x60) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x115);  // NativeString_Resize
    eax = memory<u32>(esp + 0x58);
    if (eax == ebp) goto at8ECFF3;
    edx = memory<u32>(esp + 0x54);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::rdata::rdata_D16240);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x130);  // _memcpy
    esp += 0xCu;
at8ECFF3:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x64;
    memory<u8>(esp + 0x1534) = u8(3);
    memory<u32>(esp + 0x64) = ebp;
    memory<u32>(esp + 0x68) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x150);  // NativeString_Resize
    eax = memory<u32>(esp + 0x60);
    if (eax == ebp) goto at8ED02E;
    ecx = memory<u32>(esp + 0x5C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_D1623C);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x16B);  // _memcpy
    esp += 0xCu;
at8ED02E:
    push(c, 1);
    push(c, 2);
    ecx = esp + 0x6C;
    memory<u8>(esp + 0x1534) = u8(4);
    memory<u32>(esp + 0x6C) = ebp;
    memory<u32>(esp + 0x70) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x18B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x68);
    if (eax == ebp) goto at8ED069;
    edx = memory<u32>(esp + 0x64);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::rdata::rdata_D16238);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x1A6);  // _memcpy
    esp += 0xCu;
at8ED069:
    eax = esp + 0x94;
    push(c, eax);
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x1530) = u8(5);
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x1C5);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::PowerupClasses);  // "PowerupClasses"
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1534) = u8(6);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x1E1);  // LuaObject_GetByName
    ecx = esp + 0x94;
    memory<u8>(esp + 0x152C) = u8(8);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x1F5);  // LuaObject_Destruct
    esp -= 0x14u;
    edx = esp + 0x94;
    ecx = esp;
    memory<u32>(esp + 0x2C) = esp;
    push(c, edx);
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x20B);  // LuaObject_CopyConstruct
    ecx = esp + 0x80;
    enter(c, esp, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x217);  // LuaReader_Construct
    eax += 4;
    esi = game::exe::vtable::LuaReader;
    push(c, eax);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x1530) = u8(0xAu);
    memory<u32>(esp + 0x20) = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_0044da70, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x235);  // STL_inst_0044da70
    memory<u32>(esp + 0x6C) = esi;
    ecx = esp + 0x70;
    memory<u8>(esp + 0x152C) = u8(0xDu);
    enter(c, esp, game::exe::fn::script::BSP_LuaObjectVector_Tidy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x24A);  // LuaObjectVector_Tidy
    esi = 1;
    eax = esp + 0x4C;
    memory<u8>(esp + 0x152C) = u8(0xCu);
    memory<u32>(esp + 0x6C) = game::exe::vtable::ReadArchive;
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
    enter(c, esp, game::exe::fn::saved::enterKey, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x28B);  // LuaReader_EnterKey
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
    enter(c, esp, game::exe::fn::script::BSP_LuaReader_EnumerateKeys, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x2C6);  // LuaReader_EnumerateKeys
    game::dropUnnamedKeys(esp + 0xD48, "power-ups");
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x30C);  // NativeString_Resize
    edi = memory<u32>(esp + 0x34);
    if (edi == ebp) goto at8ED1E6;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x323);  // _memcpy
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
    ecx = game::exe::var::data::data_F88C34;
at8ED204:
    memory<u32>(eax + 4) = ecx;
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::saved::enterKey, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x350);  // LuaReader_EnterKey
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
    enter(c, esp, game::exe::fn::script::BSP_LuaReader_EnumerateKeys, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x386);  // LuaReader_EnumerateKeys
    game::dropUnnamedKeys(esp + 0x570, "power-ups");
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x3C7);  // NativeString_Resize
    edi = memory<u32>(esp + 0x14);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x10);
    if (zero) goto at8ED2A1;
    eax = ebp + 1;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x3DE);  // _memcpy
    esp += 0xCu;
at8ED2A1:
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x4C);
    ecx += 0x14u;
    memory<u8>(esp + 0x1530) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x3FA);  // PowerupClassMap_LookupOrInsert
    esi = eax;
    edx = esp + 0x10;
    if (esi == edx) goto at8ED2E2;
    push(c, 1);
    push(c, ebp);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x40E);  // NativeString_Resize
    if (ebp == 0) goto at8ED2E2;
    eax = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(esi + 4);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x41F);  // _memcpy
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
    enter(c, esp, eax, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x43D);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::script::BSP_PowerupClass_LoadLua, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x449);  // PowerupClass_LoadLua
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edx + 8);
    ecx = esp + 0x1C;
    enter(c, esp, eax, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x456);
    if (memory<u8>(esi + 0xCC) == 0) goto at8ED359;
    esi = memory<u32>(esp + 0x48);
    ecx = esp + 0x10;
    push(c, ecx);
    edx = esp + 0x34;
    esi += 0x1B8u;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::mission::variantsOf, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x47A);  // PowerupRandomNameMap_LookupOrInsert
    ecx = eax;
    enter(c, esp, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x481);  // STL_CheckedNativeStringVector_Append_00450540
    ecx = memory<u32>(esp + 0x38);
    eax = esp + 0x10;
    push(c, eax);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::mission::variantsOf, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x492);  // PowerupRandomNameMap_LookupOrInsert
    ecx = eax;
    enter(c, esp, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x499);  // STL_CheckedNativeStringVector_Append_00450540
at8ED359:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0xEu);
    if (zero) goto at8ED378;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x4B1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x4B8);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::saved::leaveKey, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x4E2);  // LuaReader_LeaveKeyThunk
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0xCu);
    if (zero) goto at8ED3C5;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x4FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x505);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::saved::leaveKey, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x52F);  // LuaReader_LeaveKeyThunk
    memory<u32>(esp + 0x38) += 8;
    esi += 1;
    { const u32 left = esi, right = 3, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x40) = esi;
    if (less || zero) goto at8ED130;
    memory<u32>(esp + 0x1C) = game::exe::vtable::LuaReader;
    esi = memory<u32>(esp + 0x24);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x152C) = u8(0x10u);
    if (zero) goto at8ED43F;
    edi = memory<u32>(esp + 0x28);
    if (esi == edi) goto at8ED436;
at8ED424:
    ecx = esi;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x56B);  // LuaObject_Destruct
    esi += 0x14u;
    if (esi != edi) goto at8ED424;
    esi = memory<u32>(esp + 0x24);
at8ED436:
    push(c, esi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x57C);  // _free
    esp += 4;
at8ED43F:
    ecx = esp + 0x80;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x1C) = game::exe::vtable::ReadArchive;
    memory<u8>(esp + 0x152C) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x5A7);  // LuaObject_Destruct
    push(c, game::exe::fn::other::BSP_NativeString_DestroyStorage);
    push(c, 4);
    push(c, 8);
    edx = esp + 0x58;
    push(c, edx);
    memory<u8>(esp + 0x153C) = u8(0);
    enter(c, esp, game::exe::fn::other::fn_BF7C6E, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x5C2);
    ecx = esp + 0xA8;
    memory<u32>(esp + 0x152C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::script::BSP_PowerupConfig_LoadLua + 0x5D9);  // LuaStateOwner_Close_00b669a0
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
    {s32(game::exe::fn::script::BSP_PowerupConfig_LoadLua), "auto_script", "PowerupConfig_LoadLua", enter_8ECEC0},
};
const bool installed = install(rows);
}  // namespace
}
