// xscriptbcf530_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptbcf530_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscriptbcf530_lc5 {
namespace {
// BCF530
// to be polished: plain form, because: plain form asked for
void enter_BCF530(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = ecx;
    ecx = memory<u32>(eax + 0x16B4);
    edx = 2;
    edx = edx << (ecx & 31);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    memory<u16>(eax + 0x16B0) = u16(memory<u16>(eax + 0x16B0) | u16(edx));
    { const u32 left = ecx, right = 0xDu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    esi = 1;
    if (less || zero) goto atBCF59D;
    ebx = memory<u8>(eax + 0x16B0);
    edx = memory<u32>(eax + 0x14);
    ecx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    memory<u32>(eax + 0x14) += esi;
    ebx = memory<u8>(eax + 0x16B1);
    ecx = memory<u32>(eax + 0x14);
    edx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    edx = memory<u32>(eax + 0x16B4);
    memory<u32>(eax + 0x14) += esi;
    setLow(ecx, 0x10u);
    setLow(ecx, u8(ecx) - u8(edx));
    edi = 2;
    setWord(edi, u16(edi) >> (ecx & 31));
    edx += u32(-13);
    memory<u32>(eax + 0x16B4) = edx;
    memory<u16>(eax + 0x16B0) = u16(u16(edi));
    goto atBCF5A6;
atBCF59D:
    ecx += 3;
    memory<u32>(eax + 0x16B4) = ecx;
atBCF5A6:
    ecx = memory<u32>(eax + 0x16B4);
    edx = 0;
    edx = edx << (ecx & 31);
    memory<u16>(eax + 0x16B0) = u16(memory<u16>(eax + 0x16B0) | u16(edx));
    if (s32(ecx) <= 9) goto atBCF603;
    ebx = memory<u8>(eax + 0x16B0);
    edx = memory<u32>(eax + 0x14);
    ecx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    memory<u32>(eax + 0x14) += esi;
    ebx = memory<u8>(eax + 0x16B1);
    ecx = memory<u32>(eax + 0x14);
    edx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    edx = memory<u32>(eax + 0x16B4);
    memory<u32>(eax + 0x14) += esi;
    setLow(ecx, 0x10u);
    setLow(ecx, u8(ecx) - u8(edx));
    edi = 0;
    setWord(edi, u16(edi) >> (ecx & 31));
    edx += u32(-9);
    memory<u32>(eax + 0x16B4) = edx;
    memory<u16>(eax + 0x16B0) = u16(u16(edi));
    goto atBCF60C;
atBCF603:
    ecx += 7;
    memory<u32>(eax + 0x16B4) = ecx;
atBCF60C:
    enter(c, entry - 0xC, game::exe::fn::other::bi_flush, game::exe::fn::script::tr_align + 0xE1);  // bi_flush
    ecx = memory<u32>(eax + 0x16B4);
    edx = memory<u32>(eax + 0x16AC);
    edx -= ecx;
    edx += 0xBu;
    if (s32(edx) >= 9) goto atBCF70D;
    edx = 2;
    edx = edx << (ecx & 31);
    memory<u16>(eax + 0x16B0) = u16(memory<u16>(eax + 0x16B0) | u16(edx));
    if (s32(ecx) <= 13) goto atBCF688;
    ebx = memory<u8>(eax + 0x16B0);
    edx = memory<u32>(eax + 0x14);
    ecx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    memory<u32>(eax + 0x14) += esi;
    ebx = memory<u8>(eax + 0x16B1);
    ecx = memory<u32>(eax + 0x14);
    edx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    edx = memory<u32>(eax + 0x16B4);
    memory<u32>(eax + 0x14) += esi;
    setLow(ecx, 0x10u);
    setLow(ecx, u8(ecx) - u8(edx));
    edi = 2;
    setWord(edi, u16(edi) >> (ecx & 31));
    edx += u32(-13);
    memory<u32>(eax + 0x16B4) = edx;
    memory<u16>(eax + 0x16B0) = u16(u16(edi));
    goto atBCF691;
atBCF688:
    ecx += 3;
    memory<u32>(eax + 0x16B4) = ecx;
atBCF691:
    ecx = memory<u32>(eax + 0x16B4);
    edx = 0;
    edx = edx << (ecx & 31);
    memory<u16>(eax + 0x16B0) = u16(memory<u16>(eax + 0x16B0) | u16(edx));
    if (s32(ecx) <= 9) goto atBCF6FF;
    ebx = memory<u8>(eax + 0x16B0);
    edx = memory<u32>(eax + 0x14);
    ecx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    memory<u32>(eax + 0x14) += esi;
    ebx = memory<u8>(eax + 0x16B1);
    ecx = memory<u32>(eax + 0x14);
    edx = memory<u32>(eax + 8);
    memory<u8>(ecx + edx) = u8(u8(ebx));
    edx = memory<u32>(eax + 0x16B4);
    memory<u32>(eax + 0x14) += esi;
    setLow(ecx, 0x10u);
    setLow(ecx, u8(ecx) - u8(edx));
    esi = 0;
    setWord(esi, u16(esi) >> (ecx & 31));
    edx += u32(-9);
    memory<u32>(eax + 0x16B4) = edx;
    memory<u16>(eax + 0x16B0) = u16(u16(esi));
    enter(c, entry - 0xC, game::exe::fn::other::bi_flush, game::exe::fn::script::tr_align + 0x1C1);  // bi_flush
    edi = wordC;
    esi = word8;
    memory<u32>(eax + 0x16AC) = 7;
    ebx = word4;
    c.esp = entry + 4; return;
atBCF6FF:
    ecx += 7;
    memory<u32>(eax + 0x16B4) = ecx;
    enter(c, entry - 0xC, game::exe::fn::other::bi_flush, game::exe::fn::script::tr_align + 0x1DD);  // bi_flush
atBCF70D:
    edi = wordC;
    esi = word8;
    memory<u32>(eax + 0x16AC) = 7;
    ebx = word4;
    c.esp = entry + 4; return;
}

// BE3BF0
// to be polished: plain form, because: plain form asked for
void enter_BE3BF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFC0u;
    esp -= 0x130u;
    eax = memory<u32>(game::exe::var::data::data_E15118);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7638); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    push(c, ebx);
    ebx = ecx;
    fpu.push(memory<float>(ebx + 8));
    ecx = memory<u32>(game::exe::var::data::data_109CF18);
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3D40), fpu[0]);
    push(c, ebp);
    push(c, esi);
    esi = memory<u32>(ebx + 0x18);
    push(c, edi);
    memory<float>(esp + 0x34) = float(fpu.pop());
    edi = memory<u32>(ebx + 0x1C);
    fpu.push(memory<float>(esp + 0x34));
    ebp = 1;
    memory<float>(esp + 0x30) = float(fpu.pop());
    ecx += eax;
    esi += 0x50u;
    edi += 0x50u;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    x0 = {};
    if (less || zero) goto atBE3E97;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D88));
    memory<u32>(esp + 0x34) = 0x28u;
    memory<u32>(esp + 0x3C) = game::exe::var::data::data_109D038;
atBE3C6C:
    memory<u32>(esp + 0x28) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    eax = 2;
atBE3C7D:
    fpu.push(memory<float>(esi));
    esi += 0x28u;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    edi += 0x28u;
    { const u32 left = eax, right = 1, result = u32(left - right); eax = result; zero = result == 0; }
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 0x24));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 0x20));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 0x1C));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 0x18));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 0x14));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 0x10));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 0xC));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 8));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi - 4));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 0x24));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 0x20));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 0x1C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 0x18));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 0x14));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 0x10));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 0xC));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 8));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi - 4));
    memory<float>(esp + 0x24) = float(fpu.pop());
    if (!zero) goto atBE3C7D;
    fpu.push(memory<float>(esp + 0x28));
    edx = memory<u32>(ebx + 0x20);
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(edx + ebp * 4) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.div(fpu[0], fpu[2]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry) goto atBE3E5E;
    { const u8 left = memory<u8>(ebx + 0x10), right = u8(eax), result = u8(left - right); zero = result == 0; }
    fpu[1] = fpu[0]; fpu.drop();
    fpu[0] = fpu.div(fpu[0], memory<float>(ebx + 4));
    memory<float>(esp + 0x38) = float(fpu.pop());
    if (zero) goto atBE3DAD;
    { const u32 bits = memory<u32>(esp + 0x24); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x2.u[0];
atBE3DAD:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x1.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    fpu.push(memory<float>(ebx + 8));
    eax = memory<u32>(ebx + 0x24);
    edx = memory<u32>(eax + ebp * 4);
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    esp -= 0x10u;
    eax = esp;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 8) = float(fpu.pop());
    memory<u32>(eax + 4) = x0.u[0];
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xD4);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::render::BSP_Profiler_DrawOverlay + 0x21B);
    eax = memory<u32>(esp + 0x3C);
    if (memory<u32>(eax + 0x14) < 0x10u) goto atBE3E17;
    eax = memory<u32>(eax);
atBE3E17:
    ecx = memory<u32>(ebx + 0x14);
    fpu.push(memory<float>(esp + 0x28));
    edx = memory<u32>(esp + 0x34);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    ecx = memory<u32>(ecx + edx + 0x24);
    push(c, ecx);
    esp -= 8;
    memory<double>(esp) = fpu.pop();
    push(c, eax);
    edx = esp + 0x50;
    push(c, game::exe::var::text::s_2f_ms_count_d);  // "%s %.2f ms count:%d"
    push(c, edx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::render::BSP_Profiler_DrawOverlay + 0x253);  // _sprintf
    esp += 0x18u;
    enter(c, esp, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, game::exe::fn::render::BSP_Profiler_DrawOverlay + 0x25B);  // DiagnosticSink_GetOrCreate
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D88));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    goto atBE3E60;
atBE3E5E:
     fpu.drop();
atBE3E60:
    fpu.push(memory<float>(esp + 0x30));
    eax = memory<u32>(game::exe::var::data::data_E15118);
    fpu.push(memory<float>(ebx + 8));
    ecx = memory<u32>(game::exe::var::data::data_109CF18);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D21298));
    memory<u32>(esp + 0x3C) += 0x1Cu;
    memory<u32>(esp + 0x34) += 0x28u;
    ebp += 1;
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    ecx += eax;
    { const u32 left = ebp, right = ecx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (less) goto atBE3C6C;
     fpu.drop();
atBE3E97:
    fpu.push(memory<float>(esp + 0x30));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7638); x2 = {}; x2.u[0] = bits; }
    fpu.push(1.0);
    setLow(eax, 0x1Fu);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<u8>(esp + 0x26) = u8(u8(eax));
    memory<u8>(esp + 0x25) = u8(u8(eax));
    memory<u8>(esp + 0x24) = u8(u8(eax));
    memory<u8>(esp + 0x27) = u8(0x70u);
    esi = memory<u32>(esp + 0x24);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<u32>(esp + 0x2C) = x2.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D10));
    memory<float>(esp + 0x38) = float(fpu.pop());
    goto atBE3EEB;
atBE3EE0:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    x0 = {};
atBE3EEB:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    fpu.push(memory<float>(esp + 0x38));
    edx = memory<u32>(ecx);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x1.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    push(c, esi);
    esp -= 0x10u;
    eax = esp;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D68690));
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 8) = float(fpu.pop());
    memory<u32>(eax + 4) = x0.u[0];
    eax = memory<u32>(edx + 0xD4);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::render::BSP_Profiler_DrawOverlay + 0x356);
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_D68688), fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atBE3EE0;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::tr_align), "lanec_script", "_tr_align", enter_BCF530},
    {s32(game::exe::fn::render::BSP_Profiler_DrawOverlay), "lanec_script", "Profiler_DrawOverlay", enter_BE3BF0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BCF530 = &::game::xscriptbcf530_lc5::enter_BCF530; extern "C" void k3_00BCF530(x32::Cpu& c) { k3a_00BCF530(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BE3BF0 = &::game::xscriptbcf530_lc5::enter_BE3BF0; extern "C" void k3_00BE3BF0(x32::Cpu& c) { k3a_00BE3BF0(c); }   // K3 direct target (batch 6: adapter of this module)
