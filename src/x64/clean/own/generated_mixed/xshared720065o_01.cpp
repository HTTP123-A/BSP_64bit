// xshared720065o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared720065o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared720065o {
namespace {
// 722CA0
// to be polished: plain form, because: plain form asked for
void enter_722CA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4], &x5 = c.x[5];
    const Fpu fpu{c};
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    word40 = edi;
    edi = memory<u32>(ecx + 0x28);
    edx = 0;
    if (s32(edi) <= 0) goto at722F9C;
    word44 = ebx;
    ebx = memory<u32>(ecx + 0x20);
    word48 = esi;
    esi = memory<u32>(ecx + 0x24);
    ebx -= esi;
    goto at722CC0;
at722CC0:
    fpu.push(memory<float>(ebx + esi));
    fpu.push(memory<float>(esi));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (!carry) goto at722CDE;
    edx += 1;
    esi += 0xCu;
    if (s32(edx) < s32(edi)) goto at722CC0;
    esi = word48;
    ebx = word44;
    edi = word40;
    c.esp = entry + 0xC; return;
at722CDE:
    eax = memory<u32>(ecx + 0x24);
    ecx = memory<u32>(ecx + 0x20);
    edx = edx + edx * 2;
    edx += edx;
    edx += edx;
    { const u32 bits = memory<u32>(ecx + edx); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(ecx + edx + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(ecx + edx + 8); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + edx); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + edx + 4); x4 = {}; x4.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + edx + 8); x5 = {}; x5.u[0] = bits; }
    eax += edx;
    ecx += edx;
    word18 = x0.u[0];
    word14 = x1.u[0];
    word10 = x2.u[0];
    wordC = x3.u[0];
    word8 = x4.u[0];
    word4 = x5.u[0];
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 4));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 4));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = arg1;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 8));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    arg1 = x0.u[0];
    edx = arg1;
    part<float>(word34, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word3C, 0));
    edx &= 0x7FFFFFFFu;
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    arg1 = edx;
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word34, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    arg1 = x0.u[0];
    fpu.push(part<float>(word30, 0));
    ecx = arg1;
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    ecx &= 0x7FFFFFFFu;
    fpu.push(0.0);
    arg1 = ecx;
    fpu[2] = fpu.add(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    arg1 = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[2]);
    part<float>(word38, 0) = float(fpu.pop());
    edx = arg1;
    { const u32 bits = memory<u32>(eax + 0x10); x0 = {}; x0.u[0] = bits; }
    edx &= 0x7FFFFFFFu;
    arg1 = edx;
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    arg1 = x0.u[0];
    ecx = arg1;
    { const u32 bits = memory<u32>(eax + 0x14); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    ecx &= 0x7FFFFFFFu;
    arg1 = ecx;
    word4C = eax;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    arg1 = x0.u[0];
    edx = arg1;
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    { const u32 bits = memory<u32>(eax + 0x18); x0 = {}; x0.u[0] = bits; }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    edx &= 0x7FFFFFFFu;
    fpu.push(part<float>(word3C, 0));
    arg1 = edx;
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    arg1 = x0.u[0];
    ecx = arg1;
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    { const u32 bits = memory<u32>(eax + 0x20); x0 = {}; x0.u[0] = bits; }
    ecx &= 0x7FFFFFFFu;
    fpu[0] = fpu.add(fpu[0], part<float>(word38, 0));
    arg1 = ecx;
    part<float>(word38, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    arg1 = x0.u[0];
    edx = arg1;
    { const u32 bits = memory<u32>(eax + 0x24); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], part<float>(word34, 0));
    edx &= 0x7FFFFFFFu;
    arg1 = edx;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    arg1 = x0.u[0];
    fpu.push(part<float>(word28, 0));
    ecx = arg1;
    { const u32 bits = memory<u32>(eax + 0x28); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    ecx &= 0x7FFFFFFFu;
    fpu.push(part<float>(word3C, 0));
    arg1 = ecx;
    eax = entry - 0x30;
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    word50 = eax;
    std::swap(fpu[0], fpu[1]);
    ecx = entry - 0x24;
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    arg1 = x0.u[0];
    edx = arg1;
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    edx &= 0x7FFFFFFFu;
    arg1 = edx;
    fpu[0] = fpu.add(fpu[0], part<float>(word38, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word34, 0));
    part<float>(word34, 0) = float(fpu.pop());
    enter(c, entry - 0x50, game::exe::fn::ship::showImpact, game::exe::fn::other::BSP_UnitPartCollision_SegmentWalk + 0x292);  // Vector3f_TransformAffinePoint
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word3C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    edx = arg2;
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    edx = edx << 4;
    std::swap(fpu[0], fpu[1]);
    edx += game::exe::var::data::data_E09258;
    ecx = entry - 0x18;
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[5]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::render::BSP_DebugDraw_AabbWireframe, game::exe::fn::other::BSP_UnitPartCollision_SegmentWalk + 0x2FA);  // DebugDraw_AabbWireframe
    esi = word48;
    ebx = word44;
at722F9C:
    edi = word40;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_UnitPartCollision_SegmentWalk), "auto_mixed", "UnitPartCollision_SegmentWalk", enter_722CA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00722CA0 = &::game::xshared720065o::enter_722CA0; extern "C" void k3_00722CA0(x32::Cpu& c) { k3a_00722CA0(c); }   // K3 direct target (batch 6: adapter of this module)
