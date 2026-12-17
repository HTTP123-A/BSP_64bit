// by hand: fix_network, 15.12.2026; the judge: proven. msl_groups 16/12: names from the weapon group table
#include "h8be2f0_calls.h"
#include "../auto/plain_support.h"
#include "../weapons/parts/weapon_groups.h"

namespace game::h8be2f0 {
namespace {
// the mod's plane aim for the controller: while its unit is in one of the states 4 .. 7 the bar shows "planeaim". A frame may ask 17 times at most, then
// the answer is the plain one
bool planeIsAiming() {
    if (g_frame != g_askedFrame) {
        g_askedFrame = g_frame;
        g_asked = 0;
    }
    else {
        if (g_asked >= 16) return false;
        ++g_asked;
    }
    return g_aimingUnit && u32(g_aimingUnit->field_900 - 4) <= 3;
}

// 8BE2F0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_8BE2F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word4EC = memory<u32>(entry - 0x4EC);
    u32 &word4F0 = memory<u32>(entry - 0x4F0), &word4F4 = memory<u32>(entry - 0x4F4), &word4F8 = memory<u32>(entry - 0x4F8), &word4FC = memory<u32>(entry - 0x4FC);
    u32 &word500 = memory<u32>(entry - 0x500), &word504 = memory<u32>(entry - 0x504), &word508 = memory<u32>(entry - 0x508), &word50C = memory<u32>(entry - 0x50C);
    u32 &word510 = memory<u32>(entry - 0x510);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::LuaBinding_GetPlayerActWeapon;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word4F8 = ebx;
    word4FC = ebp;
    word500 = esi;
    word504 = edi;
    ebx = 1;
    word508 = ebx;
    word4EC = ecx;
    ebp = 0;
    word50C = 0x20u;
    ecx = entry - 0x4F4;
    word4F4 = ebp;
    word4F0 = ebp;
    enter(c, entry - 0x50C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x3E);  // NativeString_Resize
    edi = word4F0;
    if (edi == ebp) goto at8BE35A;
    esi = word4F4;
    esi += ebx;
    word508 = esi;
    word50C = game::exe::var::text::luaMW_GetPlayerActWeapon_failed;  // "luaMW_GetPlayerActWeapon failed:"
    word510 = edi;
    enter(c, entry - 0x510, game::exe::fn::other::memcpy, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x58);  // _memcpy
    word508 = ebx;
    word50C = esi;
    word510 = edi;
    enter(c, entry - 0x510, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x63);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x6A);  // SizedStoragePool_ReturnBlock
at8BE35A:
    edi |= 0xFFFFFFFFu;
    if ((memory<u8>(game::exe::var::data::data_F8858C) & u8(ebx)) != 0) goto at8BE3AB;
    memory<u32>(game::exe::var::data::data_F8858C) |= ebx;
    word508 = game::exe::var::text::luakod;  // "luakod"
    ecx = entry - 0x4F4;
    word4 = ebp;
    enter(c, entry - 0x508, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x90);  // NativeString_Assign
    ecx = word4F0;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F88588) = ebp;
    if (zero) goto at8BE3A4;
    eax = word4F4;
    word508 = ebx;
    eax += 1;
    word50C = eax;
    word510 = ecx;
    enter(c, entry - 0x510, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0xAD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0xB4);  // SizedStoragePool_ReturnBlock
at8BE3A4:
    word4 = edi;
at8BE3AB:
    eax = word4EC;
    word508 = eax;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x508, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0xC9);  // LuaStateOwner_ConstructBorrowed
    ecx = entry - 0x4E8;
    word508 = ecx;
    ecx = entry - 0x4D4;
    word4 = ebx;
    enter(c, entry - 0x508, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0xDE);  // LuaObject_OpenCallFrame
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0x50);
    eax = memory<u32>(eax + 0x44);
    goto at1251800;
at8BE3E1:
    word508 = ecx;
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x508, game::exe::fn::script::BSP_LuaObject_PushCString, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x103);  // LuaObject_PushCString
    ecx = entry - 0x4E8;
    enter(c, entry - 0x504, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x10C);  // LuaObject_ResultCount
    ecx = entry - 0x4E8;
    esi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x504, game::exe::fn::lua::end, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x11E);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = edi;
    enter(c, entry - 0x504, game::exe::fn::mission::endScripts, game::exe::fn::script::LuaBinding_GetPlayerActWeapon + 0x12E);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word504;
    eax = esi;
    esi = word500;
    ebp = word4FC;
    ebx = word4F8;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
at1251800:
    ecx = memory<u32>(eax * 4 + game::exe::var::data::data_E0CFC4);
    word508 = eax;
    eax = memory<u32>(game::exe::var::ultra::ultra_125501C);
    if (eax == memory<u32>(game::exe::var::ultra::ultra_1255200)) goto at1251823;
    memory<u32>(game::exe::var::ultra::ultra_1255200) = eax;
    memory<u32>(game::exe::var::ultra::ultra_1255204) &= 0;
    goto at1251832;
at1251823:
    if (memory<u32>(game::exe::var::ultra::ultra_1255204) >= 0x10u) goto at125184E;
    ++memory<u32>(game::exe::var::ultra::ultra_1255204);
at1251832:
    eax = memory<u32>(game::exe::var::ultra::ultra_1255000);
    if (eax == 0) goto at125184E;
    eax = memory<u32>(eax + 0x900);
    eax -= 4;
    if (eax > 3) goto at125184E;
    ecx = game::exe::var::ultra::ultra_1251854;
at125184E:
    eax = word508;
    goto at8BE3E1;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_GetPlayerActWeapon), "auto_script", "LuaBinding_GetPlayerActWeapon", enter_8BE2F0},
};
const bool installed = install(rows);
}  // namespace
}
