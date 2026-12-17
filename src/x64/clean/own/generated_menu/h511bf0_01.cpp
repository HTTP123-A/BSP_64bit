// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h511bf0_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h511bf0 {
namespace {
// 511BF0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_511BF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word20 = ebx;
    ebx = arg1;
    word24 = esi;
    esi = ecx;
    eax = memory<u32>(esi + ebx * 4 + 0x138);
    arg1 = eax;
    fpu.push(part<s32>(arg1, 0));
    memory<u32>(esi + 0x434) = eax;
    eax |= 0xFFFFFFFFu;
    { const u32 left = memory<u32>(esi + 0x94), right = 5, result = u32(left - right); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEBE08));
    word28 = edi;
    memory<u32>(esi + 0x558) = eax;
    memory<u32>(esi + 0x55C) = eax;
    memory<float>(esi + 0x438) = float(fpu.pop());
    if (!zero) goto at511DFD;
    eax = memory<u32>(esi + 0x460);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = esi + 0x45C;
    if (zero) goto at511C78;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at511C7D;
at511C78:
    enter(c, entry - 0x28, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x8D);  // LIBCRT_unmatched_00bf6713
at511C7D:
    eax = memory<u32>(edi + 4);
    word2C = ebp;
    ebp = ebx;
    ebp = ebp * 0x2Cu;
    ecx = memory<u32>(eax + ebp + 0x1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    eax = eax + ebp + 0x18;
    if (zero) goto at511CC6;
    edx = memory<u32>(eax + 8);
    edx -= ecx;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (zero) goto at511CC6;
    eax = memory<u32>(esi + 0x434);
    if (eax == 0) goto at511CC6;
    eax += 0xFFFFFFFFu;
    word30 = eax;
    word34 = ebx;
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::menu::fn_4F9360, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0xC2);
    ecx = eax;
    ecx += 0x18u;
    enter(c, entry - 0x30, game::exe::fn::scene::fn_418140, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0xCC);
    eax = memory<u32>(eax);
    memory<u32>(esi + 0x134) = eax;
    goto at511CF8;
at511CC6:
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at511CE7;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at511CEC;
at511CE7:
    enter(c, entry - 0x2C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0xFC);  // LIBCRT_unmatched_00bf6713
at511CEC:
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ecx + ebp);
    memory<u32>(esi + 0x134) = edx;
at511CF8:
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowOrderOfBattlePage, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x10F);  // TacticalLibraryScreen_ShowOrderOfBattlePage
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at511D20;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at511D25;
at511D20:
    enter(c, entry - 0x2C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x135);  // LIBCRT_unmatched_00bf6713
at511D25:
    eax = memory<u32>(edi + 4);
    eax += ebp;
    word30 = game::exe::var::text::change;  // "change"
    ecx = eax + 0x10;
    enter(c, entry - 0x30, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x147);  // NativeString_EqualsCStringInsensitive
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ebp = word2C;
    if (zero) goto at511D7C;
    word2C = game::exe::var::text::FE_oob_changeable_help;  // "FE.oob_changeable_help"
    ecx = entry - 0x1C;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x15A);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::helpBar);
    eax = entry - 0x1C;
    word2C = eax;
    word4 = 0;
    enter(c, entry - 0x2C, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x172);  // MainMenuCommandBar_SetHelpLine
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at511DFD;
    eax = word1C;
    goto at511DD1;
at511D7C:
    word2C = game::exe::var::text::fixed;  // "fixed"
    word30 = ebx;
    ecx = edi;
    enter(c, entry - 0x30, game::exe::fn::menu::fn_4F9360, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x199);
    ecx = eax;
    ecx += 0x10u;
    enter(c, entry - 0x2C, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x1A3);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at511DE6;
    word2C = game::exe::var::text::FE_oob_fixed_help;  // "FE.oob_fixed_help"
    ecx = entry - 0x14;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x1B5);  // NativeString_Assign
    ecx = entry - 0x14;
    word2C = ecx;
    ecx = memory<u32>(game::exe::var::helpBar);
    word4 = 1;
    enter(c, entry - 0x2C, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x1CD);  // MainMenuCommandBar_SetHelpLine
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at511DFD;
    eax = word14;
at511DD1:
    word2C = 1;
    eax += 1;
    word30 = eax;
    word34 = ecx;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x1ED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x1F4);  // SizedStoragePool_ReturnBlock
    goto at511DFD;
at511DE6:
    word2C = ebx;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::menu::fn_4F9360, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x1FE);
    ecx = memory<u32>(game::exe::var::helpBar);
    eax += 0x10u;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x20D);  // MainMenuCommandBar_SetHelpLine
at511DFD:
    eax = memory<u32>(esi + 0x94);
    if (eax != 4) goto at511E10;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEBDD0));
    goto at511E12;
at511E10:
    fpu.push(0.0);
at511E12:
    { const u32 left = ebx, right = memory<u32>(esi + 0x3C0), result = u32(left - right); zero = result == 0; }
    part<float>(arg1, 0) = float(fpu.pop());
    if (zero) goto at511EAD;
    if (eax > 8) goto at511EAD;
    switch (eax) {
    case 0: goto at511E72;
    case 1: goto at511E82;
    case 2: goto at511E4A;
    case 3: goto at511E32;
    case 4: goto at511E42;
    case 5: goto at511E5A;
    case 6: goto at511E6A;
    case 7: goto at511EAD;
    case 8: goto at511E92;
    default: x32::trap(c, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x23B); return;
    }
at511E32:
    edx = esi + 0x444;
    word2C = edx;
    eax = esi + 0x3C4;
    word30 = eax;
    goto at511EA0;
at511E42:
    edx = esi + 0x404;
    goto at511E98;
at511E4A:
    eax = esi + 0x444;
    word2C = eax;
    ecx = esi + 0x3F4;
    word30 = ecx;
    goto at511EA0;
at511E5A:
    edx = esi + 0x444;
    word2C = edx;
    eax = esi + 0x3F4;
    word30 = eax;
    goto at511EA0;
at511E6A:
    edx = esi + 0x3F4;
    goto at511E98;
at511E72:
    eax = esi + 0x444;
    word2C = eax;
    ecx = esi + 0x3D4;
    word30 = ecx;
    goto at511EA0;
at511E82:
    edx = esi + 0x444;
    word2C = edx;
    eax = esi + 0x3E4;
    word30 = eax;
    goto at511EA0;
at511E92:
    edx = esi + 0x414;
at511E98:
    ecx = esi + 0x444;
    word2C = ecx;
    word30 = edx;
at511EA0:
    ecx = esi;
    memory<u32>(esi + 0x3C0) = ebx;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_TacticalLibraryScreen_ClearList, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x2BD);  // TacticalLibraryScreen_ClearList
at511EAD:
    ecx = esi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x2C4);  // TacticalLibraryScreen_RefreshEntryDetail
    edi = esi + 0xCC;
    word2C = 0;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::hud::BSP_GuiScroller_AttachContent, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x2D3);  // GuiScroller_AttachContent
    ecx = memory<u32>(esi + 0xA8);
    enter(c, entry - 0x28, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x2DE);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    ecx = memory<u32>(esi + 0x5AC);
    memory<double>(entry - 0x1C) = fpu.pop();
    enter(c, entry - 0x28, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x2F1);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    word2C = ecx;
    fpu[0] = fpu.sub(memory<double>(entry - 0x1C), fpu[0]);
    ecx = edi;
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid + 0x30B);  // GuiScroller_SetScrollRange
    ecx = wordC;
    edi = word28;
    esi = word24;
    ebx = word20;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid), "auto_menu", "TacticalLibraryScreen_SelectOrderOfBattleSide", enter_511BF0},
};
extern "C" const x32::Fn k3a_00511BF0 = enter_511BF0; extern "C" void k3_00511BF0(x32::Cpu& c) { k3a_00511BF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
