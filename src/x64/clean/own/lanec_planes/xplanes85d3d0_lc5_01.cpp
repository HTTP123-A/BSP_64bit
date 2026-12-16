// xplanes85d3d0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes85d3d0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes85d3d0_lc5 {
namespace {
// 85D3D0
// to be polished: plain form, because: plain form asked for
void enter_85D3D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word1C = esi;
    word20 = edi;
    edi = ecx;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowX + 0xC);  // Vector3f_Length
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word18, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85D3F6;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word18, 0) = float(fpu.pop());
    goto at85D401;
at85D3F6:
    x0 = {};
     fpu.drop();
    word18 = x0.u[0];
at85D401:
    fpu.push(memory<float>(edi));
    esi = edi + 0x10;
    fpu.push(part<float>(word18, 0));
    ecx = esi;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 4));
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(edi + 8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 4));
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esi + 8));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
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
    enter(c, entry - 0x20, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowX + 0xE5);  // Vector3f_Length
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85D4CF;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word18, 0) = float(fpu.pop());
    goto at85D4DA;
at85D4CF:
    x0 = {};
     fpu.drop();
    word18 = x0.u[0];
at85D4DA:
    fpu.push(memory<float>(esi));
    word24 = esi;
    fpu.push(part<float>(word18, 0));
    edx = edi;
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = entry - 0xC;
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(esi) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(esi + 4) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(esi + 8) = float(fpu.pop());
    enter(c, entry - 0x24, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowX + 0x14A);  // Vector3f_Cross
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    esi = edi + 0x20;
    ecx = esi;
    memory<u32>(esi) = x0.u[0];
    memory<u32>(esi + 4) = x1.u[0];
    memory<u32>(esi + 8) = x2.u[0];
    enter(c, entry - 0x20, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowX + 0x170);  // Vector3f_Length
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85D55A;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word18, 0) = float(fpu.pop());
    goto at85D565;
at85D55A:
    x0 = {};
     fpu.drop();
    word18 = x0.u[0];
at85D565:
    fpu.push(memory<float>(esi));
    edi = word20;
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(esi) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(esi + 4) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(esi + 8) = float(fpu.pop());
    esi = word1C;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowX), "lanec_planes", "Matrix_OrthonormalizeFromRowX", enter_85D3D0},
};
const bool installed = install(rows);
}  // namespace
}
