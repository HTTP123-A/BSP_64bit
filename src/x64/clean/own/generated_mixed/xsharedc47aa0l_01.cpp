// xsharedc47aa0l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc47aa0l_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedc47aa0l {
namespace {
// C47AA0
// to be polished: plain form, because: plain form asked for
void enter_C47AA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    eax = arg2;
    edx = arg3;
    fpu.push(memory<float>(eax + 4));
    part<float>(arg3, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x1C));
    fpu.push(part<float>(arg3, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x18));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edx + 0x20));
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(arg3, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto atC47B08;
    arg3 = x1.u[0];
    goto atC47B0E;
atC47B08:
    arg3 = x0.u[0];
atC47B0E:
    fpu.push(memory<float>(ecx + 0x218));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg3, 0));
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x18));
    fpu.push(part<float>(arg3, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x1C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x20));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu.push(memory<float>(edx + 0xC));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edx + 0x14));
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto atC47B64;
    arg3 = x1.u[0];
    goto atC47B6A;
atC47B64:
    arg3 = x0.u[0];
atC47B6A:
    fpu.push(memory<float>(ecx + 0x214));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg3, 0));
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0xC));
    fpu.push(part<float>(arg3, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x14));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx));
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[6] = fpu.mul(fpu[6], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[5] = fpu.add(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC47BE3;
    arg3 = x1.u[0];
    goto atC47BE9;
atC47BE3:
    arg3 = x0.u[0];
atC47BE9:
    fpu.push(memory<float>(ecx + 0x210));
    eax = arg1;
    fpu[0] = fpu.mul(fpu[0], part<float>(arg3, 0));
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(edx + 0x24));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x28));
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x2C));
    fpu[0] = fpu.add(fpu[0], part<float>(word28, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word18, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word14, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    part<float>(word18, 0) = float(fpu.pop());
    ecx = word18;
    fpu.push(part<float>(word2C, 0));
    memory<u32>(eax) = ecx;
    fpu[0] = fpu.add(fpu[0], part<float>(word8, 0));
    part<float>(word14, 0) = float(fpu.pop());
    edx = word14;
    fpu.push(part<float>(word28, 0));
    memory<u32>(eax + 4) = edx;
    fpu[0] = fpu.add(fpu[0], part<float>(word4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    ecx = word10;
    memory<u32>(eax + 8) = ecx;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_C47AA0), "auto_mixed", "sub_C47AA0", enter_C47AA0},
};
const bool installed = install(rows);
}  // namespace
}
