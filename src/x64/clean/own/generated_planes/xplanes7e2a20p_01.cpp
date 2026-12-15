// xplanes7e2a20p_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e2a20p_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes7e2a20p {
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
    push(c, 0xC8F12Bu);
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
    memory<u32>(ebp) = 0xD08628u;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x1A08);
    eax = memory<u32>(ecx + 4);
    esi = 0;
    push(c, eax);
    ecx = esp + 0x10C;
    memory<u32>(esp + 0x19E0) = esi;
    enter(c, esp, 0x8875F0u, 0x7E2A77u);  // LuaScriptOverrideList_Construct
    ecx = esp + 0x150C;
    memory<u8>(esp + 0x19DC) = u8(1);
    enter(c, esp, 0xB66BD0u, 0x7E2A8Bu);  // LuaStateOwner_Construct
    push(c, 0x41u);
    ecx = esp + 0x1510;
    memory<u8>(esp + 0x19E0) = u8(2);
    enter(c, esp, 0xB6A020u, 0x7E2AA1u);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = esi;
    memory<u32>(esp + 0x30) = esi;
    enter(c, esp, 0x41DD40u, 0x7E2AB6u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == esi) goto at7E2AD4;
    edx = memory<u32>(esp + 0x24);
    edx += 1;
    push(c, edx);
    push(c, 0xCE7CBCu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x7E2AD1u);  // _memcpy
    esp += 0xCu;
at7E2AD4:
    push(c, esi);
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x1514;
    memory<u8>(esp + 0x19E4) = u8(3);
    enter(c, esp, 0xB69D40u, 0x7E2AEEu);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x19DC) = u8(2);
    if (zero) goto at7E2B15;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x7E2B0Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7E2B15u);  // SizedStoragePool_ReturnBlock
at7E2B15:
    push(c, 1);
    push(c, 0x23u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = esi;
    memory<u32>(esp + 0x30) = esi;
    enter(c, esp, 0x41DD40u, 0x7E2B2Au);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == esi) goto at7E2B48;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD08604u);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x7E2B45u);  // _memcpy
    esp += 0xCu;
at7E2B48:
    push(c, esi);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x1514;
    memory<u8>(esp + 0x19E4) = u8(4);
    enter(c, esp, 0xB69D40u, 0x7E2B62u);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x19DC) = u8(2);
    if (zero) goto at7E2B89;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x7E2B82u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x7E2B89u);  // SizedStoragePool_ReturnBlock
at7E2B89:
    eax = esp + 0x10C0;
    push(c, eax);
    ecx = esp + 0x1510;
    enter(c, esp, 0xB67980u, 0x7E2B9Du);  // LuaStateOwner_GetGlobals
    push(c, 0xD085F4u);  // "PlaneGlobals"
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(5);
    enter(c, esp, 0xB67800u, 0x7E2BB9u);  // LuaObject_GetByName
    ecx = esp + 0x10C0;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, 0xB67700u, 0x7E2BCDu);  // LuaObject_Destruct
    push(c, 0xD085E0u);  // "CloseToCameraDist"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E2BE3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(8);
    enter(c, esp, 0xB66270u, 0x7E2BF2u);  // LuaObject_GetNumber
    memory<float>(ebp + 4) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, 0xB67700u, 0x7E2C06u);  // LuaObject_Destruct
    push(c, 0xD085CCu);  // "MoveDetailLODError"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E2C1Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(9);
    enter(c, esp, 0xB66270u, 0x7E2C2Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 8) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, 0xB67700u, 0x7E2C3Fu);  // LuaObject_Destruct
    push(c, 0xD085B8u);  // "MoveDetailRadius"
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E2C55u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xAu);
    enter(c, esp, 0xB66270u, 0x7E2C64u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, 0xB67700u, 0x7E2C78u);  // LuaObject_Destruct
    push(c, 0xD085B0u);  // "Pilot"
    edx = esp + 0xA8;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E2C91u);  // LuaObject_GetByName
    ecx = esp + 0x10;
    memory<u8>(esp + 0x19DC) = u8(0xBu);
    enter(c, esp, 0xB65F50u, 0x7E2CA2u);  // LuaObject_Construct
    push(c, 0xD085A4u);  // "Dynamics"
    eax = esp + 0x28;
    ebx = 0xCu;
    push(c, eax);
    ecx = esp + 0x98;
    memory<u8>(esp + 0x19E4) = u8(u8(ebx));
    enter(c, esp, 0xB67800u, 0x7E2CC4u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xDu);
    enter(c, esp, 0xB67690u, 0x7E2CD6u);  // LuaObject_Assign
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2CE6u);  // LuaObject_Destruct
    push(c, 0xD0859Cu);  // "Ceiling"
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2CF9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEu);
    esi = ebp + 0x210;
    enter(c, esp, 0xB66270u, 0x7E2D0Eu);  // LuaObject_GetNumber
    memory<float>(esi) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2D20u);  // LuaObject_Destruct
    push(c, 0xD0858Cu);  // "CeilingForce"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2D33u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFu);
    enter(c, esp, 0xB66270u, 0x7E2D42u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x214) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2D58u);  // LuaObject_Destruct
    push(c, 0xD0857Cu);  // "RotationLimit"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2D6Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x10u);
    enter(c, esp, 0xB66290u, 0x7E2D7Au);  // LuaObject_GetInteger
    ecx = esp + 0x24;
    memory<u32>(ebp + 0x218) = eax;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2D90u);  // LuaObject_Destruct
    push(c, 0xD0856Cu);  // "DragFuncPower"
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2DA3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x11u);
    enter(c, esp, 0xB66270u, 0x7E2DB2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x228) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2DC8u);  // LuaObject_Destruct
    push(c, 0xD0855Cu);  // "WheelFriction"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2DDBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x12u);
    enter(c, esp, 0xB66270u, 0x7E2DEAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x290) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2E00u);  // LuaObject_Destruct
    push(c, 0xD08548u);  // "WheelFrictionSpeed"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2E13u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x13u);
    enter(c, esp, 0xB67720u, 0x7E2E29u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x14u);
    enter(c, esp, 0xB66270u, 0x7E2E38u);  // LuaObject_GetNumber
    ecx = esp + 0x24;
    memory<float>(ebp + 0x294) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(0x13u);
    enter(c, esp, 0xB67700u, 0x7E2E4Fu);  // LuaObject_Destruct
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2E5Fu);  // LuaObject_Destruct
    push(c, 0xD08548u);  // "WheelFrictionSpeed"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2E72u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x15u);
    enter(c, esp, 0xB67720u, 0x7E2E88u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x16u);
    enter(c, esp, 0xB66270u, 0x7E2E97u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x298) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x15u);
    enter(c, esp, 0xB67700u, 0x7E2EAEu);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2EBEu);  // LuaObject_Destruct
    push(c, 0xD08534u);  // "WheelFrictionAccel"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2ED1u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x17u);
    enter(c, esp, 0xB67720u, 0x7E2EE7u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x18u);
    enter(c, esp, 0xB66270u, 0x7E2EF6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x29C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x17u);
    enter(c, esp, 0xB67700u, 0x7E2F0Du);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2F1Du);  // LuaObject_Destruct
    push(c, 0xD08534u);  // "WheelFrictionAccel"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2F30u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x19u);
    enter(c, esp, 0xB67720u, 0x7E2F46u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Au);
    enter(c, esp, 0xB66270u, 0x7E2F55u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2A0) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x19u);
    enter(c, esp, 0xB67700u, 0x7E2F6Cu);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2F7Cu);  // LuaObject_Destruct
    push(c, 0xD0851Cu);  // "RunwaySmoothStrength"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2F8Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Bu);
    enter(c, esp, 0xB66270u, 0x7E2F9Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2A4) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E2FB4u);  // LuaObject_Destruct
    push(c, 0xD08504u);  // "RunwayYawTurnSpdLimit"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E2FC7u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x1Cu);
    enter(c, esp, 0xB67720u, 0x7E2FDDu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Du);
    enter(c, esp, 0xB66270u, 0x7E2FECu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2A8) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x1Cu);
    enter(c, esp, 0xB67700u, 0x7E3003u);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3013u);  // LuaObject_Destruct
    push(c, 0xD08504u);  // "RunwayYawTurnSpdLimit"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E3026u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x1Eu);
    enter(c, esp, 0xB67720u, 0x7E303Cu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x1Fu);
    enter(c, esp, 0xB66270u, 0x7E304Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2AC) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x1Eu);
    enter(c, esp, 0xB67700u, 0x7E3062u);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3072u);  // LuaObject_Destruct
    push(c, 0xD084F0u);  // "RunwayYawTurnSpdMul"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E3085u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x20u);
    enter(c, esp, 0xB66270u, 0x7E3094u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2B0) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E30AAu);  // LuaObject_Destruct
    push(c, 0xD084E4u);  // "DeadMeat"
    eax = esp + 0x28;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E30BDu);  // LuaObject_GetByName
    push(c, 0xD084D8u);  // "RotationMin"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x19E4) = u8(0x21u);
    enter(c, esp, 0xB67800u, 0x7E30D8u);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x22u);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E30E7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x250) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E30FEu);  // LuaObject_Destruct
    push(c, 0xD084D8u);  // "RotationMin"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E3111u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x23u);
    enter(c, esp, 0xB66270u, 0x7E3120u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x254) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E3137u);  // LuaObject_Destruct
    push(c, 0xD084D0u);  // "RollMul"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E314Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x24u);
    enter(c, esp, 0xB66270u, 0x7E3159u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x260) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E3170u);  // LuaObject_Destruct
    push(c, 0xD084C4u);  // "RollMulTime"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E3183u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x25u);
    enter(c, esp, 0xB66270u, 0x7E3192u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x25C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E31A9u);  // LuaObject_Destruct
    push(c, 0xD084B4u);  // "LostDragTime"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E31BCu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x26u);
    enter(c, esp, 0xB66270u, 0x7E31CBu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x264) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E31E2u);  // LuaObject_Destruct
    push(c, 0xD084A4u);  // "ExtraGravityMul"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E31F5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x27u);
    enter(c, esp, 0xB66270u, 0x7E3204u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x268) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E321Bu);  // LuaObject_Destruct
    push(c, 0xD08494u);  // "SpinStallMul"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E322Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x28u);
    enter(c, esp, 0xB66270u, 0x7E323Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x26C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E3254u);  // LuaObject_Destruct
    push(c, 0xD08480u);  // "SpinStallMulTime"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E3267u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x29u);
    enter(c, esp, 0xB66270u, 0x7E3276u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x270) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E328Du);  // LuaObject_Destruct
    push(c, 0xD0846Cu);  // "SpinStallMulOnPitch"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E32A0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Au);
    enter(c, esp, 0xB66270u, 0x7E32AFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x274) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E32C6u);  // LuaObject_Destruct
    push(c, 0xD08454u);  // "SpinStallMulOffPitch"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E32D9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Bu);
    enter(c, esp, 0xB66270u, 0x7E32E8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x278) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E32FFu);  // LuaObject_Destruct
    push(c, 0xD08448u);  // "StallMul"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E3312u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Cu);
    enter(c, esp, 0xB66270u, 0x7E3321u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x27C) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E3338u);  // LuaObject_Destruct
    push(c, 0xD08438u);  // "StallMulTime"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E334Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Du);
    enter(c, esp, 0xB66270u, 0x7E335Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x280) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E3371u);  // LuaObject_Destruct
    push(c, 0xD08428u);  // "StallMulOnPitch"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E3384u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Eu);
    enter(c, esp, 0xB66270u, 0x7E3393u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x284) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E33AAu);  // LuaObject_Destruct
    push(c, 0xD08414u);  // "StallMulOffPitch"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E33BDu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Fu);
    enter(c, esp, 0xB66270u, 0x7E33CCu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x288) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E33E3u);  // LuaObject_Destruct
    push(c, 0xD08408u);  // "SpinRollSpd"
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67800u, 0x7E33F6u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x30u);
    enter(c, esp, 0xB66270u, 0x7E3405u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x258) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0x7E341Cu);  // LuaObject_Destruct
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E342Cu);  // LuaObject_Destruct
    push(c, 0xD083F8u);  // "MaxDragSpdMul"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E343Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x31u);
    enter(c, esp, 0xB66270u, 0x7E344Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x310) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3464u);  // LuaObject_Destruct
    push(c, 0xD083E8u);  // "MinDragSpdMul"
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E3477u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x32u);
    enter(c, esp, 0xB66270u, 0x7E3486u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x314) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E349Cu);  // LuaObject_Destruct
    push(c, 0xD083D8u);  // "MaxDragPitch"
    eax = esp + 0x55C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E34B2u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x33u);
    enter(c, esp, 0xB66270u, 0x7E34C1u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x318) = float(fpu.pop());
    ecx = esp + 0x558;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E34DAu);  // LuaObject_Destruct
    push(c, 0xD083C8u);  // "AccelCheatMul"
    ecx = esp + 0xAFC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E34F0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x34u);
    enter(c, esp, 0xB66270u, 0x7E34FFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x31C) = float(fpu.pop());
    ecx = esp + 0xAF8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3518u);  // LuaObject_Destruct
    push(c, 0xD083B4u);  // "AccelCheatMulMul"
    edx = esp + 0x994;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E352Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x35u);
    enter(c, esp, 0xB66270u, 0x7E353Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x320) = float(fpu.pop());
    ecx = esp + 0x990;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3556u);  // LuaObject_Destruct
    push(c, 0xD083A0u);  // "AccelCheatFallMul"
    eax = esp + 0x288;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E356Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x36u);
    enter(c, esp, 0xB66270u, 0x7E357Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x324) = float(fpu.pop());
    ecx = esp + 0x284;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3594u);  // LuaObject_Destruct
    push(c, 0xD08384u);  // "AccelCheatFallPitchRange"
    ecx = esp + 0x134;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E35AAu);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x288;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x37u);
    enter(c, esp, 0xB67720u, 0x7E35C3u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x38u);
    enter(c, esp, 0xB66270u, 0x7E35D2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x328) = float(fpu.pop());
    ecx = esp + 0x284;
    memory<u8>(esp + 0x19DC) = u8(0x37u);
    enter(c, esp, 0xB67700u, 0x7E35ECu);  // LuaObject_Destruct
    ecx = esp + 0x130;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E35FFu);  // LuaObject_Destruct
    push(c, 0xD08384u);  // "AccelCheatFallPitchRange"
    eax = esp + 0x2C8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E3615u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x134;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x39u);
    enter(c, esp, 0xB67720u, 0x7E362Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Au);
    enter(c, esp, 0xB66270u, 0x7E363Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x32C) = float(fpu.pop());
    ecx = esp + 0x130;
    memory<u8>(esp + 0x19DC) = u8(0x39u);
    enter(c, esp, 0xB67700u, 0x7E3657u);  // LuaObject_Destruct
    ecx = esp + 0x2C4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E366Au);  // LuaObject_Destruct
    push(c, 0xD05E44u);  // "Water"
    edx = esp + 0x3C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E367Du);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    push(c, 0xD0837Cu);  // "MaxVSpd"
    eax = esp + 0x2F0;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E369Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Cu);
    enter(c, esp, 0xB66270u, 0x7E36AAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2B4) = float(fpu.pop());
    ecx = esp + 0x2EC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E36C4u);  // LuaObject_Destruct
    push(c, 0xD0836Cu);  // "MaxDownPitch"
    ecx = esp + 0x458;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E36DAu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Du);
    enter(c, esp, 0xB66270u, 0x7E36E9u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2B8) = float(fpu.pop());
    ecx = esp + 0x454;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3703u);  // LuaObject_Destruct
    push(c, 0xD08360u);  // "MaxUpPitch"
    edx = esp + 0x480;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3719u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Eu);
    enter(c, esp, 0xB66270u, 0x7E3728u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2BC) = float(fpu.pop());
    ecx = esp + 0x47C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3742u);  // LuaObject_Destruct
    push(c, 0xD08358u);  // "MaxRoll"
    eax = esp + 0x548;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3758u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Fu);
    enter(c, esp, 0xB66270u, 0x7E3767u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C0) = float(fpu.pop());
    ecx = esp + 0x544;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3781u);  // LuaObject_Destruct
    push(c, 0xD08344u);  // "YawControlFactor"
    ecx = esp + 0x570;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3797u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x40u);
    enter(c, esp, 0xB66270u, 0x7E37A6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C4) = float(fpu.pop());
    ecx = esp + 0x56C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E37C0u);  // LuaObject_Destruct
    push(c, 0xD08330u);  // "NormalYawControlSpd"
    edx = esp + 0x5C0;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E37D6u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x41u);
    enter(c, esp, 0xB66270u, 0x7E37E5u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C8) = float(fpu.pop());
    ecx = esp + 0x5BC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E37FFu);  // LuaObject_Destruct
    push(c, 0xD0831Cu);  // "MaxYawControlSpd"
    eax = esp + 0x5E8;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3815u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x42u);
    enter(c, esp, 0xB66270u, 0x7E3824u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2CC) = float(fpu.pop());
    ecx = esp + 0x5E4;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E383Eu);  // LuaObject_Destruct
    push(c, 0xD0830Cu);  // "MaxYawControl"
    ecx = esp + 0x610;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3854u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x43u);
    enter(c, esp, 0xB66270u, 0x7E3863u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2D0) = float(fpu.pop());
    ecx = esp + 0x60C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E387Du);  // LuaObject_Destruct
    push(c, 0xD08300u);  // "DecelSpeed"
    edx = esp + 0x638;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3893u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x44u);
    enter(c, esp, 0xB66270u, 0x7E38A2u);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    ecx = esp + 0x634;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E38BAu);  // LuaObject_Destruct
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    push(c, 0xD082F0u);  // "LiftDepthRatio"
    fpu.push(1.0);
    eax = esp + 0x688;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    push(c, eax);
    ecx = esp + 0x40;
    memory<float>(ebp + 0x2E0) = float(fpu.pop());
    enter(c, esp, 0xB67800u, 0x7E38E0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x45u);
    enter(c, esp, 0xB66270u, 0x7E38EFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2D8) = float(fpu.pop());
    ecx = esp + 0x684;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3909u);  // LuaObject_Destruct
    push(c, 0xD082E8u);  // "LiftMax"
    ecx = esp + 0x6B0;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E391Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x46u);
    enter(c, esp, 0xB66270u, 0x7E392Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2DC) = float(fpu.pop());
    ecx = esp + 0x6AC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3948u);  // LuaObject_Destruct
    push(c, 0xD082DCu);  // "MaxDepth"
    edx = esp + 0x8E0;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E395Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x47u);
    enter(c, esp, 0xB66270u, 0x7E396Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2D4) = float(fpu.pop());
    ecx = esp + 0x8DC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3987u);  // LuaObject_Destruct
    push(c, 0xD082CCu);  // "SideDragRatio"
    eax = esp + 0x908;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E399Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x48u);
    enter(c, esp, 0xB66270u, 0x7E39ACu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2E4) = float(fpu.pop());
    ecx = esp + 0x904;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E39C6u);  // LuaObject_Destruct
    push(c, 0xD082C0u);  // "MaxSideDrag"
    ecx = esp + 0x930;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E39DCu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x49u);
    enter(c, esp, 0xB66270u, 0x7E39EBu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2E8) = float(fpu.pop());
    ecx = esp + 0x92C;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3A05u);  // LuaObject_Destruct
    push(c, 0xD082ACu);  // "TakeOffMaxLength"
    edx = esp + 0x958;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3A1Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Au);
    enter(c, esp, 0xB66270u, 0x7E3A2Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2F4) = float(fpu.pop());
    ecx = esp + 0x954;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3A44u);  // LuaObject_Destruct
    push(c, 0xD08298u);  // "TakeOffMinLength"
    eax = esp + 0xC00;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3A5Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Bu);
    enter(c, esp, 0xB66270u, 0x7E3A69u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2F8) = float(fpu.pop());
    ecx = esp + 0xBFC;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3A83u);  // LuaObject_Destruct
    push(c, 0xD0828Cu);  // "MinDragSpd"
    ecx = esp + 0xC28;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3A99u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Cu);
    enter(c, esp, 0xB66270u, 0x7E3AA8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2FC) = float(fpu.pop());
    ecx = esp + 0xC24;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3AC2u);  // LuaObject_Destruct
    push(c, 0xD08278u);  // "LiftBeginDiveMul"
    edx = esp + 0x2DC;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3AD8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Du);
    enter(c, esp, 0xB66270u, 0x7E3AE7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x300) = float(fpu.pop());
    ecx = esp + 0x2D8;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3B01u);  // LuaObject_Destruct
    push(c, 0xD08268u);  // "LiftRotateMax"
    eax = esp + 0x8CC;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3B17u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Eu);
    enter(c, esp, 0xB66270u, 0x7E3B26u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x304) = float(fpu.pop());
    ecx = esp + 0x8C8;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3B40u);  // LuaObject_Destruct
    push(c, 0xD08250u);  // "LiftRotateDepthRatio"
    ecx = esp + 0x304;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3B56u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Fu);
    enter(c, esp, 0xB66270u, 0x7E3B65u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x308) = float(fpu.pop());
    ecx = esp + 0x300;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3B7Fu);  // LuaObject_Destruct
    push(c, 0xD08238u);  // "LiftRotateAngleRatio"
    edx = esp + 0xBC4;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3B95u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x50u);
    enter(c, esp, 0xB66270u, 0x7E3BA4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x30C) = float(fpu.pop());
    ecx = esp + 0xBC0;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3BBEu);  // LuaObject_Destruct
    push(c, 0xD08228u);  // "MaxCtrlAngle"
    eax = esp + 0x1FC;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3BD4u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x51u);
    enter(c, esp, 0xB66270u, 0x7E3BE3u);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x60) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x1F8;
    memory<u32>(ebp + 0x2EC) = x0.u[0];
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3C13u);  // LuaObject_Destruct
    push(c, 0xD08218u);  // "MinCtrlAngle"
    ecx = esp + 0x260;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E3C29u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x52u);
    enter(c, esp, 0xB66270u, 0x7E3C38u);  // LuaObject_GetNumber
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x60) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x25C;
    memory<u32>(ebp + 0x2F0) = x0.u[0];
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x7E3C68u);  // LuaObject_Destruct
    ecx = esp + 0x38;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3C78u);  // LuaObject_Destruct
    push(c, 0xD08208u);  // "RotationFactors"
    edx = esp + 0xD0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E3C8Eu);  // LuaObject_GetByName
    push(c, 0xCE608Cu);
    eax = esp + 0x32C;
    push(c, eax);
    ecx = esp + 0xD4;
    memory<u8>(esp + 0x19E4) = u8(0x53u);
    enter(c, esp, 0xB67800u, 0x7E3CAFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x54u);
    enter(c, esp, 0xB66270u, 0x7E3CBEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x21C) = float(fpu.pop());
    ecx = esp + 0x328;
    memory<u8>(esp + 0x19DC) = u8(0x53u);
    enter(c, esp, 0xB67700u, 0x7E3CD8u);  // LuaObject_Destruct
    push(c, 0xCE60E4u);
    ecx = esp + 0x8F4;
    push(c, ecx);
    ecx = esp + 0xD4;
    enter(c, esp, 0xB67800u, 0x7E3CF1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x55u);
    enter(c, esp, 0xB66270u, 0x7E3D00u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x220) = float(fpu.pop());
    ecx = esp + 0x8F0;
    memory<u8>(esp + 0x19DC) = u8(0x53u);
    enter(c, esp, 0xB67700u, 0x7E3D1Au);  // LuaObject_Destruct
    push(c, 0xD08204u);
    edx = esp + 0x354;
    push(c, edx);
    ecx = esp + 0xD4;
    enter(c, esp, 0xB67800u, 0x7E3D33u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x56u);
    enter(c, esp, 0xB66270u, 0x7E3D42u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x224) = float(fpu.pop());
    ecx = esp + 0x350;
    memory<u8>(esp + 0x19DC) = u8(0x53u);
    enter(c, esp, 0xB67700u, 0x7E3D5Cu);  // LuaObject_Destruct
    ecx = esp + 0xCC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E3D6Fu);  // LuaObject_Destruct
    push(c, 0xD081F4u);  // "SpdMultipliers"
    eax = esp + 0x6C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E3D82u);  // LuaObject_GetByName
    push(c, 0xD081E4u);  // "StallRangeMin"
    ecx = esp + 0xDF4;
    push(c, ecx);
    ecx = esp + 0x70;
    memory<u8>(esp + 0x19E4) = u8(0x57u);
    enter(c, esp, 0xB67800u, 0x7E3DA0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x58u);
    enter(c, esp, 0xB66270u, 0x7E3DAFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x22C) = float(fpu.pop());
    ecx = esp + 0xDF0;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3DC9u);  // LuaObject_Destruct
    push(c, 0xD081D4u);  // "StallRangeMax"
    edx = esp + 0x37C;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3DDFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x59u);
    enter(c, esp, 0xB66270u, 0x7E3DEEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x230) = float(fpu.pop());
    ecx = esp + 0x378;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3E08u);  // LuaObject_Destruct
    push(c, 0xD081C4u);  // "StallOffPitch"
    eax = esp + 0x91C;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3E1Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Au);
    enter(c, esp, 0xB66270u, 0x7E3E2Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x234) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    ecx = esp + 0x918;
    enter(c, esp, 0xB67700u, 0x7E3E47u);  // LuaObject_Destruct
    push(c, 0xD081B4u);  // "StallOnPitch"
    ecx = esp + 0x3A4;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3E5Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB66270u, 0x7E3E6Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x238) = float(fpu.pop());
    ecx = esp + 0x3A0;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3E86u);  // LuaObject_Destruct
    push(c, 0xD081A4u);  // "ControlRangeMin"
    edx = esp + 0xBEC;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3E9Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Cu);
    enter(c, esp, 0xB66270u, 0x7E3EABu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x23C) = float(fpu.pop());
    ecx = esp + 0xBE8;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3EC5u);  // LuaObject_Destruct
    push(c, 0xD08194u);  // "ControlRangeMax"
    eax = esp + 0x3CC;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3EDBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Du);
    enter(c, esp, 0xB66270u, 0x7E3EEAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x240) = float(fpu.pop());
    ecx = esp + 0x3C8;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3F04u);  // LuaObject_Destruct
    push(c, 0xD08184u);  // "DragRangeMin"
    ecx = esp + 0x944;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3F1Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Eu);
    enter(c, esp, 0xB66270u, 0x7E3F29u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x244) = float(fpu.pop());
    ecx = esp + 0x940;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3F43u);  // LuaObject_Destruct
    push(c, 0xD08174u);  // "DragRangeMax"
    edx = esp + 0x3F4;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3F59u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Fu);
    enter(c, esp, 0xB66270u, 0x7E3F68u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x248) = float(fpu.pop());
    ecx = esp + 0x3F0;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3F82u);  // LuaObject_Destruct
    push(c, 0xD08168u);  // "LevelFlight"
    eax = esp + 0xD54;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3F98u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x60u);
    enter(c, esp, 0xB66270u, 0x7E3FA7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x24C) = float(fpu.pop());
    ecx = esp + 0xD50;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E3FC1u);  // LuaObject_Destruct
    push(c, 0xD08158u);  // "TurboMultiplier"
    ecx = esp + 0x41C;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E3FD7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x61u);
    enter(c, esp, 0xB66270u, 0x7E3FE6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x330) = float(fpu.pop());
    ecx = esp + 0x418;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E4000u);  // LuaObject_Destruct
    push(c, 0xD08144u);  // "NewTravelSpeedMul"
    edx = esp + 0x96C;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E4016u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x62u);
    enter(c, esp, 0xB66270u, 0x7E4025u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x334) = float(fpu.pop());
    ecx = esp + 0x968;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E403Fu);  // LuaObject_Destruct
    push(c, 0xD08134u);  // "DiveBombSlowMul"
    eax = esp + 0x444;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E4055u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x63u);
    enter(c, esp, 0xB66270u, 0x7E4064u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x338) = float(fpu.pop());
    ecx = esp + 0x440;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E407Eu);  // LuaObject_Destruct
    push(c, 0xD08120u);  // "TorpedoBombSlowMul"
    ecx = esp + 0xC14;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E4094u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x64u);
    enter(c, esp, 0xB66270u, 0x7E40A3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x33C) = float(fpu.pop());
    ecx = esp + 0xC10;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E40BDu);  // LuaObject_Destruct
    push(c, 0xD0810Cu);  // "DepthChargeSlowMul"
    edx = esp + 0x46C;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E40D3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x65u);
    enter(c, esp, 0xB66270u, 0x7E40E2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x340) = float(fpu.pop());
    ecx = esp + 0x468;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E40FCu);  // LuaObject_Destruct
    push(c, 0xD080F8u);  // "LevelBombSlowMul"
    eax = esp + 0xBC;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E4112u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x66u);
    enter(c, esp, 0xB66270u, 0x7E4121u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x344) = float(fpu.pop());
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x7E413Bu);  // LuaObject_Destruct
    fpu.push(memory<float>(ebp + 0x23C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x240));
    fpu.push(memory<float>(esp + 0x24));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCF0B58u));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x230));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCF87C0u));
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x24C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A390u));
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
    enter(c, esp, 0xB67700u, 0x7E41F3u);  // LuaObject_Destruct
    push(c, 0xD080E4u);  // "DeathModeChances"
    ecx = esp + 0xBC;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E420Cu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0x67u);
    enter(c, esp, 0xB67690u, 0x7E421Eu);  // LuaObject_Assign
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4231u);  // LuaObject_Destruct
    push(c, 0xD080D4u);  // "Explodetoparts"
    edx = esp + 0x46C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4247u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x68u);
    enter(c, esp, 0xB66270u, 0x7E4256u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20) = float(fpu.pop());
    ecx = esp + 0x468;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E426Cu);  // LuaObject_Destruct
    push(c, 0xD080C8u);  // "Explosion"
    eax = esp + 0xC14;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4282u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x69u);
    enter(c, esp, 0xB66270u, 0x7E4291u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x10) = float(fpu.pop());
    ecx = esp + 0xC10;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E42A7u);  // LuaObject_Destruct
    push(c, 0xD080B4u);  // "Explosion_delayed"
    ecx = esp + 0x444;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E42BDu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Au);
    enter(c, esp, 0xB66270u, 0x7E42CCu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14) = float(fpu.pop());
    ecx = esp + 0x440;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E42E2u);  // LuaObject_Destruct
    push(c, 0xD080A8u);  // "Powerloss"
    edx = esp + 0x96C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E42F8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Bu);
    enter(c, esp, 0xB66270u, 0x7E4307u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C) = float(fpu.pop());
    ecx = esp + 0x968;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E431Du);  // LuaObject_Destruct
    push(c, 0xD0809Cu);  // "Spinning"
    eax = esp + 0x41C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4333u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Cu);
    enter(c, esp, 0xB66270u, 0x7E4342u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0x418;
    enter(c, esp, 0xB67700u, 0x7E4358u);  // LuaObject_Destruct
    push(c, 0xD08090u);  // "PlaneCamera"
    ecx = esp + 0xD54;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E4371u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0x6Du);
    enter(c, esp, 0xB67690u, 0x7E4383u);  // LuaObject_Assign
    ecx = esp + 0xD50;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4396u);  // LuaObject_Destruct
    push(c, 0xD08088u);  // "ZRotMul"
    edx = esp + 0x3F4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E43ACu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Eu);
    enter(c, esp, 0xB66270u, 0x7E43BBu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x54) = float(fpu.pop());
    ecx = esp + 0x3F0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E43D1u);  // LuaObject_Destruct
    push(c, 0xD08078u);  // "ZRotSmoothRate"
    eax = esp + 0x944;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E43E7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Fu);
    enter(c, esp, 0xB66270u, 0x7E43F6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x58) = float(fpu.pop());
    ecx = esp + 0x940;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E440Cu);  // LuaObject_Destruct
    push(c, 0xD0806Cu);  // "XDistMul"
    ecx = esp + 0x3CC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4422u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x70u);
    enter(c, esp, 0xB66270u, 0x7E4431u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C) = float(fpu.pop());
    ecx = esp + 0x3C8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4447u);  // LuaObject_Destruct
    push(c, 0xD0805Cu);  // "XDistSmoothRate"
    edx = esp + 0xBEC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E445Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x71u);
    enter(c, esp, 0xB66270u, 0x7E446Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x60) = float(fpu.pop());
    ecx = esp + 0xBE8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4482u);  // LuaObject_Destruct
    push(c, 0xD08050u);  // "YDistMul"
    eax = esp + 0x3A4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4498u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x72u);
    enter(c, esp, 0xB66270u, 0x7E44A7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x64) = float(fpu.pop());
    ecx = esp + 0x3A0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E44BDu);  // LuaObject_Destruct
    push(c, 0xD08040u);  // "YDistSmoothRate"
    ecx = esp + 0x91C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E44D3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x73u);
    enter(c, esp, 0xB66270u, 0x7E44E2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x68) = float(fpu.pop());
    ecx = esp + 0x918;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E44F8u);  // LuaObject_Destruct
    push(c, 0xD08030u);  // "YDistRollMul"
    edx = esp + 0x37C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E450Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x74u);
    enter(c, esp, 0xB66270u, 0x7E451Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C) = float(fpu.pop());
    ecx = esp + 0x378;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4533u);  // LuaObject_Destruct
    push(c, 0xD0801Cu);  // "YDistRollSmoothRate"
    eax = esp + 0xDF4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4549u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x75u);
    enter(c, esp, 0xB66270u, 0x7E4558u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x70) = float(fpu.pop());
    ecx = esp + 0xDF0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E456Eu);  // LuaObject_Destruct
    push(c, 0xD08010u);  // "ZDistMul"
    ecx = esp + 0x354;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4584u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x76u);
    enter(c, esp, 0xB66270u, 0x7E4593u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x74) = float(fpu.pop());
    ecx = esp + 0x350;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E45A9u);  // LuaObject_Destruct
    push(c, 0xD08000u);  // "ZDistSmoothRate"
    edx = esp + 0x8F4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E45BFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x77u);
    enter(c, esp, 0xB66270u, 0x7E45CEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x78) = float(fpu.pop());
    ecx = esp + 0x8F0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E45E4u);  // LuaObject_Destruct
    push(c, 0xD07FF0u);  // "ShipYardDist"
    eax = esp + 0x32C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E45FAu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x78u);
    enter(c, esp, 0xB66270u, 0x7E4609u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x7C) = float(fpu.pop());
    ecx = esp + 0x328;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E461Fu);  // LuaObject_Destruct
    push(c, 0xD07FD8u);  // "LookAroundSmoothRate"
    ecx = esp + 0xBC4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4635u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x79u);
    enter(c, esp, 0xB66330u, 0x7E464Eu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x80) = float(fpu.pop());
    ecx = esp + 0xBC0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4667u);  // LuaObject_Destruct
    push(c, 0xD07FC8u);  // "CockpitFOVMul"
    edx = esp + 0x304;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E467Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD07FC4u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Au);
    enter(c, esp, 0xB66330u, 0x7E4696u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x84) = float(fpu.pop());
    ecx = esp + 0x300;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E46AFu);  // LuaObject_Destruct
    push(c, 0xD07FB4u);  // "CockpitSmooth"
    eax = esp + 0x8CC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E46C5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Bu);
    enter(c, esp, 0xB66330u, 0x7E46DEu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x88) = float(fpu.pop());
    ecx = esp + 0x8C8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E46F7u);  // LuaObject_Destruct
    push(c, 0xD07FA4u);  // "CockpitYawTurn"
    ecx = esp + 0x2DC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E470Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A2F0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Cu);
    enter(c, esp, 0xB66330u, 0x7E4726u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x8C) = float(fpu.pop());
    ecx = esp + 0x2D8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E473Fu);  // LuaObject_Destruct
    push(c, 0xD07F90u);  // "CockpitPitchTurn"
    edx = esp + 0xC28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4755u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A2F0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Du);
    enter(c, esp, 0xB66330u, 0x7E476Eu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x90) = float(fpu.pop());
    ecx = esp + 0xC24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4787u);  // LuaObject_Destruct
    push(c, 0xD07F80u);  // "CockpitRollTurn"
    eax = esp + 0xC00;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E479Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7638u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Eu);
    enter(c, esp, 0xB66330u, 0x7E47B6u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x94) = float(fpu.pop());
    ecx = esp + 0xBFC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E47CFu);  // LuaObject_Destruct
    push(c, 0xD07F6Cu);  // "CockpitRollHTurn"
    ecx = esp + 0x958;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E47E5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7638u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x7Fu);
    enter(c, esp, 0xB66330u, 0x7E47FEu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x98) = float(fpu.pop());
    ecx = esp + 0x954;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4817u);  // LuaObject_Destruct
    push(c, 0xD07F58u);  // "CockpitRollVTurn"
    edx = esp + 0x930;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E482Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7638u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x80u);
    enter(c, esp, 0xB66330u, 0x7E4846u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x9C) = float(fpu.pop());
    ecx = esp + 0x92C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E485Fu);  // LuaObject_Destruct
    push(c, 0xD07F48u);  // "CockpitViewHMax"
    eax = esp + 0x908;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4875u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x81u);
    enter(c, esp, 0xB66330u, 0x7E488Eu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xA0) = float(fpu.pop());
    ecx = esp + 0x904;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E48A7u);  // LuaObject_Destruct
    push(c, 0xD07F38u);  // "CockpitViewVMin"
    ecx = esp + 0x8E0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E48BDu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3E18u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x82u);
    enter(c, esp, 0xB66330u, 0x7E48D6u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xA8) = float(fpu.pop());
    ecx = esp + 0x8DC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E48EFu);  // LuaObject_Destruct
    push(c, 0xD07F28u);  // "CockpitViewVMax"
    edx = esp + 0x6B0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4905u);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x83u);
    fpu.push(1.0);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB66330u, 0x7E491Au);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xA4) = float(fpu.pop());
    ecx = esp + 0x6AC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4933u);  // LuaObject_Destruct
    push(c, 0xD07F10u);  // "CockpitMaxHeadMoveDist"
    eax = esp + 0x688;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4949u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD05B50u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x84u);
    enter(c, esp, 0xB66330u, 0x7E4962u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xAC) = float(fpu.pop());
    ecx = esp + 0x684;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E497Bu);  // LuaObject_Destruct
    push(c, 0xD07EF4u);  // "CockpitGunfireEffectSize"
    ecx = esp + 0x638;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4991u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD07EF0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x85u);
    enter(c, esp, 0xB66330u, 0x7E49AAu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xB0) = float(fpu.pop());
    ecx = esp + 0x634;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E49C3u);  // LuaObject_Destruct
    push(c, 0xD07ED4u);  // "CockpitGunfireEffectTime"
    edx = esp + 0x610;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E49D9u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A2F0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x86u);
    enter(c, esp, 0xB66330u, 0x7E49F2u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xB4) = float(fpu.pop());
    ecx = esp + 0x60C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4A0Bu);  // LuaObject_Destruct
    push(c, 0xD07EC8u);  // "FOVMinSpeed"
    eax = esp + 0x5E8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4A21u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x87u);
    enter(c, esp, 0xB66270u, 0x7E4A30u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xB8) = float(fpu.pop());
    ecx = esp + 0x5E4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4A49u);  // LuaObject_Destruct
    push(c, 0xD07EBCu);  // "FOVMaxSpeed"
    ecx = esp + 0x5C0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4A5Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x88u);
    enter(c, esp, 0xB66270u, 0x7E4A6Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0xBC) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0x5BC;
    enter(c, esp, 0xB67700u, 0x7E4A87u);  // LuaObject_Destruct
    push(c, 0xD07EACu);  // "FOVMinSpdMul"
    edx = esp + 0x570;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4A9Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x89u);
    enter(c, esp, 0xB66270u, 0x7E4AACu);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC0) = float(fpu.pop());
    ecx = esp + 0x56C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4AC5u);  // LuaObject_Destruct
    push(c, 0xD07E9Cu);  // "FOVMaxSpdMul"
    eax = esp + 0x548;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4ADBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Au);
    enter(c, esp, 0xB66270u, 0x7E4AEAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC4) = float(fpu.pop());
    ecx = esp + 0x544;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4B03u);  // LuaObject_Destruct
    push(c, 0xD07E90u);  // "FOVMinAccel"
    ecx = esp + 0x480;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4B19u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Bu);
    enter(c, esp, 0xB66270u, 0x7E4B28u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC8) = float(fpu.pop());
    ecx = esp + 0x47C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4B41u);  // LuaObject_Destruct
    push(c, 0xD07E84u);  // "FOVMaxAccel"
    edx = esp + 0x458;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4B57u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Cu);
    enter(c, esp, 0xB66270u, 0x7E4B66u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xCC) = float(fpu.pop());
    ecx = esp + 0x454;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4B7Fu);  // LuaObject_Destruct
    push(c, 0xD07E78u);  // "FOVAccelMul"
    eax = esp + 0x2F0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4B95u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x8Du);
    enter(c, esp, 0xB66270u, 0x7E4BA4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xD0) = float(fpu.pop());
    ecx = esp + 0x2EC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4BBDu);  // LuaObject_Destruct
    push(c, 0xD07E60u);  // "TurboMotionBlurMinSpeed"
    ecx = esp + 0x2C8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4BD3u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE5444u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x8Eu);
    enter(c, esp, 0xB66330u, 0x7E4BECu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xD8) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0x2C4;
    enter(c, esp, 0xB67700u, 0x7E4C05u);  // LuaObject_Destruct
    push(c, 0xD07E48u);  // "TurboMotionBlurMaxSpeed"
    edx = esp + 0x134;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4C1Bu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D08u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x8Fu);
    enter(c, esp, 0xB66330u, 0x7E4C34u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xDC) = float(fpu.pop());
    ecx = esp + 0x130;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4C4Du);  // LuaObject_Destruct
    push(c, 0xD07E30u);  // "TurboMotionBlurMaxBlur"
    eax = esp + 0x288;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4C63u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A2F0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0x90u);
    enter(c, esp, 0xB66330u, 0x7E4C7Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0xE0) = float(fpu.pop());
    ecx = esp + 0x284;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4C95u);  // LuaObject_Destruct
    push(c, 0xD07E24u);  // "BombCamera"
    ecx = esp + 0x994;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E4CAEu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0x91u);
    enter(c, esp, 0xB67690u, 0x7E4CC0u);  // LuaObject_Assign
    ecx = esp + 0x990;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4CD3u);  // LuaObject_Destruct
    push(c, 0xD07E14u);  // "MinCameraAlt"
    edx = esp + 0xAFC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4CE9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x92u);
    enter(c, esp, 0xB66270u, 0x7E4CF8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xE4) = float(fpu.pop());
    ecx = esp + 0xAF8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4D11u);  // LuaObject_Destruct
    push(c, 0xD07E04u);  // "CameraPosSmooth"
    eax = esp + 0x55C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4D27u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x93u);
    enter(c, esp, 0xB66270u, 0x7E4D36u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xE8) = float(fpu.pop());
    ecx = esp + 0x558;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4D4Fu);  // LuaObject_Destruct
    push(c, 0xD07E04u);  // "CameraPosSmooth"
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4D62u);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x94u);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E4D71u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xEC) = float(fpu.pop());
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4D87u);  // LuaObject_Destruct
    push(c, 0xD07DE8u);  // "CamVelBlenderAcceleration"
    edx = esp + 0x260;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4D9Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x95u);
    enter(c, esp, 0xB66270u, 0x7E4DACu);  // LuaObject_GetNumber
    memory<float>(ebp + 0xF0) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4DC5u);  // LuaObject_Destruct
    push(c, 0xD07DD4u);  // "MaxCamVelBlender"
    eax = esp + 0x1FC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4DDBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x96u);
    enter(c, esp, 0xB66270u, 0x7E4DEAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0xF4) = float(fpu.pop());
    ecx = esp + 0x1F8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4E03u);  // LuaObject_Destruct
    push(c, 0xD07DC4u);  // "TorpedoNearAlt"
    ecx = esp + 0xD0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4E19u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0xBC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x97u);
    enter(c, esp, 0xB67720u, 0x7E4E32u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x98u);
    enter(c, esp, 0xB66270u, 0x7E4E41u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xFC) = float(fpu.pop());
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(0x97u);
    enter(c, esp, 0xB67700u, 0x7E4E5Bu);  // LuaObject_Destruct
    ecx = esp + 0xCC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4E6Eu);  // LuaObject_Destruct
    push(c, 0xD07DC4u);  // "TorpedoNearAlt"
    eax = esp + 0x3C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4E81u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xBC;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x99u);
    enter(c, esp, 0xB67720u, 0x7E4E9Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Au);
    enter(c, esp, 0xB66270u, 0x7E4EA9u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xF8) = float(fpu.pop());
    ecx = esp + 0xB8;
    memory<u8>(esp + 0x19DC) = u8(0x99u);
    enter(c, esp, 0xB67700u, 0x7E4EC3u);  // LuaObject_Destruct
    ecx = esp + 0x38;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4ED3u);  // LuaObject_Destruct
    push(c, 0xD07DACu);  // "TorpedoFollowDistNear"
    edx = esp + 0x28;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4EE6u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Bu);
    enter(c, esp, 0xB66270u, 0x7E4EF5u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x100) = float(fpu.pop());
    ecx = esp + 0x24;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4F0Bu);  // LuaObject_Destruct
    push(c, 0xD07D94u);  // "TorpedoFollowDistFar"
    eax = esp + 0x494;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4F21u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Cu);
    enter(c, esp, 0xB66270u, 0x7E4F30u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x104) = float(fpu.pop());
    ecx = esp + 0x490;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4F49u);  // LuaObject_Destruct
    push(c, 0xD07D84u);  // "RocketNearAlt"
    ecx = esp + 0xE94;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4F5Fu);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x494;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x9Du);
    enter(c, esp, 0xB67720u, 0x7E4F78u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Eu);
    enter(c, esp, 0xB66270u, 0x7E4F87u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x10C) = float(fpu.pop());
    ecx = esp + 0x490;
    memory<u8>(esp + 0x19DC) = u8(0x9Du);
    enter(c, esp, 0xB67700u, 0x7E4FA1u);  // LuaObject_Destruct
    ecx = esp + 0xE90;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E4FB4u);  // LuaObject_Destruct
    push(c, 0xD07D84u);  // "RocketNearAlt"
    eax = esp + 0x12B8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E4FCAu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE94;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x9Fu);
    enter(c, esp, 0xB67720u, 0x7E4FE3u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA0u);
    enter(c, esp, 0xB66270u, 0x7E4FF2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x108) = float(fpu.pop());
    ecx = esp + 0xE90;
    memory<u8>(esp + 0x19DC) = u8(0x9Fu);
    enter(c, esp, 0xB67700u, 0x7E500Cu);  // LuaObject_Destruct
    ecx = esp + 0x12B4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E501Fu);  // LuaObject_Destruct
    push(c, 0xD07D6Cu);  // "RocketFollowDistNear"
    edx = esp + 0x13D0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5035u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA1u);
    enter(c, esp, 0xB66270u, 0x7E5044u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x110) = float(fpu.pop());
    ecx = esp + 0x13CC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E505Du);  // LuaObject_Destruct
    push(c, 0xD07D58u);  // "RocketFollowDistFar"
    eax = esp + 0x4BC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5073u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA2u);
    enter(c, esp, 0xB66270u, 0x7E5082u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x114) = float(fpu.pop());
    ecx = esp + 0x4B8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E509Bu);  // LuaObject_Destruct
    push(c, 0xD07D4Cu);  // "BombNearAlt"
    ecx = esp + 0x9BC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E50B1u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x4BC;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xA3u);
    enter(c, esp, 0xB67720u, 0x7E50CAu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA4u);
    enter(c, esp, 0xB66270u, 0x7E50D9u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x11C) = float(fpu.pop());
    ecx = esp + 0x4B8;
    memory<u8>(esp + 0x19DC) = u8(0xA3u);
    enter(c, esp, 0xB67700u, 0x7E50F3u);  // LuaObject_Destruct
    ecx = esp + 0x9B8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5106u);  // LuaObject_Destruct
    push(c, 0xD07D4Cu);  // "BombNearAlt"
    eax = esp + 0x12E0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E511Cu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x9BC;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xA5u);
    enter(c, esp, 0xB67720u, 0x7E5135u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA6u);
    enter(c, esp, 0xB66270u, 0x7E5144u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x118) = float(fpu.pop());
    ecx = esp + 0x9B8;
    memory<u8>(esp + 0x19DC) = u8(0xA5u);
    enter(c, esp, 0xB67700u, 0x7E515Eu);  // LuaObject_Destruct
    ecx = esp + 0x12DC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5171u);  // LuaObject_Destruct
    push(c, 0xD07D38u);  // "BombFollowDistNear"
    edx = esp + 0x13A8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5187u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA7u);
    enter(c, esp, 0xB66270u, 0x7E5196u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x120) = float(fpu.pop());
    ecx = esp + 0x13A4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E51AFu);  // LuaObject_Destruct
    push(c, 0xD07D24u);  // "BombFollowDistFar"
    eax = esp + 0x4E4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E51C5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xA8u);
    enter(c, esp, 0xB66270u, 0x7E51D4u);  // LuaObject_GetNumber
    ecx = esp + 0x4E0;
    memory<float>(ebp + 0x124) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E51EDu);  // LuaObject_Destruct
    push(c, 0xD07D14u);  // "BulletNearAlt"
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5203u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x4E4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xA9u);
    enter(c, esp, 0xB67720u, 0x7E521Cu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xAAu);
    enter(c, esp, 0xB66270u, 0x7E522Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x12C) = float(fpu.pop());
    ecx = esp + 0x4E0;
    memory<u8>(esp + 0x19DC) = u8(0xA9u);
    enter(c, esp, 0xB67700u, 0x7E5245u);  // LuaObject_Destruct
    ecx = esp + 0xC38;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5258u);  // LuaObject_Destruct
    push(c, 0xD07D14u);  // "BulletNearAlt"
    eax = esp + 0x14AC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E526Eu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xABu);
    enter(c, esp, 0xB67720u, 0x7E5287u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xACu);
    enter(c, esp, 0xB66270u, 0x7E5296u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x128) = float(fpu.pop());
    ecx = esp + 0xC38;
    memory<u8>(esp + 0x19DC) = u8(0xABu);
    enter(c, esp, 0xB67700u, 0x7E52B0u);  // LuaObject_Destruct
    ecx = esp + 0x14A8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E52C3u);  // LuaObject_Destruct
    push(c, 0xD07CFCu);  // "BulletFollowDistNear"
    edx = esp + 0xED0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E52D9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xADu);
    enter(c, esp, 0xB66270u, 0x7E52E8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x130) = float(fpu.pop());
    ecx = esp + 0xECC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5301u);  // LuaObject_Destruct
    push(c, 0xD07CE8u);  // "BulletFollowDistFar"
    eax = esp + 0xEF8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5317u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xAEu);
    enter(c, esp, 0xB66270u, 0x7E5326u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x134) = float(fpu.pop());
    ecx = esp + 0xEF4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E533Fu);  // LuaObject_Destruct
    push(c, 0xD07CDCu);  // "FinalDist"
    ecx = esp + 0xF20;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5355u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xAFu);
    enter(c, esp, 0xB66270u, 0x7E5364u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x138) = float(fpu.pop());
    ecx = esp + 0xF1C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E537Du);  // LuaObject_Destruct
    push(c, 0xD07CC8u);  // "BombSubDistLimit"
    edx = esp + 0xF48;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5393u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB0u);
    enter(c, esp, 0xB66270u, 0x7E53A2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x13C) = float(fpu.pop());
    ecx = esp + 0xF44;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E53BBu);  // LuaObject_Destruct
    push(c, 0xD07CB8u);  // "BombSubDistMin"
    eax = esp + 0xF70;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E53D1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB1u);
    enter(c, esp, 0xB66270u, 0x7E53E0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x140) = float(fpu.pop());
    ecx = esp + 0xF6C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E53F9u);  // LuaObject_Destruct
    push(c, 0xD07CA8u);  // "BombSubDistMul"
    ecx = esp + 0xF98;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E540Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB2u);
    enter(c, esp, 0xB66270u, 0x7E541Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x144) = float(fpu.pop());
    ecx = esp + 0xF94;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5437u);  // LuaObject_Destruct
    push(c, 0xD07C98u);  // "TorpedoSubDist"
    edx = esp + 0xFC0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E544Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB3u);
    enter(c, esp, 0xB66270u, 0x7E545Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x148) = float(fpu.pop());
    ecx = esp + 0xFBC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5475u);  // LuaObject_Destruct
    push(c, 0xD07C88u);  // "TorpedoSubDist2"
    eax = esp + 0xFE8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E548Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB4u);
    enter(c, esp, 0xB66270u, 0x7E549Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14C) = float(fpu.pop());
    ecx = esp + 0xFE4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E54B3u);  // LuaObject_Destruct
    push(c, 0xD07C78u);  // "TorpedoSubAngle"
    ecx = esp + 0x1010;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E54C9u);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xB5u);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E54D8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x150) = float(fpu.pop());
    ecx = esp + 0x100C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E54F1u);  // LuaObject_Destruct
    push(c, 0xD07C64u);  // "TorpedoSubAngle2"
    edx = esp + 0x1038;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5507u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xB6u);
    enter(c, esp, 0xB66270u, 0x7E5516u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x154) = float(fpu.pop());
    ecx = esp + 0x1034;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E552Fu);  // LuaObject_Destruct
    push(c, 0xD07C58u);  // "MultiPlayer"
    eax = esp + 0x1060;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E5548u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xB7u);
    enter(c, esp, 0xB67690u, 0x7E555Au);  // LuaObject_Assign
    ecx = esp + 0x105C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E556Du);  // LuaObject_Destruct
    push(c, 0xD07C4Cu);  // "SyncSendMul"
    ecx = esp + 0x1088;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5583u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x19E0) = u8(0xB8u);
    enter(c, esp, 0xB66330u, 0x7E5598u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x158) = float(fpu.pop());
    ecx = esp + 0x1084;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E55B1u);  // LuaObject_Destruct
    push(c, 0xD07C30u);  // "SyncUploadLimitKBitPerSec"
    edx = esp + 0x10B0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E55C7u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD05B54u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xB9u);
    enter(c, esp, 0xB66330u, 0x7E55E0u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x15C) = float(fpu.pop());
    ecx = esp + 0x10AC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E55F9u);  // LuaObject_Destruct
    push(c, 0xD07C24u);  // "CameraShake"
    eax = esp + 0x10D8;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E5612u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xBAu);
    enter(c, esp, 0xB67690u, 0x7E5624u);  // LuaObject_Assign
    ecx = esp + 0x10D4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5637u);  // LuaObject_Destruct
    push(c, 0xD07C14u);  // "RollPitchMult"
    ecx = esp + 0x1100;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E564Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBBu);
    enter(c, esp, 0xB66270u, 0x7E565Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x194) = float(fpu.pop());
    ecx = esp + 0x10FC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5675u);  // LuaObject_Destruct
    push(c, 0xD07C08u);  // "PowerMult"
    edx = esp + 0x1128;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E568Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBCu);
    enter(c, esp, 0xB66270u, 0x7E569Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x198) = float(fpu.pop());
    ecx = esp + 0x1124;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E56B3u);  // LuaObject_Destruct
    push(c, 0xD07BFCu);  // "SpeedMult"
    eax = esp + 0x1150;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E56C9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBDu);
    enter(c, esp, 0xB66270u, 0x7E56D8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x19C) = float(fpu.pop());
    ecx = esp + 0x114C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E56F1u);  // LuaObject_Destruct
    push(c, 0xD07BF4u);  // "Limit"
    ecx = esp + 0x1178;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5707u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBEu);
    enter(c, esp, 0xB66270u, 0x7E5716u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1A0) = float(fpu.pop());
    ecx = esp + 0x1174;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E572Fu);  // LuaObject_Destruct
    push(c, 0xD07BECu);  // "Ratio"
    edx = esp + 0x11A0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5745u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xBFu);
    enter(c, esp, 0xB66270u, 0x7E5754u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1A4) = float(fpu.pop());
    ecx = esp + 0x119C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E576Du);  // LuaObject_Destruct
    push(c, 0xD07BE0u);  // "PauseLenMin"
    eax = esp + 0x11C8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5783u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC0u);
    enter(c, esp, 0xB66270u, 0x7E5792u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1A8) = float(fpu.pop());
    ecx = esp + 0x11C4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E57ABu);  // LuaObject_Destruct
    push(c, 0xD07BD4u);  // "PauseLenMax"
    ecx = esp + 0x11F0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E57C1u);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E57D0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x11EC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E57E9u);  // LuaObject_Destruct
    push(c, 0xD07BC8u);  // "ShakeLenMin"
    edx = esp + 0x1218;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E57FFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC2u);
    enter(c, esp, 0xB66270u, 0x7E580Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1B0) = float(fpu.pop());
    ecx = esp + 0x1214;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5827u);  // LuaObject_Destruct
    push(c, 0xD07BBCu);  // "ShakeLenMax"
    eax = esp + 0x1240;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E583Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC3u);
    enter(c, esp, 0xB66270u, 0x7E584Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1B4) = float(fpu.pop());
    ecx = esp + 0x123C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5865u);  // LuaObject_Destruct
    push(c, 0xD07BACu);  // "RandomLenFactor"
    ecx = esp + 0x1268;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E587Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC4u);
    enter(c, esp, 0xB66270u, 0x7E588Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1B8) = float(fpu.pop());
    ecx = esp + 0x1264;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E58A3u);  // LuaObject_Destruct
    push(c, 0xD07B9Cu);  // "ForceShakeLimit"
    edx = esp + 0x1290;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E58B9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC5u);
    enter(c, esp, 0xB66270u, 0x7E58C8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1BC) = float(fpu.pop());
    ecx = esp + 0x128C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E58E1u);  // LuaObject_Destruct
    push(c, 0xD07B90u);  // "Wanderer"
    eax = esp + 0x50C;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E58FAu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xC6u);
    enter(c, esp, 0xB67690u, 0x7E590Cu);  // LuaObject_Assign
    ecx = esp + 0x508;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E591Fu);  // LuaObject_Destruct
    push(c, 0xD07B84u);  // "SpeedRange"
    ecx = esp + 0x9E4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5935u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x50C;
    memory<u8>(esp + 0x19E0) = u8(0xC7u);
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0x7E594Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xC8u);
    enter(c, esp, 0xB66270u, 0x7E595Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C0) = float(fpu.pop());
    ecx = esp + 0x508;
    memory<u8>(esp + 0x19DC) = u8(0xC7u);
    enter(c, esp, 0xB67700u, 0x7E5977u);  // LuaObject_Destruct
    ecx = esp + 0x9E0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E598Au);  // LuaObject_Destruct
    push(c, 0xD07B84u);  // "SpeedRange"
    eax = esp + 0x1308;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E59A0u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x9E4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xC9u);
    enter(c, esp, 0xB67720u, 0x7E59B9u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCAu);
    enter(c, esp, 0xB66270u, 0x7E59C8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C4) = float(fpu.pop());
    ecx = esp + 0x9E0;
    memory<u8>(esp + 0x19DC) = u8(0xC9u);
    enter(c, esp, 0xB67700u, 0x7E59E2u);  // LuaObject_Destruct
    ecx = esp + 0x1304;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E59F5u);  // LuaObject_Destruct
    push(c, 0xD07B74u);  // "RollChangeMax"
    edx = esp + 0x1330;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5A0Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCBu);
    enter(c, esp, 0xB66270u, 0x7E5A1Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1CC) = float(fpu.pop());
    ecx = esp + 0x132C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5A33u);  // LuaObject_Destruct
    push(c, 0xD07B64u);  // "RollChangeDecay"
    eax = esp + 0x1358;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5A49u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCCu);
    enter(c, esp, 0xB66270u, 0x7E5A58u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1D0) = float(fpu.pop());
    ecx = esp + 0x1354;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5A71u);  // LuaObject_Destruct
    push(c, 0xD07B50u);  // "RollChangeChance"
    ecx = esp + 0x1380;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5A87u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xCDu);
    enter(c, esp, 0xB66270u, 0x7E5A96u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C8) = float(fpu.pop());
    ecx = esp + 0x137C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5AAFu);  // LuaObject_Destruct
    push(c, 0xD07B40u);  // "RollChangeSpeed"
    edx = esp + 0x534;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5AC5u);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xCEu);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E5AD4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1D4) = float(fpu.pop());
    ecx = esp + 0x530;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5AEDu);  // LuaObject_Destruct
    push(c, 0xD07B34u);  // "TimeRange"
    eax = esp + 0xD7C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5B03u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x534;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xCFu);
    enter(c, esp, 0xB67720u, 0x7E5B1Cu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD0u);
    enter(c, esp, 0xB66270u, 0x7E5B2Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1D8) = float(fpu.pop());
    ecx = esp + 0x530;
    memory<u8>(esp + 0x19DC) = u8(0xCFu);
    enter(c, esp, 0xB67700u, 0x7E5B45u);  // LuaObject_Destruct
    ecx = esp + 0xD78;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5B58u);  // LuaObject_Destruct
    push(c, 0xD07B34u);  // "TimeRange"
    edx = esp + 0x13F8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5B6Eu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xD7C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0xD1u);
    enter(c, esp, 0xB67720u, 0x7E5B87u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD2u);
    enter(c, esp, 0xB66270u, 0x7E5B96u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1DC) = float(fpu.pop());
    ecx = esp + 0xD78;
    memory<u8>(esp + 0x19DC) = u8(0xD1u);
    enter(c, esp, 0xB67700u, 0x7E5BB0u);  // LuaObject_Destruct
    ecx = esp + 0x13F4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5BC3u);  // LuaObject_Destruct
    push(c, 0xD07B28u);  // "ChangeMul"
    edx = esp + 0x1420;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5BD9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD3u);
    enter(c, esp, 0xB66270u, 0x7E5BE8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1E4) = float(fpu.pop());
    ecx = esp + 0x141C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5C01u);  // LuaObject_Destruct
    push(c, 0xD07B1Cu);  // "AccelMax"
    eax = esp + 0x1448;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5C17u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD4u);
    enter(c, esp, 0xB66270u, 0x7E5C26u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1E8) = float(fpu.pop());
    ecx = esp + 0x1444;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5C3Fu);  // LuaObject_Destruct
    push(c, 0xD07B10u);  // "SpeedMax"
    ecx = esp + 0x1470;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5C55u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD5u);
    enter(c, esp, 0xB66270u, 0x7E5C64u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1EC) = float(fpu.pop());
    ecx = esp + 0x146C;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5C7Du);  // LuaObject_Destruct
    push(c, 0xD07B04u);  // "OffsetMax"
    edx = esp + 0x1498;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5C93u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD6u);
    enter(c, esp, 0xB66270u, 0x7E5CA2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1E0) = float(fpu.pop());
    ecx = esp + 0x1494;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5CBBu);  // LuaObject_Destruct
    push(c, 0xD07AF4u);  // "AccelDecayTime"
    eax = esp + 0x14C0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5CD1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD7u);
    enter(c, esp, 0xB66270u, 0x7E5CE0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1F0) = float(fpu.pop());
    ecx = esp + 0x14BC;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5CF9u);  // LuaObject_Destruct
    push(c, 0xD07AE4u);  // "SpeedDecayTime"
    ecx = esp + 0x14E8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5D0Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD8u);
    enter(c, esp, 0xB66270u, 0x7E5D1Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1F4) = float(fpu.pop());
    ecx = esp + 0x14E4;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5D37u);  // LuaObject_Destruct
    push(c, 0xD07AD4u);  // "OffsetDecayTime"
    edx = esp + 0xEE4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5D4Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD9u);
    enter(c, esp, 0xB66270u, 0x7E5D5Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1F8) = float(fpu.pop());
    ecx = esp + 0xEE0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5D75u);  // LuaObject_Destruct
    push(c, 0xD07AC0u);  // "SmallPlaneDecalMul"
    eax = esp + 0x1204;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5D8Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDAu);
    enter(c, esp, 0xB66270u, 0x7E5D9Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1FC) = float(fpu.pop());
    ecx = esp + 0x1200;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5DB3u);  // LuaObject_Destruct
    push(c, 0xD07AA8u);  // "SmallPlaneRollDecayMul"
    ecx = esp + 0xF0C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5DC9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDBu);
    enter(c, esp, 0xB66270u, 0x7E5DD8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x200) = float(fpu.pop());
    ecx = esp + 0xF08;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5DF1u);  // LuaObject_Destruct
    push(c, 0xD07A94u);  // "SmallPlaneAccelMul"
    edx = esp + 0x1394;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5E07u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDCu);
    enter(c, esp, 0xB66270u, 0x7E5E16u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x204) = float(fpu.pop());
    ecx = esp + 0x1390;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5E2Fu);  // LuaObject_Destruct
    push(c, 0xD07A80u);  // "SmallPlaneTimeMul"
    eax = esp + 0xF34;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5E45u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDDu);
    enter(c, esp, 0xB66270u, 0x7E5E54u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x208) = float(fpu.pop());
    ecx = esp + 0xF30;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5E6Du);  // LuaObject_Destruct
    push(c, 0xD07A6Cu);  // "SmallPlaneOffsetMul"
    ecx = esp + 0x122C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5E83u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xDEu);
    enter(c, esp, 0xB66270u, 0x7E5E92u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20C) = float(fpu.pop());
    ecx = esp + 0x1228;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5EABu);  // LuaObject_Destruct
    push(c, 0xD07A64u);  // "Rotor"
    edx = esp + 0xF5C;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E5EC4u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xDFu);
    enter(c, esp, 0xB67690u, 0x7E5ED6u);  // LuaObject_Assign
    ecx = esp + 0xF58;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5EE9u);  // LuaObject_Destruct
    push(c, 0xD07A58u);  // "SpeedBase"
    eax = esp + 0x145C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5EFFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE0u);
    enter(c, esp, 0xB66270u, 0x7E5F0Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x160) = float(fpu.pop());
    ecx = esp + 0x1458;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5F27u);  // LuaObject_Destruct
    push(c, 0xD07A48u);  // "StillMultiplier"
    ecx = esp + 0xF84;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5F3Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE1u);
    enter(c, esp, 0xB66270u, 0x7E5F4Cu);  // LuaObject_GetNumber
    ecx = esp + 0xF80;
    memory<float>(ebp + 0x164) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5F65u);  // LuaObject_Destruct
    push(c, 0xD07A3Cu);  // "SpeedRandom"
    edx = esp + 0x1254;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5F7Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE2u);
    enter(c, esp, 0xB66270u, 0x7E5F8Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x168) = float(fpu.pop());
    ecx = esp + 0x1250;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5FA3u);  // LuaObject_Destruct
    push(c, 0xD07A2Cu);  // "StillOnlySpeed"
    eax = esp + 0xFAC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5FB9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE3u);
    enter(c, esp, 0xB66270u, 0x7E5FC8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x16C) = float(fpu.pop());
    ecx = esp + 0xFA8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E5FE1u);  // LuaObject_Destruct
    push(c, 0xD07A18u);  // "BlurredOnlySpeed"
    ecx = esp + 0x13BC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E5FF7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE4u);
    enter(c, esp, 0xB66270u, 0x7E6006u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x170) = float(fpu.pop());
    ecx = esp + 0x13B8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E601Fu);  // LuaObject_Destruct
    push(c, 0xD07A08u);  // "IdlePowerSpeed"
    edx = esp + 0xFD4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6035u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE5u);
    enter(c, esp, 0xB66270u, 0x7E6044u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x174) = float(fpu.pop());
    ecx = esp + 0xFD0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E605Du);  // LuaObject_Destruct
    push(c, 0xD079F8u);  // "MaxPowerSpeed"
    eax = esp + 0x127C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6073u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE6u);
    enter(c, esp, 0xB66270u, 0x7E6082u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x178) = float(fpu.pop());
    ecx = esp + 0x1278;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E609Bu);  // LuaObject_Destruct
    push(c, 0xD079E4u);  // "RotorSpeedChange"
    ecx = esp + 0xFFC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E60B1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE7u);
    enter(c, esp, 0xB66270u, 0x7E60C0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x17C) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    ecx = esp + 0xFF8;
    enter(c, esp, 0xB67700u, 0x7E60D9u);  // LuaObject_Destruct
    push(c, 0xCE5738u);  // "AirField"
    edx = esp + 0x14FC;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E60F2u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xE8u);
    enter(c, esp, 0xB67690u, 0x7E6104u);  // LuaObject_Assign
    ecx = esp + 0x14F8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6117u);  // LuaObject_Destruct
    push(c, 0xD079D4u);  // "TurnMultiplier"
    eax = esp + 0x1024;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E612Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE9u);
    enter(c, esp, 0xB66270u, 0x7E613Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x180) = float(fpu.pop());
    ecx = esp + 0x1020;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6155u);  // LuaObject_Destruct
    push(c, 0xD079C8u);  // "MinTurnSpd"
    ecx = esp + 0x12A4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E616Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEAu);
    enter(c, esp, 0xB66270u, 0x7E617Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x188) = float(fpu.pop());
    ecx = esp + 0x12A0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6193u);  // LuaObject_Destruct
    push(c, 0xD079C0u);  // "MoveSpd"
    edx = esp + 0x104C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E61A9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEBu);
    enter(c, esp, 0xB66270u, 0x7E61B8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x184) = float(fpu.pop());
    ecx = esp + 0x1048;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E61D1u);  // LuaObject_Destruct
    push(c, 0xD079ACu);  // "PlayerControlSpd"
    eax = esp + 0x13E4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E61E7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xECu);
    enter(c, esp, 0xB66270u, 0x7E61F6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18C) = float(fpu.pop());
    ecx = esp + 0x13E0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E620Fu);  // LuaObject_Destruct
    push(c, 0xD07998u);  // "PlaneSendInterval"
    ecx = esp + 0x1074;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6225u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEDu);
    enter(c, esp, 0xB66270u, 0x7E6234u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x190) = float(fpu.pop());
    ecx = esp + 0x1070;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E624Du);  // LuaObject_Destruct
    push(c, 0xD0798Cu);  // "PlaneGUI"
    edx = esp + 0x12CC;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E6266u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xEEu);
    enter(c, esp, 0xB67690u, 0x7E6278u);  // LuaObject_Assign
    ecx = esp + 0x12C8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E628Bu);  // LuaObject_Destruct
    push(c, 0xD07970u);  // "PitchYawZoomControlLimit"
    eax = esp + 0x109C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E62A1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xEFu);
    enter(c, esp, 0xB66270u, 0x7E62B0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x67C) = float(fpu.pop());
    ecx = esp + 0x1098;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E62C9u);  // LuaObject_Destruct
    push(c, 0xD07958u);  // "RollZoomControlLimit"
    ecx = esp + 0x1484;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E62DFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF0u);
    enter(c, esp, 0xB66270u, 0x7E62EEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x680) = float(fpu.pop());
    ecx = esp + 0x1480;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6307u);  // LuaObject_Destruct
    push(c, 0xD07944u);  // "AltimeterCeiling"
    edx = esp + 0xEBC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E631Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF1u);
    enter(c, esp, 0xB66270u, 0x7E632Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x684) = float(fpu.pop());
    ecx = esp + 0xEB8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6345u);  // LuaObject_Destruct
    push(c, 0xD0792Cu);  // "MouseInputMultiplier"
    eax = esp + 0x12F4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E635Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF2u);
    enter(c, esp, 0xB66270u, 0x7E636Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x688) = float(fpu.pop());
    ecx = esp + 0x12F0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6383u);  // LuaObject_Destruct
    push(c, 0xD07914u);  // "MouseInputDeadZoneMin"
    ecx = esp + 0x10EC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6399u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF3u);
    enter(c, esp, 0xB66270u, 0x7E63A8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x68C) = float(fpu.pop());
    ecx = esp + 0x10E8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E63C1u);  // LuaObject_Destruct
    push(c, 0xD078FCu);  // "MouseInputDeadZoneMax"
    edx = esp + 0x140C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E63D7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF4u);
    enter(c, esp, 0xB66270u, 0x7E63E6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x690) = float(fpu.pop());
    ecx = esp + 0x1408;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E63FFu);  // LuaObject_Destruct
    push(c, 0xD078E0u);  // "MouseInputSmoothTreshold"
    eax = esp + 0x1114;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6415u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF5u);
    enter(c, esp, 0xB66270u, 0x7E6424u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x694) = float(fpu.pop());
    ecx = esp + 0x1110;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E643Du);  // LuaObject_Destruct
    push(c, 0xD078C4u);  // "MouseInputSmoothMultiplier"
    ecx = esp + 0x131C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6453u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF6u);
    enter(c, esp, 0xB66270u, 0x7E6462u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x698) = float(fpu.pop());
    ecx = esp + 0x1318;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E647Bu);  // LuaObject_Destruct
    push(c, 0xD078A8u);  // "MouseInputExponencialWeight"
    edx = esp + 0x113C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6491u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF7u);
    enter(c, esp, 0xB66270u, 0x7E64A0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x69C) = float(fpu.pop());
    ecx = esp + 0x1138;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E64B9u);  // LuaObject_Destruct
    push(c, 0xD07890u);  // "SpeedDisplayMultiplier"
    eax = esp + 0x14D4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E64CFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xF8u);
    enter(c, esp, 0xB66270u, 0x7E64DEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6A0) = float(fpu.pop());
    ecx = esp + 0x14D0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E64F7u);  // LuaObject_Destruct
    push(c, 0xCEA3FCu);  // "Sound"
    ecx = esp + 0x1164;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E6510u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x19E0) = u8(0xF9u);
    enter(c, esp, 0xB67690u, 0x7E6522u);  // LuaObject_Assign
    ecx = esp + 0x1160;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6535u);  // LuaObject_Destruct
    push(c, 0xD07878u);  // "EnginePowerMultiplier"
    edx = esp + 0x1344;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E654Bu);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0xFAu);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E655Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6A4) = float(fpu.pop());
    ecx = esp + 0x1340;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E6573u);  // LuaObject_Destruct
    push(c, 0xD07860u);  // "EngineSpeedMultiplier"
    eax = esp + 0x118C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6589u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFBu);
    enter(c, esp, 0xB66270u, 0x7E6598u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6A8) = float(fpu.pop());
    ecx = esp + 0x1188;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E65B1u);  // LuaObject_Destruct
    push(c, 0xD07850u);  // "IdleOffVolume"
    ecx = esp + 0x1434;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E65C7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFCu);
    enter(c, esp, 0xB66270u, 0x7E65D6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6AC) = float(fpu.pop());
    ecx = esp + 0x1430;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E65EFu);  // LuaObject_Destruct
    push(c, 0xD07840u);  // "EngineMinFreq"
    edx = esp + 0x11B4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6605u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFDu);
    enter(c, esp, 0xB66270u, 0x7E6614u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6B0) = float(fpu.pop());
    ecx = esp + 0x11B0;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E662Du);  // LuaObject_Destruct
    push(c, 0xD07830u);  // "EngineMaxFreq"
    eax = esp + 0x136C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6643u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFEu);
    enter(c, esp, 0xB66270u, 0x7E6652u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6B4) = float(fpu.pop());
    ecx = esp + 0x1368;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E666Bu);  // LuaObject_Destruct
    push(c, 0xD07820u);  // "PitchChangeRate"
    ecx = esp + 0x11DC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6681u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFFu);
    enter(c, esp, 0xB66270u, 0x7E6690u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6B8) = float(fpu.pop());
    ecx = esp + 0x11D8;
    memory<u8>(esp + 0x19DC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x7E66A9u);  // LuaObject_Destruct
    push(c, 0xD0780Cu);  // "VolumeChangeRate"
    edx = esp + 0xA0C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E66BFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x100u;
    enter(c, esp, 0xB66270u, 0x7E66D1u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6BC) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xA08;
    enter(c, esp, 0xB67700u, 0x7E66EAu);  // LuaObject_Destruct
    push(c, 0xD077FCu);  // "IdleSafetyTime"
    eax = esp + 0x584;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6700u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x101u;
    enter(c, esp, 0xB66270u, 0x7E6712u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C0) = float(fpu.pop());
    ecx = esp + 0x580;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E672Bu);  // LuaObject_Destruct
    push(c, 0xD077E4u);  // "EngineFreqLimitSpdMul"
    ecx = esp + 0xC64;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6741u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x102u;
    enter(c, esp, 0xB66270u, 0x7E6753u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C4) = float(fpu.pop());
    ecx = esp + 0xC60;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E676Cu);  // LuaObject_Destruct
    push(c, 0xD077D0u);  // "EngineFreqLimitMax"
    edx = esp + 0x5AC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6782u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x103u;
    enter(c, esp, 0xB66270u, 0x7E6794u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6C8) = float(fpu.pop());
    ecx = esp + 0x5A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E67ADu);  // LuaObject_Destruct
    push(c, 0xD077BCu);  // "IdleAndEngineVolMax"
    eax = esp + 0xA34;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E67C3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x104u;
    enter(c, esp, 0xB66270u, 0x7E67D5u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x6CC) = float(fpu.pop());
    ecx = esp + 0xA30;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E67EEu);  // LuaObject_Destruct
    push(c, 0xD077A8u);  // "WindVolMinSpdRatio"
    ecx = esp + 0x5D4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6804u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x105u;
    enter(c, esp, 0xB66270u, 0x7E6816u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x24) = float(fpu.pop());
    ecx = esp + 0x5D0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E682Cu);  // LuaObject_Destruct
    push(c, 0xD07794u);  // "WindVolMaxSpdRatio"
    edx = esp + 0xE1C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6842u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x106u;
    enter(c, esp, 0xB66270u, 0x7E6854u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x28) = float(fpu.pop());
    ecx = esp + 0xE18;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E686Au);  // LuaObject_Destruct
    push(c, 0xD0777Cu);  // "WindPitchMinSpdRatio"
    eax = esp + 0x5FC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6880u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x107u;
    enter(c, esp, 0xB66270u, 0x7E6892u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C) = float(fpu.pop());
    ecx = esp + 0x5F8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E68A8u);  // LuaObject_Destruct
    push(c, 0xD07764u);  // "WindPitchMaxSpdRatio"
    ecx = esp + 0xA5C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E68BEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x108u;
    enter(c, esp, 0xB66270u, 0x7E68D0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x30) = float(fpu.pop());
    ecx = esp + 0xA58;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E68E6u);  // LuaObject_Destruct
    push(c, 0xD07754u);  // "WindPitchMin"
    edx = esp + 0x624;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E68FCu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x109u;
    enter(c, esp, 0xB66270u, 0x7E690Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x34) = float(fpu.pop());
    ecx = esp + 0x620;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6924u);  // LuaObject_Destruct
    push(c, 0xD07744u);  // "WindPitchMax"
    eax = esp + 0xC8C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E693Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Au;
    enter(c, esp, 0xB66270u, 0x7E694Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x38) = float(fpu.pop());
    ecx = esp + 0xC88;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6962u);  // LuaObject_Destruct
    push(c, 0xD07730u);  // "FallVolMinSpdRatio"
    ecx = esp + 0x64C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6978u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Bu;
    enter(c, esp, 0xB66270u, 0x7E698Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C) = float(fpu.pop());
    ecx = esp + 0x648;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E69A0u);  // LuaObject_Destruct
    push(c, 0xD0771Cu);  // "FallVolMaxSpdRatio"
    edx = esp + 0xA84;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E69B6u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Cu;
    enter(c, esp, 0xB66270u, 0x7E69C8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x40) = float(fpu.pop());
    ecx = esp + 0xA80;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E69DEu);  // LuaObject_Destruct
    push(c, 0xD07704u);  // "FallPitchMinSpdRatio"
    eax = esp + 0x674;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E69F4u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Du;
    enter(c, esp, 0xB66270u, 0x7E6A06u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x44) = float(fpu.pop());
    ecx = esp + 0x670;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6A1Cu);  // LuaObject_Destruct
    push(c, 0xD076ECu);  // "FallPitchMaxSpdRatio"
    ecx = esp + 0xDA4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6A32u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Eu;
    enter(c, esp, 0xB66270u, 0x7E6A44u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x48) = float(fpu.pop());
    ecx = esp + 0xDA0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6A5Au);  // LuaObject_Destruct
    push(c, 0xD076DCu);  // "FallPitchMin"
    edx = esp + 0x69C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6A70u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x10Fu;
    enter(c, esp, 0xB66270u, 0x7E6A82u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C) = float(fpu.pop());
    ecx = esp + 0x698;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6A98u);  // LuaObject_Destruct
    push(c, 0xD076CCu);  // "FallPitchMax"
    eax = esp + 0xAAC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6AAEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x110u;
    enter(c, esp, 0xB66270u, 0x7E6AC0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x50) = float(fpu.pop());
    ecx = esp + 0xAA8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6AD6u);  // LuaObject_Destruct
    push(c, 0xD076C4u);  // "UnitAI"
    ecx = esp + 0x6C4;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E6AEFu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x111u;
    enter(c, esp, 0xB67690u, 0x7E6B04u);  // LuaObject_Assign
    ecx = esp + 0x6C0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6B17u);  // LuaObject_Destruct
    push(c, 0xD076B4u);  // "StopClearSpeed"
    edx = esp + 0xCB4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6B2Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x112u;
    enter(c, esp, 0xB66270u, 0x7E6B3Fu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x530) = float(fpu.pop());
    ecx = esp + 0xCB0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6B58u);  // LuaObject_Destruct
    push(c, 0xD076A4u);  // "StopClearAlt"
    eax = esp + 0x6EC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6B6Eu);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x113u;
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E6B80u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x534) = float(fpu.pop());
    ecx = esp + 0x6E8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6B99u);  // LuaObject_Destruct
    push(c, 0xD0769Cu);  // "Retreat"
    ecx = esp + 0xAD4;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E6BB2u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x114u;
    enter(c, esp, 0xB67690u, 0x7E6BC7u);  // LuaObject_Assign
    ecx = esp + 0xAD0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6BDAu);  // LuaObject_Destruct
    push(c, 0xD07690u);  // "ExitDist"
    edx = esp + 0x714;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6BF0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x115u;
    enter(c, esp, 0xB66270u, 0x7E6C02u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x348) = float(fpu.pop());
    ecx = esp + 0x710;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6C1Bu);  // LuaObject_Destruct
    push(c, 0xD07684u);  // "ExitTime"
    eax = esp + 0xE6C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6C31u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x116u;
    enter(c, esp, 0xB66270u, 0x7E6C43u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x34C) = float(fpu.pop());
    ecx = esp + 0xE68;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6C5Cu);  // LuaObject_Destruct
    push(c, 0xD07670u);  // "WarningRepeatTime"
    ecx = esp + 0x73C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6C72u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x117u;
    enter(c, esp, 0xB66270u, 0x7E6C84u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x350) = float(fpu.pop());
    ecx = esp + 0x738;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6C9Du);  // LuaObject_Destruct
    push(c, 0xD07660u);  // "ParatrooperDrop"
    edx = esp + 0x2B4;
    push(c, edx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0x7E6CB6u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x118u;
    enter(c, esp, 0xB67690u, 0x7E6CCBu);  // LuaObject_Assign
    ecx = esp + 0x2B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6CDEu);  // LuaObject_Destruct
    push(c, 0xD07654u);  // "MinAltitude"
    eax = esp + 0x764;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6CF4u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x119u;
    enter(c, esp, 0xB66270u, 0x7E6D06u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x354) = float(fpu.pop());
    ecx = esp + 0x760;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6D1Fu);  // LuaObject_Destruct
    push(c, 0xD07648u);  // "MaxAltitude"
    ecx = esp + 0xCDC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6D35u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Au;
    enter(c, esp, 0xB66270u, 0x7E6D47u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x358) = float(fpu.pop());
    ecx = esp + 0xCD8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6D60u);  // LuaObject_Destruct
    push(c, 0xD07640u);  // "General"
    edx = esp + 0x78C;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E6D79u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x11Bu;
    enter(c, esp, 0xB67690u, 0x7E6D8Eu);  // LuaObject_Assign
    ecx = esp + 0x788;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6DA1u);  // LuaObject_Destruct
    push(c, 0xD07634u);  // "DropDist"
    eax = esp + 0xB24;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6DB7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Cu;
    enter(c, esp, 0xB66270u, 0x7E6DC9u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x548) = float(fpu.pop());
    ecx = esp + 0xB20;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6DE2u);  // LuaObject_Destruct
    push(c, 0xD07628u);  // "ClimbDist"
    ecx = esp + 0x7B4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6DF8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Du;
    enter(c, esp, 0xB66270u, 0x7E6E0Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x544) = float(fpu.pop());
    ecx = esp + 0x7B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6E23u);  // LuaObject_Destruct
    push(c, 0xD0761Cu);  // "WaggleLimit"
    edx = esp + 0xDCC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6E39u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Eu;
    enter(c, esp, 0xB66270u, 0x7E6E4Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x538) = float(fpu.pop());
    ecx = esp + 0xDC8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6E64u);  // LuaObject_Destruct
    push(c, 0xD0760Cu);  // "SoftHdgLimit"
    eax = esp + 0x7DC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6E7Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x11Fu;
    enter(c, esp, 0xB66270u, 0x7E6E8Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x570) = float(fpu.pop());
    ecx = esp + 0x7D8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6EA5u);  // LuaObject_Destruct
    push(c, 0xD07600u);  // "SoftHdgZone"
    ecx = esp + 0xB4C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6EBBu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A238u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x120u;
    enter(c, esp, 0xB66330u, 0x7E6ED7u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x574) = float(fpu.pop());
    ecx = esp + 0xB48;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6EF0u);  // LuaObject_Destruct
    push(c, 0xD075F4u);  // "SoftHdgMul"
    edx = esp + 0x804;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6F06u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x121u;
    enter(c, esp, 0xB66270u, 0x7E6F18u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x56C) = float(fpu.pop());
    ecx = esp + 0x800;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6F31u);  // LuaObject_Destruct
    push(c, 0xD075E4u);  // "SoftRollCtrl"
    eax = esp + 0xD04;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6F47u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x122u;
    enter(c, esp, 0xB66270u, 0x7E6F59u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x578) = float(fpu.pop());
    ecx = esp + 0xD00;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6F72u);  // LuaObject_Destruct
    push(c, 0xD075D8u);  // "SoftRollMul"
    ecx = esp + 0x82C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E6F88u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x123u;
    enter(c, esp, 0xB66270u, 0x7E6F9Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x57C) = float(fpu.pop());
    ecx = esp + 0x828;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E6FB3u);  // LuaObject_Destruct
    fpu.push(memory<float>(ebp + 0x57C));
    fpu.push(1.0);
    push(c, 0xD075CCu);  // "CruisingAlt"
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    edx = esp + 0xB74;
    push(c, edx);
    ecx = esp + 0x18;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x578));
    memory<float>(ebp + 0x580) = float(fpu.pop());
    enter(c, esp, 0xB67800u, 0x7E6FDFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x124u;
    enter(c, esp, 0xB66270u, 0x7E6FF1u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x53C) = float(fpu.pop());
    ecx = esp + 0xB70;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E700Au);  // LuaObject_Destruct
    push(c, 0xD075BCu);  // "MaxAltOffset"
    eax = esp + 0x854;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7020u);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x125u;
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E7032u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x540) = float(fpu.pop());
    ecx = esp + 0x850;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E704Bu);  // LuaObject_Destruct
    push(c, 0xD075B0u);  // "GuardDist"
    ecx = esp + 0xE44;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7061u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x126u;
    enter(c, esp, 0xB66270u, 0x7E7073u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x594) = float(fpu.pop());
    ecx = esp + 0xE40;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E708Cu);  // LuaObject_Destruct
    push(c, 0xD07598u);  // "DropAllEquipmentPercent"
    edx = esp + 0x87C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E70A2u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x127u;
    enter(c, esp, 0xB66270u, 0x7E70B4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5F4) = float(fpu.pop());
    ecx = esp + 0x878;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E70CDu);  // LuaObject_Destruct
    push(c, 0xD07588u);  // "LeaveAlonePwr"
    eax = esp + 0xB9C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E70E3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x128u;
    enter(c, esp, 0xB66270u, 0x7E70F5u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x598) = float(fpu.pop());
    ecx = esp + 0xB98;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E710Eu);  // LuaObject_Destruct
    push(c, 0xD07578u);  // "MinTurnCircle"
    ecx = esp + 0x8A4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7124u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x129u;
    enter(c, esp, 0xB66270u, 0x7E7136u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x54C) = float(fpu.pop());
    ecx = esp + 0x8A0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E714Fu);  // LuaObject_Destruct
    push(c, 0xD07564u);  // "TurnRollLimitSmall"
    edx = esp + 0xD2C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7165u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x12Au;
    enter(c, esp, 0xB66270u, 0x7E7177u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x59C) = float(fpu.pop());
    ecx = esp + 0xD28;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7190u);  // LuaObject_Destruct
    push(c, 0xD07550u);  // "TurnRollLimitLarge"
    eax = esp + 0x184;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E71A6u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x12Bu;
    enter(c, esp, 0xB66270u, 0x7E71B8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5A0) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x180;
    enter(c, esp, 0xB67700u, 0x7E71D1u);  // LuaObject_Destruct
    push(c, 0xD0753Cu);  // "HdgDiffCalcLimit"
    ecx = esp + 0xE4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E71E7u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x184;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x12Cu;
    enter(c, esp, 0xB67720u, 0x7E7203u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Du);
    enter(c, esp, 0xB66270u, 0x7E7212u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x584) = float(fpu.pop());
    ecx = esp + 0x180;
    memory<u8>(esp + 0x19DC) = u8(0x2Cu);
    enter(c, esp, 0xB67700u, 0x7E722Cu);  // LuaObject_Destruct
    ecx = esp + 0xE0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E723Fu);  // LuaObject_Destruct
    push(c, 0xD0753Cu);  // "HdgDiffCalcLimit"
    eax = esp + 0x318;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7255u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE4;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x12Eu;
    enter(c, esp, 0xB67720u, 0x7E7271u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x2Fu);
    enter(c, esp, 0xB66270u, 0x7E7280u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x588) = float(fpu.pop());
    ecx = esp + 0xE0;
    memory<u8>(esp + 0x19DC) = u8(0x2Eu);
    enter(c, esp, 0xB67700u, 0x7E729Au);  // LuaObject_Destruct
    ecx = esp + 0x314;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E72ADu);  // LuaObject_Destruct
    push(c, 0xD07528u);  // "HdgDiffCalcMinPitch"
    edx = esp + 0x340;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E72C3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x130u;
    enter(c, esp, 0xB66270u, 0x7E72D5u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x58C) = float(fpu.pop());
    ecx = esp + 0x33C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E72EEu);  // LuaObject_Destruct
    push(c, 0xD07514u);  // "HdgDiffCalcMinRoll"
    eax = esp + 0x368;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7304u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x131u;
    enter(c, esp, 0xB66270u, 0x7E7316u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x590) = float(fpu.pop());
    ecx = esp + 0x364;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E732Fu);  // LuaObject_Destruct
    push(c, 0xD074FCu);  // "DiveBombRollAngleMin"
    ecx = esp + 0x390;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7345u);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x132u;
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E7357u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x554) = float(fpu.pop());
    ecx = esp + 0x38C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7370u);  // LuaObject_Destruct
    push(c, 0xD074E4u);  // "DiveBombRollAngleMax"
    edx = esp + 0x3B8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7386u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x133u;
    enter(c, esp, 0xB66270u, 0x7E7398u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x558) = float(fpu.pop());
    ecx = esp + 0x3B4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E73B1u);  // LuaObject_Destruct
    push(c, 0xD074C8u);  // "DiveBombRollAngleMinPitch"
    eax = esp + 0x3E0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E73C7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x134u;
    enter(c, esp, 0xB66270u, 0x7E73D9u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x55C) = float(fpu.pop());
    ecx = esp + 0x3DC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E73F2u);  // LuaObject_Destruct
    push(c, 0xD074ACu);  // "DiveBombRollAngleMaxPitch"
    ecx = esp + 0x408;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7408u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x135u;
    enter(c, esp, 0xB66270u, 0x7E741Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x560) = float(fpu.pop());
    ecx = esp + 0x404;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7433u);  // LuaObject_Destruct
    push(c, 0xD07494u);  // "DiveBombPitchAngleMin"
    edx = esp + 0x430;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7449u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x136u;
    enter(c, esp, 0xB66270u, 0x7E745Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x564) = float(fpu.pop());
    ecx = esp + 0x42C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7474u);  // LuaObject_Destruct
    push(c, 0xD0747Cu);  // "DiveBombPitchAngleMax"
    eax = esp + 0x1AC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E748Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x137u;
    enter(c, esp, 0xB66270u, 0x7E749Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x568) = float(fpu.pop());
    ecx = esp + 0x1A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E74B5u);  // LuaObject_Destruct
    push(c, 0xD0746Cu);  // "WingmenWaitDist"
    ecx = esp + 0x224;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E74CBu);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x1AC;
    memory<u32>(esp + 0x19E0) = 0x138u;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0x7E74E7u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x39u);
    enter(c, esp, 0xB66270u, 0x7E74F6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5CC) = float(fpu.pop());
    ecx = esp + 0x1A8;
    memory<u8>(esp + 0x19DC) = u8(0x38u);
    enter(c, esp, 0xB67700u, 0x7E7510u);  // LuaObject_Destruct
    ecx = esp + 0x220;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7523u);  // LuaObject_Destruct
    push(c, 0xD0746Cu);  // "WingmenWaitDist"
    eax = esp + 0x4A8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7539u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x224;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x13Au;
    enter(c, esp, 0xB67720u, 0x7E7555u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x3Bu);
    enter(c, esp, 0xB66270u, 0x7E7564u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5D0) = float(fpu.pop());
    ecx = esp + 0x220;
    memory<u8>(esp + 0x19DC) = u8(0x3Au);
    enter(c, esp, 0xB67700u, 0x7E757Eu);  // LuaObject_Destruct
    ecx = esp + 0x4A4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7591u);  // LuaObject_Destruct
    push(c, 0xD07458u);  // "LevelBombAngleMax"
    edx = esp + 0x4D0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E75A7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Cu;
    enter(c, esp, 0xB66270u, 0x7E75B9u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x4CC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E75D2u);  // LuaObject_Destruct
    push(c, 0xD07458u);  // "LevelBombAngleMax"
    eax = esp + 0x4F8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E75E8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Du;
    enter(c, esp, 0xB66270u, 0x7E75FAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x4F4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7613u);  // LuaObject_Destruct
    push(c, 0xD07458u);  // "LevelBombAngleMax"
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7629u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Eu;
    enter(c, esp, 0xB66270u, 0x7E763Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x51C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7654u);  // LuaObject_Destruct
    push(c, 0xD07458u);  // "LevelBombAngleMax"
    edx = esp + 0x1D4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E766Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x13Fu;
    enter(c, esp, 0xB66270u, 0x7E767Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x550) = float(fpu.pop());
    ecx = esp + 0x1D0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7695u);  // LuaObject_Destruct
    push(c, 0xD07444u);  // "YawTurnRollRange"
    eax = esp + 0xF8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E76ABu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x140u;
    enter(c, esp, 0xB67720u, 0x7E76C7u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x41u);
    enter(c, esp, 0xB66270u, 0x7E76D6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5B4) = float(fpu.pop());
    ecx = esp + 0x1D0;
    memory<u8>(esp + 0x19DC) = u8(0x40u);
    enter(c, esp, 0xB67700u, 0x7E76F0u);  // LuaObject_Destruct
    ecx = esp + 0xF4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7703u);  // LuaObject_Destruct
    push(c, 0xD07444u);  // "YawTurnRollRange"
    edx = esp + 0x598;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7719u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xF8;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x142u;
    enter(c, esp, 0xB67720u, 0x7E7735u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x43u);
    enter(c, esp, 0xB66270u, 0x7E7744u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5B8) = float(fpu.pop());
    ecx = esp + 0xF4;
    memory<u8>(esp + 0x19DC) = u8(0x42u);
    enter(c, esp, 0xB67700u, 0x7E775Eu);  // LuaObject_Destruct
    ecx = esp + 0x594;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7771u);  // LuaObject_Destruct
    push(c, 0xD07434u);  // "YawTurnMaxPitch"
    edx = esp + 0x120;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7787u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x144u;
    enter(c, esp, 0xB66270u, 0x7E7799u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5BC) = float(fpu.pop());
    ecx = esp + 0x11C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E77B2u);  // LuaObject_Destruct
    push(c, 0xD0741Cu);  // "TurnRollPitchLimitPitch"
    eax = esp + 0x148;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E77C8u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x120;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x145u;
    enter(c, esp, 0xB67720u, 0x7E77E4u);  // LuaObject_GetByIndex
    memory<u8>(esp + 0x19DC) = u8(0x46u);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E77F3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5A4) = float(fpu.pop());
    ecx = esp + 0x11C;
    memory<u8>(esp + 0x19DC) = u8(0x45u);
    enter(c, esp, 0xB67700u, 0x7E780Du);  // LuaObject_Destruct
    ecx = esp + 0x144;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7820u);  // LuaObject_Destruct
    push(c, 0xD0741Cu);  // "TurnRollPitchLimitPitch"
    edx = esp + 0x170;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7836u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x148;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x147u;
    enter(c, esp, 0xB67720u, 0x7E7852u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x48u);
    enter(c, esp, 0xB66270u, 0x7E7861u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5A8) = float(fpu.pop());
    ecx = esp + 0x144;
    memory<u8>(esp + 0x19DC) = u8(0x47u);
    enter(c, esp, 0xB67700u, 0x7E787Bu);  // LuaObject_Destruct
    ecx = esp + 0x16C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E788Eu);  // LuaObject_Destruct
    push(c, 0xD07404u);  // "TurnRollPitchLimitRoll"
    edx = esp + 0x198;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E78A4u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x170;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x149u;
    enter(c, esp, 0xB67720u, 0x7E78C0u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Au);
    enter(c, esp, 0xB66270u, 0x7E78CFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5AC) = float(fpu.pop());
    ecx = esp + 0x16C;
    memory<u8>(esp + 0x19DC) = u8(0x49u);
    enter(c, esp, 0xB67700u, 0x7E78E9u);  // LuaObject_Destruct
    ecx = esp + 0x194;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E78FCu);  // LuaObject_Destruct
    push(c, 0xD07404u);  // "TurnRollPitchLimitRoll"
    edx = esp + 0x660;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7912u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x198;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x14Bu;
    enter(c, esp, 0xB67720u, 0x7E792Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Cu);
    enter(c, esp, 0xB66270u, 0x7E793Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5B0) = float(fpu.pop());
    ecx = esp + 0x194;
    memory<u8>(esp + 0x19DC) = u8(0x4Bu);
    enter(c, esp, 0xB67700u, 0x7E7957u);  // LuaObject_Destruct
    ecx = esp + 0x65C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E796Au);  // LuaObject_Destruct
    push(c, 0xD073F0u);  // "PitchTurnMaxPitch"
    edx = esp + 0x1C0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7980u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x14Du;
    enter(c, esp, 0xB66270u, 0x7E7992u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C0) = float(fpu.pop());
    ecx = esp + 0x1BC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E79ABu);  // LuaObject_Destruct
    push(c, 0xD073DCu);  // "PitchTurnHdgRange"
    eax = esp + 0x1E8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E79C1u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x1C0;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x14Eu;
    enter(c, esp, 0xB67720u, 0x7E79DDu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x4Fu);
    enter(c, esp, 0xB66270u, 0x7E79ECu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C4) = float(fpu.pop());
    ecx = esp + 0x1BC;
    memory<u8>(esp + 0x19DC) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0x7E7A06u);  // LuaObject_Destruct
    ecx = esp + 0x1E4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7A19u);  // LuaObject_Destruct
    push(c, 0xD073DCu);  // "PitchTurnHdgRange"
    edx = esp + 0x6D8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7A2Fu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x1E8;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x150u;
    enter(c, esp, 0xB67720u, 0x7E7A4Bu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x51u);
    enter(c, esp, 0xB66270u, 0x7E7A5Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5C8) = float(fpu.pop());
    ecx = esp + 0x1E4;
    memory<u8>(esp + 0x19DC) = u8(0x50u);
    enter(c, esp, 0xB67700u, 0x7E7A74u);  // LuaObject_Destruct
    ecx = esp + 0x6D4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7A87u);  // LuaObject_Destruct
    push(c, 0xD073C8u);  // "YawCtrlSetTimeMul"
    edx = esp + 0x700;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7A9Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x152u;
    enter(c, esp, 0xB66270u, 0x7E7AAFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5D4) = float(fpu.pop());
    ecx = esp + 0x6FC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7AC8u);  // LuaObject_Destruct
    push(c, 0xD073B4u);  // "PitchCtrlSetTimeMul"
    eax = esp + 0x728;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7ADEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x153u;
    enter(c, esp, 0xB66270u, 0x7E7AF0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5D8) = float(fpu.pop());
    ecx = esp + 0x724;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7B09u);  // LuaObject_Destruct
    push(c, 0xD073A0u);  // "MoveCircleMinAngle"
    ecx = esp + 0x750;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7B1Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x154u;
    enter(c, esp, 0xB66270u, 0x7E7B31u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5DC) = float(fpu.pop());
    ecx = esp + 0x74C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7B4Au);  // LuaObject_Destruct
    push(c, 0xD0738Cu);  // "MoveCircleMaxAngle"
    edx = esp + 0x778;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7B60u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x155u;
    enter(c, esp, 0xB66270u, 0x7E7B72u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5E0) = float(fpu.pop());
    ecx = esp + 0x774;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7B8Bu);  // LuaObject_Destruct
    push(c, 0xD07374u);  // "MoveCircleFollowedDist"
    eax = esp + 0x7A0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7BA1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x156u;
    enter(c, esp, 0xB66270u, 0x7E7BB3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5E4) = float(fpu.pop());
    ecx = esp + 0x79C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7BCCu);  // LuaObject_Destruct
    push(c, 0xD0735Cu);  // "TrgSpeedCorrMinPitch"
    ecx = esp + 0x7C8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7BE2u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x157u;
    enter(c, esp, 0xB66270u, 0x7E7BF4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5E8) = float(fpu.pop());
    ecx = esp + 0x7C4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7C0Du);  // LuaObject_Destruct
    push(c, 0xD07344u);  // "TrgSpeedCorrSpeedMul"
    edx = esp + 0x7F0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7C23u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x158u;
    enter(c, esp, 0xB66270u, 0x7E7C35u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5EC) = float(fpu.pop());
    ecx = esp + 0x7EC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7C4Eu);  // LuaObject_Destruct
    push(c, 0xD0732Cu);  // "TrgSpeedCorrMulDecay"
    eax = esp + 0x818;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7C64u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x159u;
    enter(c, esp, 0xB66270u, 0x7E7C76u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5F0) = float(fpu.pop());
    ecx = esp + 0x814;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7C8Fu);  // LuaObject_Destruct
    push(c, 0xD07320u);  // "Avoidance"
    ecx = esp + 0x840;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E7CA8u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x15Au;
    enter(c, esp, 0xB67690u, 0x7E7CBDu);  // LuaObject_Assign
    ecx = esp + 0x83C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E7CD0u);  // LuaObject_Destruct
    ecx = esp + 0x38;
    enter(c, esp, 0xB65F50u, 0x7E7CD9u);  // LuaObject_Construct
    push(c, 0xD07318u);  // "Gunfire"
    edx = esp + 0x868;
    push(c, edx);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x19E4) = 0x15Bu;
    enter(c, esp, 0xB67800u, 0x7E7CFAu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x19E0) = u8(0x5Cu);
    enter(c, esp, 0xB67690u, 0x7E7D0Cu);  // LuaObject_Assign
    ecx = esp + 0x864;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7D20u);  // LuaObject_Destruct
    push(c, 0xD0730Cu);  // "MaxWeight"
    eax = esp + 0x890;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7D36u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Du);
    enter(c, esp, 0xB66270u, 0x7E7D45u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5F8) = float(fpu.pop());
    ecx = esp + 0x88C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7D5Fu);  // LuaObject_Destruct
    push(c, 0xD07300u);  // "WeightInc"
    ecx = esp + 0x8B8;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7D75u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Eu);
    enter(c, esp, 0xB66270u, 0x7E7D84u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x5FC) = float(fpu.pop());
    ecx = esp + 0x8B4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7D9Eu);  // LuaObject_Destruct
    push(c, 0xD072F4u);  // "WeightDec"
    edx = esp + 0x210;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7DB4u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x5Fu);
    enter(c, esp, 0xB66270u, 0x7E7DC3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x600) = float(fpu.pop());
    ecx = esp + 0x20C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7DDDu);  // LuaObject_Destruct
    push(c, 0xD072E8u);  // "AvoidTime"
    eax = esp + 0x24C;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7DF3u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x210;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x60u);
    enter(c, esp, 0xB67720u, 0x7E7E0Cu);  // LuaObject_GetByIndex
    memory<u8>(esp + 0x19DC) = u8(0x61u);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E7E1Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x604) = float(fpu.pop());
    ecx = esp + 0x20C;
    memory<u8>(esp + 0x19DC) = u8(0x60u);
    enter(c, esp, 0xB67700u, 0x7E7E35u);  // LuaObject_Destruct
    ecx = esp + 0x248;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7E49u);  // LuaObject_Destruct
    push(c, 0xD072E8u);  // "AvoidTime"
    edx = esp + 0x274;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7E5Fu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x24C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x62u);
    enter(c, esp, 0xB67720u, 0x7E7E78u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x63u);
    enter(c, esp, 0xB66270u, 0x7E7E87u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x608) = float(fpu.pop());
    ecx = esp + 0x248;
    memory<u8>(esp + 0x19DC) = u8(0x62u);
    enter(c, esp, 0xB67700u, 0x7E7EA1u);  // LuaObject_Destruct
    ecx = esp + 0x270;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7EB5u);  // LuaObject_Destruct
    push(c, 0xD072DCu);  // "WaitTime"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7ECBu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x64u);
    enter(c, esp, 0xB67720u, 0x7E7EE4u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x65u);
    enter(c, esp, 0xB66270u, 0x7E7EF3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x60C) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0x19DC) = u8(0x64u);
    enter(c, esp, 0xB67700u, 0x7E7F0Du);  // LuaObject_Destruct
    ecx = esp + 0x298;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7F21u);  // LuaObject_Destruct
    push(c, 0xD072DCu);  // "WaitTime"
    edx = esp + 0x980;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7F37u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x29C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x19E4) = u8(0x66u);
    enter(c, esp, 0xB67720u, 0x7E7F50u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x67u);
    enter(c, esp, 0xB66270u, 0x7E7F5Fu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x610) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0x19DC) = u8(0x66u);
    enter(c, esp, 0xB67700u, 0x7E7F79u);  // LuaObject_Destruct
    ecx = esp + 0x97C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7F8Du);  // LuaObject_Destruct
    push(c, 0xD072CCu);  // "BomberVSGunfire"
    edx = esp + 0x9A8;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E7FA3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x68u);
    enter(c, esp, 0xB66270u, 0x7E7FB2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x614) = float(fpu.pop());
    ecx = esp + 0x9A4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E7FCCu);  // LuaObject_Destruct
    push(c, 0xCE6928u);  // "Vehicle"
    eax = esp + 0x9D0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E7FE2u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x19E0) = u8(0x69u);
    enter(c, esp, 0xB67690u, 0x7E7FF4u);  // LuaObject_Assign
    ecx = esp + 0x9CC;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E8008u);  // LuaObject_Destruct
    push(c, 0xD0730Cu);  // "MaxWeight"
    ecx = esp + 0x9F8;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E801Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Au);
    enter(c, esp, 0xB66270u, 0x7E802Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x618) = float(fpu.pop());
    ecx = esp + 0x9F4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E8047u);  // LuaObject_Destruct
    push(c, 0xD07300u);  // "WeightInc"
    edx = esp + 0xA20;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E805Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Bu);
    enter(c, esp, 0xB66270u, 0x7E806Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x61C) = float(fpu.pop());
    ecx = esp + 0xA1C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E8086u);  // LuaObject_Destruct
    push(c, 0xD072F4u);  // "WeightDec"
    eax = esp + 0xA48;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E809Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Cu);
    enter(c, esp, 0xB66270u, 0x7E80ABu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x620) = float(fpu.pop());
    ecx = esp + 0xA44;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E80C5u);  // LuaObject_Destruct
    push(c, 0xD072C0u);  // "MinCollTime"
    ecx = esp + 0xA70;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E80DBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Du);
    enter(c, esp, 0xB66270u, 0x7E80EAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x624) = float(fpu.pop());
    ecx = esp + 0xA6C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E8104u);  // LuaObject_Destruct
    push(c, 0xD072B4u);  // "MinPlaneSpd"
    edx = esp + 0xA98;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E811Au);  // LuaObject_GetByName
    memory<u8>(esp + 0x19DC) = u8(0x6Eu);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E8129u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x62C) = float(fpu.pop());
    ecx = esp + 0xA94;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E8143u);  // LuaObject_Destruct
    push(c, 0xD072A0u);  // "MaxDistMultiplier"
    eax = esp + 0xAC0;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E8159u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x6Fu);
    enter(c, esp, 0xB66270u, 0x7E8168u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x634) = float(fpu.pop());
    ecx = esp + 0xABC;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E8182u);  // LuaObject_Destruct
    push(c, 0xD0728Cu);  // "MinDistMultiplier"
    ecx = esp + 0xAE8;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E8198u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x70u);
    enter(c, esp, 0xB66270u, 0x7E81A7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x638) = float(fpu.pop());
    ecx = esp + 0xAE4;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E81C1u);  // LuaObject_Destruct
    push(c, 0xD07280u);  // "AvoidSpdMul"
    edx = esp + 0xB10;
    push(c, edx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E81D7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x71u);
    enter(c, esp, 0xB66270u, 0x7E81E6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x628) = float(fpu.pop());
    ecx = esp + 0xB0C;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E8200u);  // LuaObject_Destruct
    push(c, 0xD07270u);  // "UseRollStrength"
    eax = esp + 0xB38;
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E8216u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x72u);
    enter(c, esp, 0xB66270u, 0x7E8225u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x630) = float(fpu.pop());
    ecx = esp + 0xB34;
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E823Fu);  // LuaObject_Destruct
    push(c, 0xD0725Cu);  // "BomberVSSmallPlane"
    ecx = esp + 0xB60;
    push(c, ecx);
    ecx = esp + 0x40;
    enter(c, esp, 0xB67800u, 0x7E8255u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x73u);
    enter(c, esp, 0xB66250u, 0x7E8264u);  // LuaObject_GetBoolean
    ecx = esp + 0xB5C;
    memory<u8>(ebp + 0x63C) = u8(u8(eax));
    memory<u8>(esp + 0x19DC) = u8(0x5Bu);
    enter(c, esp, 0xB67700u, 0x7E827Eu);  // LuaObject_Destruct
    ecx = esp + 0x38;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E828Eu);  // LuaObject_Destruct
    push(c, 0xD07254u);  // "MoveTo"
    edx = esp + 0xB88;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E82A7u);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x174u;
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, 0xB67690u, 0x7E82BCu);  // LuaObject_Assign
    ecx = esp + 0xB84;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E82CFu);  // LuaObject_Destruct
    push(c, 0xD07240u);  // "SmallPlaneTravelAlt"
    eax = esp + 0xBB0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E82E5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x175u;
    enter(c, esp, 0xB66270u, 0x7E82F7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x35C) = float(fpu.pop());
    ecx = esp + 0xBAC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8310u);  // LuaObject_Destruct
    push(c, 0xD0722Cu);  // "LargePlaneTravelAlt"
    ecx = esp + 0xBD8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8326u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x176u;
    enter(c, esp, 0xB66270u, 0x7E8338u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x360) = float(fpu.pop());
    ecx = esp + 0xBD4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8351u);  // LuaObject_Destruct
    push(c, 0xD0721Cu);  // "TravelAltRandom"
    edx = esp + 0x238;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8367u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x177u;
    enter(c, esp, 0xB66270u, 0x7E8379u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x364) = float(fpu.pop());
    ecx = esp + 0x234;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8392u);  // LuaObject_Destruct
    push(c, 0xD07210u);  // "FollowDist"
    eax = esp + 0x15C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E83A8u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x238;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x178u;
    enter(c, esp, 0xB67720u, 0x7E83C4u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x79u);
    enter(c, esp, 0xB66270u, 0x7E83D3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x368) = float(fpu.pop());
    ecx = esp + 0x234;
    memory<u8>(esp + 0x19DC) = u8(0x78u);
    enter(c, esp, 0xB67700u, 0x7E83EDu);  // LuaObject_Destruct
    ecx = esp + 0x158;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8400u);  // LuaObject_Destruct
    push(c, 0xD07210u);  // "FollowDist"
    edx = esp + 0xC50;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8416u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x15C;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x17Au;
    enter(c, esp, 0xB67720u, 0x7E8432u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x7Bu);
    enter(c, esp, 0xB66270u, 0x7E8441u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x36C) = float(fpu.pop());
    ecx = esp + 0x158;
    memory<u8>(esp + 0x19DC) = u8(0x7Au);
    enter(c, esp, 0xB67700u, 0x7E845Bu);  // LuaObject_Destruct
    ecx = esp + 0xC4C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E846Eu);  // LuaObject_Destruct
    push(c, 0xD07204u);  // "ClosingDist"
    edx = esp + 0xC78;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8484u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Cu;
    enter(c, esp, 0xB66270u, 0x7E8496u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x370) = float(fpu.pop());
    ecx = esp + 0xC74;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E84AFu);  // LuaObject_Destruct
    push(c, 0xD071F4u);  // "CircleAltDiff"
    eax = esp + 0xCA0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E84C5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Du;
    enter(c, esp, 0xB66270u, 0x7E84D7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x378) = float(fpu.pop());
    ecx = esp + 0xC9C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E84F0u);  // LuaObject_Destruct
    push(c, 0xD071E0u);  // "SwitchNextPointTime"
    ecx = esp + 0xCC8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8506u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Eu;
    enter(c, esp, 0xB66270u, 0x7E8518u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x374) = float(fpu.pop());
    ecx = esp + 0xCC4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8531u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    edx = esp + 0xCF0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8547u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x17Fu;
    enter(c, esp, 0xB66270u, 0x7E8559u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x37C) = float(fpu.pop());
    ecx = esp + 0xCEC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8572u);  // LuaObject_Destruct
    push(c, 0xD071C8u);  // "Follow"
    eax = esp + 0xD18;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E858Bu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x180u;
    enter(c, esp, 0xB67690u, 0x7E85A0u);  // LuaObject_Assign
    ecx = esp + 0xD14;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E85B3u);  // LuaObject_Destruct
    push(c, 0xD071B0u);  // "SmallPlaneDisplacement"
    ecx = esp + 0xD40;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E85C9u);  // LuaObject_GetByName
    edx = esp + 0x24;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E0) = 0x181u;
    enter(c, esp, 0xB67A80u, 0x7E85E0u);  // LuaObject_GetVector3
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0x3D0) = float(fpu.pop());
    ecx = esp + 0xD3C;
    fpu.push(memory<float>(eax + 4));
    memory<u32>(esp + 0x19DC) = ebx;
    memory<float>(ebp + 0x3D4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x3D8) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x7E860Du);  // LuaObject_Destruct
    push(c, 0xD0719Cu);  // "BomberDisplacement"
    eax = esp + 0xD68;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8623u);  // LuaObject_GetByName
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E0) = 0x182u;
    enter(c, esp, 0xB67A80u, 0x7E863Au);  // LuaObject_GetVector3
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0x3DC) = float(fpu.pop());
    ecx = esp + 0xD64;
    fpu.push(memory<float>(eax + 4));
    memory<u32>(esp + 0x19DC) = ebx;
    memory<float>(ebp + 0x3E0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x3E4) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x7E8667u);  // LuaObject_Destruct
    push(c, 0xD07188u);  // "SymmetricalPosition"
    edx = esp + 0xD90;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E867Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x183u;
    enter(c, esp, 0xB66250u, 0x7E868Fu);  // LuaObject_GetBoolean
    ecx = esp + 0xD8C;
    memory<u8>(ebp + 0x3E8) = u8(u8(eax));
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E86A8u);  // LuaObject_Destruct
    push(c, 0xD07174u);  // "SymmetricalAltitude"
    eax = esp + 0xDB8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E86BEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x184u;
    enter(c, esp, 0xB66250u, 0x7E86D0u);  // LuaObject_GetBoolean
    ecx = esp + 0xDB4;
    memory<u8>(ebp + 0x3E9) = u8(u8(eax));
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E86E9u);  // LuaObject_Destruct
    push(c, 0xD07160u);  // "SmallPlaneTurnMul"
    ecx = esp + 0xDE0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E86FFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x185u;
    enter(c, esp, 0xB66270u, 0x7E8711u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x38C) = float(fpu.pop());
    ecx = esp + 0xDDC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E872Au);  // LuaObject_Destruct
    push(c, 0xD0714Cu);  // "LargePlaneTurnMul"
    edx = esp + 0xE08;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8740u);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x186u;
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E8752u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x390) = float(fpu.pop());
    ecx = esp + 0xE04;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E876Bu);  // LuaObject_Destruct
    push(c, 0xD07138u);  // "GoodPositionDist"
    eax = esp + 0xE30;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8781u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x187u;
    enter(c, esp, 0xB66270u, 0x7E8793u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x398) = float(fpu.pop());
    ecx = esp + 0xE2C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E87ACu);  // LuaObject_Destruct
    push(c, 0xD07128u);  // "GoodPositionDir"
    ecx = esp + 0xE58;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E87C2u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x188u;
    enter(c, esp, 0xB66270u, 0x7E87D4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x394) = float(fpu.pop());
    ecx = esp + 0xE54;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E87EDu);  // LuaObject_Destruct
    push(c, 0xD07110u);  // "GoodPositionSpdTreshold"
    edx = esp + 0xE80;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8803u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x189u;
    enter(c, esp, 0xB66270u, 0x7E8815u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x39C) = float(fpu.pop());
    ecx = esp + 0xE7C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E882Eu);  // LuaObject_Destruct
    push(c, 0xD070FCu);  // "GoodPositionSpdDiff"
    eax = esp + 0xEA8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8844u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Au;
    enter(c, esp, 0xB66270u, 0x7E8856u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3A0) = float(fpu.pop());
    ecx = esp + 0xEA4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E886Fu);  // LuaObject_Destruct
    push(c, 0xD070E4u);  // "MaxFollowSpdTargetDir"
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8885u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Bu;
    enter(c, esp, 0xB66270u, 0x7E8897u);  // LuaObject_GetNumber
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
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x24))) goto at7E88C9;
    { const u32 bits = memory<u32>(0xD7A264u); x0 = {}; x0.u[0] = bits; }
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
    enter(c, esp, 0xB67700u, 0x7E88F8u);  // LuaObject_Destruct
    push(c, 0xD070CCu);  // "MinFollowSpdTargetDir"
    edx = esp + 0xEA8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E890Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Cu;
    enter(c, esp, 0xB66270u, 0x7E8920u);  // LuaObject_GetNumber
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
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x24))) goto at7E8952;
    { const u32 bits = memory<u32>(0xD7A264u); x0 = {}; x0.u[0] = bits; }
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
    enter(c, esp, 0xB67700u, 0x7E8984u);  // LuaObject_Destruct
    push(c, 0xD070B8u);  // "DontWaitForHdgDiff"
    eax = esp + 0x80;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E899Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Du;
    enter(c, esp, 0xB66270u, 0x7E89ACu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3AC) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E89C2u);  // LuaObject_Destruct
    push(c, 0xD070A8u);  // "WaitForHdgDiff"
    ecx = esp + 0xE80;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E89D8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Eu;
    enter(c, esp, 0xB66270u, 0x7E89EAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3B0) = float(fpu.pop());
    ecx = esp + 0xE7C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8A03u);  // LuaObject_Destruct
    push(c, 0xD0709Cu);  // "NearbyDist"
    edx = esp + 0xE58;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8A19u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x18Fu;
    enter(c, esp, 0xB66270u, 0x7E8A2Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3B4) = float(fpu.pop());
    ecx = esp + 0xE54;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8A44u);  // LuaObject_Destruct
    push(c, 0xD07090u);  // "TightTurn"
    eax = esp + 0xE30;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8A5Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x190u;
    enter(c, esp, 0xB66270u, 0x7E8A6Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3B8) = float(fpu.pop());
    ecx = esp + 0xE2C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8A85u);  // LuaObject_Destruct
    push(c, 0xD0707Cu);  // "FollowedPointDist"
    ecx = esp + 0xE08;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8A9Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x191u;
    enter(c, esp, 0xB66270u, 0x7E8AADu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x380) = float(fpu.pop());
    ecx = esp + 0xE04;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8AC6u);  // LuaObject_Destruct
    push(c, 0xD0706Cu);  // "LeaderFollowAlt"
    edx = esp + 0xDE0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8ADCu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x192u;
    enter(c, esp, 0xB66270u, 0x7E8AEEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x384) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xDDC;
    enter(c, esp, 0xB67700u, 0x7E8B07u);  // LuaObject_Destruct
    push(c, 0xD07064u);  // "SafeAlt"
    eax = esp + 0xDB8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8B1Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x193u;
    enter(c, esp, 0xB66270u, 0x7E8B2Fu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x388) = float(fpu.pop());
    ecx = esp + 0xDB4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8B48u);  // LuaObject_Destruct
    push(c, 0xD0704Cu);  // "LeaderHeadingSpdTime"
    ecx = esp + 0xD90;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8B5Eu);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x80;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x194u;
    enter(c, esp, 0xB67720u, 0x7E8B7Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x95u);
    enter(c, esp, 0xB66270u, 0x7E8B89u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3BC) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x94u);
    enter(c, esp, 0xB67700u, 0x7E8BA0u);  // LuaObject_Destruct
    ecx = esp + 0xD8C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8BB3u);  // LuaObject_Destruct
    push(c, 0xD0704Cu);  // "LeaderHeadingSpdTime"
    eax = esp + 0xD68;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8BC9u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x196u;
    enter(c, esp, 0xB67720u, 0x7E8BE5u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x97u);
    enter(c, esp, 0xB66270u, 0x7E8BF4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C0) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x7E8C0Bu);  // LuaObject_Destruct
    ecx = esp + 0xD64;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8C1Eu);  // LuaObject_Destruct
    push(c, 0xD07034u);  // "LeaderHeadingSpdDist"
    edx = esp + 0xD40;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8C34u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x198u;
    enter(c, esp, 0xB67720u, 0x7E8C50u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x99u);
    enter(c, esp, 0xB66270u, 0x7E8C5Fu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C4) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x98u);
    enter(c, esp, 0xB67700u, 0x7E8C76u);  // LuaObject_Destruct
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xD3C;
    enter(c, esp, 0xB67700u, 0x7E8C89u);  // LuaObject_Destruct
    push(c, 0xD07034u);  // "LeaderHeadingSpdDist"
    edx = esp + 0xD18;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8C9Fu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x19Au;
    enter(c, esp, 0xB67720u, 0x7E8CBBu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0x9Bu);
    enter(c, esp, 0xB66270u, 0x7E8CCAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3C8) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0x9Au);
    enter(c, esp, 0xB67700u, 0x7E8CE1u);  // LuaObject_Destruct
    ecx = esp + 0xD14;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8CF4u);  // LuaObject_Destruct
    push(c, 0xD07028u);  // "yf_hdg_rad"
    edx = esp + 0xCF0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8D0Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Cu;
    enter(c, esp, 0xB66270u, 0x7E8D1Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3EC) = float(fpu.pop());
    ecx = esp + 0xCEC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8D35u);  // LuaObject_Destruct
    push(c, 0xD07014u);  // "yf_yawV_radPerSec"
    eax = esp + 0xCC8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8D4Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Du;
    enter(c, esp, 0xB66270u, 0x7E8D5Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3F0) = float(fpu.pop());
    ecx = esp + 0xCC4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8D76u);  // LuaObject_Destruct
    push(c, 0xD07000u);  // "yf_sidepos_meter"
    ecx = esp + 0xCA0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8D8Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Eu;
    enter(c, esp, 0xB66270u, 0x7E8D9Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3F4) = float(fpu.pop());
    ecx = esp + 0xC9C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8DB7u);  // LuaObject_Destruct
    push(c, 0xD06FF4u);  // "yf_sidedir"
    edx = esp + 0xC78;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8DCDu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x19Fu;
    enter(c, esp, 0xB66270u, 0x7E8DDFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3F8) = float(fpu.pop());
    ecx = esp + 0xC74;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8DF8u);  // LuaObject_Destruct
    push(c, 0xD06FE4u);  // "pf_pitch_rad"
    eax = esp + 0xC50;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8E0Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A0u;
    enter(c, esp, 0xB66270u, 0x7E8E20u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x3FC) = float(fpu.pop());
    ecx = esp + 0xC4C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8E39u);  // LuaObject_Destruct
    push(c, 0xD06FD0u);  // "pf_pitchV_radPerSec"
    ecx = esp + 0x15C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8E4Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A1u;
    enter(c, esp, 0xB66270u, 0x7E8E61u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x400) = float(fpu.pop());
    ecx = esp + 0x158;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8E7Au);  // LuaObject_Destruct
    push(c, 0xD06FBCu);  // "pf_vertpos_meter"
    edx = esp + 0x238;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8E90u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A2u;
    enter(c, esp, 0xB66270u, 0x7E8EA2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x404) = float(fpu.pop());
    ecx = esp + 0x234;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8EBBu);  // LuaObject_Destruct
    push(c, 0xD06FB0u);  // "pf_vertdir"
    eax = esp + 0xBD8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8ED1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A3u;
    enter(c, esp, 0xB66270u, 0x7E8EE3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x408) = float(fpu.pop());
    ecx = esp + 0xBD4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8EFCu);  // LuaObject_Destruct
    push(c, 0xD06FA4u);  // "rf_roll_rad"
    ecx = esp + 0xBB0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8F12u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A4u;
    enter(c, esp, 0xB66270u, 0x7E8F24u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x40C) = float(fpu.pop());
    ecx = esp + 0xBAC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8F3Du);  // LuaObject_Destruct
    push(c, 0xD06F90u);  // "rf_rollV_radPerSec"
    edx = esp + 0xB88;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8F53u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A5u;
    enter(c, esp, 0xB66270u, 0x7E8F65u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x410) = float(fpu.pop());
    ecx = esp + 0xB84;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8F7Eu);  // LuaObject_Destruct
    push(c, 0xD06F84u);  // "rf_hdg_rad"
    eax = esp + 0xB60;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8F94u);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x1A6u;
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E8FA6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x414) = float(fpu.pop());
    ecx = esp + 0xB5C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E8FBFu);  // LuaObject_Destruct
    push(c, 0xD06F70u);  // "rf_hdgV_radPerSec"
    ecx = esp + 0xB38;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E8FD5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A7u;
    enter(c, esp, 0xB66270u, 0x7E8FE7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x418) = float(fpu.pop());
    ecx = esp + 0xB34;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9000u);  // LuaObject_Destruct
    push(c, 0xD06F60u);  // "pwr_back_meter"
    edx = esp + 0xB10;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9016u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A8u;
    enter(c, esp, 0xB66270u, 0x7E9028u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x41C) = float(fpu.pop());
    ecx = esp + 0xB0C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9041u);  // LuaObject_Destruct
    push(c, 0xD06F4Cu);  // "pwr_spd_meterPerSec"
    eax = esp + 0xAE8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9057u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1A9u;
    enter(c, esp, 0xB66270u, 0x7E9069u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x420) = float(fpu.pop());
    ecx = esp + 0xAE4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9082u);  // LuaObject_Destruct
    fpu.push(memory<float>(ebp + 0x330));
    push(c, 0xD06F3Cu);  // "AutoStrafeAngle"
    memory<float>(ebp + 0x3CC) = float(fpu.pop());
    ecx = esp + 0xAC0;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E90A7u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1AAu;
    enter(c, esp, 0xB67690u, 0x7E90BCu);  // LuaObject_Assign
    ecx = esp + 0xABC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E90CFu);  // LuaObject_Destruct
    push(c, 0xD06F2Cu);  // "Angle_Prepare"
    edx = esp + 0xA98;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E90E5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1ABu;
    enter(c, esp, 0xB66270u, 0x7E90F7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x66C) = float(fpu.pop());
    ecx = esp + 0xA94;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9110u);  // LuaObject_Destruct
    push(c, 0xD06F1Cu);  // "Angle_MoveTo"
    eax = esp + 0xA70;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9126u);  // LuaObject_GetByName
    memory<u32>(esp + 0x19DC) = 0x1ACu;
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E9138u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x670) = float(fpu.pop());
    ecx = esp + 0xA6C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9151u);  // LuaObject_Destruct
    push(c, 0xD06F0Cu);  // "Angle_GoAway"
    ecx = esp + 0xA48;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9167u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1ADu;
    enter(c, esp, 0xB66270u, 0x7E9179u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x674) = float(fpu.pop());
    ecx = esp + 0xA44;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9192u);  // LuaObject_Destruct
    push(c, 0xD06EFCu);  // "Angle_Strafe"
    edx = esp + 0xA20;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E91A8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1AEu;
    enter(c, esp, 0xB66270u, 0x7E91BAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x678) = float(fpu.pop());
    ecx = esp + 0xA1C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E91D3u);  // LuaObject_Destruct
    push(c, 0xD06EF0u);  // "CloseToShip"
    eax = esp + 0x9F8;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E91ECu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1AFu;
    enter(c, esp, 0xB67690u, 0x7E9201u);  // LuaObject_Assign
    ecx = esp + 0x9F4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9214u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    ecx = esp + 0x9D0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E922Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B0u;
    enter(c, esp, 0xB66270u, 0x7E923Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x424) = float(fpu.pop());
    ecx = esp + 0x9CC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9255u);  // LuaObject_Destruct
    push(c, 0xD06EE8u);  // "DropAlt"
    edx = esp + 0x9A8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E926Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B1u;
    enter(c, esp, 0xB66270u, 0x7E927Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x428) = float(fpu.pop());
    ecx = esp + 0x9A4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9296u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    eax = esp + 0x980;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E92ACu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B2u;
    enter(c, esp, 0xB66270u, 0x7E92BEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x42C) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x97C;
    enter(c, esp, 0xB67700u, 0x7E92D7u);  // LuaObject_Destruct
    push(c, 0xCE544Cu);  // "Torpedo"
    ecx = esp + 0x29C;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E92F0u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1B3u;
    enter(c, esp, 0xB67690u, 0x7E9305u);  // LuaObject_Assign
    ecx = esp + 0x298;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9318u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    edx = esp + 0x274;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E932Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B4u;
    enter(c, esp, 0xB66270u, 0x7E9340u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x430) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9359u);  // LuaObject_Destruct
    push(c, 0xD06EDCu);  // "AttackDist"
    eax = esp + 0x24C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E936Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B5u;
    enter(c, esp, 0xB66270u, 0x7E9381u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x434) = float(fpu.pop());
    ecx = esp + 0x248;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E939Au);  // LuaObject_Destruct
    push(c, 0xD06ED0u);  // "SafeDist"
    ecx = esp + 0x210;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E93B0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B6u;
    enter(c, esp, 0xB66270u, 0x7E93C2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x438) = float(fpu.pop());
    ecx = esp + 0x20C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E93DBu);  // LuaObject_Destruct
    push(c, 0xD06EBCu);  // "MoveOnCruisingAlt"
    edx = esp + 0x8B8;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E93F1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B7u;
    enter(c, esp, 0xB66250u, 0x7E9403u);  // LuaObject_GetBoolean
    eax = u8(eax);
    x0.f[0] = float(s32(eax));
    ecx = esp + 0x8B4;
    memory<u32>(ebp + 0x43C) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9425u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    ecx = esp + 0x890;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E943Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1B8u;
    enter(c, esp, 0xB66270u, 0x7E944Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x440) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x88C;
    enter(c, esp, 0xB67700u, 0x7E9466u);  // LuaObject_Destruct
    push(c, 0xD06EB0u);  // "LevelBomb"
    edx = esp + 0x868;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E947Fu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1B9u;
    enter(c, esp, 0xB67690u, 0x7E9494u);  // LuaObject_Assign
    ecx = esp + 0x864;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E94A7u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    eax = esp + 0x840;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E94BDu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BAu;
    enter(c, esp, 0xB66270u, 0x7E94CFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x444) = float(fpu.pop());
    ecx = esp + 0x83C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E94E8u);  // LuaObject_Destruct
    push(c, 0xD06EE8u);  // "DropAlt"
    ecx = esp + 0x818;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E94FEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BBu;
    enter(c, esp, 0xB66270u, 0x7E9510u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x448) = float(fpu.pop());
    ecx = esp + 0x814;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9529u);  // LuaObject_Destruct
    push(c, 0xD06EDCu);  // "AttackDist"
    edx = esp + 0x7F0;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E953Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BCu;
    enter(c, esp, 0xB66270u, 0x7E9551u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x44C) = float(fpu.pop());
    ecx = esp + 0x7EC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E956Au);  // LuaObject_Destruct
    push(c, 0xD06ED0u);  // "SafeDist"
    eax = esp + 0x7C8;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9580u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BDu;
    enter(c, esp, 0xB66270u, 0x7E9592u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x450) = float(fpu.pop());
    ecx = esp + 0x7C4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E95ABu);  // LuaObject_Destruct
    push(c, 0xD06EBCu);  // "MoveOnCruisingAlt"
    ecx = esp + 0x7A0;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E95C1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BEu;
    enter(c, esp, 0xB66250u, 0x7E95D3u);  // LuaObject_GetBoolean
    edx = u8(eax);
    x0.f[0] = float(s32(edx));
    ecx = esp + 0x79C;
    memory<u32>(ebp + 0x454) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E95F5u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    eax = esp + 0x778;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E960Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1BFu;
    enter(c, esp, 0xB66270u, 0x7E961Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x458) = float(fpu.pop());
    ecx = esp + 0x774;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9636u);  // LuaObject_Destruct
    push(c, 0xCFA714u);  // "Kamikaze"
    ecx = esp + 0x750;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E964Fu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1C0u;
    enter(c, esp, 0xB67690u, 0x7E9664u);  // LuaObject_Assign
    ecx = esp + 0x74C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9677u);  // LuaObject_Destruct
    push(c, 0xD06EA4u);  // "RocketLike"
    edx = esp + 0x6C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E968Au);  // LuaObject_GetByName
    push(c, 0xD06E98u);  // "AttackRange"
    eax = esp + 0x728;
    push(c, eax);
    ecx = esp + 0x70;
    memory<u32>(esp + 0x19E4) = 0x1C1u;
    enter(c, esp, 0xB67800u, 0x7E96ABu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCED560u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC2u);
    enter(c, esp, 0xB66330u, 0x7E96C4u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x464) = float(fpu.pop());
    ecx = esp + 0x724;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E96DEu);  // LuaObject_Destruct
    push(c, 0xD06E8Cu);  // "AttackAlt"
    ecx = esp + 0x700;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E96F4u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE397Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC3u);
    enter(c, esp, 0xB66330u, 0x7E970Du);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x468) = float(fpu.pop());
    ecx = esp + 0x6FC;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9727u);  // LuaObject_Destruct
    push(c, 0xD06E80u);  // "TurboRange"
    edx = esp + 0x6D8;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E973Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC4u);
    enter(c, esp, 0xB66330u, 0x7E9756u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x46C) = float(fpu.pop());
    ecx = esp + 0x6D4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9770u);  // LuaObject_Destruct
    push(c, 0xD06E74u);  // "TurboAngle"
    eax = esp + 0x1E8;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E9786u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE54A0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC5u);
    enter(c, esp, 0xB66330u, 0x7E979Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x470) = float(fpu.pop());
    ecx = esp + 0x1E4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E97B9u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    ecx = esp + 0x1C0;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E97CFu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD049FCu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC6u);
    enter(c, esp, 0xB66330u, 0x7E97E8u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x474) = float(fpu.pop());
    ecx = esp + 0x1BC;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9802u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    edx = esp + 0x660;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E9818u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFD714u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC7u);
    enter(c, esp, 0xB66330u, 0x7E9831u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x45C) = float(fpu.pop());
    ecx = esp + 0x65C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E984Bu);  // LuaObject_Destruct
    push(c, 0xD07634u);  // "DropDist"
    eax = esp + 0x198;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E9861u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFFD60u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xC8u);
    enter(c, esp, 0xB66330u, 0x7E987Au);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x460) = float(fpu.pop());
    ecx = esp + 0x194;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9894u);  // LuaObject_Destruct
    push(c, 0xD06E68u);  // "FighterLike"
    ecx = esp + 0x170;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E98AAu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x6C;
    memory<u8>(esp + 0x19E0) = u8(0xC9u);
    enter(c, esp, 0xB67690u, 0x7E98BCu);  // LuaObject_Assign
    ecx = esp + 0x16C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E98D0u);  // LuaObject_Destruct
    push(c, 0xD06E98u);  // "AttackRange"
    edx = esp + 0x148;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E98E6u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFD714u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCAu);
    enter(c, esp, 0xB66330u, 0x7E98FFu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x480) = float(fpu.pop());
    ecx = esp + 0x144;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9919u);  // LuaObject_Destruct
    push(c, 0xD06E8Cu);  // "AttackAlt"
    eax = esp + 0x120;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E992Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE4BC4u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCBu);
    enter(c, esp, 0xB66330u, 0x7E9948u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x484) = float(fpu.pop());
    ecx = esp + 0x11C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9962u);  // LuaObject_Destruct
    push(c, 0xD06E80u);  // "TurboRange"
    ecx = esp + 0x598;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E9978u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE397Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCCu);
    enter(c, esp, 0xB66330u, 0x7E9991u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x488) = float(fpu.pop());
    ecx = esp + 0x594;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E99ABu);  // LuaObject_Destruct
    push(c, 0xD06E74u);  // "TurboAngle"
    edx = esp + 0xF8;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E99C1u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x19E0) = u8(0xCDu);
    enter(c, esp, 0xB66330u, 0x7E99D6u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x48C) = float(fpu.pop());
    ecx = esp + 0xF4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E99F0u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    eax = esp + 0x1D4;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E9A06u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D08u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCEu);
    enter(c, esp, 0xB66330u, 0x7E9A1Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x490) = float(fpu.pop());
    ecx = esp + 0x1D0;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9A39u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E9A4Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFD714u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xCFu);
    enter(c, esp, 0xB66330u, 0x7E9A68u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x478) = float(fpu.pop());
    ecx = esp + 0x51C;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9A82u);  // LuaObject_Destruct
    push(c, 0xD07634u);  // "DropDist"
    edx = esp + 0x4F8;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0x7E9A98u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFD714u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x19E0) = u8(0xD0u);
    enter(c, esp, 0xB66330u, 0x7E9AB1u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x47C) = float(fpu.pop());
    ecx = esp + 0x4F4;
    memory<u8>(esp + 0x19DC) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0x7E9ACBu);  // LuaObject_Destruct
    ecx = esp + 0x68;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9ADBu);  // LuaObject_Destruct
    push(c, 0xCFA700u);  // "DepthCharge"
    eax = esp + 0x4D0;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E9AF4u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1D1u;
    enter(c, esp, 0xB67690u, 0x7E9B09u);  // LuaObject_Assign
    ecx = esp + 0x4CC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9B1Cu);  // LuaObject_Destruct
    push(c, 0xD06E5Cu);  // "AimAltRange"
    ecx = esp + 0x4A8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9B32u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x80;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D2u;
    enter(c, esp, 0xB67720u, 0x7E9B4Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD3u);
    enter(c, esp, 0xB66270u, 0x7E9B5Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x494) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x7E9B74u);  // LuaObject_Destruct
    ecx = esp + 0x4A4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9B87u);  // LuaObject_Destruct
    push(c, 0xD06E5Cu);  // "AimAltRange"
    eax = esp + 0x224;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9B9Du);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D4u;
    enter(c, esp, 0xB67720u, 0x7E9BB9u);  // LuaObject_GetByIndex
    memory<u8>(esp + 0x19DC) = u8(0xD5u);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0x7E9BC8u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x498) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD4u);
    enter(c, esp, 0xB67700u, 0x7E9BDFu);  // LuaObject_Destruct
    ecx = esp + 0x220;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9BF2u);  // LuaObject_Destruct
    push(c, 0xD06E48u);  // "ManeuverAltRange"
    edx = esp + 0x1AC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9C08u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D6u;
    enter(c, esp, 0xB67720u, 0x7E9C24u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD7u);
    enter(c, esp, 0xB66270u, 0x7E9C33u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x49C) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD6u);
    enter(c, esp, 0xB67700u, 0x7E9C4Au);  // LuaObject_Destruct
    ecx = esp + 0x1A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9C5Du);  // LuaObject_Destruct
    push(c, 0xD06E48u);  // "ManeuverAltRange"
    edx = esp + 0x430;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9C73u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1D8u;
    enter(c, esp, 0xB67720u, 0x7E9C8Fu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xD9u);
    enter(c, esp, 0xB66270u, 0x7E9C9Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4A0) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xD8u);
    enter(c, esp, 0xB67700u, 0x7E9CB5u);  // LuaObject_Destruct
    ecx = esp + 0x42C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9CC8u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    edx = esp + 0x408;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9CDEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DAu;
    enter(c, esp, 0xB66270u, 0x7E9CF0u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4A4) = float(fpu.pop());
    ecx = esp + 0x404;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9D09u);  // LuaObject_Destruct
    push(c, 0xD06E38u);  // "FlyAboveDist"
    eax = esp + 0x3E0;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9D1Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DBu;
    enter(c, esp, 0xB66270u, 0x7E9D31u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4A8) = float(fpu.pop());
    ecx = esp + 0x3DC;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9D4Au);  // LuaObject_Destruct
    push(c, 0xD06EDCu);  // "AttackDist"
    ecx = esp + 0x3B8;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9D60u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DCu;
    enter(c, esp, 0xB66270u, 0x7E9D72u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4AC) = float(fpu.pop());
    ecx = esp + 0x3B4;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9D8Bu);  // LuaObject_Destruct
    push(c, 0xD06ED0u);  // "SafeDist"
    edx = esp + 0x390;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9DA1u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DDu;
    enter(c, esp, 0xB66270u, 0x7E9DB3u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4B0) = float(fpu.pop());
    ecx = esp + 0x38C;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9DCCu);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    eax = esp + 0x368;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9DE2u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DEu;
    enter(c, esp, 0xB66270u, 0x7E9DF4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4B8) = float(fpu.pop());
    ecx = esp + 0x364;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9E0Du);  // LuaObject_Destruct
    push(c, 0xD06EBCu);  // "MoveOnCruisingAlt"
    ecx = esp + 0x340;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9E23u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1DFu;
    enter(c, esp, 0xB66250u, 0x7E9E35u);  // LuaObject_GetBoolean
    edx = u8(eax);
    x0.f[0] = float(s32(edx));
    ecx = esp + 0x33C;
    memory<u32>(ebp + 0x4B4) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9E57u);  // LuaObject_Destruct
    push(c, 0xD06E28u);  // "TargetLostTime"
    eax = esp + 0x318;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9E6Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3930u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x1E0u;
    enter(c, esp, 0xB66330u, 0x7E9E89u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x4BC) = float(fpu.pop());
    ecx = esp + 0x314;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9EA2u);  // LuaObject_Destruct
    push(c, 0xD06E1Cu);  // "DiveBomb"
    ecx = esp + 0xE4;
    push(c, ecx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7E9EBBu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1E1u;
    enter(c, esp, 0xB67690u, 0x7E9ED0u);  // LuaObject_Assign
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0xE0;
    enter(c, esp, 0xB67700u, 0x7E9EE3u);  // LuaObject_Destruct
    push(c, 0xD06EDCu);  // "AttackDist"
    edx = esp + 0x184;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9EF9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E2u;
    enter(c, esp, 0xB66270u, 0x7E9F0Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C4) = float(fpu.pop());
    ecx = esp + 0x180;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9F24u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    eax = esp + 0xD2C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9F3Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E3u;
    enter(c, esp, 0xB66270u, 0x7E9F4Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C0) = float(fpu.pop());
    ecx = esp + 0xD28;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9F65u);  // LuaObject_Destruct
    push(c, 0xD06ED0u);  // "SafeDist"
    ecx = esp + 0x8A4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9F7Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E4u;
    enter(c, esp, 0xB66270u, 0x7E9F8Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4C8) = float(fpu.pop());
    ecx = esp + 0x8A0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7E9FA6u);  // LuaObject_Destruct
    push(c, 0xD06E0Cu);  // "BeginAltRange"
    edx = esp + 0xB9C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7E9FBCu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1E5u;
    enter(c, esp, 0xB67720u, 0x7E9FD8u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE6u);
    enter(c, esp, 0xB66270u, 0x7E9FE7u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4CC) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xE5u);
    enter(c, esp, 0xB67700u, 0x7E9FFEu);  // LuaObject_Destruct
    ecx = esp + 0xB98;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA011u);  // LuaObject_Destruct
    push(c, 0xD06E0Cu);  // "BeginAltRange"
    edx = esp + 0x87C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA027u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1E7u;
    enter(c, esp, 0xB67720u, 0x7EA043u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xE8u);
    enter(c, esp, 0xB66270u, 0x7EA052u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4D0) = float(fpu.pop());
    memory<u8>(esp + 0x19DC) = u8(0xE7u);
    ecx = esp + 0x7C;
    enter(c, esp, 0xB67700u, 0x7EA069u);  // LuaObject_Destruct
    ecx = esp + 0x878;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA07Cu);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    edx = esp + 0xE44;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA092u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1E9u;
    enter(c, esp, 0xB66270u, 0x7EA0A4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4D8) = float(fpu.pop());
    ecx = esp + 0xE40;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA0BDu);  // LuaObject_Destruct
    push(c, 0xD06EBCu);  // "MoveOnCruisingAlt"
    eax = esp + 0x854;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA0D3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EAu;
    enter(c, esp, 0xB66250u, 0x7EA0E5u);  // LuaObject_GetBoolean
    ecx = u8(eax);
    x0.f[0] = float(s32(ecx));
    ecx = esp + 0x850;
    memory<u32>(ebp + 0x4D4) = x0.u[0];
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA107u);  // LuaObject_Destruct
    push(c, 0xD06E04u);  // "Landing"
    edx = esp + 0xB74;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7EA120u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x1EBu;
    enter(c, esp, 0xB67690u, 0x7EA135u);  // LuaObject_Assign
    ecx = esp + 0xB70;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA148u);  // LuaObject_Destruct
    push(c, 0xD06DF4u);  // "ApproachPitch"
    eax = esp + 0x82C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA15Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1ECu;
    enter(c, esp, 0xB66270u, 0x7EA170u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4E0) = float(fpu.pop());
    ecx = esp + 0x828;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA189u);  // LuaObject_Destruct
    push(c, 0xD06DE4u);  // "ApproachAngle"
    ecx = esp + 0xD04;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA19Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EDu;
    enter(c, esp, 0xB66270u, 0x7EA1B1u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4E4) = float(fpu.pop());
    ecx = esp + 0xD00;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA1CAu);  // LuaObject_Destruct
    push(c, 0xD06DD4u);  // "ApproachDist"
    edx = esp + 0x804;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA1E0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EEu;
    enter(c, esp, 0xB66270u, 0x7EA1F2u);  // LuaObject_GetNumber
    ecx = esp + 0x800;
    memory<float>(ebp + 0x4EC) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA20Bu);  // LuaObject_Destruct
    push(c, 0xD06DC4u);  // "FollowDistTime"
    eax = esp + 0xB4C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA221u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1EFu;
    enter(c, esp, 0xB66270u, 0x7EA233u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x504) = float(fpu.pop());
    ecx = esp + 0xB48;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA24Cu);  // LuaObject_Destruct
    push(c, 0xD06DB4u);  // "ParkVelocity"
    ecx = esp + 0x7DC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA262u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F0u;
    enter(c, esp, 0xB66270u, 0x7EA274u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4E8) = float(fpu.pop());
    ecx = esp + 0x7D8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA28Du);  // LuaObject_Destruct
    push(c, 0xD06DA4u);  // "TouchDownDist"
    edx = esp + 0xDCC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA2A3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F1u;
    enter(c, esp, 0xB66270u, 0x7EA2B5u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x50C) = float(fpu.pop());
    ecx = esp + 0xDC8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA2CEu);  // LuaObject_Destruct
    push(c, 0xD06D98u);  // "TakeoffDist"
    eax = esp + 0x7B4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA2E4u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F2u;
    enter(c, esp, 0xB66270u, 0x7EA2F6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x508) = float(fpu.pop());
    ecx = esp + 0x7B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA30Fu);  // LuaObject_Destruct
    push(c, 0xD06D8Cu);  // "PosBehind"
    ecx = esp + 0xB24;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA325u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F3u;
    enter(c, esp, 0xB66270u, 0x7EA337u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4F0) = float(fpu.pop());
    ecx = esp + 0xB20;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA350u);  // LuaObject_Destruct
    push(c, 0xD06D84u);  // "PosAlt"
    edx = esp + 0x78C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA366u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F4u;
    enter(c, esp, 0xB66270u, 0x7EA378u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4F4) = float(fpu.pop());
    memory<u32>(esp + 0x19DC) = ebx;
    ecx = esp + 0x788;
    enter(c, esp, 0xB67700u, 0x7EA391u);  // LuaObject_Destruct
    push(c, 0xD06D70u);  // "CircleMultiplierMin"
    eax = esp + 0xCDC;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA3A7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F5u;
    enter(c, esp, 0xB66270u, 0x7EA3B9u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4F8) = float(fpu.pop());
    ecx = esp + 0xCD8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA3D2u);  // LuaObject_Destruct
    push(c, 0xD06D5Cu);  // "CircleMultiplierMax"
    ecx = esp + 0x764;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA3E8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F6u;
    enter(c, esp, 0xB66270u, 0x7EA3FAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4FC) = float(fpu.pop());
    ecx = esp + 0x760;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA413u);  // LuaObject_Destruct
    push(c, 0xD06D50u);  // "StandbyDist"
    edx = esp + 0x2B4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA429u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F7u;
    enter(c, esp, 0xB66270u, 0x7EA43Bu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x500) = float(fpu.pop());
    ecx = esp + 0x2B0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA454u);  // LuaObject_Destruct
    push(c, 0xD06D44u);  // "LiftDelay"
    eax = esp + 0x73C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA46Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F8u;
    enter(c, esp, 0xB66270u, 0x7EA47Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x510) = float(fpu.pop());
    ecx = esp + 0x738;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA495u);  // LuaObject_Destruct
    push(c, 0xD06D38u);  // "WireRope"
    ecx = esp + 0xE6C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA4ABu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1F9u;
    enter(c, esp, 0xB66270u, 0x7EA4BDu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x518) = float(fpu.pop());
    ecx = esp + 0xE68;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA4D6u);  // LuaObject_Destruct
    push(c, 0xD06D2Cu);  // "MaxWireRope"
    edx = esp + 0x714;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA4ECu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1FAu;
    enter(c, esp, 0xB66270u, 0x7EA4FEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x51C) = float(fpu.pop());
    ecx = esp + 0x710;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA517u);  // LuaObject_Destruct
    push(c, 0xD06D18u);  // "MinFreeRunwayLength"
    eax = esp + 0xAD4;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA52Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1FBu;
    enter(c, esp, 0xB66270u, 0x7EA53Fu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x520) = float(fpu.pop());
    ecx = esp + 0xAD0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA558u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    ecx = esp + 0x6EC;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA56Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x1FCu;
    enter(c, esp, 0xB66270u, 0x7EA580u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x514) = float(fpu.pop());
    ecx = esp + 0x6E8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA599u);  // LuaObject_Destruct
    push(c, 0xD06D08u);  // "RadiusChange"
    edx = esp + 0xCB4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA5AFu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x19E4) = 0x1FDu;
    enter(c, esp, 0xB67720u, 0x7EA5CBu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x19DC) = u8(0xFEu);
    enter(c, esp, 0xB66270u, 0x7EA5DAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x524) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x19DC) = u8(0xFDu);
    enter(c, esp, 0xB67700u, 0x7EA5F1u);  // LuaObject_Destruct
    ecx = esp + 0xCB0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA604u);  // LuaObject_Destruct
    push(c, 0xD06D08u);  // "RadiusChange"
    edx = esp + 0x6C4;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA61Au);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x80;
    push(c, ecx);
    edi = 0x1FFu;
    ecx = eax;
    memory<u32>(esp + 0x19E4) = edi;
    enter(c, esp, 0xB67720u, 0x7EA637u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x200u;
    enter(c, esp, 0xB66270u, 0x7EA649u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x528) = float(fpu.pop());
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x19DC) = edi;
    enter(c, esp, 0xB67700u, 0x7EA65Fu);  // LuaObject_Destruct
    ecx = esp + 0x6C0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA672u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    edx = esp + 0xAAC;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA688u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x201u;
    enter(c, esp, 0xB66270u, 0x7EA69Au);  // LuaObject_GetNumber
    memory<float>(ebp + 0x52C) = float(fpu.pop());
    ecx = esp + 0xAA8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA6B3u);  // LuaObject_Destruct
    push(c, 0xD06D00u);  // "TakeOff"
    eax = esp + 0x69C;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7EA6CCu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x202u;
    enter(c, esp, 0xB67690u, 0x7EA6E1u);  // LuaObject_Assign
    ecx = esp + 0x698;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA6F4u);  // LuaObject_Destruct
    push(c, 0xD06CF4u);  // "PrepareTime"
    ecx = esp + 0xDA4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA70Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x203u;
    enter(c, esp, 0xB66270u, 0x7EA71Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x4DC) = float(fpu.pop());
    ecx = esp + 0xDA0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA735u);  // LuaObject_Destruct
    push(c, 0xD06CE8u);  // "Dogfight"
    edx = esp + 0x674;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7EA74Eu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x204u;
    enter(c, esp, 0xB67690u, 0x7EA763u);  // LuaObject_Assign
    ecx = esp + 0x670;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA776u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    eax = esp + 0xA84;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA78Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x205u;
    enter(c, esp, 0xB66270u, 0x7EA79Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x640) = float(fpu.pop());
    ecx = esp + 0xA80;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA7B7u);  // LuaObject_Destruct
    push(c, 0xD06EDCu);  // "AttackDist"
    ecx = esp + 0x64C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA7CDu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x206u;
    enter(c, esp, 0xB66270u, 0x7EA7DFu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x644) = float(fpu.pop());
    ecx = esp + 0x648;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA7F8u);  // LuaObject_Destruct
    push(c, 0xD06CD0u);  // "FighterAimMulVersusAI"
    edx = esp + 0xC8C;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA80Eu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF4848u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x207u;
    enter(c, esp, 0xB66330u, 0x7EA82Au);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x648) = float(fpu.pop());
    ecx = esp + 0xC88;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA843u);  // LuaObject_Destruct
    push(c, 0xD06CB4u);  // "FighterAimMulVersusPlayer"
    eax = esp + 0x624;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA859u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3814u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x19E0) = 0x208u;
    enter(c, esp, 0xB66330u, 0x7EA875u);  // LuaReference_GetFloatOrDefault
    memory<float>(ebp + 0x64C) = float(fpu.pop());
    ecx = esp + 0x620;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA88Eu);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    ecx = esp + 0xA5C;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA8A4u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x209u;
    enter(c, esp, 0xB66270u, 0x7EA8B6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x650) = float(fpu.pop());
    ecx = esp + 0xA58;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA8CFu);  // LuaObject_Destruct
    push(c, 0xD06CACu);  // "Strafe"
    edx = esp + 0x5FC;
    push(c, edx);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7EA8E8u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x20Au;
    enter(c, esp, 0xB67690u, 0x7EA8FDu);  // LuaObject_Assign
    ecx = esp + 0x5F8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA910u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    eax = esp + 0xE1C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA926u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Bu;
    enter(c, esp, 0xB66270u, 0x7EA938u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x654) = float(fpu.pop());
    ecx = esp + 0xE18;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA951u);  // LuaObject_Destruct
    push(c, 0xD06EDCu);  // "AttackDist"
    ecx = esp + 0x5D4;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA967u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Cu;
    enter(c, esp, 0xB66270u, 0x7EA979u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x658) = float(fpu.pop());
    ecx = esp + 0x5D0;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA992u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    edx = esp + 0xA34;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EA9A8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Du;
    enter(c, esp, 0xB66270u, 0x7EA9BAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x65C) = float(fpu.pop());
    ecx = esp + 0xA30;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EA9D3u);  // LuaObject_Destruct
    push(c, 0xD06CA4u);  // "Strike"
    eax = esp + 0x5AC;
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, 0xB67800u, 0x7EA9ECu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x19E0) = 0x20Eu;
    enter(c, esp, 0xB67690u, 0x7EAA01u);  // LuaObject_Assign
    ecx = esp + 0x5A8;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EAA14u);  // LuaObject_Destruct
    push(c, 0xD075CCu);  // "CruisingAlt"
    ecx = esp + 0xC64;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EAA2Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x20Fu;
    enter(c, esp, 0xB66270u, 0x7EAA3Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x660) = float(fpu.pop());
    ecx = esp + 0xC60;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EAA55u);  // LuaObject_Destruct
    push(c, 0xD06EDCu);  // "AttackDist"
    edx = esp + 0x584;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EAA6Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x210u;
    enter(c, esp, 0xB66270u, 0x7EAA7Du);  // LuaObject_GetNumber
    memory<float>(ebp + 0x664) = float(fpu.pop());
    ecx = esp + 0x580;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EAA96u);  // LuaObject_Destruct
    push(c, 0xD071D0u);  // "ReferenceSpeed"
    eax = esp + 0xA0C;
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0xB67800u, 0x7EAAACu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0x19DC) = 0x211u;
    enter(c, esp, 0xB66270u, 0x7EAABEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x668) = float(fpu.pop());
    ecx = esp + 0xA08;
    memory<u32>(esp + 0x19DC) = ebx;
    enter(c, esp, 0xB67700u, 0x7EAAD7u);  // LuaObject_Destruct
    ecx = 0x4Eu;
    edi = 0xF872F0u;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = esp + 0x10;
    memory<u8>(esp + 0x19DC) = u8(0xBu);
    enter(c, esp, 0xB67700u, 0x7EAAF4u);  // LuaObject_Destruct
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x19DC) = u8(7);
    enter(c, esp, 0xB67700u, 0x7EAB08u);  // LuaObject_Destruct
    ecx = esp + 0x90;
    memory<u8>(esp + 0x19DC) = u8(2);
    enter(c, esp, 0xB67700u, 0x7EAB1Cu);  // LuaObject_Destruct
    ecx = esp + 0x150C;
    memory<u8>(esp + 0x19DC) = u8(1);
    enter(c, esp, 0xB669A0u, 0x7EAB30u);  // LuaStateOwner_Close_00b669a0
    ecx = esp + 0x108;
    memory<u8>(esp + 0x19DC) = u8(0);
    enter(c, esp, 0x887670u, 0x7EAB44u);  // LuaVariantVector_Tidy_00887670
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

x32::Rep rows[] = {
    {0x7E2A20, "auto_planes", "GameTuning_LoadFromPlaneGlobals", enter_7E2A20},
};
const bool installed = install(rows);
}  // namespace
}
