// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 9 of enter_7E2A20 (tools/build/split_generated.py): runs after part 8
void enter_7E2A20_part9(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    memory<float>(ebp + 0x488) = float(fpu.pop());
    ecx = esp + 0x594;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6F8B);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboAngle);  // "TurboAngle"
    edx = esp + 0xF8;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6FA1);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x19E0) = u8(0xCDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6FB6);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x48C) = float(fpu.pop());
    ecx = esp + 0xF4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6FD0);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    eax = esp + 0x1D4;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6FE6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x6FFF);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x490) = float(fpu.pop());
    ecx = esp + 0x1D0;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7019);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x702F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFD714));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7048);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x478) = float(fpu.pop());
    ecx = esp + 0x51C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7062);  // LuaObject_Destruct
    push(c, game::exe::var::text::DropDist);  // "DropDist"
    edx = esp + 0x4F8;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7078);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFD714));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xD0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7091);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x47C) = float(fpu.pop());
    ecx = esp + 0x4F4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x70AB);  // LuaObject_Destruct
    ecx = esp + 0x68;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x70BB);  // LuaObject_Destruct
    push(c, game::exe::var::text::DepthCharge);  // "DepthCharge"
    eax = esp + 0x4D0;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x70D4);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1D1u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x70E9);  // LuaObject_Assign
    ecx = esp + 0x4CC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x70FC);  // LuaObject_Destruct
    push(c, game::exe::var::text::AimAltRange);  // "AimAltRange"
    ecx = esp + 0x4A8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7112);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x80;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D2u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x712E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x713D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x494) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7154);  // LuaObject_Destruct
    ecx = esp + 0x4A4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7167);  // LuaObject_Destruct
    push(c, game::exe::var::text::AimAltRange);  // "AimAltRange"
    eax = esp + 0x224;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x717D);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D4u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7199);  // LuaObject_GetByIndex
    memory<u8>(esp + 0x19DC) = u8(0xD5u);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x71A8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x498) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD4u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x71BF);  // LuaObject_Destruct
    ecx = esp + 0x220;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x71D2);  // LuaObject_Destruct
    push(c, game::exe::var::text::ManeuverAltRange);  // "ManeuverAltRange"
    edx = esp + 0x1AC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x71E8);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D6u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7204);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7213);  // LuaObject_GetNumber
    memory<float>(ebp + 0x49C) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x722A);  // LuaObject_Destruct
    ecx = esp + 0x1A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x723D);  // LuaObject_Destruct
    push(c, game::exe::var::text::ManeuverAltRange);  // "ManeuverAltRange"
    edx = esp + 0x430;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7253);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D8u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x726F);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD9u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x727E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4A0) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD8u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7295);  // LuaObject_Destruct
    ecx = esp + 0x42C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x72A8);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    edx = esp + 0x408;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x72BE);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DAu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x72D0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4A4) = float(fpu.pop());
    ecx = esp + 0x404;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x72E9);  // LuaObject_Destruct
    push(c, game::exe::var::text::FlyAboveDist);  // "FlyAboveDist"
    eax = esp + 0x3E0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x72FF);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DBu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7311);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4A8) = float(fpu.pop());
    ecx = esp + 0x3DC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x732A);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackDist);  // "AttackDist"
    ecx = esp + 0x3B8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7340);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DCu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7352);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4AC) = float(fpu.pop());
    ecx = esp + 0x3B4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x736B);  // LuaObject_Destruct
    push(c, game::exe::var::text::SafeDist);  // "SafeDist"
    edx = esp + 0x390;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7381);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DDu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7393);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4B0) = float(fpu.pop());
    ecx = esp + 0x38C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x73AC);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    eax = esp + 0x368;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x73C2);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DEu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x73D4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4B8) = float(fpu.pop());
    ecx = esp + 0x364;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x73ED);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveOnCruisingAlt);  // "MoveOnCruisingAlt"
    ecx = esp + 0x340;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7403);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DFu;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7415);  // LuaObject_GetBoolean
    edx = u8(eax);
    x0.f[0] = float(s32(edx));
    ecx = esp + 0x33C;
    memory<u32>(ebp + 0x4B4) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7437);  // LuaObject_Destruct
    push(c, game::exe::var::text::TargetLostTime);  // "TargetLostTime"
    eax = esp + 0x318;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x744D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3930));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x1E0u;
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7469);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x4BC) = float(fpu.pop());
    ecx = esp + 0x314;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7482);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBomb);  // "DiveBomb"
    ecx = esp + 0xE4;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x749B);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1E1u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x74B0);  // LuaObject_Assign
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xE0;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x74C3);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackDist);  // "AttackDist"
    edx = esp + 0x184;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x74D9);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E2u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x74EB);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C4) = float(fpu.pop());
    ecx = esp + 0x180;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7504);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    eax = esp + 0xD2C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x751A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E3u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x752C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C0) = float(fpu.pop());
    ecx = esp + 0xD28;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7545);  // LuaObject_Destruct
    push(c, game::exe::var::text::SafeDist);  // "SafeDist"
    ecx = esp + 0x8A4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x755B);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E4u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x756D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C8) = float(fpu.pop());
    ecx = esp + 0x8A0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7586);  // LuaObject_Destruct
    push(c, game::exe::var::text::BeginAltRange);  // "BeginAltRange"
    edx = esp + 0xB9C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x759C);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1E5u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x75B8);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x75C7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4CC) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xE5u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x75DE);  // LuaObject_Destruct
    ecx = esp + 0xB98;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x75F1);  // LuaObject_Destruct
    push(c, game::exe::var::text::BeginAltRange);  // "BeginAltRange"
    edx = esp + 0x87C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7607);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1E7u;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7623);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7632);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4D0) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(0xE7u);
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7649);  // LuaObject_Destruct
    ecx = esp + 0x878;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x765C);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    edx = esp + 0xE44;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7672);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E9u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7684);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4D8) = float(fpu.pop());
    ecx = esp + 0xE40;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x769D);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveOnCruisingAlt);  // "MoveOnCruisingAlt"
    eax = esp + 0x854;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x76B3);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EAu;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x76C5);  // LuaObject_GetBoolean
    ecx = u8(eax);
    x0.f[0] = float(s32(ecx));
    ecx = esp + 0x850;
    memory<u32>(ebp + 0x4D4) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x76E7);  // LuaObject_Destruct
    push(c, game::exe::var::text::Landing);  // "Landing"
    edx = esp + 0xB74;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7700);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1EBu;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7715);  // LuaObject_Assign
    ecx = esp + 0xB70;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7728);  // LuaObject_Destruct
    push(c, game::exe::var::text::ApproachPitch);  // "ApproachPitch"
    eax = esp + 0x82C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x773E);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1ECu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7750);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4E0) = float(fpu.pop());
    ecx = esp + 0x828;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7769);  // LuaObject_Destruct
    push(c, game::exe::var::text::ApproachAngle);  // "ApproachAngle"
    ecx = esp + 0xD04;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x777F);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EDu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7791);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4E4) = float(fpu.pop());
    ecx = esp + 0xD00;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x77AA);  // LuaObject_Destruct
    push(c, game::exe::var::text::ApproachDist);  // "ApproachDist"
    edx = esp + 0x804;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x77C0);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EEu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x77D2);  // LuaObject_GetNumber
    ecx = esp + 0x800;
    memory<float>(ebp + 0x4EC) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x77EB);  // LuaObject_Destruct
    push(c, game::exe::var::text::FollowDistTime);  // "FollowDistTime"
    eax = esp + 0xB4C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7801);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EFu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7813);  // LuaObject_GetNumber
    memory<float>(ebp + 0x504) = float(fpu.pop());
    ecx = esp + 0xB48;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x782C);  // LuaObject_Destruct
    push(c, game::exe::var::text::ParkVelocity);  // "ParkVelocity"
    ecx = esp + 0x7DC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7842);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F0u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7854);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4E8) = float(fpu.pop());
    ecx = esp + 0x7D8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x786D);  // LuaObject_Destruct
    push(c, game::exe::var::text::TouchDownDist);  // "TouchDownDist"
    edx = esp + 0xDCC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7883);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F1u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7895);  // LuaObject_GetNumber
    memory<float>(ebp + 0x50C) = float(fpu.pop());
    ecx = esp + 0xDC8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x78AE);  // LuaObject_Destruct
    push(c, game::exe::var::text::TakeoffDist);  // "TakeoffDist"
    eax = esp + 0x7B4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x78C4);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F2u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x78D6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x508) = float(fpu.pop());
    ecx = esp + 0x7B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x78EF);  // LuaObject_Destruct
    push(c, game::exe::var::text::PosBehind);  // "PosBehind"
    ecx = esp + 0xB24;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7905);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F3u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7917);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4F0) = float(fpu.pop());
    ecx = esp + 0xB20;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7930);  // LuaObject_Destruct
    push(c, game::exe::var::text::PosAlt);  // "PosAlt"
    edx = esp + 0x78C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7946);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F4u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7958);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4F4) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x788;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7971);  // LuaObject_Destruct
    push(c, game::exe::var::text::CircleMultiplierMin);  // "CircleMultiplierMin"
    eax = esp + 0xCDC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7987);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F5u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7999);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4F8) = float(fpu.pop());
    ecx = esp + 0xCD8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x79B2);  // LuaObject_Destruct
    push(c, game::exe::var::text::CircleMultiplierMax);  // "CircleMultiplierMax"
    ecx = esp + 0x764;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x79C8);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F6u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x79DA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4FC) = float(fpu.pop());
    ecx = esp + 0x760;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x79F3);  // LuaObject_Destruct
    push(c, game::exe::var::text::StandbyDist);  // "StandbyDist"
    edx = esp + 0x2B4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A09);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F7u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A1B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x500) = float(fpu.pop());
    ecx = esp + 0x2B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A34);  // LuaObject_Destruct
    push(c, game::exe::var::text::LiftDelay);  // "LiftDelay"
    eax = esp + 0x73C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A4A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F8u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A5C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x510) = float(fpu.pop());
    ecx = esp + 0x738;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A75);  // LuaObject_Destruct
    push(c, game::exe::var::text::WireRope);  // "WireRope"
    ecx = esp + 0xE6C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A8B);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F9u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7A9D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x518) = float(fpu.pop());
    ecx = esp + 0xE68;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7AB6);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxWireRope);  // "MaxWireRope"
    edx = esp + 0x714;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7ACC);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1FAu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7ADE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x51C) = float(fpu.pop());
    ecx = esp + 0x710;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7AF7);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinFreeRunwayLength);  // "MinFreeRunwayLength"
    eax = esp + 0xAD4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7B0D);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1FBu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7B1F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x520) = float(fpu.pop());
    ecx = esp + 0xAD0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7B38);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    ecx = esp + 0x6EC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7B4E);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1FCu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7B60);  // LuaObject_GetNumber
    memory<float>(ebp + 0x514) = float(fpu.pop());
    ecx = esp + 0x6E8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7B79);  // LuaObject_Destruct
    push(c, game::exe::var::text::RadiusChange);  // "RadiusChange"
    edx = esp + 0xCB4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7B8F);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1FDu;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7BAB);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7BBA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x524) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xFDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7BD1);  // LuaObject_Destruct
    ecx = esp + 0xCB0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7BE4);  // LuaObject_Destruct
    push(c, game::exe::var::text::RadiusChange);  // "RadiusChange"
    edx = esp + 0x6C4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7BFA);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    edi = 0x1FFu;
    ecx = eax;
    memory<u32>(esp + 0x19E4) = edi;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C17);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x200u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C29);  // LuaObject_GetNumber
    memory<float>(ebp + 0x528) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x19DC) = edi;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C3F);  // LuaObject_Destruct
    ecx = esp + 0x6C0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C52);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    edx = esp + 0xAAC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C68);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x201u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C7A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x52C) = float(fpu.pop());
    ecx = esp + 0xAA8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7C93);  // LuaObject_Destruct
    push(c, game::exe::var::text::TakeOff);  // "TakeOff"
    eax = esp + 0x69C;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7CAC);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x202u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7CC1);  // LuaObject_Assign
    ecx = esp + 0x698;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7CD4);  // LuaObject_Destruct
    push(c, game::exe::var::text::PrepareTime);  // "PrepareTime"
    ecx = esp + 0xDA4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7CEA);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x203u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7CFC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4DC) = float(fpu.pop());
    ecx = esp + 0xDA0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D15);  // LuaObject_Destruct
    push(c, game::exe::var::text::Dogfight);  // "Dogfight"
    edx = esp + 0x674;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D2E);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x204u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D43);  // LuaObject_Assign
    ecx = esp + 0x670;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D56);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    eax = esp + 0xA84;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D6C);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x205u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D7E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x640) = float(fpu.pop());
    ecx = esp + 0xA80;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7D97);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackDist);  // "AttackDist"
    ecx = esp + 0x64C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7DAD);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x206u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7DBF);  // LuaObject_GetNumber
    memory<float>(ebp + 0x644) = float(fpu.pop());
    ecx = esp + 0x648;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7DD8);  // LuaObject_Destruct
    push(c, game::exe::var::text::FighterAimMulVersusAI);  // "FighterAimMulVersusAI"
    edx = esp + 0xC8C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7DEE);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF4848));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x207u;
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E0A);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x648) = float(fpu.pop());
    ecx = esp + 0xC88;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E23);  // LuaObject_Destruct
    push(c, game::exe::var::text::FighterAimMulVersusPlayer);  // "FighterAimMulVersusPlayer"
    eax = esp + 0x624;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E39);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3814));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x208u;
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E55);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x64C) = float(fpu.pop());
    ecx = esp + 0x620;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E6E);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    ecx = esp + 0xA5C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E84);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x209u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7E96);  // LuaObject_GetNumber
    memory<float>(ebp + 0x650) = float(fpu.pop());
    ecx = esp + 0xA58;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7EAF);  // LuaObject_Destruct
    push(c, game::exe::var::text::Strafe);  // "Strafe"
    edx = esp + 0x5FC;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7EC8);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x20Au;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7EDD);  // LuaObject_Assign
    ecx = esp + 0x5F8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7EF0);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    eax = esp + 0xE1C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F06);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Bu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F18);  // LuaObject_GetNumber
    memory<float>(ebp + 0x654) = float(fpu.pop());
    ecx = esp + 0xE18;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F31);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackDist);  // "AttackDist"
    ecx = esp + 0x5D4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F47);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Cu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F59);  // LuaObject_GetNumber
    memory<float>(ebp + 0x658) = float(fpu.pop());
    ecx = esp + 0x5D0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F72);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    edx = esp + 0xA34;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F88);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7F9A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x65C) = float(fpu.pop());
    ecx = esp + 0xA30;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7FB3);  // LuaObject_Destruct
    push(c, game::exe::var::text::Strike);  // "Strike"
    eax = esp + 0x5AC;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7FCC);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x20Eu;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7FE1);  // LuaObject_Assign
    ecx = esp + 0x5A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x7FF4);  // LuaObject_Destruct
    push(c, game::exe::var::text::CruisingAlt);  // "CruisingAlt"
    ecx = esp + 0xC64;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x800A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Fu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x801C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x660) = float(fpu.pop());
    ecx = esp + 0xC60;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8035);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackDist);  // "AttackDist"
    edx = esp + 0x584;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x804B);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x210u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x805D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x664) = float(fpu.pop());
    ecx = esp + 0x580;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8076);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReferenceSpeed);  // "ReferenceSpeed"
    eax = esp + 0xA0C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x808C);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x211u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x809E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x668) = float(fpu.pop());
    ecx = esp + 0xA08;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x80B7);  // LuaObject_Destruct
    ecx = 0x4Eu;
    edi = game::exe::var::data::data_F872F0;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = esp + 0x10;
    memory<u8>(esp + 0x19DC) = u8(0xBu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x80D4);  // LuaObject_Destruct
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x80E8);  // LuaObject_Destruct
    ecx = esp + 0x90;
    memory<u8>(esp + 0x19DC) = u8(2);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x80FC);  // LuaObject_Destruct
    ecx = esp + 0x150C;
    memory<u8>(esp + 0x19DC) = u8(1);
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8110);  // LuaStateOwner_Close_00b669a0
    ecx = esp + 0x108;
    memory<u8>(esp + 0x19DC) = u8(0);
    enter(c, esp, game::exe::fn::luaVariantVector::tidy, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x8124);  // LuaVariantVector_Tidy_00887670
    ecx = memory<u32>(esp + 0x19D4);
    edi = pop(c);
    esi = pop(c);
    eax = ebp;
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x19D0u;
    c.esp = esp + 4; return;
}
}
