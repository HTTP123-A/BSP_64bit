// xships84acb0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships84acb0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships84acb0b {
namespace {
// 84ACB0
// to be polished: plain form, because: plain form asked for
void enter_84ACB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC941C8u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = ebx;
    word34 = ebp;
    word38 = esi;
    esi = ecx + 0x770;
    word3C = edi;
    edi = memory<u32>(esi + 4);
    if (edi <= memory<u32>(esi + 8)) goto at84ACDF;
    enter(c, entry - 0x3C, 0xBF6713u, 0x84ACDFu);  // LIBCRT_unmatched_00bf6713
at84ACDF:
    ebp = arg1;
at84ACE3:
    ebx = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebx) goto at84ACF0;
    enter(c, entry - 0x3C, 0xBF6713u, 0x84ACF0u);  // LIBCRT_unmatched_00bf6713
at84ACF0:
    if (esi == esi) goto at84ACF9;
    enter(c, entry - 0x3C, 0xBF6713u, 0x84ACF9u);  // LIBCRT_unmatched_00bf6713
at84ACF9:
    if (edi == ebx) goto at84AD3A;
    if (edi < memory<u32>(esi + 8)) goto at84AD07;
    enter(c, entry - 0x3C, 0xBF6713u, 0x84AD07u);  // LIBCRT_unmatched_00bf6713
at84AD07:
    eax = memory<u32>(edi + 4);
    if (memory<u32>(eax + 0x70) == ebp) goto at84AD1E;
    if (edi < memory<u32>(esi + 8)) goto at84AD19;
    enter(c, entry - 0x3C, 0xBF6713u, 0x84AD19u);  // LIBCRT_unmatched_00bf6713
at84AD19:
    edi += 0x20u;
    goto at84ACE3;
at84AD1E:
    ecx = arg2;
    memory<u32>(edi + 8) += ecx;
    edi = word3C;
    esi = word38;
    ebp = word34;
    ebx = word30;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
at84AD3A:
    edx = arg3;
    eax = arg2;
    word40 = edx;
    word44 = eax;
    setLow(edx, 1);
    ecx = ebp;
    enter(c, entry - 0x44, 0x964790u, 0x84AD4Du);  // VehicleClass_GetOrCreate
    word48 = eax;
    ecx = entry - 0x2C;
    enter(c, entry - 0x48, 0x8485F0u, 0x84AD57u);  // ShipyardStockRecord_Construct
    word40 = eax;
    ecx = esi;
    word4 = 0;
    enter(c, entry - 0x40, 0x8499A0u, 0x84AD67u);
    ecx = word1C;
    { const u32 result = u32(ecx); zero = result == 0; }
    word2C = 0xCF69A8u;
    if (zero) goto at84AD97;
    edx = arg2;
    word40 = edx;
    edx = word18;
    eax = entry - 0x20;
    word44 = eax;
    enter(c, entry - 0x44, 0x4CE520u, 0x84AD8Au);  // STL_StringRange_Destroy_1C
    ecx = word1C;
    word40 = ecx;
    enter(c, entry - 0x40, 0xBF65ACu, 0x84AD94u);  // _free
at84AD97:
    ecx = wordC;
    edi = word3C;
    esi = word38;
    ebp = word34;
    ebx = word30;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {0x84ACB0, "auto_ships", "Shipyard_AddStock", enter_84ACB0},
};
const bool installed = install(rows);
}  // namespace
}
