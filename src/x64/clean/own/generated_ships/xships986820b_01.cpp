// xships986820b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships986820b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships986820b {
namespace {
// 986820
// to be polished: plain form, because: plain form asked for
void enter_986820(Cpu& c) {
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
    word8 = 0xCAC508u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word54 = ebx;
    word58 = ebp;
    word5C = esi;
    esi = ecx;
    word60 = edi;
    edi = memory<u32>(esi + 0x24);
    ebx = 0;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word50 = esi;
    word4C = edi;
    word38 = 0xCE37FCu;
    word34 = edi;
    if (zero) goto at986866;
    word64 = edi;
    enter(c, entry - 0x64, memory<u32>(0xCE2218u), 0x986862u);
    memory<u32>(edi + 0x18) += 1;
at986866:
    ebp = arg1;
    word64 = 1;
    ecx = ebp;
    word4 = ebx;
    enter(c, entry - 0x64, 0x923810u, 0x986877u);  // EntityAncestor
    if (eax == 0) goto at986897;
    word64 = 1;
    ecx = ebp;
    enter(c, entry - 0x64, 0x923810u, 0x986884u);  // EntityAncestor
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word64 = 0x44u;
    enter(c, entry - 0x64, eax, 0x98688Fu);
    if (u8(eax) == 0) goto at986AD5;
at986897:
    word64 = 0xD1B844u;  // "shipLanded"
    ecx = entry - 0x48;
    memory<u8>(esi + 0x104) = u8(u8(ebx));
    memory<u8>(esi + 0x105) = u8(u8(ebx));
    enter(c, entry - 0x64, 0x41E870u, 0x9868B1u);  // NativeString_Assign
    ecx = entry - 0x48;
    word64 = ecx;
    ecx = esi + 0xF8;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x64, 0x980150u, 0x9868C6u);  // WarningManager_ChannelIndex
    esi = eax;
    eax = word44;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at9868EB;
    ecx = word48;
    word64 = 1;
    ecx += 1;
    word68 = ecx;
    word6C = eax;
    enter(c, entry - 0x6C, 0x419CC0u, 0x9868E4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6C, 0xBD1510u, 0x9868EBu);  // SizedStoragePool_ReturnBlock
at9868EB:
    eax = memory<u32>(esi + 8);
    if (eax == ebx) goto at986AD1;
    word2C = ebx;
    word28 = ebx;
    word24 = ebx;
    word64 = 8;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x64, 0xBF681Bu, 0x98690Eu);  // operator_new_00bf681b
    if (eax == ebx) goto at986934;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(eax) = 0xD1AF24u;
    if (zero) goto at98692C;
    ecx = memory<u16>(ebp + 0x174);
    memory<u16>(eax + 4) = u16(u16(ecx));
    goto at986936;
at98692C:
    ecx = 0;
    memory<u16>(eax + 4) = u16(u16(ecx));
    goto at986936;
at986934:
    eax = 0;
at986936:
    edx = entry + 4;
    word64 = edx;
    ecx = entry - 0x30;
    arg1 = eax;
    enter(c, entry - 0x64, 0x975EA0u, 0x986948u);
    word44 = ebx;
    word40 = ebx;
    word3C = ebx;
    eax = entry - 0x48;
    word64 = eax;
    ecx = entry - 0x30;
    word68 = ecx;
    ecx = word50;
    word6C = esi;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x6C, 0x97B8C0u, 0x98696Du);  // WarningChannel_Evaluate
    edx = word2C;
    edi = 0;
at986973:
    if (edx == ebx) goto at9869A1;
    eax = word28;
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at9869A1;
    ecx = memory<u32>(edx + edi * 4);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = edx + edi * 4;
    if (zero) goto at98699C;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    word64 = 1;
    enter(c, entry - 0x64, eax, 0x986996u);
    memory<u32>(esi) = ebx;
    edx = word2C;
at98699C:
    edi += 1;
    goto at986973;
at9869A1:
    ecx = word44;
    if (ecx == ebx) goto at986A66;
    eax = word40;
    eax -= ecx;
    { const u32 old = u32(s32(eax)); const u32 result = u32(u32(s32(eax) >> 3)); eax = result; zero = result == 0; }
    if (zero) goto at986A66;
    word64 = 0xCu;
    enter(c, entry - 0x64, 0xBF681Bu, 0x9869C3u);  // operator_new_00bf681b
    if (eax == ebx) goto at9869D6;
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = ebx;
    memory<u32>(eax + 8) = ebx;
    edi = eax;
    goto at9869D8;
at9869D6:
    edi = 0;
at9869D8:
    word64 = ebp;
    ecx = entry - 0x20;
    enter(c, entry - 0x64, 0x884A90u, 0x9869E2u);  // variant_construct_entity_00884a90
    ecx = entry - 0x20;
    word64 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x64, 0x6EDF00u, 0x9869F3u);  // LuaVariantVector_PushBack
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x60, 0x884AF0u, 0x986A01u);  // variant_destruct_00884af0
    esi = 0;
at986A03:
    ecx = word44;
    if (ecx == ebx) goto at986A36;
    eax = word40;
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi >= eax) goto at986A36;
    eax = memory<u32>(0xE188A8u);
    word64 = 0xFFFFFFFFu;
    word68 = ebx;
    word6C = edi;
    edx = ecx + esi * 8;
    ecx = memory<u32>(eax + 0x1A08);
    word70 = edx;
    word74 = ebx;
    enter(c, entry - 0x74, 0x887E50u, 0x986A31u);  // MissionLuaHost_CallNamedThreadSafe
    esi += 1;
    goto at986A03;
at986A36:
    if (edi == ebx) goto at986A57;
    word64 = ebx;
    ecx = edi;
    enter(c, entry - 0x64, 0x6B88E0u, 0x986A42u);  // LuaVariantVector_Resize
    eax = memory<u32>(edi);
    word64 = eax;
    enter(c, entry - 0x64, 0xBF6989u, 0x986A4Au);  // _free_00bf6989
    word68 = edi;
    enter(c, entry - 0x68, 0xBF65ACu, 0x986A50u);  // _free
    ecx = word44;
at986A57:
    edx = word50;
    memory<u8>(edx + 0x105) = u8(1);
    edx = word2C;
at986A66:
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at986AB4;
    edi = word40;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    esi = ecx;
    if (zero) goto at986AA7;
at986A80:
    ecx = memory<u32>(esi + 4);
    if (ecx == ebx) goto at986A9C;
    eax = memory<u32>(esi);
    word64 = 1;
    eax += 1;
    word68 = eax;
    word6C = ecx;
    enter(c, entry - 0x6C, 0x419CC0u, 0x986A95u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x6C, 0xBD1510u, 0x986A9Cu);  // SizedStoragePool_ReturnBlock
at986A9C:
    esi += 8;
    if (esi != edi) goto at986A80;
    ecx = word44;
at986AA7:
    word64 = ecx;
    enter(c, entry - 0x64, 0xBF65ACu, 0x986AADu);  // _free
    edx = word2C;
at986AB4:
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; }
    word44 = ebx;
    word40 = ebx;
    word3C = ebx;
    if (zero) goto at986ACD;
    word64 = edx;
    enter(c, entry - 0x64, 0xBF65ACu, 0x986ACAu);  // _free
at986ACD:
    edi = word4C;
at986AD1:
    eax = word50;
at986AD5:
    if (edi == ebx) goto at986AE4;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word64 = edi;
    enter(c, entry - 0x64, memory<u32>(0xCE2210u), 0x986AE4u);
at986AE4:
    ecx = wordC;
    edi = word60;
    esi = word5C;
    ebp = word58;
    ebx = word54;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 9882F0
// to be polished: plain form, because: plain form asked for
void enter_9882F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = 0xCAC6A0u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = ebp;
    ebp = arg1;
    word44 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 4);
    ebx = 0;
    { const u8 left = memory<u8>(eax + 0x1D), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word48 = edi;
    if (!zero) goto at988335;
    edx = memory<u32>(ebp);
at988322:
    if (memory<u32>(eax + 0xC) >= edx) goto at98832C;
    eax = memory<u32>(eax + 8);
    goto at988330;
at98832C:
    ecx = eax;
    eax = memory<u32>(eax);
at988330:
    if (memory<u8>(eax + 0x1D) == u8(ebx)) goto at988322;
at988335:
    { const u32 left = ecx, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    edi = ecx;
    if (zero) goto at988348;
    eax = memory<u32>(ebp);
    if (eax >= memory<u32>(ecx + 0xC)) goto at988414;
at988348:
    ecx = entry - 0x28;
    enter(c, entry - 0x48, 0x96BDF0u, 0x988351u);
    word24 = eax;
    memory<u8>(eax + 0x1D) = u8(1);
    eax = word24;
    memory<u32>(eax + 4) = eax;
    eax = word24;
    memory<u32>(eax) = eax;
    eax = word24;
    memory<u32>(eax + 8) = eax;
    word20 = ebx;
    ecx = arg1;
    edx = memory<u32>(ecx);
    eax = entry - 0x28;
    word4C = eax;
    ecx = entry - 0x18;
    word4 = ebx;
    word1C = edx;
    enter(c, entry - 0x4C, 0x986FF0u, 0x98838Du);
    ecx = entry - 0x1C;
    word4C = ecx;
    word50 = edi;
    word54 = esi;
    edx = entry - 0x38;
    word58 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x58, 0x988100u, 0x9883A5u);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    eax = word14;
    edx = memory<u32>(eax);
    word4C = eax;
    ecx = entry - 0x18;
    word50 = ecx;
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    eax = entry - 0x30;
    word5C = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, 0x97F320u, 0x9883C8u);
    ecx = word14;
    word4C = ecx;
    enter(c, entry - 0x4C, 0xBF65ACu, 0x9883D2u);  // _free
    eax = word24;
    word4C = eax;
    ecx = entry - 0x28;
    word50 = ecx;
    word14 = ebx;
    word10 = ebx;
    edx = memory<u32>(eax);
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    edx = entry - 0x30;
    word5C = edx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x5C, 0x97F320u, 0x9883FFu);
    eax = word24;
    word4C = eax;
    enter(c, entry - 0x4C, 0xBF65ACu, 0x988409u);  // _free
    word24 = ebx;
    word20 = ebx;
at988414:
    if (esi != ebx) goto at98841D;
    enter(c, entry - 0x48, 0xBF6713u, 0x98841Du);  // LIBCRT_unmatched_00bf6713
at98841D:
    if (edi != memory<u32>(esi + 4)) goto at988427;
    enter(c, entry - 0x48, 0xBF6713u, 0x988427u);  // LIBCRT_unmatched_00bf6713
at988427:
    ecx = wordC;
    eax = edi + 0x10;
    edi = word48;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x986820, "auto_ships", "MissionEvents_ReportShipLanded", enter_986820},
    {0x9882F0, "auto_ships", "sub_9882F0", enter_9882F0},
};
const bool installed = install(rows);
}  // namespace
}
