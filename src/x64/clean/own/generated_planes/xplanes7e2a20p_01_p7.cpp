// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 7 of enter_7E2A20 (tools/build/split_generated.py): runs after part 6
void enter_7E2A20_part7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    eax = esp + 0x890;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5316);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5325);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5F8) = float(fpu.pop());
    ecx = esp + 0x88C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x533F);  // LuaObject_Destruct
    push(c, game::exe::var::text::WeightInc);  // "WeightInc"
    ecx = esp + 0x8B8;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5355);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5364);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5FC) = float(fpu.pop());
    ecx = esp + 0x8B4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x537E);  // LuaObject_Destruct
    push(c, game::exe::var::text::WeightDec);  // "WeightDec"
    edx = esp + 0x210;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5394);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x53A3);  // LuaObject_GetNumber
    memory<float>(ebp + 0x600) = float(fpu.pop());
    ecx = esp + 0x20C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x53BD);  // LuaObject_Destruct
    push(c, game::exe::var::text::AvoidTime);  // "AvoidTime"
    eax = esp + 0x24C;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x53D3);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x210;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x60u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x53EC);  // LuaObject_GetByIndex
    memory<u8>(esp + 0x19DC) = u8(0x61u);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x53FB);  // LuaObject_GetNumber
    memory<float>(ebp + 0x604) = float(fpu.pop());
    ecx = esp + 0x20C;
    memory<u8>(esp + 0x19DC) = u8(0x60u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5415);  // LuaObject_Destruct
    ecx = esp + 0x248;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5429);  // LuaObject_Destruct
    push(c, game::exe::var::text::AvoidTime);  // "AvoidTime"
    edx = esp + 0x274;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x543F);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x24C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x62u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5458);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x63u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5467);  // LuaObject_GetNumber
    memory<float>(ebp + 0x608) = float(fpu.pop());
    ecx = esp + 0x248;
    memory<u8>(esp + 0x19DC) = u8(0x62u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5481);  // LuaObject_Destruct
    ecx = esp + 0x270;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5495);  // LuaObject_Destruct
    push(c, game::exe::var::text::WaitTime);  // "WaitTime"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x54AB);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x64u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x54C4);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x65u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x54D3);  // LuaObject_GetNumber
    memory<float>(ebp + 0x60C) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0x19DC) = u8(0x64u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x54ED);  // LuaObject_Destruct
    ecx = esp + 0x298;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5501);  // LuaObject_Destruct
    push(c, game::exe::var::text::WaitTime);  // "WaitTime"
    edx = esp + 0x980;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5517);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x29C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5530);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x67u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x553F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x610) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0x19DC) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5559);  // LuaObject_Destruct
    ecx = esp + 0x97C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x556D);  // LuaObject_Destruct
    push(c, game::exe::var::text::BomberVSGunfire);  // "BomberVSGunfire"
    edx = esp + 0x9A8;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5583);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x68u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5592);  // LuaObject_GetNumber
    memory<float>(ebp + 0x614) = float(fpu.pop());
    ecx = esp + 0x9A4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x55AC);  // LuaObject_Destruct
    push(c, game::exe::var::text::Vehicle);  // "Vehicle"
    eax = esp + 0x9D0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x55C2);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x19E0) = u8(0x69u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x55D4);  // LuaObject_Assign
    ecx = esp + 0x9CC;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x55E8);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxWeight);  // "MaxWeight"
    ecx = esp + 0x9F8;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x55FE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x560D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x618) = float(fpu.pop());
    ecx = esp + 0x9F4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5627);  // LuaObject_Destruct
    push(c, game::exe::var::text::WeightInc);  // "WeightInc"
    edx = esp + 0xA20;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x563D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x564C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x61C) = float(fpu.pop());
    ecx = esp + 0xA1C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5666);  // LuaObject_Destruct
    push(c, game::exe::var::text::WeightDec);  // "WeightDec"
    eax = esp + 0xA48;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x567C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x568B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x620) = float(fpu.pop());
    ecx = esp + 0xA44;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x56A5);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinCollTime);  // "MinCollTime"
    ecx = esp + 0xA70;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x56BB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x56CA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x624) = float(fpu.pop());
    ecx = esp + 0xA6C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x56E4);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinPlaneSpd);  // "MinPlaneSpd"
    edx = esp + 0xA98;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x56FA);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x6Eu);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5709);  // LuaObject_GetNumber
    memory<float>(ebp + 0x62C) = float(fpu.pop());
    ecx = esp + 0xA94;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5723);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxDistMultiplier);  // "MaxDistMultiplier"
    eax = esp + 0xAC0;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5739);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5748);  // LuaObject_GetNumber
    memory<float>(ebp + 0x634) = float(fpu.pop());
    ecx = esp + 0xABC;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5762);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinDistMultiplier);  // "MinDistMultiplier"
    ecx = esp + 0xAE8;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5778);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x70u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5787);  // LuaObject_GetNumber
    memory<float>(ebp + 0x638) = float(fpu.pop());
    ecx = esp + 0xAE4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x57A1);  // LuaObject_Destruct
    push(c, game::exe::var::text::AvoidSpdMul);  // "AvoidSpdMul"
    edx = esp + 0xB10;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x57B7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x71u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x57C6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x628) = float(fpu.pop());
    ecx = esp + 0xB0C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x57E0);  // LuaObject_Destruct
    push(c, game::exe::var::text::UseRollStrength);  // "UseRollStrength"
    eax = esp + 0xB38;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x57F6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x72u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5805);  // LuaObject_GetNumber
    memory<float>(ebp + 0x630) = float(fpu.pop());
    ecx = esp + 0xB34;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x581F);  // LuaObject_Destruct
    push(c, game::exe::var::text::BomberVSSmallPlane);  // "BomberVSSmallPlane"
    ecx = esp + 0xB60;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5835);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x73u);
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5844);  // LuaObject_GetBoolean
    ecx = esp + 0xB5C;
    memory<u8>(ebp + 0x63C) = u8(u8(eax));
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x585E);  // LuaObject_Destruct
    ecx = esp + 0x38;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x586E);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveTo);  // "MoveTo"
    edx = esp + 0xB88;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5887);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x174u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x589C);  // LuaObject_Assign
    ecx = esp + 0xB84;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x58AF);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneTravelAlt);  // "SmallPlaneTravelAlt"
    eax = esp + 0xBB0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x58C5);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x175u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x58D7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x35C) = float(fpu.pop());
    ecx = esp + 0xBAC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x58F0);  // LuaObject_Destruct
    push(c, game::exe::var::text::LargePlaneTravelAlt);  // "LargePlaneTravelAlt"
    ecx = esp + 0xBD8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5906);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x176u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5918);  // LuaObject_GetNumber
    memory<float>(ebp + 0x360) = float(fpu.pop());
    ecx = esp + 0xBD4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5931);  // LuaObject_Destruct
    push(c, game::exe::var::text::TravelAltRandom);  // "TravelAltRandom"
    edx = esp + 0x238;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5947);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x177u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5959);  // LuaObject_GetNumber
    memory<float>(ebp + 0x364) = float(fpu.pop());
    ecx = esp + 0x234;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5972);  // LuaObject_Destruct
    push(c, game::exe::var::text::FollowDist);  // "FollowDist"
    eax = esp + 0x15C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5988);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x238;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x178u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x59A4);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x79u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x59B3);  // LuaObject_GetNumber
    memory<float>(ebp + 0x368) = float(fpu.pop());
    ecx = esp + 0x234;
    memory<u8>(esp + 0x19DC) = u8(0x78u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x59CD);  // LuaObject_Destruct
    ecx = esp + 0x158;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x59E0);  // LuaObject_Destruct
    push(c, game::exe::var::text::FollowDist);  // "FollowDist"
    edx = esp + 0xC50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x59F6);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x15C;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x17Au;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A12);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x7Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A21);  // LuaObject_GetNumber
    memory<float>(ebp + 0x36C) = float(fpu.pop());
    ecx = esp + 0x158;
    memory<u8>(esp + 0x19DC) = u8(0x7Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A3B);  // LuaObject_Destruct
    ecx = esp + 0xC4C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A4E);  // LuaObject_Destruct
    push(c, game::exe::var::text::ClosingDist);  // "ClosingDist"
    edx = esp + 0xC78;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A64);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Cu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A76);  // LuaObject_GetNumber
    memory<float>(ebp + 0x370) = float(fpu.pop());
    ecx = esp + 0xC74;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5A8F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CircleAltDiff);  // "CircleAltDiff"
    eax = esp + 0xCA0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5AA5);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5AB7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x378) = float(fpu.pop());
    ecx = esp + 0xC9C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5AD0);  // LuaObject_Destruct
    push(c, game::exe::var::text::SwitchNextPointTime);  // "SwitchNextPointTime"
    ecx = esp + 0xCC8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5AE6);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Eu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5AF8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x374) = float(fpu.pop());
    ecx = esp + 0xCC4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5B11);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    edx = esp + 0xCF0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5B27);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Fu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5B39);  // LuaObject_GetNumber
    memory<float>(ebp + 0x37C) = float(fpu.pop());
    ecx = esp + 0xCEC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5B52);  // LuaObject_Destruct
    push(c, game::exe::var::text::Follow);  // "Follow"
    eax = esp + 0xD18;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5B6B);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x180u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5B80);  // LuaObject_Assign
    ecx = esp + 0xD14;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5B93);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneDisplacement);  // "SmallPlaneDisplacement"
    ecx = esp + 0xD40;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5BA9);  // LuaObject_GetByName
    edx = esp + 0x24;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E0) = 0x181u;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_GetVector3, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5BC0);  // LuaObject_GetVector3
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0x3D0) = float(fpu.pop());
    ecx = esp + 0xD3C;
    fpu.push(memory<float>(eax + 4));
    memory<u32>(esp + 0x19DC) = ebx;
    memory<float>(ebp + 0x3D4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x3D8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5BED);  // LuaObject_Destruct
    push(c, game::exe::var::text::BomberDisplacement);  // "BomberDisplacement"
    eax = esp + 0xD68;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5C03);  // LuaObject_GetByName
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E0) = 0x182u;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_GetVector3, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5C1A);  // LuaObject_GetVector3
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0x3DC) = float(fpu.pop());
    ecx = esp + 0xD64;
    fpu.push(memory<float>(eax + 4));
    memory<u32>(esp + 0x19DC) = ebx;
    memory<float>(ebp + 0x3E0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x3E4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5C47);  // LuaObject_Destruct
    push(c, game::exe::var::text::SymmetricalPosition);  // "SymmetricalPosition"
    edx = esp + 0xD90;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5C5D);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x183u;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5C6F);  // LuaObject_GetBoolean
    ecx = esp + 0xD8C;
    memory<u8>(ebp + 0x3E8) = u8(u8(eax));
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5C88);  // LuaObject_Destruct
    push(c, game::exe::var::text::SymmetricalAltitude);  // "SymmetricalAltitude"
    eax = esp + 0xDB8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5C9E);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x184u;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5CB0);  // LuaObject_GetBoolean
    ecx = esp + 0xDB4;
    memory<u8>(ebp + 0x3E9) = u8(u8(eax));
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5CC9);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneTurnMul);  // "SmallPlaneTurnMul"
    ecx = esp + 0xDE0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5CDF);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x185u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5CF1);  // LuaObject_GetNumber
    memory<float>(ebp + 0x38C) = float(fpu.pop());
    ecx = esp + 0xDDC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5D0A);  // LuaObject_Destruct
    push(c, game::exe::var::text::LargePlaneTurnMul);  // "LargePlaneTurnMul"
    edx = esp + 0xE08;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5D20);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x186u;
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5D32);  // LuaObject_GetNumber
    memory<float>(ebp + 0x390) = float(fpu.pop());
    ecx = esp + 0xE04;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5D4B);  // LuaObject_Destruct
    push(c, game::exe::var::text::GoodPositionDist);  // "GoodPositionDist"
    eax = esp + 0xE30;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5D61);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x187u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5D73);  // LuaObject_GetNumber
    memory<float>(ebp + 0x398) = float(fpu.pop());
    ecx = esp + 0xE2C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5D8C);  // LuaObject_Destruct
    push(c, game::exe::var::text::GoodPositionDir);  // "GoodPositionDir"
    ecx = esp + 0xE58;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5DA2);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x188u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5DB4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x394) = float(fpu.pop());
    ecx = esp + 0xE54;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5DCD);  // LuaObject_Destruct
    push(c, game::exe::var::text::GoodPositionSpdTreshold);  // "GoodPositionSpdTreshold"
    edx = esp + 0xE80;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5DE3);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x189u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5DF5);  // LuaObject_GetNumber
    memory<float>(ebp + 0x39C) = float(fpu.pop());
    ecx = esp + 0xE7C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5E0E);  // LuaObject_Destruct
    push(c, game::exe::var::text::GoodPositionSpdDiff);  // "GoodPositionSpdDiff"
    eax = esp + 0xEA8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5E24);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Au;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5E36);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3A0) = float(fpu.pop());
    ecx = esp + 0xEA4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5E4F);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxFollowSpdTargetDir);  // "MaxFollowSpdTargetDir"
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5E65);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Bu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5E77);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7E88AE;
    x0 = {};
     fpu.drop();
    goto at7E88E0;
at7E88AE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x24))) goto at7E88C9;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A264); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at7E88E0;
at7E88C9:
    fpu[0] = std::acos(fpu[0]);  // acos
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x24) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at7E88E0:
    ecx = esp + 0x7C;
    memory<u32>(ebp + 0x3A4) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5ED8);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinFollowSpdTargetDir);  // "MinFollowSpdTargetDir"
    edx = esp + 0xEA8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5EEE);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Cu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5F00);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7E8937;
    x0 = {};
     fpu.drop();
    goto at7E8969;
at7E8937:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x24))) goto at7E8952;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A264); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at7E8969;
at7E8952:
    fpu[0] = std::acos(fpu[0]);  // acos
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x24) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at7E8969:
    ecx = esp + 0xEA4;
    memory<u32>(ebp + 0x3A8) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5F64);  // LuaObject_Destruct
    push(c, game::exe::var::text::DontWaitForHdgDiff);  // "DontWaitForHdgDiff"
    eax = esp + 0x80;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5F7A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5F8C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3AC) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5FA2);  // LuaObject_Destruct
    push(c, game::exe::var::text::WaitForHdgDiff);  // "WaitForHdgDiff"
    ecx = esp + 0xE80;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5FB8);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Eu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5FCA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3B0) = float(fpu.pop());
    ecx = esp + 0xE7C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5FE3);  // LuaObject_Destruct
    push(c, game::exe::var::text::NearbyDist);  // "NearbyDist"
    edx = esp + 0xE58;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5FF9);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Fu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x600B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3B4) = float(fpu.pop());
    ecx = esp + 0xE54;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6024);  // LuaObject_Destruct
    push(c, game::exe::var::text::TightTurn);  // "TightTurn"
    eax = esp + 0xE30;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x603A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x190u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x604C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3B8) = float(fpu.pop());
    ecx = esp + 0xE2C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6065);  // LuaObject_Destruct
    push(c, game::exe::var::text::FollowedPointDist);  // "FollowedPointDist"
    ecx = esp + 0xE08;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x607B);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x191u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x608D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x380) = float(fpu.pop());
    ecx = esp + 0xE04;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x60A6);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeaderFollowAlt);  // "LeaderFollowAlt"
    edx = esp + 0xDE0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x60BC);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x192u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x60CE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x384) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xDDC;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x60E7);  // LuaObject_Destruct
    push(c, game::exe::var::text::SafeAlt);  // "SafeAlt"
    eax = esp + 0xDB8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x60FD);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x193u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x610F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x388) = float(fpu.pop());
    ecx = esp + 0xDB4;
}
}
