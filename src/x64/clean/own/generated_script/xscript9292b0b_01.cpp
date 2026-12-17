// xscript9292b0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript9292b0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript9292b0b {
namespace {
// 9292B0
// to be polished: plain form, because: plain form asked for
void enter_9292B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::camera::EH_UnitClassLuaBinding;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word68 = ebx;
    word6C = esi;
    eax = entry - 0x5C;
    word70 = eax;
    enter(c, entry - 0x70, game::exe::fn::scriptArgs::thisTableOf, game::exe::fn::unit::bindLuaClass + 0x24);  // MissionEntity_LuaSelfObject
    ebx = 0;
    word70 = 1;
    word74 = 7;
    ecx = entry - 0x64;
    word4 = ebx;
    word64 = ebx;
    word60 = ebx;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::unit::bindLuaClass + 0x3F);  // NativeString_Resize
    eax = word60;
    if (eax == ebx) goto at92930D;
    ecx = word64;
    ecx += 1;
    word70 = ecx;
    word74 = game::exe::var::text::ClassID;  // "ClassID"
    word78 = eax;
    enter(c, entry - 0x78, game::exe::fn::other::memcpy, game::exe::fn::unit::bindLuaClass + 0x5A);  // _memcpy
at92930D:
    esi = arg1;
    word70 = esi;
    edx = entry - 0x64;
    word74 = edx;
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x74, game::exe::fn::scriptArgs::setField, game::exe::fn::unit::bindLuaClass + 0x75);  // LuaObject_SetNativeStringInteger
    ecx = word60;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at929348;
    eax = word64;
    word70 = 1;
    eax += 1;
    word74 = eax;
    word78 = ecx;
    enter(c, entry - 0x78, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::unit::bindLuaClass + 0x91);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::unit::bindLuaClass + 0x98);  // SizedStoragePool_ReturnBlock
at929348:
    eax = arg2;
    word70 = eax;
    word74 = game::exe::var::text::Name;  // "Name"
    ecx = entry - 0x5C;
    enter(c, entry - 0x74, game::exe::fn::mission::setTextAtName, game::exe::fn::unit::bindLuaClass + 0xAB);  // LuaObject_SetCString
    word70 = 1;
    word74 = 5;
    ecx = entry - 0x64;
    word64 = ebx;
    word60 = ebx;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::unit::bindLuaClass + 0xC0);  // NativeString_Resize
    eax = word60;
    if (eax == ebx) goto at92938E;
    ecx = word64;
    ecx += 1;
    word70 = ecx;
    word74 = game::exe::var::text::Class;  // "Class"
    word78 = eax;
    enter(c, entry - 0x78, game::exe::fn::other::memcpy, game::exe::fn::unit::bindLuaClass + 0xDB);  // _memcpy
at92938E:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = entry - 0x20;
    ecx += 0x1A0Cu;
    word70 = edx;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x70, game::exe::fn::lua::globals, game::exe::fn::unit::bindLuaClass + 0xF9);  // LuaStateOwner_GetGlobals
    word70 = game::exe::var::text::VehicleClass;  // "VehicleClass"
    ecx = entry - 0x34;
    word74 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x74, game::exe::fn::lua::byName, game::exe::fn::unit::bindLuaClass + 0x10F);  // LuaObject_GetByName
    word70 = esi;
    edx = entry - 0x48;
    word74 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x74, game::exe::fn::lua::byIndex, game::exe::fn::unit::bindLuaClass + 0x121);  // LuaObject_GetByIndex
    word70 = eax;
    eax = entry - 0x64;
    word74 = eax;
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x74, game::exe::fn::mission::setValueAtName, game::exe::fn::unit::bindLuaClass + 0x135);  // LuaObject_SetObject
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x6C, game::exe::fn::lua::end, game::exe::fn::unit::bindLuaClass + 0x143);  // LuaObject_Destruct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x6C, game::exe::fn::lua::end, game::exe::fn::unit::bindLuaClass + 0x151);  // LuaObject_Destruct
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x6C, game::exe::fn::lua::end, game::exe::fn::unit::bindLuaClass + 0x15F);  // LuaObject_Destruct
    eax = word60;
    esi = word6C;
    part<u8>(word4, 0) = u8(u8(ebx));
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ebx = word68;
    if (zero) goto at929433;
    ecx = word64;
    word68 = 1;
    ecx += 1;
    word6C = ecx;
    word70 = eax;
    enter(c, entry - 0x70, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::unit::bindLuaClass + 0x17C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::unit::bindLuaClass + 0x183);  // SizedStoragePool_ReturnBlock
at929433:
    ecx = entry - 0x5C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x64, game::exe::fn::lua::end, game::exe::fn::unit::bindLuaClass + 0x194);  // LuaObject_Destruct
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::unit::bindLuaClass), "auto_script", "Unit_BindLuaClass", enter_9292B0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009292B0 = &::game::xscript9292b0b::enter_9292B0; extern "C" void k3_009292B0(x32::Cpu& c) { k3a_009292B0(c); }   // K3 direct target (batch 6: adapter of this module)
