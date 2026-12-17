// xmenu504c60b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu504c60b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu504c60b {
namespace {
// 504C60
// to be polished: plain form, because: plain form asked for
void enter_504C60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x448);
    { const u32 result = u32(eax); zero = result == 0; }
    word8 = edi;
    edi = memory<u32>(esi + 0x434);
    if (zero) goto at504C91;
    ecx = memory<u32>(esi + 0x44C);
    ecx -= eax;
    eax = 0x4BDA12F7u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at504C96;
at504C91:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry + 0x36);  // LIBCRT_unmatched_00bf6713
at504C96:
    eax = memory<u32>(esi + 0x448);
    edi = edi * 0x6Cu;
    ecx = memory<u32>(edi + eax + 0x48);
    memory<u32>(esi + 0x4B0) = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 8, game::exe::fn::other::fn_A9CA00, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry + 0x54);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x28);
    enter(c, entry - 8, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry + 0x5D);
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at504CC9;
    eax = game::exe::var::data::emptyText;
at504CC9:
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::other::fn_BF8417, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry + 0x6F);
    edi = eax;
    eax = memory<u32>(esi + 0x470);
    if (eax == 0) goto at504CFB;
    ecx = memory<u32>(esi + 0x474);
    ecx -= eax;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at504D00;
at504CFB:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry + 0xA0);  // LIBCRT_unmatched_00bf6713
at504D00:
    ecx = memory<u32>(esi + 0x4B0);
    wordC = ecx;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshUnlockRows, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry + 0xAE);  // TacticalLibraryScreen_RefreshUnlockRows
    edx = memory<u32>(esi + 0x4B0);
    edi = word8;
    memory<u32>(esi + 0x134) = edx;
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntry), "auto_menu", "TacticalLibraryScreen_ShowCurrentEntry", enter_504C60},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00504C60 = &::game::xmenu504c60b::enter_504C60; extern "C" void k3_00504C60(x32::Cpu& c) { k3a_00504C60(c); }   // K3 direct target (batch 6: adapter of this module)
