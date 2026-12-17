// xshared48f4e0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared48f4e0_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared48f4e0_lc5 {
namespace {
// 4932E0
// to be polished: plain form, because: plain form asked for
void enter_4932E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = game::exe::fn::eh::STL_Vector_InsertN_Pod18_004932E0;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    eax = arg4;
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word2C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word28 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    word30 = ebx;
    word24 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
    word34 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word20 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x10); x0 = {}; x0.u[0] = bits; }
    word38 = edi;
    word1C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x14); x0 = {}; x0.u[0] = bits; }
    word14 = (entry - 0x38);
    word18 = x0.u[0];
    if (!zero) goto at49334C;
    ebx = 0;
    goto at493362;
at49334C:
    edx = memory<u32>(esi + 0xC);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    ebx = edx;
    ebx = ebx >> 31;
    ebx += edx;
at493362:
    edi = arg3;
    if (edi == 0) goto at493598;
    if (ecx != 0) goto at493375;
    eax = 0;
    goto at49338B;
at493375:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at49338B:
    edx = 0xAAAAAAAu;
    edx -= eax;
    if (edx >= edi) goto at49339B;
    enter(c, entry - 0x38, game::exe::fn::scene::fn_4902B0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0xBB);
at49339B:
    if (ecx != 0) goto at4933A3;
    eax = 0;
    goto at4933B9;
at4933A3:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at4933B9:
    eax += edi;
    if (ebx >= eax) goto at4934C9;
    eax = ebx;
    eax = eax >> 1;
    edx = 0xAAAAAAAu;
    edx -= eax;
    if (edx >= ebx) goto at4933D6;
    ebx = 0;
    goto at4933D8;
at4933D6:
    ebx += eax;
at4933D8:
    if (ecx != 0) goto at4933E0;
    eax = 0;
    goto at4933F6;
at4933E0:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at4933F6:
    eax += edi;
    if (ebx >= eax) goto at493407;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::other::STL_Vector_Size_0047c4d0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x123);  // STL_Vector_Size_0047c4d0
    ebx = eax;
    ebx += edi;
at493407:
    edx = 0;
    ecx = ebx;
    enter(c, entry - 0x38, game::exe::fn::scene::fn_47EA00, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x130);
    ecx = memory<u32>(esi + 4);
    part<u8>(arg3, 0) = u8(0);
    edx = arg3;
    word3C = edx;
    arg4 = eax;
    edx = arg4;
    word40 = edx;
    edx = arg2;
    word44 = esi;
    word48 = eax;
    word8 = 0;
    enter(c, entry - 0x48, game::exe::fn::app::STL_Pod18Range_UninitializedCopy_004841a0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x153);  // STL_Pod18Range_UninitializedCopy_004841a0
    ecx = entry - 0x2C;
    word3C = ecx;
    word40 = edi;
    word44 = eax;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::other::STL_inst_0048d2f0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x160);  // STL_inst_0048d2f0
    edx = memory<u32>(esi + 8);
    part<u8>(arg3, 0) = u8(0);
    ecx = arg3;
    word3C = ecx;
    ecx = arg4;
    word40 = ecx;
    ecx = arg2;
    word44 = esi;
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::app::STL_Pod18Range_UninitializedCopy_004841a0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x179);  // STL_Pod18Range_UninitializedCopy_004841a0
    ecx = memory<u32>(esi + 4);
    if (ecx != 0) goto at493464;
    eax = 0;
    goto at49347A;
at493464:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at49347A:
    edi += eax;
    if (ecx == 0) goto at493489;
    word3C = ecx;
    enter(c, entry - 0x3C, game::exe::fn::ship::deleteSlot, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x1A6);  // _free
at493489:
    eax = arg4;
    edx = ebx + ebx * 2;
    ecx = eax + edx * 8;
    edx = edi + edi * 2;
    memory<u32>(esi + 0xC) = ecx;
    ecx = eax + edx * 8;
    memory<u32>(esi + 8) = ecx;
    memory<u32>(esi + 4) = eax;
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word38;
    esi = word34;
    ebx = word30;
    ebp = word4;
    c.esp = entry + 0x14; return;
at4934C9:
    ecx = memory<u32>(esi + 8);
    ebx = arg2;
    edx = ecx;
    edx -= ebx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    { const u32 left = eax, right = edi, result = u32(left - right); carry = left < right; }
    arg4 = ecx;
    if (!carry) goto at49355D;
    eax = edi + edi * 2;
    eax += eax;
    eax += eax;
    eax += eax;
    arg4 = eax;
    eax += ebx;
    word3C = eax;
    word40 = ecx;
    word44 = ebx;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::other::fn_48E670, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x223);
    ecx = memory<u32>(esi + 8);
    edx = entry - 0x2C;
    word3C = edx;
    edx = ecx;
    edx -= ebx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edi -= eax;
    word40 = edi;
    word44 = ecx;
    ecx = esi;
    word8 = 2;
    enter(c, entry - 0x44, game::exe::fn::other::STL_inst_0048d2f0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x251);  // STL_inst_0048d2f0
    eax = arg4;
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = entry - 0x2C;
    word3C = ecx;
    esi -= eax;
    word40 = esi;
    word44 = ebx;
    enter(c, entry - 0x44, game::exe::fn::scene::fn_47F6E0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x267);
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word38;
    esi = word34;
    ebx = word30;
    ebp = word4;
    c.esp = entry + 0x14; return;
at49355D:
    edi = edi + edi * 2;
    edi += edi;
    word3C = ecx;
    edi += edi;
    eax = ecx;
    edi += edi;
    eax -= edi;
    word40 = ecx;
    word44 = eax;
    ecx = esi;
    arg3 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::fn_48E670, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x297);
    edx = arg4;
    memory<u32>(esi + 8) = eax;
    eax = arg3;
    word3C = edx;
    word40 = eax;
    word44 = ebx;
    enter(c, entry - 0x44, game::exe::fn::other::fn_489460, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x2A8);
    ecx = entry - 0x2C;
    word48 = ecx;
    edi += ebx;
    word4C = edi;
    word50 = ebx;
    enter(c, entry - 0x50, game::exe::fn::scene::fn_47F6E0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0 + 0x2B5);
at493598:
    ecx = word10;
    edi = word38;
    esi = word34;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word30;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

// 49DF50
// to be polished: plain form, because: plain form asked for
void enter_49DF50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word28 = memory<u32>(entry - 0x28), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word10 = ebx;
    word14 = esi;
    esi = ecx;
    eax = memory<u32>(esi);
    word18 = edi;
    edi = arg1;
    { const u32 left = edi, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (carry || zero) goto at49DF85;
    ecx = arg2;
    word1C = ecx;
    edi -= eax;
    word20 = edi;
    word30 = (entry - 0x2C);
    ecx = esi;
    enter(c, entry - 0x30, game::exe::fn::other::STL_CheckedBitVector_End_0048F290, game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50 + 0x25);  // STL_CheckedBitVector_End_0048F290
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::shared::fn_49CC50, game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50 + 0x2C);
    edi = word18;
    esi = word14;
    ebx = word10;
    c.esp = entry + 0xC; return;
at49DF85:
    if (!carry) goto at49DFCB;
    ebx = memory<u32>(esi + 8);
    if (ebx <= memory<u32>(esi + 0xC)) goto at49DF94;
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50 + 0x44);  // LIBCRT_unmatched_00bf6713
at49DF94:
    word28 = (entry - 0x24);
    ecx = esi;
    word8 = ebx;
    word4 = 0;
    wordC = esi;
    enter(c, entry - 0x28, game::exe::fn::other::STL_CheckedBitVector_End_0048F290, game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50 + 0x5F);  // STL_CheckedBitVector_End_0048F290
    edx = (entry - 0x30);
    word34 = edi;
    word38 = edx;
    ecx = entry - 0xC;
    enter(c, entry - 0x38, game::exe::fn::other::STL_CheckedBitIterator_CopyAdvance_0048F2E0, game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50 + 0x6F);  // STL_CheckedBitIterator_CopyAdvance_0048F2E0
    eax = entry - 0xC;
    word34 = eax;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::other::STL_BitVector_Erase_00499700, game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50 + 0x7B);  // STL_BitVector_Erase_00499700
at49DFCB:
    edi = word18;
    esi = word14;
    ebx = word10;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0), "lanec_scene", "STL_Vector_InsertN_Pod18", enter_4932E0},
    {s32(game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50), "lanec_scene", "STL_CheckedBitVector_Resize", enter_49DF50},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004932E0 = &::game::xshared48f4e0_lc5::enter_4932E0; extern "C" void k3_004932E0(x32::Cpu& c) { k3a_004932E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0049DF50 = &::game::xshared48f4e0_lc5::enter_49DF50; extern "C" void k3_0049DF50(x32::Cpu& c) { k3a_0049DF50(c); }   // K3 direct target (batch 6: adapter of this module)
