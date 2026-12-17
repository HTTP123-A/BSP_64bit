// xaia335d0c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia335d0c_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    push(c, game::exe::fn::eh::BSP_Ai_LoadHighLevelGlobals);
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
    enter(c, esp, game::exe::fn::mission::constructScripts, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x38);  // LuaStateOwner_Construct
    esi = 0;
    push(c, 0x41u);
    ecx = esp + 0x1C4;
    memory<u32>(esp + 0x698) = esi;
    enter(c, esp, game::exe::fn::mission::openScripts, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x4F);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = esi;
    memory<u32>(esp + 0x58) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x64);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == esi) goto atA33652;
    ecx = memory<u32>(esp + 0x4C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_global_luaMW_init_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x7F);  // _memcpy
    esp += 0xCu;
atA33652:
    push(c, esi);
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x1C8;
    memory<u8>(esp + 0x69C) = u8(1);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x9C);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x50);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0);
    if (zero) goto atA33693;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xBC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC3);  // SizedStoragePool_ReturnBlock
atA33693:
    push(c, 1);
    push(c, 0x27u);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = esi;
    memory<u32>(esp + 0x58) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD8);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == esi) goto atA336C6;
    ecx = memory<u32>(esp + 0x4C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_datatables_HighLvlAIGlobals_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF3);  // _memcpy
    esp += 0xCu;
atA336C6:
    push(c, esi);
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x1C8;
    memory<u8>(esp + 0x69C) = u8(2);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x110);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x50);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0);
    if (zero) goto atA33707;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x130);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x137);  // SizedStoragePool_ReturnBlock
atA33707:
    eax = esp + 0x170;
    push(c, eax);
    ecx = esp + 0x1C4;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x14B);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::HighLvlAIGlobals);  // "HighLvlAIGlobals"
    ecx = esp + 0x11C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(3);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x167);  // LuaObject_GetByName
    ecx = esp + 0x170;
    memory<u8>(esp + 0x694) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x17B);  // LuaObject_Destruct
    edi = 0;
    memory<u32>(esp + 0xB0) = edi;
    setLow(ebx, 0x23u);
    goto atA33762;
atA33760:
    esi = 0;
atA33762:
    ecx = esp + 0xE0;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x19E);  // LuaObject_Construct
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(6);
    if (!zero) goto atA3379D;
    push(c, game::exe::var::text::IslandCaptureParams_Rookie);  // "IslandCaptureParams_Rookie"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x120;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C0);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(7);
    goto atA3387F;
atA3379D:
    if (edi != 1) goto atA337C5;
    push(c, game::exe::var::text::IslandCaptureParams_Regular);  // "IslandCaptureParams_Regular"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x120;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E8);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(8);
    goto atA3387F;
atA337C5:
    if (edi != 2) goto atA337ED;
    push(c, game::exe::var::text::IslandCaptureParams_Veteran);  // "IslandCaptureParams_Veteran"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x120;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x210);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(9);
    goto atA3387F;
atA337ED:
    if (edi != 3) goto atA33812;
    push(c, game::exe::var::text::DuelParams);  // "DuelParams"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x120;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x238);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xAu);
    goto atA3387F;
atA33812:
    if (edi != 4) goto atA33837;
    push(c, game::exe::var::text::EscortParams);  // "EscortParams"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x120;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x25D);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xBu);
    goto atA3387F;
atA33837:
    if (edi != 5) goto atA3385C;
    push(c, game::exe::var::text::SiegeParams);  // "SiegeParams"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x120;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x282);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xCu);
    goto atA3387F;
atA3385C:
    if (edi != 6) goto atA3389D;
    push(c, game::exe::var::text::CompetitiveParams);  // "CompetitiveParams"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x120;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A7);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0xDu);
atA3387F:
    push(c, eax);
    ecx = esp + 0xE4;
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2BC);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2CD);  // LuaObject_Destruct
atA3389D:
    push(c, game::exe::var::text::UnitWeights);  // "UnitWeights"
    eax = esp + 0xA0;
    push(c, eax);
    ecx = esp + 0xE8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E6);  // LuaObject_GetByName
    push(c, game::exe::var::text::MotherShip);  // "MotherShip"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x69C) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x304);  // LuaObject_GetByName
    ecx = memory<u32>(esp + 0xF4);
    edx = edi;
    edx = edx * 0x23Cu;
    esi = edx + ecx;
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x325);  // LuaObject_GetNumber
    ecx = esp + 0x14;
    memory<float>(esi + 4) = float(fpu.pop());
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x339);  // LuaObject_Destruct
    push(c, game::exe::var::text::BattleShip);  // "BattleShip"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x34F);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x10u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x35E);  // LuaObject_GetNumber
    memory<float>(esi + 8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x372);  // LuaObject_Destruct
    push(c, game::exe::var::text::CommandBuilding);  // "CommandBuilding"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x388);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x11u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x397);  // LuaObject_GetNumber
    memory<float>(esi + 0xC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3AB);  // LuaObject_Destruct
    push(c, game::exe::var::text::Landfort);  // "Landfort"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3C1);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x12u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3D0);  // LuaObject_GetNumber
    memory<float>(esi + 0x10) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3E4);  // LuaObject_Destruct
    push(c, game::exe::var::text::Cruiser);  // "Cruiser"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3FA);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x13u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x409);  // LuaObject_GetNumber
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x41D);  // LuaObject_Destruct
    push(c, game::exe::var::text::Destroyer);  // "Destroyer"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x433);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x14u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x442);  // LuaObject_GetNumber
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x456);  // LuaObject_Destruct
    push(c, game::exe::var::text::Submarine);  // "Submarine"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x46C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x15u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x47B);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x48F);  // LuaObject_Destruct
    push(c, game::exe::var::text::LandingShip);  // "LandingShip"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x4A5);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x16u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x4B4);  // LuaObject_GetNumber
    memory<float>(esi + 0x20) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x4C8);  // LuaObject_Destruct
    push(c, game::exe::var::text::Cargo);  // "Cargo"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x4DE);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x17u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x4ED);  // LuaObject_GetNumber
    memory<float>(esi + 0x24) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x501);  // LuaObject_Destruct
    push(c, game::exe::var::text::TBoat);  // "TBoat"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x517);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x18u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x526);  // LuaObject_GetNumber
    memory<float>(esi + 0x28) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x53A);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelBomber);  // "LevelBomber"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x550);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x19u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x55F);  // LuaObject_GetNumber
    memory<float>(esi + 0x2C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x573);  // LuaObject_Destruct
    push(c, game::exe::var::text::KamikazePlane);  // "KamikazePlane"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x589);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0x1Au);
    ecx = eax;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x598);  // LuaObject_GetNumber
    memory<float>(esi + 0x30) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x5AC);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoBomber);  // "TorpedoBomber"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x5C2);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x5D1);  // LuaObject_GetNumber
    memory<float>(esi + 0x34) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x5E5);  // LuaObject_Destruct
    push(c, game::exe::var::text::DiveBomber);  // "DiveBomber"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x5FB);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x60A);  // LuaObject_GetNumber
    memory<float>(esi + 0x38) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x61E);  // LuaObject_Destruct
    push(c, game::exe::var::text::Fighter);  // "Fighter"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x634);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x643);  // LuaObject_GetNumber
    memory<float>(esi + 0x3C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x657);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReconPlaneSmall);  // "ReconPlaneSmall"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x66D);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x67C);  // LuaObject_GetNumber
    memory<float>(esi + 0x40) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x690);  // LuaObject_Destruct
    push(c, game::exe::var::text::ReconPlaneLarge);  // "ReconPlaneLarge"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x6A6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x6B5);  // LuaObject_GetNumber
    memory<float>(esi + 0x44) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x6C9);  // LuaObject_Destruct
    push(c, game::exe::var::text::OtherShip);  // "OtherShip"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x6DF);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x20u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x6EE);  // LuaObject_GetNumber
    memory<float>(esi + 0x48) = float(fpu.pop());
    memory<u8>(esp + 0x694) = u8(0xEu);
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x702);  // LuaObject_Destruct
    push(c, game::exe::var::text::OtherPlane);  // "OtherPlane"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x718);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x21u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x727);  // LuaObject_GetNumber
    memory<float>(esi + 0x4C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x73B);  // LuaObject_Destruct
    push(c, game::exe::var::text::Other);  // "Other"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x751);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x22u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x760);  // LuaObject_GetNumber
    memory<float>(esi + 0x50) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x774);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackerVSTarget);  // "AttackerVSTarget"
    eax = esp + 0x6C;
    push(c, eax);
    ecx = esp + 0xE8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x78A);  // LuaObject_GetByName
    push(c, game::exe::var::text::ValueRandomMul);  // "ValueRandomMul"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x70;
    memory<u8>(esp + 0x69C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x7A4);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x24u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x7BA);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x25u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x7C9);  // LuaObject_GetNumber
    memory<float>(esi + 0x54) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x24u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x7DD);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x7ED);  // LuaObject_Destruct
    push(c, game::exe::var::text::ValueRandomMul);  // "ValueRandomMul"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x800);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x26u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x816);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x27u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x825);  // LuaObject_GetNumber
    memory<float>(esi + 0x58) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x26u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x839);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x849);  // LuaObject_Destruct
    push(c, game::exe::var::text::DogfightEquipmentPenalty);  // "DogfightEquipmentPenalty"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x85C);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x28u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x86B);  // LuaObject_GetNumber
    memory<float>(esi + 0x5C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x87E);  // LuaObject_Destruct
    push(c, game::exe::var::text::MaxTargetKillRatio);  // "MaxTargetKillRatio"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x891);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x29u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x8A0);  // LuaObject_GetNumber
    memory<float>(esi + 0x60) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x8B3);  // LuaObject_Destruct
    push(c, game::exe::var::text::DamageCalcTime);  // "DamageCalcTime"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x8C6);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x2Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x8D5);  // LuaObject_GetNumber
    memory<float>(esi + 0x64) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x8E8);  // LuaObject_Destruct
    push(c, game::exe::var::text::AttackerReferenceSpeed);  // "AttackerReferenceSpeed"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x8FB);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x914);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x68) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x927);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_SmallLandingShipSurviveMul);  // "Capture_SmallLandingShipSurviveMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x93A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEE07C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x953);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x6C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x966);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_InRangeCaptureMul);  // "Capture_InRangeCaptureMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x979);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Du);
    ecx = eax;
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x992);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x9A5);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_LandedCaptureMul);  // "Capture_LandedCaptureMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x9B8);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x9D1);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x74) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x9E4);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_LandedDamageMul);  // "Capture_LandedDamageMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x9F7);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x2Fu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xA10);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x78) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xA23);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipDistWeight_AriveDist);  // "ShipDistWeight_AriveDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xA36);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1AF84));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x30u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xA4F);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xDC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xA65);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipDistWeight_TravelTime);  // "ShipDistWeight_TravelTime"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xA78);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x31u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xA8E);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEB4B0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x32u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xAA7);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xE0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x31u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xABE);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xACE);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipDistWeight_TravelTime);  // "ShipDistWeight_TravelTime"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xAE1);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x33u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xAF7);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3AE8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x34u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB10);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xE4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x33u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB27);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB37);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipDistWeight_WeightMul);  // "ShipDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB4A);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x35u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB60);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0x36u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB75);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xEC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x35u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB8C);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xB9C);  // LuaObject_Destruct
    push(c, game::exe::var::text::ShipDistWeight_WeightMul);  // "ShipDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xBAF);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x37u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xBC5);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x38u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xBDE);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xE8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x37u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xBF5);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC05);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneDistWeight_AriveDist);  // "PlaneDistWeight_AriveDist"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC18);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D0946C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x39u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC31);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xF0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC47);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneDistWeight_TravelTime);  // "PlaneDistWeight_TravelTime"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC5A);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x3Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC70);  // LuaObject_GetByIndex
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC85);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xF4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x3Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xC9C);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xCAC);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneDistWeight_TravelTime);  // "PlaneDistWeight_TravelTime"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xCBF);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x3Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xCD5);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1A918));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x3Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xCEE);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xF8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x3Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD05);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD15);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneDistWeight_WeightMul);  // "PlaneDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD28);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x3Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD3E);  // LuaObject_GetByIndex
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x3Fu);
    ecx = eax;
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD53);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x100) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x3Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD6A);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD7A);  // LuaObject_Destruct
    push(c, game::exe::var::text::PlaneDistWeight_WeightMul);  // "PlaneDistWeight_WeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xD8D);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x40u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xDA3);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0x41u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xDBC);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xFC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x40u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xDD3);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xDE3);  // LuaObject_Destruct
    push(c, game::exe::var::text::DCParams);  // "DCParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xDF6);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x42u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE0C);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x43u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE1B);  // LuaObject_GetNumber
    memory<float>(esi + 0xC4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x42u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE32);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE42);  // LuaObject_Destruct
    push(c, game::exe::var::text::DCParams);  // "DCParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE55);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x44u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE6B);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x45u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE7A);  // LuaObject_GetNumber
    memory<float>(esi + 0xC8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x44u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xE91);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xEA1);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelbombParams);  // "LevelbombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xEB4);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x46u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xECA);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x47u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xED9);  // LuaObject_GetNumber
    memory<float>(esi + 0xAC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x46u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xEF0);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF00);  // LuaObject_Destruct
    push(c, game::exe::var::text::LevelbombParams);  // "LevelbombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF13);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x48u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF29);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x49u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF38);  // LuaObject_GetNumber
    memory<float>(esi + 0xB0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x48u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF4F);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF5F);  // LuaObject_Destruct
    push(c, game::exe::var::text::DivebombParams);  // "DivebombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF72);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x4Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF88);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x4Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xF97);  // LuaObject_GetNumber
    memory<float>(esi + 0xA0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x4Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xFAE);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xFBE);  // LuaObject_Destruct
    push(c, game::exe::var::text::DivebombParams);  // "DivebombParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xFD1);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x4Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xFE7);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x4Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0xFF6);  // LuaObject_GetNumber
    memory<float>(esi + 0xA4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x4Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x100D);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x101D);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoParams);  // "TorpedoParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1030);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1046);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x4Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1055);  // LuaObject_GetNumber
    memory<float>(esi + 0xB8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x106C);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x107C);  // LuaObject_Destruct
    push(c, game::exe::var::text::TorpedoParams);  // "TorpedoParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x108F);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x50u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x10A5);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x51u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x10B4);  // LuaObject_GetNumber
    memory<float>(esi + 0xBC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x50u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x10CB);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x10DB);  // LuaObject_Destruct
    push(c, game::exe::var::text::BigRocketParams);  // "BigRocketParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x10EE);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x52u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1104);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x53u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1113);  // LuaObject_GetNumber
    memory<float>(esi + 0xD0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x52u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x112A);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x113A);  // LuaObject_Destruct
    push(c, game::exe::var::text::BigRocketParams);  // "BigRocketParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x114D);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x54u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1163);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x55u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1172);  // LuaObject_GetNumber
    memory<float>(esi + 0xD4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x54u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1189);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1199);  // LuaObject_Destruct
    push(c, game::exe::var::text::DogfightParams);  // "DogfightParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x11AC);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x11C2);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x57u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x11D1);  // LuaObject_GetNumber
    memory<float>(esi + 0x7C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x56u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x11E5);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x11F5);  // LuaObject_Destruct
    push(c, game::exe::var::text::DogfightParams);  // "DogfightParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1208);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x58u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x121E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x59u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x122D);  // LuaObject_GetNumber
    memory<float>(esi + 0x80) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x58u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1244);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1254);  // LuaObject_Destruct
    push(c, game::exe::var::text::DogfightParams);  // "DogfightParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1267);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x5Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x127D);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x128C);  // LuaObject_GetNumber
    memory<float>(esi + 0x84) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x5Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x12A3);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x12B3);  // LuaObject_Destruct
    push(c, game::exe::var::text::StrafeParams);  // "StrafeParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x12C6);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x5Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x12DC);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x5Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x12EB);  // LuaObject_GetNumber
    memory<float>(esi + 0x88) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x5Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1302);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1312);  // LuaObject_Destruct
    push(c, game::exe::var::text::StrafeParams);  // "StrafeParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1325);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x5Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x133B);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x5Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x134A);  // LuaObject_GetNumber
    memory<float>(esi + 0x8C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x5Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1361);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1371);  // LuaObject_Destruct
    push(c, game::exe::var::text::StrafeParams);  // "StrafeParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1384);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x60u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x139A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x61u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x13A9);  // LuaObject_GetNumber
    memory<float>(esi + 0x90) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x60u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x13C0);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x13D0);  // LuaObject_Destruct
    push(c, game::exe::var::text::TailGunParams);  // "TailGunParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x13E3);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x62u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x13F9);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x63u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1408);  // LuaObject_GetNumber
    memory<float>(esi + 0x94) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x62u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x141F);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x142F);  // LuaObject_Destruct
    push(c, game::exe::var::text::TailGunParams);  // "TailGunParams"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1442);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x64u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1458);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x65u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1467);  // LuaObject_GetNumber
    memory<float>(esi + 0x98) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x64u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x147E);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x148E);  // LuaObject_Destruct
    push(c, game::exe::var::text::SpawnAgainstTargets);  // "SpawnAgainstTargets"
    edx = esp + 0x14C;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x14A7);  // LuaObject_GetByName
    push(c, game::exe::var::text::TravelTimeValue);  // "TravelTimeValue"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x150;
    memory<u8>(esp + 0x69C) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x14C5);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x67u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x14DB);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x68u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x14EA);  // LuaObject_GetNumber
    memory<float>(esi + 0x104) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x67u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1501);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1512);  // LuaObject_Destruct
    push(c, game::exe::var::text::TravelTimeValue);  // "TravelTimeValue"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1528);  // LuaObject_GetByName
    memory<u8>(esp + 0x694) = u8(0x69u);
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x153E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x6Au);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x154D);  // LuaObject_GetNumber
    memory<float>(esi + 0x108) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x69u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1564);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1575);  // LuaObject_Destruct
    push(c, game::exe::var::text::TravelTimeMul);  // "TravelTimeMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x158B);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x15A1);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x6Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x15B0);  // LuaObject_GetNumber
    memory<float>(esi + 0x10C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x15C7);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x15D8);  // LuaObject_Destruct
    push(c, game::exe::var::text::TravelTimeMul);  // "TravelTimeMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x150;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x15EE);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x6Du);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1604);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x6Eu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1613);  // LuaObject_GetNumber
    memory<float>(esi + 0x110) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Du);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x162A);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x163B);  // LuaObject_Destruct
    push(c, game::exe::var::text::BulletTypeAccuracy);  // "BulletTypeAccuracy"
    edx = esp + 0x80;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1654);  // LuaObject_GetByName
    push(c, game::exe::var::text::MachineGun);  // "MachineGun"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x84;
    memory<u8>(esp + 0x69C) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1672);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x70u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1688);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x71u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1697);  // LuaObject_GetNumber
    memory<float>(esi + 0x114) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x70u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x16AE);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x16BF);  // LuaObject_Destruct
    push(c, game::exe::var::text::MachineGun);  // "MachineGun"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x16D5);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x72u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x16EB);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x73u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x16FA);  // LuaObject_GetNumber
    memory<float>(esi + 0x118) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x72u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1711);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1722);  // LuaObject_Destruct
    push(c, game::exe::var::text::MachineGun);  // "MachineGun"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1738);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x74u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x174E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x75u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x175D);  // LuaObject_GetNumber
    memory<float>(esi + 0x11C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x74u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1774);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1785);  // LuaObject_Destruct
    push(c, game::exe::var::text::MachineGun);  // "MachineGun"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x179B);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x76u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x17B1);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x77u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x17C0);  // LuaObject_GetNumber
    memory<float>(esi + 0x120) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x76u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x17D7);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x17E8);  // LuaObject_Destruct
    push(c, game::exe::var::text::Artillery);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x17FE);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x78u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1814);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x79u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1823);  // LuaObject_GetNumber
    memory<float>(esi + 0x124) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x78u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x183A);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x184B);  // LuaObject_Destruct
    push(c, game::exe::var::text::Artillery);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1861);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x7Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1877);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x7Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1886);  // LuaObject_GetNumber
    memory<float>(esi + 0x128) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x7Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x189D);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x18AE);  // LuaObject_Destruct
    push(c, game::exe::var::text::Artillery);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x18C4);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x7Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x18DA);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x7Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x18E9);  // LuaObject_GetNumber
    memory<float>(esi + 0x12C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x7Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1900);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1911);  // LuaObject_Destruct
    push(c, game::exe::var::text::Artillery);  // "Artillery"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1927);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x193D);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x7Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x194C);  // LuaObject_GetNumber
    memory<float>(esi + 0x130) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1963);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1974);  // LuaObject_Destruct
    push(c, game::exe::var::text::Bomb);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x198A);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x19A0);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x81u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x19AF);  // LuaObject_GetNumber
    memory<float>(esi + 0x134) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x80u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x19C6);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x19D7);  // LuaObject_Destruct
    push(c, game::exe::var::text::Bomb);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x19ED);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x82u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A03);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x83u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A12);  // LuaObject_GetNumber
    memory<float>(esi + 0x138) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x82u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A29);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A3A);  // LuaObject_Destruct
    push(c, game::exe::var::text::Bomb);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A50);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x84u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A66);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x85u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A75);  // LuaObject_GetNumber
    memory<float>(esi + 0x13C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x84u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A8C);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1A9D);  // LuaObject_Destruct
    push(c, game::exe::var::text::Bomb);  // "Bomb"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1AB3);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x86u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1AC9);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x87u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1AD8);  // LuaObject_GetNumber
    memory<float>(esi + 0x140) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x86u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1AEF);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B00);  // LuaObject_Destruct
    push(c, game::exe::var::text::Torpedo);  // "Torpedo"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B16);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x88u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B2C);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x89u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B3B);  // LuaObject_GetNumber
    memory<float>(esi + 0x144) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x88u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B52);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B63);  // LuaObject_Destruct
    push(c, game::exe::var::text::Torpedo);  // "Torpedo"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B79);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x8Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B8F);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1B9E);  // LuaObject_GetNumber
    memory<float>(esi + 0x148) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x8Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1BB5);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1BC6);  // LuaObject_Destruct
    push(c, game::exe::var::text::DepthCharge);  // "DepthCharge"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1BDC);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Cu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1BEB);  // LuaObject_GetNumber
    memory<float>(esi + 0x14C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C02);  // LuaObject_Destruct
    push(c, game::exe::var::text::Paratroopers);  // "Paratroopers"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C18);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C27);  // LuaObject_GetNumber
    memory<float>(esi + 0x150) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C3E);  // LuaObject_Destruct
    push(c, game::exe::var::text::Kamikaze);  // "Kamikaze"
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C54);  // LuaObject_GetByName
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x8Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C6A);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x8Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C79);  // LuaObject_GetNumber
    memory<float>(esi + 0x154) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x8Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1C90);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1CA1);  // LuaObject_Destruct
    push(c, game::exe::var::text::Kamikaze);  // "Kamikaze"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1CB7);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1CCD);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x91u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1CDC);  // LuaObject_GetNumber
    memory<float>(esi + 0x158) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x90u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1CF3);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D04);  // LuaObject_Destruct
    push(c, game::exe::var::text::Kamikaze);  // "Kamikaze"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D1A);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x92u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D30);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x93u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D3F);  // LuaObject_GetNumber
    memory<float>(esi + 0x15C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x92u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D56);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D67);  // LuaObject_Destruct
    push(c, game::exe::var::text::Kamikaze);  // "Kamikaze"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D7D);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x94u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1D93);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x95u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1DA2);  // LuaObject_GetNumber
    memory<float>(esi + 0x160) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x94u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1DB9);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1DCA);  // LuaObject_Destruct
    push(c, game::exe::var::text::BigRocket);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1DE0);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1DF6);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x97u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E05);  // LuaObject_GetNumber
    memory<float>(esi + 0x174) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x96u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E1C);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E2D);  // LuaObject_Destruct
    push(c, game::exe::var::text::BigRocket);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E43);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x98u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E59);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x99u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E68);  // LuaObject_GetNumber
    memory<float>(esi + 0x178) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x98u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E7F);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1E90);  // LuaObject_Destruct
    push(c, game::exe::var::text::BigRocket);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1EA6);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x9Au);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1EBC);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x9Bu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1ECB);  // LuaObject_GetNumber
    memory<float>(esi + 0x17C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x9Au);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1EE2);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1EF3);  // LuaObject_Destruct
    push(c, game::exe::var::text::BigRocket);  // "BigRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F09);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x9Cu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F1F);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x9Du);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F2E);  // LuaObject_GetNumber
    memory<float>(esi + 0x180) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x9Cu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F45);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F56);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallRocket);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F6C);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0x9Eu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F82);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0x9Fu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1F91);  // LuaObject_GetNumber
    memory<float>(esi + 0x164) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0x9Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1FA8);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1FB9);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallRocket);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1FCF);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA0u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1FE5);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA1u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x1FF4);  // LuaObject_GetNumber
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA0u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x200B);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x201C);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallRocket);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2032);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA2u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2048);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA3u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2057);  // LuaObject_GetNumber
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA2u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x206E);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x207F);  // LuaObject_Destruct
    push(c, game::exe::var::text::SmallRocket);  // "SmallRocket"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2095);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA4u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x20AB);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA5u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x20BA);  // LuaObject_GetNumber
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA4u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x20D1);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x20E2);  // LuaObject_Destruct
    push(c, game::exe::var::text::Flak);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x20F8);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x210E);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA7u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x211D);  // LuaObject_GetNumber
    memory<float>(esi + 0x184) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA6u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2134);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2145);  // LuaObject_Destruct
    push(c, game::exe::var::text::Flak);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x215B);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xA8u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2171);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xA9u);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2180);  // LuaObject_GetNumber
    memory<float>(esi + 0x188) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xA8u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2197);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x21A8);  // LuaObject_Destruct
    push(c, game::exe::var::text::Flak);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x21BE);  // LuaObject_GetByName
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xAAu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x21D4);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xABu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x21E3);  // LuaObject_GetNumber
    memory<float>(esi + 0x18C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x21FA);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x220B);  // LuaObject_Destruct
    push(c, game::exe::var::text::Flak);  // "Flak"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x84;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2221);  // LuaObject_GetByName
    push(c, 4);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xACu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2237);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xADu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2246);  // LuaObject_GetNumber
    memory<float>(esi + 0x190) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xACu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x225D);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x226E);  // LuaObject_Destruct
    push(c, game::exe::var::text::Constants);  // "Constants"
    edx = esp + 0x58;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2284);  // LuaObject_GetByName
    push(c, game::exe::var::text::AutoMerge_MergeDist);  // "AutoMerge_MergeDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x69C) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x229F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D20180));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xAFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x22B8);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x20C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x22CF);  // LuaObject_Destruct
    push(c, game::exe::var::text::AutoMerge_LeaveDist);  // "AutoMerge_LeaveDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x22E2);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFD714));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x22FB);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x210) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2312);  // LuaObject_Destruct
    push(c, game::exe::var::text::PartyPresence_DistanceMin);  // "PartyPresence_DistanceMin"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2325);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D0946C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB1u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x233E);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2355);  // LuaObject_Destruct
    push(c, game::exe::var::text::PartyPresence_DistanceMax);  // "PartyPresence_DistanceMax"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2368);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D64));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB2u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2381);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x198) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2398);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_ArriveToRangeTime);  // "Capture_ArriveToRangeTime"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x23AB);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB3u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x23C4);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x19C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x23DB);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_CapturePointResourceValue);  // "Capture_CapturePointResourceValue"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x23EE);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE4D90));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB4u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2407);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x241E);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_MinimalResource);  // "Capture_MinimalResource"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2431);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3808));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB5u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x244A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2461);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_CollectDefendersDist);  // "Capture_CollectDefendersDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2474);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1AF84));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB6u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x248D);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x24A4);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_ActAttackTargetWeightMul);  // "Capture_ActAttackTargetWeightMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x24B7);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xB7u);
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x24C6);  // LuaObject_IsTable
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x24DB);  // LuaObject_Destruct
    { const u8 left = memory<u8>(esp + 0x2B), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, game::exe::var::text::Capture_ActAttackTargetWeightMul);  // "Capture_ActAttackTargetWeightMul"
    ecx = esp + 0x58;
    if (zero) goto atA35C60;
    eax = esp + 0x30;
    push(c, eax);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x24F9);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xB8u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x250F);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xB9u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2528);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xB8u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x253F);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2550);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_ActAttackTargetWeightMul);  // "Capture_ActAttackTargetWeightMul"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2563);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xBAu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2579);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xBBu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2592);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xBAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x25A9);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x25BA);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_ActAttackTargetWeightMulDist);  // "Capture_ActAttackTargetWeightMulDist"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x25CD);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xBCu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x25E3);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFA424));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xBDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x25FC);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xBCu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2613);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2624);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_ActAttackTargetWeightMulDist);  // "Capture_ActAttackTargetWeightMulDist"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2637);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xBEu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x264D);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEFFE0));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xBFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2666);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1B8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xBEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x267D);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x268E);  // LuaObject_Destruct
    goto atA35CC6;
atA35C60:
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x269A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x26B3);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x26CA);  // LuaObject_Destruct
    fpu.push(memory<float>(esi + 0x1AC));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3804); x0 = {}; x0.u[0] = bits; }
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    memory<u32>(esi + 0x1B4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFFD60); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1B8) = x0.u[0];
atA35CC6:
    if (s32(edi) >= 3) goto atA35DE8;
    push(c, game::exe::var::text::Capture_SpawnDelay);  // "Capture_SpawnDelay"
    eax = esp + 0x30;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2712);  // LuaObject_GetByName
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2728);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38C8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC2u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2741);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xC1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2758);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2769);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_SpawnDelay);  // "Capture_SpawnDelay"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x277C);  // LuaObject_GetByName
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2792);  // LuaObject_GetByIndex
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC4u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x27AB);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xC3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x27C2);  // LuaObject_Destruct
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x27D3);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_SpawnDelayTime);  // "Capture_SpawnDelayTime"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x27E6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC5u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x27FF);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1CC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2816);  // LuaObject_Destruct
    goto atA35E18;
atA35DE8:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05804); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1CC) = x0.u[0];
atA35E18:
    push(c, game::exe::var::text::Capture_MinimalCBTargetWeight);  // "Capture_MinimalCBTargetWeight"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x285B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC6u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2874);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1BC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x288B);  // LuaObject_Destruct
    push(c, game::exe::var::text::Capture_CommandBuildingStrategicWeightMu);  // "Capture_CommandBuildingStrategicWeightMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x289E);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC7u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x28B7);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x28CE);  // LuaObject_Destruct
    push(c, game::exe::var::text::FreeAttack_ObjectiveTargetMul);  // "FreeAttack_ObjectiveTargetMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x28E1);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC8u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x28FA);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2911);  // LuaObject_Destruct
    push(c, game::exe::var::text::FreeAttack_NearDist);  // "FreeAttack_NearDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2924);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1AF84));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xC9u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x293D);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2954);  // LuaObject_Destruct
    push(c, game::exe::var::text::FreeAttack_FarDist);  // "FreeAttack_FarDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2967);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3968));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCAu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2980);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1D8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2997);  // LuaObject_Destruct
    push(c, game::exe::var::text::FreeAttack_ExistingTargetMul);  // "FreeAttack_ExistingTargetMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x29AA);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCBu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x29C3);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1DC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x29DA);  // LuaObject_Destruct
    push(c, game::exe::var::text::Defend_MergeTargetDist);  // "Defend_MergeTargetDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x29ED);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFFD60));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCCu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A06);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1E0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A1D);  // LuaObject_Destruct
    push(c, game::exe::var::text::Defend_MergeGroupsDist);  // "Defend_MergeGroupsDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A30);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE397C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A49);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1E4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A60);  // LuaObject_Destruct
    push(c, game::exe::var::text::Defend_CollectEnemiesDist);  // "Defend_CollectEnemiesDist"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A73);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D23550));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xCEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2A8C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1E8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2AA3);  // LuaObject_Destruct
    push(c, game::exe::var::text::Defend_AgainstEnemyResourceMul);  // "Defend_AgainstEnemyResourceMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2AB6);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xCFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2ACB);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1EC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2AE2);  // LuaObject_Destruct
    push(c, game::exe::var::text::Defend_MinimalResource);  // "Defend_MinimalResource"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2AF5);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE386C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2B0E);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1F0) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2B25);  // LuaObject_Destruct
    if (s32(edi) >= 3) goto atA3613E;
    push(c, game::exe::var::text::Defend_ResourcePercent);  // "Defend_ResourcePercent"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2B3D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF6560));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD1u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2B56);  // LuaReference_GetFloatOrDefault
    memory<float>(edi * 4 + game::exe::var::data::data_F8A8BC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2B6E);  // LuaObject_Destruct
atA3613E:
    push(c, game::exe::var::text::CautionMove_Dist);  // "CautionMove_Dist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2B81);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D02F60));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD2u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2B9A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1F4) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2BB1);  // LuaObject_Destruct
    push(c, game::exe::var::text::CloseAttack_CollectDist);  // "CloseAttack_CollectDist"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2BC4);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1AF84));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD3u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2BDD);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1F8) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2BF4);  // LuaObject_Destruct
    push(c, game::exe::var::text::CloseAttack_NearDist);  // "CloseAttack_NearDist"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2C07);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFA424));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD4u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2C20);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1FC) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2C37);  // LuaObject_Destruct
    push(c, game::exe::var::text::CloseAttack_FarDist);  // "CloseAttack_FarDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2C4A);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D02F60));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD5u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2C63);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x200) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2C7A);  // LuaObject_Destruct
    push(c, game::exe::var::text::CloseAttack_ExistingTargetMul);  // "CloseAttack_ExistingTargetMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2C8D);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD6u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2CA6);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x204) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2CBD);  // LuaObject_Destruct
    push(c, game::exe::var::text::CloseAttack_TargetGroupMemberMul);  // "CloseAttack_TargetGroupMemberMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2CD0);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD7u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2CE9);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x208) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D00);  // LuaObject_Destruct
    push(c, game::exe::var::text::Formation_UnitDist);  // "Formation_UnitDist"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D13);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3AE8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD8u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D2C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x214) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D43);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_ReferenceWeight);  // "ComposeGroup_ReferenceWeight"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D56);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xD9u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D6F);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x218) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D86);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_AttackSumMul);  // "ComposeGroup_AttackSumMul"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2D99);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3868));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDAu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2DB2);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x21C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2DC9);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_AttackerDontAttackPenalty);  // "ComposeGroup_AttackerDontAttackPenalty"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2DDC);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDBu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2DF5);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x220) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E0C);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_TargetDontAttackedPenalty);  // "ComposeGroup_TargetDontAttackedPenalty"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E1F);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDCu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E38);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x224) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E4F);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_RepeatPenalty);  // "ComposeGroup_RepeatPenalty"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E62);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xDDu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E77);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x228) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2E8E);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_SpeedBonusWeightRatio);  // "ComposeGroup_SpeedBonusWeightRatio"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2EA1);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xDEu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2EBA);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x22C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2ED1);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_SpeedBonus);  // "ComposeGroup_SpeedBonus"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2EE4);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xDFu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2EF9);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x230) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2F10);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_GroupCostModifier);  // "ComposeGroup_GroupCostModifier"
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2F23);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xE0u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2F3C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x234) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2F53);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_AttackerAgainstTargetMul);  // "ComposeGroup_AttackerAgainstTargetMul"
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2F66);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xE1u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2F7F);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x238) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2F96);  // LuaObject_Destruct
    push(c, game::exe::var::text::ComposeGroup_TargetAgainstAttackerMul);  // "ComposeGroup_TargetAgainstAttackerMul"
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2FA9);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esp + 0x698) = u8(0xE2u);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2FC2);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x23C) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2FD9);  // LuaObject_Destruct
    if (s32(edi) > 2) goto atA36A55;
    push(c, game::exe::var::text::SupportValues);  // "SupportValues"
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x2FF8);  // LuaObject_GetByName
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xE3u);
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3009);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atA36A44;
    ecx = esp + 0x104;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x301D);  // LuaObject_Construct
    push(c, 1);
    eax = esp + 0x188;
    push(c, game::exe::var::text::SV_02d);  // "SV%02d"
    push(c, eax);
    memory<u8>(esp + 0x6A0) = u8(0xE4u);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3039);  // _sprintf
    esp += 0xCu;
    ecx = esp + 0x184;
    push(c, ecx);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x98) = 2;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x305D);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x108;
    memory<u8>(esp + 0x698) = u8(0xE5u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3072);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE4u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3083);  // LuaObject_Destruct
    ecx = esp + 0x104;
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x308F);  // LuaObject_IsTable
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
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x30D3);  // LuaObject_GetByIndex
    push(c, game::exe::var::text::invalid);  // "invalid"
    ecx = esp + 0x130;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xE8u);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x30EF);  // LuaObject_ConstructStringOrDefault
    esi = eax;
    edx = esp + 0x4C;
    { const u32 left = edx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xE9u);
    if (zero) goto atA366F7;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x310D);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto atA366F7;
    eax = memory<u32>(esp + 0x4C);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esp + 0x50);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3124);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x314D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3154);  // SizedStoragePool_ReturnBlock
atA36724:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE7u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3165);  // LuaObject_Destruct
    push(c, 2);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x10C;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3178);  // LuaObject_GetByIndex
    push(c, game::exe::var::text::invalid);  // "invalid"
    ecx = esp + 0x138;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x69C) = u8(0xEAu);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3194);  // LuaObject_ConstructStringOrDefault
    esi = eax;
    edx = esp + 0x94;
    { const u32 left = edx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x694) = u8(0xEBu);
    if (zero) goto atA367A5;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x31B5);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto atA367A5;
    eax = memory<u32>(esp + 0x94);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esp + 0x98);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x31D2);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x31FB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3202);  // SizedStoragePool_ReturnBlock
atA367D2:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE7u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3213);  // LuaObject_Destruct
    push(c, 3);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x10C;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3226);  // LuaObject_GetByIndex
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x698) = u8(0xECu);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x323B);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x100) = float(fpu.pop());
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE7u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3253);  // LuaObject_Destruct
    eax |= 0xFFFFFFFFu;
    ecx = esp + 0x4C;
    memory<u32>(esp + 0xB4) = eax;
    memory<u32>(esp + 0xB8) = eax;
    ebp = 0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DataOrEmpty, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x326F);  // NativeString_DataOrEmpty
    ecx = esp + 0x94;
    memory<u32>(esp + 0xFC) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DataOrEmpty, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3282);  // NativeString_DataOrEmpty
    memory<u32>(esp + 0xF8) = eax;
    esp = esp;
atA36860:
    eax = memory<u32>(ebp * 4 + game::exe::var::data::data_E0CD80);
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
    enter(c, esp, game::exe::fn::other::fn_A33530, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x338C);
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x33B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x33BF);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x33E2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x33E9);  // SizedStoragePool_ReturnBlock
atA369B9:
    esi = memory<u32>(esp + 0x90);
    push(c, esi);
    edx = esp + 0x188;
    push(c, game::exe::var::text::SV_02d);  // "SV%02d"
    push(c, edx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3403);  // _sprintf
    esp += 0xCu;
    eax = esp + 0x184;
    push(c, eax);
    ecx = esp + 0x18;
    push(c, ecx);
    esi += 1;
    ecx = esp + 0x34;
    memory<u32>(esp + 0x98) = esi;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3426);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x108;
    memory<u8>(esp + 0x698) = u8(0xE5u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x343B);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xE4u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x344C);  // LuaObject_Destruct
    ecx = esp + 0x104;
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3458);  // LuaObject_IsTable
    if (u8(eax) != 0) goto atA36670;
atA36A30:
    ecx = esp + 0x104;
    memory<u8>(esp + 0x694) = u8(0xE3u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3474);  // LuaObject_Destruct
atA36A44:
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3485);  // LuaObject_Destruct
atA36A55:
    push(c, game::exe::var::text::ForcedTargetWeightValues);  // "ForcedTargetWeightValues"
    edx = esp + 0x160;
    push(c, edx);
    ecx = esp + 0xE8;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x349E);  // LuaObject_GetByName
    ecx = esp + 0x15C;
    memory<u8>(esp + 0x694) = u8(0xEDu);
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x34B2);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atA37052;
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x34C6);  // LuaObject_Construct
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x164;
    memory<u8>(esp + 0x69C) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x34E1);  // LuaObject_GetByIndex
    push(c, eax);
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x698) = u8(0xEFu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x34F6);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3507);  // LuaObject_Destruct
    ecx = esp + 0xBC;
    memory<u32>(esp + 0x90) = 2;
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x351E);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atA37037;
atA36AF6:
    push(c, 1);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3539);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF0u);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsString, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3548);  // LuaObject_IsString
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x355D);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x2B) == 0) goto atA36C5D;
    esi = 0;
    memory<u32>(esp + 0xD8) = esi;
    memory<u32>(esp + 0xDC) = esi;
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x69C) = u8(0xF1u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3593);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF2u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x35A2);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x35C7);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x35D1);  // SizedStoragePool_AllocateBlock
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xDC) = eax;
    memory<u32>(esp + 0xD8) = esi;
    memory<u8>(esi + eax) = u8(0);
    if (zero) goto atA36BC2;
    push(c, esi);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x35EF);  // _memcpy
    esp += 0xCu;
atA36BC2:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xF1u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3603);  // LuaObject_Destruct
    ecx = esp + 0xD8;
    edi |= 0xFFFFFFFFu;
    ebp = 0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DataOrEmpty, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3614);  // NativeString_DataOrEmpty
atA36BE4:
    esi = memory<u32>(ebp * 4 + game::exe::var::data::data_E0CD80);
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3684);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x368B);  // SizedStoragePool_ReturnBlock
    goto atA36C99;
atA36C5D:
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x36A0);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF3u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x36AF);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x2C) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x36C4);  // LuaObject_Destruct
    memory<u8>(esp + 0x49) = u8(1);
atA36C99:
    push(c, 2);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x36DC);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF4u);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsString, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x36EB);  // LuaObject_IsString
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3700);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x2B) == 0) goto atA36DFD;
    esi = 0;
    memory<u32>(esp + 0xD0) = esi;
    memory<u32>(esp + 0xD4) = esi;
    push(c, 2);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x69C) = u8(0xF5u);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3736);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF6u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3745);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3767);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3771);  // SizedStoragePool_AllocateBlock
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xD4) = eax;
    memory<u32>(esp + 0xD0) = esi;
    memory<u8>(eax + esi) = u8(0);
    if (zero) goto atA36D62;
    push(c, esi);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x378F);  // _memcpy
    esp += 0xCu;
atA36D62:
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xF5u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x37A3);  // LuaObject_Destruct
    ecx = esp + 0xD0;
    edi |= 0xFFFFFFFFu;
    ebp = 0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DataOrEmpty, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x37B4);  // NativeString_DataOrEmpty
atA36D84:
    esi = memory<u32>(ebp * 4 + game::exe::var::data::data_E0CD80);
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3824);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x382B);  // SizedStoragePool_ReturnBlock
    goto atA36E39;
atA36DFD:
    push(c, 2);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3840);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF7u);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x384F);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x30) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3864);  // LuaObject_Destruct
    memory<u8>(esp + 0x4A) = u8(1);
atA36E39:
    push(c, 3);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x387C);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF8u);
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x388B);  // LuaObject_GetBoolean
    ecx = esp + 0x14;
    memory<u8>(esp + 0x34) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x38A0);  // LuaObject_Destruct
    push(c, 5);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x38B3);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xF9u);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x38C2);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2B) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x38DA);  // LuaObject_Destruct
    { const u8 left = memory<u8>(esp + 0x2B), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, 4);
    if (zero) goto atA36F87;
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x44) = u8(1);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x38FD);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFAu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x390C);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x40) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3921);  // LuaObject_Destruct
    push(c, 5);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3934);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFBu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3943);  // LuaObject_GetInteger
    ecx = esp + 0x14;
    memory<u32>(esp + 0x44) = eax;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3958);  // LuaObject_Destruct
    push(c, 6);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x396B);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFCu);
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x397A);  // LuaObject_GetBoolean
    ecx = esp + 0x14;
    memory<u8>(esp + 0x48) = u8(u8(eax));
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x398F);  // LuaObject_Destruct
    push(c, 7);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x39A2);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFDu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x39B1);  // LuaObject_GetNumber
    ecx = esp + 0x14;
    goto atA36FB6;
atA36F87:
    ecx = esp + 0x1B0;
    push(c, ecx);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x44) = u8(0);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x39D0);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x694) = u8(0xFEu);
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x39DF);  // LuaObject_GetNumber
    ecx = esp + 0x1AC;
atA36FB6:
    memory<float>(esp + 0x38) = float(fpu.pop());
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x39F7);  // LuaObject_Destruct
    edx = memory<u32>(esp + 0xB0);
    push(c, edx);
    setLow(edx, 0);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::ai::BSP_Ai_ForcedTargetWeightInsert, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3A0A);  // Ai_ForcedTargetWeightInsert
    esi = memory<u32>(esp + 0x90);
    push(c, esi);
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x164;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3A23);  // LuaObject_GetByIndex
    push(c, eax);
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x698) = u8(0xEFu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3A38);  // LuaObject_Assign
    ecx = esp + 0x14;
    memory<u8>(esp + 0x694) = u8(0xEEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3A49);  // LuaObject_Destruct
    esi += 1;
    ecx = esp + 0xBC;
    memory<u32>(esp + 0x90) = esi;
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3A5F);  // LuaObject_IsTable
    if (u8(eax) != 0) goto atA36AF6;
atA37037:
    ecx = esp + 0xBC;
    memory<u8>(esp + 0x694) = u8(0xEDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3A7B);  // LuaObject_Destruct
    edi = memory<u32>(esp + 0xB0);
atA37052:
    ecx = esp + 0x15C;
    memory<u8>(esp + 0x694) = u8(0xAEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3A96);  // LuaObject_Destruct
    ecx = esp + 0x54;
    memory<u8>(esp + 0x694) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3AA7);  // LuaObject_Destruct
    ecx = esp + 0x7C;
    memory<u8>(esp + 0x694) = u8(0x66u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3AB8);  // LuaObject_Destruct
    ecx = esp + 0x148;
    memory<u8>(esp + 0x694) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3ACB);  // LuaObject_Destruct
    ecx = esp + 0x68;
    memory<u8>(esp + 0x694) = u8(0xEu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3ADC);  // LuaObject_Destruct
    ecx = esp + 0x9C;
    memory<u8>(esp + 0x694) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3AF0);  // LuaObject_Destruct
    ecx = esp + 0xE0;
    memory<u8>(esp + 0x694) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3B04);  // LuaObject_Destruct
    edi += 1;
    { const u32 left = edi, right = 7, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0xB0) = edi;
    if (less) goto atA33760;
    ecx = esp + 0x118;
    memory<u8>(esp + 0x694) = u8(0);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3B2B);  // LuaObject_Destruct
    ecx = esp + 0x1C0;
    memory<u32>(esp + 0x694) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals + 0x3B42);  // LuaStateOwner_Close_00b669a0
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
    {s32(game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals), "auto_ai", "Ai_LoadHighLevelGlobals", enter_A335D0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A335D0 = &::game::xaia335d0c::enter_A335D0; extern "C" void k3_00A335D0(x32::Cpu& c) { k3a_00A335D0(c); }   // K3 direct target (batch 6: adapter of this module)
