// xscene724ce0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene724ce0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene724ce0o {
namespace {
// 724CE0
// to be polished: plain form, because: plain form asked for
void enter_724CE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false, overflow = false, less = false;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C);
    word44 = ebx;
    word48 = ebp;
    word4C = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0x14);
    { const u32 result = u32(ecx); zero = result == 0; }
    word50 = edi;
    if (!zero) goto at724CF8;
    ebp = 0;
    word40 = ebp;
    goto at724D05;
at724CF8:
    eax = memory<u32>(esi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 1);
    word40 = eax;
    ebp = eax;
at724D05:
    ecx = ebp * 4;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax = edx + eax + 1;
    ecx = 0;
    memory<u32>(esi + 0x28) = eax;
    edx = 0xCu;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::memory::takeBytes, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x58);  // operator_new
    memory<u32>(esi + 0x20) = eax;
    eax = memory<u32>(esi + 0x28);
    ecx = 0;
    edx = 0xCu;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    word58 = ecx;
    enter(c, entry - 0x58, game::exe::fn::memory::takeBytes, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x74);  // operator_new
    ecx = 0;
    { const u32 left = memory<u32>(esi + 0x28), right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x24) = eax;
    if (less || zero) goto at724D8E;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A244); x1 = {}; x1.u[0] = bits; }
    eax = 0;
at724D73:
    edx = memory<u32>(esi + 0x20);
    memory<u32>(eax + edx) = x0.u[0];
    edx = memory<u32>(esi + 0x24);
    memory<u32>(eax + edx) = x1.u[0];
    ecx += 1;
    eax += 0xCu;
    if (s32(ecx) < s32(memory<u32>(esi + 0x28))) goto at724D73;
at724D8E:
    ecx = 0;
    eax = ebp + ebp;
    edx = 0x10u;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::memory::takeBytes, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0xC8);  // operator_new
    edi = 0;
    { const u32 result = u32(ebp); zero = result == 0; less = s32(result) < 0; }
    ebx = eax;
    word34 = ebx;
    word3C = edi;
    if (less || zero) goto at724FA2;
    ebx += 4;
    word38 = ebx;
    goto at724DD4;
at724DD0:
    edi = word3C;
at724DD4:
    ecx = memory<u32>(esi + 0x14);
    if (ecx == 0) goto at724DE6;
    eax = memory<u32>(esi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 1);
    if (edi < eax) goto at724DEB;
at724DE6:
    enter(c, entry - 0x50, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x10B);  // LIBCRT_unmatched_00bf6713
at724DEB:
    eax = memory<u32>(esi + 0x14);
    ebx = memory<u16>(eax + edi * 2);
    ecx = word38;
    memory<u32>(ecx + 8) = ebx;
    edi = memory<u32>(esi + 0xC);
    eax = memory<u32>(edi + 0x2C);
    edi += 0x28u;
    if (eax == 0) goto at724E1D;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at724E22;
at724E1D:
    enter(c, entry - 0x50, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x142);  // LIBCRT_unmatched_00bf6713
at724E22:
    eax = memory<u32>(edi + 4);
    edi = memory<u32>(esi + 0xC);
    edx = ebx + ebx * 2;
    ebx = u32(s32(s16(memory<u16>(eax + edx * 2))));
    edi += 0x18u;
    ebp = eax + edx * 2;
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at724E55;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at724E5A;
at724E55:
    enter(c, entry - 0x50, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x17A);  // LIBCRT_unmatched_00bf6713
at724E5A:
    edx = memory<u32>(edi + 4);
    edi = memory<u32>(esi + 0xC);
    ecx = ebx + ebx * 2;
    ebx = u32(s32(s16(memory<u16>(ebp + 2))));
    eax = edx + ecx * 4;
    edi += 0x18u;
    wordC = eax;
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at724E91;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at724E96;
at724E91:
    enter(c, entry - 0x50, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x1B6);  // LIBCRT_unmatched_00bf6713
at724E96:
    edx = memory<u32>(edi + 4);
    edi = memory<u32>(esi + 0xC);
    eax = memory<u32>(edi + 0x1C);
    ebp = u32(s32(s16(memory<u16>(ebp + 4))));
    edi += 0x18u;
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = ebx + ebx * 2;
    ebx = edx + ecx * 4;
    if (zero) goto at724EC9;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebp < eax) goto at724ECE;
at724EC9:
    enter(c, entry - 0x50, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x1EE);  // LIBCRT_unmatched_00bf6713
at724ECE:
    ecx = memory<u32>(edi + 4);
    eax = ebp + ebp * 2;
    eax = ecx + eax * 4;
    ecx = wordC;
    fpu.push(memory<float>(ecx));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebx));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 4));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 8));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 8));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], part<float>(word1C, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    part<float>(word30, 0) = float(fpu.pop());
    eax = word30;
    fpu.push(part<float>(word14, 0));
    edx = eax;
    part<float>(word2C, 0) = float(fpu.pop());
    ecx = word2C;
    fpu.push(part<float>(word10, 0));
    edx = edx >> 31;
    part<float>(word28, 0) = float(fpu.pop());
    edx = ~edx;
    edx += 1;
    edx |= 0x80000000u;
    edx ^= eax;
    eax = word38;
    memory<u32>(eax - 4) = edx;
    edx = ecx;
    edx = edx >> 31;
    edx = ~edx;
    edx += 1;
    edx |= 0x80000000u;
    edx ^= ecx;
    ecx = word28;
    memory<u32>(eax) = edx;
    edx = ecx;
    edx = edx >> 31;
    edx = ~edx;
    edx += 1;
    edx |= 0x80000000u;
    edx ^= ecx;
    ecx = word3C;
    ecx += 1;
    memory<u32>(eax + 4) = edx;
    eax += 0x10u;
    { const u32 left = ecx, right = word40, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word3C = ecx;
    word38 = eax;
    if (less) goto at724DD0;
    ebp = word40;
    ebx = word34;
at724FA2:
    word54 = ebp;
    eax = ebp;
    eax = eax << 4;
    word58 = 0;
    eax += ebx;
    word5C = 0;
    ecx = esi;
    memory<u32>(game::exe::var::data::sortItems) = ebx;
    memory<u32>(game::exe::var::data::sortScratch) = eax;
    enter(c, entry - 0x5C, game::exe::fn::models::BSP_GeomMeshPart_BuildTreeNode, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x2E0);  // GeomMeshPart_BuildTreeNode
    edi = 0;
    if (s32(ebp) <= 0) goto at724FFF;
    ebx += 0xCu;
at724FD0:
    ecx = memory<u32>(esi + 0x14);
    if (ecx == 0) goto at724FE2;
    eax = memory<u32>(esi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 1);
    if (edi < eax) goto at724FE7;
at724FE2:
    enter(c, entry - 0x50, game::exe::fn::crt::invalidParameter, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x307);  // LIBCRT_unmatched_00bf6713
at724FE7:
    setWord(edx, memory<u16>(ebx));
    ecx = memory<u32>(esi + 0x14);
    memory<u16>(ecx + edi * 2) = u16(u16(edx));
    edi += 1;
    ebx += 0x10u;
    if (s32(edi) < s32(ebp)) goto at724FD0;
    ebx = word34;
at724FFF:
    eax = 0;
    word54 = ebx;
    memory<u32>(game::exe::var::data::sortItems) = eax;
    memory<u32>(game::exe::var::data::sortScratch) = eax;
    enter(c, entry - 0x54, game::exe::fn::crt::free, game::exe::fn::models::BSP_GeomMeshPart_BuildTree + 0x331);  // _free_00bf6989
    edi = word50;
    esi = word4C;
    ebp = word48;
    ebx = word44;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::models::BSP_GeomMeshPart_BuildTree), "auto_scene", "GeomMeshPart_BuildTree", enter_724CE0},
};
const bool installed = install(rows);
}  // namespace
}
