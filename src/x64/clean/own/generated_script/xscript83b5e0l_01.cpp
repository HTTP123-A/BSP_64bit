// xscript83b5e0l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript83b5e0l_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript83b5e0l {
namespace {
// 83B5E0
// to be polished: plain form, because: plain form asked for
void enter_83B5E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_GameSettings_LoadFromLuaGlobals);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xCA4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    ecx = esp + 0x7E8;
    enter(c, esp, game::exe::fn::mission::constructScripts, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x33);  // LuaStateOwner_Construct
    edi = 0;
    push(c, 0x41u);
    ecx = esp + 0x7EC;
    memory<u32>(esp + 0xCC0) = edi;
    enter(c, esp, game::exe::fn::mission::openScripts, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at83B65D;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_global_luaMW_init_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7A);  // _memcpy
    esp += 0xCu;
at83B65D:
    push(c, edi);
    edx = esp + 0x24;
    push(c, edx);
    ecx = esp + 0x7F0;
    memory<u8>(esp + 0xCC4) = u8(1);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x97);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0);
    if (zero) goto at83B69E;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xBE);  // SizedStoragePool_ReturnBlock
at83B69E:
    push(c, 1);
    push(c, 0x22u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD3);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at83B6D1;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_datatables_ShipGlobals_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xEE);  // _memcpy
    esp += 0xCu;
at83B6D1:
    push(c, edi);
    edx = esp + 0x24;
    push(c, edx);
    ecx = esp + 0x7F0;
    memory<u8>(esp + 0xCC4) = u8(2);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x10B);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0);
    if (zero) goto at83B712;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x12B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x132);  // SizedStoragePool_ReturnBlock
at83B712:
    eax = esp + 0x6BC;
    push(c, eax);
    ecx = esp + 0x7EC;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x146);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::ShipGlobals);  // "ShipGlobals"
    ecx = esp + 0x90;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(3);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x162);  // LuaObject_GetByName
    ecx = esp + 0x6BC;
    memory<u8>(esp + 0xCBC) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x176);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipAvoidance);  // "ShipAvoidance"
    edx = esp + 0xCC;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x18F);  // LuaObject_GetByName
    push(c, game::exe::var::text::CollectTimer);  // "CollectTimer"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    memory<u8>(esp + 0xCC4) = u8(6);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1AD);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(7);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C3);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(8);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D2);  // LuaObject_GetNumber
    memory<float>(esi + 0x190) = float(fpu.pop());
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(7);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E9);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1FA);  // LuaObject_Destruct
    push(c, game::exe::var::text::CollectTimer);  // "CollectTimer"
    edx = esp + 0x48;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x210);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(9);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x226);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x235);  // LuaObject_GetNumber
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(9);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x24C);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x25D);  // LuaObject_Destruct
    push(c, game::exe::var::text::CollectDist);  // "CollectDist"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x273);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x282);  // LuaObject_GetNumber
    memory<float>(esi + 0x198) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(6);
    ecx = esp + 0x6C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x299);  // LuaObject_Destruct
    push(c, game::exe::var::text::CollectHitTime);  // "CollectHitTime"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2AF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2BE);  // LuaObject_GetNumber
    memory<float>(esi + 0x19C) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D5);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_ArriveTimeMin);  // "NearbyShip_ArriveTimeMin"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2EB);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x304);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x31B);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_ArriveDistMin);  // "NearbyShip_ArriveDistMin"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x331);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3868));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x34A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x361);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_PosSpeedCorrig);  // "NearbyShip_PosSpeedCorrig"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x377);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x390);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A7);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_EstPos_DistLimitMul);  // "NearbyShip_EstPos_DistLimitMul"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3BD);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x10u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D6);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3ED);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_EstPos_MinShipLength);  // "NearbyShip_EstPos_MinShipLength"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x403);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x11u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x41C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x433);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_EstPos_ShipLengthLimitMul);  // "NearbyShip_EstPos_ShipLengthLimitMul"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x449);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF4848));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x12u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x462);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x479);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_MyMinSpdRatio);  // "NearbyShip_MyMinSpdRatio"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x48F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D30));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x13u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A8);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4BF);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_EstPos_ShipSpdMul);  // "NearbyShip_EstPos_ShipSpdMul"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D5);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEE07C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x14u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4EE);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1BC) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x505);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_EstPos_SizeDecMul);  // "NearbyShip_EstPos_SizeDecMul"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x51B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x15u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x534);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x54B);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    push(c, game::exe::var::text::NearbyShip_EstPos_SizeDecMin);  // "NearbyShip_EstPos_SizeDecMin"
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x561);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x16u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x57A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x591);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_NextCornerReachDistAddOn);  // "NearbyShip_NextCornerReachDistAddOn"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A7);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x17u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5C0);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D7);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_MovePathLineCheckThreshold);  // "NearbyShip_MovePathLineCheckThreshold"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5ED);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE386C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x18u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x606);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1CC) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x61D);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_WayClearCheckTime);  // "NearbyShip_WayClearCheckTime"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x633);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x19u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x64C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x663);  // LuaObject_Destruct
    push(c, game::exe::var::text::HitDetector_LastHitDistAddOn);  // "HitDetector_LastHitDistAddOn"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x679);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Au);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x692);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A9);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyShip_GoAwaySpdAdd);  // "NearbyShip_GoAwaySpdAdd"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6BF);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D8);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6EF);  // LuaObject_Destruct
    ebx = esi + 0x1DC;
    memory<u8>(esi + 4) = u8(1);
    edi = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= edi) goto at83BCE6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x706);  // LIBCRT_unmatched_00bf6713
at83BCE6:
    ebp = memory<u32>(ebx + 4);
    if (ebp <= memory<u32>(ebx + 8)) goto at83BCF3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x713);  // LIBCRT_unmatched_00bf6713
at83BCF3:
    push(c, edi);
    push(c, ebx);
    push(c, ebp);
    push(c, ebx);
    ecx = esp + 0x128;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::script::fn_839700, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x726);
    push(c, game::exe::var::text::RightOfWayValues);  // "RightOfWayValues"
    edx = esp + 0x5D0;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x73F);  // LuaObject_GetByName
    push(c, 1);
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0x5D4;
    memory<u8>(esp + 0xCC4) = u8(0x1Cu);
    memory<u32>(esp + 0x30) = 1;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x762);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Du);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x773);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at83BED4;
    goto at83BD60;
at83BD60:
    memory<u32>(esp + 0x28) += 1;
    push(c, 1);
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::scriptArgs::argument, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x795);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7A4);  // LuaObject_GetString
    edi = eax;
    eax = 0;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    eax = edi;
    edx = eax + 1;
at83BD95:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at83BD95;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7CC);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x24);
    if (ebp == 0) goto at83BDC6;
    edx = memory<u32>(esp + 0x20);
    edx += 1;
    push(c, edx);
    push(c, edi);
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7E3);  // _memcpy
    esp += 0xCu;
at83BDC6:
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x20u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7F7);  // LuaObject_Destruct
    push(c, 2);
    eax = esp + 0xE0;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::scriptArgs::argument, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x80A);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x21u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x819);  // LuaObject_GetNumber
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x20u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x831);  // LuaObject_Destruct
    edi = 0;
    goto at83BE20;
at83BE20:
    { const u32 result = u32(ebp); zero = result == 0; }
    eax = memory<u32>(edi * 4 + game::exe::var::data::data_E0CD80);
    if (!zero) goto at83C663;
    if (eax == 0) goto at83BE47;
    edx = eax + 1;
at83BE36:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at83BE36;
    eax -= edx;
    if (eax != 0) goto at83C68A;
at83BE47:
    if (edi == 0x61u) goto at83BE71;
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = ebx;
    memory<u32>(esp + 0x84) = edi;
    memory<u32>(esp + 0x88) = x0.u[0];
    enter(c, esp, game::exe::fn::other::fn_83A880, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x891);
at83BE71:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x1Du);
    if (zero) goto at83BE94;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x8AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x8B4);  // SizedStoragePool_ReturnBlock
at83BE94:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x8C5);  // LuaObject_Destruct
    edx = memory<u32>(esp + 0x28);
    push(c, edx);
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0x5D4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x8DB);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Du);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x8EC);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at83BD60;
at83BED4:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x905);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoAvoidance);  // "TorpedoAvoidance"
    ecx = esp + 0x5A8;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x91E);  // LuaObject_GetByName
    push(c, game::exe::var::text::CollectTimer);  // "CollectTimer"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x5AC;
    memory<u8>(esp + 0xCC4) = u8(0x22u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x93C);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x23u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x955);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x24u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x964);  // LuaObject_GetNumber
    memory<float>(esi + 0x1EC) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x23u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x97E);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x98F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CollectTimer);  // "CollectTimer"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x5AC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x9A5);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x25u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x9BE);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x26u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x9CD);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F0) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x25u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x9E7);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x9F8);  // LuaObject_Destruct
    push(c, game::exe::var::text::LandAvoidance);  // "LandAvoidance"
    edx = esp + 0x188;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xA11);  // LuaObject_GetByName
    push(c, game::exe::var::text::CheckMovePosZoneTime);  // "CheckMovePosZoneTime"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0x18C;
    memory<u8>(esp + 0xCC4) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xA2F);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xA48);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x29u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xA57);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F4) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    ecx = esp + 0xDC;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xA71);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xA82);  // LuaObject_Destruct
    push(c, game::exe::var::text::CheckMovePosZoneTime);  // "CheckMovePosZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xA98);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x2Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xAB1);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x2Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xAC0);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F8) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x2Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xADA);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xAEB);  // LuaObject_Destruct
    push(c, game::exe::var::text::CheckShipPosZoneTime);  // "CheckShipPosZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB01);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB1A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x2Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB29);  // LuaObject_GetNumber
    memory<float>(esi + 0x1FC) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB43);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB54);  // LuaObject_Destruct
    push(c, game::exe::var::text::CheckShipPosZoneTime);  // "CheckShipPosZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB6A);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB83);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x2Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xB92);  // LuaObject_GetNumber
    memory<float>(esi + 0x200) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xBAC);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xBBD);  // LuaObject_Destruct
    push(c, game::exe::var::text::CheckTravelZoneTime);  // "CheckTravelZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xBD3);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x30u);
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xBEC);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x31u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xBFB);  // LuaObject_GetNumber
    memory<float>(esi + 0x204) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x30u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xC15);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xC26);  // LuaObject_Destruct
    push(c, game::exe::var::text::CheckTravelZoneTime);  // "CheckTravelZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xC3C);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x32u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xC55);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x33u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xC64);  // LuaObject_GetNumber
    memory<float>(esi + 0x208) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x32u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xC7E);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xC8F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CollectTimer);  // "CollectTimer"
    edx = esp + 0x47C;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xCA8);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x34u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xCC1);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x35u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xCD0);  // LuaObject_GetNumber
    memory<float>(esi + 0x20C) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x34u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xCEA);  // LuaObject_Destruct
    ecx = esp + 0x478;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xCFE);  // LuaObject_Destruct
    push(c, game::exe::var::text::CollectTimer);  // "CollectTimer"
    edx = esp + 0x3A0;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD17);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x47C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x36u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD30);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x37u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD3F);  // LuaObject_GetNumber
    memory<float>(esi + 0x210) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x36u);
    ecx = esp + 0x478;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD59);  // LuaObject_Destruct
    ecx = esp + 0x39C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD6D);  // LuaObject_Destruct
    push(c, game::exe::var::text::YTurnDirDiff);  // "YTurnDirDiff"
    edx = esp + 0x418;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD86);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x3A0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x38u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xD9F);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF4848));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x39u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xDB8);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x214) = float(fpu.pop());
    ecx = esp + 0x39C;
    memory<u8>(esp + 0xCBC) = u8(0x38u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xDD2);  // LuaObject_Destruct
    ecx = esp + 0x414;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xDE6);  // LuaObject_Destruct
    push(c, game::exe::var::text::YTurnDirDiff);  // "YTurnDirDiff"
    edx = esp + 0x5F8;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xDFF);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x418;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x3Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xE18);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D0B3C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xE31);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x218) = float(fpu.pop());
    ecx = esp + 0x414;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xE4B);  // LuaObject_Destruct
    ecx = esp + 0x5F4;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xE5F);  // LuaObject_Destruct
    push(c, game::exe::var::text::WayCheckerUpdateTime);  // "WayCheckerUpdateTime"
    edx = esp + 0x51C;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xE78);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Cu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xE91);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x21C) = float(fpu.pop());
    ecx = esp + 0x518;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xEAB);  // LuaObject_Destruct
    push(c, game::exe::var::text::AvoidanceCheat);  // "AvoidanceCheat"
    eax = esp + 0x4F4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xEC4);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    push(c, game::exe::var::text::TurnSpdLimit);  // "TurnSpdLimit"
    ecx = esp + 0x508;
    push(c, ecx);
    ecx = esp + 0x4F8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xEE5);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xEFE);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    ecx = esp + 0x504;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    memory<float>(esi + 0x220) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xF24);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnSpdMul);  // "TurnSpdMul"
    edx = esp + 0x468;
    push(c, edx);
    ecx = esp + 0x4F8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xF3D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D30));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xF56);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x224) = float(fpu.pop());
    ecx = esp + 0x464;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xF70);  // LuaObject_Destruct
    push(c, game::exe::var::text::StopSpdMul);  // "StopSpdMul"
    eax = esp + 0x3F0;
    push(c, eax);
    ecx = esp + 0x4F8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xF89);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x40u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xFA2);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x228) = float(fpu.pop());
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xFBC);  // LuaObject_Destruct
    push(c, game::exe::var::text::Hack);  // "Hack"
    ecx = esp + 0x4CC;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xFD5);  // LuaObject_GetByName
    ecx = esp + 0x4C8;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0xFE9);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at83C69B;
    push(c, game::exe::var::text::RotationAdd);  // "RotationAdd"
    edx = esp + 0x3F0;
    push(c, edx);
    ecx = esp + 0x4D0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x100A);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x42u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x101F);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x238) = float(fpu.pop());
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1039);  // LuaObject_Destruct
    push(c, game::exe::var::text::HeightAdd);  // "HeightAdd"
    eax = esp + 0x468;
    push(c, eax);
    ecx = esp + 0x4D0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1052);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x43u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1067);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x23C) = float(fpu.pop());
    ecx = esp + 0x464;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1081);  // LuaObject_Destruct
    goto at83C6AE;
at83C663:
    if (eax != 0) goto at83C673;
    if (memory<u32>(esp + 0x20) == eax) goto at83BE47;
    goto at83C68A;
at83C673:
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x109A);  // __stricmp
    esp += 8;
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at83BE47;
at83C68A:
    edi += 1;
    if (s32(edi) < 97) goto at83BE20;
    goto at83BE71;
at83C69B:
    x0 = {};
    memory<u32>(esi + 0x238) = x0.u[0];
    memory<u32>(esi + 0x23C) = x0.u[0];
at83C6AE:
    push(c, game::exe::var::text::Retreat);  // "Retreat"
    ecx = esp + 0x4A4;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x10E7);  // LuaObject_GetByName
    push(c, game::exe::var::text::ExitDist);  // "ExitDist"
    edx = esp + 0x3F0;
    push(c, edx);
    ecx = esp + 0x4A8;
    memory<u8>(esp + 0xCC4) = u8(0x44u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1108);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x45u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1117);  // LuaObject_GetNumber
    memory<float>(esi + 0x22C) = float(fpu.pop());
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1131);  // LuaObject_Destruct
    push(c, game::exe::var::text::ExitTime);  // "ExitTime"
    eax = esp + 0x468;
    push(c, eax);
    ecx = esp + 0x4A8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x114A);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x46u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1159);  // LuaObject_GetNumber
    memory<float>(esi + 0x230) = float(fpu.pop());
    ecx = esp + 0x464;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1173);  // LuaObject_Destruct
    push(c, game::exe::var::text::WarningRepeatTime);  // "WarningRepeatTime"
    ecx = esp + 0x508;
    push(c, ecx);
    ecx = esp + 0x4A8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x118C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x47u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x119B);  // LuaObject_GetNumber
    memory<float>(esi + 0x234) = float(fpu.pop());
    ecx = esp + 0x504;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x11B5);  // LuaObject_Destruct
    push(c, game::exe::var::text::WeaponHitAccuracy);  // "WeaponHitAccuracy"
    edx = esp + 0x454;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x11CE);  // LuaObject_GetByName
    ecx = esp + 0x284;
    memory<u8>(esp + 0xCBC) = u8(0x48u);
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x11E2);  // LuaObject_Construct
    push(c, game::exe::var::text::Artillery);  // "Artillery"
    eax = esp + 0x51C;
    push(c, eax);
    ecx = esp + 0x458;
    memory<u8>(esp + 0xCC4) = u8(0x49u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1203);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x288;
    memory<u8>(esp + 0xCC0) = u8(0x4Au);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1218);  // LuaObject_Assign
    ecx = esp + 0x518;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x122C);  // LuaObject_Destruct
    ecx = esp + 0x284;
    push(c, ecx);
    ecx = esi + 0x240;
    enter(c, esp, game::exe::fn::weapons::BSP_WeaponHitAccuracy_LoadFromLuaTable, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x123F);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, game::exe::var::text::AA);
    edx = esp + 0x5F8;
    push(c, edx);
    ecx = esp + 0x458;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1258);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x4Bu);
    push(c, eax);
    ecx = esp + 0x288;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x126D);  // LuaObject_Assign
    ecx = esp + 0x5F4;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1281);  // LuaObject_Destruct
    eax = esp + 0x284;
    push(c, eax);
    ecx = esi + 0x298;
    enter(c, esp, game::exe::fn::weapons::BSP_WeaponHitAccuracy_LoadFromLuaTable, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1294);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, game::exe::var::text::Torpedo);  // "Torpedo"
    ecx = esp + 0x418;
    push(c, ecx);
    ecx = esp + 0x458;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x12AD);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x288;
    memory<u8>(esp + 0xCC0) = u8(0x4Cu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x12C2);  // LuaObject_Assign
    ecx = esp + 0x414;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x12D6);  // LuaObject_Destruct
    edx = esp + 0x284;
    push(c, edx);
    ecx = esi + 0x2F0;
    enter(c, esp, game::exe::fn::weapons::BSP_WeaponHitAccuracy_LoadFromLuaTable, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x12E9);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, game::exe::var::text::DepthCharge);  // "DepthCharge"
    eax = esp + 0x3A0;
    push(c, eax);
    ecx = esp + 0x458;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1302);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x288;
    memory<u8>(esp + 0xCC0) = u8(0x4Du);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1317);  // LuaObject_Assign
    ecx = esp + 0x39C;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x132B);  // LuaObject_Destruct
    ecx = esp + 0x284;
    push(c, ecx);
    ecx = esi + 0x348;
    enter(c, esp, game::exe::fn::weapons::BSP_WeaponHitAccuracy_LoadFromLuaTable, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x133E);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, game::exe::var::text::AttackMoveDirector);  // "AttackMoveDirector"
    edx = esp + 0x2B0;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1357);  // LuaObject_GetByName
    push(c, game::exe::var::text::MyDamageWeight);  // "MyDamageWeight"
    eax = esp + 0x47C;
    push(c, eax);
    ecx = esp + 0x2B4;
    memory<u8>(esp + 0xCC4) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1378);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x4Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1391);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x160) = float(fpu.pop());
    ecx = esp + 0x478;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x13AB);  // LuaObject_Destruct
    push(c, game::exe::var::text::IdealDistWeight);  // "IdealDistWeight"
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esp + 0x2B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x13C4);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D34));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x50u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x13DD);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x164) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    ecx = esp + 0xDC;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x13F7);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyEnemyWeight);  // "NearbyEnemyWeight"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x2B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x140D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x51u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1426);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x143D);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyEnemyReference);  // "NearbyEnemyReference"
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0x2B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1453);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x52u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x146C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1483);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearestMoveDirWeight);  // "NearestMoveDirWeight"
    ecx = esp + 0x6E8;
    push(c, ecx);
    ecx = esp + 0x2B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x149C);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x53u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x14B1);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = esp + 0x6E4;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x14CB);  // LuaObject_Destruct
    push(c, game::exe::var::text::PrevMoveDirWeight);  // "PrevMoveDirWeight"
    edx = esp + 0x7B0;
    push(c, edx);
    ecx = esp + 0x2B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x14E4);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3868));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x54u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x14FD);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x174) = float(fpu.pop());
    ecx = esp + 0x7AC;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1517);  // LuaObject_Destruct
    push(c, game::exe::var::text::PrevMoveDirRange);  // "PrevMoveDirRange"
    eax = esp + 0x710;
    push(c, eax);
    ecx = esp + 0x2B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1530);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05AAC));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x55u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1549);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x178) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    ecx = esp + 0x70C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1563);  // LuaObject_Destruct
    push(c, game::exe::var::text::Navigator);  // "Navigator"
    ecx = esp + 0x124;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x157C);  // LuaObject_GetByName
    push(c, game::exe::var::text::AutoThrust);  // "AutoThrust"
    edx = esp + 0xB8;
    push(c, edx);
    ecx = esp + 0x128;
    memory<u8>(esp + 0xCC4) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x159D);  // LuaObject_GetByName
    push(c, game::exe::var::text::SteerValueMin_Slow);  // "SteerValueMin_Slow"
    eax = esp + 0x788;
    push(c, eax);
    ecx = esp + 0xBC;
    memory<u8>(esp + 0xCC4) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x15BE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x58u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x15CD);  // LuaObject_GetNumber
    memory<float>(esi + 0x6C4) = float(fpu.pop());
    ecx = esp + 0x784;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x15E7);  // LuaObject_Destruct
    push(c, game::exe::var::text::SteerValueMax_Slow);  // "SteerValueMax_Slow"
    ecx = esp + 0x684;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1600);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x59u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x160F);  // LuaObject_GetNumber
    memory<float>(esi + 0x6C8) = float(fpu.pop());
    ecx = esp + 0x680;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1629);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffValueMin_Slow);  // "HdgDiffValueMin_Slow"
    edx = esp + 0x698;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1642);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1651);  // LuaObject_GetNumber
    memory<float>(esi + 0x6CC) = float(fpu.pop());
    ecx = esp + 0x694;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x166B);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffValueMax_Slow);  // "HdgDiffValueMax_Slow"
    eax = esp + 0x6AC;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1684);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1693);  // LuaObject_GetNumber
    memory<float>(esi + 0x6D0) = float(fpu.pop());
    ecx = esp + 0x6A8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x16AD);  // LuaObject_Destruct
    push(c, game::exe::var::text::ThrustMin_Slow);  // "ThrustMin_Slow"
    ecx = esp + 0x6D4;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x16C6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x16D5);  // LuaObject_GetNumber
    memory<float>(esi + 0x6D4) = float(fpu.pop());
    ecx = esp + 0x6D0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x16EF);  // LuaObject_Destruct
    push(c, game::exe::var::text::SteerValueMin_Fast);  // "SteerValueMin_Fast"
    edx = esp + 0x6FC;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1708);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1717);  // LuaObject_GetNumber
    memory<float>(esi + 0x6D8) = float(fpu.pop());
    ecx = esp + 0x6F8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1731);  // LuaObject_Destruct
    push(c, game::exe::var::text::SteerValueMax_Fast);  // "SteerValueMax_Fast"
    eax = esp + 0x724;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x174A);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1759);  // LuaObject_GetNumber
    memory<float>(esi + 0x6DC) = float(fpu.pop());
    ecx = esp + 0x720;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1773);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffValueMin_Fast);  // "HdgDiffValueMin_Fast"
    ecx = esp + 0x74C;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x178C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x179B);  // LuaObject_GetNumber
    memory<float>(esi + 0x6E0) = float(fpu.pop());
    ecx = esp + 0x748;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x17B5);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffValueMax_Fast);  // "HdgDiffValueMax_Fast"
    edx = esp + 0x774;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x17CE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x60u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x17DD);  // LuaObject_GetNumber
    memory<float>(esi + 0x6E4) = float(fpu.pop());
    ecx = esp + 0x770;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x17F7);  // LuaObject_Destruct
    push(c, game::exe::var::text::ThrustMin_Fast);  // "ThrustMin_Fast"
    eax = esp + 0x79C;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1810);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x61u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x181F);  // LuaObject_GetNumber
    memory<float>(esi + 0x6E8) = float(fpu.pop());
    ecx = esp + 0x798;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1839);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffDangerMul);  // "HdgDiffDangerMul"
    ecx = esp + 0x7C4;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1852);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x62u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1861);  // LuaObject_GetNumber
    memory<float>(esi + 0x6EC) = float(fpu.pop());
    ecx = esp + 0x7C0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x187B);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultipliers);  // "TurnMultipliers"
    edx = esp + 0x530;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1894);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0xB8;
    memory<u8>(esp + 0xCC0) = u8(0x63u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x18A9);  // LuaObject_Assign
    ecx = esp + 0x52C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x18BD);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultiplierMinSpeed);  // "TurnMultiplierMinSpeed"
    eax = esp + 0x620;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x18D6);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x530;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x64u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x18EF);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x65u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x18FE);  // LuaObject_GetNumber
    memory<float>(esi + 0x444) = float(fpu.pop());
    ecx = esp + 0x52C;
    memory<u8>(esp + 0xCBC) = u8(0x64u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1918);  // LuaObject_Destruct
    ecx = esp + 0x61C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x192C);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultiplierMinSpeed);  // "TurnMultiplierMinSpeed"
    edx = esp + 0x648;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1945);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x620;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x195E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x67u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x196D);  // LuaObject_GetNumber
    memory<float>(esi + 0x440) = float(fpu.pop());
    ecx = esp + 0x61C;
    memory<u8>(esp + 0xCBC) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1987);  // LuaObject_Destruct
    ecx = esp + 0x644;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x199B);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultiplierMedSpeed);  // "TurnMultiplierMedSpeed"
    edx = esp + 0x56C;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x19B4);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x648;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x68u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x19CD);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x69u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x19DC);  // LuaObject_GetNumber
    memory<float>(esi + 0x44C) = float(fpu.pop());
    ecx = esp + 0x644;
    memory<u8>(esp + 0xCBC) = u8(0x68u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x19F6);  // LuaObject_Destruct
    ecx = esp + 0x568;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1A0A);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultiplierMedSpeed);  // "TurnMultiplierMedSpeed"
    edx = esp + 0x5E4;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1A23);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x56C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x6Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1A3C);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1A4B);  // LuaObject_GetNumber
    memory<float>(esi + 0x448) = float(fpu.pop());
    ecx = esp + 0x568;
    memory<u8>(esp + 0xCBC) = u8(0x6Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1A65);  // LuaObject_Destruct
    ecx = esp + 0x5E0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1A79);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultiplierMaxSpeed);  // "TurnMultiplierMaxSpeed"
    edx = esp + 0x594;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1A92);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x5E4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x6Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1AAB);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1ABA);  // LuaObject_GetNumber
    memory<float>(esi + 0x43C) = float(fpu.pop());
    ecx = esp + 0x5E0;
    memory<u8>(esp + 0xCBC) = u8(0x6Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1AD4);  // LuaObject_Destruct
    ecx = esp + 0x590;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1AE8);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultiplierMaxSpeed);  // "TurnMultiplierMaxSpeed"
    edx = esp + 0x7D8;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B01);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x594;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x6Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B1A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B29);  // LuaObject_GetNumber
    memory<float>(esi + 0x438) = float(fpu.pop());
    ecx = esp + 0x590;
    memory<u8>(esp + 0xCBC) = u8(0x6Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B43);  // LuaObject_Destruct
    ecx = esp + 0x7D4;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B57);  // LuaObject_Destruct
    push(c, game::exe::var::text::IslandAttackTurnCircleMultiplier);  // "IslandAttackTurnCircleMultiplier"
    edx = esp + 0x738;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B70);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x70u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B7F);  // LuaObject_GetNumber
    memory<float>(esi + 0x6FC) = float(fpu.pop());
    ecx = esp + 0x734;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1B99);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockPredictTime);  // "FlockPredictTime"
    eax = esp + 0x760;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1BB2);  // LuaObject_GetByName
    setLow(ebx, 0x71u);
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1BC2);  // LuaObject_GetNumber
    memory<float>(esi + 0x700) = float(fpu.pop());
    ecx = esp + 0x75C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1BDC);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockSeparationStrength);  // "FlockSeparationStrength"
    ecx = esp + 0x634;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1BF5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x72u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C04);  // LuaObject_GetNumber
    memory<float>(esi + 0x704) = float(fpu.pop());
    ecx = esp + 0x630;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C1E);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockFollowStrength);  // "FlockFollowStrength"
    edx = esp + 0x5BC;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C37);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x73u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C46);  // LuaObject_GetNumber
    memory<float>(esi + 0x708) = float(fpu.pop());
    ecx = esp + 0x5B8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C60);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockSeparationMinDistMult);  // "FlockSeparationMinDistMult"
    eax = esp + 0x544;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C79);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x74u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1C88);  // LuaObject_GetNumber
    memory<float>(esi + 0x70C) = float(fpu.pop());
    ecx = esp + 0x540;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1CA2);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockSeparationMaxDistMult);  // "FlockSeparationMaxDistMult"
    ecx = esp + 0x558;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1CBB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x75u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1CCA);  // LuaObject_GetNumber
    memory<float>(esi + 0x710) = float(fpu.pop());
    ecx = esp + 0x554;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1CE4);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockMoveTreshold);  // "FlockMoveTreshold"
    edx = esp + 0x440;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1CFD);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x76u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D0C);  // LuaObject_GetNumber
    memory<float>(esi + 0x714) = float(fpu.pop());
    ecx = esp + 0x43C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D26);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockThrustTreshold);  // "FlockThrustTreshold"
    eax = esp + 0x38C;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D3F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x77u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D4E);  // LuaObject_GetNumber
    memory<float>(esi + 0x718) = float(fpu.pop());
    ecx = esp + 0x388;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D68);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockBackSteerSpeed);  // "FlockBackSteerSpeed"
    ecx = esp + 0x3B4;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D81);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x78u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1D90);  // LuaObject_GetNumber
    memory<float>(esi + 0x71C) = float(fpu.pop());
    ecx = esp + 0x3B0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1DAA);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockVectorMultiplier);  // "FlockVectorMultiplier"
    edx = esp + 0x3DC;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1DC3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x79u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1DD2);  // LuaObject_GetNumber
    memory<float>(esi + 0x720) = float(fpu.pop());
    ecx = esp + 0x3D8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1DEC);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockLeaderMaxHdg);  // "FlockLeaderMaxHdg"
    eax = esp + 0x404;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E05);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E14);  // LuaObject_GetNumber
    memory<float>(esi + 0x724) = float(fpu.pop());
    ecx = esp + 0x400;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E2E);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlockLeaderMaxSideMove);  // "FlockLeaderMaxSideMove"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E47);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E56);  // LuaObject_GetNumber
    memory<float>(esi + 0x728) = float(fpu.pop());
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E70);  // LuaObject_Destruct
    push(c, game::exe::var::text::PathFinderParams);  // "PathFinderParams"
    edx = esp + 0x328;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E89);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0xB8;
    memory<u8>(esp + 0xCC0) = u8(0x7Cu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1E9E);  // LuaObject_Assign
    ecx = esp + 0x324;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1EB2);  // LuaObject_Destruct
    push(c, game::exe::var::text::LengthModifier_DirDiffMin);  // "LengthModifier_DirDiffMin"
    eax = esp + 0x2D8;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1ECB);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x7Du);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05AA8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1EE4);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6F0) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1EFE);  // LuaObject_Destruct
    push(c, game::exe::var::text::LengthModifier_DirDiffMax);  // "LengthModifier_DirDiffMax"
    ecx = esp + 0x2EC;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1F17);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3C64));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1F30);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6F4) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1F4A);  // LuaObject_Destruct
    push(c, game::exe::var::text::LengthModifier_LengthAddon);  // "LengthModifier_LengthAddon"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1F63);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CED724));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x7Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1F7C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6F8) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1F96);  // LuaObject_Destruct
    push(c, game::exe::var::text::Sinking);  // "Sinking"
    eax = esp + 0x314;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1FAF);  // LuaObject_GetByName
    push(c, game::exe::var::text::SectionNum);  // "SectionNum"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x318;
    memory<u8>(esp + 0xCC4) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1FD0);  // LuaObject_GetByName
    push(c, 4);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x81u);
    enter(c, esp, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1FE1);  // LuaReference_GetIntegerOrDefault
    ecx = esp + 0x270;
    memory<u32>(esi + 0x1C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x1FF8);  // LuaObject_Destruct
    push(c, game::exe::var::text::StartAngularVelocity);  // "StartAngularVelocity"
    edx = esp + 0x260;
    push(c, edx);
    ecx = esp + 0x318;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2011);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x82u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x202A);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF1448));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x205D);  // LuaObject_Destruct
    push(c, game::exe::var::text::DragPower);  // "DragPower"
    eax = esp + 0x1EC;
    push(c, eax);
    ecx = esp + 0x318;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2076);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x83u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x208B);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x20A2);  // LuaObject_Destruct
    push(c, game::exe::var::text::DragMultiplier);  // "DragMultiplier"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x318;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x20BB);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x84u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x20D0);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 8) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x20E7);  // LuaObject_Destruct
    push(c, game::exe::var::text::DragMultiplierZ);  // "DragMultiplierZ"
    edx = esp + 0x1C4;
    push(c, edx);
    ecx = esp + 0x318;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2100);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x85u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2115);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xC) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x212C);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeakSize);  // "LeakSize"
    eax = esp + 0x160;
    push(c, eax);
    ecx = esp + 0x318;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2145);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x86u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x215A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x10) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2171);  // LuaObject_Destruct
    push(c, game::exe::var::text::Debris);  // "Debris"
    ecx = esp + 0x378;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x218A);  // LuaObject_GetByName
    push(c, game::exe::var::text::SplashSpeed);  // "SplashSpeed"
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x37C;
    memory<u8>(esp + 0xCC4) = u8(0x87u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x21AB);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x88u);
    push(c, 1);
    ecx = esp + 0x160;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x21C4);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x89u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x21DD);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x20) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x88u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x21F4);  // LuaObject_Destruct
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2208);  // LuaObject_Destruct
    push(c, game::exe::var::text::SplashSpeed);  // "SplashSpeed"
    edx = esp + 0x138;
    push(c, edx);
    ecx = esp + 0x37C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2221);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x174;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x223A);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3930));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x8Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2253);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x24) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x8Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x226A);  // LuaObject_Destruct
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x227E);  // LuaObject_Destruct
    push(c, game::exe::var::text::SplashFXID);  // "SplashFXID"
    edx = esp + 0x108;
    push(c, edx);
    ecx = esp + 0x37C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2297);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x22B0);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3914));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x8Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x22C9);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x28) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x8Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x22E0);  // LuaObject_Destruct
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x22F4);  // LuaObject_Destruct
    push(c, game::exe::var::text::SplashFXID);  // "SplashFXID"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x37C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x230D);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x108;
    memory<u8>(esp + 0xCC0) = u8(0x8Eu);
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2326);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D04924));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x8Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x233F);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x2C) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x8Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2356);  // LuaObject_Destruct
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x236A);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlayerArtilleryThrow);  // "PlayerArtilleryThrow"
    edx = esp + 0x364;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2383);  // LuaObject_GetByName
    push(c, game::exe::var::text::AfterShot_FireTime);  // "AfterShot_FireTime"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x368;
    memory<u8>(esp + 0xCC4) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x23A4);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x91u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x23BD);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x30) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x23D4);  // LuaObject_Destruct
    push(c, game::exe::var::text::AfterShot_WaitTime);  // "AfterShot_WaitTime"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x368;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x23EA);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x92u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2403);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x34) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2417);  // LuaObject_Destruct
    push(c, game::exe::var::text::ThrowIncrementTime_HasTarget);  // "ThrowIncrementTime_HasTarget"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x368;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x242D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEB4B8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x93u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2446);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at83DA44;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    goto at83DA4A;
at83DA44:
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
at83DA4A:
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(1.0);
    ecx = esp + 0x2C;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    memory<float>(esi + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x248C);  // LuaObject_Destruct
    push(c, game::exe::var::text::ThrowIncrementTime_NoTarget);  // "ThrowIncrementTime_NoTarget"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x368;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x24A2);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3918));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x94u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x24BB);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at83DAB9;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    goto at83DABF;
at83DAB9:
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
at83DABF:
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(1.0);
    ecx = esp + 0x58;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    memory<float>(esi + 0x3C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2501);  // LuaObject_Destruct
    push(c, game::exe::var::text::ThrowDecrementTime);  // "ThrowDecrementTime"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x368;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2517);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x95u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2530);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at83DB2E;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    goto at83DB34;
at83DB2E:
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
at83DB34:
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(1.0);
    ecx = esp + 0x2C;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    memory<float>(esi + 0x40) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2576);  // LuaObject_Destruct
    push(c, game::exe::var::text::PipeSightParams);  // "PipeSightParams"
    edx = esp + 0x48;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x258C);  // LuaObject_GetByName
    push(c, game::exe::var::text::pipesight_enabled);  // "pipesight_enabled"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0xCC4) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x25A7);  // LuaObject_GetByName
    ebp = 0;
    push(c, ebp);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x97u);
    enter(c, esp, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x25B9);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x58;
    memory<u8>(esi + 0x44) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x25CD);  // LuaObject_Destruct
    push(c, game::exe::var::text::blur_drag);  // "blur_drag"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x25E3);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3860));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x98u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x25FC);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5C) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2613);  // LuaObject_Destruct
    push(c, game::exe::var::text::blur_spring);  // "blur_spring"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2629);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x99u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x263E);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x58) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2655);  // LuaObject_Destruct
    push(c, game::exe::var::text::blur_rate);  // "blur_rate"
    eax = esp + 0x108;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x266B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Au);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2684);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x60) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x269B);  // LuaObject_Destruct
    push(c, game::exe::var::text::blur_heavy_add);  // "blur_heavy_add"
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x26B1);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x26CA);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x48) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x26E1);  // LuaObject_Destruct
    push(c, game::exe::var::text::blur_medium_add);  // "blur_medium_add"
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x26F7);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Cu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2710);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x4C) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2727);  // LuaObject_Destruct
    push(c, game::exe::var::text::blur_light_add);  // "blur_light_add"
    eax = esp + 0x160;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x273D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2756);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x50) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x276D);  // LuaObject_Destruct
    push(c, game::exe::var::text::blur_aa_add);  // "blur_aa_add"
    ecx = esp + 0x1C4;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2783);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x279C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x54) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x27B3);  // LuaObject_Destruct
    push(c, game::exe::var::text::zoom_drag);  // "zoom_drag"
    edx = esp + 0x1D8;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x27C9);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3860));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x27E2);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x78) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x27F9);  // LuaObject_Destruct
    push(c, game::exe::var::text::zoom_spring);  // "zoom_spring"
    eax = esp + 0x1EC;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x280F);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xA0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2824);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x74) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x283B);  // LuaObject_Destruct
    push(c, game::exe::var::text::zoom_rate);  // "zoom_rate"
    ecx = esp + 0x260;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2851);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA1u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x286A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x7C) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2881);  // LuaObject_Destruct
    push(c, game::exe::var::text::zoom_heavy_add);  // "zoom_heavy_add"
    edx = esp + 0x274;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2897);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA2u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x28B0);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x64) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x28C7);  // LuaObject_Destruct
    push(c, game::exe::var::text::zoom_medium_add);  // "zoom_medium_add"
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x28DD);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA3u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x28F6);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x68) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x290D);  // LuaObject_Destruct
    push(c, game::exe::var::text::zoom_light_add);  // "zoom_light_add"
    ecx = esp + 0x2EC;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2923);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA4u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x293C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6C) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2953);  // LuaObject_Destruct
    push(c, game::exe::var::text::zoom_aa_add);  // "zoom_aa_add"
    edx = esp + 0x2D8;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2969);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA5u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2982);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2999);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x29AA);  // LuaObject_Destruct
    push(c, game::exe::var::text::ColliDolgok);  // "ColliDolgok"
    eax = esp + 0x580;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x29C3);  // LuaObject_GetByName
    push(c, game::exe::var::text::ColliDamageMultiplier);  // "ColliDamageMultiplier"
    ecx = esp + 0x328;
    push(c, ecx);
    ecx = esp + 0x584;
    memory<u8>(esp + 0xCC4) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x29E4);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xA7u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x29F9);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3A0) = float(fpu.pop());
    ecx = esp + 0x324;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2A13);  // LuaObject_Destruct
    push(c, game::exe::var::text::CollisionEffect);  // "CollisionEffect"
    edx = esp + 0x300;
    push(c, edx);
    ecx = esp + 0x584;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2A2C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA8u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2A3B);  // LuaObject_GetString
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebp;
    edi = eax;
    ebp = eax + 1;
at83E028:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at83E028;
    eax -= ebp;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2A5F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == 0) goto at83E059;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2A76);  // _memcpy
    esp += 0xCu;
at83E059:
    push(c, 1);
    edx = esp + 0x24;
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCC0) = u8(0xA9u);
    enter(c, esp, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2A90);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x3A4);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
    memory<u8>(esp + 0xCBC) = u8(0xAAu);
    if (zero) goto at83E0B4;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x3A4) = eax;
    if (zero) goto at83E09E;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2ABE);
at83E09E:
    if (edi == 0) goto at83E0B4;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2AC8);
    if (eax != 0) goto at83E0B4;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2AD4);
at83E0B4:
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xA9u);
    if (zero) goto at83E0E0;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2AEC);
    if (eax != 0) goto at83E0D8;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2AF8);
at83E0D8:
    memory<u32>(esp + 0x28) = 0;
at83E0E0:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xA8u);
    if (zero) goto at83E107;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2B20);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2B27);  // SizedStoragePool_ReturnBlock
at83E107:
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2B3B);  // LuaObject_Destruct
    push(c, 1);
    edx = 0x9Au;
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::units::effectByName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2B4B);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x3A8);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xABu);
    if (zero) goto at83E169;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x3A8) = eax;
    if (zero) goto at83E153;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2B73);
at83E153:
    if (edi == 0) goto at83E169;
    eax = edi + 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2B7D);
    if (eax != 0) goto at83E169;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2B89);
at83E169:
    eax = memory<u32>(esp + 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    if (zero) goto at83E18D;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2BA1);
    if (eax != 0) goto at83E18D;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2BAD);
at83E18D:
    push(c, game::exe::var::text::WaterTickDamage);  // "WaterTickDamage"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2BC3);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xACu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2BD8);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3B0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2BEF);  // LuaObject_Destruct
    push(c, game::exe::var::text::FireTickDamage);  // "FireTickDamage"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2C05);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xADu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2C1A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3AC) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2C31);  // LuaObject_Destruct
    push(c, game::exe::var::text::BodyRepairTickPercentage);  // "BodyRepairTickPercentage"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2C4A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xAEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2C63);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3B4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2C83);  // LuaObject_Destruct
    push(c, game::exe::var::text::GunRepairTickPercentage);  // "GunRepairTickPercentage"
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2C9C);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xAFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2CB5);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3B8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2CD5);  // LuaObject_Destruct
    push(c, game::exe::var::text::FireFailureChance);  // "FireFailureChance"
    edx = esp + 0x108;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2CEE);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xB0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D03);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3BC) = float(fpu.pop());
    ecx = esp + 0x104;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D23);  // LuaObject_Destruct
    push(c, game::exe::var::text::FireFailureDamageDuration);  // "FireFailureDamageDuration"
    eax = esp + 0x138;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D3C);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xB1u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D51);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3C0) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D6B);  // LuaObject_Destruct
    push(c, game::exe::var::text::ExplosionDamagePercentage);  // "ExplosionDamagePercentage"
    ecx = esp + 0x174;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D84);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xB2u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2D99);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3C4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2DB9);  // LuaObject_Destruct
    push(c, game::exe::var::text::PumpRepairMultiplier);  // "PumpRepairMultiplier"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2DD2);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB3u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2DEB);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3C8) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2E05);  // LuaObject_Destruct
    push(c, game::exe::var::text::FireRepairMultiplier);  // "FireRepairMultiplier"
    eax = esp + 0x1C4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2E1E);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB4u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2E37);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3CC) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2E51);  // LuaObject_Destruct
    push(c, game::exe::var::text::FailureRepairMultiplier);  // "FailureRepairMultiplier"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2E6A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB5u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2E83);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3D0) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    ecx = esp + 0x1D4;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2E9D);  // LuaObject_Destruct
    push(c, game::exe::var::text::BodyRepairMultiplier);  // "BodyRepairMultiplier"
    edx = esp + 0x1EC;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2EB6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB6u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2ECF);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3D4) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2EE9);  // LuaObject_Destruct
    push(c, game::exe::var::text::GunRepairMultiplier);  // "GunRepairMultiplier"
    eax = esp + 0x260;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2F02);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB7u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2F1B);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3D8) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2F35);  // LuaObject_Destruct
    push(c, game::exe::var::text::FailureChance);  // "FailureChance"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2F4E);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB8u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2F67);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3DC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2F87);  // LuaObject_Destruct
    push(c, game::exe::var::text::FailureDamageThreshold);  // "FailureDamageThreshold"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2FA0);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB9u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2FB9);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3E0) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2FD3);  // LuaObject_Destruct
    push(c, game::exe::var::text::Failures);  // "Failures"
    eax = esp + 0x4E0;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x2FEC);  // LuaObject_GetByName
    edi = memory<u32>(esi + 0x3EC);
    { const u32 left = memory<u32>(esi + 0x3E8), right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi + 0x3E4;
    memory<u8>(esp + 0xCBC) = u8(0xBAu);
    if (carry || zero) goto at83E5ED;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x300D);  // LIBCRT_unmatched_00bf6713
at83E5ED:
    eax = memory<u32>(ebp + 4);
    { const u32 left = eax, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x28) = eax;
    if (carry || zero) goto at83E602;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x301E);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x28);
at83E602:
    if (eax == edi) goto at83E66D;
    ecx = memory<u32>(ebp + 8);
    edx = ecx;
    edx -= edi;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = eax + eax * 4;
    eax = memory<u32>(esp + 0x28);
    edx = eax + edx * 4;
    memory<u32>(esp + 0x40) = edx;
    memory<u8>(esp + 0x1C) = u8(0);
    edx = memory<u32>(esp + 0x1C);
    push(c, edx);
    memory<u8>(esp + 0x8C) = u8(0);
    edx = memory<u32>(esp + 0x8C);
    push(c, edx);
    edx = memory<u32>(esp + 0x24);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::STL_CopySettingsKeyedStrings_00839590, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3073);  // STL_CopySettingsKeyedStrings_00839590
    eax = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x58);
    edx = memory<u32>(ebp + 8);
    esp += 0x18u;
    push(c, eax);
    push(c, ebp);
    ecx = edi;
    enter(c, esp, game::exe::fn::mission::fn_421470, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x308A);
    memory<u32>(ebp + 8) = edi;
at83E66D:
    ecx = esp + 0x4DC;
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3099);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at83EA30;
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x30AD);  // LuaObject_Construct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xBBu);
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x30BE);  // LuaObject_Construct
    push(c, 1);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x4E4;
    memory<u8>(esp + 0xCC4) = u8(0xBCu);
    memory<u32>(esp + 0x48) = 1;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x30E1);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x30F2);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at83E9FA;
    ebx = ebx;
at83E6E0:
    eax = memory<u32>(esi + 0x3E8);
    edi = esi + 0x3E4;
    ebp = 0;
    if (eax != ebp) goto at83E6F6;
    eax = 0;
    goto at83E70C;
at83E6F6:
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at83E70C:
    esp -= 0x14u;
    ecx = esp;
    eax += 1;
    memory<u32>(esp + 0x30) = esp;
    memory<u32>(ecx + 4) = ebp;
    memory<u32>(ecx + 8) = ebp;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::fn_83B350, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3146);
    ebp = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= ebp) goto at83E733;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3153);  // LIBCRT_unmatched_00bf6713
at83E733:
    eax = ebp - 0x14;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x80) = edi;
    memory<u32>(esp + 0x84) = ebp;
    if (!carry && !zero) goto at83E74E;
    if (eax >= memory<u32>(edi + 4)) goto at83E753;
at83E74E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3173);  // LIBCRT_unmatched_00bf6713
at83E753:
    edx = memory<u32>(esp + 0x80);
    edi = ebp - 0x14;
    if (edi < memory<u32>(edx + 8)) goto at83E767;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3187);  // LIBCRT_unmatched_00bf6713
at83E767:
    push(c, game::exe::var::text::FailureDuration);  // "FailureDuration"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x319A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xBEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x31B3);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0xC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x31C7);  // LuaObject_Destruct
    push(c, game::exe::var::text::FailureName);  // "FailureName"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x31DA);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xBFu);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x31E9);  // LuaObject_GetString
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x88) = eax;
    if (zero) goto at83E7E6;
    edx = eax + 1;
at83E7D7:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at83E7D7;
    eax -= edx;
    ebp = eax;
    goto at83E7E8;
at83E7E6:
    ebp = 0;
at83E7E8:
    ecx = memory<u32>(edi + 4);
    if (ebp == ecx) goto at83E858;
    if (ebp != 0) goto at83E817;
    eax = memory<u32>(edi + 8);
    if (eax == 0) goto at83E80D;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3226);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x322D);  // SizedStoragePool_ReturnBlock
at83E80D:
    eax = 0;
    memory<u32>(edi + 8) = eax;
    memory<u32>(edi + 4) = eax;
    goto at83E858;
at83E817:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x323C);  // SizedStoragePool_GetSingleton
    push(c, 1);
    ecx = ebp + 1;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3249);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(edi + 4);
    memory<u32>(esp + 0x1C) = eax;
    eax = memory<u32>(edi + 8);
    if (eax == 0) goto at83E84A;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3263);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x326A);  // SizedStoragePool_ReturnBlock
at83E84A:
    eax = memory<u32>(esp + 0x1C);
    memory<u32>(edi + 8) = eax;
    memory<u32>(edi + 4) = ebp;
    memory<u8>(eax + ebp) = u8(0);
at83E858:
    eax = memory<u32>(edi + 8);
    if (eax == 0) goto at83E874;
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x88);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3291);  // _memcpy
    esp += 0xCu;
at83E874:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x32A5);  // LuaObject_Destruct
    push(c, game::exe::var::text::FireFailure);  // "FireFailure"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x32B8);  // LuaObject_GetByName
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xC0u);
    enter(c, esp, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x32C9);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x2C;
    memory<u8>(edi + 0x10) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x32DD);  // LuaObject_Destruct
    push(c, game::exe::var::text::SectionName);  // "SectionName"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x32F0);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x32FF);  // LuaObject_GetString
    ebp = eax;
    eax = 0;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    eax = ebp;
    ecx = eax + 1;
at83E8F0:
    setLow(edx, memory<u8>(eax));
    eax += 1;
    if (u8(edx) != 0) goto at83E8F0;
    eax -= ecx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3327);  // NativeString_Resize
    if (memory<u32>(esp + 0x24) == 0) goto at83E924;
    edx = memory<u32>(esp + 0x20);
    eax = memory<u32>(esp + 0x24);
    edx += 1;
    push(c, edx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3341);  // _memcpy
    esp += 0xCu;
at83E924:
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC2u);
    memory<u32>(esp + 0x28) = eax;
    if (!zero) goto at83E940;
    memory<u32>(esp + 0x28) = game::exe::var::data::data_F87540;
at83E940:
    ebp = 0;
    if (memory<u32>(game::exe::var::data::meshCategoryWords) == ebp) goto at83E973;
    eax = game::exe::var::data::meshCategoryWords;
at83E950:
    edx = memory<u32>(eax);
    ecx = memory<u32>(esp + 0x28);
    enter(c, esp, game::exe::fn::cString::compareInsensitive, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x337B);  // CString_CompareInsensitive
    if (eax == 0) goto at83E976;
    ebp += 1;
    { const u32 left = memory<u32>(ebp * 4 + game::exe::var::data::meshCategoryWords), right = 0, result = u32(left - right); zero = result == 0; }
    eax = ebp * 4 + s32(game::exe::var::data::meshCategoryWords);
    if (!zero) goto at83E950;
at83E973:
    ebp |= 0xFFFFFFFFu;
at83E976:
    { const u32 left = memory<u32>(esp + 0x24), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(edi) = ebp;
    memory<u8>(esp + 0xCBC) = u8(0xC1u);
    if (zero) goto at83E9A2;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x33BB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x33C2);  // SizedStoragePool_ReturnBlock
at83E9A2:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x33D3);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x33E4);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x40);
    eax += 1;
    push(c, eax);
    edx = esp + 0x48;
    push(c, edx);
    ecx = esp + 0x4E4;
    memory<u32>(esp + 0x48) = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3401);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3412);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at83E6E0;
at83E9FA:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x342B);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xBBu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x343C);  // LuaObject_Destruct
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xBAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3450);  // LuaObject_Destruct
at83EA30:
    push(c, game::exe::var::text::VizbeomlesDolgok);  // "VizbeomlesDolgok"
    eax = esp + 0x1B0;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3469);  // LuaObject_GetByName
    push(c, game::exe::var::text::KillDepth);  // "KillDepth"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x1B4;
    memory<u8>(esp + 0xCC4) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3487);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3496);  // LuaObject_GetNumber
    memory<float>(esi + 0x3F4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x34AD);  // LuaObject_Destruct
    push(c, game::exe::var::text::PTBoatLeakSize);  // "PTBoatLeakSize"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x34C3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x34D2);  // LuaObject_GetNumber
    memory<float>(esi + 0x3F8) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x34E9);  // LuaObject_Destruct
    push(c, game::exe::var::text::SinkEffect);  // "SinkEffect"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3502);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC6u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3511);  // LuaObject_GetString
    edi = eax;
    eax = 0;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    eax = edi;
    ebp = eax + 1;
at83EB02:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at83EB02;
    eax -= ebp;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3539);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == 0) goto at83EB33;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3550);  // _memcpy
    esp += 0xCu;
at83EB33:
    push(c, 1);
    edx = esp + 0x24;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCC0) = u8(0xC7u);
    enter(c, esp, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x356A);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x72C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC8u);
    if (zero) goto at83EB90;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x72C) = eax;
    if (zero) goto at83EB72;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3592);
at83EB72:
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
    if (zero) goto at83EB96;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x35A2);
    if (eax != 0) goto at83EB96;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x35AE);
    goto at83EB96;
at83EB90:
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
at83EB96:
    eax = memory<u32>(esp + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC7u);
    if (zero) goto at83EBC2;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x35CE);
    if (eax != 0) goto at83EBBA;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x35DA);
at83EBBA:
    memory<u32>(esp + 0x40) = 0;
at83EBC2:
    ecx = memory<u32>(esp + 0x24);
    edi = 0;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC6u);
    if (zero) goto at83EBEB;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3604);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x360B);  // SizedStoragePool_ReturnBlock
at83EBEB:
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x361F);  // LuaObject_Destruct
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3634);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at83EC32;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::BurningOil);  // "BurningOil"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x364F);  // _memcpy
    esp += 0xCu;
at83EC32:
    push(c, 1);
    edx = esp + 0x24;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCC0) = u8(0xC9u);
    enter(c, esp, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3669);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x730);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xCAu);
    if (zero) goto at83EC87;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x730) = eax;
    if (zero) goto at83EC71;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3691);
at83EC71:
    if (edi == 0) goto at83EC87;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x369B);
    if (eax != 0) goto at83EC87;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x36A7);
at83EC87:
    eax = memory<u32>(esp + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC9u);
    if (zero) goto at83ECB3;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x36BF);
    if (eax != 0) goto at83ECAB;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x36CB);
at83ECAB:
    memory<u32>(esp + 0x40) = 0;
at83ECB3:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    if (zero) goto at83ECDA;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x36F3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x36FA);  // SizedStoragePool_ReturnBlock
at83ECDA:
    push(c, game::exe::var::text::SinkEffectEnnyiMeterenkent);  // "SinkEffectEnnyiMeterenkent"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3710);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCBu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3729);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x734) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3740);  // LuaObject_Destruct
    push(c, game::exe::var::text::SinkEffectIlyenGyakran);  // "SinkEffectIlyenGyakran"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3756);  // LuaObject_GetByName
    push(c, 0x3E8u);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xCCu);
    enter(c, esp, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x376A);  // LuaReference_GetIntegerOrDefault
    ecx = esp + 0x58;
    memory<u32>(esi + 0x738) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3781);  // LuaObject_Destruct
    push(c, game::exe::var::text::WaterSectionNum);  // "WaterSectionNum"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x379A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6630));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x37B3);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x408) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x37CD);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeakPerHP);  // "LeakPerHP"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x37E6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x37FF);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3FC) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3819);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxLeakPercent);  // "MaxLeakPercent"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3832);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x384B);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x400) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3865);  // LuaObject_Destruct
    push(c, game::exe::var::text::EnnyiVizEsKeszPercent);  // "EnnyiVizEsKeszPercent"
    edx = esp + 0x138;
    push(c, edx);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x387E);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xD0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3897);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x404) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x38B1);  // LuaObject_Destruct
    push(c, game::exe::var::text::DologSzorzo);  // "DologSzorzo"
    eax = esp + 0x174;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x38CA);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D34));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xD1u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x38E3);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x40C) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x38FD);  // LuaObject_Destruct
    push(c, game::exe::var::text::Formacio);  // "Formacio"
    ecx = esp + 0x228;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3916);  // LuaObject_GetByName
    push(c, game::exe::var::text::HeadingMul);  // "HeadingMul"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0x22C;
    memory<u8>(esp + 0xCC4) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3937);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3946);  // LuaObject_GetNumber
    memory<float>(esi + 0x410) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3960);  // LuaObject_Destruct
    push(c, game::exe::var::text::HeadingPower);  // "HeadingPower"
    eax = esp + 0x1C4;
    push(c, eax);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3979);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3988);  // LuaObject_GetNumber
    memory<float>(esi + 0x414) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x39A2);  // LuaObject_Destruct
    push(c, game::exe::var::text::ThrustMul);  // "ThrustMul"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x39BB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x39CA);  // LuaObject_GetNumber
    memory<float>(esi + 0x418) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x39E4);  // LuaObject_Destruct
    push(c, game::exe::var::text::FollowerSpeedMul);  // "FollowerSpeedMul"
    edx = esp + 0x1EC;
    push(c, edx);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x39FD);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A0C);  // LuaObject_GetNumber
    memory<float>(esi + 0x41C) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A26);  // LuaObject_Destruct
    push(c, game::exe::var::text::FollowerMaxDist);  // "FollowerMaxDist"
    eax = esp + 0x260;
    push(c, eax);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A3F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A4E);  // LuaObject_GetNumber
    memory<float>(esi + 0x424) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A68);  // LuaObject_Destruct
    push(c, game::exe::var::text::FormationShipDist);  // "FormationShipDist"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A81);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3A90);  // LuaObject_GetNumber
    memory<float>(esi + 0x42C) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3AAA);  // LuaObject_Destruct
    push(c, game::exe::var::text::UpdateInterval);  // "UpdateInterval"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3AC3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD9u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3AD2);  // LuaObject_GetNumber
    memory<float>(esi + 0x430) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3AEC);  // LuaObject_Destruct
    push(c, game::exe::var::text::FormationMaxCount);  // "FormationMaxCount"
    eax = esp + 0x2EC;
    push(c, eax);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3B05);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3B14);  // LuaObject_GetNumber
    memory<float>(esi + 0x420) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3B2E);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlayerFollowerMaxDist);  // "PlayerFollowerMaxDist"
    ecx = esp + 0x2D8;
    push(c, ecx);
    ecx = esp + 0x22C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3B47);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3B56);  // LuaObject_GetNumber
    memory<float>(esi + 0x434) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3B70);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipCamera);  // "ShipCamera"
    edx = esp + 0x350;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3B89);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    push(c, game::exe::var::text::ZoomOffset);  // "ZoomOffset"
    eax = esp + 0x328;
    push(c, eax);
    ecx = esp + 0x354;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3BAA);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDDu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3BB9);  // LuaObject_GetNumber
    memory<float>(esi + 0x450) = float(fpu.pop());
    ecx = esp + 0x324;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3BD3);  // LuaObject_Destruct
    push(c, game::exe::var::text::LengthMult);  // "LengthMult"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = esp + 0x354;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3BEC);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3BFB);  // LuaObject_GetNumber
    memory<float>(esi + 0x454) = float(fpu.pop());
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3C15);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinCameraAngle);  // "MinCameraAngle"
    edx = esp + 0x404;
    push(c, edx);
    ecx = esp + 0x354;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3C2E);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D0AA94));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xDFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3C47);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x458) = float(fpu.pop());
    ecx = esp + 0x400;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3C61);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxCameraAngle);  // "MaxCameraAngle"
    eax = esp + 0x3DC;
    push(c, eax);
    ecx = esp + 0x354;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3C7A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFAEB4));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xE0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3C93);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x45C) = float(fpu.pop());
    ecx = esp + 0x3D8;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3CAD);  // LuaObject_Destruct
    push(c, game::exe::var::text::FollowCamDelay);  // "FollowCamDelay"
    ecx = esp + 0x3B4;
    push(c, ecx);
    ecx = esp + 0x354;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3CC6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xE1u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3CDF);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x460) = float(fpu.pop());
    ecx = esp + 0x3B0;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3CF9);  // LuaObject_Destruct
    push(c, game::exe::var::text::Repair);  // "Repair"
    edx = esp + 0x23C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D12);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    push(c, game::exe::var::text::RepairTeamCount);  // "RepairTeamCount"
    eax = esp + 0x38C;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D33);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D42);  // LuaObject_GetNumber
    memory<float>(esi + 0x46C) = float(fpu.pop());
    ecx = esp + 0x388;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D5C);  // LuaObject_Destruct
    push(c, game::exe::var::text::RepairTeamBonus);  // "RepairTeamBonus"
    ecx = esp + 0x440;
    push(c, ecx);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D75);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D84);  // LuaObject_GetNumber
    memory<float>(esi + 0x470) = float(fpu.pop());
    ecx = esp + 0x43C;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3D9E);  // LuaObject_Destruct
    push(c, game::exe::var::text::RepairTeamPenalty);  // "RepairTeamPenalty"
    edx = esp + 0x558;
    push(c, edx);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3DB7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3DC6);  // LuaObject_GetNumber
    memory<float>(esi + 0x474) = float(fpu.pop());
    ecx = esp + 0x554;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3DE0);  // LuaObject_Destruct
    push(c, game::exe::var::text::RepairScriptInterval);  // "RepairScriptInterval"
    eax = esp + 0x544;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3DF9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3E08);  // LuaObject_GetNumber
    memory<float>(esi + 0x464) = float(fpu.pop());
    ecx = esp + 0x540;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3E22);  // LuaObject_Destruct
    push(c, game::exe::var::text::RepairStepValue);  // "RepairStepValue"
    ecx = esp + 0x5BC;
    push(c, ecx);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3E3B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3E4A);  // LuaObject_GetNumber
    memory<float>(esi + 0x468) = float(fpu.pop());
    ecx = esp + 0x5B8;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3E64);  // LuaObject_Destruct
    push(c, game::exe::var::text::RepairUnderwaterModifier);  // "RepairUnderwaterModifier"
    edx = esp + 0x634;
    push(c, edx);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3E7D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3E8C);  // LuaObject_GetNumber
    memory<float>(esi + 0x478) = float(fpu.pop());
    ecx = esp + 0x630;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3EA6);  // LuaObject_Destruct
    push(c, game::exe::var::text::RepairCrewLevelMultipliers);  // "RepairCrewLevelMultipliers"
    eax = esp + 0x65C;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3EBF);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    eax = 0;
    edi = esi + 0x47C;
at83F4B0:
    ebp = eax + 1;
    push(c, ebp);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x660;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3EE5);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3EF4);  // LuaObject_GetNumber
    memory<float>(edi) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3F07);  // LuaObject_Destruct
    eax = ebp;
    edi += 4;
    if (s32(eax) < 6) goto at83F4B0;
    push(c, game::exe::var::text::RepairZoneMultiplier);  // "RepairZoneMultiplier"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3F27);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3F36);  // LuaObject_GetNumber
    memory<float>(esi + 0x494) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3F4D);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoRestockTime);  // "TorpedoRestockTime"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3F63);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xECu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3F72);  // LuaObject_GetNumber
    memory<float>(esi + 0x498) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3F89);  // LuaObject_Destruct
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    ecx = esp + 0x19C;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3FA2);  // LuaObject_GetByName
    push(c, game::exe::var::text::SubmarineTorpedoRange);  // "SubmarineTorpedoRange"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x1A0;
    memory<u8>(esp + 0xCC4) = u8(0xEDu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3FC3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3FD2);  // LuaObject_GetNumber
    memory<float>(esi + 0x4A8) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x3FEC);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarinePeriscopeLevel);  // "SubmarinePeriscopeLevel"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4005);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4014);  // LuaObject_GetNumber
    memory<float>(esi + 0x49C) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x402E);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineMediumLevel);  // "SubmarineMediumLevel"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4047);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF0u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4056);  // LuaObject_GetNumber
    memory<float>(esi + 0x4A0) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4070);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineDeepLevel);  // "SubmarineDeepLevel"
    edx = esp + 0x138;
    push(c, edx);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4089);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF1u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4098);  // LuaObject_GetNumber
    ecx = esp + 0x134;
    memory<float>(esi + 0x4A4) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x40B2);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubAttack);  // "SubAttack"
    eax = esp + 0x3C8;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x40CB);  // LuaObject_GetByName
    push(c, game::exe::var::text::MaxTorpedoRange);  // "MaxTorpedoRange"
    ecx = esp + 0x174;
    push(c, ecx);
    ecx = esp + 0x3CC;
    memory<u8>(esp + 0xCC4) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x40EC);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x40FB);  // LuaObject_GetNumber
    memory<float>(esi + 0x4C8) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4115);  // LuaObject_Destruct
    push(c, game::exe::var::text::TooCloseDist);  // "TooCloseDist"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0x3CC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x412E);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x413D);  // LuaObject_GetNumber
    memory<float>(esi + 0x4CC) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4157);  // LuaObject_Destruct
    push(c, game::exe::var::text::FarEnoughDist);  // "FarEnoughDist"
    eax = esp + 0x1C4;
    push(c, eax);
    ecx = esp + 0x3CC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4170);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x417F);  // LuaObject_GetNumber
    memory<float>(esi + 0x4D0) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4199);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineLostTime);  // "SubmarineLostTime"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x3CC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x41B2);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x41C1);  // LuaObject_GetNumber
    memory<float>(esi + 0x4D4) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x41DB);  // LuaObject_Destruct
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x1 = x0;
    x1.f[0] -= memory<float>(esi + 0x49C);
    memory<u32>(game::exe::var::data::data_E0B57C) = x1.u[0];
    x1 = x0;
    x1.f[0] -= memory<float>(esi + 0x4A0);
    push(c, game::exe::var::text::SubmarineDepthDamage);  // "SubmarineDepthDamage"
    edx = esp + 0x1EC;
    memory<u32>(game::exe::var::data::data_E0B580) = x1.u[0];
    x0.f[0] -= memory<float>(esi + 0x4A4);
    push(c, edx);
    ecx = esp + 0x1A0;
    memory<u32>(game::exe::var::data::data_E0B584) = x0.u[0];
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4232);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4241);  // LuaObject_GetNumber
    ecx = esp + 0x1E8;
    memory<float>(esi + 0x4AC) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x425B);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineDamageDepth);  // "SubmarineDamageDepth"
    eax = esp + 0x260;
    push(c, eax);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4274);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4283);  // LuaObject_GetNumber
    memory<float>(esi + 0x4B0) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x429D);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineDepthSpeedMul);  // "SubmarineDepthSpeedMul"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x42B6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF9u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x42C5);  // LuaObject_GetNumber
    memory<float>(esi + 0x4B4) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x42DF);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineAirWarningLimit);  // "SubmarineAirWarningLimit"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x42F8);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4307);  // LuaObject_GetNumber
    memory<float>(esi + 0x4B8) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4321);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineAirNeedLimit);  // "SubmarineAirNeedLimit"
    eax = esp + 0x2EC;
    push(c, eax);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x433A);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4349);  // LuaObject_GetNumber
    memory<float>(esi + 0x4BC) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4363);  // LuaObject_Destruct
    push(c, game::exe::var::text::SubmarineAirEnoughLimit);  // "SubmarineAirEnoughLimit"
    ecx = esp + 0x2D8;
    push(c, ecx);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x437C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFCu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x438B);  // LuaObject_GetNumber
    memory<float>(esi + 0x4C0) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x43A5);  // LuaObject_Destruct
    push(c, game::exe::var::text::PeriscopeRepairTime);  // "PeriscopeRepairTime"
    edx = esp + 0x328;
    push(c, edx);
    ecx = esp + 0x1A0;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x43BE);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xFDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x43D7);  // LuaReference_GetFloatOrDefault
    ecx = esp + 0x324;
    memory<float>(esi + 0x4C4) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x43F1);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoHit);  // "TorpedoHit"
    eax = esp + 0x42C;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x440A);  // LuaObject_GetByName
    push(c, game::exe::var::text::LifeTime);  // "LifeTime"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = esp + 0x430;
    edi = 0xFEu;
    memory<u8>(esp + 0xCC4) = u8(0xFEu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4430);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x443F);  // LuaObject_GetNumber
    memory<float>(esi + 0x5AC) = float(fpu.pop());
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0xFEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4459);  // LuaObject_Destruct
    push(c, game::exe::var::text::Upthrust);  // "Upthrust"
    edx = esp + 0x404;
    push(c, edx);
    ecx = esp + 0x430;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4472);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0xCBC) = 0x100u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4484);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B0) = float(fpu.pop());
    ecx = esp + 0x400;
    memory<u32>(esp + 0xCBC) = edi;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x449D);  // LuaObject_Destruct
    push(c, game::exe::var::text::UpDist);  // "UpDist"
    eax = esp + 0x3DC;
    push(c, eax);
    ecx = esp + 0x430;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x44B6);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0xCBC) = 0x101u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x44C8);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B4) = float(fpu.pop());
    ecx = esp + 0x3D8;
    memory<u32>(esp + 0xCBC) = edi;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x44E1);  // LuaObject_Destruct
    push(c, game::exe::var::text::MassRatio);  // "MassRatio"
    ecx = esp + 0x3B4;
    push(c, ecx);
    ecx = esp + 0x430;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x44FA);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0xCBC) = 0x102u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x450C);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B8) = float(fpu.pop());
    ecx = esp + 0x3B0;
    memory<u32>(esp + 0xCBC) = edi;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4525);  // LuaObject_Destruct
    push(c, game::exe::var::text::MotherShip);  // "MotherShip"
    edx = esp + 0x60C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x453E);  // LuaObject_GetByName
    push(c, game::exe::var::text::ElevatorSpeed);  // "ElevatorSpeed"
    eax = esp + 0x38C;
    push(c, eax);
    ecx = esp + 0x610;
    memory<u32>(esp + 0xCC4) = 0x103u;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4562);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(4);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4571);  // LuaObject_GetNumber
    memory<float>(esi + 0x4D8) = float(fpu.pop());
    ecx = esp + 0x388;
    memory<u8>(esp + 0xCBC) = u8(3);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x458B);  // LuaObject_Destruct
    push(c, game::exe::var::text::ElevatorDepth);  // "ElevatorDepth"
    ecx = esp + 0x440;
    push(c, ecx);
    ecx = esp + 0x610;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x45A4);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(5);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x45B3);  // LuaObject_GetNumber
    memory<float>(esi + 0x4DC) = float(fpu.pop());
    ecx = esp + 0x43C;
    memory<u8>(esp + 0xCBC) = u8(3);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x45CD);  // LuaObject_Destruct
    push(c, game::exe::var::text::DOFParams);  // "DOFParams"
    edx = esp + 0x2C4;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x45E6);  // LuaObject_GetByName
    ecx = esp + 0x2C0;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x45FA);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at83FD3E;
    push(c, game::exe::var::text::Dist);  // "Dist"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x2C8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4618);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(7);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x462D);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x598) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4644);  // LuaObject_Destruct
    push(c, game::exe::var::text::Range1);  // "Range1"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x2C8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x465A);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(8);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x466F);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x59C) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4686);  // LuaObject_Destruct
    push(c, game::exe::var::text::Range2);  // "Range2"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x2C8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x469F);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(9);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x46B4);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5A0) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x46CE);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinAmount);  // "MinAmount"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x2C8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x46E7);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xAu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x46FC);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5A4) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4716);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxAmount);  // "MaxAmount"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x2C8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x472F);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xBu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4744);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5A8) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x475E);  // LuaObject_Destruct
at83FD3E:
    push(c, game::exe::var::text::Physics);  // "Physics"
    edx = esp + 0x200;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4777);  // LuaObject_GetByName
    ecx = esp + 0x1FC;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x478B);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at8403EB;
    push(c, game::exe::var::text::WreckChance);  // "WreckChance"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x47A9);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x47BE);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x65C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x47D5);  // LuaObject_Destruct
    push(c, game::exe::var::text::TBoatNyomatekSzorzo);  // "TBoatNyomatekSzorzo"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x47EB);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE77FC));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4804);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x588) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x481B);  // LuaObject_Destruct
    push(c, game::exe::var::text::TBoatMotorMaxSzog);  // "TBoatMotorMaxSzog"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4834);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6630));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x484D);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    memory<float>(esi + 0x58C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4873);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoForce);  // "TorpedoForce"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x488C);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x10u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x48A1);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x590) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x48BB);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoForcePower);  // "TorpedoForcePower"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x48D4);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x11u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x48ED);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x594) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    ecx = esp + 0x104;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4907);  // LuaObject_Destruct
    ebp = 0;
at83FEE9:
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4912);  // LuaObject_Construct
    eax = ebp;
    { const u32 left = eax, right = 0, result = u32(left - right); eax = result; zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    if (zero) goto at83FF6B;
    eax -= 1;
    if (eax == 0) goto at83FF3D;
    eax -= 1;
    if (eax != 0) goto at83FFAA;
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4945);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x15u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4957);  // LuaObject_Assign
    ecx = esp + 0x2C;
    goto at83FF9D;
at83FF3D:
    push(c, game::exe::var::text::TBoat);  // "TBoat"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4973);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x14u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4985);  // LuaObject_Assign
    ecx = esp + 0x58;
    goto at83FF9D;
at83FF6B:
    push(c, game::exe::var::text::Ship);  // "Ship"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x49A4);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x13u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x49B6);  // LuaObject_Assign
    ecx = esp + 0xA0;
at83FF9D:
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x49CA);  // LuaObject_Destruct
at83FFAA:
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoL);  // "KozegellenallasiEgyutthatoL"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x49DD);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF01F4));
    ecx = ebp * 8;
    ecx -= ebp;
    push(c, ecx);
    edi = esi + ecx * 8;
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x16u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A02);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4E0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A19);  // LuaObject_Destruct
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoN);  // "KozegellenallasiEgyutthatoN"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A2C);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x17u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A45);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4E4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A5C);  // LuaObject_Destruct
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoLFel);  // "KozegellenallasiEgyutthatoLFel"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A6F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF01F4));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x18u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A88);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4E8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4A9F);  // LuaObject_Destruct
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoNFel);  // "KozegellenallasiEgyutthatoNFel"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4AB2);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x19u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4ACB);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4EC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4AE2);  // LuaObject_Destruct
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoLOldalra);  // "KozegellenallasiEgyutthatoLOldalra"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4AF5);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF01F4));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Au);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4B0E);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4F0) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4B25);  // LuaObject_Destruct
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoNOldalra);  // "KozegellenallasiEgyutthatoNOldalra"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4B38);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4B51);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4F4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4B68);  // LuaObject_Destruct
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoLElore);  // "KozegellenallasiEgyutthatoLElore"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4B7B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF01F4));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4B94);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4F8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4BAB);  // LuaObject_Destruct
    push(c, game::exe::var::text::KozegellenallasiEgyutthatoNElore);  // "KozegellenallasiEgyutthatoNElore"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4BBE);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4BD7);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4FC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4BEE);  // LuaObject_Destruct
    push(c, game::exe::var::text::NyomatekSzorzo);  // "NyomatekSzorzo"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C01);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C17);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C2C);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x500) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C43);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C54);  // LuaObject_Destruct
    push(c, game::exe::var::text::NyomatekSzorzo);  // "NyomatekSzorzo"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C67);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x20u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C7D);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x21u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4C92);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x504) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x20u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4CA9);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4CBA);  // LuaObject_Destruct
    push(c, game::exe::var::text::NyomatekSzorzo);  // "NyomatekSzorzo"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4CCD);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x22u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4CE3);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x23u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4CF8);  // LuaReference_GetFloatOrDefault
    eax = ebp + 0x17;
    edx = eax * 8;
    edx -= eax;
    ecx = esp + 0x2C;
    memory<float>(esi + edx * 8) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D18);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D29);  // LuaObject_Destruct
    push(c, game::exe::var::text::Kitevo);  // "Kitevo"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D3C);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x24u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D55);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x50C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D6C);  // LuaObject_Destruct
    push(c, game::exe::var::text::Gravitacio);  // "Gravitacio"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D7F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x25u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4D98);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x510) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4DAF);  // LuaObject_Destruct
    push(c, game::exe::var::text::Friction);  // "Friction"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4DC2);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x26u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4DD7);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x514) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4DEE);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4DFF);  // LuaObject_Destruct
    ebp += 1;
    if (s32(ebp) < 3) goto at83FEE9;
at8403EB:
    push(c, game::exe::var::text::Sounds);  // "Sounds"
    eax = esp + 0x214;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4E24);  // LuaObject_GetByName
    ecx = esp + 0x210;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4E38);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at8408B0;
    ebp = 0;
at840422:
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4E4B);  // LuaObject_Construct
    { const u32 left = ebp, right = 3, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    if (!carry && !zero) goto at840515;
    switch (ebp) {
    case 0: goto at840443;
    case 1: goto at840474;
    case 2: goto at8404A2;
    case 3: goto at8404D6;
    default: x32::trap(c, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4E5C); return;
    }
at840443:
    push(c, game::exe::var::text::Ship);  // "Ship"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4E79);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x29u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4E8B);  // LuaObject_Assign
    ecx = esp + 0x2C;
    goto at840508;
at840474:
    push(c, game::exe::var::text::TBoat);  // "TBoat"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4EAA);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x2Au);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4EBC);  // LuaObject_Assign
    ecx = esp + 0x58;
    goto at840508;
at8404A2:
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4EDB);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x2Bu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4EED);  // LuaObject_Assign
    ecx = esp + 0xA0;
    goto at840508;
at8404D6:
    push(c, game::exe::var::text::Plane);  // "Plane"
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4F0F);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4F21);  // LuaObject_Assign
    ecx = esp + 0xF0;
at840508:
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4F35);  // LuaObject_Destruct
at840515:
    push(c, game::exe::var::text::EngineSoundFreqHigh);  // "EngineSoundFreqHigh"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4F48);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    ecx = ebp + ebp * 8;
    push(c, ecx);
    edi = esi + ecx * 4;
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x2Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4F68);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5C0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4F7F);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineSoundFreqLow);  // "EngineSoundFreqLow"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4F92);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4FAB);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5BC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4FC2);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineSoundSmoothRate);  // "EngineSoundSmoothRate"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4FD5);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x2Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x4FEE);  // LuaReference_GetFloatOrDefault
    ecx = ebp + ebp * 8 + 0x171;
    memory<float>(esi + ecx * 4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5009);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineSoundFreqLimit);  // "EngineSoundFreqLimit"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x501C);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x30u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5035);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5C8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x504C);  // LuaObject_Destruct
    push(c, game::exe::var::text::VolumeFadeRate);  // "VolumeFadeRate"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x505F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x31u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5078);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5CC) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x508F);  // LuaObject_Destruct
    push(c, game::exe::var::text::HajoCsavarFreqLow);  // "HajoCsavarFreqLow"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x50A2);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x32u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x50BB);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5D8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x50D2);  // LuaObject_Destruct
    push(c, game::exe::var::text::HajoCsavarFreqHigh);  // "HajoCsavarFreqHigh"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x50E5);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x33u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x50FA);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5DC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5111);  // LuaObject_Destruct
    push(c, game::exe::var::text::OrrHullamFreqHigh);  // "OrrHullamFreqHigh"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5124);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x34u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5139);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5D4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5150);  // LuaObject_Destruct
    push(c, game::exe::var::text::OrrHullamFreqLow);  // "OrrHullamFreqLow"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5163);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x35u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x517C);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5D0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5193);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x51A4);  // LuaObject_Destruct
    ebp += 1;
    if (s32(ebp) < 4) goto at840422;
    push(c, game::exe::var::text::ShipDeadMeatSoundTimeMin);  // "ShipDeadMeatSoundTimeMin"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x51C6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x36u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x51DF);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x64C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x51F6);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipDeadMeatSoundTimeMax);  // "ShipDeadMeatSoundTimeMax"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x520C);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6630));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x37u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5225);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x650) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x523C);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneDeadMeatFreq0);  // "PlaneDeadMeatFreq0"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5255);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7818));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x38u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x526E);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x654) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5288);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneDeadMeatFreq1000);  // "PlaneDeadMeatFreq1000"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x218;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x52A1);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x39u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x52B6);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x658) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x52D0);  // LuaObject_Destruct
at8408B0:
    push(c, game::exe::var::text::Flag);  // "Flag"
    eax = esp + 0x14C;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x52E9);  // LuaObject_GetByName
    ecx = esp + 0x148;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x52FD);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at840D30;
    push(c, game::exe::var::text::NeedFlag);  // "NeedFlag"
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x150;
    memory<u8>(esi + 0x688) = u8(u8(eax));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5321);  // LuaObject_GetByName
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::luaObject::isBoolean, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5332);  // LuaObject_IsBoolean
    if (u8(eax) == 0) goto at840925;
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x533F);  // LuaObject_GetBoolean
    memory<u8>(esi + 0x688) = u8(u8(eax));
at840925:
    push(c, game::exe::var::text::WindPowerMin);  // "WindPowerMin"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x535B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x536A);  // LuaObject_GetNumber
    memory<float>(esi + 0x68C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5381);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindPowerMax);  // "WindPowerMax"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5397);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x53A6);  // LuaObject_GetNumber
    memory<float>(esi + 0x690) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x53BD);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindPowerChange);  // "WindPowerChange"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x53D6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x53E5);  // LuaObject_GetNumber
    memory<float>(esi + 0x694) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x53FF);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindDirMin);  // "WindDirMin"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5418);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5427);  // LuaObject_GetNumber
    memory<float>(esi + 0x69C) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5441);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindDirMax);  // "WindDirMax"
    eax = esp + 0x108;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x545A);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x40u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5469);  // LuaObject_GetNumber
    memory<float>(esi + 0x6A0) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5483);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindDirChange);  // "WindDirChange"
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x549C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x54AB);  // LuaObject_GetNumber
    memory<float>(esi + 0x698) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x54C5);  // LuaObject_Destruct
    push(c, game::exe::var::text::DtMul);  // "DtMul"
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x54DE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x42u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x54ED);  // LuaObject_GetNumber
    memory<float>(esi + 0x6AC) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5507);  // LuaObject_Destruct
    push(c, game::exe::var::text::DtStep);  // "DtStep"
    eax = esp + 0x160;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5520);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x43u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x552F);  // LuaObject_GetNumber
    memory<float>(esi + 0x6B0) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5549);  // LuaObject_Destruct
    push(c, game::exe::var::text::NumIteration);  // "NumIteration"
    ecx = esp + 0x1C4;
    push(c, ecx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5562);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5571);  // LuaObject_GetNumber
    eax = truncated(fpu.pop());  // to a whole number
    ecx = esp + 0x1C0;
    memory<u32>(esi + 0x6B4) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5590);  // LuaObject_Destruct
    push(c, game::exe::var::text::Drag);  // "Drag"
    edx = esp + 0x1D8;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x55A9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x45u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x55B8);  // LuaObject_GetNumber
    memory<float>(esi + 0x6A8) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x55D2);  // LuaObject_Destruct
    push(c, game::exe::var::text::Gravity);  // "Gravity"
    eax = esp + 0x1EC;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x55EB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x46u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x55FA);  // LuaObject_GetNumber
    memory<float>(esi + 0x6A4) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5614);  // LuaObject_Destruct
    ebp = esi + 0x6B8;
    push(c, 0);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_CountedPtrArray_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5623);  // CountedPtrArray_Resize
    memory<u32>(esp + 0x28) = 0;
at840C0B:
    ecx = memory<u32>(esp + 0x28);
    edi = memory<u32>(ecx + game::exe::var::data::data_E0B558);
    eax = 0;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    eax = edi;
    edx = eax + 1;
at840C24:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at840C24;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x565B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == 0) goto at840C55;
    edx = memory<u32>(esp + 0x20);
    edx += 1;
    push(c, edx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5672);  // _memcpy
    esp += 0xCu;
at840C55:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x64);
    push(c, 0);
    edx = esp + 0x24;
    push(c, edx);
    memory<u8>(esp + 0xCC4) = u8(0x47u);
    enter(c, esp, eax, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5691);
    edi = eax;
    memory<u32>(esp + 0x1C) = edi;
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x48u);
    if (!zero) goto at840C9B;
    eax += eax;
    if (s32(eax) > 1) goto at840C93;
    eax = 1;
at840C93:
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_CountedPtrArray_Reserve, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x56BB);  // CountedPtrArray_Reserve
at840C9B:
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebp);
    eax = edx + ecx * 4;
    if (eax == 0) goto at840CBE;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(eax) = 0;
    if (zero) goto at840CBE;
    memory<u32>(eax) = edi;
    eax = edi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x56DE);
at840CBE:
    memory<u32>(ebp + 4) += 1;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x47u);
    if (zero) goto at840CE4;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x56F8);
    if (eax != 0) goto at840CE4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5704);
at840CE4:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    if (zero) goto at840D0B;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5724);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x572B);  // SizedStoragePool_ReturnBlock
at840D0B:
    eax = memory<u32>(esp + 0x28);
    eax += 4;
    { const u32 left = eax, right = 0x1Cu, result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x28) = eax;
    if (carry) goto at840C0B;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5750);  // LuaObject_Destruct
at840D30:
    ebp = memory<u32>(esi + 0x668);
    { const u32 left = memory<u32>(esi + 0x664), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0x660;
    if (carry || zero) goto at840D49;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5769);  // LIBCRT_unmatched_00bf6713
at840D49:
    eax = memory<u32>(edi + 4);
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x1C) = eax;
    if (carry || zero) goto at840D5E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x577A);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x1C);
at840D5E:
    push(c, ebp);
    push(c, edi);
    push(c, eax);
    push(c, edi);
    ecx = esp + 0x128;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_838E40, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5791);
    eax = memory<u32>(esi + 0x678);
    { const u32 left = memory<u32>(esi + 0x674), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi + 0x670;
    memory<u32>(esp + 0x1C) = eax;
    if (carry || zero) goto at840D8E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x57AE);  // LIBCRT_unmatched_00bf6713
at840D8E:
    eax = memory<u32>(ebp + 4);
    { const u32 left = eax, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x88) = eax;
    if (carry || zero) goto at840DA2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x57C2);  // LIBCRT_unmatched_00bf6713
at840DA2:
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(esp + 0x88);
    push(c, edx);
    push(c, ebp);
    push(c, eax);
    push(c, ebp);
    ecx = esp + 0x128;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_inst_00488bf0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x57E0);  // STL_inst_00488bf0
    push(c, game::exe::var::text::structures_vizen_lebego_dolgok_borult_cs);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x57EE);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Au);
    enter(c, esp, game::exe::fn::effects::resources, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x57FB);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::loadDefaultResource, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5807);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_83A910, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5817);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at840E1E;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5837);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x583E);  // SizedStoragePool_ReturnBlock
at840E1E:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7638); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, game::exe::fn::shared::fn_45AFD0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5858);
    push(c, game::exe::var::text::structures_vizen_lebego_dolgok_box_MMOD);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5866);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Bu);
    enter(c, esp, game::exe::fn::effects::resources, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5873);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::loadDefaultResource, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x587F);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_83A910, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x588F);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at840E96;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x58AF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x58B6);  // SizedStoragePool_ReturnBlock
at840E96:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at840EAB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x58C7);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840EAB:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at840EBF;
    if (ecx >= memory<u32>(ebp + 4)) goto at840EC8;
at840EBF:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x58E4);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840EC8:
    eax += u32(-4);
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at840EDE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x58FE);  // LIBCRT_unmatched_00bf6713
at840EDE:
    ecx = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(ecx));
    edx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D04690));
    push(c, edx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_45AFD0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x591D);
    push(c, game::exe::var::text::structures_vizen_lebego_dolgok_gumicsona);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x592B);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Cu);
    enter(c, esp, game::exe::fn::effects::resources, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5938);  // ResourceManager_GetSingleton
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::loadDefaultResource, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5944);  // NativeResourceManager_LoadDefaultFactory
    edx = esp + 0x1C;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, game::exe::fn::other::fn_83A910, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5954);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at840F5B;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5974);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x597B);  // SizedStoragePool_ReturnBlock
at840F5B:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at840F70;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x598C);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840F70:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at840F84;
    if (ecx >= memory<u32>(ebp + 4)) goto at840F8D;
at840F84:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x59A9);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840F8D:
    eax += u32(-4);
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at840FA3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x59C3);  // LIBCRT_unmatched_00bf6713
at840FA3:
    eax = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(eax));
    ecx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A270));
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_45AFD0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x59E2);
    push(c, game::exe::var::text::structures_vizen_lebego_dolgok_vizihulla);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x59F0);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Du);
    enter(c, esp, game::exe::fn::effects::resources, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x59FD);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::loadDefaultResource, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A09);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_83A910, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A19);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at841020;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A39);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A40);  // SizedStoragePool_ReturnBlock
at841020:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at841035;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A51);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at841035:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at841049;
    if (ecx >= memory<u32>(ebp + 4)) goto at841052;
at841049:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A6E);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at841052:
    eax += u32(-4);
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at841068;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5A88);  // LIBCRT_unmatched_00bf6713
at841068:
    ecx = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(ecx));
    edx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    push(c, edx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_45AFD0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5AA7);
    push(c, game::exe::var::text::structures_vizen_lebego_dolgok_debrish_0);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5AB5);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::effects::resources, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5AC2);  // ResourceManager_GetSingleton
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::loadDefaultResource, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5ACE);  // NativeResourceManager_LoadDefaultFactory
    edx = esp + 0x1C;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, game::exe::fn::other::fn_83A910, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5ADE);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at8410E5;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5AFE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B05);  // SizedStoragePool_ReturnBlock
at8410E5:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at8410FA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B16);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at8410FA:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at84110E;
    if (ecx >= memory<u32>(ebp + 4)) goto at841117;
at84110E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B33);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at841117:
    eax += u32(-4);
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at84112D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B4D);  // LIBCRT_unmatched_00bf6713
at84112D:
    eax = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(eax));
    ecx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6618));
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_45AFD0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B6C);
    push(c, game::exe::var::text::structures_vizen_lebego_dolgok_mentoov_M);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B7A);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Fu);
    enter(c, esp, game::exe::fn::effects::resources, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B87);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::loadDefaultResource, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5B93);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_83A910, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5BA3);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at8411AA;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5BC3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5BCA);  // SizedStoragePool_ReturnBlock
at8411AA:
    edi = memory<u32>(ebp + 8);
    if (memory<u32>(ebp + 4) <= edi) goto at8411B7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5BD7);  // LIBCRT_unmatched_00bf6713
at8411B7:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x11C) = edi;
    if (!carry && !zero) goto at8411CB;
    if (eax >= memory<u32>(ebp + 4)) goto at8411D0;
at8411CB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5BF0);  // LIBCRT_unmatched_00bf6713
at8411D0:
    edi += u32(-4);
    eax = ebp;
    if (edi < memory<u32>(eax + 8)) goto at8411DF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5BFF);  // LIBCRT_unmatched_00bf6713
at8411DF:
    fpu.push(memory<float>(edi));
    ecx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6618));
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_45AFD0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5C17);
    push(c, game::exe::var::text::DebrisStruct);  // "DebrisStruct"
    edx = esp + 0x490;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5C30);  // LuaObject_GetByName
    ecx = esp + 0x48C;
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5C44);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at8412B2;
    push(c, game::exe::var::text::DebrisEnabled);  // "DebrisEnabled"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x494;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5C62);  // LuaObject_GetByName
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x51u);
    enter(c, esp, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5C73);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x2C;
    memory<u8>(esi + 0x680) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5C8A);  // LuaObject_Destruct
    push(c, game::exe::var::text::DebrisNumPerMeter);  // "DebrisNumPerMeter"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x494;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5CA0);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x52u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5CB9);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x684) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5CD0);  // LuaObject_Destruct
    goto at8412C9;
at8412B2:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69C8); x0 = {}; x0.u[0] = bits; }
    memory<u8>(esi + 0x680) = u8(0);
    memory<u32>(esi + 0x684) = x0.u[0];
at8412C9:
    push(c, game::exe::var::text::FreeCameraShot);  // "FreeCameraShot"
    edx = esp + 0x4B8;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D02);  // LuaObject_GetByName
    ebp = memory<u32>(esi + 0x744);
    { const u32 left = memory<u32>(esi + 0x740), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0x73C;
    memory<u8>(esp + 0xCBC) = u8(0x53u);
    if (carry || zero) goto at841303;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D23);  // LIBCRT_unmatched_00bf6713
at841303:
    eax = memory<u32>(edi + 4);
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x1C) = eax;
    if (carry || zero) goto at841318;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D34);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x1C);
at841318:
    push(c, ebp);
    push(c, edi);
    push(c, eax);
    push(c, edi);
    eax = esp + 0x128;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::fn_83A9E0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D4B);
    ecx = esp + 0x4B4;
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D57);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at841997;
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D6B);  // LuaObject_Construct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x54u);
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D7C);  // LuaObject_Construct
    push(c, 1);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x4BC;
    memory<u8>(esp + 0xCC4) = u8(0x55u);
    memory<u32>(esp + 0x24) = 1;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5D9F);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5DB0);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at841961;
    goto at8413A0;
at8413A0:
    eax = memory<u32>(esi + 0x740);
    edi = esi + 0x73C;
    ebp = 0;
    if (eax != ebp) goto at8413B6;
    eax = 0;
    goto at8413CC;
at8413B6:
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at8413CC:
    esp -= 0x30u;
    ecx = esp;
    memory<u32>(ecx) = ebp;
    memory<u32>(ecx + 4) = ebp;
    memory<u32>(ecx + 0x24) = ebp;
    memory<u32>(ecx + 0x28) = ebp;
    eax += 1;
    memory<u32>(esp + 0x50) = esp;
    memory<u32>(ecx + 0x2C) = ebp;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::fn_83B480, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E0E);
    ebp = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= ebp) goto at8413FB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E1B);  // LIBCRT_unmatched_00bf6713
at8413FB:
    eax = ebp - 0x30;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x24) = ebp;
    if (!carry && !zero) goto at84140C;
    if (eax >= memory<u32>(edi + 4)) goto at841411;
at84140C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E31);  // LIBCRT_unmatched_00bf6713
at841411:
    ebp += u32(-48);
    if (ebp < memory<u32>(edi + 8)) goto at84141E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E3E);  // LIBCRT_unmatched_00bf6713
at84141E:
    push(c, game::exe::var::text::BlastDamage);  // "BlastDamage"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E51);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E60);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E74);  // LuaObject_Destruct
    push(c, game::exe::var::text::BlastRadius);  // "BlastRadius"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E87);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x58u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5E96);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5EAA);  // LuaObject_Destruct
    push(c, game::exe::var::text::BulletEffect);  // "BulletEffect"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5EBD);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x59u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5ECC);  // LuaObject_GetString
    push(c, eax);
    ecx = esp + 0x250;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5ED9);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x250;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCC0) = u8(0x5Au);
    enter(c, esp, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5EF3);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(ebp + 0x24);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Bu);
    if (zero) goto at84150F;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp + 0x24) = eax;
    if (zero) goto at8414F5;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F15);
at8414F5:
    if (edi == 0) goto at84150F;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F23);
    if (eax != 0) goto at84150F;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F2F);
at84150F:
    eax = memory<u32>(esp + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Au);
    if (zero) goto at84153F;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F4B);
    if (eax != 0) goto at841537;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F57);
at841537:
    memory<u32>(esp + 0x40) = 0;
at84153F:
    ecx = memory<u32>(esp + 0x250);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x59u);
    if (zero) goto at84156C;
    eax = memory<u32>(esp + 0x24C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F85);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F8C);  // SizedStoragePool_ReturnBlock
at84156C:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5F9D);  // LuaObject_Destruct
    push(c, game::exe::var::text::ExplosionEffect);  // "ExplosionEffect"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5FB0);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Cu);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5FBF);  // LuaObject_GetString
    push(c, eax);
    ecx = esp + 0x258;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5FCC);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x258;
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCC0) = u8(0x5Du);
    enter(c, esp, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x5FE6);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(ebp + 0x28);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Eu);
    if (zero) goto at841602;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp + 0x28) = eax;
    if (zero) goto at8415E8;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6008);
at8415E8:
    if (edi == 0) goto at841602;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6016);
    if (eax != 0) goto at841602;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6022);
at841602:
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Du);
    if (zero) goto at841632;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x603E);
    if (eax != 0) goto at84162A;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x604A);
at84162A:
    memory<u32>(esp + 0x28) = 0;
at841632:
    ecx = memory<u32>(esp + 0x258);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Cu);
    if (zero) goto at84165F;
    eax = memory<u32>(esp + 0x254);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6078);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x607F);  // SizedStoragePool_ReturnBlock
at84165F:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6090);  // LuaObject_Destruct
    push(c, game::exe::var::text::SplashEffect);  // "SplashEffect"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x60A3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Fu);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x60B2);  // LuaObject_GetString
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x60BF);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x84;
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xCC0) = u8(0x60u);
    enter(c, esp, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x60DC);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(ebp + 0x2C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x61u);
    if (zero) goto at8416F8;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp + 0x2C) = eax;
    if (zero) goto at8416DE;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x60FE);
at8416DE:
    if (edi == 0) goto at8416F8;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x610C);
    if (eax != 0) goto at8416F8;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6118);
at8416F8:
    eax = memory<u32>(esp + 0x88);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x60u);
    if (zero) goto at84172E;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6137);
    if (eax != 0) goto at841723;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6143);
at841723:
    memory<u32>(esp + 0x88) = 0;
at84172E:
    ecx = memory<u32>(esp + 0x84);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Fu);
    if (zero) goto at84175B;
    eax = memory<u32>(esp + 0x80);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6174);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x617B);  // SizedStoragePool_ReturnBlock
at84175B:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x618C);  // LuaObject_Destruct
    push(c, game::exe::var::text::Gravity);  // "Gravity"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x619F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x62u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x61AE);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x61C2);  // LuaObject_Destruct
    push(c, game::exe::var::text::LifeSpan);  // "LifeSpan"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x61D5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x63u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x61E4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x61F8);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShotFrequency);  // "ShotFrequency"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x620B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x64u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x621A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x622E);  // LuaObject_Destruct
    push(c, game::exe::var::text::SingleShot);  // "SingleShot"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6241);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x65u);
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6250);  // LuaObject_GetBoolean
    ecx = esp + 0x2C;
    memory<u8>(ebp + 0x10) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6264);  // LuaObject_Destruct
    push(c, game::exe::var::text::Speed);  // "Speed"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6277);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x66u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6286);  // LuaObject_GetNumber
    memory<float>(ebp + 8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x629A);  // LuaObject_Destruct
    push(c, game::exe::var::text::Name);  // "Name"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x62AD);  // LuaObject_GetByName
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x11C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x67u);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x62C9);  // LuaObject_ConstructStringOrDefault
    edi = eax;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x68u);
    if (zero) goto at8418DC;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x62E3);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at8418DC;
    eax = memory<u32>(ebp);
    edx = memory<u32>(edi + 4);
    push(c, eax);
    eax = memory<u32>(ebp + 4);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x62F9);  // _memcpy
    esp += 0xCu;
at8418DC:
    ecx = memory<u32>(esp + 0x11C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x67u);
    if (zero) goto at841909;
    eax = memory<u32>(esp + 0x118);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6322);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6329);  // SizedStoragePool_ReturnBlock
at841909:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x633A);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x55u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x634B);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x1C);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x4BC;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6368);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6379);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at8413A0;
at841961:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x55u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6392);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x54u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x63A3);  // LuaObject_Destruct
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x53u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x63B7);  // LuaObject_Destruct
at841997:
    push(c, game::exe::var::text::Fire);  // "Fire"
    edx = esp + 0x670;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x63D0);  // LuaObject_GetByName
    push(c, game::exe::var::text::FireDamagePerFireTick);  // "FireDamagePerFireTick"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x674;
    memory<u8>(esp + 0xCC4) = u8(0x69u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x63EE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x63FD);  // LuaObject_GetNumber
    memory<float>(esi + 0x74C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x69u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6414);  // LuaObject_Destruct
    push(c, game::exe::var::text::AAGunnerErrorModifier);  // "AAGunnerErrorModifier"
    ecx = esp + 0x33C;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x642D);  // LuaObject_GetByName
    push(c, game::exe::var::text::VersusPlayer);  // "VersusPlayer"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x340;
    memory<u8>(esp + 0xCC4) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x644B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D06874));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x6Cu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6464);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x754) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x647B);  // LuaObject_Destruct
    push(c, game::exe::var::text::VersusAI);  // "VersusAI"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x340;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6494);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x6Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x64AD);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x750) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x64C7);  // LuaObject_Destruct
    push(c, game::exe::var::text::CalcTargetPosTimeAddFix);  // "CalcTargetPosTimeAddFix"
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = esp + 0x340;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x64E0);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x6Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x64F5);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x758) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x650F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CalcTargetPosTimeAddMul);  // "CalcTargetPosTimeAddMul"
    edx = esp + 0x108;
    push(c, edx);
    ecx = esp + 0x340;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6528);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x653D);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x75C) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6557);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnOffAAGunThrow);  // "TurnOffAAGunThrow"
    eax = esp + 0x138;
    push(c, eax);
    ecx = esp + 0x340;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6570);  // LuaObject_GetByName
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x70u);
    enter(c, esp, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6581);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x134;
    memory<u8>(esi + 0x760) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x659B);  // LuaObject_Destruct
    ebp = 0;
at841B7D:
    if (ebp != 0) goto at841B8E;
    edi = esi + 0x80;
    eax = game::exe::var::text::AvoidZoneDepthsSingle;  // "AvoidZoneDepthsSingle"
    goto at841B99;
at841B8E:
    edi = esi + 0xF0;
    eax = game::exe::var::text::AvoidZoneDepthsMulti;  // "AvoidZoneDepthsMulti"
at841B99:
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x65CB);  // LuaObject_GetByName
    push(c, game::exe::var::text::BattleShip);  // "BattleShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0xCC4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x65E5);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x72u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x65FB);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x73u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x660A);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x28) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x72u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x661E);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x662E);  // LuaObject_Destruct
    push(c, game::exe::var::text::BattleShip);  // "BattleShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6641);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x74u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6657);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x75u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6666);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x2C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x74u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x667A);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x668A);  // LuaObject_Destruct
    push(c, game::exe::var::text::MotherShip);  // "MotherShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x669D);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x76u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x66B3);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x77u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x66C2);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x76u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x66D5);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x66E5);  // LuaObject_Destruct
    push(c, game::exe::var::text::MotherShip);  // "MotherShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x66F8);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x78u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x670E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x79u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x671D);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 4) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x78u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6731);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6741);  // LuaObject_Destruct
    push(c, game::exe::var::text::Destroyer);  // "Destroyer"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6754);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x7Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x676A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6779);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 8) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x678D);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x679D);  // LuaObject_Destruct
    push(c, game::exe::var::text::Destroyer);  // "Destroyer"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x67B0);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x7Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x67C6);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Du);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x67D5);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0xC) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x67E9);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x67F9);  // LuaObject_Destruct
    push(c, game::exe::var::text::TBoat);  // "TBoat"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x680C);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6822);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6831);  // LuaObject_GetInteger
    memory<u32>(edi + 0x10) = eax;
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6845);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6855);  // LuaObject_Destruct
    push(c, game::exe::var::text::TBoat);  // "TBoat"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6868);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x687E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x81u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x688D);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x14) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x68A1);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x68B1);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallLandingShip);  // "SmallLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x68C4);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x82u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x68DA);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x83u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x68E9);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x18) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x82u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x68FD);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x690D);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallLandingShip);  // "SmallLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6920);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x84u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6936);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x85u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6945);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x1C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x84u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6959);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6969);  // LuaObject_Destruct
    push(c, game::exe::var::text::LargeLandingShip);  // "LargeLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x697C);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x86u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6992);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x69A1);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x20) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x86u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x69B5);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x69C5);  // LuaObject_Destruct
    push(c, game::exe::var::text::LargeLandingShip);  // "LargeLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x69D8);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x88u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x69EE);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x89u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x69FD);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x24) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x88u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A11);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A21);  // LuaObject_Destruct
    push(c, game::exe::var::text::CargoShip);  // "CargoShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A34);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A4A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A59);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x30) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A6D);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A7D);  // LuaObject_Destruct
    push(c, game::exe::var::text::CargoShip);  // "CargoShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6A90);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6AA6);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Du);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6AB5);  // LuaObject_GetInteger
    memory<u32>(edi + 0x34) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Cu);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6AC9);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6AD9);  // LuaObject_Destruct
    push(c, game::exe::var::text::LightCruiser);  // "LightCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6AEC);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B02);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B11);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x38) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B25);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B35);  // LuaObject_Destruct
    push(c, game::exe::var::text::LightCruiser);  // "LightCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B48);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B5E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x91u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B6D);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x3C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B81);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6B91);  // LuaObject_Destruct
    push(c, game::exe::var::text::HeavyCruiser);  // "HeavyCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6BA4);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x92u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6BBA);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x93u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6BC9);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x40) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x92u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6BDD);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6BED);  // LuaObject_Destruct
    push(c, game::exe::var::text::HeavyCruiser);  // "HeavyCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C00);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x94u);
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C16);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x95u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C25);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x44) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x94u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C39);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C49);  // LuaObject_Destruct
    push(c, game::exe::var::text::MiniSub);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C5C);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C72);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x97u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C81);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x48) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6C95);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6CA5);  // LuaObject_Destruct
    push(c, game::exe::var::text::MiniSub);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6CB8);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x98u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6CCE);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x99u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6CDD);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x4C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x98u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6CF1);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D01);  // LuaObject_Destruct
    push(c, game::exe::var::text::MiniSub);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D14);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x9Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D2A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D39);  // LuaObject_GetInteger
    memory<u32>(edi + 0x50) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Au);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D4D);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D5D);  // LuaObject_Destruct
    push(c, game::exe::var::text::MiniSub);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D70);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x9Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D86);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Du);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6D95);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x54) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6DA9);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6DB9);  // LuaObject_Destruct
    push(c, game::exe::var::text::MiniSub);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6DCC);  // LuaObject_GetByName
    push(c, 5);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x9Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6DE2);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6DF1);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x58) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E05);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E15);  // LuaObject_Destruct
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E28);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA0u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E3E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA1u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E4D);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x5C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA0u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E61);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E71);  // LuaObject_Destruct
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E84);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xA2u);
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6E9A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA3u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6EA9);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x60) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6EBD);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6ECD);  // LuaObject_Destruct
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6EE0);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA4u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6EF6);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA5u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F05);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x64) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA4u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F19);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F29);  // LuaObject_Destruct
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F3C);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F52);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA7u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F61);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x68) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F75);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F85);  // LuaObject_Destruct
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6F98);  // LuaObject_GetByName
    push(c, 5);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA8u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6FAE);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA9u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6FBD);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x6C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA8u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6FD1);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6FE1);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x6FF2);  // LuaObject_Destruct
    ebp += 1;
    if (s32(ebp) <= 1) goto at841B7D;
    push(c, game::exe::var::text::SubTorpedoDelay);  // "SubTorpedoDelay"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7014);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xAAu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x702D);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x764) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7044);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipTorpedoDelay);  // "ShipTorpedoDelay"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x705A);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xABu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x706F);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x768) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7086);  // LuaObject_Destruct
    ecx = esp + 0x338;
    memory<u8>(esp + 0xCBC) = u8(0x69u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x709A);  // LuaObject_Destruct
    ecx = esp + 0x66C;
    memory<u8>(esp + 0xCBC) = u8(0x53u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x70AE);  // LuaObject_Destruct
    ecx = esp + 0x4B4;
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x70C2);  // LuaObject_Destruct
    ecx = esp + 0x48C;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x70D6);  // LuaObject_Destruct
    ecx = esp + 0x148;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x70EA);  // LuaObject_Destruct
    ecx = esp + 0x210;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x70FE);  // LuaObject_Destruct
    ecx = esp + 0x1FC;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7112);  // LuaObject_Destruct
    ecx = esp + 0x2C0;
    memory<u8>(esp + 0xCBC) = u8(3);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7126);  // LuaObject_Destruct
    ecx = esp + 0x608;
    memory<u32>(esp + 0xCBC) = 0xFEu;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x713D);  // LuaObject_Destruct
    ecx = esp + 0x428;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7151);  // LuaObject_Destruct
    ecx = esp + 0x3C4;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7165);  // LuaObject_Destruct
    ecx = esp + 0x198;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7179);  // LuaObject_Destruct
    ecx = esp + 0x658;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x718D);  // LuaObject_Destruct
    ecx = esp + 0x238;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x71A1);  // LuaObject_Destruct
    ecx = esp + 0x34C;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x71B5);  // LuaObject_Destruct
    ecx = esp + 0x224;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x71C9);  // LuaObject_Destruct
    memory<u8>(esp + 0xCBC) = u8(0xBAu);
    ecx = esp + 0x1AC;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x71DD);  // LuaObject_Destruct
    ecx = esp + 0x4DC;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x71F1);  // LuaObject_Destruct
    ecx = esp + 0x57C;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7205);  // LuaObject_Destruct
    ecx = esp + 0x360;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7219);  // LuaObject_Destruct
    ecx = esp + 0x374;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x722D);  // LuaObject_Destruct
    ecx = esp + 0x310;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7241);  // LuaObject_Destruct
    ecx = esp + 0xB4;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7255);  // LuaObject_Destruct
    ecx = esp + 0x120;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7269);  // LuaObject_Destruct
    ecx = esp + 0x2AC;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x727D);  // LuaObject_Destruct
    ecx = esp + 0x284;
    memory<u8>(esp + 0xCBC) = u8(0x48u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7291);  // LuaObject_Destruct
    ecx = esp + 0x450;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x72A5);  // LuaObject_Destruct
    ecx = esp + 0x4A0;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x72B9);  // LuaObject_Destruct
    ecx = esp + 0x4C8;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x72CD);  // LuaObject_Destruct
    ecx = esp + 0x4F0;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x72E1);  // LuaObject_Destruct
    ecx = esp + 0x184;
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x72F5);  // LuaObject_Destruct
    ecx = esp + 0x5A4;
    memory<u8>(esp + 0xCBC) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7309);  // LuaObject_Destruct
    ecx = esp + 0x5CC;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x731D);  // LuaObject_Destruct
    ecx = esp + 0xC8;
    memory<u8>(esp + 0xCBC) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7331);  // LuaObject_Destruct
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xCBC) = u8(0);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x7345);  // LuaObject_Destruct
    ecx = esp + 0x7E8;
    memory<u32>(esp + 0xCBC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals + 0x735C);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0xCB4);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 8509F0
// to be polished: plain form, because: plain form asked for
void enter_8509F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0);
    u32 &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0);
    u32 &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0);
    u32 &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0);
    u32 &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC), &wordE0 = memory<u32>(entry - 0xE0);
    u32 &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8), &wordEC = memory<u32>(entry - 0xEC), &wordF4 = memory<u32>(entry - 0xF4);
    u32 &wordF8 = memory<u32>(entry - 0xF8), &wordFC = memory<u32>(entry - 0xFC), &word100 = memory<u32>(entry - 0x100), &word104 = memory<u32>(entry - 0x104);
    u32 &word10C = memory<u32>(entry - 0x10C), &word110 = memory<u32>(entry - 0x110), &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118);
    u32 &word11C = memory<u32>(entry - 0x11C), &word120 = memory<u32>(entry - 0x120);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Stationary_SEntityInit;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10C = ebx;
    word110 = ebp;
    word114 = esi;
    ebx = ecx;
    word118 = edi;
    wordE8 = ebx;
    enter(c, entry - 0x118, game::exe::fn::physics::wakeThing, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x2A);  // Entity_InheritRaceAndActivate_00923840
    x0 = {};
    word11C = 0x1ACu;
    memory<u32>(ebx + 0x1A0) = x0.u[0];
    enter(c, entry - 0x11C, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x3F);  // operator_new_00bf681b
    esi = eax;
    wordF8 = esi;
    edi = 0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto at850A69;
    ecx = memory<u32>(ebx + 0x178);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CED9E0));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 8);
    word11C = ecx;
    part<float>(word11C, 0) = float(fpu.pop());
    word120 = 6;
    enter(c, entry - 0x120, edx, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x6E);
    word11C = eax;
    word120 = ebx;
    ecx = esi;
    enter(c, entry - 0x120, game::exe::fn::ship::makeModel, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x77);  // UnitPartInstance_Construct
    goto at850A6B;
at850A69:
    eax = 0;
at850A6B:
    ebp = memory<u32>(ebx + 0x3C);
    memory<u32>(ebx + 0x19C) = eax;
    eax = memory<u32>(ebx + 0xC0);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at850B03;
    ecx = memory<u32>(eax + 4);
    ecx -= 1;
    if (ecx != 0) goto at850B03;
    esi = memory<u32>(eax + 8);
    word11C = game::exe::var::text::DamageLevel;  // "DamageLevel"
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::BSP_ScenePropertyBag_Contains, game::exe::fn::app::BSP_Stationary_SEntityInit + 0xB0);  // ScenePropertyBag_Contains
    if (u8(eax) == 0) goto at850AC2;
    word11C = game::exe::var::text::DamageLevel;  // "DamageLevel"
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::scenePropertyBag::find, game::exe::fn::app::BSP_Stationary_SEntityInit + 0xC0);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    if (s32(edi) <= 0) goto at850AC2;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x70);
    word11C = 1;
    ecx = ebx;
    enter(c, entry - 0x11C, edx, game::exe::fn::app::BSP_Stationary_SEntityInit + 0xD2);
at850AC2:
    ecx = memory<u32>(ebx + 0x19C);
    if (ecx == 0) goto at850AD2;
    word11C = edi;
    enter(c, entry - 0x11C, game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, game::exe::fn::app::BSP_Stationary_SEntityInit + 0xE2);  // ModelGroups_SelectVisibleGroup
at850AD2:
    esi = memory<u32>(ebx + 0x48);
    if (esi == 0) goto at850B03;
at850AE0:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word11C = 0x20u;
    ecx = esi;
    enter(c, entry - 0x11C, edx, game::exe::fn::app::BSP_Stationary_SEntityInit + 0xFB);
    if (u8(eax) == 0) goto at850AFC;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x1B4);
    word11C = edi;
    ecx = esi;
    enter(c, entry - 0x11C, edx, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x10C);
at850AFC:
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at850AE0;
at850B03:
    eax = memory<u32>(ebx + 0x19C);
    eax = memory<u32>(eax + 0x160);
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = ebx + 0x74;
    word11C = eax;
    enter(c, entry - 0x11C, edx, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x12D);
    eax = memory<u32>(ebx + 0x19C);
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x160);
    edx = memory<u32>(ecx + 0x19EC);
    eax = memory<u32>(eax + 0xC);
    word11C = edx;
    ecx = eax;
    enter(c, entry - 0x11C, game::exe::fn::ship::initModel, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x150);  // Node_PropagateRootRegistration
    if (ebp == 0) goto at850B68;
    eax = memory<u32>(ebx + 0x19C);
    ecx = memory<u32>(ebp + 0x3D0);
    eax = memory<u32>(eax + 0x160);
    edx = memory<u32>(ecx);
    esi = memory<u32>(eax + 0xC);
    eax = memory<u32>(edx + 0x40);
    enter(c, entry - 0x118, eax, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x170);
    word11C = eax;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::node::putBelow, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x178);  // Node_SetParent
at850B68:
    ecx = memory<u32>(ebx + 0x19C);
    eax = memory<u32>(ecx + 0x160);
    eax = memory<u32>(eax + 0xC);
    esi = memory<u32>(eax + 0x34);
    memory<u32>(eax + 0x48) |= 0x40000000u;
    if (esi == 0) goto at850BA3;
    goto at850B90;
at850B90:
    word11C = 0x40000000u;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::node::setFlags, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x1AC);  // Node_OrFlagsRecursive
    esi = memory<u32>(esi + 0x3C);
    if (esi != 0) goto at850B90;
at850BA3:
    ebp = wordE8;
    eax = memory<u32>(ebp + 0xC0);
    edi = 0;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = 2;
    if (zero) goto at850C8B;
    eax = memory<u32>(eax + 8);
    word11C = game::exe::var::text::XOceanReflect;  // "XOceanReflect"
    ecx = eax;
    enter(c, entry - 0x11C, game::exe::fn::scenePropertyBag::find, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x1DB);  // ScenePropertyBag_Find
    if (eax == 0) goto at850C2F;
    edx = memory<u32>(ebp + 0xC0);
    ecx = memory<u32>(edx + 8);
    word11C = game::exe::var::text::XOceanReflect;  // "XOceanReflect"
    enter(c, entry - 0x11C, game::exe::fn::scenePropertyBag::find, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x1F2);  // ScenePropertyBag_Find
    if (memory<u8>(eax + 0xC) != 0) goto at850C01;
    eax = memory<u32>(ebp + 0x19C);
    eax = memory<u32>(eax + 0x160);
    eax = memory<u32>(eax + 0xC);
    word11C = ebx;
    ecx = eax;
    enter(c, entry - 0x11C, game::exe::fn::node::clearFlags, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x20F);  // SceneNode_ClearFlagsRecursive
    goto at850C2F;
at850C01:
    ecx = memory<u32>(ebp + 0x19C);
    eax = memory<u32>(ecx + 0x160);
    eax = memory<u32>(eax + 0xC);
    esi = memory<u32>(eax + 0x34);
    memory<u32>(eax + 0x48) |= ebx;
    if (esi == edi) goto at850C2F;
    ebx = ebx;
at850C20:
    word11C = ebx;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::node::setFlags, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x238);  // Node_OrFlagsRecursive
    esi = memory<u32>(esi + 0x3C);
    if (esi != edi) goto at850C20;
at850C2F:
    edx = memory<u32>(ebp + 0xC0);
    ecx = memory<u32>(edx + 8);
    word11C = game::exe::var::text::XStaticShadowFactor;  // "XStaticShadowFactor"
    enter(c, entry - 0x11C, game::exe::fn::scenePropertyBag::find, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x252);  // ScenePropertyBag_Find
    if (eax == 0) goto at850C8B;
    eax = memory<u32>(ebp + 0xC0);
    ecx = memory<u32>(eax + 8);
    word11C = game::exe::var::text::XStaticShadowFactor;  // "XStaticShadowFactor"
    enter(c, entry - 0x11C, game::exe::fn::scenePropertyBag::find, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x269);  // ScenePropertyBag_Find
    if (memory<u32>(eax + 4) != 1) goto at850C66;
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
    goto at850C6B;
at850C66:
    x0.f[0] = float(s32(memory<u32>(eax + 0xC)));
at850C6B:
    ecx = memory<u32>(ebp + 0x19C);
    edx = ebp + 0x170;
    memory<u32>(edx) = x0.u[0];
    eax = memory<u32>(ecx + 0x160);
    eax = memory<u32>(eax + 0xC);
    ecx = eax;
    enter(c, entry - 0x118, game::exe::fn::generatedModel::registerShadowFactor, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x29B);  // GeneratedModel_RegisterShadowFactor
at850C8B:
    ecx = memory<u32>(game::exe::var::ship::initModel);
    enter(c, entry - 0x118, game::exe::fn::decalList::registerOwner, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x2A6);  // DecalList_RegisterOwner
    memory<u32>(ebp + 0x168) = eax;
    word104 = edi;
    word100 = edi;
    wordFC = edi;
    word11C = 0x1Eu;
    ecx = entry - 0x108;
    word4 = 1;
    enter(c, entry - 0x11C, game::exe::fn::ships::fn_747CC0, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x2CE);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    wordD4 = x0.u[0];
    wordD0 = x0.u[0];
    wordCC = x0.u[0];
    wordC8 = x0.u[0];
    wordA4 = x0.u[0];
    wordB4 = x0.u[0];
    wordC4 = x0.u[0];
    x0 = {};
    wordA8 = x0.u[0];
    wordAC = x0.u[0];
    wordB0 = x0.u[0];
    wordB8 = x0.u[0];
    wordBC = x0.u[0];
    wordC0 = x0.u[0];
    word98 = x0.u[0];
    word9C = x0.u[0];
    wordA0 = x0.u[0];
    word8C = x0.u[0];
    word90 = x0.u[0];
    word94 = x0.u[0];
    word80 = x0.u[0];
    word84 = x0.u[0];
    word88 = x0.u[0];
    word78 = x0.u[0];
    word74 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3804); x0 = {}; x0.u[0] = bits; }
    word60 = edi;
    word5C = edi;
    word58 = edi;
    part<u8>(wordD8, 0) = u8(0);
    word7C = edi;
    word70 = x0.u[0];
    word6C = x0.u[0];
    word64 = edi;
    word68 = edi;
    eax = memory<u32>(ebp + 0x19C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at8511E6;
    eax = memory<u32>(eax + 0x160);
    if (eax == edi) goto at8511E6;
    edi = memory<u32>(eax + 0x50);
    { const u32 left = edi, right = memory<u32>(eax + 0x54), result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax + 0x4C;
    if (carry || zero) goto at850DF0;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x400);  // LIBCRT_unmatched_00bf6713
at850DF0:
    ebx = esi;
    wordF8 = ebx;
    wordF4 = edi;
    ebx = ebx;
at850E00:
    ecx = ebp;
    enter(c, entry - 0x118, game::exe::fn::other::BSP_Stationary_GetPartScene_0084efe0, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x417);  // Stationary_GetPartScene_0084efe0
    esi = eax;
    edi = memory<u32>(esi + 0x54);
    esi += 0x4Cu;
    if (memory<u32>(esi + 4) <= edi) goto at850E19;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x429);  // LIBCRT_unmatched_00bf6713
at850E19:
    { const u32 result = u32(ebx); zero = result == 0; }
    x0 = {};
    if (zero) goto at850E24;
    if (ebx == esi) goto at850E2C;
at850E24:
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x439);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at850E2C:
    esi = wordF4;
    if (esi == edi) goto at851192;
    if (ebx != 0) goto at850E44;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x451);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at850E44:
    if (esi < memory<u32>(ebx + 8)) goto at850E51;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x45E);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at850E51:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    edx = wordF4;
    ebp = memory<u32>(edx);
    ebx = 0;
    eax = entry - 0x54;
    word11C = eax;
    ecx = entry - 0x108;
    word44 = 4;
    word54 = x0.u[0];
    word50 = x0.u[0];
    word4C = ebx;
    word48 = ebx;
    word40 = ebx;
    word1C = x1.u[0];
    word2C = x1.u[0];
    word3C = x1.u[0];
    word20 = x0.u[0];
    word24 = x0.u[0];
    word28 = x0.u[0];
    word30 = x0.u[0];
    word34 = x0.u[0];
    word38 = x0.u[0];
    word10 = x0.u[0];
    word14 = x0.u[0];
    word18 = x0.u[0];
    enter(c, entry - 0x11C, game::exe::fn::other::BSP_DynShapeDescVector48_PushBack, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x520);  // DynShapeDescVector48_PushBack
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850F25;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x531);  // LIBCRT_unmatched_00bf6713
    eax = word100;
at850F25:
    ecx = entry - 0x108;
    edi = ecx;
    ecx = esi - 0x48;
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordEC = esi;
    if (!carry && !zero) goto at850F3C;
    if (ecx >= word104) goto at850F41;
at850F3C:
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x551);  // LIBCRT_unmatched_00bf6713
at850F41:
    esi += u32(-72);
    if (esi < memory<u32>(edi + 8)) goto at850F4E;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x55E);  // LIBCRT_unmatched_00bf6713
at850F4E:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 4) = x0.u[0];
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850F70;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x57C);  // LIBCRT_unmatched_00bf6713
    eax = word100;
at850F70:
    ecx = entry - 0x108;
    edi = ecx;
    ecx = esi - 0x48;
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordEC = esi;
    if (!carry && !zero) goto at850F87;
    if (ecx >= word104) goto at850F8C;
at850F87:
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x59C);  // LIBCRT_unmatched_00bf6713
at850F8C:
    esi += u32(-72);
    if (esi < memory<u32>(edi + 8)) goto at850F99;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x5A9);  // LIBCRT_unmatched_00bf6713
at850F99:
    ecx = ebp + 0xC;
    memory<u32>(esi + 0x14) = ecx;
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850FB4;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x5C0);  // LIBCRT_unmatched_00bf6713
    eax = word100;
at850FB4:
    ecx = entry - 0x108;
    edi = ecx;
    ecx = esi - 0x48;
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordEC = esi;
    if (!carry && !zero) goto at850FCB;
    if (ecx >= word104) goto at850FD0;
at850FCB:
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x5E0);  // LIBCRT_unmatched_00bf6713
at850FD0:
    esi += u32(-72);
    if (esi < memory<u32>(edi + 8)) goto at850FDD;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x5ED);  // LIBCRT_unmatched_00bf6713
at850FDD:
    memory<u32>(esi + 8) = 1;
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850FF9;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x605);  // LIBCRT_unmatched_00bf6713
    eax = word100;
at850FF9:
    ecx = entry - 0x108;
    edi = ecx;
    ecx = esi - 0x48;
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordEC = esi;
    if (!carry && !zero) goto at851010;
    if (ecx >= word104) goto at851015;
at851010:
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x625);  // LIBCRT_unmatched_00bf6713
at851015:
    esi += u32(-72);
    if (esi < memory<u32>(edi + 8)) goto at851022;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x632);  // LIBCRT_unmatched_00bf6713
at851022:
    memory<u32>(esi + 0xC) = 0xDu;
    { const u32 bits = memory<u32>(ebp + 0x14); x0 = {}; x0.u[0] = bits; }
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordE4 = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x18); x0 = {}; x0.u[0] = bits; }
    wordE0 = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x1C); x0 = {}; x0.u[0] = bits; }
    wordDC = x0.u[0];
    esi = eax;
    if (carry || zero) goto at85105F;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x66B);  // LIBCRT_unmatched_00bf6713
    eax = word100;
at85105F:
    ecx = entry - 0x108;
    edi = ecx;
    ecx = esi - 0x48;
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordEC = esi;
    if (!carry && !zero) goto at851076;
    if (ecx >= word104) goto at85107B;
at851076:
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x68B);  // LIBCRT_unmatched_00bf6713
at85107B:
    esi += u32(-72);
    if (esi < memory<u32>(edi + 8)) goto at851088;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x698);  // LIBCRT_unmatched_00bf6713
at851088:
    edx = wordE4;
    eax = wordE0;
    ecx = wordDC;
    memory<u32>(esi + 0x3C) = edx;
    memory<u32>(esi + 0x40) = eax;
    memory<u32>(esi + 0x44) = ecx;
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at8510B2;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x6BE);  // LIBCRT_unmatched_00bf6713
    eax = word100;
at8510B2:
    ecx = entry - 0x108;
    edi = ecx;
    ecx = esi - 0x48;
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordEC = esi;
    if (!carry && !zero) goto at8510C9;
    if (ecx >= word104) goto at8510CE;
at8510C9:
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x6DE);  // LIBCRT_unmatched_00bf6713
at8510CE:
    ebp = esi - 0x48;
    if (ebp < memory<u32>(edi + 8)) goto at8510DB;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x6EB);  // LIBCRT_unmatched_00bf6713
at8510DB:
    eax = word58;
    if (word5C != eax) goto at85114F;
    eax = eax + eax + 2;
    edx = eax * 4;
    word11C = edx;
    word58 = eax;
    enter(c, entry - 0x11C, game::exe::fn::memory::takeBytes, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x713);  // operator_new
    esi = eax;
    eax = 0;
    if (word5C <= ebx) goto at851134;
    ecx = esi;
at851115:
    if (ecx == ebx) goto at851125;
    edx = word60;
    edx = memory<u32>(edx + eax * 4);
    memory<u32>(ecx) = edx;
at851125:
    eax += 1;
    ecx += 4;
    if (eax < word5C) goto at851115;
at851134:
    eax = word60;
    if (eax == ebx) goto at851148;
    word11C = eax;
    enter(c, entry - 0x11C, game::exe::fn::crt::free, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x755);  // _free_00bf6989
at851148:
    word60 = esi;
at85114F:
    eax = word60;
    ecx = word5C;
    eax = eax + ecx * 4;
    if (eax == ebx) goto at851166;
    memory<u32>(eax) = ebp;
at851166:
    edx = wordF8;
    eax = wordF4;
    word5C += 1;
    if (eax < memory<u32>(edx + 8)) goto at851180;
    enter(c, entry - 0x118, game::exe::fn::crt::invalidParameter, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x790);  // LIBCRT_unmatched_00bf6713
at851180:
    wordF4 += 8;
    ebp = wordE8;
    ebx = wordF8;
    goto at850E00;
at851192:
    if (word5C == 0) goto at8511E6;
    if (memory<u8>(ebp + 0xC8) != 0) goto at8511AC;
    ecx = ebp;
    enter(c, entry - 0x118, game::exe::fn::entity::refreshWorld, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x7BC);  // EntityPose_RefreshWorld
at8511AC:
    eax = ebp + 0xCC;
    word11C = eax;
    ecx = entry - 0xC4;
    enter(c, entry - 0x11C, game::exe::fn::planes::makePhysicsPose, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x7CC);
    ecx = memory<u32>(game::exe::var::theGame);
    word7C |= 1;
    edx = entry - 0xD8;
    word64 = ebp;
    ecx = memory<u32>(ecx + 0x18);
    word11C = edx;
    enter(c, entry - 0x11C, game::exe::fn::other::Dyn_World_CreateBody, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x7EE);  // Dyn_World_CreateBody
    memory<u32>(ebp + 0x1A8) = eax;
    goto at8511F0;
at8511E6:
    memory<u32>(ebp + 0x1A8) = 0;
at8511F0:
    eax = word60;
    { const u32 result = u32(eax); zero = result == 0; }
    edi = word118;
    esi = word114;
    ebp = word110;
    ebx = word10C;
    if (zero) goto at851208;
    word10C = eax;
    enter(c, entry - 0x10C, game::exe::fn::crt::free, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x815);  // _free_00bf6989
at851208:
    eax = word104;
    if (eax == 0) goto at851219;
    word10C = eax;
    enter(c, entry - 0x10C, game::exe::fn::ship::deleteSlot, game::exe::fn::app::BSP_Stationary_SEntityInit + 0x826);  // _free
at851219:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals), "auto_script", "GameSettings_LoadFromLuaGlobals", enter_83B5E0},
    {s32(game::exe::fn::app::BSP_Stationary_SEntityInit), "auto_script", "Stationary_SEntityInit", enter_8509F0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0083B5E0 = &::game::xscript83b5e0l::enter_83B5E0; extern "C" void k3_0083B5E0(x32::Cpu& c) { k3a_0083B5E0(c); }   // K3 direct target (batch 6: adapter of this module)
