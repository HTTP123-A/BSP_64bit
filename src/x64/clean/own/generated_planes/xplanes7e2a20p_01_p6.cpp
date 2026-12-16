// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 6 of enter_7E2A20 (tools/build/split_generated.py): runs after part 5
void enter_7E2A20_part6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    memory<float>(ebp + 0x570) = float(fpu.pop());
    ecx = esp + 0x7D8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4485);  // LuaObject_Destruct
    push(c, game::exe::var::text::SoftHdgZone);  // "SoftHdgZone"
    ecx = esp + 0xB4C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x449B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x120u;
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x44B7);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x574) = float(fpu.pop());
    ecx = esp + 0xB48;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x44D0);  // LuaObject_Destruct
    push(c, game::exe::var::text::SoftHdgMul);  // "SoftHdgMul"
    edx = esp + 0x804;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x44E6);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x121u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x44F8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x56C) = float(fpu.pop());
    ecx = esp + 0x800;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4511);  // LuaObject_Destruct
    push(c, game::exe::var::text::SoftRollCtrl);  // "SoftRollCtrl"
    eax = esp + 0xD04;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4527);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x122u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4539);  // LuaObject_GetNumber
    memory<float>(ebp + 0x578) = float(fpu.pop());
    ecx = esp + 0xD00;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4552);  // LuaObject_Destruct
    push(c, game::exe::var::text::SoftRollMul);  // "SoftRollMul"
    ecx = esp + 0x82C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4568);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x123u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x457A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x57C) = float(fpu.pop());
    ecx = esp + 0x828;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4593);  // LuaObject_Destruct
    fpu.push(memory<float>(ebp + 0x57C));
    fpu.push(1.0);
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    edx = esp + 0xB74;
    push(c, edx);
    ecx = esp + 0x18;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x578));
    memory<float>(ebp + 0x580) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x45BF);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x124u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x45D1);  // LuaObject_GetNumber
    memory<float>(ebp + 0x53C) = float(fpu.pop());
    ecx = esp + 0xB70;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x45EA);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxAltOffset);  // "MaxAltOffset"
    eax = esp + 0x854;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4600);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x125u;
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4612);  // LuaObject_GetNumber
    memory<float>(ebp + 0x540) = float(fpu.pop());
    ecx = esp + 0x850;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x462B);  // LuaObject_Destruct
    push(c, game::exe::var::text::GuardDist);  // "GuardDist"
    ecx = esp + 0xE44;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4641);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x126u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4653);  // LuaObject_GetNumber
    memory<float>(ebp + 0x594) = float(fpu.pop());
    ecx = esp + 0xE40;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x466C);  // LuaObject_Destruct
    push(c, game::exe::var::text::DropAllEquipmentPercent);  // "DropAllEquipmentPercent"
    edx = esp + 0x87C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4682);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x127u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4694);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5F4) = float(fpu.pop());
    ecx = esp + 0x878;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x46AD);  // LuaObject_Destruct
    push(c, game::exe::var::text::LeaveAlonePwr);  // "LeaveAlonePwr"
    eax = esp + 0xB9C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x46C3);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x128u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x46D5);  // LuaObject_GetNumber
    memory<float>(ebp + 0x598) = float(fpu.pop());
    ecx = esp + 0xB98;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x46EE);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinTurnCircle);  // "MinTurnCircle"
    ecx = esp + 0x8A4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4704);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x129u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4716);  // LuaObject_GetNumber
    memory<float>(ebp + 0x54C) = float(fpu.pop());
    ecx = esp + 0x8A0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x472F);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnRollLimitSmall);  // "TurnRollLimitSmall"
    edx = esp + 0xD2C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4745);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x12Au;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4757);  // LuaObject_GetNumber
    memory<float>(ebp + 0x59C) = float(fpu.pop());
    ecx = esp + 0xD28;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4770);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnRollLimitLarge);  // "TurnRollLimitLarge"
    eax = esp + 0x184;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4786);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x12Bu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4798);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5A0) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x180;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x47B1);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffCalcLimit);  // "HdgDiffCalcLimit"
    ecx = esp + 0xE4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x47C7);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x184;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x12Cu;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x47E3);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x47F2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x584) = float(fpu.pop());
    ecx = esp + 0x180;
    memory<u8>(esp + 0x19DC) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x480C);  // LuaObject_Destruct
    ecx = esp + 0xE0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x481F);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffCalcLimit);  // "HdgDiffCalcLimit"
    eax = esp + 0x318;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4835);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE4;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x12Eu;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4851);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4860);  // LuaObject_GetNumber
    memory<float>(ebp + 0x588) = float(fpu.pop());
    ecx = esp + 0xE0;
    memory<u8>(esp + 0x19DC) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x487A);  // LuaObject_Destruct
    ecx = esp + 0x314;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x488D);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffCalcMinPitch);  // "HdgDiffCalcMinPitch"
    edx = esp + 0x340;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x48A3);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x130u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x48B5);  // LuaObject_GetNumber
    memory<float>(ebp + 0x58C) = float(fpu.pop());
    ecx = esp + 0x33C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x48CE);  // LuaObject_Destruct
    push(c, game::exe::var::text::HdgDiffCalcMinRoll);  // "HdgDiffCalcMinRoll"
    eax = esp + 0x368;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x48E4);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x131u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x48F6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x590) = float(fpu.pop());
    ecx = esp + 0x364;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x490F);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBombRollAngleMin);  // "DiveBombRollAngleMin"
    ecx = esp + 0x390;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4925);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x132u;
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4937);  // LuaObject_GetNumber
    memory<float>(ebp + 0x554) = float(fpu.pop());
    ecx = esp + 0x38C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4950);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBombRollAngleMax);  // "DiveBombRollAngleMax"
    edx = esp + 0x3B8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4966);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x133u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4978);  // LuaObject_GetNumber
    memory<float>(ebp + 0x558) = float(fpu.pop());
    ecx = esp + 0x3B4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4991);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBombRollAngleMinPitch);  // "DiveBombRollAngleMinPitch"
    eax = esp + 0x3E0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x49A7);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x134u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x49B9);  // LuaObject_GetNumber
    memory<float>(ebp + 0x55C) = float(fpu.pop());
    ecx = esp + 0x3DC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x49D2);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBombRollAngleMaxPitch);  // "DiveBombRollAngleMaxPitch"
    ecx = esp + 0x408;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x49E8);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x135u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x49FA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x560) = float(fpu.pop());
    ecx = esp + 0x404;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4A13);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBombPitchAngleMin);  // "DiveBombPitchAngleMin"
    edx = esp + 0x430;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4A29);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x136u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4A3B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x564) = float(fpu.pop());
    ecx = esp + 0x42C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4A54);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBombPitchAngleMax);  // "DiveBombPitchAngleMax"
    eax = esp + 0x1AC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4A6A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x137u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4A7C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x568) = float(fpu.pop());
    ecx = esp + 0x1A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4A95);  // LuaObject_Destruct
    push(c, game::exe::var::text::WingmenWaitDist);  // "WingmenWaitDist"
    ecx = esp + 0x224;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4AAB);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x1AC;
    memory<u32>(esp + 0x19E0) = 0x138u;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4AC7);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x39u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4AD6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5CC) = float(fpu.pop());
    ecx = esp + 0x1A8;
    memory<u8>(esp + 0x19DC) = u8(0x38u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4AF0);  // LuaObject_Destruct
    ecx = esp + 0x220;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B03);  // LuaObject_Destruct
    push(c, game::exe::var::text::WingmenWaitDist);  // "WingmenWaitDist"
    eax = esp + 0x4A8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B19);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x224;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x13Au;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B35);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B44);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5D0) = float(fpu.pop());
    ecx = esp + 0x220;
    memory<u8>(esp + 0x19DC) = u8(0x3Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B5E);  // LuaObject_Destruct
    ecx = esp + 0x4A4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B71);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelBombAngleMax);  // "LevelBombAngleMax"
    edx = esp + 0x4D0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B87);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Cu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4B99);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x4CC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4BB2);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelBombAngleMax);  // "LevelBombAngleMax"
    eax = esp + 0x4F8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4BC8);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4BDA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x4F4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4BF3);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelBombAngleMax);  // "LevelBombAngleMax"
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C09);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Eu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C1B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x51C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C34);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelBombAngleMax);  // "LevelBombAngleMax"
    edx = esp + 0x1D4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C4A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Fu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C5C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x1D0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C75);  // LuaObject_Destruct
    push(c, game::exe::var::text::YawTurnRollRange);  // "YawTurnRollRange"
    eax = esp + 0xF8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4C8B);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x140u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4CA7);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x41u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4CB6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5B4) = float(fpu.pop());
    ecx = esp + 0x1D0;
    memory<u8>(esp + 0x19DC) = u8(0x40u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4CD0);  // LuaObject_Destruct
    ecx = esp + 0xF4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4CE3);  // LuaObject_Destruct
    push(c, game::exe::var::text::YawTurnRollRange);  // "YawTurnRollRange"
    edx = esp + 0x598;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4CF9);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xF8;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x142u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D15);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x43u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D24);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5B8) = float(fpu.pop());
    ecx = esp + 0xF4;
    memory<u8>(esp + 0x19DC) = u8(0x42u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D3E);  // LuaObject_Destruct
    ecx = esp + 0x594;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D51);  // LuaObject_Destruct
    push(c, game::exe::var::text::YawTurnMaxPitch);  // "YawTurnMaxPitch"
    edx = esp + 0x120;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D67);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x144u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D79);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5BC) = float(fpu.pop());
    ecx = esp + 0x11C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4D92);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnRollPitchLimitPitch);  // "TurnRollPitchLimitPitch"
    eax = esp + 0x148;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4DA8);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x120;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x145u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4DC4);  // LuaObject_GetByIndex
    memory<u8>(esp + 0x19DC) = u8(0x46u);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4DD3);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5A4) = float(fpu.pop());
    ecx = esp + 0x11C;
    memory<u8>(esp + 0x19DC) = u8(0x45u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4DED);  // LuaObject_Destruct
    ecx = esp + 0x144;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4E00);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnRollPitchLimitPitch);  // "TurnRollPitchLimitPitch"
    edx = esp + 0x170;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4E16);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x148;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x147u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4E32);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x48u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4E41);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5A8) = float(fpu.pop());
    ecx = esp + 0x144;
    memory<u8>(esp + 0x19DC) = u8(0x47u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4E5B);  // LuaObject_Destruct
    ecx = esp + 0x16C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4E6E);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnRollPitchLimitRoll);  // "TurnRollPitchLimitRoll"
    edx = esp + 0x198;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4E84);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x170;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x149u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4EA0);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4EAF);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5AC) = float(fpu.pop());
    ecx = esp + 0x16C;
    memory<u8>(esp + 0x19DC) = u8(0x49u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4EC9);  // LuaObject_Destruct
    ecx = esp + 0x194;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4EDC);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnRollPitchLimitRoll);  // "TurnRollPitchLimitRoll"
    edx = esp + 0x660;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4EF2);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x198;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x14Bu;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4F0E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4F1D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5B0) = float(fpu.pop());
    ecx = esp + 0x194;
    memory<u8>(esp + 0x19DC) = u8(0x4Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4F37);  // LuaObject_Destruct
    ecx = esp + 0x65C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4F4A);  // LuaObject_Destruct
    push(c, game::exe::var::text::PitchTurnMaxPitch);  // "PitchTurnMaxPitch"
    edx = esp + 0x1C0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4F60);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x14Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4F72);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C0) = float(fpu.pop());
    ecx = esp + 0x1BC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4F8B);  // LuaObject_Destruct
    push(c, game::exe::var::text::PitchTurnHdgRange);  // "PitchTurnHdgRange"
    eax = esp + 0x1E8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4FA1);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x1C0;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x14Eu;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4FBD);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4FCC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C4) = float(fpu.pop());
    ecx = esp + 0x1BC;
    memory<u8>(esp + 0x19DC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4FE6);  // LuaObject_Destruct
    ecx = esp + 0x1E4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4FF9);  // LuaObject_Destruct
    push(c, game::exe::var::text::PitchTurnHdgRange);  // "PitchTurnHdgRange"
    edx = esp + 0x6D8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x500F);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x1E8;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x150u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x502B);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x51u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x503A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C8) = float(fpu.pop());
    ecx = esp + 0x1E4;
    memory<u8>(esp + 0x19DC) = u8(0x50u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5054);  // LuaObject_Destruct
    ecx = esp + 0x6D4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5067);  // LuaObject_Destruct
    push(c, game::exe::var::text::YawCtrlSetTimeMul);  // "YawCtrlSetTimeMul"
    edx = esp + 0x700;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x507D);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x152u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x508F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5D4) = float(fpu.pop());
    ecx = esp + 0x6FC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x50A8);  // LuaObject_Destruct
    push(c, game::exe::var::text::PitchCtrlSetTimeMul);  // "PitchCtrlSetTimeMul"
    eax = esp + 0x728;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x50BE);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x153u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x50D0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5D8) = float(fpu.pop());
    ecx = esp + 0x724;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x50E9);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveCircleMinAngle);  // "MoveCircleMinAngle"
    ecx = esp + 0x750;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x50FF);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x154u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5111);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5DC) = float(fpu.pop());
    ecx = esp + 0x74C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x512A);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveCircleMaxAngle);  // "MoveCircleMaxAngle"
    edx = esp + 0x778;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5140);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x155u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5152);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5E0) = float(fpu.pop());
    ecx = esp + 0x774;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x516B);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveCircleFollowedDist);  // "MoveCircleFollowedDist"
    eax = esp + 0x7A0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5181);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x156u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5193);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5E4) = float(fpu.pop());
    ecx = esp + 0x79C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x51AC);  // LuaObject_Destruct
    push(c, game::exe::var::text::TrgSpeedCorrMinPitch);  // "TrgSpeedCorrMinPitch"
    ecx = esp + 0x7C8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x51C2);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x157u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x51D4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5E8) = float(fpu.pop());
    ecx = esp + 0x7C4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x51ED);  // LuaObject_Destruct
    push(c, game::exe::var::text::TrgSpeedCorrSpeedMul);  // "TrgSpeedCorrSpeedMul"
    edx = esp + 0x7F0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5203);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x158u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5215);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5EC) = float(fpu.pop());
    ecx = esp + 0x7EC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x522E);  // LuaObject_Destruct
    push(c, game::exe::var::text::TrgSpeedCorrMulDecay);  // "TrgSpeedCorrMulDecay"
    eax = esp + 0x818;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5244);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x159u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5256);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5F0) = float(fpu.pop());
    ecx = esp + 0x814;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x526F);  // LuaObject_Destruct
    push(c, game::exe::var::text::Avoidance);  // "Avoidance"
    ecx = esp + 0x840;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5288);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x15Au;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x529D);  // LuaObject_Assign
    ecx = esp + 0x83C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x52B0);  // LuaObject_Destruct
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x52B9);  // LuaObject_Construct
    push(c, game::exe::var::text::Gunfire);  // "Gunfire"
    edx = esp + 0x868;
    push(c, edx);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x19E4) = 0x15Bu;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x52DA);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x19E0) = u8(0x5Cu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x52EC);  // LuaObject_Assign
    ecx = esp + 0x864;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x5300);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxWeight);  // "MaxWeight"
}
}
