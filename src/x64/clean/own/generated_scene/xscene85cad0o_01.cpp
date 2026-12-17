// xscene85cad0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene85cad0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene85cad0o {
namespace {
// 85CAD0
// to be polished: plain form, because: plain form asked for
void enter_85CAD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word34 = esi;
    esi = arg2;
    fpu.push(memory<float>(esi));
    word38 = edi;
    part<float>(arg2, 0) = float(fpu.pop());
    edi = arg1;
    fpu.push(memory<float>(edi));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[2] = fpu.mul(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx));
    { const u32 bits = word30; x0 = {}; x0.u[0] = bits; }
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    arg2 = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = arg2;
    fpu.push(part<float>(arg1, 0));
    eax &= 0x7FFFFFFFu;
    { const double copy = fpu[0]; fpu.push(copy); }
    word18 = eax;
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    part<float>(word24, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    part<float>(arg2, 0) = float(fpu.pop());
    eax = arg2;
    eax &= 0x7FFFFFFFu;
    arg2 = eax;
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at85CD58;
    fpu.push(memory<float>(esi + 8));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 8));
    { const u32 bits = word28; x0 = {}; x0.u[0] = bits; }
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    arg2 = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = arg2;
    fpu.push(part<float>(arg1, 0));
    eax &= 0x7FFFFFFFu;
    { const double copy = fpu[0]; fpu.push(copy); }
    word10 = eax;
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    part<float>(word1C, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    part<float>(arg2, 0) = float(fpu[0]);
    eax = arg2;
    eax &= 0x7FFFFFFFu;
    arg2 = eax;
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word1C, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at85CD56;
    fpu.push(memory<float>(esi + 4));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    arg2 = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = arg2;
    fpu.push(part<float>(arg1, 0));
    ecx &= 0x7FFFFFFFu;
    { const double copy = fpu[0]; fpu.push(copy); }
    word14 = ecx;
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], fpu[6]);
    part<float>(word20, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    part<float>(arg2, 0) = float(fpu[0]);
    edx = arg2;
    edx &= 0x7FFFFFFFu;
    arg2 = edx;
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word20, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at85CCCD;
at85CCBB:
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
at85CCC3:
    edi = word38;
    setLow(eax, 0);
    esi = word34;
    c.esp = entry + 0xC; return;
at85CCCD:
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word28, 0));
    fpu[5] = fpu.sub(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    part<float>(arg2, 0) = float(fpu.pop());
    eax = arg2;
    eax &= 0x7FFFFFFFu;
    arg2 = eax;
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at85CCBB;
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[6] = fpu.mul(fpu[6], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[5] = fpu.sub(fpu[0], fpu[5]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    part<float>(arg2, 0) = float(fpu.pop());
    ecx = arg2;
    ecx &= 0x7FFFFFFFu;
    arg2 = ecx;
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    fpu.push(part<float>(word24, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85CD64;
    fpu[3] = fpu[0]; fpu.drop();
     fpu.drop();
at85CD56:
    fpu[1] = fpu[0]; fpu.drop();
at85CD58:
    edi = word38;
     fpu.drop();
    setLow(eax, 0);
    esi = word34;
    c.esp = entry + 0xC; return;
at85CD64:
    fpu.push(part<float>(word28, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(part<float>(word4, 0));
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(arg2, 0) = float(fpu.pop());
    edx = arg2;
    edx &= 0x7FFFFFFFu;
    arg2 = edx;
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word1C, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word10, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at85CCC3;
    edi = word38;
    setLow(eax, 1);
    esi = word34;
    c.esp = entry + 0xC; return;
}

// 85DAD0
// to be polished: plain form, because: plain form asked for
void enter_85DAD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word14 = ebx;
    ebx = ecx;
    word18 = edi;
    edi = ebx + 0x10;
    ecx = edi;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ + 0x11);  // Vector3f_Length
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85DAFB;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    goto at85DB06;
at85DAFB:
    x0 = {};
     fpu.drop();
    word10 = x0.u[0];
at85DB06:
    fpu.push(memory<float>(edi));
    word1C = esi;
    fpu.push(part<float>(word10, 0));
    esi = ebx + 0x20;
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = esi;
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(edi + 8) = float(fpu.pop());
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 4));
    fpu.push(memory<float>(esi));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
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
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ + 0xC9);  // Vector3f_Length
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85DBB3;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    goto at85DBBE;
at85DBB3:
    x0 = {};
     fpu.drop();
    word10 = x0.u[0];
at85DBBE:
    fpu.push(memory<float>(esi));
    word20 = esi;
    fpu.push(part<float>(word10, 0));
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
    enter(c, entry - 0x20, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ + 0x12E);  // Vector3f_Cross
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    ecx = ebx;
    memory<u32>(ebx) = x0.u[0];
    memory<u32>(ebx + 4) = x1.u[0];
    memory<u32>(ebx + 8) = x2.u[0];
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ + 0x151);  // Vector3f_Length
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(0.0);
    esi = word1C;
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at85DC3C;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    goto at85DC47;
at85DC3C:
    x0 = {};
     fpu.drop();
    word10 = x0.u[0];
at85DC47:
    fpu.push(part<float>(word10, 0));
    edi = word18;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx));
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 4));
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(ebx + 4) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(ebx + 8) = float(fpu.pop());
    ebx = word14;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Geometry_SegmentOverlapsAabb), "auto_scene", "Geometry_SegmentOverlapsAabb", enter_85CAD0},
    {s32(game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ), "auto_scene", "Matrix_OrthonormalizeFromRowYThenZ", enter_85DAD0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0085DAD0 = &::game::xscene85cad0o::enter_85DAD0; extern "C" void k3_0085DAD0(x32::Cpu& c) { k3a_0085DAD0(c); }   // K3 direct target (batch 6: adapter of this module)
