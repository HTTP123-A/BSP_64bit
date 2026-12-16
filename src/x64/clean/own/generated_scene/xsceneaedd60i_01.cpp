// xsceneaedd60i_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaedd60i_calls.h"
#include "../auto/plain_support.h"

namespace game::xsceneaedd60i {
namespace {
// B75720
// to be polished: plain form, because: plain form asked for
void enter_B75720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    x0 = {};
    word14 = ebx;
    ebx = memory<u32>(eax);
    { const u32 left = ebx, right = 5, result = u32(left - right); zero = result == 0; }
    word4 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word18 = esi;
    word8 = x0.u[0];
    if (!zero) goto atB7574B;
    fpu.push(memory<float>(eax + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 8));
    goto atB75767;
atB7574B:
    fpu.push(memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
atB75767:
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    edx = entry - 8;
    part<float>(wordC, 0) = float(fpu.pop());
    esi = entry - 4;
    fpu.push(part<float>(arg1, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    part<float>(word20, 0) = float(fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x18));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word2C, 0) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::models::BSP_AnimTrack_BezierSolve, game::exe::fn::models::BSP_AnimTrack_EvaluateBezierSegment + 0x8F);  // AnimTrack_BezierSolve
    fpu.push(memory<float>(eax + 4));
    esi = word18;
    { const u32 left = ebx, right = 5, result = u32(left - right); zero = result == 0; }
    part<float>(arg1, 0) = float(fpu.pop());
    word4 = x0.u[0];
    ebx = word14;
    if (!zero) goto atB757C8;
    fpu.push(memory<float>(eax + 0x24));
    goto atB757D1;
atB757C8:
    fpu.push(memory<float>(eax + 0x1C));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
atB757D1:
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    part<float>(word18, 0) = float(fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x1C));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word20, 0) = float(fpu.pop());
    part<float>(word24, 0) = float(fpu.pop());
    enter(c, entry - 0x24, game::exe::fn::models::BSP_AnimTrack_BezierValue, game::exe::fn::models::BSP_AnimTrack_EvaluateBezierSegment + 0xF8);  // AnimTrack_BezierValue
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::models::BSP_AnimTrack_EvaluateBezierSegment), "auto_scene", "AnimTrack_EvaluateBezierSegment", enter_B75720},
};
const bool installed = install(rows);
}  // namespace
}
