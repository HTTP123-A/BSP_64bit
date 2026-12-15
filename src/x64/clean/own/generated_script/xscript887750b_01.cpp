// xscript887750b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript887750b_calls.h"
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
    word8 = 0xC97560u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(0x109CEECu);
    word28 = ebx;
    word2C = esi;
    esi = ecx;
    ecx = memory<u32>(eax + 0x14);
    word20 = 0xD0E6ECu;
    word1C = ecx;
    ebx = 0;
    { const u8 left = part<u8>(arg7, 0), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word4 = ebx;
    if (!zero) goto at8877BF;
    edx = memory<u32>(0xE188A8u);
    if (memory<u32>(edx + 0x1FE4) != 2) goto at8877BF;
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x2C, 0x885350u, 0x8877ACu);  // VfsFileBlockScope_Destruct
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
    enter(c, entry - 0x38, 0x6B88E0u, 0x8877DAu);  // LuaVariantVector_Resize
    memory<u32>(ebp + 4) = ebx;
at8877DD:
    memory<u32>(ebp + 4) = edi;
at8877E0:
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, 0x6B7E70u, 0x8877E8u);  // LuaMachine_GetTop
    ebp = arg4;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word24 = eax;
    if (zero) goto at88782A;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, 0x6B7E70u, 0x8877FCu);  // LuaMachine_GetTop
    if (s32(ebp) >= s32(ebx)) goto at887812;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, 0x6B7E70u, 0x887808u);  // LuaMachine_GetTop
    eax = eax + ebp + 1;
    arg4 = eax;
    ebp = eax;
at887812:
    edi = arg5;
    if (s32(edi) >= s32(ebx)) goto at88782A;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, 0x6B7E70u, 0x887822u);  // LuaMachine_GetTop
    ecx = edi + eax + 1;
    arg5 = ecx;
at88782A:
    ecx = memory<u32>(esi + 4);
    word38 = 0xD0E79Cu;  // "debugtrap"
    enter(c, entry - 0x38, 0x6B8460u, 0x887837u);  // LuaMachine_GetGlobal
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, 0x6B7E70u, 0x88783Fu);  // LuaMachine_GetTop
    edi = 1;
    memory<u32>(0xF87900u) += edi;
    arg7 = eax;
    word18 = ebx;
    word14 = ebx;
    word10 = ebx;
    ecx = arg2;
    edx = entry - 0x18;
    word38 = edx;
    setLow(edx, 0x2Eu);
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x38, 0xBD20A0u, 0x88786Fu);  // String_SplitNonemptyOnByte
    eax = word18;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at88787F;
    eax = 0xF87904u;
at88787F:
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    enter(c, entry - 0x38, 0x6B8460u, 0x887888u);  // LuaMachine_GetGlobal
    if (s32(word14) <= 1) goto at8878C7;
at887890:
    ecx = word18;
    eax = memory<u32>(ecx + edi * 8 + 4);
    if (eax != ebx) goto at8878A1;
    eax = 0xF87904u;
at8878A1:
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    enter(c, entry - 0x38, 0x6B8120u, 0x8878AAu);  // LuaMachine_PushString
    ecx = memory<u32>(esi + 4);
    word38 = 0xFFFFFFFEu;
    enter(c, entry - 0x38, 0x6B8470u, 0x8878B4u);  // LuaMachine_GetTable
    ecx = memory<u32>(esi + 4);
    word38 = 0xFFFFFFFEu;
    enter(c, entry - 0x38, 0x6B7EA0u, 0x8878BEu);  // LuaMachine_Remove
    edi += 1;
    if (s32(edi) < s32(word14)) goto at887890;
at8878C7:
    edi = arg1;
    if (edi == 0) goto at88790F;
    if (memory<u32>(edi) == 0) goto at88790F;
    ecx = memory<u32>(esi + 4);
    word38 = 0xCE7494u;  // "thisTable"
    ebx = 1;
    enter(c, entry - 0x38, 0x6B8460u, 0x8878E6u);  // LuaMachine_GetGlobal
    eax = memory<u32>(edi + 4);
    if (eax != 0) goto at8878F2;
    eax = 0xF87904u;
at8878F2:
    ecx = memory<u32>(esi + 4);
    word38 = eax;
    enter(c, entry - 0x38, 0x6B8120u, 0x8878FBu);  // LuaMachine_PushString
    ecx = memory<u32>(esi + 4);
    word38 = 0xFFFFFFFEu;
    enter(c, entry - 0x38, 0x6B8470u, 0x887905u);  // LuaMachine_GetTable
    ecx = memory<u32>(esi + 4);
    word38 = 0xFFFFFFFEu;
    enter(c, entry - 0x38, 0x6B7EA0u, 0x88790Fu);  // LuaMachine_Remove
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
    enter(c, entry - 0x38, 0x885DA0u, 0x887931u);  // MissionLua_PushArgumentRecord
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
    enter(c, entry - 0x38, 0x6B7E90u, 0x887960u);  // LuaMachine_PushValue
    edi += 1;
    if (s32(edi) <= s32(arg5)) goto at887957;
at887969:
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, 0x6B7E70u, 0x887971u);  // LuaMachine_GetTop
    ecx = arg7;
    word38 = ecx;
    edi = eax;
    eax = memory<u32>(0xE188A8u);
    memory<u32>(eax + 0x1A18) += edi;
    ecx = memory<u32>(esi + 4);
    word3C = 0xFFFFFFFFu;
    word40 = ebx;
    enter(c, entry - 0x40, 0x6B8530u, 0x88798Eu);  // LuaMachine_ProtectedCall
    eax = memory<u32>(0xE188A8u);
    memory<u32>(eax + 0x1A18) -= edi;
    ecx = memory<u32>(esi + 4);
    enter(c, entry - 0x34, 0x6B7E70u, 0x8879A1u);  // LuaMachine_GetTop
    edi = word24;
    ecx = arg6;
    eax -= edi;
    if (ecx == 0) goto at8879BB;
    if (eax == 0) goto at8879BB;
    word38 = 4;
    word3C = eax;
    enter(c, entry - 0x3C, 0x887220u, 0x8879BBu);  // MissionLua_CollectStackResults
at8879BB:
    ecx = memory<u32>(esi + 4);
    word38 = edi;
    enter(c, entry - 0x38, 0x6B7E80u, 0x8879C4u);  // LuaMachine_SetTop
    memory<u32>(0xF87900u) -= 1;
    word38 = 0;
    ecx = entry - 0x18;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x38, 0x427110u, 0x8879DBu);  // NativeStringVector_Resize
    edx = word18;
    word38 = edx;
    enter(c, entry - 0x38, 0xBF6989u, 0x8879E5u);  // _free_00bf6989
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x34, 0x885350u, 0x8879F9u);  // VfsFileBlockScope_Destruct
    ecx = wordC;
    edi = word34;
    ebp = word30;
    esi = word2C;
    ebx = word28;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x20; return;
}

x32::Rep rows[] = {
    {0x887750, "auto_script", "MissionLuaHost_CallNamed", enter_887750},
};
const bool installed = install(rows);
}  // namespace
}
