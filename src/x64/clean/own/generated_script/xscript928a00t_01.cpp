// xscript928a00t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript928a00t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript928a00t {
namespace {
// 928A00
// to be polished: plain form, because: plain form asked for
void enter_928A00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionEntity_CreateLuaSelfTable;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word5C = ebx;
    word60 = ebp;
    word64 = esi;
    word68 = edi;
    edi = ecx;
    enter(c, entry - 0x68, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x23);  // MissionEntity_ApplySpawnDescriptor
    eax = memory<u16>(edi + 0x174);
    word6C = eax;
    ecx = entry - 0x50;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x34);  // NativeString_FromInt
    ebp = eax;
    esi = edi + 0x178;
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0;
    ebx = 1;
    if (zero) goto at928A72;
    eax = memory<u32>(ebp);
    word6C = ebx;
    word70 = eax;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x59);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at928A72;
    eax = memory<u32>(esi);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(esi + 4);
    word6C = eax;
    word70 = ecx;
    word74 = edx;
    enter(c, entry - 0x74, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x6F);  // _memcpy
at928A72:
    ecx = word4C;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at928A98;
    eax = word50;
    word6C = ebx;
    eax += 1;
    word70 = eax;
    word74 = ecx;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x91);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x98);  // SizedStoragePool_ReturnBlock
at928A98:
    eax = entry - 0x48;
    word6C = eax;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::scriptArgs::thisTableOf, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0xA4);  // MissionEntity_LuaSelfObject
    eax = memory<u32>(edi + 0xC0);
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at928ABE;
    if (memory<u32>(eax + 4) == 3) goto at928BEE;
at928ABE:
    ecx = entry - 0x48;
    enter(c, entry - 0x68, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0xC7);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at928B1F;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = entry - 0x20;
    ecx += 0x1A0Cu;
    word6C = edx;
    enter(c, entry - 0x6C, game::exe::fn::lua::globals, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0xE1);  // LuaStateOwner_GetGlobals
    word6C = game::exe::var::text::thisTable;  // "thisTable"
    ecx = entry - 0x34;
    word70 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x70, game::exe::fn::lua::byName, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0xF7);  // LuaObject_GetByName
    word6C = esi;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x6C, game::exe::fn::mission::setNilAtName, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x104);  // LuaObject_SetNil
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x68, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x112);  // LuaObject_Destruct
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x11F);  // LuaObject_Destruct
at928B1F:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = entry - 0x34;
    ecx += 0x1A0Cu;
    word6C = edx;
    enter(c, entry - 0x6C, game::exe::fn::lua::globals, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x135);  // LuaStateOwner_GetGlobals
    word6C = game::exe::var::text::thisTable;  // "thisTable"
    ecx = entry - 0x20;
    word70 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x70, game::exe::fn::lua::byName, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x14B);  // LuaObject_GetByName
    word6C = esi;
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x6C, game::exe::fn::mission::setTableAtName, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x158);  // LuaObject_SetNewTable
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x68, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x166);  // LuaObject_Destruct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x173);  // LuaObject_Destruct
    edx = entry - 0x20;
    word6C = edx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::scriptArgs::thisTableOf, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x17F);  // MissionEntity_LuaSelfObject
    word6C = eax;
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x6C, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x18E);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x19B);  // LuaObject_Destruct
    word6C = esi;
    word70 = game::exe::var::text::ID;
    ecx = entry - 0x48;
    enter(c, entry - 0x70, game::exe::fn::luaObject::setString, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x1AA);  // LuaObject_SetString
    word6C = game::exe::var::text::Dead;  // "Dead"
    ecx = entry - 0x58;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x1B8);  // NativeString_Assign
    word6C = ebp;
    eax = entry - 0x58;
    word70 = eax;
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x70, game::exe::fn::lua::setBool, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x1CC);  // LuaObject_SetBoolean
    eax = word54;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at928BEE;
    ecx = word58;
    word6C = ebx;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x1E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x1EE);  // SizedStoragePool_ReturnBlock
at928BEE:
    word6C = ebx;
    word70 = 3;
    ecx = entry - 0x58;
    word58 = ebp;
    word54 = ebp;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x202);  // NativeString_Resize
    eax = word54;
    if (eax == ebp) goto at928C20;
    ecx = word58;
    ecx += 1;
    word6C = ecx;
    word70 = game::exe::var::text::Ptr;  // "Ptr"
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x21D);  // _memcpy
at928C20:
    word6C = edi;
    edx = entry - 0x58;
    word70 = edx;
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x70, game::exe::fn::mission::setUserdataAtName, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x234);  // LuaObject_SetLightUserdata
    ecx = word54;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at928C56;
    eax = word58;
    word6C = ebx;
    eax += 1;
    word70 = eax;
    word74 = ecx;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x24F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x256);  // SizedStoragePool_ReturnBlock
at928C56:
    ecx = entry - 0x48;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x68, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable + 0x267);  // LuaObject_Destruct
    ecx = wordC;
    edi = word68;
    esi = word64;
    ebp = word60;
    ebx = word5C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 98D470
// to be polished: plain form, because: plain form asked for
void enter_98D470(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ecx);
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    push(c, 0);
    eax = esp + 0x10;
    push(c, eax);
    push(c, 0);
    push(c, 0x20006u);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    push(c, game::exe::var::text::SOFTWARE_Eidos_BSM_HWD);
    push(c, 0x80000002u);
    esi = edx;
    edi = ecx;
    setLow(ebx, 0);
    enter(c, esp, memory<u32>(game::exe::var::import::advapi32_RegCreateKeyExA), game::exe::fn::other::BSP_HardwareRegistry_WriteValue + 0x2E);
    if (eax != 0) goto at98D4CB;
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(esp + 0x14);
    push(c, ecx);
    push(c, edx);
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(esp + 0x1C);
    push(c, edi);
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::import::advapi32_RegSetValueExA), game::exe::fn::other::BSP_HardwareRegistry_WriteValue + 0x4A);
    if (eax != 0) goto at98D4C0;
    setLow(ebx, 1);
at98D4C0:
    ecx = memory<u32>(esp + 0xC);
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::mission::closeKey), game::exe::fn::other::BSP_HardwareRegistry_WriteValue + 0x5B);
at98D4CB:
    edi = pop(c);
    esi = pop(c);
    setLow(eax, u8(ebx));
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable), "auto_script", "MissionEntity_CreateLuaSelfTable", enter_928A00},
    {s32(game::exe::fn::other::BSP_HardwareRegistry_WriteValue), "auto_script", "HardwareRegistry_WriteValue", enter_98D470},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00928A00 = &::game::xscript928a00t::enter_928A00; extern "C" void k3_00928A00(x32::Cpu& c) { k3a_00928A00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0098D470 = &::game::xscript928a00t::enter_98D470; extern "C" void k3_0098D470(x32::Cpu& c) { k3a_0098D470(c); }   // K3 direct target (batch 6: adapter of this module)
