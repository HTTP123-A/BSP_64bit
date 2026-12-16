// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 4 of enter_7E2A20 (tools/build/split_generated.py): runs after part 3
void enter_7E2A20_part4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    memory<u8>(esp + 0x19DC) = u8(0xAAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x280B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x12C) = float(fpu.pop());
    ecx = esp + 0x4E0;
    memory<u8>(esp + 0x19DC) = u8(0xA9u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2825);  // LuaObject_Destruct
    ecx = esp + 0xC38;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2838);  // LuaObject_Destruct
    push(c, game::exe::var::text::BulletNearAlt);  // "BulletNearAlt"
    eax = esp + 0x14AC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x284E);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xABu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2867);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xACu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2876);  // LuaObject_GetNumber
    memory<float>(ebp + 0x128) = float(fpu.pop());
    ecx = esp + 0xC38;
    memory<u8>(esp + 0x19DC) = u8(0xABu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2890);  // LuaObject_Destruct
    ecx = esp + 0x14A8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x28A3);  // LuaObject_Destruct
    push(c, game::exe::var::text::BulletFollowDistNear);  // "BulletFollowDistNear"
    edx = esp + 0xED0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x28B9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xADu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x28C8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x130) = float(fpu.pop());
    ecx = esp + 0xECC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x28E1);  // LuaObject_Destruct
    push(c, game::exe::var::text::BulletFollowDistFar);  // "BulletFollowDistFar"
    eax = esp + 0xEF8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x28F7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xAEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2906);  // LuaObject_GetNumber
    memory<float>(ebp + 0x134) = float(fpu.pop());
    ecx = esp + 0xEF4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x291F);  // LuaObject_Destruct
    push(c, game::exe::var::text::FinalDist);  // "FinalDist"
    ecx = esp + 0xF20;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2935);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xAFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2944);  // LuaObject_GetNumber
    memory<float>(ebp + 0x138) = float(fpu.pop());
    ecx = esp + 0xF1C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x295D);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombSubDistLimit);  // "BombSubDistLimit"
    edx = esp + 0xF48;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2973);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB0u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2982);  // LuaObject_GetNumber
    memory<float>(ebp + 0x13C) = float(fpu.pop());
    ecx = esp + 0xF44;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x299B);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombSubDistMin);  // "BombSubDistMin"
    eax = esp + 0xF70;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x29B1);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB1u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x29C0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x140) = float(fpu.pop());
    ecx = esp + 0xF6C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x29D9);  // LuaObject_Destruct
    push(c, game::exe::var::text::BombSubDistMul);  // "BombSubDistMul"
    ecx = esp + 0xF98;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x29EF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB2u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x29FE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x144) = float(fpu.pop());
    ecx = esp + 0xF94;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A17);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoSubDist);  // "TorpedoSubDist"
    edx = esp + 0xFC0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A2D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A3C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x148) = float(fpu.pop());
    ecx = esp + 0xFBC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A55);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoSubDist2);  // "TorpedoSubDist2"
    eax = esp + 0xFE8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A6B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A7A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14C) = float(fpu.pop());
    ecx = esp + 0xFE4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2A93);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoSubAngle);  // "TorpedoSubAngle"
    ecx = esp + 0x1010;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2AA9);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xB5u);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2AB8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x150) = float(fpu.pop());
    ecx = esp + 0x100C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2AD1);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoSubAngle2);  // "TorpedoSubAngle2"
    edx = esp + 0x1038;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2AE7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2AF6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x154) = float(fpu.pop());
    ecx = esp + 0x1034;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B0F);  // LuaObject_Destruct
    push(c, game::exe::var::text::MultiPlayer);  // "MultiPlayer"
    eax = esp + 0x1060;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B28);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xB7u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B3A);  // LuaObject_Assign
    ecx = esp + 0x105C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B4D);  // LuaObject_Destruct
    push(c, game::exe::var::text::SyncSendMul);  // "SyncSendMul"
    ecx = esp + 0x1088;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B63);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x19E0) = u8(0xB8u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B78);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x158) = float(fpu.pop());
    ecx = esp + 0x1084;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2B91);  // LuaObject_Destruct
    push(c, game::exe::var::text::SyncUploadLimitKBitPerSec);  // "SyncUploadLimitKBitPerSec"
    edx = esp + 0x10B0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2BA7);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05B54));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xB9u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2BC0);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x15C) = float(fpu.pop());
    ecx = esp + 0x10AC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2BD9);  // LuaObject_Destruct
    push(c, game::exe::var::text::CameraShake);  // "CameraShake"
    eax = esp + 0x10D8;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2BF2);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xBAu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C04);  // LuaObject_Assign
    ecx = esp + 0x10D4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C17);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollPitchMult);  // "RollPitchMult"
    ecx = esp + 0x1100;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C2D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C3C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x194) = float(fpu.pop());
    ecx = esp + 0x10FC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C55);  // LuaObject_Destruct
    push(c, game::exe::var::text::PowerMult);  // "PowerMult"
    edx = esp + 0x1128;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C6B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBCu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C7A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x198) = float(fpu.pop());
    ecx = esp + 0x1124;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2C93);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedMult);  // "SpeedMult"
    eax = esp + 0x1150;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2CA9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBDu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2CB8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x19C) = float(fpu.pop());
    ecx = esp + 0x114C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2CD1);  // LuaObject_Destruct
    push(c, game::exe::var::text::Limit);  // "Limit"
    ecx = esp + 0x1178;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2CE7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2CF6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1A0) = float(fpu.pop());
    ecx = esp + 0x1174;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D0F);  // LuaObject_Destruct
    push(c, game::exe::var::text::Ratio);  // "Ratio"
    edx = esp + 0x11A0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D25);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D34);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1A4) = float(fpu.pop());
    ecx = esp + 0x119C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D4D);  // LuaObject_Destruct
    push(c, game::exe::var::text::PauseLenMin);  // "PauseLenMin"
    eax = esp + 0x11C8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D63);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC0u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D72);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1A8) = float(fpu.pop());
    ecx = esp + 0x11C4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2D8B);  // LuaObject_Destruct
    push(c, game::exe::var::text::PauseLenMax);  // "PauseLenMax"
    ecx = esp + 0x11F0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2DA1);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2DB0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x11EC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2DC9);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShakeLenMin);  // "ShakeLenMin"
    edx = esp + 0x1218;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2DDF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC2u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2DEE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1B0) = float(fpu.pop());
    ecx = esp + 0x1214;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E07);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShakeLenMax);  // "ShakeLenMax"
    eax = esp + 0x1240;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E1D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E2C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1B4) = float(fpu.pop());
    ecx = esp + 0x123C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E45);  // LuaObject_Destruct
    push(c, game::exe::var::text::RandomLenFactor);  // "RandomLenFactor"
    ecx = esp + 0x1268;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E5B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E6A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1B8) = float(fpu.pop());
    ecx = esp + 0x1264;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E83);  // LuaObject_Destruct
    push(c, game::exe::var::text::ForceShakeLimit);  // "ForceShakeLimit"
    edx = esp + 0x1290;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2E99);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2EA8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1BC) = float(fpu.pop());
    ecx = esp + 0x128C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2EC1);  // LuaObject_Destruct
    push(c, game::exe::var::text::Wanderer);  // "Wanderer"
    eax = esp + 0x50C;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2EDA);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xC6u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2EEC);  // LuaObject_Assign
    ecx = esp + 0x508;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2EFF);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedRange);  // "SpeedRange"
    ecx = esp + 0x9E4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2F15);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x50C;
    memory<u8>(esp + 0x19E0) = u8(0xC7u);
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2F2E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2F3D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C0) = float(fpu.pop());
    ecx = esp + 0x508;
    memory<u8>(esp + 0x19DC) = u8(0xC7u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2F57);  // LuaObject_Destruct
    ecx = esp + 0x9E0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2F6A);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedRange);  // "SpeedRange"
    eax = esp + 0x1308;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2F80);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x9E4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xC9u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2F99);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2FA8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C4) = float(fpu.pop());
    ecx = esp + 0x9E0;
    memory<u8>(esp + 0x19DC) = u8(0xC9u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2FC2);  // LuaObject_Destruct
    ecx = esp + 0x1304;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2FD5);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollChangeMax);  // "RollChangeMax"
    edx = esp + 0x1330;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2FEB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x2FFA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1CC) = float(fpu.pop());
    ecx = esp + 0x132C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3013);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollChangeDecay);  // "RollChangeDecay"
    eax = esp + 0x1358;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3029);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCCu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3038);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1D0) = float(fpu.pop());
    ecx = esp + 0x1354;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3051);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollChangeChance);  // "RollChangeChance"
    ecx = esp + 0x1380;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3067);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCDu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3076);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C8) = float(fpu.pop());
    ecx = esp + 0x137C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x308F);  // LuaObject_Destruct
    push(c, game::exe::var::text::RollChangeSpeed);  // "RollChangeSpeed"
    edx = esp + 0x534;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x30A5);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xCEu);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x30B4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1D4) = float(fpu.pop());
    ecx = esp + 0x530;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x30CD);  // LuaObject_Destruct
    push(c, game::exe::var::text::TimeRange);  // "TimeRange"
    eax = esp + 0xD7C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x30E3);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x534;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xCFu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x30FC);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD0u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x310B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1D8) = float(fpu.pop());
    ecx = esp + 0x530;
    memory<u8>(esp + 0x19DC) = u8(0xCFu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3125);  // LuaObject_Destruct
    ecx = esp + 0xD78;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3138);  // LuaObject_Destruct
    push(c, game::exe::var::text::TimeRange);  // "TimeRange"
    edx = esp + 0x13F8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x314E);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xD7C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xD1u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3167);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD2u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3176);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1DC) = float(fpu.pop());
    ecx = esp + 0xD78;
    memory<u8>(esp + 0x19DC) = u8(0xD1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3190);  // LuaObject_Destruct
    ecx = esp + 0x13F4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x31A3);  // LuaObject_Destruct
    push(c, game::exe::var::text::ChangeMul);  // "ChangeMul"
    edx = esp + 0x1420;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x31B9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x31C8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1E4) = float(fpu.pop());
    ecx = esp + 0x141C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x31E1);  // LuaObject_Destruct
    push(c, game::exe::var::text::AccelMax);  // "AccelMax"
    eax = esp + 0x1448;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x31F7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3206);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1E8) = float(fpu.pop());
    ecx = esp + 0x1444;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x321F);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedMax);  // "SpeedMax"
    ecx = esp + 0x1470;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3235);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3244);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1EC) = float(fpu.pop());
    ecx = esp + 0x146C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x325D);  // LuaObject_Destruct
    push(c, game::exe::var::text::OffsetMax);  // "OffsetMax"
    edx = esp + 0x1498;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3273);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD6u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3282);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1E0) = float(fpu.pop());
    ecx = esp + 0x1494;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x329B);  // LuaObject_Destruct
    push(c, game::exe::var::text::AccelDecayTime);  // "AccelDecayTime"
    eax = esp + 0x14C0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x32B1);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x32C0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1F0) = float(fpu.pop());
    ecx = esp + 0x14BC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x32D9);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedDecayTime);  // "SpeedDecayTime"
    ecx = esp + 0x14E8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x32EF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD8u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x32FE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1F4) = float(fpu.pop());
    ecx = esp + 0x14E4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3317);  // LuaObject_Destruct
    push(c, game::exe::var::text::OffsetDecayTime);  // "OffsetDecayTime"
    edx = esp + 0xEE4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x332D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD9u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x333C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1F8) = float(fpu.pop());
    ecx = esp + 0xEE0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3355);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneDecalMul);  // "SmallPlaneDecalMul"
    eax = esp + 0x1204;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x336B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDAu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x337A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1FC) = float(fpu.pop());
    ecx = esp + 0x1200;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3393);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneRollDecayMul);  // "SmallPlaneRollDecayMul"
    ecx = esp + 0xF0C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x33A9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDBu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x33B8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x200) = float(fpu.pop());
    ecx = esp + 0xF08;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x33D1);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneAccelMul);  // "SmallPlaneAccelMul"
    edx = esp + 0x1394;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x33E7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDCu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x33F6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x204) = float(fpu.pop());
    ecx = esp + 0x1390;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x340F);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneTimeMul);  // "SmallPlaneTimeMul"
    eax = esp + 0xF34;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3425);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDDu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3434);  // LuaObject_GetNumber
    memory<float>(ebp + 0x208) = float(fpu.pop());
    ecx = esp + 0xF30;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x344D);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallPlaneOffsetMul);  // "SmallPlaneOffsetMul"
    ecx = esp + 0x122C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3463);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3472);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20C) = float(fpu.pop());
    ecx = esp + 0x1228;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x348B);  // LuaObject_Destruct
    push(c, game::exe::var::text::Rotor);  // "Rotor"
    edx = esp + 0xF5C;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x34A4);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xDFu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x34B6);  // LuaObject_Assign
    ecx = esp + 0xF58;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x34C9);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedBase);  // "SpeedBase"
    eax = esp + 0x145C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x34DF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE0u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x34EE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x160) = float(fpu.pop());
    ecx = esp + 0x1458;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3507);  // LuaObject_Destruct
    push(c, game::exe::var::text::StillMultiplier);  // "StillMultiplier"
    ecx = esp + 0xF84;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x351D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE1u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x352C);  // LuaObject_GetNumber
    ecx = esp + 0xF80;
    memory<float>(ebp + 0x164) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3545);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpeedRandom);  // "SpeedRandom"
    edx = esp + 0x1254;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x355B);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE2u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x356A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x168) = float(fpu.pop());
    ecx = esp + 0x1250;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3583);  // LuaObject_Destruct
    push(c, game::exe::var::text::StillOnlySpeed);  // "StillOnlySpeed"
    eax = esp + 0xFAC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x3599);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x35A8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x16C) = float(fpu.pop());
    ecx = esp + 0xFA8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x35C1);  // LuaObject_Destruct
    push(c, game::exe::var::text::BlurredOnlySpeed);  // "BlurredOnlySpeed"
    ecx = esp + 0x13BC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x35D7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE4u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x35E6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x170) = float(fpu.pop());
    ecx = esp + 0x13B8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x35FF);  // LuaObject_Destruct
    push(c, game::exe::var::text::IdlePowerSpeed);  // "IdlePowerSpeed"
    edx = esp + 0xFD4;
    push(c, edx);
    ecx = esp + 0x18;
}
}
