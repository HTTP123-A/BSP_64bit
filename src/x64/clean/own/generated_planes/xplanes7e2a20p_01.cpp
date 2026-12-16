// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// enter_7E2A20 is cut into 9 parts that compile side by side (tools/build/split_generated.py): enter_7E2A20_part2, enter_7E2A20_part3, enter_7E2A20_part4, enter_7E2A20_part5, enter_7E2A20_part6, enter_7E2A20_part7, enter_7E2A20_part8, enter_7E2A20_part9
void enter_7E2A20_part2(Cpu& c);
void enter_7E2A20_part3(Cpu& c);
void enter_7E2A20_part4(Cpu& c);
void enter_7E2A20_part5(Cpu& c);
void enter_7E2A20_part6(Cpu& c);
void enter_7E2A20_part7(Cpu& c);
void enter_7E2A20_part8(Cpu& c);
void enter_7E2A20_part9(Cpu& c);
namespace {
// 7E2A20
// to be polished: plain form, because: plain form asked for
void enter_7E2A20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_GameTuning_LoadFromPlaneGlobals);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    eax = 0x19C4u;
    memory<u32>(x32::g_fs) = esp;
    esp -= eax;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebp = ecx;
    push(c, edi);
    memory<u32>(esp + 0x2AC) = ebp;
    memory<u32>(ebp) = game::exe::var::rdata::rdata_D08628;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x1A08);
    eax = memory<u32>(ecx + 4);
    esi = 0;
    push(c, eax);
    ecx = esp + 0x10C;
    memory<u32>(esp + 0x19E0) = esi;
    enter(c, esp, game::exe::fn::luaScriptOverrideList::construct, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x57);  // LuaScriptOverrideList_Construct
    ecx = esp + 0x150C;
    memory<u8>(esp + 0x19DC) = u8(1);
    enter(c, esp, game::exe::fn::mission::constructScripts, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B);  // LuaStateOwner_Construct
    push(c, 0x41u);
    ecx = esp + 0x1510;
    memory<u8>(esp + 0x19E0) = u8(2);
    enter(c, esp, game::exe::fn::mission::openScripts, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x81);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = esi;
    memory<u32>(esp + 0x30) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x96);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == esi) goto at7E2AD4;
    edx = memory<u32>(esp + 0x24);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Scripts_global_luaMW_init_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB1);  // _memcpy
    esp += 0xCu;
at7E2AD4:
    push(c, esi);
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x1514;
    memory<u8>(esp + 0x19E4) = u8(3);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xCE);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x19DC) = u8(2);
    if (zero) goto at7E2B15;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xEE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF5);  // SizedStoragePool_ReturnBlock
at7E2B15:
    push(c, 1);
    push(c, 0x23u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = esi;
    memory<u32>(esp + 0x30) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x10A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == esi) goto at7E2B48;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_datatables_PlaneGlobals_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x125);  // _memcpy
    esp += 0xCu;
at7E2B48:
    push(c, esi);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x1514;
    memory<u8>(esp + 0x19E4) = u8(4);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x142);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x19DC) = u8(2);
    if (zero) goto at7E2B89;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x162);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x169);  // SizedStoragePool_ReturnBlock
at7E2B89:
    eax = esp + 0x10C0;
    push(c, eax);
    ecx = esp + 0x1510;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x17D);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::PlaneGlobals);  // "PlaneGlobals"
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(5);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x199);  // LuaObject_GetByName
    ecx = esp + 0x10C0;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1AD);  // LuaObject_Destruct
    push(c, game::exe::var::text::CloseToCameraDist);  // "CloseToCameraDist"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1C3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(8);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D2);  // LuaObject_GetNumber
    memory<float>(ebp + 4) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E6);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveDetailLODError);  // "MoveDetailLODError"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1FC);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(9);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x20B);  // LuaObject_GetNumber
    memory<float>(ebp + 8) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x21F);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveDetailRadius);  // "MoveDetailRadius"
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x235);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x244);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x258);  // LuaObject_Destruct
    push(c, game::exe::var::text::Pilot);  // "Pilot"
    edx = esp + 0xA8;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x271);  // LuaObject_GetByName
    ecx = esp + 0x10;
    memory<u8>(esp + 0x19DC) = u8(0xBu);
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x282);  // LuaObject_Construct
    push(c, game::exe::var::text::Dynamics);  // "Dynamics"
    eax = esp + 0x28;
    ebx = 0xCu;
    push(c, eax);
    ecx = esp + 0x98;
    memory<u8>(esp + 0x19E4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A4);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xDu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B6);  // LuaObject_Assign
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C6);  // LuaObject_Destruct
    push(c, game::exe::var::text::Ceiling);  // "Ceiling"
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEu);
    esi = ebp + 0x210;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2EE);  // LuaObject_GetNumber
    memory<float>(esi) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x300);  // LuaObject_Destruct
    push(c, game::exe::var::text::CeilingForce);  // "CeilingForce"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x313);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x322);  // LuaObject_GetNumber
    memory<float>(ebp + 0x214) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x338);  // LuaObject_Destruct
    push(c, game::exe::var::text::RotationLimit);  // "RotationLimit"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x34B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x10u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x35A);  // LuaObject_GetInteger
    ecx = esp + 0x24;
    memory<u32>(ebp + 0x218) = eax;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x370);  // LuaObject_Destruct
    push(c, game::exe::var::text::DragFuncPower);  // "DragFuncPower"
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x383);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x11u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x392);  // LuaObject_GetNumber
    memory<float>(ebp + 0x228) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A8);  // LuaObject_Destruct
    push(c, game::exe::var::text::WheelFriction);  // "WheelFriction"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3BB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x12u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3CA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x290) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E0);  // LuaObject_Destruct
    push(c, game::exe::var::text::WheelFrictionSpeed);  // "WheelFrictionSpeed"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F3);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x13u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x409);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x14u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x418);  // LuaObject_GetNumber
    ecx = esp + 0x24;
    memory<float>(ebp + 0x294) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(0x13u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x42F);  // LuaObject_Destruct
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x43F);  // LuaObject_Destruct
    push(c, game::exe::var::text::WheelFrictionSpeed);  // "WheelFrictionSpeed"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x452);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x15u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x468);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x16u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x477);  // LuaObject_GetNumber
    memory<float>(ebp + 0x298) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x15u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x48E);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x49E);  // LuaObject_Destruct
    push(c, game::exe::var::text::WheelFrictionAccel);  // "WheelFrictionAccel"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B1);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x17u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C7);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x18u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x29C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x17u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4ED);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4FD);  // LuaObject_Destruct
    push(c, game::exe::var::text::WheelFrictionAccel);  // "WheelFrictionAccel"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x510);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x19u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x526);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x535);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2A0) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x19u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x54C);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x55C);  // LuaObject_Destruct
    push(c, game::exe::var::text::RunwaySmoothStrength);  // "RunwaySmoothStrength"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x56F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x57E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2A4) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x594);  // LuaObject_Destruct
    push(c, game::exe::var::text::RunwayYawTurnSpdLimit);  // "RunwayYawTurnSpdLimit"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A7);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5BD);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5CC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2A8) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5E3);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5F3);  // LuaObject_Destruct
    push(c, game::exe::var::text::RunwayYawTurnSpdLimit);  // "RunwayYawTurnSpdLimit"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x606);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x61C);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x62B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2AC) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x642);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x652);  // LuaObject_Destruct
    push(c, game::exe::var::text::RunwayYawTurnSpdMul);  // "RunwayYawTurnSpdMul"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x665);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x20u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x674);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2B0) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x68A);  // LuaObject_Destruct
    push(c, game::exe::var::text::DeadMeat);  // "DeadMeat"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x69D);  // LuaObject_GetByName
    push(c, game::exe::var::text::RotationMin);  // "RotationMin"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x19E4) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6B8);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x22u);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6C7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x250) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6DE);  // LuaObject_Destruct
    push(c, game::exe::var::text::RotationMin);  // "RotationMin"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6F1);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x23u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x700);  // LuaObject_GetNumber
    memory<float>(ebp + 0x254) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x717);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollMul);  // "RollMul"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x72A);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x24u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x739);  // LuaObject_GetNumber
    memory<float>(ebp + 0x260) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x750);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollMulTime);  // "RollMulTime"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x763);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x25u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x772);  // LuaObject_GetNumber
    memory<float>(ebp + 0x25C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x789);  // LuaObject_Destruct
    push(c, game::exe::var::text::LostDragTime);  // "LostDragTime"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x79C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x26u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7AB);  // LuaObject_GetNumber
    memory<float>(ebp + 0x264) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C2);  // LuaObject_Destruct
    push(c, game::exe::var::text::ExtraGravityMul);  // "ExtraGravityMul"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x27u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x268) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7FB);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpinStallMul);  // "SpinStallMul"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x80E);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x28u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x81D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x26C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x834);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpinStallMulTime);  // "SpinStallMulTime"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x847);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x29u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x856);  // LuaObject_GetNumber
    memory<float>(ebp + 0x270) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x86D);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpinStallMulOnPitch);  // "SpinStallMulOnPitch"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x880);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x88F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x274) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8A6);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpinStallMulOffPitch);  // "SpinStallMulOffPitch"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8B9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8C8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x278) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8DF);  // LuaObject_Destruct
    push(c, game::exe::var::text::StallMul);  // "StallMul"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8F2);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x901);  // LuaObject_GetNumber
    memory<float>(ebp + 0x27C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x918);  // LuaObject_Destruct
    push(c, game::exe::var::text::StallMulTime);  // "StallMulTime"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x92B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x93A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x280) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x951);  // LuaObject_Destruct
    push(c, game::exe::var::text::StallMulOnPitch);  // "StallMulOnPitch"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x964);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x973);  // LuaObject_GetNumber
    memory<float>(ebp + 0x284) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x98A);  // LuaObject_Destruct
    push(c, game::exe::var::text::StallMulOffPitch);  // "StallMulOffPitch"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x99D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x9AC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x288) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x9C3);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpinRollSpd);  // "SpinRollSpd"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x9D6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x30u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x9E5);  // LuaObject_GetNumber
    memory<float>(ebp + 0x258) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x9FC);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA0C);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxDragSpdMul);  // "MaxDragSpdMul"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA1F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x31u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA2E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x310) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA44);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinDragSpdMul);  // "MinDragSpdMul"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA57);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x32u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA66);  // LuaObject_GetNumber
    memory<float>(ebp + 0x314) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA7C);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxDragPitch);  // "MaxDragPitch"
    eax = esp + 0x55C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xA92);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x33u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xAA1);  // LuaObject_GetNumber
    memory<float>(ebp + 0x318) = float(fpu.pop());
    ecx = esp + 0x558;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xABA);  // LuaObject_Destruct
    push(c, game::exe::var::text::AccelCheatMul);  // "AccelCheatMul"
    ecx = esp + 0xAFC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xAD0);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x34u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xADF);  // LuaObject_GetNumber
    memory<float>(ebp + 0x31C) = float(fpu.pop());
    ecx = esp + 0xAF8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xAF8);  // LuaObject_Destruct
    push(c, game::exe::var::text::AccelCheatMulMul);  // "AccelCheatMulMul"
    edx = esp + 0x994;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB0E);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x35u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB1D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x320) = float(fpu.pop());
    ecx = esp + 0x990;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB36);  // LuaObject_Destruct
    push(c, game::exe::var::text::AccelCheatFallMul);  // "AccelCheatFallMul"
    eax = esp + 0x288;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB4C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB5B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x324) = float(fpu.pop());
    ecx = esp + 0x284;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB74);  // LuaObject_Destruct
    push(c, game::exe::var::text::AccelCheatFallPitchRange);  // "AccelCheatFallPitchRange"
    ecx = esp + 0x134;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xB8A);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x288;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x37u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xBA3);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x38u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xBB2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x328) = float(fpu.pop());
    ecx = esp + 0x284;
    memory<u8>(esp + 0x19DC) = u8(0x37u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xBCC);  // LuaObject_Destruct
    ecx = esp + 0x130;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xBDF);  // LuaObject_Destruct
    push(c, game::exe::var::text::AccelCheatFallPitchRange);  // "AccelCheatFallPitchRange"
    eax = esp + 0x2C8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xBF5);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x134;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x39u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xC0E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xC1D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x32C) = float(fpu.pop());
    ecx = esp + 0x130;
    memory<u8>(esp + 0x19DC) = u8(0x39u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xC37);  // LuaObject_Destruct
    ecx = esp + 0x2C4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xC4A);  // LuaObject_Destruct
    push(c, game::exe::var::text::Water);  // "Water"
    edx = esp + 0x3C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xC5D);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    push(c, game::exe::var::text::MaxVSpd);  // "MaxVSpd"
    eax = esp + 0x2F0;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xC7B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xC8A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2B4) = float(fpu.pop());
    ecx = esp + 0x2EC;
    enter_7E2A20_part2(c);
    enter_7E2A20_part3(c);
    enter_7E2A20_part4(c);
    enter_7E2A20_part5(c);
    enter_7E2A20_part6(c);
    enter_7E2A20_part7(c);
    enter_7E2A20_part8(c);
    enter_7E2A20_part9(c);
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals), "auto_planes", "GameTuning_LoadFromPlaneGlobals", enter_7E2A20},
};
const bool installed = install(rows);
}  // namespace
}
