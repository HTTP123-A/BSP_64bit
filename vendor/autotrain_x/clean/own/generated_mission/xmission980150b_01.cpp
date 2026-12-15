// xmission980150b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission980150b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmission980150b {
namespace {
// 980150
// to be polished: plain form, because: plain form asked for
void enter_980150(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = 0xCABCF0u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word40 = ebx;
    word44 = ebp;
    ebp = arg1;
    word48 = esi;
    word4C = edi;
    word50 = ebp;
    edi = ecx;
    enter(c, entry - 0x50, 0x96B560u, 0x980178u);
    ebx = 0;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = eax;
    if (!zero) goto at980185;
    enter(c, entry - 0x4C, 0xBF6713u, 0x980185u);  // LIBCRT_unmatched_00bf6713
at980185:
    if (esi == memory<u32>(edi + 4)) goto at98019E;
    eax = esi + 0xC;
    word50 = eax;
    word54 = ebp;
    ecx = edi;
    enter(c, entry - 0x54, 0x443D00u, 0x980196u);  // NativeString_LessCaseInsensitive
    if (u8(eax) == 0) goto at980237;
at98019E:
    ecx = entry - 0x2C;
    enter(c, entry - 0x4C, 0x96BDA0u, 0x9801A7u);
    word28 = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = word28;
    memory<u32>(eax + 4) = eax;
    eax = word28;
    memory<u32>(eax) = eax;
    eax = word28;
    memory<u32>(eax + 8) = eax;
    word24 = ebx;
    ecx = entry - 0x2C;
    word50 = ecx;
    word54 = ebp;
    ecx = entry - 0x20;
    word4 = ebx;
    enter(c, entry - 0x54, 0x97B9F0u, 0x9801DAu);
    word50 = eax;
    word54 = esi;
    word58 = edi;
    edx = entry - 0x3C;
    word5C = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x5C, 0x97F0F0u, 0x9801EEu);
    edi = memory<u32>(eax);
    esi = memory<u32>(eax + 4);
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x4C, 0x979F90u, 0x980200u);
    eax = word28;
    edx = memory<u32>(eax);
    word50 = eax;
    ecx = entry - 0x2C;
    word54 = ecx;
    word58 = edx;
    ebp = ecx;
    word5C = ebp;
    eax = entry - 0x34;
    word60 = eax;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x60, 0x973940u, 0x980222u);
    ecx = word28;
    word50 = ecx;
    enter(c, entry - 0x50, 0xBF65ACu, 0x98022Cu);  // _free
    word28 = ebx;
    word24 = ebx;
at980237:
    if (edi != ebx) goto at980240;
    enter(c, entry - 0x4C, 0xBF6713u, 0x980240u);  // LIBCRT_unmatched_00bf6713
at980240:
    if (esi != memory<u32>(edi + 4)) goto at98024A;
    enter(c, entry - 0x4C, 0xBF6713u, 0x98024Au);  // LIBCRT_unmatched_00bf6713
at98024A:
    ecx = wordC;
    edi = word4C;
    eax = esi + 0x14;
    esi = word48;
    ebp = word44;
    ebx = word40;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 982990
// to be polished: plain form, because: plain form asked for
void enter_982990(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCABFA8u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word54 = ebx;
    word58 = esi;
    word5C = edi;
    edi = ecx;
    esi = memory<u32>(edi + 0x24);
    ebx = 0;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    word50 = edi;
    word4C = esi;
    word38 = 0xCE37FCu;
    word34 = esi;
    if (zero) goto at9829D5;
    word60 = esi;
    enter(c, entry - 0x60, memory<u32>(0xCE2218u), 0x9829D1u);
    memory<u32>(esi + 0x18) += 1;
at9829D5:
    word60 = ebp;
    word64 = 1;
    word68 = 9;
    ecx = entry - 0x48;
    word4 = ebx;
    memory<u8>(edi + 0x104) = u8(u8(ebx));
    memory<u8>(edi + 0x105) = u8(u8(ebx));
    word48 = ebx;
    word44 = ebx;
    enter(c, entry - 0x68, 0x41DD40u, 0x9829FBu);  // NativeString_Resize
    esi = word44;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word48;
    if (zero) goto at982A19;
    eax = ebp + 1;
    word64 = eax;
    word68 = 0xD03A6Cu;  // "surrender"
    word6C = esi;
    enter(c, entry - 0x6C, 0xBF7680u, 0x982A16u);  // _memcpy
at982A19:
    ecx = entry - 0x48;
    word64 = ecx;
    ecx = edi + 0xF8;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x64, 0x980150u, 0x982A2Eu);  // WarningManager_ChannelIndex
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at982A4B;
    word64 = 1;
    eax = ebp + 1;
    word68 = eax;
    word6C = esi;
    enter(c, entry - 0x6C, 0x419CC0u, 0x982A44u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6C, 0xBD1510u, 0x982A4Bu);  // SizedStoragePool_ReturnBlock
at982A4B:
    eax = memory<u32>(edi + 8);
    if (eax == ebx) goto at982C1D;
    word2C = ebx;
    word28 = ebx;
    word24 = ebx;
    word64 = 8;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x64, 0xBF681Bu, 0x982A6Eu);  // operator_new_00bf681b
    ebp = arg1;
    if (eax == ebx) goto at982A84;
    memory<u32>(eax) = 0xD1AF2Cu;
    memory<u32>(eax + 4) = ebp;
    goto at982A86;
at982A84:
    eax = 0;
at982A86:
    edx = entry + 4;
    word64 = edx;
    ecx = entry - 0x30;
    arg1 = eax;
    enter(c, entry - 0x64, 0x975EA0u, 0x982A98u);
    word44 = ebx;
    word40 = ebx;
    word3C = ebx;
    eax = entry - 0x48;
    word64 = eax;
    ecx = entry - 0x30;
    word68 = ecx;
    ecx = word50;
    word6C = edi;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x6C, 0x97B8C0u, 0x982ABDu);  // WarningChannel_Evaluate
    edx = word2C;
    edi = 0;
at982AC3:
    if (edx == ebx) goto at982AF1;
    eax = word28;
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at982AF1;
    ecx = memory<u32>(edx + edi * 4);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = edx + edi * 4;
    if (zero) goto at982AEC;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    word64 = 1;
    enter(c, entry - 0x64, eax, 0x982AE6u);
    memory<u32>(esi) = ebx;
    edx = word2C;
at982AEC:
    edi += 1;
    goto at982AC3;
at982AF1:
    ecx = word44;
    if (ecx == ebx) goto at982BB6;
    eax = word40;
    eax -= ecx;
    { const u32 old = u32(s32(eax)); const u32 result = u32(u32(s32(eax) >> 3)); eax = result; zero = result == 0; }
    if (zero) goto at982BB6;
    word64 = 0xCu;
    enter(c, entry - 0x64, 0xBF681Bu, 0x982B13u);  // operator_new_00bf681b
    if (eax == ebx) goto at982B26;
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = ebx;
    memory<u32>(eax + 8) = ebx;
    edi = eax;
    goto at982B28;
at982B26:
    edi = 0;
at982B28:
    word64 = ebp;
    ecx = entry - 0x20;
    enter(c, entry - 0x64, 0x884A00u, 0x982B32u);  // variant_construct_int_00884a00
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x64, 0x6EDF00u, 0x982B43u);  // LuaVariantVector_PushBack
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x60, 0x884AF0u, 0x982B51u);  // variant_destruct_00884af0
    esi = 0;
at982B53:
    ecx = word44;
    if (ecx == ebx) goto at982B86;
    eax = word40;
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi >= eax) goto at982B86;
    eax = memory<u32>(0xE188A8u);
    word64 = 0xFFFFFFFFu;
    word68 = ebx;
    word6C = edi;
    edx = ecx + esi * 8;
    ecx = memory<u32>(eax + 0x1A08);
    word70 = edx;
    word74 = ebx;
    enter(c, entry - 0x74, 0x887E50u, 0x982B81u);  // MissionLuaHost_CallNamedThreadSafe
    esi += 1;
    goto at982B53;
at982B86:
    if (edi == ebx) goto at982BA7;
    word64 = ebx;
    ecx = edi;
    enter(c, entry - 0x64, 0x6B88E0u, 0x982B92u);  // LuaVariantVector_Resize
    eax = memory<u32>(edi);
    word64 = eax;
    enter(c, entry - 0x64, 0xBF6989u, 0x982B9Au);  // _free_00bf6989
    word68 = edi;
    enter(c, entry - 0x68, 0xBF65ACu, 0x982BA0u);  // _free
    ecx = word44;
at982BA7:
    edx = word50;
    memory<u8>(edx + 0x105) = u8(1);
    edx = word2C;
at982BB6:
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at982C04;
    edi = word40;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    esi = ecx;
    if (zero) goto at982BF7;
at982BD0:
    ecx = memory<u32>(esi + 4);
    if (ecx == ebx) goto at982BEC;
    eax = memory<u32>(esi);
    word64 = 1;
    eax += 1;
    word68 = eax;
    word6C = ecx;
    enter(c, entry - 0x6C, 0x419CC0u, 0x982BE5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6C, 0xBD1510u, 0x982BECu);  // SizedStoragePool_ReturnBlock
at982BEC:
    esi += 8;
    if (esi != edi) goto at982BD0;
    ecx = word44;
at982BF7:
    word64 = ecx;
    enter(c, entry - 0x64, 0xBF65ACu, 0x982BFDu);  // _free
    edx = word2C;
at982C04:
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; }
    word44 = ebx;
    word40 = ebx;
    word3C = ebx;
    if (zero) goto at982C1D;
    word64 = edx;
    enter(c, entry - 0x64, 0xBF65ACu, 0x982C1Au);  // _free
at982C1D:
    eax = word50;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word60;
    if (zero) goto at982C3B;
    memory<u32>(eax + 0x18) += 0xFFFFFFFFu;
    word60 = eax;
    enter(c, entry - 0x60, memory<u32>(0xCE2210u), 0x982C3Bu);
at982C3B:
    ecx = wordC;
    edi = word5C;
    esi = word58;
    ebx = word54;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x980150, "auto_mission", "WarningManager_ChannelIndex", enter_980150},
    {0x982990, "auto_mission", "WarningManager_DispatchSurrenderChannel", enter_982990},
};
const bool installed = install(rows);
}  // namespace
}
