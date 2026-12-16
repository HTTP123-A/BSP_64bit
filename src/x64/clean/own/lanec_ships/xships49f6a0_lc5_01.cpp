// xships49f6a0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships49f6a0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xships49f6a0_lc5 {
namespace {
// 49F6A0
// to be polished: plain form, because: plain form asked for
void enter_49F6A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word148 = memory<u32>(entry - 0x148), &word150 = memory<u32>(entry - 0x150), &word154 = memory<u32>(entry - 0x154), &word15C = memory<u32>(entry - 0x15C);
    u32 &word160 = memory<u32>(entry - 0x160), &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C);
    u32 &word170 = memory<u32>(entry - 0x170), &word174 = memory<u32>(entry - 0x174), &word178 = memory<u32>(entry - 0x178), &word17C = memory<u32>(entry - 0x17C);
    u32 &word180 = memory<u32>(entry - 0x180);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::STL_List_Sort_0049f6a0;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word160 = ebp;
    ebp = ecx;
    { const u32 left = memory<u32>(ebp + 8), right = 2, result = u32(left - right); carry = left < right; }
    word15C = ebp;
    if (carry) goto at49F8F1;
    word164 = ebx;
    word168 = esi;
    word16C = edi;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::other::fn_485410, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x38);
    ebx = 0;
    word154 = eax;
    word150 = ebx;
    word170 = game::exe::fn::other::thunk_STL_List_Tidy_00485430;
    word174 = game::exe::fn::shared::fn_48CE70;
    word178 = 0x1Au;
    word17C = 0xCu;
    eax = entry - 0x144;
    word180 = eax;
    word4 = ebx;
    enter(c, entry - 0x180, game::exe::fn::other::fn_BF7CD1, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x61);
    { const u32 left = memory<u32>(ebp + 8), right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at49F80D;
at49F712:
    eax = memory<u32>(ebp + 4);
    esi = memory<u32>(eax);
    if (esi != eax) goto at49F720;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x80);  // LIBCRT_unmatched_00bf6713
at49F720:
    ebp = memory<u32>(ebp + 4);
    ecx = word154;
    edi = memory<u32>(ebp);
    esi = memory<u32>(esi);
    ebp = memory<u32>(ecx);
    edx = entry - 0x158;
    if (edx == word15C) goto at49F749;
    word170 = 1;
    ecx = edx;
    enter(c, entry - 0x170, game::exe::fn::other::fn_490130, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0xA1);
    eax = word15C;
    memory<u32>(eax + 8) += 0xFFFFFFFFu;
at49F749:
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = esi;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = edi;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ebp + 4);
    memory<u32>(ebp + 4) = ecx;
    edx = memory<u32>(edi + 4);
    memory<u32>(esi + 4) = edx;
    memory<u32>(edi + 4) = eax;
    edi = 0;
    { const u32 result = u32(ebx); carry = false; zero = result == 0; }
    if (carry || zero) goto at49F7D2;
    esi = entry - 0x13C;
at49F774:
    if (memory<u32>(esi) == 0) goto at49F7B2;
    eax = arg1;
    word170 = eax;
    ecx = entry - 0x158;
    word174 = ecx;
    ecx = esi - 8;
    enter(c, entry - 0x174, game::exe::fn::other::STL_List_Sort_00499E70, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0xEE);  // STL_List_Sort_00499E70
    eax = memory<u32>(esi - 4);
    edx = word154;
    ecx = word150;
    memory<u32>(esi - 4) = edx;
    word154 = eax;
    eax = memory<u32>(esi);
    memory<u32>(esi) = ecx;
    edi += 1;
    esi += 0xCu;
    { const u32 left = edi, right = ebx, result = u32(left - right); carry = left < right; }
    word150 = eax;
    if (carry) goto at49F774;
at49F7B2:
    if (edi != 0x19u) goto at49F7D2;
    edx = arg1;
    word170 = edx;
    eax = entry - 0x158;
    word174 = eax;
    ecx = entry - 0x24;
    enter(c, entry - 0x174, game::exe::fn::other::STL_List_Sort_00499E70, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x130);  // STL_List_Sort_00499E70
    goto at49F7FD;
at49F7D2:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = word154;
    eax = edi + edi * 2;
    ecx = memory<u32>(entry + eax * 4 - 0x140);
    eax = entry + eax * 4 - 0x144;
    memory<u32>(eax + 4) = edx;
    edx = word150;
    word154 = ecx;
    ecx = memory<u32>(eax + 8);
    memory<u32>(eax + 8) = edx;
    word150 = ecx;
    if (!zero) goto at49F7FD;
    ebx += 1;
at49F7FD:
    eax = word15C;
    { const u32 left = memory<u32>(eax + 8), right = 0, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (!zero) goto at49F712;
at49F80D:
    if (ebx <= 1) goto at49F83B;
    esi = entry - 0x138;
    edi = ebx - 1;
at49F820:
    ecx = arg1;
    word170 = ecx;
    edx = esi - 0xC;
    word174 = edx;
    ecx = esi;
    enter(c, entry - 0x174, game::exe::fn::other::STL_List_Sort_00499E70, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x193);  // STL_List_Sort_00499E70
    esi += 0xCu;
    edi -= 1;
    if (edi != 0) goto at49F820;
at49F83B:
    eax = memory<u32>(ebp + 4);
    eax = memory<u32>(eax);
    ebx = ebx + ebx * 2;
    ebx = entry + ebx * 4 - 0x150;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word148 = eax;
    if (zero) goto at49F893;
    eax = memory<u32>(ebx + 8);
    { const u32 result = u32(eax); zero = result == 0; }
    word15C = eax;
    if (zero) goto at49F893;
    esi = memory<u32>(ebx + 4);
    edi = memory<u32>(esi);
    word170 = eax;
    ecx = ebp;
    enter(c, entry - 0x170, game::exe::fn::other::fn_490130, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x1C7);
    ecx = word15C;
    memory<u32>(ebx + 8) -= ecx;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = esi;
    ecx = memory<u32>(esi + 4);
    eax = word148;
    memory<u32>(ecx) = eax;
    ecx = memory<u32>(eax + 4);
    memory<u32>(ecx) = edi;
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = edx;
    eax = memory<u32>(edi + 4);
    memory<u32>(esi + 4) = eax;
    memory<u32>(edi + 4) = ecx;
at49F893:
    word170 = game::exe::fn::other::thunk_STL_List_Tidy_00485430;
    word174 = 0x1Au;
    word178 = 0xCu;
    ecx = entry - 0x144;
    word17C = ecx;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x17C, game::exe::fn::other::fn_BF7C6E, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x20E);
    ecx = word154;
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = word154;
    memory<u32>(ecx + 4) = ecx;
    ecx = word154;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    word150 = 0;
    if (zero) goto at49F8E5;
    ecx = ecx;
at49F8D0:
    esi = memory<u32>(eax);
    word170 = eax;
    enter(c, entry - 0x170, game::exe::fn::ship::deleteSlot, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x238);  // _free
    ecx = word154;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at49F8D0;
at49F8E5:
    word170 = ecx;
    enter(c, entry - 0x170, game::exe::fn::ship::deleteSlot, game::exe::fn::other::STL_List_Sort_0049f6a0 + 0x24B);  // _free
    edi = word16C;
    esi = word168;
    ebx = word164;
at49F8F1:
    ecx = wordC;
    ebp = word160;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::STL_List_Sort_0049f6a0), "lanec_ships", "STL_List_Sort", enter_49F6A0},
};
const bool installed = install(rows);
}  // namespace
}
