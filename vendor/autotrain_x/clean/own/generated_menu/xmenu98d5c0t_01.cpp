// xmenu98d5c0t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu98d5c0t_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu98d5c0t {
namespace {
// 98D5C0
// to be polished: plain form, because: plain form asked for
void enter_98D5C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word10 = esi;
    esi = edx;
    eax = entry - 0xC;
    word14 = eax;
    edx = entry - 8;
    word18 = edx;
    edx = 0xBu;
    wordC = 8;
    enter(c, entry - 0x18, 0x98D4E0u, 0x98D5E2u);  // HardwareRegistry_ReadValue
    ecx = word8;
    memory<u32>(esi) = ecx;
    esi = word10;
    c.esp = entry + 4; return;
}

// 994310
// to be polished: plain form, because: plain form asked for
void enter_994310(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCAD048u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word70 = ebx;
    word74 = ebp;
    ebx = ecx + 0x64;
    word78 = esi;
    esi = memory<u32>(ebx + 8);
    { const u32 left = memory<u32>(ebx + 4), right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    word7C = edi;
    word68 = ecx;
    if (carry || zero) goto at994340;
    enter(c, entry - 0x7C, 0xBF6713u, 0x994340u);  // LIBCRT_unmatched_00bf6713
at994340:
    edi = memory<u32>(ebx + 4);
    if (edi <= memory<u32>(ebx + 8)) goto at99434D;
    enter(c, entry - 0x7C, 0xBF6713u, 0x99434Du);  // LIBCRT_unmatched_00bf6713
at99434D:
    word80 = esi;
    word84 = ebx;
    word88 = edi;
    word8C = ebx;
    eax = entry - 0x64;
    word90 = eax;
    ecx = ebx;
    enter(c, entry - 0x90, 0x993B70u, 0x99435Du);
    eax = 0x18CCu;
    word6C = eax;
    ebx = 0;
    goto at994370;
at994370:
    ecx = memory<u32>(0xE188A8u);
    edi = memory<u32>(eax + ecx);
    if (edi == ebx) goto at99441F;
    if (memory<u8>(edi + 9) != u8(ebx)) goto at99441F;
    eax = memory<u32>(edi + 0x28);
    word80 = eax;
    ebp = edi + 0x58;
    esi = (entry - 0x88);
    eax = ebp;
    word64 = (entry - 0x88);
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    edx = eax + 1;
at9943A4:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at9943A4;
    eax -= edx;
    word8C = 1;
    word90 = eax;
    ecx = esi;
    enter(c, entry - 0x90, 0x41DD40u, 0x9943B9u);  // NativeString_Resize
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at9943D0;
    esi = memory<u32>(esi);
    esi += 1;
    word8C = esi;
    word90 = ebp;
    word94 = eax;
    enter(c, entry - 0x94, 0xBF7680u, 0x9943CDu);  // _memcpy
at9943D0:
    eax = memory<u32>(edi + 0x80);
    edi = memory<u32>(edi + 0x84);
    word8C = edi;
    word90 = eax;
    ecx = entry - 0x5C;
    enter(c, entry - 0x90, 0x993140u, 0x9943E7u);  // XLiveStatsField_Construct
    ecx = word68;
    word80 = eax;
    ecx += 0x64u;
    word4 = ebx;
    enter(c, entry - 0x80, 0x994240u, 0x9943F8u);
    eax = word50;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at99441F;
    ecx = word54;
    word80 = 1;
    ecx += 1;
    word84 = ecx;
    word88 = eax;
    enter(c, entry - 0x88, 0x419CC0u, 0x994418u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x88, 0xBD1510u, 0x99441Fu);  // SizedStoragePool_ReturnBlock
at99441F:
    eax = word6C;
    eax += 4;
    { const u32 left = eax, right = 0x18ECu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word6C = eax;
    if (less) goto at994370;
    edx = word68;
    ecx = wordC;
    edi = word7C;
    esi = word78;
    memory<u8>(edx + 0x74) = u8(u8(ebx));
    ebp = word74;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word70;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x98D5C0, "auto_menu", "HardwareRegistry_ReadQword", enter_98D5C0},
    {0x994310, "auto_menu", "XLiveStatsBlock_ResetValues", enter_994310},
};
const bool installed = install(rows);
}  // namespace
}
