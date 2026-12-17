// xsharedb63d50o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedb63d50o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedb63d50o {
namespace {
// B63D50
// to be polished: plain form, because: plain form asked for
void enter_B63D50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    fpu.push(memory<float>(edx + 4));
    { const u32 bits = memory<u32>(edx); x0 = {}; x0.u[0] = bits; }
    part<float>(word18, 0) = float(fpu.pop());
    word14 = x0.u[0];
    fpu.push(memory<float>(edx + 8));
    wordC = x0.u[0];
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x10));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x14));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x18));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x20));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x24));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x28));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(ecx) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(ecx + 0x10) = float(fpu.pop());
    x0 = {};
    fpu[0] = fpu.div(memory<float>(edx + 8), fpu[0]);
    memory<float>(ecx + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x10));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x14));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(ecx + 0x14) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(edx + 0x18), fpu[0]);
    memory<float>(ecx + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x20));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(ecx + 8) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x24));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(ecx + 0x18) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(edx + 0x28), fpu[0]);
    memory<float>(ecx + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(ecx));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x30));
    fpu.push(memory<float>(edx + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x10));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edx + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x20));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x30));
    fpu.push(memory<float>(edx + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x14));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edx + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x24));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x30));
    fpu.push(memory<float>(edx + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x18));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edx + 0x38));
    memory<u32>(ecx + 0xC) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x28));
    memory<u32>(ecx + 0x1C) = x0.u[0];
    memory<u32>(ecx + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(ecx + 0x3C) = x0.u[0];
    memory<float>(ecx + 0x38) = float(fpu.pop());
    c.esp = entry + 4; return;
}

// B63F10
// to be polished: plain form, because: plain form asked for
void enter_B63F10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    word38 = esi;
    esi = ecx;
    word3C = edi;
    ecx = entry + 8;
    edi = edx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::cameraInput::lookAt + 0x12);  // Vector3f_Length
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word34, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atB63F3C;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word34, 0) = float(fpu.pop());
    goto atB63F47;
atB63F3C:
    x0 = {};
     fpu.drop();
    word34 = x0.u[0];
atB63F47:
    fpu.push(part<float>(arg2, 0));
    eax = arg1;
    fpu.push(part<float>(word34, 0));
    ecx = entry + 8;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(arg4, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC, 0));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], part<float>(word8, 0));
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], part<float>(word4, 0));
    part<float>(arg4, 0) = float(fpu.pop());
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::cameraInput::lookAt + 0x9C);  // Vector3f_Length
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto atB63FC4;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    goto atB63FCF;
atB63FC4:
    x0 = {};
     fpu.drop();
    arg1 = x0.u[0];
atB63FCF:
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(arg4, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word1C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word28, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[5]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[4] = fpu[0]; fpu.drop();
    if (carry || zero) goto atB64037;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto atB64045;
atB64037:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(arg1, 0);
atB64045:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D62BA0));
    arg1 = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB64105;
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto atB640A5;
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atB640A5;
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word1C, 0) = float(fpu.pop());
    goto atB64113;
atB640A5:
    fpu[4] = fpu[0]; fpu.drop();
    fpu[4] = fpu[0]; fpu.drop();
    std::swap(fpu[0], fpu[3]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto atB640D9;
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atB640D9;
    fpu[3] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    part<float>(word24, 0) = float(fpu.pop());
    goto atB64113;
atB640D9:
    fpu[1] = fpu[0]; fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[2] = fpu[0]; fpu.drop();
    if (carry || zero) goto atB6410D;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB64111;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    part<float>(word24, 0) = float(fpu.pop());
    goto atB64113;
atB64105:
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    goto atB64111;
atB6410D:
    fpu[1] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
atB64111:
     fpu.drop();
atB64113:
    eax = entry - 0x30;
    word40 = eax;
    edx = entry - 0x24;
    ecx = entry - 0x18;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::cameraInput::lookAt + 0x215);  // Vector3f_Cross
    ecx = entry - 0x18;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::cameraInput::lookAt + 0x21E);  // Vector3f_Length
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atB64148;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    goto atB64153;
atB64148:
    x0 = {};
     fpu.drop();
    arg1 = x0.u[0];
atB64153:
    fpu.push(part<float>(arg1, 0));
    ecx = entry - 0x18;
    { const double copy = fpu[0]; fpu.push(copy); }
    word40 = ecx;
    fpu[0] = fpu.mul(fpu[0], part<float>(word18, 0));
    edx = entry - 0x30;
    ecx = entry - 0x24;
    part<float>(arg2, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word14, 0));
    part<float>(arg3, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(arg4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(arg4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    enter(c, entry - 0x40, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::cameraInput::lookAt + 0x28D);  // Vector3f_Cross
    ecx = entry - 0x24;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::cameraInput::lookAt + 0x296);  // Vector3f_Length
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(0.0);
    x0 = {};
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atB641C3;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    goto atB641CB;
atB641C3:
     fpu.drop();
    arg1 = x0.u[0];
atB641CB:
    fpu.push(part<float>(arg1, 0));
    { const u32 bits = arg2; x1 = {}; x1.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esi) = x1.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word24, 0));
    { const u32 bits = word30; x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 8) = x1.u[0];
    { const u32 bits = arg3; x1 = {}; x1.u[0] = bits; }
    part<float>(word18, 0) = float(fpu.pop());
    memory<u32>(esi + 0x10) = x1.u[0];
    { const u32 bits = word2C; x1 = {}; x1.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esi + 0x18) = x1.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word20, 0));
    { const u32 bits = arg4; x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0xC) = x0.u[0];
    memory<u32>(esi + 0x1C) = x0.u[0];
    part<float>(word14, 0) = float(fpu.pop());
    memory<u32>(esi + 0x20) = x1.u[0];
    { const u32 bits = word28; x1 = {}; x1.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C, 0));
    memory<u32>(esi + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edi = word3C;
    part<float>(word10, 0) = float(fpu.pop());
    memory<u32>(esi + 0x28) = x1.u[0];
    fpu.push(part<float>(word18, 0));
    memory<u32>(esi + 0x3C) = x0.u[0];
    memory<float>(esi + 4) = float(fpu[0]);
    eax = esi;
    fpu.push(part<float>(word14, 0));
    memory<float>(esi + 0x14) = float(fpu[0]);
    fpu.push(part<float>(word10, 0));
    memory<float>(esi + 0x24) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg4, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = -fpu[0];
    memory<float>(esi + 0x30) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = -fpu[0];
    memory<float>(esi + 0x34) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word28, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = -fpu[0];
    memory<float>(esi + 0x38) = float(fpu.pop());
    esi = word38;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::math::invertAffine), "auto_mixed", "Matrix_BuildOrthogonalScaledAffineInverse", enter_B63D50},
    {s32(game::exe::fn::cameraInput::lookAt), "auto_mixed", "Matrix_BuildLookAt", enter_B63F10},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B63D50 = &::game::xsharedb63d50o::enter_B63D50; extern "C" void k3_00B63D50(x32::Cpu& c) { k3a_00B63D50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B63F10 = &::game::xsharedb63d50o::enter_B63F10; extern "C" void k3_00B63F10(x32::Cpu& c) { k3a_00B63F10(c); }   // K3 direct target (batch 6: adapter of this module)
