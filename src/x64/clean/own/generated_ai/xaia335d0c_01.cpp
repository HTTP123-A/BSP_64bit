// xaia335d0c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia335d0c_calls.h"
#include "../auto/plain_support.h"

namespace game::xaia335d0c {
namespace {
// A335D0
// to be polished: plain form, because: plain form asked for
void enter_A335D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCB38FAu);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x67Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    memory<u32>(esp + 0xF0) = ecx;
    push(c, edi);
    ecx = esp + 0x1C0;
    enter(c, esp, 0xB66BD0u, 0xA33608u);  // LuaStateOwner_Construct
    esi = 0;
    push(c, 0x41u);
    ecx = esp + 0x1C4;
    memory<u32>(esp + 0x698) = esi;
    enter(c, esp, 0xB6A020u, 0xA3361Fu);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = esi;
    memory<u32>(esp + 0x58) = esi;
    enter(c, esp, 0x41DD40u, 0xA33634u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == esi) goto atA33652;
    ecx = memory<u32>(esp + 0x4C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE7CBCu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA3364Fu);  // _memcpy
    esp += 0xCu;
atA33652:
    push(c, esi);
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x1C8;
    memory<u8>(esp + 0x69C) = u8(1);
    enter(c, esp, 0xB69D40u, 0xA3366Cu);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x50);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0);
    if (zero) goto atA33693;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA3368Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA33693u);  // SizedStoragePool_ReturnBlock
atA33693:
    push(c, 1);
    push(c, 0x27u);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = esi;
    memory<u32>(esp + 0x58) = esi;
    enter(c, esp, 0x41DD40u, 0xA336A8u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == esi) goto atA336C6;
    ecx = memory<u32>(esp + 0x4C);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD23B44u);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA336C3u);  // _memcpy
    esp += 0xCu;
atA336C6:
    push(c, esi);
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x1C8;
    memory<u8>(esp + 0x69C) = u8(2);
    enter(c, esp, 0xB69D40u, 0xA336E0u);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x50);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0);
    if (zero) goto atA33707;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA33700u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA33707u);  // SizedStoragePool_ReturnBlock
atA33707:
    eax = esp + 0x170;
    push(c, eax);
    ecx = esp + 0x1C4;
    enter(c, esp, 0xB67980u, 0xA3371Bu);  // LuaStateOwner_GetGlobals
    push(c, 0xD23B30u);  // "HighLvlAIGlobals"
    ecx = esp + 0x11C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(3);
    enter(c, esp, 0xB67800u, 0xA33737u);  // LuaObject_GetByName
    ecx = esp + 0x170;
    memory<u8>(esp + 0x694) = u8(5);
    enter(c, esp, 0xB67700u, 0xA3374Bu);  // LuaObject_Destruct
    edi = 0;
    memory<u32>(esp + 0xB0) = edi;
    setLow(ebx, 0x23u);
    goto atA33762;
atA33760:
    esi = 0;
atA33762:
    ecx = esp + 0xE0;
    enter(c, esp, 0xB65F50u, 0xA3376Eu);  // LuaObject_Construct
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(6);
    if (!zero) goto atA3379D;
    push(c, 0xD23B14u);  // "IslandCaptureParams_Rookie"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x120;
    enter(c, esp, 0xB67800u, 0xA33790u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(7);
    goto atA3387F;
atA3379D:
    if (edi != 1) goto atA337C5;
    push(c, 0xD23AF8u);  // "IslandCaptureParams_Regular"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x120;
    enter(c, esp, 0xB67800u, 0xA337B8u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(8);
    goto atA3387F;
atA337C5:
    if (edi != 2) goto atA337ED;
    push(c, 0xD23ADCu);  // "IslandCaptureParams_Veteran"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x120;
    enter(c, esp, 0xB67800u, 0xA337E0u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(9);
    goto atA3387F;
atA337ED:
    if (edi != 3) goto atA33812;
    push(c, 0xD23AD0u);  // "DuelParams"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x120;
    enter(c, esp, 0xB67800u, 0xA33808u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xAu);
    goto atA3387F;
atA33812:
    if (edi != 4) goto atA33837;
    push(c, 0xD23AC0u);  // "EscortParams"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x120;
    enter(c, esp, 0xB67800u, 0xA3382Du);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xBu);
    goto atA3387F;
atA33837:
    if (edi != 5) goto atA3385C;
    push(c, 0xD23AB4u);  // "SiegeParams"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x120;
    enter(c, esp, 0xB67800u, 0xA33852u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xCu);
    goto atA3387F;
atA3385C:
    if (edi != 6) goto atA3389D;
    push(c, 0xD23AA0u);  // "CompetitiveParams"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x120;
    enter(c, esp, 0xB67800u, 0xA33877u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xDu);
atA3387F:
    push(c, eax);
    ecx = esp + 0xE4;
    enter(c, esp, 0xB67690u, 0xA3388Cu);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(6);
    enter(c, esp, 0xB67700u, 0xA3389Du);  // LuaObject_Destruct
atA3389D:
    push(c, 0xD23A94u);  // "UnitWeights"
    eax = esp + 0xA0;
    push(c, eax);
    ecx = esp + 0xE8;
    enter(c, esp, 0xB67800u, 0xA338B6u);  // LuaObject_GetByName
    push(c, 0xCEB7FCu);  // "MotherShip"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x69C) = u8(0xEu);
    enter(c, esp, 0xB67800u, 0xA338D4u);  // LuaObject_GetByName
    ecx = memory<u32>(esp + 0xF4);
    edx = edi;
    edx = edx * 0x23Cu;
    esi = edx + ecx;
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFu);
    enter(c, esp, 0xB66270u, 0xA338F5u);  // LuaObject_GetNumber
    ecx = esp + 0x14;
    memory<float>(esi + 4) = float(fpu.pop());
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33909u);  // LuaObject_Destruct
    push(c, 0xCEB7F0u);  // "BattleShip"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA3391Fu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x10u);
    enter(c, esp, 0xB66270u, 0xA3392Eu);  // LuaObject_GetNumber
    memory<float>(esi + 8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33942u);  // LuaObject_Destruct
    push(c, 0xCE5870u);  // "CommandBuilding"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33958u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x11u);
    enter(c, esp, 0xB66270u, 0xA33967u);  // LuaObject_GetNumber
    memory<float>(esi + 0xC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA3397Bu);  // LuaObject_Destruct
    push(c, 0xD23A88u);  // "Landfort"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33991u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x12u);
    enter(c, esp, 0xB66270u, 0xA339A0u);  // LuaObject_GetNumber
    memory<float>(esi + 0x10) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA339B4u);  // LuaObject_Destruct
    push(c, 0xCEB7E8u);  // "Cruiser"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA339CAu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x13u);
    enter(c, esp, 0xB66270u, 0xA339D9u);  // LuaObject_GetNumber
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA339EDu);  // LuaObject_Destruct
    push(c, 0xCEB7D4u);  // "Destroyer"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33A03u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x14u);
    enter(c, esp, 0xB66270u, 0xA33A12u);  // LuaObject_GetNumber
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33A26u);  // LuaObject_Destruct
    push(c, 0xCEB7B0u);  // "Submarine"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33A3Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x15u);
    enter(c, esp, 0xB66270u, 0xA33A4Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33A5Fu);  // LuaObject_Destruct
    push(c, 0xCEB7BCu);  // "LandingShip"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33A75u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x16u);
    enter(c, esp, 0xB66270u, 0xA33A84u);  // LuaObject_GetNumber
    memory<float>(esi + 0x20) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33A98u);  // LuaObject_Destruct
    push(c, 0xCEB7E0u);  // "Cargo"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33AAEu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x17u);
    enter(c, esp, 0xB66270u, 0xA33ABDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x24) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33AD1u);  // LuaObject_Destruct
    push(c, 0xD0A780u);  // "TBoat"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33AE7u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x18u);
    enter(c, esp, 0xB66270u, 0xA33AF6u);  // LuaObject_GetNumber
    memory<float>(esi + 0x28) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33B0Au);  // LuaObject_Destruct
    push(c, 0xD0D068u);  // "LevelBomber"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33B20u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x19u);
    enter(c, esp, 0xB66270u, 0xA33B2Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x2C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33B43u);  // LuaObject_Destruct
    push(c, 0xD23A78u);  // "KamikazePlane"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33B59u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0x1Au);
    ecx = eax;
    enter(c, esp, 0xB66270u, 0xA33B68u);  // LuaObject_GetNumber
    memory<float>(esi + 0x30) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33B7Cu);  // LuaObject_Destruct
    push(c, 0xCFF610u);  // "TorpedoBomber"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33B92u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Bu);
    enter(c, esp, 0xB66270u, 0xA33BA1u);  // LuaObject_GetNumber
    memory<float>(esi + 0x34) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33BB5u);  // LuaObject_Destruct
    push(c, 0xCFF620u);  // "DiveBomber"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33BCBu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Cu);
    enter(c, esp, 0xB66270u, 0xA33BDAu);  // LuaObject_GetNumber
    memory<float>(esi + 0x38) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33BEEu);  // LuaObject_Destruct
    push(c, 0xCEBBE8u);  // "Fighter"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33C04u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Du);
    enter(c, esp, 0xB66270u, 0xA33C13u);  // LuaObject_GetNumber
    memory<float>(esi + 0x3C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33C27u);  // LuaObject_Destruct
    push(c, 0xD23A68u);  // "ReconPlaneSmall"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33C3Du);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Eu);
    enter(c, esp, 0xB66270u, 0xA33C4Cu);  // LuaObject_GetNumber
    memory<float>(esi + 0x40) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33C60u);  // LuaObject_Destruct
    push(c, 0xD23A58u);  // "ReconPlaneLarge"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33C76u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Fu);
    enter(c, esp, 0xB66270u, 0xA33C85u);  // LuaObject_GetNumber
    memory<float>(esi + 0x44) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33C99u);  // LuaObject_Destruct
    push(c, 0xD23A4Cu);  // "OtherShip"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33CAFu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x20u);
    enter(c, esp, 0xB66270u, 0xA33CBEu);  // LuaObject_GetNumber
    memory<float>(esi + 0x48) = float(fpu.pop());
    memory<u8>(esp + 0x694) = u8(0xEu);
    ecx = esp + 0x14;
    enter(c, esp, 0xB67700u, 0xA33CD2u);  // LuaObject_Destruct
    push(c, 0xD23A40u);  // "OtherPlane"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33CE8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x21u);
    enter(c, esp, 0xB66270u, 0xA33CF7u);  // LuaObject_GetNumber
    memory<float>(esi + 0x4C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33D0Bu);  // LuaObject_Destruct
    push(c, 0xCFA164u);  // "Other"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, 0xB67800u, 0xA33D21u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x22u);
    enter(c, esp, 0xB66270u, 0xA33D30u);  // LuaObject_GetNumber
    memory<float>(esi + 0x50) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA33D44u);  // LuaObject_Destruct
    push(c, 0xD23A2Cu);  // "AttackerVSTarget"
    eax = esp + 0x6C;
    push(c, eax);
    ecx = esp + 0xE8;
    enter(c, esp, 0xB67800u, 0xA33D5Au);  // LuaObject_GetByName
    push(c, 0xD23A1Cu);  // "ValueRandomMul"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x70;
    memory<u8>(esp + 0x69C) = u8(u8(ebx));
    enter(c, esp, 0xB67800u, 0xA33D74u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x24u);
    enter(c, esp, 0xB67720u, 0xA33D8Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x25u);
    enter(c, esp, 0xB66270u, 0xA33D99u);  // LuaObject_GetNumber
    memory<float>(esi + 0x54) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x24u);
    enter(c, esp, 0xB67700u, 0xA33DADu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33DBDu);  // LuaObject_Destruct
    push(c, 0xD23A1Cu);  // "ValueRandomMul"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33DD0u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x26u);
    enter(c, esp, 0xB67720u, 0xA33DE6u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x27u);
    enter(c, esp, 0xB66270u, 0xA33DF5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x58) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x26u);
    enter(c, esp, 0xB67700u, 0xA33E09u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33E19u);  // LuaObject_Destruct
    push(c, 0xD23A00u);  // "DogfightEquipmentPenalty"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33E2Cu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x28u);
    enter(c, esp, 0xB66270u, 0xA33E3Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x5C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33E4Eu);  // LuaObject_Destruct
    push(c, 0xD239ECu);  // "MaxTargetKillRatio"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33E61u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x29u);
    enter(c, esp, 0xB66270u, 0xA33E70u);  // LuaObject_GetNumber
    memory<float>(esi + 0x60) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33E83u);  // LuaObject_Destruct
    push(c, 0xD239DCu);  // "DamageCalcTime"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33E96u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x2Au);
    enter(c, esp, 0xB66270u, 0xA33EA5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x64) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33EB8u);  // LuaObject_Destruct
    push(c, 0xD239C4u);  // "AttackerReferenceSpeed"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33ECBu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Bu);
    enter(c, esp, 0xB66330u, 0xA33EE4u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x68) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33EF7u);  // LuaObject_Destruct
    push(c, 0xD239A0u);  // "Capture_SmallLandingShipSurviveMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33F0Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCEE07Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Cu);
    enter(c, esp, 0xB66330u, 0xA33F23u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33F36u);  // LuaObject_Destruct
    push(c, 0xD23984u);  // "Capture_InRangeCaptureMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33F49u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Du);
    ecx = eax;
    enter(c, esp, 0xB66330u, 0xA33F62u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33F75u);  // LuaObject_Destruct
    push(c, 0xD23968u);  // "Capture_LandedCaptureMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33F88u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE74F8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Eu);
    enter(c, esp, 0xB66330u, 0xA33FA1u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x74) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33FB4u);  // LuaObject_Destruct
    push(c, 0xD23950u);  // "Capture_LandedDamageMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA33FC7u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE74F8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Fu);
    enter(c, esp, 0xB66330u, 0xA33FE0u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x78) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA33FF3u);  // LuaObject_Destruct
    push(c, 0xD23934u);  // "ShipDistWeight_AriveDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34006u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD1AF84u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x30u);
    enter(c, esp, 0xB66330u, 0xA3401Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xDC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34035u);  // LuaObject_Destruct
    push(c, 0xD23918u);  // "ShipDistWeight_TravelTime"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34048u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x31u);
    enter(c, esp, 0xB67720u, 0xA3405Eu);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCEB4B0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x32u);
    enter(c, esp, 0xB66330u, 0xA34077u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xE0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x31u);
    enter(c, esp, 0xB67700u, 0xA3408Eu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3409Eu);  // LuaObject_Destruct
    push(c, 0xD23918u);  // "ShipDistWeight_TravelTime"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA340B1u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x33u);
    enter(c, esp, 0xB67720u, 0xA340C7u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE3AE8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x34u);
    enter(c, esp, 0xB66330u, 0xA340E0u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xE4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x33u);
    enter(c, esp, 0xB67700u, 0xA340F7u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34107u);  // LuaObject_Destruct
    push(c, 0xD238FCu);  // "ShipDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3411Au);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x35u);
    enter(c, esp, 0xB67720u, 0xA34130u);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0x36u);
    enter(c, esp, 0xB66330u, 0xA34145u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xEC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x35u);
    enter(c, esp, 0xB67700u, 0xA3415Cu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3416Cu);  // LuaObject_Destruct
    push(c, 0xD238FCu);  // "ShipDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3417Fu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x37u);
    enter(c, esp, 0xB67720u, 0xA34195u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE54A0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x38u);
    enter(c, esp, 0xB66330u, 0xA341AEu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xE8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x37u);
    enter(c, esp, 0xB67700u, 0xA341C5u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA341D5u);  // LuaObject_Destruct
    push(c, 0xD238E0u);  // "PlaneDistWeight_AriveDist"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA341E8u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD0946Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x39u);
    enter(c, esp, 0xB66330u, 0xA34201u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xF0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34217u);  // LuaObject_Destruct
    push(c, 0xD238C4u);  // "PlaneDistWeight_TravelTime"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3422Au);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x3Au);
    enter(c, esp, 0xB67720u, 0xA34240u);  // LuaObject_GetByIndex
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0x3Bu);
    enter(c, esp, 0xB66330u, 0xA34255u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xF4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x3Au);
    enter(c, esp, 0xB67700u, 0xA3426Cu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3427Cu);  // LuaObject_Destruct
    push(c, 0xD238C4u);  // "PlaneDistWeight_TravelTime"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3428Fu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x3Cu);
    enter(c, esp, 0xB67720u, 0xA342A5u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xD1A918u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x3Du);
    enter(c, esp, 0xB66330u, 0xA342BEu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xF8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x3Cu);
    enter(c, esp, 0xB67700u, 0xA342D5u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA342E5u);  // LuaObject_Destruct
    push(c, 0xD238A8u);  // "PlaneDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA342F8u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x3Eu);
    enter(c, esp, 0xB67720u, 0xA3430Eu);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x3Fu);
    ecx = eax;
    enter(c, esp, 0xB66330u, 0xA34323u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x100) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x3Eu);
    enter(c, esp, 0xB67700u, 0xA3433Au);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3434Au);  // LuaObject_Destruct
    push(c, 0xD238A8u);  // "PlaneDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3435Du);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x40u);
    enter(c, esp, 0xB67720u, 0xA34373u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE54A0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x41u);
    enter(c, esp, 0xB66330u, 0xA3438Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xFC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x40u);
    enter(c, esp, 0xB67700u, 0xA343A3u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA343B3u);  // LuaObject_Destruct
    push(c, 0xD2389Cu);  // "DCParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA343C6u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x42u);
    enter(c, esp, 0xB67720u, 0xA343DCu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x43u);
    enter(c, esp, 0xB66270u, 0xA343EBu);  // LuaObject_GetNumber
    memory<float>(esi + 0xC4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x42u);
    enter(c, esp, 0xB67700u, 0xA34402u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34412u);  // LuaObject_Destruct
    push(c, 0xD2389Cu);  // "DCParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34425u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x44u);
    enter(c, esp, 0xB67720u, 0xA3443Bu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x45u);
    enter(c, esp, 0xB66270u, 0xA3444Au);  // LuaObject_GetNumber
    memory<float>(esi + 0xC8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x44u);
    enter(c, esp, 0xB67700u, 0xA34461u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34471u);  // LuaObject_Destruct
    push(c, 0xD2388Cu);  // "LevelbombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34484u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x46u);
    enter(c, esp, 0xB67720u, 0xA3449Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x47u);
    enter(c, esp, 0xB66270u, 0xA344A9u);  // LuaObject_GetNumber
    memory<float>(esi + 0xAC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x46u);
    enter(c, esp, 0xB67700u, 0xA344C0u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA344D0u);  // LuaObject_Destruct
    push(c, 0xD2388Cu);  // "LevelbombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA344E3u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x48u);
    enter(c, esp, 0xB67720u, 0xA344F9u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x49u);
    enter(c, esp, 0xB66270u, 0xA34508u);  // LuaObject_GetNumber
    memory<float>(esi + 0xB0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x48u);
    enter(c, esp, 0xB67700u, 0xA3451Fu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3452Fu);  // LuaObject_Destruct
    push(c, 0xD2387Cu);  // "DivebombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34542u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x4Au);
    enter(c, esp, 0xB67720u, 0xA34558u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x4Bu);
    enter(c, esp, 0xB66270u, 0xA34567u);  // LuaObject_GetNumber
    memory<float>(esi + 0xA0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x4Au);
    enter(c, esp, 0xB67700u, 0xA3457Eu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3458Eu);  // LuaObject_Destruct
    push(c, 0xD2387Cu);  // "DivebombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA345A1u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x4Cu);
    enter(c, esp, 0xB67720u, 0xA345B7u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x4Du);
    enter(c, esp, 0xB66270u, 0xA345C6u);  // LuaObject_GetNumber
    memory<float>(esi + 0xA4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x4Cu);
    enter(c, esp, 0xB67700u, 0xA345DDu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA345EDu);  // LuaObject_Destruct
    push(c, 0xD2386Cu);  // "TorpedoParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34600u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x4Eu);
    enter(c, esp, 0xB67720u, 0xA34616u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x4Fu);
    enter(c, esp, 0xB66270u, 0xA34625u);  // LuaObject_GetNumber
    memory<float>(esi + 0xB8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x4Eu);
    enter(c, esp, 0xB67700u, 0xA3463Cu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3464Cu);  // LuaObject_Destruct
    push(c, 0xD2386Cu);  // "TorpedoParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3465Fu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x50u);
    enter(c, esp, 0xB67720u, 0xA34675u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x51u);
    enter(c, esp, 0xB66270u, 0xA34684u);  // LuaObject_GetNumber
    memory<float>(esi + 0xBC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x50u);
    enter(c, esp, 0xB67700u, 0xA3469Bu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA346ABu);  // LuaObject_Destruct
    push(c, 0xD2385Cu);  // "BigRocketParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA346BEu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x52u);
    enter(c, esp, 0xB67720u, 0xA346D4u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x53u);
    enter(c, esp, 0xB66270u, 0xA346E3u);  // LuaObject_GetNumber
    memory<float>(esi + 0xD0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x52u);
    enter(c, esp, 0xB67700u, 0xA346FAu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3470Au);  // LuaObject_Destruct
    push(c, 0xD2385Cu);  // "BigRocketParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3471Du);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x54u);
    enter(c, esp, 0xB67720u, 0xA34733u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x55u);
    enter(c, esp, 0xB66270u, 0xA34742u);  // LuaObject_GetNumber
    memory<float>(esi + 0xD4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x54u);
    enter(c, esp, 0xB67700u, 0xA34759u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34769u);  // LuaObject_Destruct
    push(c, 0xD2384Cu);  // "DogfightParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA3477Cu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x56u);
    enter(c, esp, 0xB67720u, 0xA34792u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x57u);
    enter(c, esp, 0xB66270u, 0xA347A1u);  // LuaObject_GetNumber
    memory<float>(esi + 0x7C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x56u);
    enter(c, esp, 0xB67700u, 0xA347B5u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA347C5u);  // LuaObject_Destruct
    push(c, 0xD2384Cu);  // "DogfightParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA347D8u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x58u);
    enter(c, esp, 0xB67720u, 0xA347EEu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x59u);
    enter(c, esp, 0xB66270u, 0xA347FDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x80) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x58u);
    enter(c, esp, 0xB67700u, 0xA34814u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34824u);  // LuaObject_Destruct
    push(c, 0xD2384Cu);  // "DogfightParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34837u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x5Au);
    enter(c, esp, 0xB67720u, 0xA3484Du);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x5Bu);
    enter(c, esp, 0xB66270u, 0xA3485Cu);  // LuaObject_GetNumber
    memory<float>(esi + 0x84) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x5Au);
    enter(c, esp, 0xB67700u, 0xA34873u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34883u);  // LuaObject_Destruct
    push(c, 0xD2383Cu);  // "StrafeParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34896u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x5Cu);
    enter(c, esp, 0xB67720u, 0xA348ACu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x5Du);
    enter(c, esp, 0xB66270u, 0xA348BBu);  // LuaObject_GetNumber
    memory<float>(esi + 0x88) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x5Cu);
    enter(c, esp, 0xB67700u, 0xA348D2u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA348E2u);  // LuaObject_Destruct
    push(c, 0xD2383Cu);  // "StrafeParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA348F5u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x5Eu);
    enter(c, esp, 0xB67720u, 0xA3490Bu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x5Fu);
    enter(c, esp, 0xB66270u, 0xA3491Au);  // LuaObject_GetNumber
    memory<float>(esi + 0x8C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x5Eu);
    enter(c, esp, 0xB67700u, 0xA34931u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34941u);  // LuaObject_Destruct
    push(c, 0xD2383Cu);  // "StrafeParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34954u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x60u);
    enter(c, esp, 0xB67720u, 0xA3496Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x61u);
    enter(c, esp, 0xB66270u, 0xA34979u);  // LuaObject_GetNumber
    memory<float>(esi + 0x90) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x60u);
    enter(c, esp, 0xB67700u, 0xA34990u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA349A0u);  // LuaObject_Destruct
    push(c, 0xD2382Cu);  // "TailGunParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA349B3u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x62u);
    enter(c, esp, 0xB67720u, 0xA349C9u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x63u);
    enter(c, esp, 0xB66270u, 0xA349D8u);  // LuaObject_GetNumber
    memory<float>(esi + 0x94) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x62u);
    enter(c, esp, 0xB67700u, 0xA349EFu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA349FFu);  // LuaObject_Destruct
    push(c, 0xD2382Cu);  // "TailGunParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, 0xB67800u, 0xA34A12u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x64u);
    enter(c, esp, 0xB67720u, 0xA34A28u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x65u);
    enter(c, esp, 0xB66270u, 0xA34A37u);  // LuaObject_GetNumber
    memory<float>(esi + 0x98) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x64u);
    enter(c, esp, 0xB67700u, 0xA34A4Eu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA34A5Eu);  // LuaObject_Destruct
    push(c, 0xD23818u);  // "SpawnAgainstTargets"
    edx = esp + 0x14C;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, 0xB67800u, 0xA34A77u);  // LuaObject_GetByName
    push(c, 0xD23808u);  // "TravelTimeValue"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x150;
    memory<u8>(esp + 0x69C) = u8(0x66u);
    enter(c, esp, 0xB67800u, 0xA34A95u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x67u);
    enter(c, esp, 0xB67720u, 0xA34AABu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x68u);
    enter(c, esp, 0xB66270u, 0xA34ABAu);  // LuaObject_GetNumber
    memory<float>(esi + 0x104) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x67u);
    enter(c, esp, 0xB67700u, 0xA34AD1u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, 0xB67700u, 0xA34AE2u);  // LuaObject_Destruct
    push(c, 0xD23808u);  // "TravelTimeValue"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0xA34AF8u);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0x69u);
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xB67720u, 0xA34B0Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x6Au);
    enter(c, esp, 0xB66270u, 0xA34B1Du);  // LuaObject_GetNumber
    memory<float>(esi + 0x108) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x69u);
    enter(c, esp, 0xB67700u, 0xA34B34u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, 0xB67700u, 0xA34B45u);  // LuaObject_Destruct
    push(c, 0xD237F8u);  // "TravelTimeMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0xA34B5Bu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x6Bu);
    enter(c, esp, 0xB67720u, 0xA34B71u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x6Cu);
    enter(c, esp, 0xB66270u, 0xA34B80u);  // LuaObject_GetNumber
    memory<float>(esi + 0x10C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Bu);
    enter(c, esp, 0xB67700u, 0xA34B97u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, 0xB67700u, 0xA34BA8u);  // LuaObject_Destruct
    push(c, 0xD237F8u);  // "TravelTimeMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, 0xB67800u, 0xA34BBEu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x6Du);
    enter(c, esp, 0xB67720u, 0xA34BD4u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x6Eu);
    enter(c, esp, 0xB66270u, 0xA34BE3u);  // LuaObject_GetNumber
    memory<float>(esi + 0x110) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Du);
    enter(c, esp, 0xB67700u, 0xA34BFAu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, 0xB67700u, 0xA34C0Bu);  // LuaObject_Destruct
    push(c, 0xD237E4u);  // "BulletTypeAccuracy"
    edx = esp + 0x80;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, 0xB67800u, 0xA34C24u);  // LuaObject_GetByName
    push(c, 0xD237D8u);  // "MachineGun"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x84;
    memory<u8>(esp + 0x69C) = u8(0x6Fu);
    enter(c, esp, 0xB67800u, 0xA34C42u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x70u);
    enter(c, esp, 0xB67720u, 0xA34C58u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x71u);
    enter(c, esp, 0xB66270u, 0xA34C67u);  // LuaObject_GetNumber
    memory<float>(esi + 0x114) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x70u);
    enter(c, esp, 0xB67700u, 0xA34C7Eu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34C8Fu);  // LuaObject_Destruct
    push(c, 0xD237D8u);  // "MachineGun"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34CA5u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x72u);
    enter(c, esp, 0xB67720u, 0xA34CBBu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x73u);
    enter(c, esp, 0xB66270u, 0xA34CCAu);  // LuaObject_GetNumber
    memory<float>(esi + 0x118) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x72u);
    enter(c, esp, 0xB67700u, 0xA34CE1u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34CF2u);  // LuaObject_Destruct
    push(c, 0xD237D8u);  // "MachineGun"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34D08u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x74u);
    enter(c, esp, 0xB67720u, 0xA34D1Eu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x75u);
    enter(c, esp, 0xB66270u, 0xA34D2Du);  // LuaObject_GetNumber
    memory<float>(esi + 0x11C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x74u);
    enter(c, esp, 0xB67700u, 0xA34D44u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34D55u);  // LuaObject_Destruct
    push(c, 0xD237D8u);  // "MachineGun"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34D6Bu);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x76u);
    enter(c, esp, 0xB67720u, 0xA34D81u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x77u);
    enter(c, esp, 0xB66270u, 0xA34D90u);  // LuaObject_GetNumber
    memory<float>(esi + 0x120) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x76u);
    enter(c, esp, 0xB67700u, 0xA34DA7u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34DB8u);  // LuaObject_Destruct
    push(c, 0xCE5454u);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34DCEu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x78u);
    enter(c, esp, 0xB67720u, 0xA34DE4u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x79u);
    enter(c, esp, 0xB66270u, 0xA34DF3u);  // LuaObject_GetNumber
    memory<float>(esi + 0x124) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x78u);
    enter(c, esp, 0xB67700u, 0xA34E0Au);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34E1Bu);  // LuaObject_Destruct
    push(c, 0xCE5454u);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34E31u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x7Au);
    enter(c, esp, 0xB67720u, 0xA34E47u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x7Bu);
    enter(c, esp, 0xB66270u, 0xA34E56u);  // LuaObject_GetNumber
    memory<float>(esi + 0x128) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x7Au);
    enter(c, esp, 0xB67700u, 0xA34E6Du);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34E7Eu);  // LuaObject_Destruct
    push(c, 0xCE5454u);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34E94u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x7Cu);
    enter(c, esp, 0xB67720u, 0xA34EAAu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x7Du);
    enter(c, esp, 0xB66270u, 0xA34EB9u);  // LuaObject_GetNumber
    memory<float>(esi + 0x12C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x7Cu);
    enter(c, esp, 0xB67700u, 0xA34ED0u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34EE1u);  // LuaObject_Destruct
    push(c, 0xCE5454u);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34EF7u);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x7Eu);
    enter(c, esp, 0xB67720u, 0xA34F0Du);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x7Fu);
    enter(c, esp, 0xB66270u, 0xA34F1Cu);  // LuaObject_GetNumber
    memory<float>(esi + 0x130) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x7Eu);
    enter(c, esp, 0xB67700u, 0xA34F33u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34F44u);  // LuaObject_Destruct
    push(c, 0xCFA70Cu);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34F5Au);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x80u);
    enter(c, esp, 0xB67720u, 0xA34F70u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x81u);
    enter(c, esp, 0xB66270u, 0xA34F7Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x134) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x80u);
    enter(c, esp, 0xB67700u, 0xA34F96u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA34FA7u);  // LuaObject_Destruct
    push(c, 0xCFA70Cu);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA34FBDu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x82u);
    enter(c, esp, 0xB67720u, 0xA34FD3u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x83u);
    enter(c, esp, 0xB66270u, 0xA34FE2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x138) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x82u);
    enter(c, esp, 0xB67700u, 0xA34FF9u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA3500Au);  // LuaObject_Destruct
    push(c, 0xCFA70Cu);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35020u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x84u);
    enter(c, esp, 0xB67720u, 0xA35036u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x85u);
    enter(c, esp, 0xB66270u, 0xA35045u);  // LuaObject_GetNumber
    memory<float>(esi + 0x13C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x84u);
    enter(c, esp, 0xB67700u, 0xA3505Cu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA3506Du);  // LuaObject_Destruct
    push(c, 0xCFA70Cu);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35083u);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x86u);
    enter(c, esp, 0xB67720u, 0xA35099u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x87u);
    enter(c, esp, 0xB66270u, 0xA350A8u);  // LuaObject_GetNumber
    memory<float>(esi + 0x140) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x86u);
    enter(c, esp, 0xB67700u, 0xA350BFu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA350D0u);  // LuaObject_Destruct
    push(c, 0xCE544Cu);  // "Torpedo"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA350E6u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x88u);
    enter(c, esp, 0xB67720u, 0xA350FCu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x89u);
    enter(c, esp, 0xB66270u, 0xA3510Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x144) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x88u);
    enter(c, esp, 0xB67700u, 0xA35122u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35133u);  // LuaObject_Destruct
    push(c, 0xCE544Cu);  // "Torpedo"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35149u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x8Au);
    enter(c, esp, 0xB67720u, 0xA3515Fu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Bu);
    enter(c, esp, 0xB66270u, 0xA3516Eu);  // LuaObject_GetNumber
    memory<float>(esi + 0x148) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x8Au);
    enter(c, esp, 0xB67700u, 0xA35185u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35196u);  // LuaObject_Destruct
    push(c, 0xCFA700u);  // "DepthCharge"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA351ACu);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Cu);
    enter(c, esp, 0xB66270u, 0xA351BBu);  // LuaObject_GetNumber
    memory<float>(esi + 0x14C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA351D2u);  // LuaObject_Destruct
    push(c, 0xD237C8u);  // "Paratroopers"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA351E8u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Du);
    enter(c, esp, 0xB66270u, 0xA351F7u);  // LuaObject_GetNumber
    memory<float>(esi + 0x150) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA3520Eu);  // LuaObject_Destruct
    push(c, 0xCFA714u);  // "Kamikaze"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35224u);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x8Eu);
    enter(c, esp, 0xB67720u, 0xA3523Au);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Fu);
    enter(c, esp, 0xB66270u, 0xA35249u);  // LuaObject_GetNumber
    memory<float>(esi + 0x154) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x8Eu);
    enter(c, esp, 0xB67700u, 0xA35260u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35271u);  // LuaObject_Destruct
    push(c, 0xCFA714u);  // "Kamikaze"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35287u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x90u);
    enter(c, esp, 0xB67720u, 0xA3529Du);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x91u);
    enter(c, esp, 0xB66270u, 0xA352ACu);  // LuaObject_GetNumber
    memory<float>(esi + 0x158) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x90u);
    enter(c, esp, 0xB67700u, 0xA352C3u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA352D4u);  // LuaObject_Destruct
    push(c, 0xCFA714u);  // "Kamikaze"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA352EAu);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x92u);
    enter(c, esp, 0xB67720u, 0xA35300u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x93u);
    enter(c, esp, 0xB66270u, 0xA3530Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x15C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x92u);
    enter(c, esp, 0xB67700u, 0xA35326u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35337u);  // LuaObject_Destruct
    push(c, 0xCFA714u);  // "Kamikaze"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA3534Du);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x94u);
    enter(c, esp, 0xB67720u, 0xA35363u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x95u);
    enter(c, esp, 0xB66270u, 0xA35372u);  // LuaObject_GetNumber
    memory<float>(esi + 0x160) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x94u);
    enter(c, esp, 0xB67700u, 0xA35389u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA3539Au);  // LuaObject_Destruct
    push(c, 0xD237BCu);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA353B0u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x96u);
    enter(c, esp, 0xB67720u, 0xA353C6u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x97u);
    enter(c, esp, 0xB66270u, 0xA353D5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x174) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x96u);
    enter(c, esp, 0xB67700u, 0xA353ECu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA353FDu);  // LuaObject_Destruct
    push(c, 0xD237BCu);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35413u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x98u);
    enter(c, esp, 0xB67720u, 0xA35429u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x99u);
    enter(c, esp, 0xB66270u, 0xA35438u);  // LuaObject_GetNumber
    memory<float>(esi + 0x178) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x98u);
    enter(c, esp, 0xB67700u, 0xA3544Fu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35460u);  // LuaObject_Destruct
    push(c, 0xD237BCu);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35476u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x9Au);
    enter(c, esp, 0xB67720u, 0xA3548Cu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x9Bu);
    enter(c, esp, 0xB66270u, 0xA3549Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x17C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x9Au);
    enter(c, esp, 0xB67700u, 0xA354B2u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA354C3u);  // LuaObject_Destruct
    push(c, 0xD237BCu);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA354D9u);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x9Cu);
    enter(c, esp, 0xB67720u, 0xA354EFu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x9Du);
    enter(c, esp, 0xB66270u, 0xA354FEu);  // LuaObject_GetNumber
    memory<float>(esi + 0x180) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x9Cu);
    enter(c, esp, 0xB67700u, 0xA35515u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35526u);  // LuaObject_Destruct
    push(c, 0xD237B0u);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA3553Cu);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x9Eu);
    enter(c, esp, 0xB67720u, 0xA35552u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x9Fu);
    enter(c, esp, 0xB66270u, 0xA35561u);  // LuaObject_GetNumber
    memory<float>(esi + 0x164) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x9Eu);
    enter(c, esp, 0xB67700u, 0xA35578u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35589u);  // LuaObject_Destruct
    push(c, 0xD237B0u);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA3559Fu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA0u);
    enter(c, esp, 0xB67720u, 0xA355B5u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA1u);
    enter(c, esp, 0xB66270u, 0xA355C4u);  // LuaObject_GetNumber
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA0u);
    enter(c, esp, 0xB67700u, 0xA355DBu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA355ECu);  // LuaObject_Destruct
    push(c, 0xD237B0u);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35602u);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA2u);
    enter(c, esp, 0xB67720u, 0xA35618u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA3u);
    enter(c, esp, 0xB66270u, 0xA35627u);  // LuaObject_GetNumber
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA2u);
    enter(c, esp, 0xB67700u, 0xA3563Eu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA3564Fu);  // LuaObject_Destruct
    push(c, 0xD237B0u);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA35665u);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA4u);
    enter(c, esp, 0xB67720u, 0xA3567Bu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA5u);
    enter(c, esp, 0xB66270u, 0xA3568Au);  // LuaObject_GetNumber
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA4u);
    enter(c, esp, 0xB67700u, 0xA356A1u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA356B2u);  // LuaObject_Destruct
    push(c, 0xCFA6BCu);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA356C8u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA6u);
    enter(c, esp, 0xB67720u, 0xA356DEu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA7u);
    enter(c, esp, 0xB66270u, 0xA356EDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x184) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA6u);
    enter(c, esp, 0xB67700u, 0xA35704u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35715u);  // LuaObject_Destruct
    push(c, 0xCFA6BCu);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA3572Bu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA8u);
    enter(c, esp, 0xB67720u, 0xA35741u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA9u);
    enter(c, esp, 0xB66270u, 0xA35750u);  // LuaObject_GetNumber
    memory<float>(esi + 0x188) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA8u);
    enter(c, esp, 0xB67700u, 0xA35767u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA35778u);  // LuaObject_Destruct
    push(c, 0xCFA6BCu);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA3578Eu);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xAAu);
    enter(c, esp, 0xB67720u, 0xA357A4u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xABu);
    enter(c, esp, 0xB66270u, 0xA357B3u);  // LuaObject_GetNumber
    memory<float>(esi + 0x18C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAAu);
    enter(c, esp, 0xB67700u, 0xA357CAu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA357DBu);  // LuaObject_Destruct
    push(c, 0xCFA6BCu);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, 0xB67800u, 0xA357F1u);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xACu);
    enter(c, esp, 0xB67720u, 0xA35807u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xADu);
    enter(c, esp, 0xB66270u, 0xA35816u);  // LuaObject_GetNumber
    memory<float>(esi + 0x190) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xACu);
    enter(c, esp, 0xB67700u, 0xA3582Du);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA3583Eu);  // LuaObject_Destruct
    push(c, 0xD237A4u);  // "Constants"
    edx = esp + 0x58;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, 0xB67800u, 0xA35854u);  // LuaObject_GetByName
    push(c, 0xD23790u);  // "AutoMerge_MergeDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x69C) = u8(0xAEu);
    enter(c, esp, 0xB67800u, 0xA3586Fu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD20180u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xAFu);
    enter(c, esp, 0xB66330u, 0xA35888u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x20C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA3589Fu);  // LuaObject_Destruct
    push(c, 0xD2377Cu);  // "AutoMerge_LeaveDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA358B2u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFD714u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB0u);
    enter(c, esp, 0xB66330u, 0xA358CBu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x210) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA358E2u);  // LuaObject_Destruct
    push(c, 0xD23760u);  // "PartyPresence_DistanceMin"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA358F5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD0946Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB1u);
    enter(c, esp, 0xB66330u, 0xA3590Eu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35925u);  // LuaObject_Destruct
    push(c, 0xD23744u);  // "PartyPresence_DistanceMax"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35938u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3D64u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB2u);
    enter(c, esp, 0xB66330u, 0xA35951u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x198) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35968u);  // LuaObject_Destruct
    push(c, 0xD23728u);  // "Capture_ArriveToRangeTime"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA3597Bu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB3u);
    enter(c, esp, 0xB66330u, 0xA35994u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x19C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA359ABu);  // LuaObject_Destruct
    push(c, 0xD23704u);  // "Capture_CapturePointResourceValue"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA359BEu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE4D90u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB4u);
    enter(c, esp, 0xB66330u, 0xA359D7u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA359EEu);  // LuaObject_Destruct
    push(c, 0xD236ECu);  // "Capture_MinimalResource"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35A01u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3808u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB5u);
    enter(c, esp, 0xB66330u, 0xA35A1Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35A31u);  // LuaObject_Destruct
    push(c, 0xD236CCu);  // "Capture_CollectDefendersDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35A44u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD1AF84u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB6u);
    enter(c, esp, 0xB66330u, 0xA35A5Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35A74u);  // LuaObject_Destruct
    push(c, 0xD236A8u);  // "Capture_ActAttackTargetWeightMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35A87u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xB7u);
    enter(c, esp, 0xB661B0u, 0xA35A96u);  // LuaObject_IsTable
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35AABu);  // LuaObject_Destruct
    { const u8 left = memory<u8>(esp + 0x2B), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, 0xD236A8u);  // "Capture_ActAttackTargetWeightMul"
    ecx = esp + 0x58;
    if (zero) goto atA35C60;
    eax = esp + 0x30;
    push(c, eax);
    enter(c, esp, 0xB67800u, 0xA35AC9u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xB8u);
    enter(c, esp, 0xB67720u, 0xA35ADFu);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE3D08u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB9u);
    enter(c, esp, 0xB66330u, 0xA35AF8u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xB8u);
    enter(c, esp, 0xB67700u, 0xA35B0Fu);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35B20u);  // LuaObject_Destruct
    push(c, 0xD236A8u);  // "Capture_ActAttackTargetWeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35B33u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xBAu);
    enter(c, esp, 0xB67720u, 0xA35B49u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE380Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xBBu);
    enter(c, esp, 0xB66330u, 0xA35B62u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xBAu);
    enter(c, esp, 0xB67700u, 0xA35B79u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35B8Au);  // LuaObject_Destruct
    push(c, 0xD23680u);  // "Capture_ActAttackTargetWeightMulDist"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35B9Du);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xBCu);
    enter(c, esp, 0xB67720u, 0xA35BB3u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCFA424u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xBDu);
    enter(c, esp, 0xB66330u, 0xA35BCCu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xBCu);
    enter(c, esp, 0xB67700u, 0xA35BE3u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35BF4u);  // LuaObject_Destruct
    push(c, 0xD23680u);  // "Capture_ActAttackTargetWeightMulDist"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35C07u);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xBEu);
    enter(c, esp, 0xB67720u, 0xA35C1Du);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCEFFE0u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xBFu);
    enter(c, esp, 0xB66330u, 0xA35C36u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xBEu);
    enter(c, esp, 0xB67700u, 0xA35C4Du);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35C5Eu);  // LuaObject_Destruct
    goto atA35CC6;
atA35C60:
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, 0xB67800u, 0xA35C6Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC0u);
    enter(c, esp, 0xB66330u, 0xA35C83u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35C9Au);  // LuaObject_Destruct
    fpu.push(memory<float>(esi + 0x1AC));
    { const u32 bits = memory<u32>(0xCE3804u); x0 = {}; x0.u[0] = bits; }
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    memory<u32>(esi + 0x1B4) = x0.u[0];
    { const u32 bits = memory<u32>(0xCFFD60u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1B8) = x0.u[0];
atA35CC6:
    if (s32(edi) >= 3) goto atA35DE8;
    push(c, 0xD2366Cu);  // "Capture_SpawnDelay"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35CE2u);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xC1u);
    enter(c, esp, 0xB67720u, 0xA35CF8u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE38C8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC2u);
    enter(c, esp, 0xB66330u, 0xA35D11u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xC1u);
    enter(c, esp, 0xB67700u, 0xA35D28u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35D39u);  // LuaObject_Destruct
    push(c, 0xD2366Cu);  // "Capture_SpawnDelay"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35D4Cu);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xC3u);
    enter(c, esp, 0xB67720u, 0xA35D62u);  // LuaObject_GetByIndex
    fpu.push(memory<float>(0xCE3850u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC4u);
    enter(c, esp, 0xB66330u, 0xA35D7Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xC3u);
    enter(c, esp, 0xB67700u, 0xA35D92u);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35DA3u);  // LuaObject_Destruct
    push(c, 0xD23654u);  // "Capture_SpawnDelayTime"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35DB6u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD05804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC5u);
    enter(c, esp, 0xB66330u, 0xA35DCFu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1CC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35DE6u);  // LuaObject_Destruct
    goto atA35E18;
atA35DE8:
    { const u32 bits = memory<u32>(0xCEB4D4u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C4) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE38B8u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C8) = x0.u[0];
    { const u32 bits = memory<u32>(0xD05804u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1CC) = x0.u[0];
atA35E18:
    push(c, 0xD23634u);  // "Capture_MinimalCBTargetWeight"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35E2Bu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC6u);
    enter(c, esp, 0xB66330u, 0xA35E44u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1BC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35E5Bu);  // LuaObject_Destruct
    push(c, 0xD23608u);  // "Capture_CommandBuildingStrategicWeightMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35E6Eu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE74F8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC7u);
    enter(c, esp, 0xB66330u, 0xA35E87u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35E9Eu);  // LuaObject_Destruct
    push(c, 0xD235E8u);  // "FreeAttack_ObjectiveTargetMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35EB1u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC8u);
    enter(c, esp, 0xB66330u, 0xA35ECAu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35EE1u);  // LuaObject_Destruct
    push(c, 0xD235D4u);  // "FreeAttack_NearDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35EF4u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD1AF84u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC9u);
    enter(c, esp, 0xB66330u, 0xA35F0Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35F24u);  // LuaObject_Destruct
    push(c, 0xD235C0u);  // "FreeAttack_FarDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35F37u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3968u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCAu);
    enter(c, esp, 0xB66330u, 0xA35F50u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35F67u);  // LuaObject_Destruct
    push(c, 0xD235A0u);  // "FreeAttack_ExistingTargetMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35F7Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCBu);
    enter(c, esp, 0xB66330u, 0xA35F93u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1DC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35FAAu);  // LuaObject_Destruct
    push(c, 0xD23588u);  // "Defend_MergeTargetDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA35FBDu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFFD60u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCCu);
    enter(c, esp, 0xB66330u, 0xA35FD6u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1E0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA35FEDu);  // LuaObject_Destruct
    push(c, 0xD23570u);  // "Defend_MergeGroupsDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36000u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE397Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCDu);
    enter(c, esp, 0xB66330u, 0xA36019u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1E4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36030u);  // LuaObject_Destruct
    push(c, 0xD23554u);  // "Defend_CollectEnemiesDist"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36043u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD23550u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCEu);
    enter(c, esp, 0xB66330u, 0xA3605Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1E8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36073u);  // LuaObject_Destruct
    push(c, 0xD23530u);  // "Defend_AgainstEnemyResourceMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36086u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xCFu);
    enter(c, esp, 0xB66330u, 0xA3609Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1EC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA360B2u);  // LuaObject_Destruct
    push(c, 0xD23518u);  // "Defend_MinimalResource"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA360C5u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE386Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD0u);
    enter(c, esp, 0xB66330u, 0xA360DEu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1F0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA360F5u);  // LuaObject_Destruct
    if (s32(edi) >= 3) goto atA3613E;
    push(c, 0xD23500u);  // "Defend_ResourcePercent"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA3610Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF6560u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD1u);
    enter(c, esp, 0xB66330u, 0xA36126u);  // LuaReference_GetFloatOrDefault
    memory<float>(edi * 4 + 0xF8A8BC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA3613Eu);  // LuaObject_Destruct
atA3613E:
    push(c, 0xD234ECu);  // "CautionMove_Dist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36151u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD02F60u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD2u);
    enter(c, esp, 0xB66330u, 0xA3616Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1F4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36181u);  // LuaObject_Destruct
    push(c, 0xD234D4u);  // "CloseAttack_CollectDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36194u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD1AF84u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD3u);
    enter(c, esp, 0xB66330u, 0xA361ADu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1F8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA361C4u);  // LuaObject_Destruct
    push(c, 0xD234BCu);  // "CloseAttack_NearDist"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA361D7u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCFA424u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD4u);
    enter(c, esp, 0xB66330u, 0xA361F0u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1FC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36207u);  // LuaObject_Destruct
    push(c, 0xD234A8u);  // "CloseAttack_FarDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA3621Au);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD02F60u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD5u);
    enter(c, esp, 0xB66330u, 0xA36233u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x200) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA3624Au);  // LuaObject_Destruct
    push(c, 0xD23488u);  // "CloseAttack_ExistingTargetMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA3625Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD6u);
    enter(c, esp, 0xB66330u, 0xA36276u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x204) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA3628Du);  // LuaObject_Destruct
    push(c, 0xD23464u);  // "CloseAttack_TargetGroupMemberMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA362A0u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD7u);
    enter(c, esp, 0xB66330u, 0xA362B9u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x208) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA362D0u);  // LuaObject_Destruct
    push(c, 0xD23450u);  // "Formation_UnitDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA362E3u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3AE8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD8u);
    enter(c, esp, 0xB66330u, 0xA362FCu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x214) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36313u);  // LuaObject_Destruct
    push(c, 0xD23430u);  // "ComposeGroup_ReferenceWeight"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36326u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD9u);
    enter(c, esp, 0xB66330u, 0xA3633Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x218) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36356u);  // LuaObject_Destruct
    push(c, 0xD23414u);  // "ComposeGroup_AttackSumMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36369u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3868u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDAu);
    enter(c, esp, 0xB66330u, 0xA36382u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x21C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36399u);  // LuaObject_Destruct
    push(c, 0xD233ECu);  // "ComposeGroup_AttackerDontAttackPenalty"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA363ACu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDBu);
    enter(c, esp, 0xB66330u, 0xA363C5u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x220) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA363DCu);  // LuaObject_Destruct
    push(c, 0xD233C4u);  // "ComposeGroup_TargetDontAttackedPenalty"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA363EFu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3958u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDCu);
    enter(c, esp, 0xB66330u, 0xA36408u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x224) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA3641Fu);  // LuaObject_Destruct
    push(c, 0xD233A8u);  // "ComposeGroup_RepeatPenalty"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36432u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xDDu);
    enter(c, esp, 0xB66330u, 0xA36447u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x228) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA3645Eu);  // LuaObject_Destruct
    push(c, 0xD23384u);  // "ComposeGroup_SpeedBonusWeightRatio"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36471u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3800u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDEu);
    enter(c, esp, 0xB66330u, 0xA3648Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x22C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA364A1u);  // LuaObject_Destruct
    push(c, 0xD2336Cu);  // "ComposeGroup_SpeedBonus"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA364B4u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xDFu);
    enter(c, esp, 0xB66330u, 0xA364C9u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x230) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA364E0u);  // LuaObject_Destruct
    push(c, 0xD2334Cu);  // "ComposeGroup_GroupCostModifier"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA364F3u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xE0u);
    enter(c, esp, 0xB66330u, 0xA3650Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x234) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36523u);  // LuaObject_Destruct
    push(c, 0xD23324u);  // "ComposeGroup_AttackerAgainstTargetMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36536u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE74F8u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xE1u);
    enter(c, esp, 0xB66330u, 0xA3654Fu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x238) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36566u);  // LuaObject_Destruct
    push(c, 0xD232FCu);  // "ComposeGroup_TargetAgainstAttackerMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, 0xB67800u, 0xA36579u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE7804u));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xE2u);
    enter(c, esp, 0xB66330u, 0xA36592u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x23C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA365A9u);  // LuaObject_Destruct
    if (s32(edi) > 2) goto atA36A55;
    push(c, 0xD232ECu);  // "SupportValues"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, 0xB67800u, 0xA365C8u);  // LuaObject_GetByName
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xE3u);
    enter(c, esp, 0xB661B0u, 0xA365D9u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atA36A44;
    ecx = esp + 0x104;
    enter(c, esp, 0xB65F50u, 0xA365EDu);  // LuaObject_Construct
    push(c, 1);
    eax = esp + 0x188;
    push(c, 0xD232E4u);  // "SV%02d"
    push(c, eax);
    memory<u8>(esp + 0x6A0) = u8(0xE4u);
    enter(c, esp, 0xBF7A6Au, 0xA36609u);  // _sprintf
    esp += 0xCu;
    ecx = esp + 0x184;
    push(c, ecx);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x98) = 2;
    enter(c, esp, 0xB67800u, 0xA3662Du);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x108;
    memory<u8>(esp + 0x698) = u8(0xE5u);
    enter(c, esp, 0xB67690u, 0xA36642u);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE4u);
    enter(c, esp, 0xB67700u, 0xA36653u);  // LuaObject_Destruct
    ecx = esp + 0x104;
    enter(c, esp, 0xB661B0u, 0xA3665Fu);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atA36A30;
    goto atA36670;
atA36670:
    ebp = 0;
    memory<u32>(esp + 0x4C) = ebp;
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x94) = ebp;
    memory<u32>(esp + 0x98) = ebp;
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x10C;
    memory<u8>(esp + 0x69C) = u8(0xE7u);
    enter(c, esp, 0xB67720u, 0xA366A3u);  // LuaObject_GetByIndex
    push(c, 0xCF8594u);  // "invalid"
    ecx = esp + 0x130;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xE8u);
    enter(c, esp, 0xB685C0u, 0xA366BFu);  // LuaObject_ConstructStringOrDefault
    esi = eax;
    edx = esp + 0x4C;
    { const u32 left = edx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xE9u);
    if (zero) goto atA366F7;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, 0x41DD40u, 0xA366DDu);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto atA366F7;
    eax = memory<u32>(esp + 0x4C);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esp + 0x50);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0xA366F4u);  // _memcpy
    esp += 0xCu;
atA366F7:
    ecx = memory<u32>(esp + 0x130);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xE8u);
    if (zero) goto atA36724;
    eax = memory<u32>(esp + 0x12C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA3671Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA36724u);  // SizedStoragePool_ReturnBlock
atA36724:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE7u);
    enter(c, esp, 0xB67700u, 0xA36735u);  // LuaObject_Destruct
    push(c, 2);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x10C;
    enter(c, esp, 0xB67720u, 0xA36748u);  // LuaObject_GetByIndex
    push(c, 0xCF8594u);  // "invalid"
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xEAu);
    enter(c, esp, 0xB685C0u, 0xA36764u);  // LuaObject_ConstructStringOrDefault
    esi = eax;
    edx = esp + 0x94;
    { const u32 left = edx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xEBu);
    if (zero) goto atA367A5;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, 0x41DD40u, 0xA36785u);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto atA367A5;
    eax = memory<u32>(esp + 0x94);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esp + 0x98);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0xA367A2u);  // _memcpy
    esp += 0xCu;
atA367A5:
    ecx = memory<u32>(esp + 0x138);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xEAu);
    if (zero) goto atA367D2;
    eax = memory<u32>(esp + 0x134);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA367CBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA367D2u);  // SizedStoragePool_ReturnBlock
atA367D2:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE7u);
    enter(c, esp, 0xB67700u, 0xA367E3u);  // LuaObject_Destruct
    push(c, 3);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x10C;
    enter(c, esp, 0xB67720u, 0xA367F6u);  // LuaObject_GetByIndex
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xECu);
    enter(c, esp, 0xB66330u, 0xA3680Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x100) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE7u);
    enter(c, esp, 0xB67700u, 0xA36823u);  // LuaObject_Destruct
    eax |= 0xFFFFFFFFu;
    ecx = esp + 0x4C;
    memory<u32>(esp + 0xB4) = eax;
    memory<u32>(esp + 0xB8) = eax;
    ebp = 0;
    enter(c, esp, 0x419CA0u, 0xA3683Fu);  // NativeString_DataOrEmpty
    ecx = esp + 0x94;
    memory<u32>(esp + 0xFC) = eax;
    enter(c, esp, 0x419CA0u, 0xA36852u);  // NativeString_DataOrEmpty
    memory<u32>(esp + 0xF8) = eax;
    esp = esp;
atA36860:
    eax = memory<u32>(ebp * 4 + 0xE0CD80);
    ecx = memory<u32>(esp + 0xFC);
    esi = eax;
atA36870:
    setLow(edx, memory<u8>(ecx));
    { const u8 left = u8(edx), right = memory<u8>(esi), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA36890;
    if (u8(edx) == 0) goto atA3688C;
    setLow(edx, memory<u8>(ecx + 1));
    { const u8 left = u8(edx), right = memory<u8>(esi + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA36890;
    ecx += 2;
    esi += 2;
    if (u8(edx) != 0) goto atA36870;
atA3688C:
    ecx = 0;
    goto atA36895;
atA36890:
    { const u64 left = ecx, right = u64(ecx) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(ecx) - int(carry); ecx = result; carry = left < right; }
    ecx = ecx - 0xFFFFFFFFu - u32(carry);
atA36895:
    if (ecx != 0) goto atA368A0;
    memory<u32>(esp + 0xB4) = ebp;
atA368A0:
    ecx = memory<u32>(esp + 0xF8);
    esi = eax;
    esp = esp;
atA368B0:
    setLow(edx, memory<u8>(ecx));
    { const u8 left = u8(edx), right = memory<u8>(esi), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA368D0;
    if (u8(edx) == 0) goto atA368CC;
    setLow(edx, memory<u8>(ecx + 1));
    { const u8 left = u8(edx), right = memory<u8>(esi + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA368D0;
    ecx += 2;
    esi += 2;
    if (u8(edx) != 0) goto atA368B0;
atA368CC:
    ecx = 0;
    goto atA368D5;
atA368D0:
    { const u64 left = ecx, right = u64(ecx) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(ecx) - int(carry); ecx = result; carry = left < right; }
    ecx = ecx - 0xFFFFFFFFu - u32(carry);
atA368D5:
    if (ecx != 0) goto atA368E4;
    eax = ebp;
    memory<u32>(esp + 0xB8) = eax;
    goto atA368EB;
atA368E4:
    eax = memory<u32>(esp + 0xB8);
atA368EB:
    ecx = memory<u32>(esp + 0xB4);
    if (s32(ecx) < 0) goto atA368FA;
    if (s32(eax) >= 0) goto atA36906;
atA368FA:
    ebp += 1;
    if (s32(ebp) < 97) goto atA36860;
atA36906:
    if (s32(ecx) < 0) goto atA3695C;
    if (s32(eax) < 0) goto atA3695C;
    ecx = memory<u32>(esp + 0xB4);
    edx = memory<u32>(esp + 0xB8);
    { const u32 bits = memory<u32>(esp + 0x100); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x13C) = ecx;
    memory<u32>(esp + 0x140) = edx;
    edx = memory<u32>(esp + 0xF4);
    ecx = edi;
    eax = esp + 0x13C;
    ecx = ecx << 4;
    push(c, eax);
    ecx = ecx + edx + 0xFA8;
    memory<u32>(esp + 0x148) = x0.u[0];
    enter(c, esp, 0xA33530u, 0xA3695Cu);
atA3695C:
    { const u32 left = memory<u32>(esp + 0x98), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xE6u);
    if (zero) goto atA3698F;
    eax = memory<u32>(esp + 0x94);
    eax += 1;
    push(c, 1);
    push(c, eax);
    eax = memory<u32>(esp + 0xA0);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xA36988u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA3698Fu);  // SizedStoragePool_ReturnBlock
atA3698F:
    { const u32 left = memory<u32>(esp + 0x50), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xE4u);
    if (zero) goto atA369B9;
    eax = memory<u32>(esp + 0x4C);
    ecx = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA369B2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA369B9u);  // SizedStoragePool_ReturnBlock
atA369B9:
    esi = memory<u32>(esp + 0x90);
    push(c, esi);
    edx = esp + 0x188;
    push(c, 0xD232E4u);  // "SV%02d"
    push(c, edx);
    enter(c, esp, 0xBF7A6Au, 0xA369D3u);  // _sprintf
    esp += 0xCu;
    eax = esp + 0x184;
    push(c, eax);
    ecx = esp + 0x18;
    push(c, ecx);
    esi += 1;
    ecx = esp + 0x34;
    memory<u32>(esp + 0x98) = esi;
    enter(c, esp, 0xB67800u, 0xA369F6u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x108;
    memory<u8>(esp + 0x698) = u8(0xE5u);
    enter(c, esp, 0xB67690u, 0xA36A0Bu);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE4u);
    enter(c, esp, 0xB67700u, 0xA36A1Cu);  // LuaObject_Destruct
    ecx = esp + 0x104;
    enter(c, esp, 0xB661B0u, 0xA36A28u);  // LuaObject_IsTable
    if (u8(eax) != 0) goto atA36670;
atA36A30:
    ecx = esp + 0x104;
    memory<u8>(esp + 0x694) = u8(0xE3u);
    enter(c, esp, 0xB67700u, 0xA36A44u);  // LuaObject_Destruct
atA36A44:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA36A55u);  // LuaObject_Destruct
atA36A55:
    push(c, 0xD232C8u);  // "ForcedTargetWeightValues"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, 0xB67800u, 0xA36A6Eu);  // LuaObject_GetByName
    ecx = esp + 0x15C;
    memory<u8>(esp + 0x694) = u8(0xEDu);
    enter(c, esp, 0xB661B0u, 0xA36A82u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atA37052;
    ecx = esp + 0xBC;
    enter(c, esp, 0xB65F50u, 0xA36A96u);  // LuaObject_Construct
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x164;
    memory<u8>(esp + 0x69C) = u8(0xEEu);
    enter(c, esp, 0xB67720u, 0xA36AB1u);  // LuaObject_GetByIndex
    push(c, eax);
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x698) = u8(0xEFu);
    enter(c, esp, 0xB67690u, 0xA36AC6u);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36AD7u);  // LuaObject_Destruct
    ecx = esp + 0xBC;
    memory<u32>(esp + 0x90) = 2;
    enter(c, esp, 0xB661B0u, 0xA36AEEu);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atA37037;
atA36AF6:
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36B09u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF0u);
    enter(c, esp, 0xB660A0u, 0xA36B18u);  // LuaObject_IsString
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36B2Du);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x2B) == 0) goto atA36C5D;
    esi = 0;
    memory<u32>(esp + 0xD8) = esi;
    memory<u32>(esp + 0xDC) = esi;
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x69C) = u8(0xF1u);
    enter(c, esp, 0xB67720u, 0xA36B63u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF2u);
    enter(c, esp, 0xB662B0u, 0xA36B72u);  // LuaObject_GetString
    ebp = eax;
    if (ebp == esi) goto atA36BC2;
    esi = ebp;
    ecx = esi + 1;
    ecx = ecx;
atA36B80:
    setLow(eax, memory<u8>(esi));
    esi += 1;
    if (u8(eax) != 0) goto atA36B80;
    esi -= ecx;
    if (esi == 0) goto atA36BC2;
    edi = esi + 1;
    enter(c, esp, 0x419CC0u, 0xA36B97u);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0xA36BA1u);  // SizedStoragePool_AllocateBlock
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xDC) = eax;
    memory<u32>(esp + 0xD8) = esi;
    memory<u8>(esi + eax) = u8(0);
    if (zero) goto atA36BC2;
    push(c, esi);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA36BBFu);  // _memcpy
    esp += 0xCu;
atA36BC2:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xF1u);
    enter(c, esp, 0xB67700u, 0xA36BD3u);  // LuaObject_Destruct
    ecx = esp + 0xD8;
    edi |= 0xFFFFFFFFu;
    ebp = 0;
    enter(c, esp, 0x419CA0u, 0xA36BE4u);  // NativeString_DataOrEmpty
atA36BE4:
    esi = memory<u32>(ebp * 4 + 0xE0CD80);
    ecx = eax;
    ecx = ecx;
atA36BF0:
    setLow(edx, memory<u8>(ecx));
    { const u8 left = u8(edx), right = memory<u8>(esi), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA36C10;
    if (u8(edx) == 0) goto atA36C0C;
    setLow(edx, memory<u8>(ecx + 1));
    { const u8 left = u8(edx), right = memory<u8>(esi + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA36C10;
    ecx += 2;
    esi += 2;
    if (u8(edx) != 0) goto atA36BF0;
atA36C0C:
    ecx = 0;
    goto atA36C15;
atA36C10:
    { const u64 left = ecx, right = u64(ecx) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(ecx) - int(carry); ecx = result; carry = left < right; }
    ecx = ecx - 0xFFFFFFFFu - u32(carry);
atA36C15:
    if (ecx == 0) goto atA36C23;
    ebp += 1;
    if (s32(ebp) < 97) goto atA36BE4;
    goto atA36C25;
atA36C23:
    edi = ebp;
atA36C25:
    ecx = memory<u32>(esp + 0xDC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x2C) = edi;
    memory<u8>(esp + 0x49) = u8(0);
    memory<u8>(esp + 0x694) = u8(0xEEu);
    if (zero) goto atA36C99;
    eax = memory<u32>(esp + 0xD8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA36C54u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA36C5Bu);  // SizedStoragePool_ReturnBlock
    goto atA36C99;
atA36C5D:
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36C70u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF3u);
    enter(c, esp, 0xB66290u, 0xA36C7Fu);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x2C) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36C94u);  // LuaObject_Destruct
    memory<u8>(esp + 0x49) = u8(1);
atA36C99:
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36CACu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF4u);
    enter(c, esp, 0xB660A0u, 0xA36CBBu);  // LuaObject_IsString
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36CD0u);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x2B) == 0) goto atA36DFD;
    esi = 0;
    memory<u32>(esp + 0xD0) = esi;
    memory<u32>(esp + 0xD4) = esi;
    push(c, 2);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x69C) = u8(0xF5u);
    enter(c, esp, 0xB67720u, 0xA36D06u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF6u);
    enter(c, esp, 0xB662B0u, 0xA36D15u);  // LuaObject_GetString
    ebp = eax;
    if (ebp == esi) goto atA36D62;
    esi = ebp;
    ecx = esi + 1;
atA36D20:
    setLow(eax, memory<u8>(esi));
    esi += 1;
    if (u8(eax) != 0) goto atA36D20;
    esi -= ecx;
    if (esi == 0) goto atA36D62;
    edi = esi + 1;
    enter(c, esp, 0x419CC0u, 0xA36D37u);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0xA36D41u);  // SizedStoragePool_AllocateBlock
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xD4) = eax;
    memory<u32>(esp + 0xD0) = esi;
    memory<u8>(eax + esi) = u8(0);
    if (zero) goto atA36D62;
    push(c, esi);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA36D5Fu);  // _memcpy
    esp += 0xCu;
atA36D62:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xF5u);
    enter(c, esp, 0xB67700u, 0xA36D73u);  // LuaObject_Destruct
    ecx = esp + 0xD0;
    edi |= 0xFFFFFFFFu;
    ebp = 0;
    enter(c, esp, 0x419CA0u, 0xA36D84u);  // NativeString_DataOrEmpty
atA36D84:
    esi = memory<u32>(ebp * 4 + 0xE0CD80);
    ecx = eax;
    ecx = ecx;
atA36D90:
    setLow(edx, memory<u8>(ecx));
    { const u8 left = u8(edx), right = memory<u8>(esi), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA36DB0;
    if (u8(edx) == 0) goto atA36DAC;
    setLow(edx, memory<u8>(ecx + 1));
    { const u8 left = u8(edx), right = memory<u8>(esi + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA36DB0;
    ecx += 2;
    esi += 2;
    if (u8(edx) != 0) goto atA36D90;
atA36DAC:
    ecx = 0;
    goto atA36DB5;
atA36DB0:
    { const u64 left = ecx, right = u64(ecx) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(ecx) - int(carry); ecx = result; carry = left < right; }
    ecx = ecx - 0xFFFFFFFFu - u32(carry);
atA36DB5:
    if (ecx == 0) goto atA36DC3;
    ebp += 1;
    if (s32(ebp) < 97) goto atA36D84;
    goto atA36DC5;
atA36DC3:
    edi = ebp;
atA36DC5:
    ecx = memory<u32>(esp + 0xD4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x30) = edi;
    memory<u8>(esp + 0x4A) = u8(0);
    memory<u8>(esp + 0x694) = u8(0xEEu);
    if (zero) goto atA36E39;
    eax = memory<u32>(esp + 0xD0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA36DF4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA36DFBu);  // SizedStoragePool_ReturnBlock
    goto atA36E39;
atA36DFD:
    push(c, 2);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36E10u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF7u);
    enter(c, esp, 0xB66290u, 0xA36E1Fu);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x30) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36E34u);  // LuaObject_Destruct
    memory<u8>(esp + 0x4A) = u8(1);
atA36E39:
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36E4Cu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF8u);
    enter(c, esp, 0xB66250u, 0xA36E5Bu);  // LuaObject_GetBoolean
    ecx = esp + 0x14;
    memory<u8>(esp + 0x34) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36E70u);  // LuaObject_Destruct
    push(c, 5);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36E83u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF9u);
    enter(c, esp, 0xB65FB0u, 0xA36E92u);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36EAAu);  // LuaObject_Destruct
    { const u8 left = memory<u8>(esp + 0x2B), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, 4);
    if (zero) goto atA36F87;
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x44) = u8(1);
    enter(c, esp, 0xB67720u, 0xA36ECDu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFAu);
    enter(c, esp, 0xB66290u, 0xA36EDCu);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x40) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36EF1u);  // LuaObject_Destruct
    push(c, 5);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36F04u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFBu);
    enter(c, esp, 0xB66290u, 0xA36F13u);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x44) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36F28u);  // LuaObject_Destruct
    push(c, 6);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36F3Bu);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFCu);
    enter(c, esp, 0xB66250u, 0xA36F4Au);  // LuaObject_GetBoolean
    ecx = esp + 0x14;
    memory<u8>(esp + 0x48) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36F5Fu);  // LuaObject_Destruct
    push(c, 7);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    enter(c, esp, 0xB67720u, 0xA36F72u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFDu);
    enter(c, esp, 0xB66270u, 0xA36F81u);  // LuaObject_GetNumber
    ecx = esp + 0x14;
    goto atA36FB6;
atA36F87:
    ecx = esp + 0x1B0;
    push(c, ecx);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x44) = u8(0);
    enter(c, esp, 0xB67720u, 0xA36FA0u);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFEu);
    enter(c, esp, 0xB66270u, 0xA36FAFu);  // LuaObject_GetNumber
    ecx = esp + 0x1AC;
atA36FB6:
    memory<float>(esp + 0x38) = float(fpu.pop());
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA36FC7u);  // LuaObject_Destruct
    edx = memory<u32>(esp + 0xB0);
    push(c, edx);
    setLow(edx, 0);
    ecx = esp + 0x30;
    enter(c, esp, 0xA32500u, 0xA36FDAu);  // Ai_ForcedTargetWeightInsert
    esi = memory<u32>(esp + 0x90);
    push(c, esi);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x164;
    enter(c, esp, 0xB67720u, 0xA36FF3u);  // LuaObject_GetByIndex
    push(c, eax);
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x698) = u8(0xEFu);
    enter(c, esp, 0xB67690u, 0xA37008u);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, 0xB67700u, 0xA37019u);  // LuaObject_Destruct
    esi += 1;
    ecx = esp + 0xBC;
    memory<u32>(esp + 0x90) = esi;
    enter(c, esp, 0xB661B0u, 0xA3702Fu);  // LuaObject_IsTable
    if (u8(eax) != 0) goto atA36AF6;
atA37037:
    ecx = esp + 0xBC;
    memory<u8>(esp + 0x694) = u8(0xEDu);
    enter(c, esp, 0xB67700u, 0xA3704Bu);  // LuaObject_Destruct
    edi = memory<u32>(esp + 0xB0);
atA37052:
    ecx = esp + 0x15C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, 0xB67700u, 0xA37066u);  // LuaObject_Destruct
    ecx = esp + 0x54;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, 0xB67700u, 0xA37077u);  // LuaObject_Destruct
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, 0xB67700u, 0xA37088u);  // LuaObject_Destruct
    ecx = esp + 0x148;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA3709Bu);  // LuaObject_Destruct
    ecx = esp + 0x68;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, 0xB67700u, 0xA370ACu);  // LuaObject_Destruct
    ecx = esp + 0x9C;
    memory<u8>(esp + 0x694) = u8(6);
    enter(c, esp, 0xB67700u, 0xA370C0u);  // LuaObject_Destruct
    ecx = esp + 0xE0;
    memory<u8>(esp + 0x694) = u8(5);
    enter(c, esp, 0xB67700u, 0xA370D4u);  // LuaObject_Destruct
    edi += 1;
    { const u32 left = edi, right = 7, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0xB0) = edi;
    if (less) goto atA33760;
    ecx = esp + 0x118;
    memory<u8>(esp + 0x694) = u8(0);
    enter(c, esp, 0xB67700u, 0xA370FBu);  // LuaObject_Destruct
    ecx = esp + 0x1C0;
    memory<u32>(esp + 0x694) = 0xFFFFFFFFu;
    enter(c, esp, 0xB669A0u, 0xA37112u);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x68C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0xA335D0, "auto_ai", "Ai_LoadHighLevelGlobals", enter_A335D0},
};
const bool installed = install(rows);
}  // namespace
}
