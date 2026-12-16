// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
// part 2 of enter_7E2A20 (tools/build/split_generated.py): runs after part 1
void enter_7E2A20_part2(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xCA4);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxDownPitch);  // "MaxDownPitch"
    ecx = esp + 0x458;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xCBA);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xCC9);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2B8) = float(fpu.pop());
    ecx = esp + 0x454;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xCE3);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxUpPitch);  // "MaxUpPitch"
    edx = esp + 0x480;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xCF9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xD08);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2BC) = float(fpu.pop());
    ecx = esp + 0x47C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xD22);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxRoll);  // "MaxRoll"
    eax = esp + 0x548;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xD38);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xD47);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C0) = float(fpu.pop());
    ecx = esp + 0x544;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xD61);  // LuaObject_Destruct
    push(c, game::exe::var::text::YawControlFactor);  // "YawControlFactor"
    ecx = esp + 0x570;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xD77);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x40u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xD86);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C4) = float(fpu.pop());
    ecx = esp + 0x56C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xDA0);  // LuaObject_Destruct
    push(c, game::exe::var::text::NormalYawControlSpd);  // "NormalYawControlSpd"
    edx = esp + 0x5C0;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xDB6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x41u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xDC5);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C8) = float(fpu.pop());
    ecx = esp + 0x5BC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xDDF);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxYawControlSpd);  // "MaxYawControlSpd"
    eax = esp + 0x5E8;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xDF5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x42u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE04);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2CC) = float(fpu.pop());
    ecx = esp + 0x5E4;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE1E);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxYawControl);  // "MaxYawControl"
    ecx = esp + 0x610;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE34);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x43u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE43);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2D0) = float(fpu.pop());
    ecx = esp + 0x60C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE5D);  // LuaObject_Destruct
    push(c, game::exe::var::text::DecelSpeed);  // "DecelSpeed"
    edx = esp + 0x638;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE73);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x44u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE82);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    ecx = esp + 0x634;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xE9A);  // LuaObject_Destruct
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    push(c, game::exe::var::text::LiftDepthRatio);  // "LiftDepthRatio"
    fpu.push(1.0);
    eax = esp + 0x688;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    push(c, eax);
    ecx = esp + 0x40;
    memory<float>(ebp + 0x2E0) = float(fpu.pop());
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xEC0);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x45u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xECF);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2D8) = float(fpu.pop());
    ecx = esp + 0x684;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xEE9);  // LuaObject_Destruct
    push(c, game::exe::var::text::LiftMax);  // "LiftMax"
    ecx = esp + 0x6B0;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xEFF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x46u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF0E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2DC) = float(fpu.pop());
    ecx = esp + 0x6AC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF28);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxDepth);  // "MaxDepth"
    edx = esp + 0x8E0;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF3E);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x47u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF4D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2D4) = float(fpu.pop());
    ecx = esp + 0x8DC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF67);  // LuaObject_Destruct
    push(c, game::exe::var::text::SideDragRatio);  // "SideDragRatio"
    eax = esp + 0x908;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF7D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x48u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xF8C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2E4) = float(fpu.pop());
    ecx = esp + 0x904;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xFA6);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxSideDrag);  // "MaxSideDrag"
    ecx = esp + 0x930;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xFBC);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x49u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xFCB);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2E8) = float(fpu.pop());
    ecx = esp + 0x92C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xFE5);  // LuaObject_Destruct
    push(c, game::exe::var::text::TakeOffMaxLength);  // "TakeOffMaxLength"
    edx = esp + 0x958;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0xFFB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x100A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2F4) = float(fpu.pop());
    ecx = esp + 0x954;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1024);  // LuaObject_Destruct
    push(c, game::exe::var::text::TakeOffMinLength);  // "TakeOffMinLength"
    eax = esp + 0xC00;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x103A);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1049);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2F8) = float(fpu.pop());
    ecx = esp + 0xBFC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1063);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinDragSpd);  // "MinDragSpd"
    ecx = esp + 0xC28;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1079);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1088);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2FC) = float(fpu.pop());
    ecx = esp + 0xC24;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x10A2);  // LuaObject_Destruct
    push(c, game::exe::var::text::LiftBeginDiveMul);  // "LiftBeginDiveMul"
    edx = esp + 0x2DC;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x10B8);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x10C7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x300) = float(fpu.pop());
    ecx = esp + 0x2D8;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x10E1);  // LuaObject_Destruct
    push(c, game::exe::var::text::LiftRotateMax);  // "LiftRotateMax"
    eax = esp + 0x8CC;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x10F7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1106);  // LuaObject_GetNumber
    memory<float>(ebp + 0x304) = float(fpu.pop());
    ecx = esp + 0x8C8;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1120);  // LuaObject_Destruct
    push(c, game::exe::var::text::LiftRotateDepthRatio);  // "LiftRotateDepthRatio"
    ecx = esp + 0x304;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1136);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1145);  // LuaObject_GetNumber
    memory<float>(ebp + 0x308) = float(fpu.pop());
    ecx = esp + 0x300;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x115F);  // LuaObject_Destruct
    push(c, game::exe::var::text::LiftRotateAngleRatio);  // "LiftRotateAngleRatio"
    edx = esp + 0xBC4;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1175);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x50u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1184);  // LuaObject_GetNumber
    memory<float>(ebp + 0x30C) = float(fpu.pop());
    ecx = esp + 0xBC0;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x119E);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxCtrlAngle);  // "MaxCtrlAngle"
    eax = esp + 0x1FC;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x11B4);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x51u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x11C3);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x60) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x1F8;
    memory<u32>(ebp + 0x2EC) = x0.u[0];
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x11F3);  // LuaObject_Destruct
    push(c, game::exe::var::text::MinCtrlAngle);  // "MinCtrlAngle"
    ecx = esp + 0x260;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1209);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x52u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1218);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x60) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x25C;
    memory<u32>(ebp + 0x2F0) = x0.u[0];
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1248);  // LuaObject_Destruct
    ecx = esp + 0x38;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1258);  // LuaObject_Destruct
    push(c, game::exe::var::text::RotationFactors);  // "RotationFactors"
    edx = esp + 0xD0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x126E);  // LuaObject_GetByName
    push(c, game::exe::var::rdata::rdata_CE608C);
    eax = esp + 0x32C;
    push(c, eax);
    ecx = esp + 0xD4;
    memory<u8>(esp + 0x19E4) = u8(0x53u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x128F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x54u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x129E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x21C) = float(fpu.pop());
    ecx = esp + 0x328;
    memory<u8>(esp + 0x19DC) = u8(0x53u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x12B8);  // LuaObject_Destruct
    push(c, game::exe::var::rdata::rdata_CE60E4);
    ecx = esp + 0x8F4;
    push(c, ecx);
    ecx = esp + 0xD4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x12D1);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x55u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x12E0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x220) = float(fpu.pop());
    ecx = esp + 0x8F0;
    memory<u8>(esp + 0x19DC) = u8(0x53u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x12FA);  // LuaObject_Destruct
    push(c, game::exe::var::rdata::rdata_D08204);
    edx = esp + 0x354;
    push(c, edx);
    ecx = esp + 0xD4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1313);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x56u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1322);  // LuaObject_GetNumber
    memory<float>(ebp + 0x224) = float(fpu.pop());
    ecx = esp + 0x350;
    memory<u8>(esp + 0x19DC) = u8(0x53u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x133C);  // LuaObject_Destruct
    ecx = esp + 0xCC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x134F);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpdMultipliers);  // "SpdMultipliers"
    eax = esp + 0x6C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1362);  // LuaObject_GetByName
    push(c, game::exe::var::text::StallRangeMin);  // "StallRangeMin"
    ecx = esp + 0xDF4;
    push(c, ecx);
    ecx = esp + 0x70;
    memory<u8>(esp + 0x19E4) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1380);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x58u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x138F);  // LuaObject_GetNumber
    memory<float>(ebp + 0x22C) = float(fpu.pop());
    ecx = esp + 0xDF0;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x13A9);  // LuaObject_Destruct
    push(c, game::exe::var::text::StallRangeMax);  // "StallRangeMax"
    edx = esp + 0x37C;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x13BF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x59u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x13CE);  // LuaObject_GetNumber
    memory<float>(ebp + 0x230) = float(fpu.pop());
    ecx = esp + 0x378;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x13E8);  // LuaObject_Destruct
    push(c, game::exe::var::text::StallOffPitch);  // "StallOffPitch"
    eax = esp + 0x91C;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x13FE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x140D);  // LuaObject_GetNumber
    memory<float>(ebp + 0x234) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    ecx = esp + 0x918;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1427);  // LuaObject_Destruct
    push(c, game::exe::var::text::StallOnPitch);  // "StallOnPitch"
    ecx = esp + 0x3A4;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x143D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x144C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x238) = float(fpu.pop());
    ecx = esp + 0x3A0;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1466);  // LuaObject_Destruct
    push(c, game::exe::var::text::ControlRangeMin);  // "ControlRangeMin"
    edx = esp + 0xBEC;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x147C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x148B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x23C) = float(fpu.pop());
    ecx = esp + 0xBE8;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x14A5);  // LuaObject_Destruct
    push(c, game::exe::var::text::ControlRangeMax);  // "ControlRangeMax"
    eax = esp + 0x3CC;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x14BB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x14CA);  // LuaObject_GetNumber
    memory<float>(ebp + 0x240) = float(fpu.pop());
    ecx = esp + 0x3C8;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x14E4);  // LuaObject_Destruct
    push(c, game::exe::var::text::DragRangeMin);  // "DragRangeMin"
    ecx = esp + 0x944;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x14FA);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1509);  // LuaObject_GetNumber
    memory<float>(ebp + 0x244) = float(fpu.pop());
    ecx = esp + 0x940;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1523);  // LuaObject_Destruct
    push(c, game::exe::var::text::DragRangeMax);  // "DragRangeMax"
    edx = esp + 0x3F4;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1539);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1548);  // LuaObject_GetNumber
    memory<float>(ebp + 0x248) = float(fpu.pop());
    ecx = esp + 0x3F0;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1562);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelFlight);  // "LevelFlight"
    eax = esp + 0xD54;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1578);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x60u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1587);  // LuaObject_GetNumber
    memory<float>(ebp + 0x24C) = float(fpu.pop());
    ecx = esp + 0xD50;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x15A1);  // LuaObject_Destruct
    push(c, game::exe::var::text::TurboMultiplier);  // "TurboMultiplier"
    ecx = esp + 0x41C;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x15B7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x61u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x15C6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x330) = float(fpu.pop());
    ecx = esp + 0x418;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x15E0);  // LuaObject_Destruct
    push(c, game::exe::var::text::NewTravelSpeedMul);  // "NewTravelSpeedMul"
    edx = esp + 0x96C;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x15F6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x62u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1605);  // LuaObject_GetNumber
    memory<float>(ebp + 0x334) = float(fpu.pop());
    ecx = esp + 0x968;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x161F);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBombSlowMul);  // "DiveBombSlowMul"
    eax = esp + 0x444;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1635);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x63u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1644);  // LuaObject_GetNumber
    memory<float>(ebp + 0x338) = float(fpu.pop());
    ecx = esp + 0x440;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x165E);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoBombSlowMul);  // "TorpedoBombSlowMul"
    ecx = esp + 0xC14;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1674);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x64u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1683);  // LuaObject_GetNumber
    memory<float>(ebp + 0x33C) = float(fpu.pop());
    ecx = esp + 0xC10;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x169D);  // LuaObject_Destruct
    push(c, game::exe::var::text::DepthChargeSlowMul);  // "DepthChargeSlowMul"
    edx = esp + 0x46C;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x16B3);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x65u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x16C2);  // LuaObject_GetNumber
    memory<float>(ebp + 0x340) = float(fpu.pop());
    ecx = esp + 0x468;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x16DC);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelBombSlowMul);  // "LevelBombSlowMul"
    eax = esp + 0xBC;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x16F2);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x66u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1701);  // LuaObject_GetNumber
    memory<float>(ebp + 0x344) = float(fpu.pop());
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x171B);  // LuaObject_Destruct
    fpu.push(memory<float>(ebp + 0x23C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x240));
    fpu.push(memory<float>(esp + 0x24));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B58));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x230));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF87C0));
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x24C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A390));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu.push(memory<float>(esp + 0x60));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E4197;
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    goto at7E419D;
at7E4197:
    { const u32 bits = memory<u32>(esp + 0x64); x0 = {}; x0.u[0] = bits; }
at7E419D:
    fpu.push(memory<float>(esp + 0x24));
    memory<u32>(esp + 0x64) = x0.u[0];
    fpu.push(memory<float>(esp + 0x64));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7E41B7;
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at7E41B7:
    fpu.push(memory<float>(ebp + 0x24C));
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7E41DB;
    { const u32 bits = memory<u32>(esp + 0x64); x0 = {}; x0.u[0] = bits; }
at7E41DB:
    ecx = esp + 0x68;
    memory<u32>(ebp + 0x28C) = x0.u[0];
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x17D3);  // LuaObject_Destruct
    push(c, game::exe::var::text::DeathModeChances);  // "DeathModeChances"
    ecx = esp + 0xBC;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x17EC);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0x67u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x17FE);  // LuaObject_Assign
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1811);  // LuaObject_Destruct
    push(c, game::exe::var::text::Explodetoparts);  // "Explodetoparts"
    edx = esp + 0x46C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1827);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x68u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1836);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20) = float(fpu.pop());
    ecx = esp + 0x468;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x184C);  // LuaObject_Destruct
    push(c, game::exe::var::text::Explosion);  // "Explosion"
    eax = esp + 0xC14;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1862);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x69u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1871);  // LuaObject_GetNumber
    memory<float>(ebp + 0x10) = float(fpu.pop());
    ecx = esp + 0xC10;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1887);  // LuaObject_Destruct
    push(c, game::exe::var::text::Explosion_delayed);  // "Explosion_delayed"
    ecx = esp + 0x444;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x189D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x18AC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14) = float(fpu.pop());
    ecx = esp + 0x440;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x18C2);  // LuaObject_Destruct
    push(c, game::exe::var::text::Powerloss);  // "Powerloss"
    edx = esp + 0x96C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x18D8);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x18E7);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C) = float(fpu.pop());
    ecx = esp + 0x968;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x18FD);  // LuaObject_Destruct
    push(c, game::exe::var::text::Spinning);  // "Spinning"
    eax = esp + 0x41C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1913);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1922);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0x418;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1938);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneCamera);  // "PlaneCamera"
    ecx = esp + 0xD54;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1951);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0x6Du);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1963);  // LuaObject_Assign
    ecx = esp + 0xD50;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1976);  // LuaObject_Destruct
    push(c, game::exe::var::text::ZRotMul);  // "ZRotMul"
    edx = esp + 0x3F4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x198C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x199B);  // LuaObject_GetNumber
    memory<float>(ebp + 0x54) = float(fpu.pop());
    ecx = esp + 0x3F0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x19B1);  // LuaObject_Destruct
    push(c, game::exe::var::text::ZRotSmoothRate);  // "ZRotSmoothRate"
    eax = esp + 0x944;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x19C7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x19D6);  // LuaObject_GetNumber
    memory<float>(ebp + 0x58) = float(fpu.pop());
    ecx = esp + 0x940;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x19EC);  // LuaObject_Destruct
    push(c, game::exe::var::text::XDistMul);  // "XDistMul"
    ecx = esp + 0x3CC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A02);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x70u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A11);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C) = float(fpu.pop());
    ecx = esp + 0x3C8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A27);  // LuaObject_Destruct
    push(c, game::exe::var::text::XDistSmoothRate);  // "XDistSmoothRate"
    edx = esp + 0xBEC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A3D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x71u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A4C);  // LuaObject_GetNumber
    memory<float>(ebp + 0x60) = float(fpu.pop());
    ecx = esp + 0xBE8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A62);  // LuaObject_Destruct
    push(c, game::exe::var::text::YDistMul);  // "YDistMul"
    eax = esp + 0x3A4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals + 0x1A78);  // LuaObject_GetByName
}
}
