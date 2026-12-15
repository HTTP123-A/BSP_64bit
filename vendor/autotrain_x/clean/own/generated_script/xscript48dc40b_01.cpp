// xscript48dc40b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript48dc40b_calls.h"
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
    word8 = 0xC62AFEu;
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
    memory<u32>(esi) = 0xCE66DCu;
    memory<u32>(esi + 4) = eax;
    word5C = edi;
    word4C = esi;
    memory<u32>(ebp) = ebx;
    memory<u32>(ebp + 4) = ebx;
    memory<u32>(ebp + 8) = ebx;
    edi = arg2;
    word60 = 0xCE65B4u;  // "Weight"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    word4 = ebx;
    enter(c, entry - 0x64, 0xB67800u, 0x48DC96u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x5C, 0xB66270u, 0x48DCA2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DCB2u);  // LuaObject_Destruct
    word60 = 0xCE66D0u;  // "FireChance"
    edx = entry - 0x20;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DCC3u);  // LuaObject_GetByName
    fpu.push(0.0);
    word60 = ecx;
    part<float>(word60, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x60, 0xB66330u, 0x48DCD5u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DCE5u);  // LuaObject_Destruct
    word60 = 0xCE66C8u;  // "Damage"
    eax = entry - 0x20;
    word64 = eax;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DCF6u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3850u));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x60, 0xB66330u, 0x48DD0Cu);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x1C) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DD1Cu);  // LuaObject_Destruct
    word60 = 0xCE66BCu;  // "MinDistance"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DD2Du);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE3850u));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x60, 0xB66330u, 0x48DD43u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x20) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DD53u);  // LuaObject_Destruct
    word60 = 0xCE66B0u;  // "MaxDistance"
    edx = entry - 0x20;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DD64u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x60, 0xB66330u, 0x48DD7Au);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x24) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DD8Au);  // LuaObject_Destruct
    word60 = 0xCE66A4u;  // "MaxEntity"
    eax = entry - 0x20;
    word64 = eax;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DD9Bu);  // LuaObject_GetByName
    word60 = 0x14u;
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x60, 0xB66380u, 0x48DDA9u);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x20;
    memory<u32>(esi + 0x2C) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DDB9u);  // LuaObject_Destruct
    word60 = 0xCE6698u;  // "MininRow"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DDCAu);  // LuaObject_GetByName
    word60 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x60, 0xB66380u, 0x48DDD8u);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x20;
    memory<u32>(esi + 0x30) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DDE8u);  // LuaObject_Destruct
    word60 = 0xCE668Cu;  // "MaxinRow"
    edx = entry - 0x20;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DDF9u);  // LuaObject_GetByName
    word60 = 2;
    ecx = eax;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x60, 0xB66380u, 0x48DE07u);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x20;
    memory<u32>(esi + 0x34) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DE17u);  // LuaObject_Destruct
    word60 = 0xCE6684u;  // "Defence"
    eax = entry - 0x20;
    word64 = eax;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DE28u);  // LuaObject_GetByName
    word60 = ebx;
    ecx = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x60, 0xB662F0u, 0x48DE35u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x20;
    memory<u8>(esi + 0x39) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DE45u);  // LuaObject_Destruct
    word60 = 0xCE6678u;  // "OutingDelay"
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DE56u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE380Cu));
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x60, 0xB66330u, 0x48DE6Cu);  // LuaReference_GetFloatOrDefault
    ecx = entry - 0x20;
    memory<float>(esi + 0x28) = float(fpu.pop());
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DE7Cu);  // LuaObject_Destruct
    word60 = 0xCE666Cu;  // "FakeEffects"
    edx = entry - 0x48;
    word64 = edx;
    ecx = edi;
    enter(c, entry - 0x64, 0xB67800u, 0x48DE8Du);  // LuaObject_GetByName
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x5C, 0xB65FB0u, 0x48DE9Bu);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at48DFA2;
    ecx = entry - 0x48;
    enter(c, entry - 0x5C, 0xB661B0u, 0x48DEACu);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at48DFA2;
    ecx = entry - 0x20;
    enter(c, entry - 0x5C, 0xB65F50u, 0x48DEBDu);  // LuaObject_Construct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x5C, 0xB65F50u, 0x48DECBu);  // LuaObject_Construct
    eax = entry - 0x34;
    word60 = eax;
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x64, 0xB67080u, 0x48DEE3u);  // LuaObject_IterateFirst
    edx = entry - 0x34;
    word60 = edx;
    ecx = entry - 0x48;
    enter(c, entry - 0x60, 0xB66420u, 0x48DEF1u);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at48DF86;
at48DF00:
    word60 = 0x14u;
    enter(c, entry - 0x60, 0xBF681Bu, 0x48DF07u);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xEu);
    if (zero) goto at48DF27;
    ecx = entry - 0x34;
    word60 = ecx;
    ecx = eax;
    enter(c, entry - 0x60, 0x487770u, 0x48DF23u);  // SoldierFakeEffect_ConstructFromLua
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
    enter(c, entry - 0x60, 0x482510u, 0x48DF4Au);  // PodPointerArray_Reserve_00482510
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
    enter(c, entry - 0x64, 0xB67190u, 0x48DF70u);  // LuaObject_IterateNext
    eax = entry - 0x34;
    word60 = eax;
    ecx = entry - 0x48;
    enter(c, entry - 0x60, 0xB66420u, 0x48DF7Eu);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at48DF00;
at48DF86:
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x5C, 0xB67700u, 0x48DF94u);  // LuaObject_Destruct
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x5C, 0xB67700u, 0x48DFA2u);  // LuaObject_Destruct
at48DFA2:
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0xB67700u, 0x48DFAFu);  // LuaObject_Destruct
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
    enter(c, entry - 0x1C, 0x4A5750u, 0x4A5AB4u);
    ecx = memory<u32>(eax + 4);
    if (ecx == 0) goto at4A5AFC;
    edx = memory<u32>(eax + 8);
    edx -= ecx;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (zero) goto at4A5AFC;
    eax = entry + 4;
    word1C = eax;
    ecx = edi;
    enter(c, entry - 0x1C, 0x4A5750u, 0x4A5AD1u);
    esi = eax;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at4A5AE4;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at4A5AE9;
at4A5AE4:
    enter(c, entry - 0x18, 0xBF6713u, 0x4A5AE9u);  // LIBCRT_unmatched_00bf6713
at4A5AE9:
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(edx);
    if (ecx == 0) goto at4A5AA8;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    word1C = 1;
    enter(c, entry - 0x1C, edx, 0x4A5AFAu);
    goto at4A5AA8;
at4A5AFC:
    eax = entry + 4;
    word1C = eax;
    ecx = entry - 0x10;
    word20 = ecx;
    ecx = edi;
    enter(c, entry - 0x20, 0x48CF20u, 0x4A5B0Du);  // STL_Tree_Find_0048cf20
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(eax);
    word1C = edx;
    word20 = eax;
    ecx = entry - 8;
    word24 = ecx;
    ecx = edi;
    enter(c, entry - 0x24, 0x491F40u, 0x4A5B20u);  // STL_Tree_EraseIterator_00491f40
    edi = word18;
    esi = word14;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x48DC40, "auto_script", "SoldierType_ConstructFromLua", enter_48DC40},
    {0x4A5AA0, "auto_script", "BreakupRegistry_DestroyUnitEntries", enter_4A5AA0},
};
const bool installed = install(rows);
}  // namespace
}
