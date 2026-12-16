// xmenua9e400o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua9e400o_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenua9e400o {
namespace {
// AC2090
// to be polished: plain form, because: plain form asked for
void enter_AC2090(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    wordC = edi;
    word10 = ebx;
    edi = ecx;
    enter(c, entry - 0x10, game::exe::fn::menu::writeWidget, game::exe::fn::hud::BSP_GuiLine_DescribeProperties + 0xF);  // GuiWidget_DescribeProperties
    eax = memory<u32>(edi + 0xF0);
    if (eax == 0) goto atAC214D;
    ecx = memory<u32>(edi + 0xF4);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (zero) goto atAC214D;
    eax = (entry - 0x14);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::Points;  // "Points"
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 4);
    ecx = ebx;
    enter(c, entry - 0x14, eax, game::exe::fn::hud::BSP_GuiLine_DescribeProperties + 0x49);
    esi = 0;
    goto atAC20E0;
atAC20E0:
    ecx = memory<u32>(edi + 0xF0);
    if (ecx == 0) goto atAC2144;
    eax = memory<u32>(edi + 0xF4);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi >= eax) goto atAC2144;
    if (ecx == 0) goto atAC210C;
    eax = memory<u32>(edi + 0xF4);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto atAC2111;
atAC210C:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiLine_DescribeProperties + 0x81);  // LIBCRT_unmatched_00bf6713
atAC2111:
    ecx = memory<u32>(edi + 0xF0);
    eax = (entry - 0x14);
    ecx = ecx + esi * 8;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 6;
    eax = (entry - 0x1C);
    esi += 1;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = esi;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0xC);
    ecx = ebx;
    enter(c, entry - 0x1C, eax, game::exe::fn::hud::BSP_GuiLine_DescribeProperties + 0xB2);
    goto atAC20E0;
atAC2144:
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 8);
    ecx = ebx;
    enter(c, entry - 0xC, eax, game::exe::fn::hud::BSP_GuiLine_DescribeProperties + 0xBD);
atAC214D:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_GuiLine_DescribeProperties), "auto_menu", "GuiLine_DescribeProperties", enter_AC2090},
};
const bool installed = install(rows);
}  // namespace
}
