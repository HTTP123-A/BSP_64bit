// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 5 of enter_7E2A20 (tools/build/split_generated.py): runs after part 4
void enter_7E2A20_part5(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3615);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3624);  // LuaObject_GetNumber
    memory<float>(ebp + 0x174) = float(fpu.pop());
    ecx = esp + 0xFD0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x363D);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxPowerSpeed);  // "MaxPowerSpeed"
    eax = esp + 0x127C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3653);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3662);  // LuaObject_GetNumber
    memory<float>(ebp + 0x178) = float(fpu.pop());
    ecx = esp + 0x1278;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x367B);  // LuaObject_Destruct
    push(c, game::exe::var::text::RotorSpeedChange);  // "RotorSpeedChange"
    ecx = esp + 0xFFC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3691);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x36A0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x17C) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0xFF8;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x36B9);  // LuaObject_Destruct
    push(c, game::exe::var::text::AirField);  // "AirField"
    edx = esp + 0x14FC;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x36D2);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xE8u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x36E4);  // LuaObject_Assign
    ecx = esp + 0x14F8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x36F7);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurnMultiplier);  // "TurnMultiplier"
    eax = esp + 0x1024;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x370D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE9u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x371C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x180) = float(fpu.pop());
    ecx = esp + 0x1020;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3735);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinTurnSpd);  // "MinTurnSpd"
    ecx = esp + 0x12A4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x374B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x375A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x188) = float(fpu.pop());
    ecx = esp + 0x12A0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3773);  // LuaObject_Destruct
    push(c, game::exe::var::text::MoveSpd);  // "MoveSpd"
    edx = esp + 0x104C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3789);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3798);  // LuaObject_GetNumber
    memory<float>(ebp + 0x184) = float(fpu.pop());
    ecx = esp + 0x1048;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x37B1);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlayerControlSpd);  // "PlayerControlSpd"
    eax = esp + 0x13E4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x37C7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xECu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x37D6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18C) = float(fpu.pop());
    ecx = esp + 0x13E0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x37EF);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneSendInterval);  // "PlaneSendInterval"
    ecx = esp + 0x1074;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3805);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEDu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3814);  // LuaObject_GetNumber
    memory<float>(ebp + 0x190) = float(fpu.pop());
    ecx = esp + 0x1070;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x382D);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneGUI);  // "PlaneGUI"
    edx = esp + 0x12CC;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3846);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xEEu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3858);  // LuaObject_Assign
    ecx = esp + 0x12C8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x386B);  // LuaObject_Destruct
    push(c, game::exe::var::text::PitchYawZoomControlLimit);  // "PitchYawZoomControlLimit"
    eax = esp + 0x109C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3881);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3890);  // LuaObject_GetNumber
    memory<float>(ebp + 0x67C) = float(fpu.pop());
    ecx = esp + 0x1098;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x38A9);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollZoomControlLimit);  // "RollZoomControlLimit"
    ecx = esp + 0x1484;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x38BF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF0u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x38CE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x680) = float(fpu.pop());
    ecx = esp + 0x1480;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x38E7);  // LuaObject_Destruct
    push(c, game::exe::var::text::AltimeterCeiling);  // "AltimeterCeiling"
    edx = esp + 0xEBC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x38FD);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF1u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x390C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x684) = float(fpu.pop());
    ecx = esp + 0xEB8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3925);  // LuaObject_Destruct
    push(c, game::exe::var::text::MouseInputMultiplier);  // "MouseInputMultiplier"
    eax = esp + 0x12F4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x393B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF2u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x394A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x688) = float(fpu.pop());
    ecx = esp + 0x12F0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3963);  // LuaObject_Destruct
    push(c, game::exe::var::text::MouseInputDeadZoneMin);  // "MouseInputDeadZoneMin"
    ecx = esp + 0x10EC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3979);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3988);  // LuaObject_GetNumber
    memory<float>(ebp + 0x68C) = float(fpu.pop());
    ecx = esp + 0x10E8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x39A1);  // LuaObject_Destruct
    push(c, game::exe::var::text::MouseInputDeadZoneMax);  // "MouseInputDeadZoneMax"
    edx = esp + 0x140C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x39B7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x39C6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x690) = float(fpu.pop());
    ecx = esp + 0x1408;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x39DF);  // LuaObject_Destruct
    push(c, game::exe::var::text::MouseInputSmoothTreshold);  // "MouseInputSmoothTreshold"
    eax = esp + 0x1114;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x39F5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A04);  // LuaObject_GetNumber
    memory<float>(ebp + 0x694) = float(fpu.pop());
    ecx = esp + 0x1110;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A1D);  // LuaObject_Destruct
    push(c, game::exe::var::text::MouseInputSmoothMultiplier);  // "MouseInputSmoothMultiplier"
    ecx = esp + 0x131C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A33);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A42);  // LuaObject_GetNumber
    memory<float>(ebp + 0x698) = float(fpu.pop());
    ecx = esp + 0x1318;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A5B);  // LuaObject_Destruct
    push(c, game::exe::var::text::MouseInputExponencialWeight);  // "MouseInputExponencialWeight"
    edx = esp + 0x113C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A71);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A80);  // LuaObject_GetNumber
    memory<float>(ebp + 0x69C) = float(fpu.pop());
    ecx = esp + 0x1138;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3A99);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedDisplayMultiplier);  // "SpeedDisplayMultiplier"
    eax = esp + 0x14D4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3AAF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3ABE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6A0) = float(fpu.pop());
    ecx = esp + 0x14D0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3AD7);  // LuaObject_Destruct
    push(c, game::exe::var::text::Sound);  // "Sound"
    ecx = esp + 0x1164;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3AF0);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xF9u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B02);  // LuaObject_Assign
    ecx = esp + 0x1160;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B15);  // LuaObject_Destruct
    push(c, game::exe::var::text::EnginePowerMultiplier);  // "EnginePowerMultiplier"
    edx = esp + 0x1344;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B2B);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xFAu);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B3A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6A4) = float(fpu.pop());
    ecx = esp + 0x1340;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B53);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineSpeedMultiplier);  // "EngineSpeedMultiplier"
    eax = esp + 0x118C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B69);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B78);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6A8) = float(fpu.pop());
    ecx = esp + 0x1188;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3B91);  // LuaObject_Destruct
    push(c, game::exe::var::text::IdleOffVolume);  // "IdleOffVolume"
    ecx = esp + 0x1434;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3BA7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFCu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3BB6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6AC) = float(fpu.pop());
    ecx = esp + 0x1430;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3BCF);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineMinFreq);  // "EngineMinFreq"
    edx = esp + 0x11B4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3BE5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFDu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3BF4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6B0) = float(fpu.pop());
    ecx = esp + 0x11B0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C0D);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineMaxFreq);  // "EngineMaxFreq"
    eax = esp + 0x136C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C23);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C32);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6B4) = float(fpu.pop());
    ecx = esp + 0x1368;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C4B);  // LuaObject_Destruct
    push(c, game::exe::var::text::PitchChangeRate);  // "PitchChangeRate"
    ecx = esp + 0x11DC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C61);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C70);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6B8) = float(fpu.pop());
    ecx = esp + 0x11D8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C89);  // LuaObject_Destruct
    push(c, game::exe::var::text::VolumeChangeRate);  // "VolumeChangeRate"
    edx = esp + 0xA0C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3C9F);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x100u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3CB1);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6BC) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xA08;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3CCA);  // LuaObject_Destruct
    push(c, game::exe::var::text::IdleSafetyTime);  // "IdleSafetyTime"
    eax = esp + 0x584;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3CE0);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x101u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3CF2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C0) = float(fpu.pop());
    ecx = esp + 0x580;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3D0B);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineFreqLimitSpdMul);  // "EngineFreqLimitSpdMul"
    ecx = esp + 0xC64;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3D21);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x102u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3D33);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C4) = float(fpu.pop());
    ecx = esp + 0xC60;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3D4C);  // LuaObject_Destruct
    push(c, game::exe::var::text::EngineFreqLimitMax);  // "EngineFreqLimitMax"
    edx = esp + 0x5AC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3D62);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x103u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3D74);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C8) = float(fpu.pop());
    ecx = esp + 0x5A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3D8D);  // LuaObject_Destruct
    push(c, game::exe::var::text::IdleAndEngineVolMax);  // "IdleAndEngineVolMax"
    eax = esp + 0xA34;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3DA3);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x104u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3DB5);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6CC) = float(fpu.pop());
    ecx = esp + 0xA30;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3DCE);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindVolMinSpdRatio);  // "WindVolMinSpdRatio"
    ecx = esp + 0x5D4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3DE4);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x105u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3DF6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x24) = float(fpu.pop());
    ecx = esp + 0x5D0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E0C);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindVolMaxSpdRatio);  // "WindVolMaxSpdRatio"
    edx = esp + 0xE1C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E22);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x106u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E34);  // LuaObject_GetNumber
    memory<float>(ebp + 0x28) = float(fpu.pop());
    ecx = esp + 0xE18;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E4A);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindPitchMinSpdRatio);  // "WindPitchMinSpdRatio"
    eax = esp + 0x5FC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E60);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x107u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E72);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C) = float(fpu.pop());
    ecx = esp + 0x5F8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E88);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindPitchMaxSpdRatio);  // "WindPitchMaxSpdRatio"
    ecx = esp + 0xA5C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3E9E);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x108u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3EB0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x30) = float(fpu.pop());
    ecx = esp + 0xA58;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3EC6);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindPitchMin);  // "WindPitchMin"
    edx = esp + 0x624;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3EDC);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x109u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3EEE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x34) = float(fpu.pop());
    ecx = esp + 0x620;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F04);  // LuaObject_Destruct
    push(c, game::exe::var::text::WindPitchMax);  // "WindPitchMax"
    eax = esp + 0xC8C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F1A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Au;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F2C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x38) = float(fpu.pop());
    ecx = esp + 0xC88;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F42);  // LuaObject_Destruct
    push(c, game::exe::var::text::FallVolMinSpdRatio);  // "FallVolMinSpdRatio"
    ecx = esp + 0x64C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F58);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Bu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F6A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C) = float(fpu.pop());
    ecx = esp + 0x648;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F80);  // LuaObject_Destruct
    push(c, game::exe::var::text::FallVolMaxSpdRatio);  // "FallVolMaxSpdRatio"
    edx = esp + 0xA84;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3F96);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Cu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3FA8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x40) = float(fpu.pop());
    ecx = esp + 0xA80;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3FBE);  // LuaObject_Destruct
    push(c, game::exe::var::text::FallPitchMinSpdRatio);  // "FallPitchMinSpdRatio"
    eax = esp + 0x674;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3FD4);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3FE6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x44) = float(fpu.pop());
    ecx = esp + 0x670;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3FFC);  // LuaObject_Destruct
    push(c, game::exe::var::text::FallPitchMaxSpdRatio);  // "FallPitchMaxSpdRatio"
    ecx = esp + 0xDA4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4012);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Eu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4024);  // LuaObject_GetNumber
    memory<float>(ebp + 0x48) = float(fpu.pop());
    ecx = esp + 0xDA0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x403A);  // LuaObject_Destruct
    push(c, game::exe::var::text::FallPitchMin);  // "FallPitchMin"
    edx = esp + 0x69C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4050);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Fu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4062);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C) = float(fpu.pop());
    ecx = esp + 0x698;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4078);  // LuaObject_Destruct
    push(c, game::exe::var::text::FallPitchMax);  // "FallPitchMax"
    eax = esp + 0xAAC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x408E);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x110u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x40A0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x50) = float(fpu.pop());
    ecx = esp + 0xAA8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x40B6);  // LuaObject_Destruct
    push(c, game::exe::var::text::UnitAI);  // "UnitAI"
    ecx = esp + 0x6C4;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x40CF);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x111u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x40E4);  // LuaObject_Assign
    ecx = esp + 0x6C0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x40F7);  // LuaObject_Destruct
    push(c, game::exe::var::text::StopClearSpeed);  // "StopClearSpeed"
    edx = esp + 0xCB4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x410D);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x112u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x411F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x530) = float(fpu.pop());
    ecx = esp + 0xCB0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4138);  // LuaObject_Destruct
    push(c, game::exe::var::text::StopClearAlt);  // "StopClearAlt"
    eax = esp + 0x6EC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x414E);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x113u;
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4160);  // LuaObject_GetNumber
    memory<float>(ebp + 0x534) = float(fpu.pop());
    ecx = esp + 0x6E8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4179);  // LuaObject_Destruct
    push(c, game::exe::var::text::Retreat);  // "Retreat"
    ecx = esp + 0xAD4;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4192);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x114u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x41A7);  // LuaObject_Assign
    ecx = esp + 0xAD0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x41BA);  // LuaObject_Destruct
    push(c, game::exe::var::text::ExitDist);  // "ExitDist"
    edx = esp + 0x714;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x41D0);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x115u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x41E2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x348) = float(fpu.pop());
    ecx = esp + 0x710;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x41FB);  // LuaObject_Destruct
    push(c, game::exe::var::text::ExitTime);  // "ExitTime"
    eax = esp + 0xE6C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4211);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x116u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4223);  // LuaObject_GetNumber
    memory<float>(ebp + 0x34C) = float(fpu.pop());
    ecx = esp + 0xE68;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x423C);  // LuaObject_Destruct
    push(c, game::exe::var::text::WarningRepeatTime);  // "WarningRepeatTime"
    ecx = esp + 0x73C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4252);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x117u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4264);  // LuaObject_GetNumber
    memory<float>(ebp + 0x350) = float(fpu.pop());
    ecx = esp + 0x738;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x427D);  // LuaObject_Destruct
    push(c, game::exe::var::text::ParatrooperDrop);  // "ParatrooperDrop"
    edx = esp + 0x2B4;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4296);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x118u;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x42AB);  // LuaObject_Assign
    ecx = esp + 0x2B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x42BE);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinAltitude);  // "MinAltitude"
    eax = esp + 0x764;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x42D4);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x119u;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x42E6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x354) = float(fpu.pop());
    ecx = esp + 0x760;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x42FF);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxAltitude);  // "MaxAltitude"
    ecx = esp + 0xCDC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4315);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Au;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4327);  // LuaObject_GetNumber
    memory<float>(ebp + 0x358) = float(fpu.pop());
    ecx = esp + 0xCD8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4340);  // LuaObject_Destruct
    push(c, game::exe::var::text::General);  // "General"
    edx = esp + 0x78C;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4359);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x11Bu;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x436E);  // LuaObject_Assign
    ecx = esp + 0x788;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4381);  // LuaObject_Destruct
    push(c, game::exe::var::text::DropDist);  // "DropDist"
    eax = esp + 0xB24;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4397);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Cu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x43A9);  // LuaObject_GetNumber
    memory<float>(ebp + 0x548) = float(fpu.pop());
    ecx = esp + 0xB20;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x43C2);  // LuaObject_Destruct
    push(c, game::exe::var::text::ClimbDist);  // "ClimbDist"
    ecx = esp + 0x7B4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x43D8);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Du;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x43EA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x544) = float(fpu.pop());
    ecx = esp + 0x7B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4403);  // LuaObject_Destruct
    push(c, game::exe::var::text::WaggleLimit);  // "WaggleLimit"
    edx = esp + 0xDCC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4419);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Eu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x442B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x538) = float(fpu.pop());
    ecx = esp + 0xDC8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x4444);  // LuaObject_Destruct
    push(c, game::exe::var::text::SoftHdgLimit);  // "SoftHdgLimit"
    eax = esp + 0x7DC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x445A);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Fu;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x446C);  // LuaObject_GetNumber
}
}
