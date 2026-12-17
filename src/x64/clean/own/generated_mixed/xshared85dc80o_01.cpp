// xshared85dc80o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared85dc80o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared85dc80o {
namespace {
// 85DC80
// to be polished: plain form, because: plain form asked for
void enter_85DC80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word14 = ebx;
    word18 = esi;
    esi = ecx;
    ebx = esi + 0x20;
    word1C = edi;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::math::makeSquare + 0x12);  // Vector3f_Length
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85DCAC;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    goto at85DCB7;
at85DCAC:
    x0 = {};
     fpu.drop();
    word10 = x0.u[0];
at85DCB7:
    fpu.push(memory<float>(ebx));
    edi = esi + 0x10;
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(ebx + 4) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(ebx + 8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 4));
    fpu.push(memory<float>(edi));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 8));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D0D0A0));
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at85DDFB;
     fpu.drop();
    edx = esi;
    fpu.push(memory<float>(ebx + 4));
    ecx = entry - 0xC;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 4));
    fpu.push(memory<float>(ebx));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 8));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC, 0));
    memory<float>(esi) = float(fpu.pop());
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.sub(fpu[0], part<float>(word8, 0));
    memory<float>(esi + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.sub(fpu[0], part<float>(word4, 0));
    memory<float>(esi + 8) = float(fpu.pop());
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::math::makeSquare + 0x107);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    word20 = ebx;
    memory<float>(esi) = float(fpu.pop());
    edx = esi;
    fpu.push(memory<float>(eax + 4));
    ecx = entry - 0xC;
    memory<float>(esi + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 8) = float(fpu.pop());
    enter(c, entry - 0x20, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::math::makeSquare + 0x123);  // Vector3f_Cross
    { const u32 bits = memory<u32>(eax); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x4 = {}; x4.u[0] = bits; }
    x1 = x0;
    x1.f[0] -= x2.f[0];
    x2 = x0;
    x2.f[0] -= x3.f[0];
    x0.f[0] -= x4.f[0];
    edx = edi;
    ecx = entry - 0xC;
    memory<u32>(edi) = x1.u[0];
    memory<u32>(edi + 4) = x2.u[0];
    memory<u32>(edi + 8) = x0.u[0];
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::math::makeSquare + 0x164);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(edi + 8) = float(fpu.pop());
    edi = word1C;
    esi = word18;
    ebx = word14;
    c.esp = entry + 4; return;
at85DDFB:
    { const double copy = fpu[0]; fpu.push(copy); }
    edx = edi;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx));
    ecx = entry - 0xC;
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC, 0));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.sub(fpu[0], part<float>(word8, 0));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    fpu[0] = fpu.sub(fpu[0], part<float>(word4, 0));
    memory<float>(edi + 8) = float(fpu.pop());
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::math::makeSquare + 0x1BA);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    word20 = ebx;
    memory<float>(edi) = float(fpu.pop());
    edx = edi;
    fpu.push(memory<float>(eax + 4));
    ecx = entry - 0xC;
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(edi + 8) = float(fpu.pop());
    enter(c, entry - 0x20, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::math::makeSquare + 0x1D6);  // Vector3f_Cross
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    edx = esi;
    ecx = entry - 0xC;
    memory<u32>(esi) = x0.u[0];
    memory<u32>(esi + 4) = x1.u[0];
    memory<u32>(esi + 8) = x2.u[0];
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::math::makeSquare + 0x1FD);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    memory<float>(esi) = float(fpu.pop());
    edi = word1C;
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 8) = float(fpu.pop());
    esi = word18;
    ebx = word14;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::math::makeSquare), "auto_mixed", "Matrix_OrthonormalizeBasisRows", enter_85DC80},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0085DC80 = &::game::xshared85dc80o::enter_85DC80; extern "C" void k3_0085DC80(x32::Cpu& c) { k3a_0085DC80(c); }   // K3 direct target (batch 6: adapter of this module)
