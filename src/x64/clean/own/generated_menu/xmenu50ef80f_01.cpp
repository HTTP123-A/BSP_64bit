// xmenu50ef80f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu50ef80f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    word8 = game::exe::fn::eh::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt;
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
    enter(c, entry - 0xD8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x95);  // LIBCRT_unmatched_00bf6713
at50F015:
    edi = memory<u32>(ebx + 4);
    if (edi <= memory<u32>(ebx + 8)) goto at50F022;
    enter(c, entry - 0xD8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA2);  // LIBCRT_unmatched_00bf6713
at50F022:
    wordDC = ebp;
    wordE0 = esi;
    wordE4 = ebx;
    wordE8 = edi;
    wordEC = ebx;
    eax = entry - 0x28;
    wordF0 = eax;
    ecx = ebx;
    enter(c, entry - 0xF0, game::exe::fn::menu::fn_50A110, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xB6);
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
    enter(c, entry - 0xEC, game::exe::fn::other::BSP_TacticalLibrary_ReadVehicleClassRow, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xEB);  // TacticalLibrary_ReadVehicleClassRow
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x1AB);  // LIBCRT_unmatched_00bf6713
at50F12B:
    ecx = memory<u32>(ebp + 0x160);
    eax = ecx + esi * 8;
    eax = memory<u32>(eax + 4);
    if (eax != edi) goto at50F140;
    eax = game::exe::var::data::emptyText;
at50F140:
    wordE0 = eax;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_BF8417, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x1C6);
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x1EE);  // LIBCRT_unmatched_00bf6713
at50F16E:
    edx = memory<u32>(ebp + 0x160);
    eax = edx + esi * 8;
    eax = memory<u32>(eax + 4);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    esi = eax;
    if (!zero) goto at50F185;
    esi = game::exe::var::data::emptyText;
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
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x229);  // NativeString_Resize
    eax = word68;
    if (eax == edi) goto at50F1C3;
    ecx = word6C;
    ecx += 1;
    wordE0 = ecx;
    wordE4 = esi;
    wordE8 = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x240);  // _memcpy
at50F1C3:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = entry - 0x6C;
    ecx += 0x650u;
    wordE0 = edx;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0xE0, game::exe::fn::profile::isUnlockSatisfied, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x261);  // Profile_IsUnlockSatisfied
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
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x286);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x28D);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x2DA);  // LIBCRT_unmatched_00bf6713
at50F25A:
    edx = memory<u32>(ebp + 0x180);
    eax = wordCC;
    esi = edx + eax * 8;
    ecx = entry - 0xB8;
    if (ecx == esi) goto at50F2B3;
    eax = memory<u32>(esi);
    wordE0 = 1;
    wordE4 = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x2F9);  // NativeString_Resize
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
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x318);  // NativeString_Resize
    eax = wordB4;
    if (eax == edi) goto at50F2B3;
    edx = wordB8;
    wordE0 = edx;
    wordE4 = game::exe::var::strings::empty;
    wordE8 = eax;
at50F2AB:
    enter(c, entry - 0xE8, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x330);  // _memcpy
at50F2B3:
    eax = entry - 0xC8;
    wordE0 = eax;
    ecx = entry - 0x54;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_50E110, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x344);
    goto at50F5E0;
at50F2C9:
    ecx = wordC8;
    edx = arg2;
    eax = arg1;
    wordE0 = ecx;
    ecx = word9C;
    wordE4 = edx;
    wordE8 = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_TacticalLibrary_OrderOfBattleContains, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x367);  // TacticalLibrary_OrderOfBattleContains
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x390);  // LIBCRT_unmatched_00bf6713
at50F310:
    esi = wordCC;
    eax = memory<u32>(ebp + 0x170);
    esi += esi;
    esi += esi;
    esi += esi;
    eax += esi;
    eax = memory<u32>(eax + 4);
    if (eax != edi) goto at50F32E;
    eax = game::exe::var::data::emptyText;
at50F32E:
    wordE0 = eax;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_BF8417, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x3B4);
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
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x3FA);  // NativeString_Resize
    edi = word30;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebx = word34;
    if (zero) goto at50F39E;
    edx = ebx + 1;
    wordE0 = edx;
    wordE4 = game::exe::var::text::reached;  // "_reached"
    wordE8 = edi;
    enter(c, entry - 0xE8, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x41B);  // _memcpy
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x446);  // LIBCRT_unmatched_00bf6713
at50F3C6:
    ecx = memory<u32>(ebp + 0x180);
    eax = entry - 0x34;
    wordE0 = eax;
    edx = entry - 0x28;
    ecx += esi;
    wordE4 = edx;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x463);  // NativeString_Concat
    esi = eax;
    eax = entry - 0xB8;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at50F41E;
    eax = memory<u32>(esi);
    wordE0 = 1;
    wordE4 = eax;
    ecx = entry - 0xB8;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x483);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at50F41E;
    ecx = wordB8;
    edx = memory<u32>(esi + 4);
    eax = wordB4;
    wordE0 = ecx;
    wordE4 = edx;
    wordE8 = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x49B);  // _memcpy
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
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x4C4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x4CB);  // SizedStoragePool_ReturnBlock
at50F44B:
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at50F492;
    wordE0 = 1;
    eax = ebx + 1;
    wordE4 = eax;
    wordE8 = edi;
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x4E3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x4EA);  // SizedStoragePool_ReturnBlock
    goto at50F492;
at50F46C:
    wordE0 = edi;
    wordE4 = edi;
    ecx = entry - 0xB8;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x4F7);  // NativeString_Resize
    eax = wordB4;
    if (eax == edi) goto at50F492;
    ecx = wordB8;
    wordE0 = ecx;
    wordE4 = game::exe::var::strings::empty;
    wordE8 = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x50F);  // _memcpy
at50F492:
    eax = wordC8;
    ecx = word9C;
    edx = entry - 0x98;
    wordE0 = edx;
    wordE4 = eax;
    enter(c, entry - 0xE4, game::exe::fn::script::BSP_VehicleClassLua_GetType, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x525);  // VehicleClassLua_GetType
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
    enter(c, entry - 0xE4, game::exe::fn::other::stricmp, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x588);  // __stricmp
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x5B8);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x5E5);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x608);  // LIBCRT_unmatched_00bf6713
at50F588:
    eax = word8C;
    ecx = memory<u32>(eax + esi * 4);
    wordE0 = ecx;
    ecx = word9C;
    enter(c, entry - 0xE0, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x619);  // TacticalLibrary_FindEntryById
    if (eax == 0) goto at50F5C8;
    ecx = word8C;
    if (ecx == 0) goto at50F5B2;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at50F5BB;
at50F5B2:
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x637);  // LIBCRT_unmatched_00bf6713
    ecx = word8C;
at50F5BB:
    edx = ecx + esi * 4;
    wordE0 = edx;
    ecx = entry - 0xB0;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_442190, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x648);
at50F5C8:
    esi += 1;
    goto at50F4C0;
at50F5D0:
    eax = entry - 0xC8;
    wordE0 = eax;
    ecx = entry - 0x64;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_50E110, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x65E);
    edi = 0;
at50F5E0:
    eax = wordAC;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at50F5F9;
    wordE0 = eax;
    enter(c, entry - 0xE0, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x676);  // _free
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
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x69D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x6A4);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x718);  // LIBCRT_unmatched_00bf6713
at50F698:
    eax = memory<u32>(ebp + 0x130);
    esi = edi * 8;
    eax += esi;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at50F6B3;
    eax = game::exe::var::data::emptyText;
at50F6B3:
    wordE0 = eax;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_BF8417, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x739);
    ecx = arg2;
    edx = arg1;
    wordE0 = eax;
    wordE4 = ecx;
    ecx = word9C;
    wordE8 = edx;
    wordC8 = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_TacticalLibrary_OrderOfBattleContains, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x75A);  // TacticalLibrary_OrderOfBattleContains
    ecx = memory<u32>(ebp + 0x140);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(wordBC, 0) = u8(u8(eax));
    if (zero) goto at50F6F7;
    eax = memory<u32>(ebp + 0x144);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at50F6FC;
at50F6F7:
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x77C);  // LIBCRT_unmatched_00bf6713
at50F6FC:
    eax = memory<u32>(ebp + 0x140);
    eax += esi;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at50F710;
    eax = game::exe::var::data::emptyText;
at50F710:
    wordE0 = eax;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_BF8417, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x796);
    ecx = wordB4;
    wordC0 = eax;
    eax = wordB8;
    if (eax == ebx) goto at50F74E;
    if (ecx == ebx) goto at50F740;
    wordE0 = 1;
    eax += 1;
    wordE4 = eax;
    wordE8 = ecx;
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x7B9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x7C0);  // SizedStoragePool_ReturnBlock
at50F740:
    ecx = 0;
    eax = 0;
    wordB4 = ecx;
    wordB8 = eax;
    goto at50F769;
at50F74E:
    if (ecx == ebx) goto at50F769;
    wordE0 = ebx;
    wordE4 = game::exe::var::strings::empty;
    wordE8 = ecx;
    enter(c, entry - 0xE8, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x7DE);  // _memcpy
    ecx = wordB4;
    eax = wordB8;
at50F769:
    if (part<u8>(wordBC, 0) == 0) goto at50F95F;
    ecx = wordC8;
    eax = entry - 0x98;
    wordE0 = eax;
    wordE4 = ecx;
    ecx = word9C;
    enter(c, entry - 0xE4, game::exe::fn::script::BSP_VehicleClassLua_GetType, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x807);  // VehicleClassLua_GetType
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
    enter(c, entry - 0xE4, game::exe::fn::other::stricmp, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x85C);  // __stricmp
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x88C);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x8BD);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x8E4);  // LIBCRT_unmatched_00bf6713
at50F864:
    ecx = word8C;
    edx = memory<u32>(ecx + ebx * 4);
    ecx = word9C;
    wordE0 = edx;
    enter(c, entry - 0xE0, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x8F5);  // TacticalLibrary_FindEntryById
    if (eax == 0) goto at50F8F2;
    ecx = word8C;
    if (ecx == 0) goto at50F88E;
    eax = word88;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at50F897;
at50F88E:
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x913);  // LIBCRT_unmatched_00bf6713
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
    enter(c, entry - 0xDC, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x958);  // LIBCRT_unmatched_00bf6713
at50F8D8:
    wordE0 = esi;
    eax = entry - 0xB0;
    wordE4 = ebp;
    wordE8 = eax;
    edx = entry - 0x28;
    wordEC = edx;
    ecx = eax;
    enter(c, entry - 0xEC, game::exe::fn::other::fn_441F30, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x96E);
    ebp = word98;
at50F8F2:
    ebx += 1;
    goto at50F790;
at50F8FA:
    edi = 6;
    { const u32 left = wordB8, right = edi, result = u32(left - right); zero = result == 0; }
    wordA0 = 3;
    if (zero) goto at50F94A;
    enter(c, entry - 0xDC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x992);  // SizedStoragePool_GetSingleton
    wordE0 = 1;
    wordE4 = 7;
    ecx = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x99D);  // SizedStoragePool_AllocateBlock
    esi = eax;
    eax = wordB4;
    if (eax == 0) goto at50F93E;
    ecx = wordB8;
    wordE0 = 1;
    ecx += 1;
    wordE4 = ecx;
    wordE8 = eax;
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x9B7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x9BE);  // SizedStoragePool_ReturnBlock
at50F93E:
    wordB4 = esi;
    wordB8 = edi;
    memory<u8>(esi + 6) = u8(0);
at50F94A:
    eax = wordB4;
    if (eax == 0) goto at50F9C8;
    ecx = wordB8;
    wordE0 = ecx;
    wordE4 = game::exe::var::text::change;  // "change"
    wordE8 = eax;
    goto at50F9C0;
at50F95F:
    { const u32 left = eax, right = 5, result = u32(left - right); zero = result == 0; }
    wordA0 = 2;
    if (zero) goto at50F9B5;
    enter(c, entry - 0xDC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x9F1);  // SizedStoragePool_GetSingleton
    wordE0 = 1;
    wordE4 = 6;
    ecx = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0x9FC);  // SizedStoragePool_AllocateBlock
    esi = eax;
    eax = wordB4;
    if (eax == ebx) goto at50F99D;
    ecx = wordB8;
    wordE0 = 1;
    ecx += 1;
    wordE4 = ecx;
    wordE8 = eax;
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA16);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA1D);  // SizedStoragePool_ReturnBlock
at50F99D:
    wordB4 = esi;
    wordB8 = 5;
    memory<u8>(esi + 5) = u8(0);
    ecx = wordB4;
    eax = wordB8;
at50F9B5:
    if (ecx == ebx) goto at50F9C8;
    wordE0 = eax;
    wordE4 = game::exe::var::text::fixed;  // "fixed"
    wordE8 = ecx;
at50F9C0:
    enter(c, entry - 0xE8, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA45);  // _memcpy
at50F9C8:
    ecx = word2C;
    edx = entry - 0xC8;
    wordE0 = edx;
    enter(c, entry - 0xE0, game::exe::fn::other::fn_50E110, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA59);
    eax = wordAC;
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at50F9F4;
    wordE0 = eax;
    enter(c, entry - 0xE0, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA71);  // _free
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
    enter(c, entry - 0xE8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA98);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xA9F);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0xE0, game::exe::fn::other::fn_50E110, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xAF1);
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
    enter(c, entry - 0xDC, game::exe::fn::other::fn_50E110, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xB33);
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
    enter(c, entry - 0xE0, game::exe::fn::other::TMPL_Rec2C_DestroyRange_005052b0, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xB65);  // TMPL_Rec2C_DestroyRange_005052b0
    edx = word60;
    wordDC = edx;
    enter(c, entry - 0xDC, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xB6F);  // _free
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
    enter(c, entry - 0xE0, game::exe::fn::other::TMPL_Rec2C_DestroyRange_005052b0, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xBAF);  // TMPL_Rec2C_DestroyRange_005052b0
    eax = word50;
    wordDC = eax;
    enter(c, entry - 0xDC, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xBBC);  // _free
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
    enter(c, entry - 0xE4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xBF6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xBFD);  // SizedStoragePool_ReturnBlock
    edx = 0;
at50FB7F:
    eax = word40;
    if (eax == edx) goto at50FB95;
    wordDC = eax;
    enter(c, entry - 0xDC, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xC10);  // _free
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
    enter(c, entry - 0xE4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xC59);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xC60);  // SizedStoragePool_ReturnBlock
    edx = 0;
at50FBE2:
    esi += 8;
    if (esi != edi) goto at50FBC4;
    esi = word7C;
at50FBED:
    wordDC = esi;
    enter(c, entry - 0xDC, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xC73);  // _free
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
    enter(c, entry - 0xD0, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt + 0xC95);  // _free
at50FC18:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_OpenEntryAsOrderOfBatt), "auto_menu", "TacticalLibraryScreen_OpenEntryAsOrderOfBattle", enter_50EF80},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0050EF80 = &::game::xmenu50ef80f::enter_50EF80; extern "C" void k3_0050EF80(x32::Cpu& c) { k3a_0050EF80(c); }   // K3 direct target (batch 6: adapter of this module)
