// xscript887750b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript887750b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript887750b {
namespace {
// 887750
// to be polished: plain form, because: plain form asked for
void enter_887750(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10);
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionLuaHost_CallNamed;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::mission::fileSystem);
    word28 = ebx;
    word2C = esi;
    esi = ecx;
    ecx = memory<u32>(eax + 0x14);
    word20 = game::exe::var::rdata::rdata_D0E6EC;
    word1C = ecx;
    ebx = 0;
    { const u8 left = part<u8>(arg7, 0), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word4 = ebx;
    if (!zero) goto at8877BF;
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(edx + 0x1FE4) != 2) goto at8877BF;
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x2C, game::exe::fn::files::BSP_VfsFileBlockScope_Destruct, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x5C);  // VfsFileBlockScope_Destruct
    esi = word2C;
    ebx = word28;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x20; return;
at8877BF:
    word30 = ebp;
    ebp = arg6;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word34 = edi;
    if (zero) goto at8877E0;
    { const u32 left = memory<u32>(ebp + 4), right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esi + 4);
    if (zero) goto at8877DD;
    word38 = ebx;
    ecx = ebp + 8;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaVariantVector_Resize, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x8A);  // LuaVariantVector_Resize
    memory<u32>(ebp + 4) = ebx;
at8877DD:
    memory<u32>(ebp + 4) = edi;
at8877E0:
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, game::exe::fn::script::BSP_LuaMachine_GetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x98);  // LuaMachine_GetTop
    ebp = arg4;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word24 = eax;
    if (zero) goto at88782A;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, game::exe::fn::script::BSP_LuaMachine_GetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0xAC);  // LuaMachine_GetTop
    if (s32(ebp) >= s32(ebx)) goto at887812;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, game::exe::fn::script::BSP_LuaMachine_GetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0xB8);  // LuaMachine_GetTop
    eax = eax + ebp + 1;
    arg4 = eax;
    ebp = eax;
at887812:
    edi = arg5;
    if (s32(edi) >= s32(ebx)) goto at88782A;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, game::exe::fn::script::BSP_LuaMachine_GetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0xD2);  // LuaMachine_GetTop
    ecx = edi + eax + 1;
    arg5 = ecx;
at88782A:
    ecx = memory<u32>(esi + 4);
    word38 = game::exe::var::text::debugtrap;  // "debugtrap"
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_GetGlobal, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0xE7);  // LuaMachine_GetGlobal
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, game::exe::fn::script::BSP_LuaMachine_GetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0xEF);  // LuaMachine_GetTop
    edi = 1;
    memory<u32>(game::exe::var::data::data_F87900) += edi;
    arg7 = eax;
    word18 = ebx;
    word14 = ebx;
    word10 = ebx;
    ecx = arg2;
    edx = entry - 0x18;
    word38 = edx;
    setLow(edx, 0x2Eu);
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x38, game::exe::fn::other::BSP_String_SplitNonemptyOnByte, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x11F);  // String_SplitNonemptyOnByte
    eax = word18;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at88787F;
    eax = game::exe::var::data::data_F87904;
at88787F:
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_GetGlobal, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x138);  // LuaMachine_GetGlobal
    if (s32(word14) <= 1) goto at8878C7;
at887890:
    ecx = word18;
    eax = memory<u32>(ecx + edi * 8 + 4);
    if (eax != ebx) goto at8878A1;
    eax = game::exe::var::data::data_F87904;
at8878A1:
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_PushString, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x15A);  // LuaMachine_PushString
    ecx = memory<u32>(esi + 4);
    word38 = u32(-2);
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_GetTable, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x164);  // LuaMachine_GetTable
    ecx = memory<u32>(esi + 4);
    word38 = u32(-2);
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_Remove, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x16E);  // LuaMachine_Remove
    edi += 1;
    if (s32(edi) < s32(word14)) goto at887890;
at8878C7:
    edi = arg1;
    if (edi == 0) goto at88790F;
    if (memory<u32>(edi) == 0) goto at88790F;
    ecx = memory<u32>(esi + 4);
    word38 = game::exe::var::text::thisTable;  // "thisTable"
    ebx = 1;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_GetGlobal, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x196);  // LuaMachine_GetGlobal
    eax = memory<u32>(edi + 4);
    if (eax != 0) goto at8878F2;
    eax = game::exe::var::data::data_F87904;
at8878F2:
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_PushString, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x1AB);  // LuaMachine_PushString
    ecx = memory<u32>(esi + 4);
    word38 = u32(-2);
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_GetTable, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x1B5);  // LuaMachine_GetTable
    ecx = memory<u32>(esi + 4);
    word38 = u32(-2);
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_Remove, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x1BF);  // LuaMachine_Remove
at88790F:
    ecx = arg3;
    if (ecx == 0) goto at887943;
    eax = memory<u32>(ecx + 4);
    edi = memory<u32>(ecx);
    edx = eax + eax * 4;
    ebp = edi + edx * 4;
    if (edi == ebp) goto at88793C;
at887926:
    eax = memory<u32>(esi + 4);
    word38 = eax;
    ecx = edi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_MissionLua_PushArgumentRecord, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x1E1);  // MissionLua_PushArgumentRecord
    edi += 0x14u;
    if (edi != ebp) goto at887926;
    ecx = arg3;
at88793C:
    ebx += memory<u32>(ecx + 4);
    ebp = arg4;
at887943:
    if (ebp == 0) goto at887969;
    eax = arg5;
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    edi = ebp;
    if (!less && !zero) goto at887969;
    eax -= ebp;
    ebx = ebx + eax + 1;
at887957:
    ecx = memory<u32>(esi + 4);
    word38 = edi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_PushValue, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x210);  // LuaMachine_PushValue
    edi += 1;
    if (s32(edi) <= s32(arg5)) goto at887957;
at887969:
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, game::exe::fn::script::BSP_LuaMachine_GetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x221);  // LuaMachine_GetTop
    ecx = arg7;
    word38 = ecx;
    edi = eax;
    eax = memory<u32>(game::exe::var::theGame);
    memory<u32>(eax + 0x1A18) += edi;
    ecx = memory<u32>(esi + 4);
    word3C = 0xFFFFFFFFu;
    word40 = ebx;
    enter(c, entry - 0x40, game::exe::fn::script::BSP_LuaMachine_ProtectedCall, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x23E);  // LuaMachine_ProtectedCall
    eax = memory<u32>(game::exe::var::theGame);
    memory<u32>(eax + 0x1A18) -= edi;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, game::exe::fn::script::BSP_LuaMachine_GetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x251);  // LuaMachine_GetTop
    edi = word24;
    ecx = arg6;
    eax -= edi;
    if (ecx == 0) goto at8879BB;
    if (eax == 0) goto at8879BB;
    word38 = 4;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::script::BSP_MissionLua_CollectStackResults, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x26B);  // MissionLua_CollectStackResults
at8879BB:
    ecx = memory<u32>(esi + 4);
    word38 = edi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaMachine_SetTop, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x274);  // LuaMachine_SetTop
    memory<u32>(game::exe::var::data::data_F87900) -= 1;
    word38 = 0;
    ecx = entry - 0x18;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x38, game::exe::fn::stringArray::resize, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x28B);  // NativeStringVector_Resize
    edx = word18;
    word38 = edx;
    enter(c, entry - 0x38, game::exe::fn::crt::free, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x295);  // _free_00bf6989
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x34, game::exe::fn::files::BSP_VfsFileBlockScope_Destruct, game::exe::fn::script::BSP_MissionLuaHost_CallNamed + 0x2A9);  // VfsFileBlockScope_Destruct
    ecx = wordC;
    edi = word34;
    ebp = word30;
    esi = word2C;
    ebx = word28;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x20; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_MissionLuaHost_CallNamed), "auto_script", "MissionLuaHost_CallNamed", enter_887750},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00887750 = &::game::xscript887750b::enter_887750; extern "C" void k3_00887750(x32::Cpu& c) { k3a_00887750(c); }   // K3 direct target (batch 6: adapter of this module)
