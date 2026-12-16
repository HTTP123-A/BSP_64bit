// xmission754470_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission754470_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xmission754470_lc5 {
namespace {
// 754470
// to be polished: plain form, because: plain form asked for
void enter_754470(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = game::exe::fn::eh::STL_inst_00754470;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    word38 = ebx;
    word3C = esi;
    word40 = edi;
    edi = arg4;
    esi = ecx;
    word14 = (entry - 0x40);
    word44 = edi;
    ecx = entry - 0x34;
    word18 = esi;
    enter(c, entry - 0x44, game::exe::fn::other::fn_A529D0, game::exe::fn::other::STL_inst_00754470 + 0x32);
    edi += 0xCu;
    word44 = edi;
    ecx = entry - 0x28;
    word8 = 0;
    enter(c, entry - 0x44, game::exe::fn::other::fn_A529D0, game::exe::fn::other::STL_inst_00754470 + 0x45);
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word8 = 1;
    if (!zero) goto at7544C7;
    edi = 0;
    goto at7544DD;
at7544C7:
    edx = memory<u32>(esi + 0xC);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
at7544DD:
    ebx = arg3;
    if (ebx == 0) goto at75474F;
    if (ecx != 0) goto at7544F0;
    eax = 0;
    goto at754506;
at7544F0:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at754506:
    edx = 0xAAAAAAAu;
    edx -= eax;
    if (edx >= ebx) goto at754516;
    enter(c, entry - 0x40, game::exe::fn::other::STL_xlen_throw_00754260, game::exe::fn::other::STL_inst_00754470 + 0xA6);  // STL_xlen_throw_00754260
at754516:
    if (ecx != 0) goto at75451E;
    eax = 0;
    goto at754534;
at75451E:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at754534:
    eax += ebx;
    if (edi >= eax) goto at754660;
    eax = edi;
    eax = eax >> 1;
    edx = 0xAAAAAAAu;
    edx -= eax;
    if (edx >= edi) goto at754551;
    edi = 0;
    goto at754553;
at754551:
    edi += eax;
at754553:
    if (ecx != 0) goto at75455B;
    eax = 0;
    goto at754571;
at75455B:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at754571:
    eax += ebx;
    if (edi >= eax) goto at754582;
    ecx = esi;
    enter(c, entry - 0x40, game::exe::fn::other::STL_Vector_Size_00750a70, game::exe::fn::other::STL_inst_00754470 + 0x10E);  // STL_Vector_Size_00750a70
    edi = eax;
    edi += ebx;
at754582:
    edx = 0;
    ecx = edi;
    enter(c, entry - 0x40, game::exe::fn::other::STL_allocator_allocate_00750f90, game::exe::fn::other::STL_inst_00754470 + 0x11B);  // STL_allocator_allocate_00750f90
    ecx = memory<u32>(esi + 4);
    part<u8>(word1C, 0) = u8(0);
    edx = word1C;
    word44 = edx;
    arg3 = eax;
    edx = arg3;
    word48 = edx;
    edx = arg2;
    word4C = esi;
    word50 = eax;
    arg4 = eax;
    part<u8>(word8, 0) = u8(2);
    enter(c, entry - 0x50, game::exe::fn::other::STL_inst_007522a0, game::exe::fn::other::STL_inst_00754470 + 0x13E);  // STL_inst_007522a0
    ecx = entry - 0x34;
    word44 = ecx;
    word48 = ebx;
    word4C = eax;
    ecx = esi;
    arg3 = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::STL_inst_00752ce0, game::exe::fn::other::STL_inst_00754470 + 0x14E);  // STL_inst_00752ce0
    edx = memory<u32>(esi + 8);
    part<u8>(word1C, 0) = u8(0);
    ecx = word1C;
    word44 = ecx;
    arg3 = eax;
    ecx = arg3;
    word48 = ecx;
    ecx = arg2;
    word4C = esi;
    word50 = eax;
    enter(c, entry - 0x50, game::exe::fn::other::STL_inst_007522a0, game::exe::fn::other::STL_inst_00754470 + 0x16A);  // STL_inst_007522a0
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word8 = 1;
    if (!zero) goto at7545EC;
    eax = 0;
    goto at754602;
at7545EC:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at754602:
    ebx += eax;
    if (ecx == 0) goto at754621;
    eax = arg3;
    edx = memory<u32>(esi + 8);
    word44 = eax;
    word48 = esi;
    enter(c, entry - 0x48, game::exe::fn::other::STL_inst_00752900, game::exe::fn::other::STL_inst_00754470 + 0x1A5);  // STL_inst_00752900
    eax = memory<u32>(esi + 4);
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::ship::deleteSlot, game::exe::fn::other::STL_inst_00754470 + 0x1AE);  // _free
at754621:
    eax = arg4;
    ecx = edi + edi * 2;
    edx = eax + ecx * 8;
    ecx = ebx + ebx * 2;
    memory<u32>(esi + 0xC) = edx;
    edx = eax + ecx * 8;
    memory<u32>(esi + 8) = edx;
    memory<u32>(esi + 4) = eax;
    goto at75474F;
at754660:
    ecx = memory<u32>(esi + 8);
    edi = arg2;
    edx = ecx;
    edx -= edi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    { const u32 left = eax, right = ebx, result = u32(left - right); carry = left < right; }
    arg4 = ecx;
    if (!carry) goto at754714;
    eax = ebx + ebx * 2;
    eax += eax;
    eax += eax;
    eax += eax;
    arg4 = eax;
    eax += edi;
    word44 = eax;
    word48 = ecx;
    word4C = edi;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::other::STL_inst_00752d20, game::exe::fn::other::STL_inst_00754470 + 0x22E);  // STL_inst_00752d20
    ecx = memory<u32>(esi + 8);
    edx = entry - 0x34;
    word44 = edx;
    edx = ecx;
    edx -= edi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ebx -= eax;
    word48 = ebx;
    word4C = ecx;
    ecx = esi;
    part<u8>(word8, 0) = u8(4);
    enter(c, entry - 0x4C, game::exe::fn::other::STL_inst_00752ce0, game::exe::fn::other::STL_inst_00754470 + 0x259);  // STL_inst_00752ce0
    eax = arg4;
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = entry - 0x34;
    word44 = ecx;
    esi -= eax;
    word48 = esi;
    word4C = edi;
    word8 = 1;
    enter(c, entry - 0x4C, game::exe::fn::other::STL_inst_00751a80, game::exe::fn::other::STL_inst_00754470 + 0x276);  // STL_inst_00751a80
    goto at75474F;
at754714:
    ebx = ebx + ebx * 2;
    ebx += ebx;
    word44 = ecx;
    ebx += ebx;
    eax = ecx;
    ebx += ebx;
    eax -= ebx;
    word48 = ecx;
    word4C = eax;
    ecx = esi;
    arg3 = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::STL_inst_00752d20, game::exe::fn::other::STL_inst_00754470 + 0x2BE);  // STL_inst_00752d20
    ecx = arg3;
    memory<u32>(esi + 8) = eax;
    eax = arg4;
    word44 = eax;
    word48 = ecx;
    word4C = edi;
    enter(c, entry - 0x4C, game::exe::fn::other::STL_inst_007528a0, game::exe::fn::other::STL_inst_00754470 + 0x2CF);  // STL_inst_007528a0
    edx = entry - 0x34;
    word50 = edx;
    ebx += edi;
    word54 = ebx;
    word58 = edi;
    enter(c, entry - 0x58, game::exe::fn::other::STL_inst_00751a80, game::exe::fn::other::STL_inst_00754470 + 0x2DC);  // STL_inst_00751a80
at75474F:
    ecx = entry - 0x28;
    word8 = 6;
    enter(c, entry - 0x40, game::exe::fn::other::fn_A53210, game::exe::fn::other::STL_inst_00754470 + 0x2EE);
    ecx = entry - 0x34;
    word8 = 0xFFFFFFFFu;
    enter(c, entry - 0x40, game::exe::fn::other::fn_A53210, game::exe::fn::other::STL_inst_00754470 + 0x2FD);
    ecx = word10;
    edi = word40;
    esi = word3C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word38;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::STL_inst_00754470), "lanec_mission", "STL_inst", enter_754470},
};
const bool installed = install(rows);
}  // namespace
}
