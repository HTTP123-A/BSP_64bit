// xscript48dc40b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript48dc40b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript48dc40b {
namespace {
// 48DC40
// to be polished: plain form, because: plain form asked for
void enter_48DC40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_SoldierType_ConstructFromLua;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg1;
    word50 = ebx;
    word54 = ebp;
    word58 = esi;
    esi = ecx;
    ebp = esi + 8;
    ebx = 0;
    memory<u32>(esi) = game::exe::var::rdata::rdata_CE66DC;
    memory<u32>(esi + 4) = eax;
    word5C = edi;
    word4C = esi;
    memory<u32>(ebp) = ebx;
    memory<u32>(ebp + 4) = ebx;
    memory<u32>(ebp + 8) = ebx;
    edi = arg2;
    word60 = game::exe::var::text::Weight;  // "Weight"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    word4 = ebx;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x56);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x5C, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x62);  // LuaObject_GetNumber
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x72);  // LuaObject_Destruct
    word60 = game::exe::var::text::FireChance;  // "FireChance"
    edx = entry - 0x20;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x83);  // LuaObject_GetByName
    fpu.push(0.0);
    word60 = ecx;
    part<float>(word60, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x95);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0xA5);  // LuaObject_Destruct
    word60 = game::exe::var::text::Damage;  // "Damage"
    eax = entry - 0x20;
    word64 = eax;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0xB6);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0xCC);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0xDC);  // LuaObject_Destruct
    word60 = game::exe::var::text::MinDistance;  // "MinDistance"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0xED);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x103);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x20) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x113);  // LuaObject_Destruct
    word60 = game::exe::var::text::MaxDistance;  // "MaxDistance"
    edx = entry - 0x20;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x124);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x13A);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x24) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x14A);  // LuaObject_Destruct
    word60 = game::exe::var::text::MaxEntity;  // "MaxEntity"
    eax = entry - 0x20;
    word64 = eax;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x15B);  // LuaObject_GetByName
    word60 = 0x14u;
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x169);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x20;
    memory<u32>(esi + 0x2C) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x179);  // LuaObject_Destruct
    word60 = game::exe::var::text::MininRow;  // "MininRow"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x18A);  // LuaObject_GetByName
    word60 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x198);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x20;
    memory<u32>(esi + 0x30) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x1A8);  // LuaObject_Destruct
    word60 = game::exe::var::text::MaxinRow;  // "MaxinRow"
    edx = entry - 0x20;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x1B9);  // LuaObject_GetByName
    word60 = 2;
    ecx = eax;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x1C7);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x20;
    memory<u32>(esi + 0x34) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x1D7);  // LuaObject_Destruct
    word60 = game::exe::var::text::Defence;  // "Defence"
    eax = entry - 0x20;
    word64 = eax;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x1E8);  // LuaObject_GetByName
    word60 = ebx;
    ecx = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x60, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x1F5);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x20;
    memory<u8>(esi + 0x39) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x205);  // LuaObject_Destruct
    word60 = game::exe::var::text::OutingDelay;  // "OutingDelay"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x216);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x60, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x22C);  // LuaReference_GetFloatOrDefault
    ecx = entry - 0x20;
    memory<float>(esi + 0x28) = float(fpu.pop());
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x23C);  // LuaObject_Destruct
    word60 = game::exe::var::text::FakeEffects;  // "FakeEffects"
    edx = entry - 0x48;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x24D);  // LuaObject_GetByName
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x5C, game::exe::fn::planes::luaIsNil, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x25B);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at48DFA2;
    ecx = entry - 0x48;
    enter(c, entry - 0x5C, game::exe::fn::luaObject::isTable, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x26C);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at48DFA2;
    ecx = entry - 0x20;
    enter(c, entry - 0x5C, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x27D);  // LuaObject_Construct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x5C, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x28B);  // LuaObject_Construct
    eax = entry - 0x34;
    word60 = eax;
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x64, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x2A3);  // LuaObject_IterateFirst
    edx = entry - 0x34;
    word60 = edx;
    ecx = entry - 0x48;
    enter(c, entry - 0x60, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x2B1);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at48DF86;
at48DF00:
    word60 = 0x14u;
    enter(c, entry - 0x60, game::exe::fn::crt::newMemory, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x2C7);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xEu);
    if (zero) goto at48DF27;
    ecx = entry - 0x34;
    word60 = ecx;
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::script::BSP_SoldierFakeEffect_ConstructFromLua, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x2E3);  // SoldierFakeEffect_ConstructFromLua
    edi = eax;
    goto at48DF29;
at48DF27:
    edi = 0;
at48DF29:
    eax = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    if (!zero) goto at48DF4A;
    eax += eax;
    if (s32(eax) > 1) goto at48DF42;
    eax = 1;
at48DF42:
    word60 = eax;
    ecx = ebp;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_PodPointerArray_Reserve_00482510, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x30A);  // PodPointerArray_Reserve_00482510
at48DF4A:
    edx = memory<u32>(ebp + 4);
    eax = memory<u32>(ebp);
    eax = eax + edx * 4;
    if (eax == ebx) goto at48DF59;
    memory<u32>(eax) = edi;
at48DF59:
    memory<u32>(ebp + 4) += 1;
    ecx = entry - 0x34;
    word60 = ecx;
    edx = entry - 0x20;
    word64 = edx;
    ecx = entry - 0x48;
    enter(c, entry - 0x64, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x330);  // LuaObject_IterateNext
    eax = entry - 0x34;
    word60 = eax;
    ecx = entry - 0x48;
    enter(c, entry - 0x60, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x33E);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at48DF00;
at48DF86:
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x354);  // LuaObject_Destruct
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x362);  // LuaObject_Destruct
at48DFA2:
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoldierType_ConstructFromLua + 0x36F);  // LuaObject_Destruct
    ecx = wordC;
    edi = word5C;
    eax = esi;
    esi = word58;
    ebp = word54;
    ebx = word50;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 4A5AA0
// to be polished: plain form, because: plain form asked for
void enter_4A5AA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word14 = esi;
    word18 = edi;
    edi = ecx + 0x1C;
at4A5AA8:
    eax = entry + 4;
    word1C = eax;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::scene::fn_4A5750, game::exe::fn::hullBody::forgetPieces + 0x14);
    ecx = memory<u32>(eax + 4);
    if (ecx == 0) goto at4A5AFC;
    edx = memory<u32>(eax + 8);
    edx -= ecx;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (zero) goto at4A5AFC;
    eax = entry + 4;
    word1C = eax;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::scene::fn_4A5750, game::exe::fn::hullBody::forgetPieces + 0x31);
    esi = eax;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at4A5AE4;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at4A5AE9;
at4A5AE4:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::hullBody::forgetPieces + 0x49);  // LIBCRT_unmatched_00bf6713
at4A5AE9:
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(edx);
    if (ecx == 0) goto at4A5AA8;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    word1C = 1;
    enter(c, entry - 0x1C, edx, game::exe::fn::hullBody::forgetPieces + 0x5A);
    goto at4A5AA8;
at4A5AFC:
    eax = entry + 4;
    word1C = eax;
    ecx = entry - 0x10;
    word20 = ecx;
    ecx = edi;
    enter(c, entry - 0x20, game::exe::fn::other::STL_Tree_Find_0048cf20, game::exe::fn::hullBody::forgetPieces + 0x6D);  // STL_Tree_Find_0048cf20
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(eax);
    word1C = edx;
    word20 = eax;
    ecx = entry - 8;
    word24 = ecx;
    ecx = edi;
    enter(c, entry - 0x24, game::exe::fn::other::STL_Tree_EraseIterator_00491f40, game::exe::fn::hullBody::forgetPieces + 0x80);  // STL_Tree_EraseIterator_00491f40
    edi = word18;
    esi = word14;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_SoldierType_ConstructFromLua), "auto_script", "SoldierType_ConstructFromLua", enter_48DC40},
    {s32(game::exe::fn::hullBody::forgetPieces), "auto_script", "BreakupRegistry_DestroyUnitEntries", enter_4A5AA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0048DC40 = &::game::xscript48dc40b::enter_48DC40; extern "C" void k3_0048DC40(x32::Cpu& c) { k3a_0048DC40(c); }   // K3 direct target (batch 6: adapter of this module)
