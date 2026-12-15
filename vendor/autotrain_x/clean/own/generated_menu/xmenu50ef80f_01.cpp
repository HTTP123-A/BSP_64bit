// xmenu50ef80f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu50ef80f_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu50ef80f {
namespace {
// 50EF80
// to be polished: plain form, because: plain form asked for
void enter_50EF80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0);
    u32 &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB4 = memory<u32>(entry - 0xB4);
    u32 &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC8 = memory<u32>(entry - 0xC8);
    u32 &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8);
    u32 &wordDC = memory<u32>(entry - 0xDC), &wordE0 = memory<u32>(entry - 0xE0), &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8);
    u32 &wordEC = memory<u32>(entry - 0xEC), &wordF0 = memory<u32>(entry - 0xF0);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC6A042u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordD0 = ebx;
    eax = 0;
    wordD4 = esi;
    wordD8 = edi;
    word9C = ecx;
    word8C = eax;
    word88 = eax;
    word84 = eax;
    word4 = eax;
    word7C = eax;
    word78 = eax;
    word74 = eax;
    word40 = eax;
    word3C = eax;
    word38 = eax;
    word18 = eax;
    word14 = eax;
    word10 = eax;
    esi = memory<u32>(ecx + 0x464);
    { const u32 left = memory<u32>(ecx + 0x460), right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = ecx + 0x45C;
    part<u8>(word4, 0) = u8(3);
    word2C = ebx;
    if (carry || zero) goto at50F015;
    enter(c, entry - 0xD8, 0xBF6713u, 0x50F015u);  // LIBCRT_unmatched_00bf6713
at50F015:
    edi = memory<u32>(ebx + 4);
    if (edi <= memory<u32>(ebx + 8)) goto at50F022;
    enter(c, entry - 0xD8, 0xBF6713u, 0x50F022u);  // LIBCRT_unmatched_00bf6713
at50F022:
    wordDC = ebp;
    wordE0 = esi;
    wordE4 = ebx;
    wordE8 = edi;
    wordEC = ebx;
    eax = entry - 0x28;
    wordF0 = eax;
    ecx = ebx;
    enter(c, entry - 0xF0, 0x50A110u, 0x50F036u);
    esi = 0;
    word98 = esi;
    word94 = esi;
    ecx = entry - 0x1C;
    wordE0 = ecx;
    edx = entry - 0x44;
    wordE4 = edx;
    eax = entry - 0x80;
    wordE8 = eax;
    ecx = entry - 0x90;
    wordEC = ecx;
    ecx = word9C;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0xEC, 0x50A400u, 0x50F06Bu);  // TacticalLibrary_ReadVehicleClassRow
    word50 = esi;
    word4C = esi;
    word48 = esi;
    word60 = esi;
    word5C = esi;
    word58 = esi;
    edx = arg2;
    eax = arg1;
    edx = edx * 0x154u;
    ebp = edx + eax;
    edi = 0;
    part<u8>(word4, 0) = u8(6);
    wordCC = esi;
    word20 = ebp;
    edx = edi;
at50F0C0:
    ecx = memory<u32>(ebp + 0x170);
    if (ecx == edi) goto at50F632;
    eax = memory<u32>(ebp + 0x174);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edx >= eax) goto at50F632;
    wordB8 = edi;
    wordB4 = edi;
    wordAC = edi;
    wordA8 = edi;
    wordA4 = edi;
    part<u8>(wordBC, 1) = u8(1);
    ecx = memory<u32>(ebp + 0x160);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    wordA0 = 1;
    esi = edx + edx;
    if (zero) goto at50F126;
    eax = memory<u32>(ebp + 0x164);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto at50F12B;
at50F126:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F12Bu);  // LIBCRT_unmatched_00bf6713
at50F12B:
    ecx = memory<u32>(ebp + 0x160);
    eax = ecx + esi * 8;
    eax = memory<u32>(eax + 4);
    if (eax != edi) goto at50F140;
    eax = 0xE18D78u;
at50F140:
    wordE0 = eax;
    enter(c, entry - 0xE0, 0xBF8417u, 0x50F146u);
    ecx = memory<u32>(ebp + 0x160);
    esi += 1;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    wordC8 = eax;
    if (zero) goto at50F169;
    eax = memory<u32>(ebp + 0x164);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto at50F16E;
at50F169:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F16Eu);  // LIBCRT_unmatched_00bf6713
at50F16E:
    edx = memory<u32>(ebp + 0x160);
    eax = edx + esi * 8;
    eax = memory<u32>(eax + 4);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    esi = eax;
    if (!zero) goto at50F185;
    esi = 0xE18D78u;
at50F185:
    eax = esi;
    word6C = edi;
    word68 = edi;
    edx = eax + 1;
at50F192:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at50F192;
    eax -= edx;
    wordE0 = 1;
    wordE4 = eax;
    ecx = entry - 0x6C;
    enter(c, entry - 0xE4, 0x41DD40u, 0x50F1A9u);  // NativeString_Resize
    eax = word68;
    if (eax == edi) goto at50F1C3;
    ecx = word6C;
    ecx += 1;
    wordE0 = ecx;
    wordE4 = esi;
    wordE8 = eax;
    enter(c, entry - 0xE8, 0xBF7680u, 0x50F1C0u);  // _memcpy
at50F1C3:
    ecx = memory<u32>(0xE188A8u);
    edx = entry - 0x6C;
    ecx += 0x650u;
    wordE0 = edx;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0xE0, 0x7FC4C0u, 0x50F1E1u);  // Profile_IsUnlockSatisfied
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = word68;
    setLow(ebx, (zero) ? 1 : 0);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at50F20D;
    ecx = word6C;
    wordE0 = 1;
    ecx += 1;
    wordE4 = ecx;
    wordE8 = eax;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50F206u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50F20Du);  // SizedStoragePool_ReturnBlock
at50F20D:
    if (u8(ebx) == 0) goto at50F2C9;
    eax = memory<u32>(ebp + 0x180);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(wordBC, 0) = u8(0);
    part<u8>(wordBC, 1) = u8(0);
    wordC0 = 0xFFFFFFFFu;
    if (zero) goto at50F28D;
    ecx = memory<u32>(ebp + 0x184);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (zero) goto at50F28D;
    ecx = eax;
    if (ecx == edi) goto at50F255;
    eax = memory<u32>(ebp + 0x184);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (wordCC < eax) goto at50F25A;
at50F255:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F25Au);  // LIBCRT_unmatched_00bf6713
at50F25A:
    edx = memory<u32>(ebp + 0x180);
    eax = wordCC;
    esi = edx + eax * 8;
    ecx = entry - 0xB8;
    if (ecx == esi) goto at50F2B3;
    eax = memory<u32>(esi);
    wordE0 = 1;
    wordE4 = eax;
    enter(c, entry - 0xE4, 0x41DD40u, 0x50F279u);  // NativeString_Resize
    if (memory<u32>(esi) == edi) goto at50F2B3;
    edx = wordB8;
    eax = memory<u32>(esi + 4);
    ecx = wordB4;
    wordE0 = edx;
    wordE4 = eax;
    wordE8 = ecx;
    goto at50F2AB;
at50F28D:
    wordE0 = edi;
    wordE4 = edi;
    ecx = entry - 0xB8;
    enter(c, entry - 0xE4, 0x41DD40u, 0x50F298u);  // NativeString_Resize
    eax = wordB4;
    if (eax == edi) goto at50F2B3;
    edx = wordB8;
    wordE0 = edx;
    wordE4 = 0xCE3A0Cu;
    wordE8 = eax;
at50F2AB:
    enter(c, entry - 0xE8, 0xBF7680u, 0x50F2B0u);  // _memcpy
at50F2B3:
    eax = entry - 0xC8;
    wordE0 = eax;
    ecx = entry - 0x54;
    enter(c, entry - 0xE0, 0x50E110u, 0x50F2C4u);
    goto at50F5E0;
at50F2C9:
    ecx = wordC8;
    edx = arg2;
    eax = arg1;
    wordE0 = ecx;
    ecx = word9C;
    wordE4 = edx;
    wordE8 = eax;
    enter(c, entry - 0xE8, 0x4FC840u, 0x50F2E7u);  // TacticalLibrary_OrderOfBattleContains
    ecx = memory<u32>(ebp + 0x170);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(wordBC, 0) = u8(u8(eax));
    part<u8>(wordBC, 1) = u8(1);
    if (zero) goto at50F30B;
    eax = memory<u32>(ebp + 0x174);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (wordCC < eax) goto at50F310;
at50F30B:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F310u);  // LIBCRT_unmatched_00bf6713
at50F310:
    esi = wordCC;
    eax = memory<u32>(ebp + 0x170);
    esi += esi;
    esi += esi;
    esi += esi;
    eax += esi;
    eax = memory<u32>(eax + 4);
    if (eax != edi) goto at50F32E;
    eax = 0xE18D78u;
at50F32E:
    wordE0 = eax;
    enter(c, entry - 0xE0, 0xBF8417u, 0x50F334u);
    wordC0 = eax;
    eax = memory<u32>(ebp + 0x180);
    if (eax == edi) goto at50F46C;
    ecx = memory<u32>(ebp + 0x184);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (zero) goto at50F46C;
    wordE0 = 1;
    ebx = 0;
    wordE4 = 8;
    ecx = entry - 0x34;
    word34 = ebx;
    word30 = ebx;
    enter(c, entry - 0xE4, 0x41DD40u, 0x50F37Au);  // NativeString_Resize
    edi = word30;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebx = word34;
    if (zero) goto at50F39E;
    edx = ebx + 1;
    wordE0 = edx;
    wordE4 = 0xCEBC00u;  // "_reached"
    wordE8 = edi;
    enter(c, entry - 0xE8, 0xBF7680u, 0x50F39Bu);  // _memcpy
at50F39E:
    ecx = memory<u32>(ebp + 0x180);
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at50F3C1;
    eax = memory<u32>(ebp + 0x184);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (wordCC < eax) goto at50F3C6;
at50F3C1:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F3C6u);  // LIBCRT_unmatched_00bf6713
at50F3C6:
    ecx = memory<u32>(ebp + 0x180);
    eax = entry - 0x34;
    wordE0 = eax;
    edx = entry - 0x28;
    ecx += esi;
    wordE4 = edx;
    enter(c, entry - 0xE4, 0x4261A0u, 0x50F3E3u);  // NativeString_Concat
    esi = eax;
    eax = entry - 0xB8;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at50F41E;
    eax = memory<u32>(esi);
    wordE0 = 1;
    wordE4 = eax;
    ecx = entry - 0xB8;
    enter(c, entry - 0xE4, 0x41DD40u, 0x50F403u);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at50F41E;
    ecx = wordB8;
    edx = memory<u32>(esi + 4);
    eax = wordB4;
    wordE0 = ecx;
    wordE4 = edx;
    wordE8 = eax;
    enter(c, entry - 0xE8, 0xBF7680u, 0x50F41Bu);  // _memcpy
at50F41E:
    ecx = word24;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at50F44B;
    eax = word28;
    wordE0 = 1;
    eax += 1;
    wordE4 = eax;
    wordE8 = ecx;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50F444u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50F44Bu);  // SizedStoragePool_ReturnBlock
at50F44B:
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at50F492;
    wordE0 = 1;
    eax = ebx + 1;
    wordE4 = eax;
    wordE8 = edi;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50F463u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50F46Au);  // SizedStoragePool_ReturnBlock
    goto at50F492;
at50F46C:
    wordE0 = edi;
    wordE4 = edi;
    ecx = entry - 0xB8;
    enter(c, entry - 0xE4, 0x41DD40u, 0x50F477u);  // NativeString_Resize
    eax = wordB4;
    if (eax == edi) goto at50F492;
    ecx = wordB8;
    wordE0 = ecx;
    wordE4 = 0xCE3A0Cu;
    wordE8 = eax;
    enter(c, entry - 0xE8, 0xBF7680u, 0x50F48Fu);  // _memcpy
at50F492:
    eax = wordC8;
    ecx = word9C;
    edx = entry - 0x98;
    wordE0 = edx;
    wordE4 = eax;
    enter(c, entry - 0xE4, 0x4FD7C0u, 0x50F4A5u);  // VehicleClassLua_GetType
    { const u8 left = part<u8>(wordBC, 0), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = word94;
    edi = word98;
    if (zero) goto at50F5D0;
    esi = 0;
    ebx = ebx;
at50F4C0:
    ecx = word7C;
    if (ecx == 0) goto at50F5D0;
    eax = word78;
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi >= eax) goto at50F5D0;
    eax = memory<u32>(ecx + esi * 8);
    if (eax != edi) goto at50F5C8;
    if (eax != 0) goto at50F4F4;
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at50F50B;
at50F4F4:
    if (edi != 0) goto at50F4FD;
    eax = edi + 1;
    goto at50F50B;
at50F4FD:
    ecx = memory<u32>(ecx + esi * 8 + 4);
    wordE0 = ebx;
    wordE4 = ecx;
    enter(c, entry - 0xE4, 0xBF7FBFu, 0x50F508u);  // __stricmp
at50F50B:
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at50F5C8;
    ecx = word40;
    if (ecx == 0) goto at50F533;
    eax = word3C;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at50F538;
at50F533:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F538u);  // LIBCRT_unmatched_00bf6713
at50F538:
    edx = arg2;
    eax = word40;
    if (edx != memory<u32>(eax + esi * 4)) goto at50F5C8;
    ecx = word8C;
    if (ecx == 0) goto at50F560;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at50F565;
at50F560:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F565u);  // LIBCRT_unmatched_00bf6713
at50F565:
    ecx = word8C;
    edx = memory<u32>(ecx + esi * 4);
    if (edx == wordC8) goto at50F5C8;
    if (ecx == 0) goto at50F583;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at50F588;
at50F583:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F588u);  // LIBCRT_unmatched_00bf6713
at50F588:
    eax = word8C;
    ecx = memory<u32>(eax + esi * 4);
    wordE0 = ecx;
    ecx = word9C;
    enter(c, entry - 0xE0, 0x4FB090u, 0x50F599u);  // TacticalLibrary_FindEntryById
    if (eax == 0) goto at50F5C8;
    ecx = word8C;
    if (ecx == 0) goto at50F5B2;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at50F5BB;
at50F5B2:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F5B7u);  // LIBCRT_unmatched_00bf6713
    ecx = word8C;
at50F5BB:
    edx = ecx + esi * 4;
    wordE0 = edx;
    ecx = entry - 0xB0;
    enter(c, entry - 0xE0, 0x442190u, 0x50F5C8u);
at50F5C8:
    esi += 1;
    goto at50F4C0;
at50F5D0:
    eax = entry - 0xC8;
    wordE0 = eax;
    ecx = entry - 0x64;
    enter(c, entry - 0xE0, 0x50E110u, 0x50F5DEu);
    edi = 0;
at50F5E0:
    eax = wordAC;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at50F5F9;
    wordE0 = eax;
    enter(c, entry - 0xE0, 0xBF65ACu, 0x50F5F6u);  // _free
at50F5F9:
    ecx = wordB4;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    wordAC = edi;
    wordA8 = edi;
    wordA4 = edi;
    if (zero) goto at50F624;
    eax = wordB8;
    wordE0 = 1;
    eax += 1;
    wordE4 = eax;
    wordE8 = ecx;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50F61Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50F624u);  // SizedStoragePool_ReturnBlock
at50F624:
    wordCC += 1;
    edx = wordCC;
    goto at50F0C0;
at50F632:
    ebx = 0;
    edi = 0;
at50F636:
    ecx = memory<u32>(ebp + 0x130);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    wordCC = edi;
    if (zero) goto at50FA32;
    eax = memory<u32>(ebp + 0x134);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at50FA32;
    wordB8 = ebx;
    wordB4 = ebx;
    wordAC = ebx;
    wordA8 = ebx;
    wordA4 = ebx;
    wordA0 = ebx;
    part<u8>(wordBC, 1) = u8(1);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    if (zero) goto at50F693;
    eax = memory<u32>(ebp + 0x134);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at50F698;
at50F693:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F698u);  // LIBCRT_unmatched_00bf6713
at50F698:
    eax = memory<u32>(ebp + 0x130);
    esi = edi * 8;
    eax += esi;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at50F6B3;
    eax = 0xE18D78u;
at50F6B3:
    wordE0 = eax;
    enter(c, entry - 0xE0, 0xBF8417u, 0x50F6B9u);
    ecx = arg2;
    edx = arg1;
    wordE0 = eax;
    wordE4 = ecx;
    ecx = word9C;
    wordE8 = edx;
    wordC8 = eax;
    enter(c, entry - 0xE8, 0x4FC840u, 0x50F6DAu);  // TacticalLibrary_OrderOfBattleContains
    ecx = memory<u32>(ebp + 0x140);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(wordBC, 0) = u8(u8(eax));
    if (zero) goto at50F6F7;
    eax = memory<u32>(ebp + 0x144);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at50F6FC;
at50F6F7:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F6FCu);  // LIBCRT_unmatched_00bf6713
at50F6FC:
    eax = memory<u32>(ebp + 0x140);
    eax += esi;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at50F710;
    eax = 0xE18D78u;
at50F710:
    wordE0 = eax;
    enter(c, entry - 0xE0, 0xBF8417u, 0x50F716u);
    ecx = wordB4;
    wordC0 = eax;
    eax = wordB8;
    if (eax == ebx) goto at50F74E;
    if (ecx == ebx) goto at50F740;
    wordE0 = 1;
    eax += 1;
    wordE4 = eax;
    wordE8 = ecx;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50F739u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50F740u);  // SizedStoragePool_ReturnBlock
at50F740:
    ecx = 0;
    eax = 0;
    wordB4 = ecx;
    wordB8 = eax;
    goto at50F769;
at50F74E:
    if (ecx == ebx) goto at50F769;
    wordE0 = ebx;
    wordE4 = 0xCE3A0Cu;
    wordE8 = ecx;
    enter(c, entry - 0xE8, 0xBF7680u, 0x50F75Eu);  // _memcpy
    ecx = wordB4;
    eax = wordB8;
at50F769:
    if (part<u8>(wordBC, 0) == 0) goto at50F95F;
    ecx = wordC8;
    eax = entry - 0x98;
    wordE0 = eax;
    wordE4 = ecx;
    ecx = word9C;
    enter(c, entry - 0xE4, 0x4FD7C0u, 0x50F787u);  // VehicleClassLua_GetType
    ebp = word98;
    ebx = 0;
    ecx = ecx;
at50F790:
    ecx = word7C;
    if (ecx == 0) goto at50F8FA;
    eax = word78;
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebx >= eax) goto at50F8FA;
    eax = memory<u32>(ecx + ebx * 8);
    if (eax != ebp) goto at50F8F2;
    if (eax != 0) goto at50F7C4;
    eax = ebp;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at50F7DF;
at50F7C4:
    if (ebp != 0) goto at50F7CD;
    eax = ebp + 1;
    goto at50F7DF;
at50F7CD:
    edx = word94;
    eax = memory<u32>(ecx + ebx * 8 + 4);
    wordE0 = edx;
    wordE4 = eax;
    enter(c, entry - 0xE4, 0xBF7FBFu, 0x50F7DCu);  // __stricmp
at50F7DF:
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at50F8F2;
    ecx = word40;
    if (ecx == 0) goto at50F807;
    eax = word3C;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at50F80C;
at50F807:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F80Cu);  // LIBCRT_unmatched_00bf6713
at50F80C:
    ecx = arg2;
    edx = word40;
    if (ecx != memory<u32>(edx + ebx * 4)) goto at50F8F2;
    ecx = word8C;
    if (ecx == 0) goto at50F838;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at50F83D;
at50F838:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F83Du);  // LIBCRT_unmatched_00bf6713
at50F83D:
    ecx = word8C;
    eax = memory<u32>(ecx + ebx * 4);
    if (eax == wordC8) goto at50F8F2;
    if (ecx == 0) goto at50F85F;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at50F864;
at50F85F:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F864u);  // LIBCRT_unmatched_00bf6713
at50F864:
    ecx = word8C;
    edx = memory<u32>(ecx + ebx * 4);
    ecx = word9C;
    wordE0 = edx;
    enter(c, entry - 0xE0, 0x4FB090u, 0x50F875u);  // TacticalLibrary_FindEntryById
    if (eax == 0) goto at50F8F2;
    ecx = word8C;
    if (ecx == 0) goto at50F88E;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at50F897;
at50F88E:
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F893u);  // LIBCRT_unmatched_00bf6713
    ecx = word8C;
at50F897:
    edi = wordAC;
    { const u32 result = u32(edi); zero = result == 0; }
    eax = wordA8;
    esi = ecx + ebx * 4;
    if (zero) goto at50F8CD;
    edx = wordA4;
    ecx = eax;
    ecx -= edi;
    edx -= edi;
    ecx = u32(s32(ecx) >> 2);
    edx = u32(s32(edx) >> 2);
    if (ecx >= edx) goto at50F8CD;
    ecx = memory<u32>(esi);
    memory<u32>(eax) = ecx;
    eax += 4;
    wordA8 = eax;
    ebx += 1;
    goto at50F790;
at50F8CD:
    { const u32 left = edi, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = eax;
    if (carry || zero) goto at50F8D8;
    enter(c, entry - 0xDC, 0xBF6713u, 0x50F8D8u);  // LIBCRT_unmatched_00bf6713
at50F8D8:
    wordE0 = esi;
    eax = entry - 0xB0;
    wordE4 = ebp;
    wordE8 = eax;
    edx = entry - 0x28;
    wordEC = edx;
    ecx = eax;
    enter(c, entry - 0xEC, 0x441F30u, 0x50F8EEu);
    ebp = word98;
at50F8F2:
    ebx += 1;
    goto at50F790;
at50F8FA:
    edi = 6;
    { const u32 left = wordB8, right = edi, result = u32(left - right); zero = result == 0; }
    wordA0 = 3;
    if (zero) goto at50F94A;
    enter(c, entry - 0xDC, 0x419CC0u, 0x50F912u);  // SizedStoragePool_GetSingleton
    wordE0 = 1;
    wordE4 = 7;
    ecx = eax;
    enter(c, entry - 0xE4, 0xBD1120u, 0x50F91Du);  // SizedStoragePool_AllocateBlock
    esi = eax;
    eax = wordB4;
    if (eax == 0) goto at50F93E;
    ecx = wordB8;
    wordE0 = 1;
    ecx += 1;
    wordE4 = ecx;
    wordE8 = eax;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50F937u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50F93Eu);  // SizedStoragePool_ReturnBlock
at50F93E:
    wordB4 = esi;
    wordB8 = edi;
    memory<u8>(esi + 6) = u8(0);
at50F94A:
    eax = wordB4;
    if (eax == 0) goto at50F9C8;
    ecx = wordB8;
    wordE0 = ecx;
    wordE4 = 0xCEBBF8u;  // "change"
    wordE8 = eax;
    goto at50F9C0;
at50F95F:
    { const u32 left = eax, right = 5, result = u32(left - right); zero = result == 0; }
    wordA0 = 2;
    if (zero) goto at50F9B5;
    enter(c, entry - 0xDC, 0x419CC0u, 0x50F971u);  // SizedStoragePool_GetSingleton
    wordE0 = 1;
    wordE4 = 6;
    ecx = eax;
    enter(c, entry - 0xE4, 0xBD1120u, 0x50F97Cu);  // SizedStoragePool_AllocateBlock
    esi = eax;
    eax = wordB4;
    if (eax == ebx) goto at50F99D;
    ecx = wordB8;
    wordE0 = 1;
    ecx += 1;
    wordE4 = ecx;
    wordE8 = eax;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50F996u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50F99Du);  // SizedStoragePool_ReturnBlock
at50F99D:
    wordB4 = esi;
    wordB8 = 5;
    memory<u8>(esi + 5) = u8(0);
    ecx = wordB4;
    eax = wordB8;
at50F9B5:
    if (ecx == ebx) goto at50F9C8;
    wordE0 = eax;
    wordE4 = 0xCEBBF0u;  // "fixed"
    wordE8 = ecx;
at50F9C0:
    enter(c, entry - 0xE8, 0xBF7680u, 0x50F9C5u);  // _memcpy
at50F9C8:
    ecx = word2C;
    edx = entry - 0xC8;
    wordE0 = edx;
    enter(c, entry - 0xE0, 0x50E110u, 0x50F9D9u);
    eax = wordAC;
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at50F9F4;
    wordE0 = eax;
    enter(c, entry - 0xE0, 0xBF65ACu, 0x50F9F1u);  // _free
at50F9F4:
    ecx = wordB4;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    wordAC = ebx;
    wordA8 = ebx;
    wordA4 = ebx;
    if (zero) goto at50FA1F;
    eax = wordB8;
    wordE0 = 1;
    eax += 1;
    wordE4 = eax;
    wordE8 = ecx;
    enter(c, entry - 0xE8, 0x419CC0u, 0x50FA18u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1510u, 0x50FA1Fu);  // SizedStoragePool_ReturnBlock
at50FA1F:
    edi = wordCC;
    ebp = word20;
    edi += 1;
    goto at50F636;
at50FA32:
    ebx = word2C;
    esi = 0;
    ebp = 0;
    ecx = ecx;
at50FA40:
    edi = word60;
    if (edi == 0) goto at50FA79;
    ecx = word5C;
    ecx -= edi;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (esi >= eax) goto at50FA79;
    eax = edi + ebp;
    wordE0 = eax;
    ecx = ebx;
    enter(c, entry - 0xE0, 0x50E110u, 0x50FA71u);
    esi += 1;
    ebp += 0x2Cu;
    goto at50FA40;
at50FA79:
    esi = 0;
    edi = 0;
    ebp = wordDC;
    edi = edi;
at50FA80:
    ecx = word50;
    if (ecx == 0) goto at50FABB;
    edx = word4C;
    edx -= ecx;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (esi >= eax) goto at50FABB;
    ecx += edi;
    wordDC = ecx;
    ecx = ebx;
    enter(c, entry - 0xDC, 0x50E110u, 0x50FAB3u);
    esi += 1;
    edi += 0x2Cu;
    goto at50FA80;
at50FABB:
    eax = word60;
    edx = 0;
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at50FAFB;
    edx = word70;
    wordDC = edx;
    edx = word5C;
    ecx = entry - 0x64;
    wordE0 = ecx;
    ecx = eax;
    enter(c, entry - 0xE0, 0x5052B0u, 0x50FAE5u);  // TMPL_Rec2C_DestroyRange_005052b0
    edx = word60;
    wordDC = edx;
    enter(c, entry - 0xDC, 0xBF65ACu, 0x50FAEFu);  // _free
    ecx = word50;
    edx = 0;
at50FAFB:
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    word60 = edx;
    word5C = edx;
    word58 = edx;
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at50FB41;
    eax = word70;
    wordDC = eax;
    edx = entry - 0x54;
    wordE0 = edx;
    edx = word4C;
    enter(c, entry - 0xE0, 0x5052B0u, 0x50FB2Fu);  // TMPL_Rec2C_DestroyRange_005052b0
    eax = word50;
    wordDC = eax;
    enter(c, entry - 0xDC, 0xBF65ACu, 0x50FB3Cu);  // _free
    edx = 0;
at50FB41:
    ecx = word94;
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    word50 = edx;
    word4C = edx;
    word48 = edx;
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at50FB7F;
    eax = word98;
    wordDC = 1;
    eax += 1;
    wordE0 = eax;
    wordE4 = ecx;
    enter(c, entry - 0xE4, 0x419CC0u, 0x50FB76u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE4, 0xBD1510u, 0x50FB7Du);  // SizedStoragePool_ReturnBlock
    edx = 0;
at50FB7F:
    eax = word40;
    if (eax == edx) goto at50FB95;
    wordDC = eax;
    enter(c, entry - 0xDC, 0xBF65ACu, 0x50FB90u);  // _free
    edx = 0;
at50FB95:
    esi = word7C;
    { const u32 left = esi, right = edx, result = u32(left - right); zero = result == 0; }
    word40 = edx;
    word3C = edx;
    word38 = edx;
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at50FBF8;
    eax = word78;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    edi = eax;
    if (zero) goto at50FBED;
at50FBC4:
    ecx = memory<u32>(esi + 4);
    if (ecx == edx) goto at50FBE2;
    eax = memory<u32>(esi);
    wordDC = 1;
    eax += 1;
    wordE0 = eax;
    wordE4 = ecx;
    enter(c, entry - 0xE4, 0x419CC0u, 0x50FBD9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE4, 0xBD1510u, 0x50FBE0u);  // SizedStoragePool_ReturnBlock
    edx = 0;
at50FBE2:
    esi += 8;
    if (esi != edi) goto at50FBC4;
    esi = word7C;
at50FBED:
    wordDC = esi;
    enter(c, entry - 0xDC, 0xBF65ACu, 0x50FBF3u);  // _free
    edx = 0;
at50FBF8:
    eax = word8C;
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    edi = wordD8;
    esi = wordD4;
    word7C = edx;
    word78 = edx;
    word74 = edx;
    ebx = wordD0;
    if (zero) goto at50FC18;
    wordD0 = eax;
    enter(c, entry - 0xD0, 0xBF65ACu, 0x50FC15u);  // _free
at50FC18:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x50EF80, "auto_menu", "TacticalLibraryScreen_OpenEntryAsOrderOfBattle", enter_50EF80},
};
const bool installed = install(rows);
}  // namespace
}
