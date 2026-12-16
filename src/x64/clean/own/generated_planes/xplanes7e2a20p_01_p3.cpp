// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 3 of enter_7E2A20 (tools/build/split_generated.py): runs after part 2
void enter_7E2A20_part3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x72u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A87);  // LuaObject_GetNumber
    memory<float>(ebp + 0x64) = float(fpu.pop());
    ecx = esp + 0x3A0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A9D);  // LuaObject_Destruct
    push(c, game::exe::var::text::YDistSmoothRate);  // "YDistSmoothRate"
    ecx = esp + 0x91C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1AB3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x73u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1AC2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x68) = float(fpu.pop());
    ecx = esp + 0x918;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1AD8);  // LuaObject_Destruct
    push(c, game::exe::var::text::YDistRollMul);  // "YDistRollMul"
    edx = esp + 0x37C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1AEE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x74u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1AFD);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C) = float(fpu.pop());
    ecx = esp + 0x378;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B13);  // LuaObject_Destruct
    push(c, game::exe::var::text::YDistRollSmoothRate);  // "YDistRollSmoothRate"
    eax = esp + 0xDF4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B29);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x75u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B38);  // LuaObject_GetNumber
    memory<float>(ebp + 0x70) = float(fpu.pop());
    ecx = esp + 0xDF0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B4E);  // LuaObject_Destruct
    push(c, game::exe::var::text::ZDistMul);  // "ZDistMul"
    ecx = esp + 0x354;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B64);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x76u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B73);  // LuaObject_GetNumber
    memory<float>(ebp + 0x74) = float(fpu.pop());
    ecx = esp + 0x350;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B89);  // LuaObject_Destruct
    push(c, game::exe::var::text::ZDistSmoothRate);  // "ZDistSmoothRate"
    edx = esp + 0x8F4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1B9F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x77u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1BAE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x78) = float(fpu.pop());
    ecx = esp + 0x8F0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1BC4);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipYardDist);  // "ShipYardDist"
    eax = esp + 0x32C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1BDA);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x78u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1BE9);  // LuaObject_GetNumber
    memory<float>(ebp + 0x7C) = float(fpu.pop());
    ecx = esp + 0x328;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1BFF);  // LuaObject_Destruct
    push(c, game::exe::var::text::LookAroundSmoothRate);  // "LookAroundSmoothRate"
    ecx = esp + 0xBC4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1C15);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x79u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1C2E);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x80) = float(fpu.pop());
    ecx = esp + 0xBC0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1C47);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitFOVMul);  // "CockpitFOVMul"
    edx = esp + 0x304;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1C5D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::text::ff_CockpitFOVMul));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Au);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1C76);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x84) = float(fpu.pop());
    ecx = esp + 0x300;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1C8F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitSmooth);  // "CockpitSmooth"
    eax = esp + 0x8CC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1CA5);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1CBE);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x88) = float(fpu.pop());
    ecx = esp + 0x8C8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1CD7);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitYawTurn);  // "CockpitYawTurn"
    ecx = esp + 0x2DC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1CED);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Cu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D06);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x8C) = float(fpu.pop());
    ecx = esp + 0x2D8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D1F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitPitchTurn);  // "CockpitPitchTurn"
    edx = esp + 0xC28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D35);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D4E);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x90) = float(fpu.pop());
    ecx = esp + 0xC24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D67);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitRollTurn);  // "CockpitRollTurn"
    eax = esp + 0xC00;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D7D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7638));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1D96);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x94) = float(fpu.pop());
    ecx = esp + 0xBFC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1DAF);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitRollHTurn);  // "CockpitRollHTurn"
    ecx = esp + 0x958;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1DC5);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7638));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1DDE);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x98) = float(fpu.pop());
    ecx = esp + 0x954;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1DF7);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitRollVTurn);  // "CockpitRollVTurn"
    edx = esp + 0x930;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E0D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7638));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x80u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E26);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x9C) = float(fpu.pop());
    ecx = esp + 0x92C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E3F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitViewHMax);  // "CockpitViewHMax"
    eax = esp + 0x908;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E55);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x81u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E6E);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xA0) = float(fpu.pop());
    ecx = esp + 0x904;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E87);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitViewVMin);  // "CockpitViewVMin"
    ecx = esp + 0x8E0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1E9D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x82u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1EB6);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xA8) = float(fpu.pop());
    ecx = esp + 0x8DC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1ECF);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitViewVMax);  // "CockpitViewVMax"
    edx = esp + 0x6B0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1EE5);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x83u);
    fpu.push(1.0);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1EFA);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xA4) = float(fpu.pop());
    ecx = esp + 0x6AC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1F13);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitMaxHeadMoveDist);  // "CockpitMaxHeadMoveDist"
    eax = esp + 0x688;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1F29);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05B50));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x84u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1F42);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xAC) = float(fpu.pop());
    ecx = esp + 0x684;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1F5B);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitGunfireEffectSize);  // "CockpitGunfireEffectSize"
    ecx = esp + 0x638;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1F71);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D07EF0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x85u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1F8A);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xB0) = float(fpu.pop());
    ecx = esp + 0x634;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1FA3);  // LuaObject_Destruct
    push(c, game::exe::var::text::CockpitGunfireEffectTime);  // "CockpitGunfireEffectTime"
    edx = esp + 0x610;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1FB9);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x86u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1FD2);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xB4) = float(fpu.pop());
    ecx = esp + 0x60C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1FEB);  // LuaObject_Destruct
    push(c, game::exe::var::text::FOVMinSpeed);  // "FOVMinSpeed"
    eax = esp + 0x5E8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2001);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x87u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2010);  // LuaObject_GetNumber
    memory<float>(ebp + 0xB8) = float(fpu.pop());
    ecx = esp + 0x5E4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2029);  // LuaObject_Destruct
    push(c, game::exe::var::text::FOVMaxSpeed);  // "FOVMaxSpeed"
    ecx = esp + 0x5C0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x203F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x88u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x204E);  // LuaObject_GetNumber
    memory<float>(ebp + 0xBC) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0x5BC;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2067);  // LuaObject_Destruct
    push(c, game::exe::var::text::FOVMinSpdMul);  // "FOVMinSpdMul"
    edx = esp + 0x570;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x207D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x89u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x208C);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC0) = float(fpu.pop());
    ecx = esp + 0x56C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x20A5);  // LuaObject_Destruct
    push(c, game::exe::var::text::FOVMaxSpdMul);  // "FOVMaxSpdMul"
    eax = esp + 0x548;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x20BB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x20CA);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC4) = float(fpu.pop());
    ecx = esp + 0x544;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x20E3);  // LuaObject_Destruct
    push(c, game::exe::var::text::FOVMinAccel);  // "FOVMinAccel"
    ecx = esp + 0x480;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x20F9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2108);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC8) = float(fpu.pop());
    ecx = esp + 0x47C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2121);  // LuaObject_Destruct
    push(c, game::exe::var::text::FOVMaxAccel);  // "FOVMaxAccel"
    edx = esp + 0x458;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2137);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2146);  // LuaObject_GetNumber
    memory<float>(ebp + 0xCC) = float(fpu.pop());
    ecx = esp + 0x454;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x215F);  // LuaObject_Destruct
    push(c, game::exe::var::text::FOVAccelMul);  // "FOVAccelMul"
    eax = esp + 0x2F0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2175);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2184);  // LuaObject_GetNumber
    memory<float>(ebp + 0xD0) = float(fpu.pop());
    ecx = esp + 0x2EC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x219D);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboMotionBlurMinSpeed);  // "TurboMotionBlurMinSpeed"
    ecx = esp + 0x2C8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x21B3);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE5444));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x8Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x21CC);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xD8) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0x2C4;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x21E5);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboMotionBlurMaxSpeed);  // "TurboMotionBlurMaxSpeed"
    edx = esp + 0x134;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x21FB);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x8Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2214);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xDC) = float(fpu.pop());
    ecx = esp + 0x130;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x222D);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboMotionBlurMaxBlur);  // "TurboMotionBlurMaxBlur"
    eax = esp + 0x288;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2243);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x90u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x225C);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xE0) = float(fpu.pop());
    ecx = esp + 0x284;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2275);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombCamera);  // "BombCamera"
    ecx = esp + 0x994;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x228E);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0x91u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x22A0);  // LuaObject_Assign
    ecx = esp + 0x990;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x22B3);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinCameraAlt);  // "MinCameraAlt"
    edx = esp + 0xAFC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x22C9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x92u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x22D8);  // LuaObject_GetNumber
    memory<float>(ebp + 0xE4) = float(fpu.pop());
    ecx = esp + 0xAF8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x22F1);  // LuaObject_Destruct
    push(c, game::exe::var::text::CameraPosSmooth);  // "CameraPosSmooth"
    eax = esp + 0x55C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2307);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x93u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2316);  // LuaObject_GetNumber
    memory<float>(ebp + 0xE8) = float(fpu.pop());
    ecx = esp + 0x558;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x232F);  // LuaObject_Destruct
    push(c, game::exe::var::text::CameraPosSmooth);  // "CameraPosSmooth"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2342);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x94u);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2351);  // LuaObject_GetNumber
    memory<float>(ebp + 0xEC) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2367);  // LuaObject_Destruct
    push(c, game::exe::var::text::CamVelBlenderAcceleration);  // "CamVelBlenderAcceleration"
    edx = esp + 0x260;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x237D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x95u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x238C);  // LuaObject_GetNumber
    memory<float>(ebp + 0xF0) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x23A5);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxCamVelBlender);  // "MaxCamVelBlender"
    eax = esp + 0x1FC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x23BB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x96u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x23CA);  // LuaObject_GetNumber
    memory<float>(ebp + 0xF4) = float(fpu.pop());
    ecx = esp + 0x1F8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x23E3);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoNearAlt);  // "TorpedoNearAlt"
    ecx = esp + 0xD0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x23F9);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0xBC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x97u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2412);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x98u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2421);  // LuaObject_GetNumber
    memory<float>(ebp + 0xFC) = float(fpu.pop());
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(0x97u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x243B);  // LuaObject_Destruct
    ecx = esp + 0xCC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x244E);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoNearAlt);  // "TorpedoNearAlt"
    eax = esp + 0x3C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2461);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xBC;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x99u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x247A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2489);  // LuaObject_GetNumber
    memory<float>(ebp + 0xF8) = float(fpu.pop());
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(0x99u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x24A3);  // LuaObject_Destruct
    ecx = esp + 0x38;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x24B3);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoFollowDistNear);  // "TorpedoFollowDistNear"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x24C6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x24D5);  // LuaObject_GetNumber
    memory<float>(ebp + 0x100) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x24EB);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoFollowDistFar);  // "TorpedoFollowDistFar"
    eax = esp + 0x494;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2501);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2510);  // LuaObject_GetNumber
    memory<float>(ebp + 0x104) = float(fpu.pop());
    ecx = esp + 0x490;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2529);  // LuaObject_Destruct
    push(c, game::exe::var::text::RocketNearAlt);  // "RocketNearAlt"
    ecx = esp + 0xE94;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x253F);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x494;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x9Du);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2558);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2567);  // LuaObject_GetNumber
    memory<float>(ebp + 0x10C) = float(fpu.pop());
    ecx = esp + 0x490;
    memory<u8>(esp + 0x19DC) = u8(0x9Du);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2581);  // LuaObject_Destruct
    ecx = esp + 0xE90;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2594);  // LuaObject_Destruct
    push(c, game::exe::var::text::RocketNearAlt);  // "RocketNearAlt"
    eax = esp + 0x12B8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x25AA);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE94;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x9Fu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x25C3);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA0u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x25D2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x108) = float(fpu.pop());
    ecx = esp + 0xE90;
    memory<u8>(esp + 0x19DC) = u8(0x9Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x25EC);  // LuaObject_Destruct
    ecx = esp + 0x12B4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x25FF);  // LuaObject_Destruct
    push(c, game::exe::var::text::RocketFollowDistNear);  // "RocketFollowDistNear"
    edx = esp + 0x13D0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2615);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA1u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2624);  // LuaObject_GetNumber
    memory<float>(ebp + 0x110) = float(fpu.pop());
    ecx = esp + 0x13CC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x263D);  // LuaObject_Destruct
    push(c, game::exe::var::text::RocketFollowDistFar);  // "RocketFollowDistFar"
    eax = esp + 0x4BC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2653);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA2u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2662);  // LuaObject_GetNumber
    memory<float>(ebp + 0x114) = float(fpu.pop());
    ecx = esp + 0x4B8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x267B);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombNearAlt);  // "BombNearAlt"
    ecx = esp + 0x9BC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2691);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x4BC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xA3u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x26AA);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x26B9);  // LuaObject_GetNumber
    memory<float>(ebp + 0x11C) = float(fpu.pop());
    ecx = esp + 0x4B8;
    memory<u8>(esp + 0x19DC) = u8(0xA3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x26D3);  // LuaObject_Destruct
    ecx = esp + 0x9B8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x26E6);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombNearAlt);  // "BombNearAlt"
    eax = esp + 0x12E0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x26FC);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x9BC;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xA5u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2715);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2724);  // LuaObject_GetNumber
    memory<float>(ebp + 0x118) = float(fpu.pop());
    ecx = esp + 0x9B8;
    memory<u8>(esp + 0x19DC) = u8(0xA5u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x273E);  // LuaObject_Destruct
    ecx = esp + 0x12DC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2751);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombFollowDistNear);  // "BombFollowDistNear"
    edx = esp + 0x13A8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2767);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2776);  // LuaObject_GetNumber
    memory<float>(ebp + 0x120) = float(fpu.pop());
    ecx = esp + 0x13A4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x278F);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombFollowDistFar);  // "BombFollowDistFar"
    eax = esp + 0x4E4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x27A5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x27B4);  // LuaObject_GetNumber
    ecx = esp + 0x4E0;
    memory<float>(ebp + 0x124) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x27CD);  // LuaObject_Destruct
    push(c, game::exe::var::text::BulletNearAlt);  // "BulletNearAlt"
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x27E3);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x4E4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xA9u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x27FC);  // LuaObject_GetByIndex
    ecx = eax;
}
}
