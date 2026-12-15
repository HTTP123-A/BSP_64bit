// xscript83b5e0l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript83b5e0l_calls.h"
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
    push(c, 0xC93CB8u);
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
    enter(c, esp, 0xB66BD0u, 0x83B613u);  // LuaStateOwner_Construct
    edi = 0;
    push(c, 0x41u);
    ecx = esp + 0x7EC;
    memory<u32>(esp + 0xCC0) = edi;
    enter(c, esp, 0xB6A020u, 0x83B62Au);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, 0x41DD40u, 0x83B63Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at83B65D;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE7CBCu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x83B65Au);  // _memcpy
    esp += 0xCu;
at83B65D:
    push(c, edi);
    edx = esp + 0x24;
    push(c, edx);
    ecx = esp + 0x7F0;
    memory<u8>(esp + 0xCC4) = u8(1);
    enter(c, esp, 0xB69D40u, 0x83B677u);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0);
    if (zero) goto at83B69E;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x83B697u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83B69Eu);  // SizedStoragePool_ReturnBlock
at83B69E:
    push(c, 1);
    push(c, 0x22u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, 0x41DD40u, 0x83B6B3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at83B6D1;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD0B67Cu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x83B6CEu);  // _memcpy
    esp += 0xCu;
at83B6D1:
    push(c, edi);
    edx = esp + 0x24;
    push(c, edx);
    ecx = esp + 0x7F0;
    memory<u8>(esp + 0xCC4) = u8(2);
    enter(c, esp, 0xB69D40u, 0x83B6EBu);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0);
    if (zero) goto at83B712;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x83B70Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83B712u);  // SizedStoragePool_ReturnBlock
at83B712:
    eax = esp + 0x6BC;
    push(c, eax);
    ecx = esp + 0x7EC;
    enter(c, esp, 0xB67980u, 0x83B726u);  // LuaStateOwner_GetGlobals
    push(c, 0xD0B670u);  // "ShipGlobals"
    ecx = esp + 0x90;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(3);
    enter(c, esp, 0xB67800u, 0x83B742u);  // LuaObject_GetByName
    ecx = esp + 0x6BC;
    memory<u8>(esp + 0xCBC) = u8(5);
    enter(c, esp, 0xB67700u, 0x83B756u);  // LuaObject_Destruct
    push(c, 0xD0B660u);  // "ShipAvoidance"
    edx = esp + 0xCC;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83B76Fu);  // LuaObject_GetByName
    push(c, 0xD0B650u);  // "CollectTimer"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    memory<u8>(esp + 0xCC4) = u8(6);
    enter(c, esp, 0xB67800u, 0x83B78Du);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(7);
    enter(c, esp, 0xB67720u, 0x83B7A3u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(8);
    enter(c, esp, 0xB66270u, 0x83B7B2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x190) = float(fpu.pop());
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(7);
    enter(c, esp, 0xB67700u, 0x83B7C9u);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83B7DAu);  // LuaObject_Destruct
    push(c, 0xD0B650u);  // "CollectTimer"
    edx = esp + 0x48;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B7F0u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(9);
    enter(c, esp, 0xB67720u, 0x83B806u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xAu);
    enter(c, esp, 0xB66270u, 0x83B815u);  // LuaObject_GetNumber
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(9);
    enter(c, esp, 0xB67700u, 0x83B82Cu);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83B83Du);  // LuaObject_Destruct
    push(c, 0xD0B644u);  // "CollectDist"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B853u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xBu);
    enter(c, esp, 0xB66270u, 0x83B862u);  // LuaObject_GetNumber
    memory<float>(esi + 0x198) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(6);
    ecx = esp + 0x6C;
    enter(c, esp, 0xB67700u, 0x83B879u);  // LuaObject_Destruct
    push(c, 0xD0B634u);  // "CollectHitTime"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B88Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, 0xB66270u, 0x83B89Eu);  // LuaObject_GetNumber
    memory<float>(esi + 0x19C) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83B8B5u);  // LuaObject_Destruct
    push(c, 0xD0B618u);  // "NearbyShip_ArriveTimeMin"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B8CBu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3854u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xDu);
    enter(c, esp, 0xB66330u, 0x83B8E4u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83B8FBu);  // LuaObject_Destruct
    push(c, 0xD0B5FCu);  // "NearbyShip_ArriveDistMin"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B911u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3868u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xEu);
    enter(c, esp, 0xB66330u, 0x83B92Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83B941u);  // LuaObject_Destruct
    push(c, 0xD0B5E0u);  // "NearbyShip_PosSpeedCorrig"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B957u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xFu);
    enter(c, esp, 0xB66330u, 0x83B970u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83B987u);  // LuaObject_Destruct
    push(c, 0xD0B5C0u);  // "NearbyShip_EstPos_DistLimitMul"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B99Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3E18u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x10u);
    enter(c, esp, 0xB66330u, 0x83B9B6u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83B9CDu);  // LuaObject_Destruct
    push(c, 0xD0B5A0u);  // "NearbyShip_EstPos_MinShipLength"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83B9E3u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D08u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x11u);
    enter(c, esp, 0xB66330u, 0x83B9FCu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BA13u);  // LuaObject_Destruct
    push(c, 0xD0B578u);  // "NearbyShip_EstPos_ShipLengthLimitMul"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BA29u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF4848u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x12u);
    enter(c, esp, 0xB66330u, 0x83BA42u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BA59u);  // LuaObject_Destruct
    push(c, 0xD0B55Cu);  // "NearbyShip_MyMinSpdRatio"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BA6Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D30u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x13u);
    enter(c, esp, 0xB66330u, 0x83BA88u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BA9Fu);  // LuaObject_Destruct
    push(c, 0xD0B53Cu);  // "NearbyShip_EstPos_ShipSpdMul"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BAB5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCEE07Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x14u);
    enter(c, esp, 0xB66330u, 0x83BACEu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1BC) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BAE5u);  // LuaObject_Destruct
    push(c, 0xD0B51Cu);  // "NearbyShip_EstPos_SizeDecMul"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BAFBu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x15u);
    enter(c, esp, 0xB66330u, 0x83BB14u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BB2Bu);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    push(c, 0xD0B4FCu);  // "NearbyShip_EstPos_SizeDecMin"
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BB41u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A2F0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x16u);
    enter(c, esp, 0xB66330u, 0x83BB5Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BB71u);  // LuaObject_Destruct
    push(c, 0xD0B4D8u);  // "NearbyShip_NextCornerReachDistAddOn"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BB87u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D08u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x17u);
    enter(c, esp, 0xB66330u, 0x83BBA0u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BBB7u);  // LuaObject_Destruct
    push(c, 0xD0B4B0u);  // "NearbyShip_MovePathLineCheckThreshold"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BBCDu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE386Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x18u);
    enter(c, esp, 0xB66330u, 0x83BBE6u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1CC) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BBFDu);  // LuaObject_Destruct
    push(c, 0xD0B490u);  // "NearbyShip_WayClearCheckTime"
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BC13u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x19u);
    enter(c, esp, 0xB66330u, 0x83BC2Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D4) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BC43u);  // LuaObject_Destruct
    push(c, 0xD0B470u);  // "HitDetector_LastHitDistAddOn"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BC59u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Au);
    enter(c, esp, 0xB66330u, 0x83BC72u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D8) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BC89u);  // LuaObject_Destruct
    push(c, 0xD0B458u);  // "NearbyShip_GoAwaySpdAdd"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BC9Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3854u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Bu);
    enter(c, esp, 0xB66330u, 0x83BCB8u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D0) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83BCCFu);  // LuaObject_Destruct
    ebx = esi + 0x1DC;
    memory<u8>(esi + 4) = u8(1);
    edi = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= edi) goto at83BCE6;
    enter(c, esp, 0xBF6713u, 0x83BCE6u);  // LIBCRT_unmatched_00bf6713
at83BCE6:
    ebp = memory<u32>(ebx + 4);
    if (ebp <= memory<u32>(ebx + 8)) goto at83BCF3;
    enter(c, esp, 0xBF6713u, 0x83BCF3u);  // LIBCRT_unmatched_00bf6713
at83BCF3:
    push(c, edi);
    push(c, ebx);
    push(c, ebp);
    push(c, ebx);
    ecx = esp + 0x128;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x839700u, 0x83BD06u);
    push(c, 0xD0B444u);  // "RightOfWayValues"
    edx = esp + 0x5D0;
    push(c, edx);
    ecx = esp + 0xD0;
    enter(c, esp, 0xB67800u, 0x83BD1Fu);  // LuaObject_GetByName
    push(c, 1);
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0x5D4;
    memory<u8>(esp + 0xCC4) = u8(0x1Cu);
    memory<u32>(esp + 0x30) = 1;
    enter(c, esp, 0xB67720u, 0x83BD42u);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Du);
    enter(c, esp, 0xB65FB0u, 0x83BD53u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at83BED4;
    goto at83BD60;
at83BD60:
    memory<u32>(esp + 0x28) += 1;
    push(c, 1);
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB677E0u, 0x83BD75u);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x1Eu);
    enter(c, esp, 0xB662B0u, 0x83BD84u);  // LuaObject_GetString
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
    enter(c, esp, 0x41DD40u, 0x83BDACu);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x24);
    if (ebp == 0) goto at83BDC6;
    edx = memory<u32>(esp + 0x20);
    edx += 1;
    push(c, edx);
    push(c, edi);
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x83BDC3u);  // _memcpy
    esp += 0xCu;
at83BDC6:
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x20u);
    enter(c, esp, 0xB67700u, 0x83BDD7u);  // LuaObject_Destruct
    push(c, 2);
    eax = esp + 0xE0;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB677E0u, 0x83BDEAu);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x21u);
    enter(c, esp, 0xB66270u, 0x83BDF9u);  // LuaObject_GetNumber
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x20u);
    enter(c, esp, 0xB67700u, 0x83BE11u);  // LuaObject_Destruct
    edi = 0;
    goto at83BE20;
at83BE20:
    { const u32 result = u32(ebp); zero = result == 0; }
    eax = memory<u32>(edi * 4 + 0xE0CD80);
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
    enter(c, esp, 0x83A880u, 0x83BE71u);
at83BE71:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x1Du);
    if (zero) goto at83BE94;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x83BE8Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83BE94u);  // SizedStoragePool_ReturnBlock
at83BE94:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Cu);
    enter(c, esp, 0xB67700u, 0x83BEA5u);  // LuaObject_Destruct
    edx = memory<u32>(esp + 0x28);
    push(c, edx);
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0x5D4;
    enter(c, esp, 0xB67720u, 0x83BEBBu);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Du);
    enter(c, esp, 0xB65FB0u, 0x83BECCu);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at83BD60;
at83BED4:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x1Cu);
    enter(c, esp, 0xB67700u, 0x83BEE5u);  // LuaObject_Destruct
    push(c, 0xD0B430u);  // "TorpedoAvoidance"
    ecx = esp + 0x5A8;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83BEFEu);  // LuaObject_GetByName
    push(c, 0xD0B650u);  // "CollectTimer"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x5AC;
    memory<u8>(esp + 0xCC4) = u8(0x22u);
    enter(c, esp, 0xB67800u, 0x83BF1Cu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x23u);
    enter(c, esp, 0xB67720u, 0x83BF35u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x24u);
    enter(c, esp, 0xB66270u, 0x83BF44u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1EC) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x23u);
    enter(c, esp, 0xB67700u, 0x83BF5Eu);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, 0xB67700u, 0x83BF6Fu);  // LuaObject_Destruct
    push(c, 0xD0B650u);  // "CollectTimer"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x5AC;
    enter(c, esp, 0xB67800u, 0x83BF85u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x25u);
    enter(c, esp, 0xB67720u, 0x83BF9Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x26u);
    enter(c, esp, 0xB66270u, 0x83BFADu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F0) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x25u);
    enter(c, esp, 0xB67700u, 0x83BFC7u);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, 0xB67700u, 0x83BFD8u);  // LuaObject_Destruct
    push(c, 0xD0B420u);  // "LandAvoidance"
    edx = esp + 0x188;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83BFF1u);  // LuaObject_GetByName
    push(c, 0xD0B408u);  // "CheckMovePosZoneTime"
    eax = esp + 0x70;
    push(c, eax);
    ecx = esp + 0x18C;
    memory<u8>(esp + 0xCC4) = u8(0x27u);
    enter(c, esp, 0xB67800u, 0x83C00Fu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x28u);
    enter(c, esp, 0xB67720u, 0x83C028u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x29u);
    enter(c, esp, 0xB66270u, 0x83C037u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F4) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    ecx = esp + 0xDC;
    enter(c, esp, 0xB67700u, 0x83C051u);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C062u);  // LuaObject_Destruct
    push(c, 0xD0B408u);  // "CheckMovePosZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C078u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x2Au);
    enter(c, esp, 0xB67720u, 0x83C091u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x2Bu);
    enter(c, esp, 0xB66270u, 0x83C0A0u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F8) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x2Au);
    enter(c, esp, 0xB67700u, 0x83C0BAu);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C0CBu);  // LuaObject_Destruct
    push(c, 0xD0B3F0u);  // "CheckShipPosZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C0E1u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x2Cu);
    enter(c, esp, 0xB67720u, 0x83C0FAu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x2Du);
    enter(c, esp, 0xB66270u, 0x83C109u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1FC) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x2Cu);
    enter(c, esp, 0xB67700u, 0x83C123u);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C134u);  // LuaObject_Destruct
    push(c, 0xD0B3F0u);  // "CheckShipPosZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C14Au);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x2Eu);
    enter(c, esp, 0xB67720u, 0x83C163u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x2Fu);
    enter(c, esp, 0xB66270u, 0x83C172u);  // LuaObject_GetNumber
    memory<float>(esi + 0x200) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x2Eu);
    enter(c, esp, 0xB67700u, 0x83C18Cu);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C19Du);  // LuaObject_Destruct
    push(c, 0xD0B3DCu);  // "CheckTravelZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C1B3u);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x30u);
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0x83C1CCu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x31u);
    enter(c, esp, 0xB66270u, 0x83C1DBu);  // LuaObject_GetNumber
    memory<float>(esi + 0x204) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x30u);
    enter(c, esp, 0xB67700u, 0x83C1F5u);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C206u);  // LuaObject_Destruct
    push(c, 0xD0B3DCu);  // "CheckTravelZoneTime"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C21Cu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x32u);
    enter(c, esp, 0xB67720u, 0x83C235u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x33u);
    enter(c, esp, 0xB66270u, 0x83C244u);  // LuaObject_GetNumber
    memory<float>(esi + 0x208) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x32u);
    enter(c, esp, 0xB67700u, 0x83C25Eu);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C26Fu);  // LuaObject_Destruct
    push(c, 0xD0B650u);  // "CollectTimer"
    edx = esp + 0x47C;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C288u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x34u);
    enter(c, esp, 0xB67720u, 0x83C2A1u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x35u);
    enter(c, esp, 0xB66270u, 0x83C2B0u);  // LuaObject_GetNumber
    memory<float>(esi + 0x20C) = float(fpu.pop());
    ecx = esp + 0xDC;
    memory<u8>(esp + 0xCBC) = u8(0x34u);
    enter(c, esp, 0xB67700u, 0x83C2CAu);  // LuaObject_Destruct
    ecx = esp + 0x478;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C2DEu);  // LuaObject_Destruct
    push(c, 0xD0B650u);  // "CollectTimer"
    edx = esp + 0x3A0;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C2F7u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x47C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x36u);
    enter(c, esp, 0xB67720u, 0x83C310u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x37u);
    enter(c, esp, 0xB66270u, 0x83C31Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x210) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x36u);
    ecx = esp + 0x478;
    enter(c, esp, 0xB67700u, 0x83C339u);  // LuaObject_Destruct
    ecx = esp + 0x39C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C34Du);  // LuaObject_Destruct
    push(c, 0xD0B3CCu);  // "YTurnDirDiff"
    edx = esp + 0x418;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C366u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x3A0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x38u);
    enter(c, esp, 0xB67720u, 0x83C37Fu);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCF4848u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x39u);
    enter(c, esp, 0xB66330u, 0x83C398u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x214) = float(fpu.pop());
    ecx = esp + 0x39C;
    memory<u8>(esp + 0xCBC) = u8(0x38u);
    enter(c, esp, 0xB67700u, 0x83C3B2u);  // LuaObject_Destruct
    ecx = esp + 0x414;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C3C6u);  // LuaObject_Destruct
    push(c, 0xD0B3CCu);  // "YTurnDirDiff"
    edx = esp + 0x5F8;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C3DFu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x418;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x3Au);
    enter(c, esp, 0xB67720u, 0x83C3F8u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xD0B3C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Bu);
    enter(c, esp, 0xB66330u, 0x83C411u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x218) = float(fpu.pop());
    ecx = esp + 0x414;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, 0xB67700u, 0x83C42Bu);  // LuaObject_Destruct
    ecx = esp + 0x5F4;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C43Fu);  // LuaObject_Destruct
    push(c, 0xD0B3B0u);  // "WayCheckerUpdateTime"
    edx = esp + 0x51C;
    push(c, edx);
    ecx = esp + 0x18C;
    enter(c, esp, 0xB67800u, 0x83C458u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Cu);
    enter(c, esp, 0xB66330u, 0x83C471u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x21C) = float(fpu.pop());
    ecx = esp + 0x518;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x83C48Bu);  // LuaObject_Destruct
    push(c, 0xD0B3A0u);  // "AvoidanceCheat"
    eax = esp + 0x4F4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83C4A4u);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    push(c, 0xD0B390u);  // "TurnSpdLimit"
    ecx = esp + 0x508;
    push(c, ecx);
    ecx = esp + 0x4F8;
    enter(c, esp, 0xB67800u, 0x83C4C5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3850u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Eu);
    enter(c, esp, 0xB66330u, 0x83C4DEu);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D28u));
    ecx = esp + 0x504;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE3D20u));
    memory<float>(esi + 0x220) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x83C504u);  // LuaObject_Destruct
    push(c, 0xD0B384u);  // "TurnSpdMul"
    edx = esp + 0x468;
    push(c, edx);
    ecx = esp + 0x4F8;
    enter(c, esp, 0xB67800u, 0x83C51Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D30u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x3Fu);
    enter(c, esp, 0xB66330u, 0x83C536u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x224) = float(fpu.pop());
    ecx = esp + 0x464;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, 0xB67700u, 0x83C550u);  // LuaObject_Destruct
    push(c, 0xD0B378u);  // "StopSpdMul"
    eax = esp + 0x3F0;
    push(c, eax);
    ecx = esp + 0x4F8;
    enter(c, esp, 0xB67800u, 0x83C569u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x40u);
    enter(c, esp, 0xB66330u, 0x83C582u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x228) = float(fpu.pop());
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, 0xB67700u, 0x83C59Cu);  // LuaObject_Destruct
    push(c, 0xD0B370u);  // "Hack"
    ecx = esp + 0x4CC;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83C5B5u);  // LuaObject_GetByName
    ecx = esp + 0x4C8;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, 0xB661B0u, 0x83C5C9u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at83C69B;
    push(c, 0xD0B364u);  // "RotationAdd"
    edx = esp + 0x3F0;
    push(c, edx);
    ecx = esp + 0x4D0;
    enter(c, esp, 0xB67800u, 0x83C5EAu);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x42u);
    enter(c, esp, 0xB66330u, 0x83C5FFu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x238) = float(fpu.pop());
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, 0xB67700u, 0x83C619u);  // LuaObject_Destruct
    push(c, 0xD0B358u);  // "HeightAdd"
    eax = esp + 0x468;
    push(c, eax);
    ecx = esp + 0x4D0;
    enter(c, esp, 0xB67800u, 0x83C632u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x43u);
    enter(c, esp, 0xB66330u, 0x83C647u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x23C) = float(fpu.pop());
    ecx = esp + 0x464;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, 0xB67700u, 0x83C661u);  // LuaObject_Destruct
    goto at83C6AE;
at83C663:
    if (eax != 0) goto at83C673;
    if (memory<u32>(esp + 0x20) == eax) goto at83BE47;
    goto at83C68A;
at83C673:
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0xBF7FBFu, 0x83C67Au);  // __stricmp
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
    push(c, 0xD0769Cu);  // "Retreat"
    ecx = esp + 0x4A4;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83C6C7u);  // LuaObject_GetByName
    push(c, 0xD07690u);  // "ExitDist"
    edx = esp + 0x3F0;
    push(c, edx);
    ecx = esp + 0x4A8;
    memory<u8>(esp + 0xCC4) = u8(0x44u);
    enter(c, esp, 0xB67800u, 0x83C6E8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x45u);
    enter(c, esp, 0xB66270u, 0x83C6F7u);  // LuaObject_GetNumber
    memory<float>(esi + 0x22C) = float(fpu.pop());
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, 0xB67700u, 0x83C711u);  // LuaObject_Destruct
    push(c, 0xD07684u);  // "ExitTime"
    eax = esp + 0x468;
    push(c, eax);
    ecx = esp + 0x4A8;
    enter(c, esp, 0xB67800u, 0x83C72Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x46u);
    enter(c, esp, 0xB66270u, 0x83C739u);  // LuaObject_GetNumber
    memory<float>(esi + 0x230) = float(fpu.pop());
    ecx = esp + 0x464;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, 0xB67700u, 0x83C753u);  // LuaObject_Destruct
    push(c, 0xD07670u);  // "WarningRepeatTime"
    ecx = esp + 0x508;
    push(c, ecx);
    ecx = esp + 0x4A8;
    enter(c, esp, 0xB67800u, 0x83C76Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x47u);
    enter(c, esp, 0xB66270u, 0x83C77Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x234) = float(fpu.pop());
    ecx = esp + 0x504;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, 0xB67700u, 0x83C795u);  // LuaObject_Destruct
    push(c, 0xD0B344u);  // "WeaponHitAccuracy"
    edx = esp + 0x454;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83C7AEu);  // LuaObject_GetByName
    ecx = esp + 0x284;
    memory<u8>(esp + 0xCBC) = u8(0x48u);
    enter(c, esp, 0xB65F50u, 0x83C7C2u);  // LuaObject_Construct
    push(c, 0xCE5454u);  // "Artillery"
    eax = esp + 0x51C;
    push(c, eax);
    ecx = esp + 0x458;
    memory<u8>(esp + 0xCC4) = u8(0x49u);
    enter(c, esp, 0xB67800u, 0x83C7E3u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x288;
    memory<u8>(esp + 0xCC0) = u8(0x4Au);
    enter(c, esp, 0xB67690u, 0x83C7F8u);  // LuaObject_Assign
    ecx = esp + 0x518;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, 0xB67700u, 0x83C80Cu);  // LuaObject_Destruct
    ecx = esp + 0x284;
    push(c, ecx);
    ecx = esi + 0x240;
    enter(c, esp, 0x836F80u, 0x83C81Fu);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, 0xCFA420u);
    edx = esp + 0x5F8;
    push(c, edx);
    ecx = esp + 0x458;
    enter(c, esp, 0xB67800u, 0x83C838u);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x4Bu);
    push(c, eax);
    ecx = esp + 0x288;
    enter(c, esp, 0xB67690u, 0x83C84Du);  // LuaObject_Assign
    ecx = esp + 0x5F4;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, 0xB67700u, 0x83C861u);  // LuaObject_Destruct
    eax = esp + 0x284;
    push(c, eax);
    ecx = esi + 0x298;
    enter(c, esp, 0x836F80u, 0x83C874u);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, 0xCE544Cu);  // "Torpedo"
    ecx = esp + 0x418;
    push(c, ecx);
    ecx = esp + 0x458;
    enter(c, esp, 0xB67800u, 0x83C88Du);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x288;
    memory<u8>(esp + 0xCC0) = u8(0x4Cu);
    enter(c, esp, 0xB67690u, 0x83C8A2u);  // LuaObject_Assign
    ecx = esp + 0x414;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, 0xB67700u, 0x83C8B6u);  // LuaObject_Destruct
    edx = esp + 0x284;
    push(c, edx);
    ecx = esi + 0x2F0;
    enter(c, esp, 0x836F80u, 0x83C8C9u);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, 0xCFA700u);  // "DepthCharge"
    eax = esp + 0x3A0;
    push(c, eax);
    ecx = esp + 0x458;
    enter(c, esp, 0xB67800u, 0x83C8E2u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x288;
    memory<u8>(esp + 0xCC0) = u8(0x4Du);
    enter(c, esp, 0xB67690u, 0x83C8F7u);  // LuaObject_Assign
    ecx = esp + 0x39C;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, 0xB67700u, 0x83C90Bu);  // LuaObject_Destruct
    ecx = esp + 0x284;
    push(c, ecx);
    ecx = esi + 0x348;
    enter(c, esp, 0x836F80u, 0x83C91Eu);  // WeaponHitAccuracy_LoadFromLuaTable
    push(c, 0xD0B330u);  // "AttackMoveDirector"
    edx = esp + 0x2B0;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83C937u);  // LuaObject_GetByName
    push(c, 0xD0B320u);  // "MyDamageWeight"
    eax = esp + 0x47C;
    push(c, eax);
    ecx = esp + 0x2B4;
    memory<u8>(esp + 0xCC4) = u8(0x4Eu);
    enter(c, esp, 0xB67800u, 0x83C958u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x4Fu);
    enter(c, esp, 0xB66330u, 0x83C971u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x160) = float(fpu.pop());
    ecx = esp + 0x478;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0x83C98Bu);  // LuaObject_Destruct
    push(c, 0xD0B310u);  // "IdealDistWeight"
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esp + 0x2B4;
    enter(c, esp, 0xB67800u, 0x83C9A4u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D34u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x50u);
    enter(c, esp, 0xB66330u, 0x83C9BDu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x164) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    ecx = esp + 0xDC;
    enter(c, esp, 0xB67700u, 0x83C9D7u);  // LuaObject_Destruct
    push(c, 0xD0B2FCu);  // "NearbyEnemyWeight"
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x2B4;
    enter(c, esp, 0xB67800u, 0x83C9EDu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3854u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x51u);
    enter(c, esp, 0xB66330u, 0x83CA06u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = esp + 0x6C;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0x83CA1Du);  // LuaObject_Destruct
    push(c, 0xD0B2E4u);  // "NearbyEnemyReference"
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0x2B4;
    enter(c, esp, 0xB67800u, 0x83CA33u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x52u);
    enter(c, esp, 0xB66330u, 0x83CA4Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0x83CA63u);  // LuaObject_Destruct
    push(c, 0xD0B2CCu);  // "NearestMoveDirWeight"
    ecx = esp + 0x6E8;
    push(c, ecx);
    ecx = esp + 0x2B4;
    enter(c, esp, 0xB67800u, 0x83CA7Cu);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x53u);
    enter(c, esp, 0xB66330u, 0x83CA91u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = esp + 0x6E4;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0x83CAABu);  // LuaObject_Destruct
    push(c, 0xD0B2B8u);  // "PrevMoveDirWeight"
    edx = esp + 0x7B0;
    push(c, edx);
    ecx = esp + 0x2B4;
    enter(c, esp, 0xB67800u, 0x83CAC4u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3868u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x54u);
    enter(c, esp, 0xB66330u, 0x83CADDu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x174) = float(fpu.pop());
    ecx = esp + 0x7AC;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0x83CAF7u);  // LuaObject_Destruct
    push(c, 0xD0B2A4u);  // "PrevMoveDirRange"
    eax = esp + 0x710;
    push(c, eax);
    ecx = esp + 0x2B4;
    enter(c, esp, 0xB67800u, 0x83CB10u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD05AACu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x55u);
    enter(c, esp, 0xB66330u, 0x83CB29u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x178) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    ecx = esp + 0x70C;
    enter(c, esp, 0xB67700u, 0x83CB43u);  // LuaObject_Destruct
    push(c, 0xD09958u);  // "Navigator"
    ecx = esp + 0x124;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83CB5Cu);  // LuaObject_GetByName
    push(c, 0xD0B298u);  // "AutoThrust"
    edx = esp + 0xB8;
    push(c, edx);
    ecx = esp + 0x128;
    memory<u8>(esp + 0xCC4) = u8(0x56u);
    enter(c, esp, 0xB67800u, 0x83CB7Du);  // LuaObject_GetByName
    push(c, 0xD0B284u);  // "SteerValueMin_Slow"
    eax = esp + 0x788;
    push(c, eax);
    ecx = esp + 0xBC;
    memory<u8>(esp + 0xCC4) = u8(0x57u);
    enter(c, esp, 0xB67800u, 0x83CB9Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x58u);
    enter(c, esp, 0xB66270u, 0x83CBADu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6C4) = float(fpu.pop());
    ecx = esp + 0x784;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CBC7u);  // LuaObject_Destruct
    push(c, 0xD0B270u);  // "SteerValueMax_Slow"
    ecx = esp + 0x684;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CBE0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x59u);
    enter(c, esp, 0xB66270u, 0x83CBEFu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6C8) = float(fpu.pop());
    ecx = esp + 0x680;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CC09u);  // LuaObject_Destruct
    push(c, 0xD0B258u);  // "HdgDiffValueMin_Slow"
    edx = esp + 0x698;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CC22u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Au);
    enter(c, esp, 0xB66270u, 0x83CC31u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6CC) = float(fpu.pop());
    ecx = esp + 0x694;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CC4Bu);  // LuaObject_Destruct
    push(c, 0xD0B240u);  // "HdgDiffValueMax_Slow"
    eax = esp + 0x6AC;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CC64u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Bu);
    enter(c, esp, 0xB66270u, 0x83CC73u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6D0) = float(fpu.pop());
    ecx = esp + 0x6A8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CC8Du);  // LuaObject_Destruct
    push(c, 0xD0B230u);  // "ThrustMin_Slow"
    ecx = esp + 0x6D4;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CCA6u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Cu);
    enter(c, esp, 0xB66270u, 0x83CCB5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6D4) = float(fpu.pop());
    ecx = esp + 0x6D0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CCCFu);  // LuaObject_Destruct
    push(c, 0xD0B21Cu);  // "SteerValueMin_Fast"
    edx = esp + 0x6FC;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CCE8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Du);
    enter(c, esp, 0xB66270u, 0x83CCF7u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6D8) = float(fpu.pop());
    ecx = esp + 0x6F8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CD11u);  // LuaObject_Destruct
    push(c, 0xD0B208u);  // "SteerValueMax_Fast"
    eax = esp + 0x724;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CD2Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Eu);
    enter(c, esp, 0xB66270u, 0x83CD39u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6DC) = float(fpu.pop());
    ecx = esp + 0x720;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CD53u);  // LuaObject_Destruct
    push(c, 0xD0B1F0u);  // "HdgDiffValueMin_Fast"
    ecx = esp + 0x74C;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CD6Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Fu);
    enter(c, esp, 0xB66270u, 0x83CD7Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6E0) = float(fpu.pop());
    ecx = esp + 0x748;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CD95u);  // LuaObject_Destruct
    push(c, 0xD0B1D8u);  // "HdgDiffValueMax_Fast"
    edx = esp + 0x774;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CDAEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x60u);
    enter(c, esp, 0xB66270u, 0x83CDBDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6E4) = float(fpu.pop());
    ecx = esp + 0x770;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CDD7u);  // LuaObject_Destruct
    push(c, 0xD0B1C8u);  // "ThrustMin_Fast"
    eax = esp + 0x79C;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CDF0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x61u);
    enter(c, esp, 0xB66270u, 0x83CDFFu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6E8) = float(fpu.pop());
    ecx = esp + 0x798;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CE19u);  // LuaObject_Destruct
    push(c, 0xD0B1B4u);  // "HdgDiffDangerMul"
    ecx = esp + 0x7C4;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CE32u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x62u);
    enter(c, esp, 0xB66270u, 0x83CE41u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6EC) = float(fpu.pop());
    ecx = esp + 0x7C0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CE5Bu);  // LuaObject_Destruct
    push(c, 0xD0B1A4u);  // "TurnMultipliers"
    edx = esp + 0x530;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83CE74u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0xB8;
    memory<u8>(esp + 0xCC0) = u8(0x63u);
    enter(c, esp, 0xB67690u, 0x83CE89u);  // LuaObject_Assign
    ecx = esp + 0x52C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CE9Du);  // LuaObject_Destruct
    push(c, 0xD0B18Cu);  // "TurnMultiplierMinSpeed"
    eax = esp + 0x620;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CEB6u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x530;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x64u);
    enter(c, esp, 0xB67720u, 0x83CECFu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x65u);
    enter(c, esp, 0xB66270u, 0x83CEDEu);  // LuaObject_GetNumber
    memory<float>(esi + 0x444) = float(fpu.pop());
    ecx = esp + 0x52C;
    memory<u8>(esp + 0xCBC) = u8(0x64u);
    enter(c, esp, 0xB67700u, 0x83CEF8u);  // LuaObject_Destruct
    ecx = esp + 0x61C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CF0Cu);  // LuaObject_Destruct
    push(c, 0xD0B18Cu);  // "TurnMultiplierMinSpeed"
    edx = esp + 0x648;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CF25u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x620;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x66u);
    enter(c, esp, 0xB67720u, 0x83CF3Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x67u);
    enter(c, esp, 0xB66270u, 0x83CF4Du);  // LuaObject_GetNumber
    memory<float>(esi + 0x440) = float(fpu.pop());
    ecx = esp + 0x61C;
    memory<u8>(esp + 0xCBC) = u8(0x66u);
    enter(c, esp, 0xB67700u, 0x83CF67u);  // LuaObject_Destruct
    ecx = esp + 0x644;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CF7Bu);  // LuaObject_Destruct
    push(c, 0xD0B174u);  // "TurnMultiplierMedSpeed"
    edx = esp + 0x56C;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83CF94u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x648;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x68u);
    enter(c, esp, 0xB67720u, 0x83CFADu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x69u);
    enter(c, esp, 0xB66270u, 0x83CFBCu);  // LuaObject_GetNumber
    memory<float>(esi + 0x44C) = float(fpu.pop());
    ecx = esp + 0x644;
    memory<u8>(esp + 0xCBC) = u8(0x68u);
    enter(c, esp, 0xB67700u, 0x83CFD6u);  // LuaObject_Destruct
    ecx = esp + 0x568;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83CFEAu);  // LuaObject_Destruct
    push(c, 0xD0B174u);  // "TurnMultiplierMedSpeed"
    edx = esp + 0x5E4;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83D003u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x56C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x6Au);
    enter(c, esp, 0xB67720u, 0x83D01Cu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB66270u, 0x83D02Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x448) = float(fpu.pop());
    ecx = esp + 0x568;
    memory<u8>(esp + 0xCBC) = u8(0x6Au);
    enter(c, esp, 0xB67700u, 0x83D045u);  // LuaObject_Destruct
    ecx = esp + 0x5E0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D059u);  // LuaObject_Destruct
    push(c, 0xD0B15Cu);  // "TurnMultiplierMaxSpeed"
    edx = esp + 0x594;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83D072u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x5E4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x6Cu);
    enter(c, esp, 0xB67720u, 0x83D08Bu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Du);
    enter(c, esp, 0xB66270u, 0x83D09Au);  // LuaObject_GetNumber
    memory<float>(esi + 0x43C) = float(fpu.pop());
    ecx = esp + 0x5E0;
    memory<u8>(esp + 0xCBC) = u8(0x6Cu);
    enter(c, esp, 0xB67700u, 0x83D0B4u);  // LuaObject_Destruct
    ecx = esp + 0x590;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D0C8u);  // LuaObject_Destruct
    push(c, 0xD0B15Cu);  // "TurnMultiplierMaxSpeed"
    edx = esp + 0x7D8;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83D0E1u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x594;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x6Eu);
    enter(c, esp, 0xB67720u, 0x83D0FAu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Fu);
    enter(c, esp, 0xB66270u, 0x83D109u);  // LuaObject_GetNumber
    memory<float>(esi + 0x438) = float(fpu.pop());
    ecx = esp + 0x590;
    memory<u8>(esp + 0xCBC) = u8(0x6Eu);
    enter(c, esp, 0xB67700u, 0x83D123u);  // LuaObject_Destruct
    ecx = esp + 0x7D4;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D137u);  // LuaObject_Destruct
    push(c, 0xD0B138u);  // "IslandAttackTurnCircleMultiplier"
    edx = esp + 0x738;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D150u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x70u);
    enter(c, esp, 0xB66270u, 0x83D15Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6FC) = float(fpu.pop());
    ecx = esp + 0x734;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D179u);  // LuaObject_Destruct
    push(c, 0xD0B124u);  // "FlockPredictTime"
    eax = esp + 0x760;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D192u);  // LuaObject_GetByName
    setLow(ebx, 0x71u);
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB66270u, 0x83D1A2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x700) = float(fpu.pop());
    ecx = esp + 0x75C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D1BCu);  // LuaObject_Destruct
    push(c, 0xD0B10Cu);  // "FlockSeparationStrength"
    ecx = esp + 0x634;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D1D5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x72u);
    enter(c, esp, 0xB66270u, 0x83D1E4u);  // LuaObject_GetNumber
    memory<float>(esi + 0x704) = float(fpu.pop());
    ecx = esp + 0x630;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D1FEu);  // LuaObject_Destruct
    push(c, 0xD0B0F8u);  // "FlockFollowStrength"
    edx = esp + 0x5BC;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D217u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x73u);
    enter(c, esp, 0xB66270u, 0x83D226u);  // LuaObject_GetNumber
    memory<float>(esi + 0x708) = float(fpu.pop());
    ecx = esp + 0x5B8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D240u);  // LuaObject_Destruct
    push(c, 0xD0B0DCu);  // "FlockSeparationMinDistMult"
    eax = esp + 0x544;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D259u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x74u);
    enter(c, esp, 0xB66270u, 0x83D268u);  // LuaObject_GetNumber
    memory<float>(esi + 0x70C) = float(fpu.pop());
    ecx = esp + 0x540;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D282u);  // LuaObject_Destruct
    push(c, 0xD0B0C0u);  // "FlockSeparationMaxDistMult"
    ecx = esp + 0x558;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D29Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x75u);
    enter(c, esp, 0xB66270u, 0x83D2AAu);  // LuaObject_GetNumber
    memory<float>(esi + 0x710) = float(fpu.pop());
    ecx = esp + 0x554;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D2C4u);  // LuaObject_Destruct
    push(c, 0xD0B0ACu);  // "FlockMoveTreshold"
    edx = esp + 0x440;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D2DDu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x76u);
    enter(c, esp, 0xB66270u, 0x83D2ECu);  // LuaObject_GetNumber
    memory<float>(esi + 0x714) = float(fpu.pop());
    ecx = esp + 0x43C;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D306u);  // LuaObject_Destruct
    push(c, 0xD0B098u);  // "FlockThrustTreshold"
    eax = esp + 0x38C;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D31Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x77u);
    enter(c, esp, 0xB66270u, 0x83D32Eu);  // LuaObject_GetNumber
    memory<float>(esi + 0x718) = float(fpu.pop());
    ecx = esp + 0x388;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D348u);  // LuaObject_Destruct
    push(c, 0xD0B084u);  // "FlockBackSteerSpeed"
    ecx = esp + 0x3B4;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D361u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x78u);
    enter(c, esp, 0xB66270u, 0x83D370u);  // LuaObject_GetNumber
    memory<float>(esi + 0x71C) = float(fpu.pop());
    ecx = esp + 0x3B0;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D38Au);  // LuaObject_Destruct
    push(c, 0xD0B06Cu);  // "FlockVectorMultiplier"
    edx = esp + 0x3DC;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D3A3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x79u);
    enter(c, esp, 0xB66270u, 0x83D3B2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x720) = float(fpu.pop());
    ecx = esp + 0x3D8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D3CCu);  // LuaObject_Destruct
    push(c, 0xD0B058u);  // "FlockLeaderMaxHdg"
    eax = esp + 0x404;
    push(c, eax);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D3E5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Au);
    enter(c, esp, 0xB66270u, 0x83D3F4u);  // LuaObject_GetNumber
    memory<float>(esi + 0x724) = float(fpu.pop());
    ecx = esp + 0x400;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D40Eu);  // LuaObject_Destruct
    push(c, 0xD0B040u);  // "FlockLeaderMaxSideMove"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D427u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Bu);
    enter(c, esp, 0xB66270u, 0x83D436u);  // LuaObject_GetNumber
    memory<float>(esi + 0x728) = float(fpu.pop());
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D450u);  // LuaObject_Destruct
    push(c, 0xD0B02Cu);  // "PathFinderParams"
    edx = esp + 0x328;
    push(c, edx);
    ecx = esp + 0x128;
    enter(c, esp, 0xB67800u, 0x83D469u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0xB8;
    memory<u8>(esp + 0xCC0) = u8(0x7Cu);
    enter(c, esp, 0xB67690u, 0x83D47Eu);  // LuaObject_Assign
    ecx = esp + 0x324;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D492u);  // LuaObject_Destruct
    push(c, 0xD0B010u);  // "LengthModifier_DirDiffMin"
    eax = esp + 0x2D8;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83D4ABu);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x7Du);
    fpu.push(memory<float>(0xD05AA8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xB66330u, 0x83D4C4u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6F0) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D4DEu);  // LuaObject_Destruct
    push(c, 0xD0AFF4u);  // "LengthModifier_DirDiffMax"
    ecx = esp + 0x2EC;
    push(c, ecx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83D4F7u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3C64u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x7Eu);
    enter(c, esp, 0xB66330u, 0x83D510u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6F4) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D52Au);  // LuaObject_Destruct
    push(c, 0xD0AFD8u);  // "LengthModifier_LengthAddon"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0xBC;
    enter(c, esp, 0xB67800u, 0x83D543u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCED724u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x7Fu);
    enter(c, esp, 0xB66330u, 0x83D55Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6F8) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x83D576u);  // LuaObject_Destruct
    push(c, 0xD0AFD0u);  // "Sinking"
    eax = esp + 0x314;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83D58Fu);  // LuaObject_GetByName
    push(c, 0xD0AFC4u);  // "SectionNum"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x318;
    memory<u8>(esp + 0xCC4) = u8(0x80u);
    enter(c, esp, 0xB67800u, 0x83D5B0u);  // LuaObject_GetByName
    push(c, 4);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x81u);
    enter(c, esp, 0xB66380u, 0x83D5C1u);  // LuaReference_GetIntegerOrDefault
    ecx = esp + 0x270;
    memory<u32>(esi + 0x1C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x83D5D8u);  // LuaObject_Destruct
    push(c, 0xD0AFACu);  // "StartAngularVelocity"
    edx = esp + 0x260;
    push(c, edx);
    ecx = esp + 0x318;
    enter(c, esp, 0xB67800u, 0x83D5F1u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x82u);
    enter(c, esp, 0xB66330u, 0x83D60Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCF1448u));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3828u));
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x83D63Du);  // LuaObject_Destruct
    push(c, 0xD0AFA0u);  // "DragPower"
    eax = esp + 0x1EC;
    push(c, eax);
    ecx = esp + 0x318;
    enter(c, esp, 0xB67800u, 0x83D656u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x83u);
    enter(c, esp, 0xB66330u, 0x83D66Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x83D682u);  // LuaObject_Destruct
    push(c, 0xD0AF90u);  // "DragMultiplier"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x318;
    enter(c, esp, 0xB67800u, 0x83D69Bu);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x84u);
    enter(c, esp, 0xB66330u, 0x83D6B0u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 8) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x83D6C7u);  // LuaObject_Destruct
    push(c, 0xD0AF80u);  // "DragMultiplierZ"
    edx = esp + 0x1C4;
    push(c, edx);
    ecx = esp + 0x318;
    enter(c, esp, 0xB67800u, 0x83D6E0u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x85u);
    enter(c, esp, 0xB66330u, 0x83D6F5u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xC) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x83D70Cu);  // LuaObject_Destruct
    push(c, 0xD0AF74u);  // "LeakSize"
    eax = esp + 0x160;
    push(c, eax);
    ecx = esp + 0x318;
    enter(c, esp, 0xB67800u, 0x83D725u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x86u);
    enter(c, esp, 0xB66330u, 0x83D73Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x10) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x83D751u);  // LuaObject_Destruct
    push(c, 0xD0AF6Cu);  // "Debris"
    ecx = esp + 0x378;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83D76Au);  // LuaObject_GetByName
    push(c, 0xD0AF60u);  // "SplashSpeed"
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x37C;
    memory<u8>(esp + 0xCC4) = u8(0x87u);
    enter(c, esp, 0xB67800u, 0x83D78Bu);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x88u);
    push(c, 1);
    ecx = esp + 0x160;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0x83D7A4u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE3850u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x89u);
    enter(c, esp, 0xB66330u, 0x83D7BDu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x20) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x88u);
    enter(c, esp, 0xB67700u, 0x83D7D4u);  // LuaObject_Destruct
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, 0xB67700u, 0x83D7E8u);  // LuaObject_Destruct
    push(c, 0xD0AF60u);  // "SplashSpeed"
    edx = esp + 0x138;
    push(c, edx);
    ecx = esp + 0x37C;
    enter(c, esp, 0xB67800u, 0x83D801u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x174;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Au);
    enter(c, esp, 0xB67720u, 0x83D81Au);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE3930u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x8Bu);
    enter(c, esp, 0xB66330u, 0x83D833u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x24) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x8Au);
    enter(c, esp, 0xB67700u, 0x83D84Au);  // LuaObject_Destruct
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, 0xB67700u, 0x83D85Eu);  // LuaObject_Destruct
    push(c, 0xD0AF54u);  // "SplashFXID"
    edx = esp + 0x108;
    push(c, edx);
    ecx = esp + 0x37C;
    enter(c, esp, 0xB67800u, 0x83D877u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Cu);
    enter(c, esp, 0xB67720u, 0x83D890u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE3914u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x8Du);
    enter(c, esp, 0xB66330u, 0x83D8A9u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x28) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x8Cu);
    enter(c, esp, 0xB67700u, 0x83D8C0u);  // LuaObject_Destruct
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, 0xB67700u, 0x83D8D4u);  // LuaObject_Destruct
    push(c, 0xD0AF54u);  // "SplashFXID"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x37C;
    enter(c, esp, 0xB67800u, 0x83D8EDu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x108;
    memory<u8>(esp + 0xCC0) = u8(0x8Eu);
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0x83D906u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xD04924u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x8Fu);
    enter(c, esp, 0xB66330u, 0x83D91Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x2C) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x8Eu);
    enter(c, esp, 0xB67700u, 0x83D936u);  // LuaObject_Destruct
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, 0xB67700u, 0x83D94Au);  // LuaObject_Destruct
    push(c, 0xD0AF3Cu);  // "PlayerArtilleryThrow"
    edx = esp + 0x364;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83D963u);  // LuaObject_GetByName
    push(c, 0xD0AF28u);  // "AfterShot_FireTime"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x368;
    memory<u8>(esp + 0xCC4) = u8(0x90u);
    enter(c, esp, 0xB67800u, 0x83D984u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3854u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x91u);
    enter(c, esp, 0xB66330u, 0x83D99Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x30) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, 0xB67700u, 0x83D9B4u);  // LuaObject_Destruct
    push(c, 0xD0AF14u);  // "AfterShot_WaitTime"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x368;
    enter(c, esp, 0xB67800u, 0x83D9CAu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3854u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x92u);
    enter(c, esp, 0xB66330u, 0x83D9E3u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x34) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, 0xB67700u, 0x83D9F7u);  // LuaObject_Destruct
    push(c, 0xD0AEF4u);  // "ThrowIncrementTime_HasTarget"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x368;
    enter(c, esp, 0xB67800u, 0x83DA0Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCEB4B8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x93u);
    enter(c, esp, 0xB66330u, 0x83DA26u);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(0xD7A3A0u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at83DA44;
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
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
    enter(c, esp, 0xB67700u, 0x83DA6Cu);  // LuaObject_Destruct
    push(c, 0xD0AED8u);  // "ThrowIncrementTime_NoTarget"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x368;
    enter(c, esp, 0xB67800u, 0x83DA82u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3918u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x94u);
    enter(c, esp, 0xB66330u, 0x83DA9Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(0xD7A3A0u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at83DAB9;
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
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
    enter(c, esp, 0xB67700u, 0x83DAE1u);  // LuaObject_Destruct
    push(c, 0xD0AEC4u);  // "ThrowDecrementTime"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x368;
    enter(c, esp, 0xB67800u, 0x83DAF7u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x95u);
    enter(c, esp, 0xB66330u, 0x83DB10u);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(0xD7A3A0u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at83DB2E;
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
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
    enter(c, esp, 0xB67700u, 0x83DB56u);  // LuaObject_Destruct
    push(c, 0xD0AEB4u);  // "PipeSightParams"
    edx = esp + 0x48;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83DB6Cu);  // LuaObject_GetByName
    push(c, 0xD0AEA0u);  // "pipesight_enabled"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0xCC4) = u8(0x96u);
    enter(c, esp, 0xB67800u, 0x83DB87u);  // LuaObject_GetByName
    ebp = 0;
    push(c, ebp);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x97u);
    enter(c, esp, 0xB662F0u, 0x83DB99u);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x58;
    memory<u8>(esi + 0x44) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DBADu);  // LuaObject_Destruct
    push(c, 0xD0AE94u);  // "blur_drag"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DBC3u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3860u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x98u);
    enter(c, esp, 0xB66330u, 0x83DBDCu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5C) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DBF3u);  // LuaObject_Destruct
    push(c, 0xD0AE88u);  // "blur_spring"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DC09u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x99u);
    enter(c, esp, 0xB66330u, 0x83DC1Eu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x58) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DC35u);  // LuaObject_Destruct
    push(c, 0xD0AE7Cu);  // "blur_rate"
    eax = esp + 0x108;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DC4Bu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Au);
    enter(c, esp, 0xB66330u, 0x83DC64u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x60) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DC7Bu);  // LuaObject_Destruct
    push(c, 0xD0AE6Cu);  // "blur_heavy_add"
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DC91u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Bu);
    enter(c, esp, 0xB66330u, 0x83DCAAu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x48) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DCC1u);  // LuaObject_Destruct
    push(c, 0xD0AE5Cu);  // "blur_medium_add"
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DCD7u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Cu);
    enter(c, esp, 0xB66330u, 0x83DCF0u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x4C) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DD07u);  // LuaObject_Destruct
    push(c, 0xD0AE4Cu);  // "blur_light_add"
    eax = esp + 0x160;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DD1Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Du);
    enter(c, esp, 0xB66330u, 0x83DD36u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x50) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DD4Du);  // LuaObject_Destruct
    push(c, 0xD0AE40u);  // "blur_aa_add"
    ecx = esp + 0x1C4;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DD63u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Eu);
    enter(c, esp, 0xB66330u, 0x83DD7Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x54) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DD93u);  // LuaObject_Destruct
    push(c, 0xD0AE34u);  // "zoom_drag"
    edx = esp + 0x1D8;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DDA9u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3860u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x9Fu);
    enter(c, esp, 0xB66330u, 0x83DDC2u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x78) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DDD9u);  // LuaObject_Destruct
    push(c, 0xD0AE28u);  // "zoom_spring"
    eax = esp + 0x1EC;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DDEFu);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xA0u);
    enter(c, esp, 0xB66330u, 0x83DE04u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x74) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DE1Bu);  // LuaObject_Destruct
    push(c, 0xD0AE1Cu);  // "zoom_rate"
    ecx = esp + 0x260;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DE31u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA1u);
    enter(c, esp, 0xB66330u, 0x83DE4Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x7C) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DE61u);  // LuaObject_Destruct
    push(c, 0xD0AE0Cu);  // "zoom_heavy_add"
    edx = esp + 0x274;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DE77u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA2u);
    enter(c, esp, 0xB66330u, 0x83DE90u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x64) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DEA7u);  // LuaObject_Destruct
    push(c, 0xD0ADFCu);  // "zoom_medium_add"
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DEBDu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA3u);
    enter(c, esp, 0xB66330u, 0x83DED6u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x68) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DEEDu);  // LuaObject_Destruct
    push(c, 0xD0ADECu);  // "zoom_light_add"
    ecx = esp + 0x2EC;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DF03u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA4u);
    enter(c, esp, 0xB66330u, 0x83DF1Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6C) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DF33u);  // LuaObject_Destruct
    push(c, 0xD0ADE0u);  // "zoom_aa_add"
    edx = esp + 0x2D8;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83DF49u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xA5u);
    enter(c, esp, 0xB66330u, 0x83DF62u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x83DF79u);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, 0xB67700u, 0x83DF8Au);  // LuaObject_Destruct
    push(c, 0xD0ADD4u);  // "ColliDolgok"
    eax = esp + 0x580;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83DFA3u);  // LuaObject_GetByName
    push(c, 0xD0ADBCu);  // "ColliDamageMultiplier"
    ecx = esp + 0x328;
    push(c, ecx);
    ecx = esp + 0x584;
    memory<u8>(esp + 0xCC4) = u8(0xA6u);
    enter(c, esp, 0xB67800u, 0x83DFC4u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xA7u);
    enter(c, esp, 0xB66330u, 0x83DFD9u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3A0) = float(fpu.pop());
    ecx = esp + 0x324;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83DFF3u);  // LuaObject_Destruct
    push(c, 0xD0ADACu);  // "CollisionEffect"
    edx = esp + 0x300;
    push(c, edx);
    ecx = esp + 0x584;
    enter(c, esp, 0xB67800u, 0x83E00Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA8u);
    enter(c, esp, 0xB662B0u, 0x83E01Bu);  // LuaObject_GetString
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
    enter(c, esp, 0x41DD40u, 0x83E03Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == 0) goto at83E059;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x83E056u);  // _memcpy
    esp += 0xCu;
at83E059:
    push(c, 1);
    edx = esp + 0x24;
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCC0) = u8(0xA9u);
    enter(c, esp, 0x871BA0u, 0x83E070u);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x3A4);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(0xCE2220u);
    memory<u8>(esp + 0xCBC) = u8(0xAAu);
    if (zero) goto at83E0B4;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x3A4) = eax;
    if (zero) goto at83E09E;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x83E09Eu);
at83E09E:
    if (edi == 0) goto at83E0B4;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, ebp, 0x83E0A8u);
    if (eax != 0) goto at83E0B4;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x83E0B4u);
at83E0B4:
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xA9u);
    if (zero) goto at83E0E0;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x83E0CCu);
    if (eax != 0) goto at83E0D8;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x83E0D8u);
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
    enter(c, esp, 0x419CC0u, 0x83E100u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83E107u);  // SizedStoragePool_ReturnBlock
at83E107:
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E11Bu);  // LuaObject_Destruct
    push(c, 1);
    edx = 0x9Au;
    ecx = esp + 0x20;
    enter(c, esp, 0x870CD0u, 0x83E12Bu);  // EffectHandle_Acquire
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
    enter(c, esp, memory<u32>(0xCE221Cu), 0x83E153u);
at83E153:
    if (edi == 0) goto at83E169;
    eax = edi + 4;
    push(c, eax);
    enter(c, esp, ebp, 0x83E15Du);
    if (eax != 0) goto at83E169;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x83E169u);
at83E169:
    eax = memory<u32>(esp + 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    if (zero) goto at83E18D;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x83E181u);
    if (eax != 0) goto at83E18D;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x83E18Du);
at83E18D:
    push(c, 0xD0AD9Cu);  // "WaterTickDamage"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E1A3u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xACu);
    enter(c, esp, 0xB66330u, 0x83E1B8u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3B0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E1CFu);  // LuaObject_Destruct
    push(c, 0xD0AD8Cu);  // "FireTickDamage"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E1E5u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xADu);
    enter(c, esp, 0xB66330u, 0x83E1FAu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3AC) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E211u);  // LuaObject_Destruct
    push(c, 0xD0AD70u);  // "BodyRepairTickPercentage"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E22Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE54A0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xAEu);
    enter(c, esp, 0xB66330u, 0x83E243u);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A220u));
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3B4) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x83E263u);  // LuaObject_Destruct
    push(c, 0xD0AD58u);  // "GunRepairTickPercentage"
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E27Cu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xAFu);
    enter(c, esp, 0xB66330u, 0x83E295u);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A220u));
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3B8) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x83E2B5u);  // LuaObject_Destruct
    push(c, 0xD0AD44u);  // "FireFailureChance"
    edx = esp + 0x108;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E2CEu);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xB0u);
    enter(c, esp, 0xB66330u, 0x83E2E3u);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A220u));
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3BC) = float(fpu.pop());
    ecx = esp + 0x104;
    enter(c, esp, 0xB67700u, 0x83E303u);  // LuaObject_Destruct
    push(c, 0xD0AD28u);  // "FireFailureDamageDuration"
    eax = esp + 0x138;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E31Cu);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xB1u);
    enter(c, esp, 0xB66330u, 0x83E331u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3C0) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E34Bu);  // LuaObject_Destruct
    push(c, 0xD0AD0Cu);  // "ExplosionDamagePercentage"
    ecx = esp + 0x174;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E364u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xB2u);
    enter(c, esp, 0xB66330u, 0x83E379u);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A220u));
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3C4) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x83E399u);  // LuaObject_Destruct
    push(c, 0xD0ACF4u);  // "PumpRepairMultiplier"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E3B2u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB3u);
    enter(c, esp, 0xB66330u, 0x83E3CBu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3C8) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E3E5u);  // LuaObject_Destruct
    push(c, 0xD0ACDCu);  // "FireRepairMultiplier"
    eax = esp + 0x1C4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E3FEu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB4u);
    enter(c, esp, 0xB66330u, 0x83E417u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3CC) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E431u);  // LuaObject_Destruct
    push(c, 0xD0ACC4u);  // "FailureRepairMultiplier"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E44Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB5u);
    enter(c, esp, 0xB66330u, 0x83E463u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3D0) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    ecx = esp + 0x1D4;
    enter(c, esp, 0xB67700u, 0x83E47Du);  // LuaObject_Destruct
    push(c, 0xD0ACACu);  // "BodyRepairMultiplier"
    edx = esp + 0x1EC;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E496u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB6u);
    enter(c, esp, 0xB66330u, 0x83E4AFu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3D4) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E4C9u);  // LuaObject_Destruct
    push(c, 0xD0AC98u);  // "GunRepairMultiplier"
    eax = esp + 0x260;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E4E2u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB7u);
    enter(c, esp, 0xB66330u, 0x83E4FBu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3D8) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E515u);  // LuaObject_Destruct
    push(c, 0xD0AC88u);  // "FailureChance"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E52Eu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3850u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB8u);
    enter(c, esp, 0xB66330u, 0x83E547u);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(0xD7A220u));
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    memory<float>(esi + 0x3DC) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x83E567u);  // LuaObject_Destruct
    push(c, 0xD0AC70u);  // "FailureDamageThreshold"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E580u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D08u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xB9u);
    enter(c, esp, 0xB66330u, 0x83E599u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3E0) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x83E5B3u);  // LuaObject_Destruct
    push(c, 0xD0AC64u);  // "Failures"
    eax = esp + 0x4E0;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83E5CCu);  // LuaObject_GetByName
    edi = memory<u32>(esi + 0x3EC);
    { const u32 left = memory<u32>(esi + 0x3E8), right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi + 0x3E4;
    memory<u8>(esp + 0xCBC) = u8(0xBAu);
    if (carry || zero) goto at83E5ED;
    enter(c, esp, 0xBF6713u, 0x83E5EDu);  // LIBCRT_unmatched_00bf6713
at83E5ED:
    eax = memory<u32>(ebp + 4);
    { const u32 left = eax, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x28) = eax;
    if (carry || zero) goto at83E602;
    enter(c, esp, 0xBF6713u, 0x83E5FEu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0x839590u, 0x83E653u);  // STL_CopySettingsKeyedStrings_00839590
    eax = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x58);
    edx = memory<u32>(ebp + 8);
    esp += 0x18u;
    push(c, eax);
    push(c, ebp);
    ecx = edi;
    enter(c, esp, 0x421470u, 0x83E66Au);
    memory<u32>(ebp + 8) = edi;
at83E66D:
    ecx = esp + 0x4DC;
    enter(c, esp, 0xB65FB0u, 0x83E679u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at83EA30;
    ecx = esp + 0xA0;
    enter(c, esp, 0xB65F50u, 0x83E68Du);  // LuaObject_Construct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xBBu);
    enter(c, esp, 0xB65F50u, 0x83E69Eu);  // LuaObject_Construct
    push(c, 1);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x4E4;
    memory<u8>(esp + 0xCC4) = u8(0xBCu);
    memory<u32>(esp + 0x48) = 1;
    enter(c, esp, 0xB67720u, 0x83E6C1u);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, 0xB65FB0u, 0x83E6D2u);  // LuaObject_IsNil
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
    enter(c, esp, 0x83B350u, 0x83E726u);
    ebp = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= ebp) goto at83E733;
    enter(c, esp, 0xBF6713u, 0x83E733u);  // LIBCRT_unmatched_00bf6713
at83E733:
    eax = ebp - 0x14;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x80) = edi;
    memory<u32>(esp + 0x84) = ebp;
    if (!carry && !zero) goto at83E74E;
    if (eax >= memory<u32>(edi + 4)) goto at83E753;
at83E74E:
    enter(c, esp, 0xBF6713u, 0x83E753u);  // LIBCRT_unmatched_00bf6713
at83E753:
    edx = memory<u32>(esp + 0x80);
    edi = ebp - 0x14;
    if (edi < memory<u32>(edx + 8)) goto at83E767;
    enter(c, esp, 0xBF6713u, 0x83E767u);  // LIBCRT_unmatched_00bf6713
at83E767:
    push(c, 0xD0AC54u);  // "FailureDuration"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83E77Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xBEu);
    enter(c, esp, 0xB66330u, 0x83E793u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0xC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, 0xB67700u, 0x83E7A7u);  // LuaObject_Destruct
    push(c, 0xD0AC48u);  // "FailureName"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83E7BAu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xBFu);
    enter(c, esp, 0xB662B0u, 0x83E7C9u);  // LuaObject_GetString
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
    enter(c, esp, 0x419CC0u, 0x83E806u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83E80Du);  // SizedStoragePool_ReturnBlock
at83E80D:
    eax = 0;
    memory<u32>(edi + 8) = eax;
    memory<u32>(edi + 4) = eax;
    goto at83E858;
at83E817:
    enter(c, esp, 0x419CC0u, 0x83E81Cu);  // SizedStoragePool_GetSingleton
    push(c, 1);
    ecx = ebp + 1;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0x83E829u);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(edi + 4);
    memory<u32>(esp + 0x1C) = eax;
    eax = memory<u32>(edi + 8);
    if (eax == 0) goto at83E84A;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x83E843u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83E84Au);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0xBF7680u, 0x83E871u);  // _memcpy
    esp += 0xCu;
at83E874:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, 0xB67700u, 0x83E885u);  // LuaObject_Destruct
    push(c, 0xD0AC3Cu);  // "FireFailure"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83E898u);  // LuaObject_GetByName
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xC0u);
    enter(c, esp, 0xB662F0u, 0x83E8A9u);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x2C;
    memory<u8>(edi + 0x10) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, 0xB67700u, 0x83E8BDu);  // LuaObject_Destruct
    push(c, 0xD0AC30u);  // "SectionName"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83E8D0u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC1u);
    enter(c, esp, 0xB662B0u, 0x83E8DFu);  // LuaObject_GetString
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
    enter(c, esp, 0x41DD40u, 0x83E907u);  // NativeString_Resize
    if (memory<u32>(esp + 0x24) == 0) goto at83E924;
    edx = memory<u32>(esp + 0x20);
    eax = memory<u32>(esp + 0x24);
    edx += 1;
    push(c, edx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x83E921u);  // _memcpy
    esp += 0xCu;
at83E924:
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC2u);
    memory<u32>(esp + 0x28) = eax;
    if (!zero) goto at83E940;
    memory<u32>(esp + 0x28) = 0xF87540u;
at83E940:
    ebp = 0;
    if (memory<u32>(0xE08138u) == ebp) goto at83E973;
    eax = 0xE08138u;
at83E950:
    edx = memory<u32>(eax);
    ecx = memory<u32>(esp + 0x28);
    enter(c, esp, 0x438E10u, 0x83E95Bu);  // CString_CompareInsensitive
    if (eax == 0) goto at83E976;
    ebp += 1;
    { const u32 left = memory<u32>(ebp * 4 + 0xE08138), right = 0, result = u32(left - right); zero = result == 0; }
    eax = ebp * 4 + 0xE08138;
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
    enter(c, esp, 0x419CC0u, 0x83E99Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83E9A2u);  // SizedStoragePool_ReturnBlock
at83E9A2:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, 0xB67700u, 0x83E9B3u);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBCu);
    enter(c, esp, 0xB67700u, 0x83E9C4u);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x40);
    eax += 1;
    push(c, eax);
    edx = esp + 0x48;
    push(c, edx);
    ecx = esp + 0x4E4;
    memory<u32>(esp + 0x48) = eax;
    enter(c, esp, 0xB67720u, 0x83E9E1u);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBDu);
    enter(c, esp, 0xB65FB0u, 0x83E9F2u);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at83E6E0;
at83E9FA:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xBCu);
    enter(c, esp, 0xB67700u, 0x83EA0Bu);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xBBu);
    enter(c, esp, 0xB67700u, 0x83EA1Cu);  // LuaObject_Destruct
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xBAu);
    enter(c, esp, 0xB67700u, 0x83EA30u);  // LuaObject_Destruct
at83EA30:
    push(c, 0xD0AC1Cu);  // "VizbeomlesDolgok"
    eax = esp + 0x1B0;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83EA49u);  // LuaObject_GetByName
    push(c, 0xD0AC10u);  // "KillDepth"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x1B4;
    memory<u8>(esp + 0xCC4) = u8(0xC3u);
    enter(c, esp, 0xB67800u, 0x83EA67u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC4u);
    enter(c, esp, 0xB66270u, 0x83EA76u);  // LuaObject_GetNumber
    memory<float>(esi + 0x3F4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EA8Du);  // LuaObject_Destruct
    push(c, 0xD0AC00u);  // "PTBoatLeakSize"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83EAA3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC5u);
    enter(c, esp, 0xB66270u, 0x83EAB2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x3F8) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EAC9u);  // LuaObject_Destruct
    push(c, 0xD0ABF4u);  // "SinkEffect"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83EAE2u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC6u);
    enter(c, esp, 0xB662B0u, 0x83EAF1u);  // LuaObject_GetString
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
    enter(c, esp, 0x41DD40u, 0x83EB19u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == 0) goto at83EB33;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x83EB30u);  // _memcpy
    esp += 0xCu;
at83EB33:
    push(c, 1);
    edx = esp + 0x24;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCC0) = u8(0xC7u);
    enter(c, esp, 0x871BA0u, 0x83EB4Au);  // EffectHandle_AcquireByName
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
    enter(c, esp, memory<u32>(0xCE221Cu), 0x83EB72u);
at83EB72:
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = memory<u32>(0xCE2220u);
    if (zero) goto at83EB96;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, ebp, 0x83EB82u);
    if (eax != 0) goto at83EB96;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x83EB8Eu);
    goto at83EB96;
at83EB90:
    ebp = memory<u32>(0xCE2220u);
at83EB96:
    eax = memory<u32>(esp + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC7u);
    if (zero) goto at83EBC2;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x83EBAEu);
    if (eax != 0) goto at83EBBA;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x83EBBAu);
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
    enter(c, esp, 0x419CC0u, 0x83EBE4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83EBEBu);  // SizedStoragePool_ReturnBlock
at83EBEB:
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EBFFu);  // LuaObject_Destruct
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, 0x41DD40u, 0x83EC14u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at83EC32;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD0ABE8u);  // "BurningOil"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x83EC2Fu);  // _memcpy
    esp += 0xCu;
at83EC32:
    push(c, 1);
    edx = esp + 0x24;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCC0) = u8(0xC9u);
    enter(c, esp, 0x871BA0u, 0x83EC49u);  // EffectHandle_AcquireByName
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
    enter(c, esp, memory<u32>(0xCE221Cu), 0x83EC71u);
at83EC71:
    if (edi == 0) goto at83EC87;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, ebp, 0x83EC7Bu);
    if (eax != 0) goto at83EC87;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x83EC87u);
at83EC87:
    eax = memory<u32>(esp + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0xC9u);
    if (zero) goto at83ECB3;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x83EC9Fu);
    if (eax != 0) goto at83ECAB;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x83ECABu);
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
    enter(c, esp, 0x419CC0u, 0x83ECD3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x83ECDAu);  // SizedStoragePool_ReturnBlock
at83ECDA:
    push(c, 0xD0ABCCu);  // "SinkEffectEnnyiMeterenkent"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83ECF0u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3850u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCBu);
    enter(c, esp, 0xB66330u, 0x83ED09u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x734) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83ED20u);  // LuaObject_Destruct
    push(c, 0xD0ABB4u);  // "SinkEffectIlyenGyakran"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83ED36u);  // LuaObject_GetByName
    push(c, 0x3E8u);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xCCu);
    enter(c, esp, 0xB66380u, 0x83ED4Au);  // LuaReference_GetIntegerOrDefault
    ecx = esp + 0x58;
    memory<u32>(esi + 0x738) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83ED61u);  // LuaObject_Destruct
    push(c, 0xD0ABA4u);  // "WaterSectionNum"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83ED7Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE6630u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCDu);
    enter(c, esp, 0xB66330u, 0x83ED93u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x408) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EDADu);  // LuaObject_Destruct
    push(c, 0xD0AB98u);  // "LeakPerHP"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83EDC6u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A2F0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCEu);
    enter(c, esp, 0xB66330u, 0x83EDDFu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x3FC) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EDF9u);  // LuaObject_Destruct
    push(c, 0xD0AB88u);  // "MaxLeakPercent"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83EE12u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A238u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xCFu);
    enter(c, esp, 0xB66330u, 0x83EE2Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x400) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EE45u);  // LuaObject_Destruct
    push(c, 0xD0AB70u);  // "EnnyiVizEsKeszPercent"
    edx = esp + 0x138;
    push(c, edx);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83EE5Eu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE74F8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xD0u);
    enter(c, esp, 0xB66330u, 0x83EE77u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x404) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EE91u);  // LuaObject_Destruct
    push(c, 0xD0AB64u);  // "DologSzorzo"
    eax = esp + 0x174;
    push(c, eax);
    ecx = esp + 0x1B4;
    enter(c, esp, 0xB67800u, 0x83EEAAu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D34u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xD1u);
    enter(c, esp, 0xB66330u, 0x83EEC3u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x40C) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x83EEDDu);  // LuaObject_Destruct
    push(c, 0xD0AB58u);  // "Formacio"
    ecx = esp + 0x228;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83EEF6u);  // LuaObject_GetByName
    push(c, 0xD0AB4Cu);  // "HeadingMul"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0x22C;
    memory<u8>(esp + 0xCC4) = u8(0xD2u);
    enter(c, esp, 0xB67800u, 0x83EF17u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD3u);
    enter(c, esp, 0xB66270u, 0x83EF26u);  // LuaObject_GetNumber
    memory<float>(esi + 0x410) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83EF40u);  // LuaObject_Destruct
    push(c, 0xD0AB3Cu);  // "HeadingPower"
    eax = esp + 0x1C4;
    push(c, eax);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83EF59u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD4u);
    enter(c, esp, 0xB66270u, 0x83EF68u);  // LuaObject_GetNumber
    memory<float>(esi + 0x414) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83EF82u);  // LuaObject_Destruct
    push(c, 0xD0AB30u);  // "ThrustMul"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83EF9Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD5u);
    enter(c, esp, 0xB66270u, 0x83EFAAu);  // LuaObject_GetNumber
    memory<float>(esi + 0x418) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83EFC4u);  // LuaObject_Destruct
    push(c, 0xD0AB1Cu);  // "FollowerSpeedMul"
    edx = esp + 0x1EC;
    push(c, edx);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83EFDDu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD6u);
    enter(c, esp, 0xB66270u, 0x83EFECu);  // LuaObject_GetNumber
    memory<float>(esi + 0x41C) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83F006u);  // LuaObject_Destruct
    push(c, 0xD0AB0Cu);  // "FollowerMaxDist"
    eax = esp + 0x260;
    push(c, eax);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83F01Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD7u);
    enter(c, esp, 0xB66270u, 0x83F02Eu);  // LuaObject_GetNumber
    memory<float>(esi + 0x424) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83F048u);  // LuaObject_Destruct
    push(c, 0xD0AAF8u);  // "FormationShipDist"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83F061u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD8u);
    enter(c, esp, 0xB66270u, 0x83F070u);  // LuaObject_GetNumber
    memory<float>(esi + 0x42C) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83F08Au);  // LuaObject_Destruct
    push(c, 0xD0AAE8u);  // "UpdateInterval"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83F0A3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xD9u);
    enter(c, esp, 0xB66270u, 0x83F0B2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x430) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83F0CCu);  // LuaObject_Destruct
    push(c, 0xD0AAD4u);  // "FormationMaxCount"
    eax = esp + 0x2EC;
    push(c, eax);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83F0E5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDAu);
    enter(c, esp, 0xB66270u, 0x83F0F4u);  // LuaObject_GetNumber
    memory<float>(esi + 0x420) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83F10Eu);  // LuaObject_Destruct
    push(c, 0xD0AABCu);  // "PlayerFollowerMaxDist"
    ecx = esp + 0x2D8;
    push(c, ecx);
    ecx = esp + 0x22C;
    enter(c, esp, 0xB67800u, 0x83F127u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDBu);
    enter(c, esp, 0xB66270u, 0x83F136u);  // LuaObject_GetNumber
    memory<float>(esi + 0x434) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x83F150u);  // LuaObject_Destruct
    push(c, 0xD0AAB0u);  // "ShipCamera"
    edx = esp + 0x350;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83F169u);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    push(c, 0xD0AAA4u);  // "ZoomOffset"
    eax = esp + 0x328;
    push(c, eax);
    ecx = esp + 0x354;
    enter(c, esp, 0xB67800u, 0x83F18Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDDu);
    enter(c, esp, 0xB66270u, 0x83F199u);  // LuaObject_GetNumber
    memory<float>(esi + 0x450) = float(fpu.pop());
    ecx = esp + 0x324;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, 0xB67700u, 0x83F1B3u);  // LuaObject_Destruct
    push(c, 0xD0AA98u);  // "LengthMult"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = esp + 0x354;
    enter(c, esp, 0xB67800u, 0x83F1CCu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xDEu);
    enter(c, esp, 0xB66270u, 0x83F1DBu);  // LuaObject_GetNumber
    memory<float>(esi + 0x454) = float(fpu.pop());
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, 0xB67700u, 0x83F1F5u);  // LuaObject_Destruct
    push(c, 0xCFAEC8u);  // "MinCameraAngle"
    edx = esp + 0x404;
    push(c, edx);
    ecx = esp + 0x354;
    enter(c, esp, 0xB67800u, 0x83F20Eu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD0AA94u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xDFu);
    enter(c, esp, 0xB66330u, 0x83F227u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x458) = float(fpu.pop());
    ecx = esp + 0x400;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, 0xB67700u, 0x83F241u);  // LuaObject_Destruct
    push(c, 0xCFAEB8u);  // "MaxCameraAngle"
    eax = esp + 0x3DC;
    push(c, eax);
    ecx = esp + 0x354;
    enter(c, esp, 0xB67800u, 0x83F25Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFAEB4u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xE0u);
    enter(c, esp, 0xB66330u, 0x83F273u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x45C) = float(fpu.pop());
    ecx = esp + 0x3D8;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, 0xB67700u, 0x83F28Du);  // LuaObject_Destruct
    push(c, 0xD0AA84u);  // "FollowCamDelay"
    ecx = esp + 0x3B4;
    push(c, ecx);
    ecx = esp + 0x354;
    enter(c, esp, 0xB67800u, 0x83F2A6u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xE1u);
    enter(c, esp, 0xB66330u, 0x83F2BFu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x460) = float(fpu.pop());
    ecx = esp + 0x3B0;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, 0xB67700u, 0x83F2D9u);  // LuaObject_Destruct
    push(c, 0xD0AA7Cu);  // "Repair"
    edx = esp + 0x23C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83F2F2u);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    push(c, 0xD0AA6Cu);  // "RepairTeamCount"
    eax = esp + 0x38C;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F313u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE3u);
    enter(c, esp, 0xB66270u, 0x83F322u);  // LuaObject_GetNumber
    memory<float>(esi + 0x46C) = float(fpu.pop());
    ecx = esp + 0x388;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, 0xB67700u, 0x83F33Cu);  // LuaObject_Destruct
    push(c, 0xD0AA5Cu);  // "RepairTeamBonus"
    ecx = esp + 0x440;
    push(c, ecx);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F355u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE4u);
    enter(c, esp, 0xB66270u, 0x83F364u);  // LuaObject_GetNumber
    memory<float>(esi + 0x470) = float(fpu.pop());
    ecx = esp + 0x43C;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, 0xB67700u, 0x83F37Eu);  // LuaObject_Destruct
    push(c, 0xD0AA48u);  // "RepairTeamPenalty"
    edx = esp + 0x558;
    push(c, edx);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F397u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE5u);
    enter(c, esp, 0xB66270u, 0x83F3A6u);  // LuaObject_GetNumber
    memory<float>(esi + 0x474) = float(fpu.pop());
    ecx = esp + 0x554;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, 0xB67700u, 0x83F3C0u);  // LuaObject_Destruct
    push(c, 0xD0AA30u);  // "RepairScriptInterval"
    eax = esp + 0x544;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F3D9u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE6u);
    enter(c, esp, 0xB66270u, 0x83F3E8u);  // LuaObject_GetNumber
    memory<float>(esi + 0x464) = float(fpu.pop());
    ecx = esp + 0x540;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, 0xB67700u, 0x83F402u);  // LuaObject_Destruct
    push(c, 0xD0AA20u);  // "RepairStepValue"
    ecx = esp + 0x5BC;
    push(c, ecx);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F41Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE7u);
    enter(c, esp, 0xB66270u, 0x83F42Au);  // LuaObject_GetNumber
    memory<float>(esi + 0x468) = float(fpu.pop());
    ecx = esp + 0x5B8;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, 0xB67700u, 0x83F444u);  // LuaObject_Destruct
    push(c, 0xD0AA04u);  // "RepairUnderwaterModifier"
    edx = esp + 0x634;
    push(c, edx);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F45Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xE8u);
    enter(c, esp, 0xB66270u, 0x83F46Cu);  // LuaObject_GetNumber
    memory<float>(esi + 0x478) = float(fpu.pop());
    ecx = esp + 0x630;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, 0xB67700u, 0x83F486u);  // LuaObject_Destruct
    push(c, 0xD0A9E8u);  // "RepairCrewLevelMultipliers"
    eax = esp + 0x65C;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F49Fu);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    eax = 0;
    edi = esi + 0x47C;
at83F4B0:
    ebp = eax + 1;
    push(c, ebp);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x660;
    enter(c, esp, 0xB67720u, 0x83F4C5u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEAu);
    enter(c, esp, 0xB66270u, 0x83F4D4u);  // LuaObject_GetNumber
    memory<float>(edi) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, 0xB67700u, 0x83F4E7u);  // LuaObject_Destruct
    eax = ebp;
    edi += 4;
    if (s32(eax) < 6) goto at83F4B0;
    push(c, 0xD0A9D0u);  // "RepairZoneMultiplier"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F507u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEBu);
    enter(c, esp, 0xB66270u, 0x83F516u);  // LuaObject_GetNumber
    memory<float>(esi + 0x494) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, 0xB67700u, 0x83F52Du);  // LuaObject_Destruct
    push(c, 0xD0A9BCu);  // "TorpedoRestockTime"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x240;
    enter(c, esp, 0xB67800u, 0x83F543u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xECu);
    enter(c, esp, 0xB66270u, 0x83F552u);  // LuaObject_GetNumber
    memory<float>(esi + 0x498) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, 0xB67700u, 0x83F569u);  // LuaObject_Destruct
    push(c, 0xCEB7B0u);  // "Submarine"
    ecx = esp + 0x19C;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83F582u);  // LuaObject_GetByName
    push(c, 0xD0A9A4u);  // "SubmarineTorpedoRange"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x1A0;
    memory<u8>(esp + 0xCC4) = u8(0xEDu);
    enter(c, esp, 0xB67800u, 0x83F5A3u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEEu);
    enter(c, esp, 0xB66270u, 0x83F5B2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4A8) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, 0xB67700u, 0x83F5CCu);  // LuaObject_Destruct
    push(c, 0xD0A98Cu);  // "SubmarinePeriscopeLevel"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F5E5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xEFu);
    enter(c, esp, 0xB66270u, 0x83F5F4u);  // LuaObject_GetNumber
    memory<float>(esi + 0x49C) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, 0xB67700u, 0x83F60Eu);  // LuaObject_Destruct
    push(c, 0xD0A974u);  // "SubmarineMediumLevel"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F627u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF0u);
    enter(c, esp, 0xB66270u, 0x83F636u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4A0) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, 0xB67700u, 0x83F650u);  // LuaObject_Destruct
    push(c, 0xD0A960u);  // "SubmarineDeepLevel"
    edx = esp + 0x138;
    push(c, edx);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F669u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF1u);
    enter(c, esp, 0xB66270u, 0x83F678u);  // LuaObject_GetNumber
    ecx = esp + 0x134;
    memory<float>(esi + 0x4A4) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, 0xB67700u, 0x83F692u);  // LuaObject_Destruct
    push(c, 0xD0A954u);  // "SubAttack"
    eax = esp + 0x3C8;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83F6ABu);  // LuaObject_GetByName
    push(c, 0xD0A944u);  // "MaxTorpedoRange"
    ecx = esp + 0x174;
    push(c, ecx);
    ecx = esp + 0x3CC;
    memory<u8>(esp + 0xCC4) = u8(0xF2u);
    enter(c, esp, 0xB67800u, 0x83F6CCu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF3u);
    enter(c, esp, 0xB66270u, 0x83F6DBu);  // LuaObject_GetNumber
    memory<float>(esi + 0x4C8) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F6F5u);  // LuaObject_Destruct
    push(c, 0xD0A934u);  // "TooCloseDist"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0x3CC;
    enter(c, esp, 0xB67800u, 0x83F70Eu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF4u);
    enter(c, esp, 0xB66270u, 0x83F71Du);  // LuaObject_GetNumber
    memory<float>(esi + 0x4CC) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F737u);  // LuaObject_Destruct
    push(c, 0xD0A924u);  // "FarEnoughDist"
    eax = esp + 0x1C4;
    push(c, eax);
    ecx = esp + 0x3CC;
    enter(c, esp, 0xB67800u, 0x83F750u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF5u);
    enter(c, esp, 0xB66270u, 0x83F75Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x4D0) = float(fpu.pop());
    ecx = esp + 0x1C0;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F779u);  // LuaObject_Destruct
    push(c, 0xD0A910u);  // "SubmarineLostTime"
    ecx = esp + 0x1D8;
    push(c, ecx);
    ecx = esp + 0x3CC;
    enter(c, esp, 0xB67800u, 0x83F792u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF6u);
    enter(c, esp, 0xB66270u, 0x83F7A1u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4D4) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F7BBu);  // LuaObject_Destruct
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x1 = x0;
    x1.f[0] -= memory<float>(esi + 0x49C);
    memory<u32>(0xE0B57Cu) = x1.u[0];
    x1 = x0;
    x1.f[0] -= memory<float>(esi + 0x4A0);
    push(c, 0xD0A8F8u);  // "SubmarineDepthDamage"
    edx = esp + 0x1EC;
    memory<u32>(0xE0B580u) = x1.u[0];
    x0.f[0] -= memory<float>(esi + 0x4A4);
    push(c, edx);
    ecx = esp + 0x1A0;
    memory<u32>(0xE0B584u) = x0.u[0];
    enter(c, esp, 0xB67800u, 0x83F812u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF7u);
    enter(c, esp, 0xB66270u, 0x83F821u);  // LuaObject_GetNumber
    ecx = esp + 0x1E8;
    memory<float>(esi + 0x4AC) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F83Bu);  // LuaObject_Destruct
    push(c, 0xD0A8E0u);  // "SubmarineDamageDepth"
    eax = esp + 0x260;
    push(c, eax);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F854u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF8u);
    enter(c, esp, 0xB66270u, 0x83F863u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4B0) = float(fpu.pop());
    ecx = esp + 0x25C;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F87Du);  // LuaObject_Destruct
    push(c, 0xD0A8C8u);  // "SubmarineDepthSpeedMul"
    ecx = esp + 0x274;
    push(c, ecx);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F896u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xF9u);
    enter(c, esp, 0xB66270u, 0x83F8A5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4B4) = float(fpu.pop());
    ecx = esp + 0x270;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F8BFu);  // LuaObject_Destruct
    push(c, 0xD0A8ACu);  // "SubmarineAirWarningLimit"
    edx = esp + 0x29C;
    push(c, edx);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F8D8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFAu);
    enter(c, esp, 0xB66270u, 0x83F8E7u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4B8) = float(fpu.pop());
    ecx = esp + 0x298;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F901u);  // LuaObject_Destruct
    push(c, 0xD0A894u);  // "SubmarineAirNeedLimit"
    eax = esp + 0x2EC;
    push(c, eax);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F91Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFBu);
    enter(c, esp, 0xB66270u, 0x83F929u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4BC) = float(fpu.pop());
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F943u);  // LuaObject_Destruct
    push(c, 0xD0A87Cu);  // "SubmarineAirEnoughLimit"
    ecx = esp + 0x2D8;
    push(c, ecx);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F95Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFCu);
    enter(c, esp, 0xB66270u, 0x83F96Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x4C0) = float(fpu.pop());
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F985u);  // LuaObject_Destruct
    push(c, 0xD0A868u);  // "PeriscopeRepairTime"
    edx = esp + 0x328;
    push(c, edx);
    ecx = esp + 0x1A0;
    enter(c, esp, 0xB67800u, 0x83F99Eu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xFDu);
    enter(c, esp, 0xB66330u, 0x83F9B7u);  // LuaReference_GetFloatOrDefault
    ecx = esp + 0x324;
    memory<float>(esi + 0x4C4) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x83F9D1u);  // LuaObject_Destruct
    push(c, 0xD0A85Cu);  // "TorpedoHit"
    eax = esp + 0x42C;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83F9EAu);  // LuaObject_GetByName
    push(c, 0xCFF25Cu);  // "LifeTime"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = esp + 0x430;
    edi = 0xFEu;
    memory<u8>(esp + 0xCC4) = u8(0xFEu);
    enter(c, esp, 0xB67800u, 0x83FA10u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xFFu);
    enter(c, esp, 0xB66270u, 0x83FA1Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x5AC) = float(fpu.pop());
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0xCBC) = u8(0xFEu);
    enter(c, esp, 0xB67700u, 0x83FA39u);  // LuaObject_Destruct
    push(c, 0xD0A850u);  // "Upthrust"
    edx = esp + 0x404;
    push(c, edx);
    ecx = esp + 0x430;
    enter(c, esp, 0xB67800u, 0x83FA52u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0xCBC) = 0x100u;
    enter(c, esp, 0xB66270u, 0x83FA64u);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B0) = float(fpu.pop());
    ecx = esp + 0x400;
    memory<u32>(esp + 0xCBC) = edi;
    enter(c, esp, 0xB67700u, 0x83FA7Du);  // LuaObject_Destruct
    push(c, 0xD0A848u);  // "UpDist"
    eax = esp + 0x3DC;
    push(c, eax);
    ecx = esp + 0x430;
    enter(c, esp, 0xB67800u, 0x83FA96u);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0xCBC) = 0x101u;
    enter(c, esp, 0xB66270u, 0x83FAA8u);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B4) = float(fpu.pop());
    ecx = esp + 0x3D8;
    memory<u32>(esp + 0xCBC) = edi;
    enter(c, esp, 0xB67700u, 0x83FAC1u);  // LuaObject_Destruct
    push(c, 0xD0A83Cu);  // "MassRatio"
    ecx = esp + 0x3B4;
    push(c, ecx);
    ecx = esp + 0x430;
    enter(c, esp, 0xB67800u, 0x83FADAu);  // LuaObject_GetByName
    ecx = eax;
    memory<u32>(esp + 0xCBC) = 0x102u;
    enter(c, esp, 0xB66270u, 0x83FAECu);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B8) = float(fpu.pop());
    ecx = esp + 0x3B0;
    memory<u32>(esp + 0xCBC) = edi;
    enter(c, esp, 0xB67700u, 0x83FB05u);  // LuaObject_Destruct
    push(c, 0xCEB7FCu);  // "MotherShip"
    edx = esp + 0x60C;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83FB1Eu);  // LuaObject_GetByName
    push(c, 0xD0A82Cu);  // "ElevatorSpeed"
    eax = esp + 0x38C;
    push(c, eax);
    ecx = esp + 0x610;
    memory<u32>(esp + 0xCC4) = 0x103u;
    enter(c, esp, 0xB67800u, 0x83FB42u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(4);
    enter(c, esp, 0xB66270u, 0x83FB51u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4D8) = float(fpu.pop());
    ecx = esp + 0x388;
    memory<u8>(esp + 0xCBC) = u8(3);
    enter(c, esp, 0xB67700u, 0x83FB6Bu);  // LuaObject_Destruct
    push(c, 0xD0A81Cu);  // "ElevatorDepth"
    ecx = esp + 0x440;
    push(c, ecx);
    ecx = esp + 0x610;
    enter(c, esp, 0xB67800u, 0x83FB84u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(5);
    enter(c, esp, 0xB66270u, 0x83FB93u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4DC) = float(fpu.pop());
    ecx = esp + 0x43C;
    memory<u8>(esp + 0xCBC) = u8(3);
    enter(c, esp, 0xB67700u, 0x83FBADu);  // LuaObject_Destruct
    push(c, 0xD0A810u);  // "DOFParams"
    edx = esp + 0x2C4;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83FBC6u);  // LuaObject_GetByName
    ecx = esp + 0x2C0;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB661B0u, 0x83FBDAu);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at83FD3E;
    push(c, 0xD08F5Cu);  // "Dist"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x2C8;
    enter(c, esp, 0xB67800u, 0x83FBF8u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(7);
    enter(c, esp, 0xB66330u, 0x83FC0Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x598) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83FC24u);  // LuaObject_Destruct
    push(c, 0xD0A808u);  // "Range1"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x2C8;
    enter(c, esp, 0xB67800u, 0x83FC3Au);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(8);
    enter(c, esp, 0xB66330u, 0x83FC4Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x59C) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83FC66u);  // LuaObject_Destruct
    push(c, 0xD0A800u);  // "Range2"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x2C8;
    enter(c, esp, 0xB67800u, 0x83FC7Fu);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(9);
    enter(c, esp, 0xB66330u, 0x83FC94u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5A0) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83FCAEu);  // LuaObject_Destruct
    push(c, 0xD0A7F4u);  // "MinAmount"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x2C8;
    enter(c, esp, 0xB67800u, 0x83FCC7u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xAu);
    enter(c, esp, 0xB66330u, 0x83FCDCu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5A4) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83FCF6u);  // LuaObject_Destruct
    push(c, 0xD0A7E8u);  // "MaxAmount"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x2C8;
    enter(c, esp, 0xB67800u, 0x83FD0Fu);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xBu);
    enter(c, esp, 0xB66330u, 0x83FD24u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5A8) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x83FD3Eu);  // LuaObject_Destruct
at83FD3E:
    push(c, 0xD0A7E0u);  // "Physics"
    edx = esp + 0x200;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x83FD57u);  // LuaObject_GetByName
    ecx = esp + 0x1FC;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, 0xB65FB0u, 0x83FD6Bu);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at8403EB;
    push(c, 0xD0A7D4u);  // "WreckChance"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FD89u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xDu);
    enter(c, esp, 0xB66330u, 0x83FD9Eu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x65C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, 0xB67700u, 0x83FDB5u);  // LuaObject_Destruct
    push(c, 0xD0A7C0u);  // "TBoatNyomatekSzorzo"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FDCBu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE77FCu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xEu);
    enter(c, esp, 0xB66330u, 0x83FDE4u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x588) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, 0xB67700u, 0x83FDFBu);  // LuaObject_Destruct
    push(c, 0xD0A7ACu);  // "TBoatMotorMaxSzog"
    edx = esp + 0xA4;
    push(c, edx);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FE14u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE6630u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xFu);
    enter(c, esp, 0xB66330u, 0x83FE2Du);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D28u));
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCE3D20u));
    memory<float>(esi + 0x58C) = float(fpu.pop());
    enter(c, esp, 0xB67700u, 0x83FE53u);  // LuaObject_Destruct
    push(c, 0xD0A79Cu);  // "TorpedoForce"
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FE6Cu);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x10u);
    enter(c, esp, 0xB66330u, 0x83FE81u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x590) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, 0xB67700u, 0x83FE9Bu);  // LuaObject_Destruct
    push(c, 0xD0A788u);  // "TorpedoForcePower"
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FEB4u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x11u);
    enter(c, esp, 0xB66330u, 0x83FECDu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x594) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    ecx = esp + 0x104;
    enter(c, esp, 0xB67700u, 0x83FEE7u);  // LuaObject_Destruct
    ebp = 0;
at83FEE9:
    ecx = esp + 0x44;
    enter(c, esp, 0xB65F50u, 0x83FEF2u);  // LuaObject_Construct
    eax = ebp;
    { const u32 left = eax, right = 0, result = u32(left - right); eax = result; zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    if (zero) goto at83FF6B;
    eax -= 1;
    if (eax == 0) goto at83FF3D;
    eax -= 1;
    if (eax != 0) goto at83FFAA;
    push(c, 0xCEB7B0u);  // "Submarine"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FF25u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x15u);
    enter(c, esp, 0xB67690u, 0x83FF37u);  // LuaObject_Assign
    ecx = esp + 0x2C;
    goto at83FF9D;
at83FF3D:
    push(c, 0xD0A780u);  // "TBoat"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FF53u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x14u);
    enter(c, esp, 0xB67690u, 0x83FF65u);  // LuaObject_Assign
    ecx = esp + 0x58;
    goto at83FF9D;
at83FF6B:
    push(c, 0xCEB79Cu);  // "Ship"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x204;
    enter(c, esp, 0xB67800u, 0x83FF84u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x13u);
    enter(c, esp, 0xB67690u, 0x83FF96u);  // LuaObject_Assign
    ecx = esp + 0xA0;
at83FF9D:
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x83FFAAu);  // LuaObject_Destruct
at83FFAA:
    push(c, 0xD0A764u);  // "KozegellenallasiEgyutthatoL"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x83FFBDu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF01F4u));
    ecx = ebp * 8;
    ecx -= ebp;
    push(c, ecx);
    edi = esi + ecx * 8;
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x16u);
    enter(c, esp, 0xB66330u, 0x83FFE2u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4E0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x83FFF9u);  // LuaObject_Destruct
    push(c, 0xD0A748u);  // "KozegellenallasiEgyutthatoN"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84000Cu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A238u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x17u);
    enter(c, esp, 0xB66330u, 0x840025u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4E4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x84003Cu);  // LuaObject_Destruct
    push(c, 0xD0A728u);  // "KozegellenallasiEgyutthatoLFel"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84004Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF01F4u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x18u);
    enter(c, esp, 0xB66330u, 0x840068u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4E8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x84007Fu);  // LuaObject_Destruct
    push(c, 0xD0A708u);  // "KozegellenallasiEgyutthatoNFel"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840092u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A238u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x19u);
    enter(c, esp, 0xB66330u, 0x8400ABu);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4EC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x8400C2u);  // LuaObject_Destruct
    push(c, 0xD0A6E4u);  // "KozegellenallasiEgyutthatoLOldalra"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8400D5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF01F4u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Au);
    enter(c, esp, 0xB66330u, 0x8400EEu);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4F0) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67700u, 0x840105u);  // LuaObject_Destruct
    push(c, 0xD0A6C0u);  // "KozegellenallasiEgyutthatoNOldalra"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840118u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A238u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Bu);
    enter(c, esp, 0xB66330u, 0x840131u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4F4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x840148u);  // LuaObject_Destruct
    push(c, 0xD0A69Cu);  // "KozegellenallasiEgyutthatoLElore"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84015Bu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF01F4u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Cu);
    enter(c, esp, 0xB66330u, 0x840174u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4F8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x84018Bu);  // LuaObject_Destruct
    push(c, 0xD0A678u);  // "KozegellenallasiEgyutthatoNElore"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84019Eu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A238u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x1Du);
    enter(c, esp, 0xB66330u, 0x8401B7u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x4FC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x8401CEu);  // LuaObject_Destruct
    push(c, 0xD0A668u);  // "NyomatekSzorzo"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8401E1u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x1Eu);
    enter(c, esp, 0xB67720u, 0x8401F7u);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x1Fu);
    enter(c, esp, 0xB66330u, 0x84020Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x500) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x1Eu);
    enter(c, esp, 0xB67700u, 0x840223u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x840234u);  // LuaObject_Destruct
    push(c, 0xD0A668u);  // "NyomatekSzorzo"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840247u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x20u);
    enter(c, esp, 0xB67720u, 0x84025Du);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x21u);
    enter(c, esp, 0xB66330u, 0x840272u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x504) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x20u);
    enter(c, esp, 0xB67700u, 0x840289u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x84029Au);  // LuaObject_Destruct
    push(c, 0xD0A668u);  // "NyomatekSzorzo"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8402ADu);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x22u);
    enter(c, esp, 0xB67720u, 0x8402C3u);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x23u);
    enter(c, esp, 0xB66330u, 0x8402D8u);  // LuaReference_GetFloatOrDefault
    eax = ebp + 0x17;
    edx = eax * 8;
    edx -= eax;
    ecx = esp + 0x2C;
    memory<float>(esi + edx * 8) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, 0xB67700u, 0x8402F8u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x840309u);  // LuaObject_Destruct
    push(c, 0xD0A660u);  // "Kitevo"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84031Cu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x24u);
    enter(c, esp, 0xB66330u, 0x840335u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x50C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x84034Cu);  // LuaObject_Destruct
    push(c, 0xD0A654u);  // "Gravitacio"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84035Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x25u);
    enter(c, esp, 0xB66330u, 0x840378u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x510) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67700u, 0x84038Fu);  // LuaObject_Destruct
    push(c, 0xD0A648u);  // "Friction"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8403A2u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x26u);
    enter(c, esp, 0xB66330u, 0x8403B7u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x514) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x12u);
    enter(c, esp, 0xB67700u, 0x8403CEu);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, 0xB67700u, 0x8403DFu);  // LuaObject_Destruct
    ebp += 1;
    if (s32(ebp) < 3) goto at83FEE9;
at8403EB:
    push(c, 0xD0A640u);  // "Sounds"
    eax = esp + 0x214;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x840404u);  // LuaObject_GetByName
    ecx = esp + 0x210;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB65FB0u, 0x840418u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at8408B0;
    ebp = 0;
at840422:
    ecx = esp + 0x44;
    enter(c, esp, 0xB65F50u, 0x84042Bu);  // LuaObject_Construct
    { const u32 left = ebp, right = 3, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    if (!carry && !zero) goto at840515;
    switch (ebp) {
    case 0: goto at840443;
    case 1: goto at840474;
    case 2: goto at8404A2;
    case 3: goto at8404D6;
    default: x32::trap(c, 0x84043Cu); return;
    }
at840443:
    push(c, 0xCEB79Cu);  // "Ship"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x840459u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x29u);
    enter(c, esp, 0xB67690u, 0x84046Bu);  // LuaObject_Assign
    ecx = esp + 0x2C;
    goto at840508;
at840474:
    push(c, 0xD0A780u);  // "TBoat"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x84048Au);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x2Au);
    enter(c, esp, 0xB67690u, 0x84049Cu);  // LuaObject_Assign
    ecx = esp + 0x58;
    goto at840508;
at8404A2:
    push(c, 0xCEB7B0u);  // "Submarine"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x8404BBu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x2Bu);
    enter(c, esp, 0xB67690u, 0x8404CDu);  // LuaObject_Assign
    ecx = esp + 0xA0;
    goto at840508;
at8404D6:
    push(c, 0xD0A638u);  // "Plane"
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x8404EFu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0xCC0) = u8(0x2Cu);
    enter(c, esp, 0xB67690u, 0x840501u);  // LuaObject_Assign
    ecx = esp + 0xF0;
at840508:
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x840515u);  // LuaObject_Destruct
at840515:
    push(c, 0xD0A624u);  // "EngineSoundFreqHigh"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840528u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    ecx = ebp + ebp * 8;
    push(c, ecx);
    edi = esi + ecx * 4;
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x2Du);
    enter(c, esp, 0xB66330u, 0x840548u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5C0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x84055Fu);  // LuaObject_Destruct
    push(c, 0xD0A610u);  // "EngineSoundFreqLow"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840572u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x2Eu);
    enter(c, esp, 0xB66330u, 0x84058Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5BC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x8405A2u);  // LuaObject_Destruct
    push(c, 0xD0A5F8u);  // "EngineSoundSmoothRate"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8405B5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE54A0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x2Fu);
    enter(c, esp, 0xB66330u, 0x8405CEu);  // LuaReference_GetFloatOrDefault
    ecx = ebp + ebp * 8 + 0x171;
    memory<float>(esi + ecx * 4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x8405E9u);  // LuaObject_Destruct
    push(c, 0xD0A5E0u);  // "EngineSoundFreqLimit"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8405FCu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE54A0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x30u);
    enter(c, esp, 0xB66330u, 0x840615u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5C8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x84062Cu);  // LuaObject_Destruct
    push(c, 0xD0A5D0u);  // "VolumeFadeRate"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84063Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A2F0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x31u);
    enter(c, esp, 0xB66330u, 0x840658u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5CC) = float(fpu.pop());
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67700u, 0x84066Fu);  // LuaObject_Destruct
    push(c, 0xD0A5BCu);  // "HajoCsavarFreqLow"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840682u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x32u);
    enter(c, esp, 0xB66330u, 0x84069Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5D8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x8406B2u);  // LuaObject_Destruct
    push(c, 0xD0A5A8u);  // "HajoCsavarFreqHigh"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8406C5u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x33u);
    enter(c, esp, 0xB66330u, 0x8406DAu);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5DC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x8406F1u);  // LuaObject_Destruct
    push(c, 0xD0A594u);  // "OrrHullamFreqHigh"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840704u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x34u);
    enter(c, esp, 0xB66330u, 0x840719u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5D4) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x840730u);  // LuaObject_Destruct
    push(c, 0xD0A580u);  // "OrrHullamFreqLow"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x840743u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x35u);
    enter(c, esp, 0xB66330u, 0x84075Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(edi + 0x5D0) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x28u);
    enter(c, esp, 0xB67700u, 0x840773u);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x840784u);  // LuaObject_Destruct
    ebp += 1;
    if (s32(ebp) < 4) goto at840422;
    push(c, 0xD0A564u);  // "ShipDeadMeatSoundTimeMin"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x8407A6u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3854u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x36u);
    enter(c, esp, 0xB66330u, 0x8407BFu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x64C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x8407D6u);  // LuaObject_Destruct
    push(c, 0xD0A548u);  // "ShipDeadMeatSoundTimeMax"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x8407ECu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE6630u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x37u);
    enter(c, esp, 0xB66330u, 0x840805u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x650) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x84081Cu);  // LuaObject_Destruct
    push(c, 0xD0A534u);  // "PlaneDeadMeatFreq0"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x840835u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7818u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x38u);
    enter(c, esp, 0xB66330u, 0x84084Eu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x654) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x840868u);  // LuaObject_Destruct
    push(c, 0xD0A51Cu);  // "PlaneDeadMeatFreq1000"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x218;
    enter(c, esp, 0xB67800u, 0x840881u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x39u);
    enter(c, esp, 0xB66330u, 0x840896u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x658) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x8408B0u);  // LuaObject_Destruct
at8408B0:
    push(c, 0xD09B78u);  // "Flag"
    eax = esp + 0x14C;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x8408C9u);  // LuaObject_GetByName
    ecx = esp + 0x148;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, 0xB65FB0u, 0x8408DDu);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at840D30;
    push(c, 0xD0A510u);  // "NeedFlag"
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x150;
    memory<u8>(esi + 0x688) = u8(u8(eax));
    enter(c, esp, 0xB67800u, 0x840901u);  // LuaObject_GetByName
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB66000u, 0x840912u);  // LuaObject_IsBoolean
    if (u8(eax) == 0) goto at840925;
    ecx = esp + 0x44;
    enter(c, esp, 0xB66250u, 0x84091Fu);  // LuaObject_GetBoolean
    memory<u8>(esi + 0x688) = u8(u8(eax));
at840925:
    push(c, 0xD0A500u);  // "WindPowerMin"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x84093Bu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Cu);
    enter(c, esp, 0xB66270u, 0x84094Au);  // LuaObject_GetNumber
    memory<float>(esi + 0x68C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840961u);  // LuaObject_Destruct
    push(c, 0xD0A4F0u);  // "WindPowerMax"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840977u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, 0xB66270u, 0x840986u);  // LuaObject_GetNumber
    memory<float>(esi + 0x690) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x84099Du);  // LuaObject_Destruct
    push(c, 0xD0A4E0u);  // "WindPowerChange"
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x8409B6u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Eu);
    enter(c, esp, 0xB66270u, 0x8409C5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x694) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x8409DFu);  // LuaObject_Destruct
    push(c, 0xD0A4D4u);  // "WindDirMin"
    edx = esp + 0xF4;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x8409F8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Fu);
    enter(c, esp, 0xB66270u, 0x840A07u);  // LuaObject_GetNumber
    memory<float>(esi + 0x69C) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840A21u);  // LuaObject_Destruct
    push(c, 0xD0A4C8u);  // "WindDirMax"
    eax = esp + 0x108;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840A3Au);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x40u);
    enter(c, esp, 0xB66270u, 0x840A49u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6A0) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840A63u);  // LuaObject_Destruct
    push(c, 0xD0A4B8u);  // "WindDirChange"
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840A7Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, 0xB66270u, 0x840A8Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x698) = float(fpu.pop());
    ecx = esp + 0x134;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840AA5u);  // LuaObject_Destruct
    push(c, 0xD0A4B0u);  // "DtMul"
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840ABEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x42u);
    enter(c, esp, 0xB66270u, 0x840ACDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6AC) = float(fpu.pop());
    ecx = esp + 0x170;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840AE7u);  // LuaObject_Destruct
    push(c, 0xD0A4A8u);  // "DtStep"
    eax = esp + 0x160;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840B00u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x43u);
    enter(c, esp, 0xB66270u, 0x840B0Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6B0) = float(fpu.pop());
    ecx = esp + 0x15C;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840B29u);  // LuaObject_Destruct
    push(c, 0xD0A498u);  // "NumIteration"
    ecx = esp + 0x1C4;
    push(c, ecx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840B42u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, 0xB66270u, 0x840B51u);  // LuaObject_GetNumber
    eax = truncated(fpu.pop());  // to a whole number
    ecx = esp + 0x1C0;
    memory<u32>(esi + 0x6B4) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840B70u);  // LuaObject_Destruct
    push(c, 0xD0A490u);  // "Drag"
    edx = esp + 0x1D8;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840B89u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x45u);
    enter(c, esp, 0xB66270u, 0x840B98u);  // LuaObject_GetNumber
    memory<float>(esi + 0x6A8) = float(fpu.pop());
    ecx = esp + 0x1D4;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840BB2u);  // LuaObject_Destruct
    push(c, 0xD0A488u);  // "Gravity"
    eax = esp + 0x1EC;
    push(c, eax);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0x840BCBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x46u);
    enter(c, esp, 0xB66270u, 0x840BDAu);  // LuaObject_GetNumber
    memory<float>(esi + 0x6A4) = float(fpu.pop());
    ecx = esp + 0x1E8;
    memory<u8>(esp + 0xCBC) = u8(0x3Bu);
    enter(c, esp, 0xB67700u, 0x840BF4u);  // LuaObject_Destruct
    ebp = esi + 0x6B8;
    push(c, 0);
    ecx = ebp;
    enter(c, esp, 0x41F370u, 0x840C03u);  // CountedPtrArray_Resize
    memory<u32>(esp + 0x28) = 0;
at840C0B:
    ecx = memory<u32>(esp + 0x28);
    edi = memory<u32>(ecx + 0xE0B558);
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
    enter(c, esp, 0x41DD40u, 0x840C3Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == 0) goto at840C55;
    edx = memory<u32>(esp + 0x20);
    edx += 1;
    push(c, edx);
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x840C52u);  // _memcpy
    esp += 0xCu;
at840C55:
    ecx = memory<u32>(0xF8D394u);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x64);
    push(c, 0);
    edx = esp + 0x24;
    push(c, edx);
    memory<u8>(esp + 0xCC4) = u8(0x47u);
    enter(c, esp, eax, 0x840C71u);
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
    enter(c, esp, 0x41E490u, 0x840C9Bu);  // CountedPtrArray_Reserve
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
    enter(c, esp, memory<u32>(0xCE221Cu), 0x840CBEu);
at840CBE:
    memory<u32>(ebp + 4) += 1;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x47u);
    if (zero) goto at840CE4;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(0xCE2220u), 0x840CD8u);
    if (eax != 0) goto at840CE4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x840CE4u);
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
    enter(c, esp, 0x419CC0u, 0x840D04u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x840D0Bu);  // SizedStoragePool_ReturnBlock
at840D0B:
    eax = memory<u32>(esp + 0x28);
    eax += 4;
    { const u32 left = eax, right = 0x1Cu, result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x28) = eax;
    if (carry) goto at840C0B;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, 0xB67700u, 0x840D30u);  // LuaObject_Destruct
at840D30:
    ebp = memory<u32>(esi + 0x668);
    { const u32 left = memory<u32>(esi + 0x664), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0x660;
    if (carry || zero) goto at840D49;
    enter(c, esp, 0xBF6713u, 0x840D49u);  // LIBCRT_unmatched_00bf6713
at840D49:
    eax = memory<u32>(edi + 4);
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x1C) = eax;
    if (carry || zero) goto at840D5E;
    enter(c, esp, 0xBF6713u, 0x840D5Au);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x1C);
at840D5E:
    push(c, ebp);
    push(c, edi);
    push(c, eax);
    push(c, edi);
    ecx = esp + 0x128;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x838E40u, 0x840D71u);
    eax = memory<u32>(esi + 0x678);
    { const u32 left = memory<u32>(esi + 0x674), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi + 0x670;
    memory<u32>(esp + 0x1C) = eax;
    if (carry || zero) goto at840D8E;
    enter(c, esp, 0xBF6713u, 0x840D8Eu);  // LIBCRT_unmatched_00bf6713
at840D8E:
    eax = memory<u32>(ebp + 4);
    { const u32 left = eax, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x88) = eax;
    if (carry || zero) goto at840DA2;
    enter(c, esp, 0xBF6713u, 0x840DA2u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, 0x488BF0u, 0x840DC0u);  // STL_inst_00488bf0
    push(c, 0xD0A454u);
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x840DCEu);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Au);
    enter(c, esp, 0x4C1400u, 0x840DDBu);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xB80D70u, 0x840DE7u);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x83A910u, 0x840DF7u);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at840E1E;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x840E17u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x840E1Eu);  // SizedStoragePool_ReturnBlock
at840E1E:
    { const u32 bits = memory<u32>(0xCE7638u); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, 0x45AFD0u, 0x840E38u);
    push(c, 0xD0A42Cu);
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x840E46u);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Bu);
    enter(c, esp, 0x4C1400u, 0x840E53u);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xB80D70u, 0x840E5Fu);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x83A910u, 0x840E6Fu);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at840E96;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x840E8Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x840E96u);  // SizedStoragePool_ReturnBlock
at840E96:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at840EAB;
    enter(c, esp, 0xBF6713u, 0x840EA7u);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840EAB:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at840EBF;
    if (ecx >= memory<u32>(ebp + 4)) goto at840EC8;
at840EBF:
    enter(c, esp, 0xBF6713u, 0x840EC4u);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840EC8:
    eax += 0xFFFFFFFCu;
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at840EDE;
    enter(c, esp, 0xBF6713u, 0x840EDEu);  // LIBCRT_unmatched_00bf6713
at840EDE:
    ecx = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(ecx));
    edx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD04690u));
    push(c, edx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, 0x45AFD0u, 0x840EFDu);
    push(c, 0xD0A3FCu);
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x840F0Bu);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Cu);
    enter(c, esp, 0x4C1400u, 0x840F18u);  // ResourceManager_GetSingleton
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB80D70u, 0x840F24u);  // NativeResourceManager_LoadDefaultFactory
    edx = esp + 0x1C;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, 0x83A910u, 0x840F34u);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at840F5B;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x840F54u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x840F5Bu);  // SizedStoragePool_ReturnBlock
at840F5B:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at840F70;
    enter(c, esp, 0xBF6713u, 0x840F6Cu);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840F70:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at840F84;
    if (ecx >= memory<u32>(ebp + 4)) goto at840F8D;
at840F84:
    enter(c, esp, 0xBF6713u, 0x840F89u);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at840F8D:
    eax += 0xFFFFFFFCu;
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at840FA3;
    enter(c, esp, 0xBF6713u, 0x840FA3u);  // LIBCRT_unmatched_00bf6713
at840FA3:
    eax = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(eax));
    ecx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A270u));
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, 0x45AFD0u, 0x840FC2u);
    push(c, 0xD0A3C8u);
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x840FD0u);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Du);
    enter(c, esp, 0x4C1400u, 0x840FDDu);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xB80D70u, 0x840FE9u);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x83A910u, 0x840FF9u);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at841020;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x841019u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x841020u);  // SizedStoragePool_ReturnBlock
at841020:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at841035;
    enter(c, esp, 0xBF6713u, 0x841031u);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at841035:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at841049;
    if (ecx >= memory<u32>(ebp + 4)) goto at841052;
at841049:
    enter(c, esp, 0xBF6713u, 0x84104Eu);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at841052:
    eax += 0xFFFFFFFCu;
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at841068;
    enter(c, esp, 0xBF6713u, 0x841068u);  // LIBCRT_unmatched_00bf6713
at841068:
    ecx = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(ecx));
    edx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A348u));
    push(c, edx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, 0x45AFD0u, 0x841087u);
    push(c, 0xD0A398u);
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x841095u);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, 0x4C1400u, 0x8410A2u);  // ResourceManager_GetSingleton
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB80D70u, 0x8410AEu);  // NativeResourceManager_LoadDefaultFactory
    edx = esp + 0x1C;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, 0x83A910u, 0x8410BEu);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at8410E5;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x8410DEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8410E5u);  // SizedStoragePool_ReturnBlock
at8410E5:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x40) = eax;
    if (carry || zero) goto at8410FA;
    enter(c, esp, 0xBF6713u, 0x8410F6u);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at8410FA:
    ecx = eax - 4;
    { const u32 left = ecx, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x84) = eax;
    if (!carry && !zero) goto at84110E;
    if (ecx >= memory<u32>(ebp + 4)) goto at841117;
at84110E:
    enter(c, esp, 0xBF6713u, 0x841113u);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x40);
at841117:
    eax += 0xFFFFFFFCu;
    ecx = ebp;
    { const u32 left = eax, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x84) = eax;
    if (carry) goto at84112D;
    enter(c, esp, 0xBF6713u, 0x84112Du);  // LIBCRT_unmatched_00bf6713
at84112D:
    eax = memory<u32>(esp + 0x84);
    fpu.push(memory<float>(eax));
    ecx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE6618u));
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, 0x45AFD0u, 0x84114Cu);
    push(c, 0xD0A36Cu);
    ecx = esp + 0x24;
    enter(c, esp, 0x41E870u, 0x84115Au);  // NativeString_Assign
    memory<u8>(esp + 0xCBC) = u8(0x4Fu);
    enter(c, esp, 0x4C1400u, 0x841167u);  // ResourceManager_GetSingleton
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xB80D70u, 0x841173u);  // NativeResourceManager_LoadDefaultFactory
    memory<u32>(esp + 0x1C) = eax;
    eax = esp + 0x1C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x83A910u, 0x841183u);
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    if (zero) goto at8411AA;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x8411A3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8411AAu);  // SizedStoragePool_ReturnBlock
at8411AA:
    edi = memory<u32>(ebp + 8);
    if (memory<u32>(ebp + 4) <= edi) goto at8411B7;
    enter(c, esp, 0xBF6713u, 0x8411B7u);  // LIBCRT_unmatched_00bf6713
at8411B7:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x11C) = edi;
    if (!carry && !zero) goto at8411CB;
    if (eax >= memory<u32>(ebp + 4)) goto at8411D0;
at8411CB:
    enter(c, esp, 0xBF6713u, 0x8411D0u);  // LIBCRT_unmatched_00bf6713
at8411D0:
    edi += 0xFFFFFFFCu;
    eax = ebp;
    if (edi < memory<u32>(eax + 8)) goto at8411DF;
    enter(c, esp, 0xBF6713u, 0x8411DFu);  // LIBCRT_unmatched_00bf6713
at8411DF:
    fpu.push(memory<float>(edi));
    ecx = esp + 0x1C;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE6618u));
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, 0x45AFD0u, 0x8411F7u);
    push(c, 0xD0A35Cu);  // "DebrisStruct"
    edx = esp + 0x490;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x841210u);  // LuaObject_GetByName
    ecx = esp + 0x48C;
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, 0xB661B0u, 0x841224u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at8412B2;
    push(c, 0xD0A34Cu);  // "DebrisEnabled"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x494;
    enter(c, esp, 0xB67800u, 0x841242u);  // LuaObject_GetByName
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x51u);
    enter(c, esp, 0xB662F0u, 0x841253u);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x2C;
    memory<u8>(esi + 0x680) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, 0xB67700u, 0x84126Au);  // LuaObject_Destruct
    push(c, 0xD0A338u);  // "DebrisNumPerMeter"
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x494;
    enter(c, esp, 0xB67800u, 0x841280u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE69C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x52u);
    enter(c, esp, 0xB66330u, 0x841299u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x684) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, 0xB67700u, 0x8412B0u);  // LuaObject_Destruct
    goto at8412C9;
at8412B2:
    { const u32 bits = memory<u32>(0xCE69C8u); x0 = {}; x0.u[0] = bits; }
    memory<u8>(esi + 0x680) = u8(0);
    memory<u32>(esi + 0x684) = x0.u[0];
at8412C9:
    push(c, 0xD0A328u);  // "FreeCameraShot"
    edx = esp + 0x4B8;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x8412E2u);  // LuaObject_GetByName
    ebp = memory<u32>(esi + 0x744);
    { const u32 left = memory<u32>(esi + 0x740), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0x73C;
    memory<u8>(esp + 0xCBC) = u8(0x53u);
    if (carry || zero) goto at841303;
    enter(c, esp, 0xBF6713u, 0x841303u);  // LIBCRT_unmatched_00bf6713
at841303:
    eax = memory<u32>(edi + 4);
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x1C) = eax;
    if (carry || zero) goto at841318;
    enter(c, esp, 0xBF6713u, 0x841314u);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x1C);
at841318:
    push(c, ebp);
    push(c, edi);
    push(c, eax);
    push(c, edi);
    eax = esp + 0x128;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x83A9E0u, 0x84132Bu);
    ecx = esp + 0x4B4;
    enter(c, esp, 0xB65FB0u, 0x841337u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at841997;
    ecx = esp + 0xA0;
    enter(c, esp, 0xB65F50u, 0x84134Bu);  // LuaObject_Construct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x54u);
    enter(c, esp, 0xB65F50u, 0x84135Cu);  // LuaObject_Construct
    push(c, 1);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x4BC;
    memory<u8>(esp + 0xCC4) = u8(0x55u);
    memory<u32>(esp + 0x24) = 1;
    enter(c, esp, 0xB67720u, 0x84137Fu);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB65FB0u, 0x841390u);  // LuaObject_IsNil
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
    enter(c, esp, 0x83B480u, 0x8413EEu);
    ebp = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= ebp) goto at8413FB;
    enter(c, esp, 0xBF6713u, 0x8413FBu);  // LIBCRT_unmatched_00bf6713
at8413FB:
    eax = ebp - 0x30;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x24) = ebp;
    if (!carry && !zero) goto at84140C;
    if (eax >= memory<u32>(edi + 4)) goto at841411;
at84140C:
    enter(c, esp, 0xBF6713u, 0x841411u);  // LIBCRT_unmatched_00bf6713
at841411:
    ebp += 0xFFFFFFD0u;
    if (ebp < memory<u32>(edi + 8)) goto at84141E;
    enter(c, esp, 0xBF6713u, 0x84141Eu);  // LIBCRT_unmatched_00bf6713
at84141E:
    push(c, 0xD0A31Cu);  // "BlastDamage"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841431u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB66270u, 0x841440u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x841454u);  // LuaObject_Destruct
    push(c, 0xD0A310u);  // "BlastRadius"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841467u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x58u);
    enter(c, esp, 0xB66270u, 0x841476u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x84148Au);  // LuaObject_Destruct
    push(c, 0xD0A300u);  // "BulletEffect"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84149Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x59u);
    enter(c, esp, 0xB662B0u, 0x8414ACu);  // LuaObject_GetString
    push(c, eax);
    ecx = esp + 0x250;
    enter(c, esp, 0x41E870u, 0x8414B9u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x250;
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCC0) = u8(0x5Au);
    enter(c, esp, 0x871BA0u, 0x8414D3u);  // EffectHandle_AcquireByName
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
    enter(c, esp, memory<u32>(0xCE221Cu), 0x8414F5u);
at8414F5:
    if (edi == 0) goto at84150F;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(0xCE2220u), 0x841503u);
    if (eax != 0) goto at84150F;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x84150Fu);
at84150F:
    eax = memory<u32>(esp + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Au);
    if (zero) goto at84153F;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0x84152Bu);
    if (eax != 0) goto at841537;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x841537u);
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
    enter(c, esp, 0x419CC0u, 0x841565u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x84156Cu);  // SizedStoragePool_ReturnBlock
at84156C:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x84157Du);  // LuaObject_Destruct
    push(c, 0xD0A2F0u);  // "ExplosionEffect"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841590u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Cu);
    enter(c, esp, 0xB662B0u, 0x84159Fu);  // LuaObject_GetString
    push(c, eax);
    ecx = esp + 0x258;
    enter(c, esp, 0x41E870u, 0x8415ACu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x258;
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCC0) = u8(0x5Du);
    enter(c, esp, 0x871BA0u, 0x8415C6u);  // EffectHandle_AcquireByName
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
    enter(c, esp, memory<u32>(0xCE221Cu), 0x8415E8u);
at8415E8:
    if (edi == 0) goto at841602;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(0xCE2220u), 0x8415F6u);
    if (eax != 0) goto at841602;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x841602u);
at841602:
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x5Du);
    if (zero) goto at841632;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0x84161Eu);
    if (eax != 0) goto at84162A;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x84162Au);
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
    enter(c, esp, 0x419CC0u, 0x841658u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x84165Fu);  // SizedStoragePool_ReturnBlock
at84165F:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x841670u);  // LuaObject_Destruct
    push(c, 0xD0A2E0u);  // "SplashEffect"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841683u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x5Fu);
    enter(c, esp, 0xB662B0u, 0x841692u);  // LuaObject_GetString
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, 0x41E870u, 0x84169Fu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x84;
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xCC0) = u8(0x60u);
    enter(c, esp, 0x871BA0u, 0x8416BCu);  // EffectHandle_AcquireByName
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
    enter(c, esp, memory<u32>(0xCE221Cu), 0x8416DEu);
at8416DE:
    if (edi == 0) goto at8416F8;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(0xCE2220u), 0x8416ECu);
    if (eax != 0) goto at8416F8;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x8416F8u);
at8416F8:
    eax = memory<u32>(esp + 0x88);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x60u);
    if (zero) goto at84172E;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0x841717u);
    if (eax != 0) goto at841723;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x841723u);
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
    enter(c, esp, 0x419CC0u, 0x841754u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x84175Bu);  // SizedStoragePool_ReturnBlock
at84175B:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x84176Cu);  // LuaObject_Destruct
    push(c, 0xD0A488u);  // "Gravity"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84177Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x62u);
    enter(c, esp, 0xB66270u, 0x84178Eu);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x8417A2u);  // LuaObject_Destruct
    push(c, 0xD0A2D4u);  // "LifeSpan"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8417B5u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x63u);
    enter(c, esp, 0xB66270u, 0x8417C4u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x8417D8u);  // LuaObject_Destruct
    push(c, 0xD0A2C4u);  // "ShotFrequency"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8417EBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x64u);
    enter(c, esp, 0xB66270u, 0x8417FAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x84180Eu);  // LuaObject_Destruct
    push(c, 0xD0A2B8u);  // "SingleShot"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841821u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x65u);
    enter(c, esp, 0xB66250u, 0x841830u);  // LuaObject_GetBoolean
    ecx = esp + 0x2C;
    memory<u8>(ebp + 0x10) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x841844u);  // LuaObject_Destruct
    push(c, 0xCE69A4u);  // "Speed"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841857u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x66u);
    enter(c, esp, 0xB66270u, 0x841866u);  // LuaObject_GetNumber
    memory<float>(ebp + 8) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x84187Au);  // LuaObject_Destruct
    push(c, 0xCE8ED0u);  // "Name"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84188Du);  // LuaObject_GetByName
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x11C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x67u);
    enter(c, esp, 0xB685C0u, 0x8418A9u);  // LuaObject_ConstructStringOrDefault
    edi = eax;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xCBC) = u8(0x68u);
    if (zero) goto at8418DC;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, 0x41DD40u, 0x8418C3u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at8418DC;
    eax = memory<u32>(ebp);
    edx = memory<u32>(edi + 4);
    push(c, eax);
    eax = memory<u32>(ebp + 4);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x8418D9u);  // _memcpy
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
    enter(c, esp, 0x419CC0u, 0x841902u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x841909u);  // SizedStoragePool_ReturnBlock
at841909:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x84191Au);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x55u);
    enter(c, esp, 0xB67700u, 0x84192Bu);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x1C);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x4BC;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, 0xB67720u, 0x841948u);  // LuaObject_GetByIndex
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB65FB0u, 0x841959u);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at8413A0;
at841961:
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x55u);
    enter(c, esp, 0xB67700u, 0x841972u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x54u);
    enter(c, esp, 0xB67700u, 0x841983u);  // LuaObject_Destruct
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x53u);
    enter(c, esp, 0xB67700u, 0x841997u);  // LuaObject_Destruct
at841997:
    push(c, 0xCE7310u);  // "Fire"
    edx = esp + 0x670;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x8419B0u);  // LuaObject_GetByName
    push(c, 0xD09AA4u);  // "FireDamagePerFireTick"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x674;
    memory<u8>(esp + 0xCC4) = u8(0x69u);
    enter(c, esp, 0xB67800u, 0x8419CEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x6Au);
    enter(c, esp, 0xB66270u, 0x8419DDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x74C) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x69u);
    enter(c, esp, 0xB67700u, 0x8419F4u);  // LuaObject_Destruct
    push(c, 0xD0A2A0u);  // "AAGunnerErrorModifier"
    ecx = esp + 0x33C;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x841A0Du);  // LuaObject_GetByName
    push(c, 0xD0A290u);  // "VersusPlayer"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x340;
    memory<u8>(esp + 0xCC4) = u8(0x6Bu);
    enter(c, esp, 0xB67800u, 0x841A2Bu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD06874u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x6Cu);
    enter(c, esp, 0xB66330u, 0x841A44u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x754) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x841A5Bu);  // LuaObject_Destruct
    push(c, 0xD0A284u);  // "VersusAI"
    eax = esp + 0xA4;
    push(c, eax);
    ecx = esp + 0x340;
    enter(c, esp, 0xB67800u, 0x841A74u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x6Du);
    enter(c, esp, 0xB66330u, 0x841A8Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x750) = float(fpu.pop());
    ecx = esp + 0xA0;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x841AA7u);  // LuaObject_Destruct
    push(c, 0xD0A26Cu);  // "CalcTargetPosTimeAddFix"
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = esp + 0x340;
    enter(c, esp, 0xB67800u, 0x841AC0u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x6Eu);
    enter(c, esp, 0xB66330u, 0x841AD5u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x758) = float(fpu.pop());
    ecx = esp + 0xF0;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x841AEFu);  // LuaObject_Destruct
    push(c, 0xD0A254u);  // "CalcTargetPosTimeAddMul"
    edx = esp + 0x108;
    push(c, edx);
    ecx = esp + 0x340;
    enter(c, esp, 0xB67800u, 0x841B08u);  // LuaObject_GetByName
    fpu.push(0.0);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0x6Fu);
    enter(c, esp, 0xB66330u, 0x841B1Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x75C) = float(fpu.pop());
    ecx = esp + 0x104;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x841B37u);  // LuaObject_Destruct
    push(c, 0xD0A240u);  // "TurnOffAAGunThrow"
    eax = esp + 0x138;
    push(c, eax);
    ecx = esp + 0x340;
    enter(c, esp, 0xB67800u, 0x841B50u);  // LuaObject_GetByName
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0x70u);
    enter(c, esp, 0xB662F0u, 0x841B61u);  // LuaReference_GetBooleanOrDefault
    ecx = esp + 0x134;
    memory<u8>(esi + 0x760) = u8(u8(eax));
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x841B7Bu);  // LuaObject_Destruct
    ebp = 0;
at841B7D:
    if (ebp != 0) goto at841B8E;
    edi = esi + 0x80;
    eax = 0xD0A228u;  // "AvoidZoneDepthsSingle"
    goto at841B99;
at841B8E:
    edi = esi + 0xF0;
    eax = 0xD0A210u;  // "AvoidZoneDepthsMulti"
at841B99:
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x841BABu);  // LuaObject_GetByName
    push(c, 0xCEB7F0u);  // "BattleShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0xCC4) = u8(u8(ebx));
    enter(c, esp, 0xB67800u, 0x841BC5u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x72u);
    enter(c, esp, 0xB67720u, 0x841BDBu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x73u);
    enter(c, esp, 0xB66290u, 0x841BEAu);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x28) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x72u);
    enter(c, esp, 0xB67700u, 0x841BFEu);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841C0Eu);  // LuaObject_Destruct
    push(c, 0xCEB7F0u);  // "BattleShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841C21u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x74u);
    enter(c, esp, 0xB67720u, 0x841C37u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x75u);
    enter(c, esp, 0xB66290u, 0x841C46u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x2C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x74u);
    enter(c, esp, 0xB67700u, 0x841C5Au);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841C6Au);  // LuaObject_Destruct
    push(c, 0xCEB7FCu);  // "MotherShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841C7Du);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x76u);
    enter(c, esp, 0xB67720u, 0x841C93u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x77u);
    enter(c, esp, 0xB66290u, 0x841CA2u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x76u);
    enter(c, esp, 0xB67700u, 0x841CB5u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841CC5u);  // LuaObject_Destruct
    push(c, 0xCEB7FCu);  // "MotherShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841CD8u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x78u);
    enter(c, esp, 0xB67720u, 0x841CEEu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x79u);
    enter(c, esp, 0xB66290u, 0x841CFDu);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 4) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x78u);
    enter(c, esp, 0xB67700u, 0x841D11u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841D21u);  // LuaObject_Destruct
    push(c, 0xCEB7D4u);  // "Destroyer"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841D34u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x7Au);
    enter(c, esp, 0xB67720u, 0x841D4Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Bu);
    enter(c, esp, 0xB66290u, 0x841D59u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 8) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Au);
    enter(c, esp, 0xB67700u, 0x841D6Du);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841D7Du);  // LuaObject_Destruct
    push(c, 0xCEB7D4u);  // "Destroyer"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841D90u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x7Cu);
    enter(c, esp, 0xB67720u, 0x841DA6u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Du);
    enter(c, esp, 0xB66290u, 0x841DB5u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0xC) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Cu);
    enter(c, esp, 0xB67700u, 0x841DC9u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841DD9u);  // LuaObject_Destruct
    push(c, 0xD0A780u);  // "TBoat"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841DECu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x7Eu);
    enter(c, esp, 0xB67720u, 0x841E02u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x7Fu);
    enter(c, esp, 0xB66290u, 0x841E11u);  // LuaObject_GetInteger
    memory<u32>(edi + 0x10) = eax;
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x7Eu);
    enter(c, esp, 0xB67700u, 0x841E25u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841E35u);  // LuaObject_Destruct
    push(c, 0xD0A780u);  // "TBoat"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841E48u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x80u);
    enter(c, esp, 0xB67720u, 0x841E5Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x81u);
    enter(c, esp, 0xB66290u, 0x841E6Du);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x14) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x841E81u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841E91u);  // LuaObject_Destruct
    push(c, 0xD0A1FCu);  // "SmallLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841EA4u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x82u);
    enter(c, esp, 0xB67720u, 0x841EBAu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x83u);
    enter(c, esp, 0xB66290u, 0x841EC9u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x18) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x82u);
    enter(c, esp, 0xB67700u, 0x841EDDu);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841EEDu);  // LuaObject_Destruct
    push(c, 0xD0A1FCu);  // "SmallLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841F00u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x84u);
    enter(c, esp, 0xB67720u, 0x841F16u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x85u);
    enter(c, esp, 0xB66290u, 0x841F25u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x1C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x84u);
    enter(c, esp, 0xB67700u, 0x841F39u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841F49u);  // LuaObject_Destruct
    push(c, 0xD0A1E8u);  // "LargeLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841F5Cu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x86u);
    enter(c, esp, 0xB67720u, 0x841F72u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, 0xB66290u, 0x841F81u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x20) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x86u);
    enter(c, esp, 0xB67700u, 0x841F95u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x841FA5u);  // LuaObject_Destruct
    push(c, 0xD0A1E8u);  // "LargeLandingShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x841FB8u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x88u);
    enter(c, esp, 0xB67720u, 0x841FCEu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x89u);
    enter(c, esp, 0xB66290u, 0x841FDDu);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x24) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x88u);
    enter(c, esp, 0xB67700u, 0x841FF1u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842001u);  // LuaObject_Destruct
    push(c, 0xD0A1DCu);  // "CargoShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842014u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Au);
    enter(c, esp, 0xB67720u, 0x84202Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Bu);
    enter(c, esp, 0xB66290u, 0x842039u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x30) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Au);
    enter(c, esp, 0xB67700u, 0x84204Du);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x84205Du);  // LuaObject_Destruct
    push(c, 0xD0A1DCu);  // "CargoShip"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842070u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Cu);
    enter(c, esp, 0xB67720u, 0x842086u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Du);
    enter(c, esp, 0xB66290u, 0x842095u);  // LuaObject_GetInteger
    memory<u32>(edi + 0x34) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Cu);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67700u, 0x8420A9u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x8420B9u);  // LuaObject_Destruct
    push(c, 0xD0A1CCu);  // "LightCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8420CCu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x8Eu);
    enter(c, esp, 0xB67720u, 0x8420E2u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Fu);
    enter(c, esp, 0xB66290u, 0x8420F1u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x38) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x8Eu);
    enter(c, esp, 0xB67700u, 0x842105u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842115u);  // LuaObject_Destruct
    push(c, 0xD0A1CCu);  // "LightCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842128u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x90u);
    enter(c, esp, 0xB67720u, 0x84213Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x91u);
    enter(c, esp, 0xB66290u, 0x84214Du);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x3C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, 0xB67700u, 0x842161u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842171u);  // LuaObject_Destruct
    push(c, 0xCEB14Cu);  // "HeavyCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842184u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x92u);
    enter(c, esp, 0xB67720u, 0x84219Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x93u);
    enter(c, esp, 0xB66290u, 0x8421A9u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x40) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x92u);
    enter(c, esp, 0xB67700u, 0x8421BDu);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x8421CDu);  // LuaObject_Destruct
    push(c, 0xCEB14Cu);  // "HeavyCruiser"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8421E0u);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0x94u);
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0x8421F6u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x95u);
    enter(c, esp, 0xB66290u, 0x842205u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x44) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x94u);
    enter(c, esp, 0xB67700u, 0x842219u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842229u);  // LuaObject_Destruct
    push(c, 0xD0A1C4u);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84223Cu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x96u);
    enter(c, esp, 0xB67720u, 0x842252u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x97u);
    enter(c, esp, 0xB66290u, 0x842261u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x48) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0x842275u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842285u);  // LuaObject_Destruct
    push(c, 0xD0A1C4u);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842298u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x98u);
    enter(c, esp, 0xB67720u, 0x8422AEu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x99u);
    enter(c, esp, 0xB66290u, 0x8422BDu);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x4C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x98u);
    enter(c, esp, 0xB67700u, 0x8422D1u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x8422E1u);  // LuaObject_Destruct
    push(c, 0xD0A1C4u);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8422F4u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x9Au);
    enter(c, esp, 0xB67720u, 0x84230Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Bu);
    enter(c, esp, 0xB66290u, 0x842319u);  // LuaObject_GetInteger
    memory<u32>(edi + 0x50) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Au);
    ecx = esp + 0x2C;
    enter(c, esp, 0xB67700u, 0x84232Du);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x84233Du);  // LuaObject_Destruct
    push(c, 0xD0A1C4u);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842350u);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x9Cu);
    enter(c, esp, 0xB67720u, 0x842366u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Du);
    enter(c, esp, 0xB66290u, 0x842375u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x54) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Cu);
    enter(c, esp, 0xB67700u, 0x842389u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842399u);  // LuaObject_Destruct
    push(c, 0xD0A1C4u);  // "MiniSub"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8423ACu);  // LuaObject_GetByName
    push(c, 5);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0x9Eu);
    enter(c, esp, 0xB67720u, 0x8423C2u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Fu);
    enter(c, esp, 0xB66290u, 0x8423D1u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x58) = eax;
    memory<u8>(esp + 0xCBC) = u8(0x9Eu);
    enter(c, esp, 0xB67700u, 0x8423E5u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x8423F5u);  // LuaObject_Destruct
    push(c, 0xCEB7B0u);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842408u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA0u);
    enter(c, esp, 0xB67720u, 0x84241Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA1u);
    enter(c, esp, 0xB66290u, 0x84242Du);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x5C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA0u);
    enter(c, esp, 0xB67700u, 0x842441u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842451u);  // LuaObject_Destruct
    push(c, 0xCEB7B0u);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842464u);  // LuaObject_GetByName
    memory<u8>(esp + 0xCBC) = u8(0xA2u);
    push(c, 2);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0x84247Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA3u);
    enter(c, esp, 0xB66290u, 0x842489u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x60) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA2u);
    enter(c, esp, 0xB67700u, 0x84249Du);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x8424ADu);  // LuaObject_Destruct
    push(c, 0xCEB7B0u);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x8424C0u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA4u);
    enter(c, esp, 0xB67720u, 0x8424D6u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA5u);
    enter(c, esp, 0xB66290u, 0x8424E5u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x64) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA4u);
    enter(c, esp, 0xB67700u, 0x8424F9u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842509u);  // LuaObject_Destruct
    push(c, 0xCEB7B0u);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x84251Cu);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA6u);
    enter(c, esp, 0xB67720u, 0x842532u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA7u);
    enter(c, esp, 0xB66290u, 0x842541u);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x68) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x842555u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x842565u);  // LuaObject_Destruct
    push(c, 0xCEB7B0u);  // "Submarine"
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB67800u, 0x842578u);  // LuaObject_GetByName
    push(c, 5);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xCC4) = u8(0xA8u);
    enter(c, esp, 0xB67720u, 0x84258Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA9u);
    enter(c, esp, 0xB66290u, 0x84259Du);  // LuaObject_GetInteger
    ecx = esp + 0x2C;
    memory<u32>(edi + 0x6C) = eax;
    memory<u8>(esp + 0xCBC) = u8(0xA8u);
    enter(c, esp, 0xB67700u, 0x8425B1u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x8425C1u);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x8425D2u);  // LuaObject_Destruct
    ebp += 1;
    if (s32(ebp) <= 1) goto at841B7D;
    push(c, 0xD0A1B4u);  // "SubTorpedoDelay"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x8425F4u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0xCC0) = u8(0xAAu);
    enter(c, esp, 0xB66330u, 0x84260Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x764) = float(fpu.pop());
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x842624u);  // LuaObject_Destruct
    push(c, 0xD0A1A0u);  // "ShipTorpedoDelay"
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB67800u, 0x84263Au);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0xCC0) = u8(0xABu);
    enter(c, esp, 0xB66330u, 0x84264Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x768) = float(fpu.pop());
    ecx = esp + 0x58;
    memory<u8>(esp + 0xCBC) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0x842666u);  // LuaObject_Destruct
    ecx = esp + 0x338;
    memory<u8>(esp + 0xCBC) = u8(0x69u);
    enter(c, esp, 0xB67700u, 0x84267Au);  // LuaObject_Destruct
    ecx = esp + 0x66C;
    memory<u8>(esp + 0xCBC) = u8(0x53u);
    enter(c, esp, 0xB67700u, 0x84268Eu);  // LuaObject_Destruct
    ecx = esp + 0x4B4;
    memory<u8>(esp + 0xCBC) = u8(0x50u);
    enter(c, esp, 0xB67700u, 0x8426A2u);  // LuaObject_Destruct
    ecx = esp + 0x48C;
    memory<u8>(esp + 0xCBC) = u8(0x3Au);
    enter(c, esp, 0xB67700u, 0x8426B6u);  // LuaObject_Destruct
    ecx = esp + 0x148;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x8426CAu);  // LuaObject_Destruct
    ecx = esp + 0x210;
    memory<u8>(esp + 0xCBC) = u8(0xCu);
    enter(c, esp, 0xB67700u, 0x8426DEu);  // LuaObject_Destruct
    ecx = esp + 0x1FC;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x8426F2u);  // LuaObject_Destruct
    ecx = esp + 0x2C0;
    memory<u8>(esp + 0xCBC) = u8(3);
    enter(c, esp, 0xB67700u, 0x842706u);  // LuaObject_Destruct
    ecx = esp + 0x608;
    memory<u32>(esp + 0xCBC) = 0xFEu;
    enter(c, esp, 0xB67700u, 0x84271Du);  // LuaObject_Destruct
    ecx = esp + 0x428;
    memory<u8>(esp + 0xCBC) = u8(0xF2u);
    enter(c, esp, 0xB67700u, 0x842731u);  // LuaObject_Destruct
    ecx = esp + 0x3C4;
    memory<u8>(esp + 0xCBC) = u8(0xEDu);
    enter(c, esp, 0xB67700u, 0x842745u);  // LuaObject_Destruct
    ecx = esp + 0x198;
    memory<u8>(esp + 0xCBC) = u8(0xE9u);
    enter(c, esp, 0xB67700u, 0x842759u);  // LuaObject_Destruct
    ecx = esp + 0x658;
    memory<u8>(esp + 0xCBC) = u8(0xE2u);
    enter(c, esp, 0xB67700u, 0x84276Du);  // LuaObject_Destruct
    ecx = esp + 0x238;
    memory<u8>(esp + 0xCBC) = u8(0xDCu);
    enter(c, esp, 0xB67700u, 0x842781u);  // LuaObject_Destruct
    ecx = esp + 0x34C;
    memory<u8>(esp + 0xCBC) = u8(0xD2u);
    enter(c, esp, 0xB67700u, 0x842795u);  // LuaObject_Destruct
    ecx = esp + 0x224;
    memory<u8>(esp + 0xCBC) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0x8427A9u);  // LuaObject_Destruct
    memory<u8>(esp + 0xCBC) = u8(0xBAu);
    ecx = esp + 0x1AC;
    enter(c, esp, 0xB67700u, 0x8427BDu);  // LuaObject_Destruct
    ecx = esp + 0x4DC;
    memory<u8>(esp + 0xCBC) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0x8427D1u);  // LuaObject_Destruct
    ecx = esp + 0x57C;
    memory<u8>(esp + 0xCBC) = u8(0x90u);
    enter(c, esp, 0xB67700u, 0x8427E5u);  // LuaObject_Destruct
    ecx = esp + 0x360;
    memory<u8>(esp + 0xCBC) = u8(0x87u);
    enter(c, esp, 0xB67700u, 0x8427F9u);  // LuaObject_Destruct
    ecx = esp + 0x374;
    memory<u8>(esp + 0xCBC) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0x84280Du);  // LuaObject_Destruct
    ecx = esp + 0x310;
    memory<u8>(esp + 0xCBC) = u8(0x57u);
    enter(c, esp, 0xB67700u, 0x842821u);  // LuaObject_Destruct
    ecx = esp + 0xB4;
    memory<u8>(esp + 0xCBC) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0x842835u);  // LuaObject_Destruct
    ecx = esp + 0x120;
    memory<u8>(esp + 0xCBC) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0x842849u);  // LuaObject_Destruct
    ecx = esp + 0x2AC;
    memory<u8>(esp + 0xCBC) = u8(0x49u);
    enter(c, esp, 0xB67700u, 0x84285Du);  // LuaObject_Destruct
    ecx = esp + 0x284;
    memory<u8>(esp + 0xCBC) = u8(0x48u);
    enter(c, esp, 0xB67700u, 0x842871u);  // LuaObject_Destruct
    ecx = esp + 0x450;
    memory<u8>(esp + 0xCBC) = u8(0x44u);
    enter(c, esp, 0xB67700u, 0x842885u);  // LuaObject_Destruct
    ecx = esp + 0x4A0;
    memory<u8>(esp + 0xCBC) = u8(0x41u);
    enter(c, esp, 0xB67700u, 0x842899u);  // LuaObject_Destruct
    ecx = esp + 0x4C8;
    memory<u8>(esp + 0xCBC) = u8(0x3Du);
    enter(c, esp, 0xB67700u, 0x8428ADu);  // LuaObject_Destruct
    ecx = esp + 0x4F0;
    memory<u8>(esp + 0xCBC) = u8(0x27u);
    enter(c, esp, 0xB67700u, 0x8428C1u);  // LuaObject_Destruct
    ecx = esp + 0x184;
    memory<u8>(esp + 0xCBC) = u8(0x22u);
    enter(c, esp, 0xB67700u, 0x8428D5u);  // LuaObject_Destruct
    ecx = esp + 0x5A4;
    memory<u8>(esp + 0xCBC) = u8(0x1Cu);
    enter(c, esp, 0xB67700u, 0x8428E9u);  // LuaObject_Destruct
    ecx = esp + 0x5CC;
    memory<u8>(esp + 0xCBC) = u8(6);
    enter(c, esp, 0xB67700u, 0x8428FDu);  // LuaObject_Destruct
    ecx = esp + 0xC8;
    memory<u8>(esp + 0xCBC) = u8(5);
    enter(c, esp, 0xB67700u, 0x842911u);  // LuaObject_Destruct
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xCBC) = u8(0);
    enter(c, esp, 0xB67700u, 0x842925u);  // LuaObject_Destruct
    ecx = esp + 0x7E8;
    memory<u32>(esp + 0xCBC) = 0xFFFFFFFFu;
    enter(c, esp, 0xB669A0u, 0x84293Cu);  // LuaStateOwner_Close_00b669a0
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
    word8 = 0xC944C4u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10C = ebx;
    word110 = ebp;
    word114 = esi;
    ebx = ecx;
    word118 = edi;
    wordE8 = ebx;
    enter(c, entry - 0x118, 0x923840u, 0x850A1Au);  // Entity_InheritRaceAndActivate_00923840
    x0 = {};
    word11C = 0x1ACu;
    memory<u32>(ebx + 0x1A0) = x0.u[0];
    enter(c, entry - 0x11C, 0xBF681Bu, 0x850A2Fu);  // operator_new_00bf681b
    esi = eax;
    wordF8 = esi;
    edi = 0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto at850A69;
    ecx = memory<u32>(ebx + 0x178);
    fpu.push(memory<float>(0xCED9E0u));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 8);
    word11C = ecx;
    part<float>(word11C, 0) = float(fpu.pop());
    word120 = 6;
    enter(c, entry - 0x120, edx, 0x850A5Eu);
    word11C = eax;
    word120 = ebx;
    ecx = esi;
    enter(c, entry - 0x120, 0x7135C0u, 0x850A67u);  // UnitPartInstance_Construct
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
    word11C = 0xCFF648u;  // "DamageLevel"
    ecx = esi;
    enter(c, entry - 0x11C, 0x48E9F0u, 0x850AA0u);  // ScenePropertyBag_Contains
    if (u8(eax) == 0) goto at850AC2;
    word11C = 0xCFF648u;  // "DamageLevel"
    ecx = esi;
    enter(c, entry - 0x11C, 0x8F2260u, 0x850AB0u);  // ScenePropertyBag_Find
    edi = memory<u32>(eax + 0xC);
    if (s32(edi) <= 0) goto at850AC2;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x70);
    word11C = 1;
    ecx = ebx;
    enter(c, entry - 0x11C, edx, 0x850AC2u);
at850AC2:
    ecx = memory<u32>(ebx + 0x19C);
    if (ecx == 0) goto at850AD2;
    word11C = edi;
    enter(c, entry - 0x11C, 0x710BB0u, 0x850AD2u);  // ModelGroups_SelectVisibleGroup
at850AD2:
    esi = memory<u32>(ebx + 0x48);
    if (esi == 0) goto at850B03;
at850AE0:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word11C = 0x20u;
    ecx = esi;
    enter(c, entry - 0x11C, edx, 0x850AEBu);
    if (u8(eax) == 0) goto at850AFC;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x1B4);
    word11C = edi;
    ecx = esi;
    enter(c, entry - 0x11C, edx, 0x850AFCu);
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
    enter(c, entry - 0x11C, edx, 0x850B1Du);
    eax = memory<u32>(ebx + 0x19C);
    ecx = memory<u32>(0xE188A8u);
    eax = memory<u32>(eax + 0x160);
    edx = memory<u32>(ecx + 0x19EC);
    eax = memory<u32>(eax + 0xC);
    word11C = edx;
    ecx = eax;
    enter(c, entry - 0x11C, 0xB6D890u, 0x850B40u);  // Node_PropagateRootRegistration
    if (ebp == 0) goto at850B68;
    eax = memory<u32>(ebx + 0x19C);
    ecx = memory<u32>(ebp + 0x3D0);
    eax = memory<u32>(eax + 0x160);
    edx = memory<u32>(ecx);
    esi = memory<u32>(eax + 0xC);
    eax = memory<u32>(edx + 0x40);
    enter(c, entry - 0x118, eax, 0x850B60u);
    word11C = eax;
    ecx = esi;
    enter(c, entry - 0x11C, 0xB6E680u, 0x850B68u);  // Node_SetParent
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
    enter(c, entry - 0x11C, 0x475E60u, 0x850B9Cu);  // Node_OrFlagsRecursive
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
    word11C = 0xD0BE60u;  // "XOceanReflect"
    ecx = eax;
    enter(c, entry - 0x11C, 0x8F2260u, 0x850BCBu);  // ScenePropertyBag_Find
    if (eax == 0) goto at850C2F;
    edx = memory<u32>(ebp + 0xC0);
    ecx = memory<u32>(edx + 8);
    word11C = 0xD0BE60u;  // "XOceanReflect"
    enter(c, entry - 0x11C, 0x8F2260u, 0x850BE2u);  // ScenePropertyBag_Find
    if (memory<u8>(eax + 0xC) != 0) goto at850C01;
    eax = memory<u32>(ebp + 0x19C);
    eax = memory<u32>(eax + 0x160);
    eax = memory<u32>(eax + 0xC);
    word11C = ebx;
    ecx = eax;
    enter(c, entry - 0x11C, 0x728340u, 0x850BFFu);  // SceneNode_ClearFlagsRecursive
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
    enter(c, entry - 0x11C, 0x475E60u, 0x850C28u);  // Node_OrFlagsRecursive
    esi = memory<u32>(esi + 0x3C);
    if (esi != edi) goto at850C20;
at850C2F:
    edx = memory<u32>(ebp + 0xC0);
    ecx = memory<u32>(edx + 8);
    word11C = 0xD0BE4Cu;  // "XStaticShadowFactor"
    enter(c, entry - 0x11C, 0x8F2260u, 0x850C42u);  // ScenePropertyBag_Find
    if (eax == 0) goto at850C8B;
    eax = memory<u32>(ebp + 0xC0);
    ecx = memory<u32>(eax + 8);
    word11C = 0xD0BE4Cu;  // "XStaticShadowFactor"
    enter(c, entry - 0x11C, 0x8F2260u, 0x850C59u);  // ScenePropertyBag_Find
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
    enter(c, entry - 0x118, 0x747560u, 0x850C8Bu);  // GeneratedModel_RegisterShadowFactor
at850C8B:
    ecx = memory<u32>(0xE1AEA0u);
    enter(c, entry - 0x118, 0x740FE0u, 0x850C96u);  // DecalList_RegisterOwner
    memory<u32>(ebp + 0x168) = eax;
    word104 = edi;
    word100 = edi;
    wordFC = edi;
    word11C = 0x1Eu;
    ecx = entry - 0x108;
    word4 = 1;
    enter(c, entry - 0x11C, 0x747CC0u, 0x850CBEu);
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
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
    { const u32 bits = memory<u32>(0xCE3804u); x0 = {}; x0.u[0] = bits; }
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
    enter(c, entry - 0x118, 0xBF6713u, 0x850DF0u);  // LIBCRT_unmatched_00bf6713
at850DF0:
    ebx = esi;
    wordF8 = ebx;
    wordF4 = edi;
    ebx = ebx;
at850E00:
    ecx = ebp;
    enter(c, entry - 0x118, 0x84EFE0u, 0x850E07u);  // Stationary_GetPartScene_0084efe0
    esi = eax;
    edi = memory<u32>(esi + 0x54);
    esi += 0x4Cu;
    if (memory<u32>(esi + 4) <= edi) goto at850E19;
    enter(c, entry - 0x118, 0xBF6713u, 0x850E19u);  // LIBCRT_unmatched_00bf6713
at850E19:
    { const u32 result = u32(ebx); zero = result == 0; }
    x0 = {};
    if (zero) goto at850E24;
    if (ebx == esi) goto at850E2C;
at850E24:
    enter(c, entry - 0x118, 0xBF6713u, 0x850E29u);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at850E2C:
    esi = wordF4;
    if (esi == edi) goto at851192;
    if (ebx != 0) goto at850E44;
    enter(c, entry - 0x118, 0xBF6713u, 0x850E41u);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at850E44:
    if (esi < memory<u32>(ebx + 8)) goto at850E51;
    enter(c, entry - 0x118, 0xBF6713u, 0x850E4Eu);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at850E51:
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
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
    enter(c, entry - 0x11C, 0x748150u, 0x850F10u);  // DynShapeDescVector48_PushBack
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850F25;
    enter(c, entry - 0x118, 0xBF6713u, 0x850F21u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x850F41u);  // LIBCRT_unmatched_00bf6713
at850F41:
    esi += 0xFFFFFFB8u;
    if (esi < memory<u32>(edi + 8)) goto at850F4E;
    enter(c, entry - 0x118, 0xBF6713u, 0x850F4Eu);  // LIBCRT_unmatched_00bf6713
at850F4E:
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 4) = x0.u[0];
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850F70;
    enter(c, entry - 0x118, 0xBF6713u, 0x850F6Cu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x850F8Cu);  // LIBCRT_unmatched_00bf6713
at850F8C:
    esi += 0xFFFFFFB8u;
    if (esi < memory<u32>(edi + 8)) goto at850F99;
    enter(c, entry - 0x118, 0xBF6713u, 0x850F99u);  // LIBCRT_unmatched_00bf6713
at850F99:
    ecx = ebp + 0xC;
    memory<u32>(esi + 0x14) = ecx;
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850FB4;
    enter(c, entry - 0x118, 0xBF6713u, 0x850FB0u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x850FD0u);  // LIBCRT_unmatched_00bf6713
at850FD0:
    esi += 0xFFFFFFB8u;
    if (esi < memory<u32>(edi + 8)) goto at850FDD;
    enter(c, entry - 0x118, 0xBF6713u, 0x850FDDu);  // LIBCRT_unmatched_00bf6713
at850FDD:
    memory<u32>(esi + 8) = 1;
    eax = word100;
    { const u32 left = word104, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = eax;
    if (carry || zero) goto at850FF9;
    enter(c, entry - 0x118, 0xBF6713u, 0x850FF5u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x851015u);  // LIBCRT_unmatched_00bf6713
at851015:
    esi += 0xFFFFFFB8u;
    if (esi < memory<u32>(edi + 8)) goto at851022;
    enter(c, entry - 0x118, 0xBF6713u, 0x851022u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x85105Bu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x85107Bu);  // LIBCRT_unmatched_00bf6713
at85107B:
    esi += 0xFFFFFFB8u;
    if (esi < memory<u32>(edi + 8)) goto at851088;
    enter(c, entry - 0x118, 0xBF6713u, 0x851088u);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x8510AEu);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0x118, 0xBF6713u, 0x8510CEu);  // LIBCRT_unmatched_00bf6713
at8510CE:
    ebp = esi - 0x48;
    if (ebp < memory<u32>(edi + 8)) goto at8510DB;
    enter(c, entry - 0x118, 0xBF6713u, 0x8510DBu);  // LIBCRT_unmatched_00bf6713
at8510DB:
    eax = word58;
    if (word5C != eax) goto at85114F;
    eax = eax + eax + 2;
    edx = eax * 4;
    word11C = edx;
    word58 = eax;
    enter(c, entry - 0x11C, 0xBF55BEu, 0x851103u);  // operator_new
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
    enter(c, entry - 0x11C, 0xBF6989u, 0x851145u);  // _free_00bf6989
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
    enter(c, entry - 0x118, 0xBF6713u, 0x851180u);  // LIBCRT_unmatched_00bf6713
at851180:
    wordF4 += 8;
    ebp = wordE8;
    ebx = wordF8;
    goto at850E00;
at851192:
    if (word5C == 0) goto at8511E6;
    if (memory<u8>(ebp + 0xC8) != 0) goto at8511AC;
    ecx = ebp;
    enter(c, entry - 0x118, 0x414DB0u, 0x8511ACu);  // EntityPose_RefreshWorld
at8511AC:
    eax = ebp + 0xCC;
    word11C = eax;
    ecx = entry - 0xC4;
    enter(c, entry - 0x11C, 0xC336C0u, 0x8511BCu);
    ecx = memory<u32>(0xE188A8u);
    word7C |= 1;
    edx = entry - 0xD8;
    word64 = ebp;
    ecx = memory<u32>(ecx + 0x18);
    word11C = edx;
    enter(c, entry - 0x11C, 0xC5D580u, 0x8511DEu);  // Dyn_World_CreateBody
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
    enter(c, entry - 0x10C, 0xBF6989u, 0x851205u);  // _free_00bf6989
at851208:
    eax = word104;
    if (eax == 0) goto at851219;
    word10C = eax;
    enter(c, entry - 0x10C, 0xBF65ACu, 0x851216u);  // _free
at851219:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x83B5E0, "auto_script", "GameSettings_LoadFromLuaGlobals", enter_83B5E0},
    {0x8509F0, "auto_script", "Stationary_SEntityInit", enter_8509F0},
};
const bool installed = install(rows);
}  // namespace
}
