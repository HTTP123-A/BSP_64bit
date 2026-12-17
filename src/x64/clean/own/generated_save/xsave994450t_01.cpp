// xsave994450t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave994450t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsave994450t {
namespace {
// 994450
// to be polished: plain form, because: plain form asked for
void enter_994450(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60);
    word44 = ebx;
    word48 = esi;
    word4C = edi;
    ebx = 0;
    esi = ecx;
    word50 = 0x34u;
    eax = entry - 0x34;
    word54 = ebx;
    edi = esi + 0x838;
    word58 = eax;
    memory<u32>(esi + 0x840) = ebx;
    memory<u32>(edi) = ebx;
    memory<u32>(esi + 0x83C) = ebx;
    word3C = ebx;
    enter(c, entry - 0x58, game::exe::fn::other::memset, game::exe::fn::other::BSP_DownloadManager_ResetEnumeration + 0x2F);  // _memset
    ecx = entry - 0x40;
    word50 = ecx;
    edx = entry - 0x3C;
    word54 = edx;
    eax = entry - 0x38;
    word58 = eax;
    word5C = 0x40u;
    word38 = 1;
    word34 = 2;
    word30 = ebx;
    enter(c, entry - 0x5C, game::exe::fn::save::fn_A4D4AC, game::exe::fn::other::BSP_DownloadManager_ResetEnumeration + 0x5C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less || zero) goto at9944BC;
    eax &= 0xFFFFu;
    eax |= 0x80070000u;
    { const u32 left = eax, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
at9944BC:
    if (less) goto at9944F8;
    edx = word40;
    word50 = ebx;
    word54 = edi;
    word58 = 0x800u;
    ecx = esi + 0x38;
    word5C = ecx;
    word60 = edx;
    memory<u32>(edi) = ebx;
    enter(c, entry - 0x60, game::exe::fn::mission::fn_A4D3F8, game::exe::fn::other::BSP_DownloadManager_ResetEnumeration + 0x85);
    if (eax != 0x80070012u) goto at9944DE;
    memory<u32>(edi) = ebx;
at9944DE:
    eax = memory<u32>(esi + 0x83C);
    if (eax < memory<u32>(edi)) goto at9944EE;
    memory<u32>(esi + 0x83C) = ebx;
at9944EE:
    ecx = word40;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::network::fn_A4D4A6, game::exe::fn::other::BSP_DownloadManager_ResetEnumeration + 0xA8);
at9944F8:
    edi = word4C;
    esi = word48;
    ebx = word44;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DownloadManager_ResetEnumeration), "auto_save", "DownloadManager_ResetEnumeration", enter_994450},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00994450 = &::game::xsave994450t::enter_994450; extern "C" void k3_00994450(x32::Cpu& c) { k3a_00994450(c); }   // K3 direct target (batch 6: adapter of this module)
