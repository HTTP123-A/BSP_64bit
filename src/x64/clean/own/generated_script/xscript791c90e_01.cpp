// xscript791c90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript791c90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript791c90e {
namespace {
// 791C90
// to be polished: plain form, because: plain form asked for
void enter_791C90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    fpu.push(part<float>(arg1, 0));
    x1 = {};
    fpu[0] = fpu.add(fpu[0], part<float>(arg3, 0));
    word1C = esi;
    word20 = edi;
    esi = ecx;
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at791CBA;
    arg1 = x1.u[0];
    goto at791CC6;
at791CBA:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    arg1 = x0.u[0];
at791CC6:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    wordC = x1.u[0];
    word10 = x1.u[0];
    arg3 = x1.u[0];
    edi = 0;
at791CE2:
    ecx = memory<u32>(esi + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    word14 = x0.u[0];
    if (zero) goto at791E01;
    eax = memory<u32>(esi + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at791E01;
    if (ecx == 0) goto at791D13;
    eax = memory<u32>(esi + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791D18;
at791D13:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x88);  // LIBCRT_unmatched_00bf6713
at791D18:
    eax = memory<u32>(esi + 0x18);
    fpu.push(memory<float>(eax + edi * 8));
    ecx = eax;
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at791D76;
    if (ecx == 0) goto at791D3A;
    eax = memory<u32>(esi + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791D3F;
at791D3A:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0xAF);  // LIBCRT_unmatched_00bf6713
at791D3F:
    ecx = memory<u32>(esi + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(ecx + edi * 8); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    if (zero) goto at791D5D;
    eax = memory<u32>(esi + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791D62;
at791D5D:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0xD2);  // LIBCRT_unmatched_00bf6713
at791D62:
    edx = memory<u32>(esi + 0x18);
    { const u32 bits = memory<u32>(edx + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    edi += 1;
    goto at791CE2;
at791D76:
    if (ecx == 0) goto at791D86;
    eax = memory<u32>(esi + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791D8B;
at791D86:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0xFB);  // LIBCRT_unmatched_00bf6713
at791D8B:
    fpu.push(part<float>(arg1, 0));
    eax = memory<u32>(esi + 0x18);
    fpu.push(part<float>(word10, 0));
    ecx = eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(eax + edi * 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    if (zero) goto at791DB5;
    eax = memory<u32>(esi + 0x1C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791DBA;
at791DB5:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x12A);  // LIBCRT_unmatched_00bf6713
at791DBA:
    ecx = memory<u32>(esi + 0x18);
    { const u32 bits = memory<u32>(ecx + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    wordC = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at791DDF;
    word18 = x1.u[0];
    goto at791E39;
at791DDF:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at791DF4;
    word18 = x2.u[0];
    goto at791E39;
at791DF4:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x0.f[0])) goto at791E13;
at791E01:
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    goto at791E35;
at791E13:
    fpu.push(part<float>(arg3, 0));
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at791E35:
    part<float>(word18, 0) = float(fpu.pop());
at791E39:
    fpu.push(memory<float>(esi + 8));
    word8 = x1.u[0];
    part<float>(word4, 0) = float(fpu.pop());
    edi = 0;
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu.push(part<float>(word18, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg3, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    arg3 = x1.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word14, 0));
    word14 = x1.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(wordC, 0));
    wordC = x1.u[0];
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
at791E94:
    ecx = memory<u32>(esi + 0x28);
    if (ecx == 0) goto at791FB5;
    eax = memory<u32>(esi + 0x2C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at791FB5;
    if (ecx == 0) goto at791EBF;
    eax = memory<u32>(esi + 0x2C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791EC4;
at791EBF:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x234);  // LIBCRT_unmatched_00bf6713
at791EC4:
    edx = memory<u32>(esi + 0x28);
    fpu.push(memory<float>(edx + edi * 8));
    ecx = edx;
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at791F2A;
    if (ecx == 0) goto at791EE6;
    eax = memory<u32>(esi + 0x2C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791EEB;
at791EE6:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x25B);  // LIBCRT_unmatched_00bf6713
at791EEB:
    eax = memory<u32>(esi + 0x28);
    { const u32 bits = memory<u32>(eax + edi * 8); x0 = {}; x0.u[0] = bits; }
    ecx = eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    wordC = x0.u[0];
    if (zero) goto at791F0B;
    eax = memory<u32>(esi + 0x2C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791F10;
at791F0B:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x280);  // LIBCRT_unmatched_00bf6713
at791F10:
    ecx = memory<u32>(esi + 0x28);
    { const u32 bits = memory<u32>(ecx + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    word14 = x0.u[0];
    edi += 1;
    goto at791E94;
at791F2A:
    if (ecx == 0) goto at791F3A;
    eax = memory<u32>(esi + 0x2C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791F3F;
at791F3A:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x2AF);  // LIBCRT_unmatched_00bf6713
at791F3F:
    fpu.push(part<float>(arg1, 0));
    edx = memory<u32>(esi + 0x28);
    fpu.push(part<float>(wordC, 0));
    ecx = edx;
    { const u32 result = u32(ecx); zero = result == 0; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(edx + edi * 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    if (zero) goto at791F69;
    eax = memory<u32>(esi + 0x2C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at791F6E;
at791F69:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x2DE);  // LIBCRT_unmatched_00bf6713
at791F6E:
    eax = memory<u32>(esi + 0x28);
    { const u32 bits = memory<u32>(eax + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    word8 = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at791F93;
    word18 = x1.u[0];
    goto at791FED;
at791F93:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at791FA8;
    word18 = x2.u[0];
    goto at791FED;
at791FA8:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x0.f[0])) goto at791FC7;
at791FB5:
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    goto at791FE9;
at791FC7:
    fpu.push(part<float>(arg3, 0));
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at791FE9:
    part<float>(word18, 0) = float(fpu.pop());
at791FED:
    fpu.push(memory<float>(esi + 0xC));
    wordC = x1.u[0];
    part<float>(word4, 0) = float(fpu.pop());
    edi = 0;
    fpu.push(part<float>(word4, 0));
    word4 = x1.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu.push(part<float>(word18, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg3, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    arg3 = x1.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word14, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word8, 0));
    word8 = x1.u[0];
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word14, 0) = float(fpu.pop());
    goto at792050;
at792050:
    ecx = memory<u32>(esi + 0x38);
    if (ecx == 0) goto at79216D;
    eax = memory<u32>(esi + 0x3C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at79216D;
    if (ecx == 0) goto at79207B;
    eax = memory<u32>(esi + 0x3C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at792080;
at79207B:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x3F0);  // LIBCRT_unmatched_00bf6713
at792080:
    ecx = memory<u32>(esi + 0x38);
    fpu.push(memory<float>(ecx + edi * 8));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at7920E4;
    if (ecx == 0) goto at7920A0;
    eax = memory<u32>(esi + 0x3C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7920A5;
at7920A0:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x415);  // LIBCRT_unmatched_00bf6713
at7920A5:
    edx = memory<u32>(esi + 0x38);
    { const u32 bits = memory<u32>(edx + edi * 8); x0 = {}; x0.u[0] = bits; }
    ecx = edx;
    { const u32 result = u32(ecx); zero = result == 0; }
    word8 = x0.u[0];
    if (zero) goto at7920C5;
    eax = memory<u32>(esi + 0x3C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7920CA;
at7920C5:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x43A);  // LIBCRT_unmatched_00bf6713
at7920CA:
    eax = memory<u32>(esi + 0x38);
    { const u32 bits = memory<u32>(eax + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    wordC = x0.u[0];
    edi += 1;
    goto at792050;
at7920E4:
    if (ecx == 0) goto at7920F4;
    eax = memory<u32>(esi + 0x3C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7920F9;
at7920F4:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x469);  // LIBCRT_unmatched_00bf6713
at7920F9:
    fpu.push(part<float>(arg1, 0));
    ecx = memory<u32>(esi + 0x38);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(ecx + edi * 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    if (zero) goto at792121;
    eax = memory<u32>(esi + 0x3C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at792126;
at792121:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x496);  // LIBCRT_unmatched_00bf6713
at792126:
    edx = memory<u32>(esi + 0x38);
    { const u32 bits = memory<u32>(edx + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    word4 = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at79214B;
    word18 = x1.u[0];
    goto at7921A5;
at79214B:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at792160;
    word18 = x2.u[0];
    goto at7921A5;
at792160:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x0.f[0])) goto at79217F;
at79216D:
    fpu.push(part<float>(arg3, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    goto at7921A1;
at79217F:
    fpu.push(part<float>(arg3, 0));
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at7921A1:
    part<float>(word18, 0) = float(fpu.pop());
at7921A5:
    fpu.push(memory<float>(esi + 0x10));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu.push(part<float>(word18, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg3, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(wordC, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    eax = memory<u32>(esi + 4);
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x34));
    memory<float>(eax + 0x40) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    eax = memory<u32>(esi + 4);
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x3C));
    memory<float>(eax + 0x48) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    eax = memory<u32>(esi + 4);
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x38));
    memory<float>(eax + 0x44) = float(fpu.pop());
    eax = memory<u32>(esi + 0x48);
    if (eax == 0) goto at7923AD;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (zero) goto at7923AD;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    wordC = x1.u[0];
    arg3 = x1.u[0];
    word4 = x1.u[0];
    edi = 0;
at79229A:
    ecx = memory<u32>(esi + 0x48);
    { const u32 result = u32(ecx); zero = result == 0; }
    word8 = x0.u[0];
    if (zero) goto at792386;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at792386;
    if (ecx == 0) goto at7922CB;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7922D0;
at7922CB:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x640);  // LIBCRT_unmatched_00bf6713
at7922D0:
    edx = memory<u32>(esi + 0x48);
    fpu.push(memory<float>(edx + edi * 8));
    ecx = edx;
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at792330;
    if (ecx == 0) goto at7922F2;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7922F7;
at7922F2:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x667);  // LIBCRT_unmatched_00bf6713
at7922F7:
    eax = memory<u32>(esi + 0x48);
    { const u32 bits = memory<u32>(eax + edi * 8); x0 = {}; x0.u[0] = bits; }
    ecx = eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    arg3 = x0.u[0];
    if (zero) goto at792317;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at79231C;
at792317:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x68C);  // LIBCRT_unmatched_00bf6713
at79231C:
    ecx = memory<u32>(esi + 0x48);
    { const u32 bits = memory<u32>(ecx + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    edi += 1;
    goto at79229A;
at792330:
    if (ecx == 0) goto at792340;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at792345;
at792340:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x6B5);  // LIBCRT_unmatched_00bf6713
at792345:
    fpu.push(part<float>(arg1, 0));
    edx = memory<u32>(esi + 0x48);
    fpu.push(part<float>(arg3, 0));
    ecx = edx;
    { const u32 result = u32(ecx); zero = result == 0; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(edx + edi * 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    if (zero) goto at79236F;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at792374;
at79236F:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x6E4);  // LIBCRT_unmatched_00bf6713
at792374:
    eax = memory<u32>(esi + 0x48);
    { const u32 bits = memory<u32>(eax + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    wordC = x0.u[0];
at792386:
    fpu.push(part<float>(word4, 0));
    ecx = memory<u32>(esi + 4);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    memory<float>(ecx + 0xC8) = float(fpu.pop());
at7923AD:
    eax = memory<u32>(esi + 0x58);
    if (eax == 0) goto at7924ED;
    edx = memory<u32>(esi + 0x5C);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 3)); edx = result; zero = result == 0; }
    if (zero) goto at7924ED;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    wordC = x1.u[0];
    arg3 = x1.u[0];
    word4 = x1.u[0];
    edi = 0;
at7923E2:
    ecx = memory<u32>(esi + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    word8 = x0.u[0];
    if (zero) goto at7924C6;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi >= eax) goto at7924C6;
    if (ecx == 0) goto at792413;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at792418;
at792413:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x788);  // LIBCRT_unmatched_00bf6713
at792418:
    eax = memory<u32>(esi + 0x58);
    fpu.push(memory<float>(eax + edi * 8));
    ecx = eax;
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at792473;
    if (ecx == 0) goto at79243A;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at79243F;
at79243A:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x7AF);  // LIBCRT_unmatched_00bf6713
at79243F:
    ecx = memory<u32>(esi + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(ecx + edi * 8); x0 = {}; x0.u[0] = bits; }
    arg3 = x0.u[0];
    if (zero) goto at79245D;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at792462;
at79245D:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x7D2);  // LIBCRT_unmatched_00bf6713
at792462:
    edx = memory<u32>(esi + 0x58);
    { const u32 bits = memory<u32>(edx + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    edi += 1;
    goto at7923E2;
at792473:
    if (ecx == 0) goto at792483;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at792488;
at792483:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x7F8);  // LIBCRT_unmatched_00bf6713
at792488:
    fpu.push(part<float>(arg1, 0));
    eax = memory<u32>(esi + 0x58);
    fpu.push(part<float>(arg3, 0));
    ecx = eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(eax + edi * 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    if (zero) goto at7924B2;
    eax = memory<u32>(esi + 0x5C);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto at7924B7;
at7924B2:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_GoAroundModifier_Evaluate + 0x827);  // LIBCRT_unmatched_00bf6713
at7924B7:
    ecx = memory<u32>(esi + 0x58);
    { const u32 bits = memory<u32>(ecx + edi * 8 + 4); x0 = {}; x0.u[0] = bits; }
    wordC = x0.u[0];
at7924C6:
    fpu.push(part<float>(word4, 0));
    edx = memory<u32>(esi + 4);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    memory<float>(edx + 0xD0) = float(fpu.pop());
at7924ED:
    edi = word20;
    esi = word1C;
    c.esp = entry + 0x10; return;
}

// 799350
PodPointerArray* PodPointerArray_Assign(PodPointerArray* self, Object_2* object) {
    exe::PodPointerArray_Resize(self, 0);
    exe::PodPointerArray_Reserve(self, object->field_4);
    for (s32 i = 0; i < object->field_4; ++i) {
        const s32 capacity = self->capacity;
        s32* p = pointer<s32>(object->field_0 + i * 4);
        if (self->size == capacity) {
            s32 value = capacity * 2;
            if (value <= 1) value = 1;
            exe::PodPointerArray_Reserve(self, value);
        }
        s32* p2 = pointer<s32>(self->data + self->size * 4);
        if (p2) *p2 = *p;
        ++self->size;
    }
    return self;
}

// 79A040
KeyframeEventKilled* KeyframeEventKilled_Construct(KeyframeEventKilled* self) {
    self->field_4.length = 0;
    self->field_4.characters.address = 0;
    self->field_C = 0;
    self->field_0 = kTable_KeyframeEventKilled;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->field_20 = 1;
    self->field_10.vtable = kTable_FrontEndManager;
    return self;
}

// 79A070
void KeyframeEventKilled_Destruct(KeyframeEventKilled* self) {
    exe::TargetObserver_Destruct(&self->field_10);
    self->field_0 = kTable_KeyframeEvent;
    self->field_4.destroy();
}

// 79A0E0
KeyframeEventSunk* KeyframeEventSunk_Construct(KeyframeEventSunk* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_KeyframeEventSunk;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->field_20 = 1;
    self->field_10 = kTable_FrontEndManager;
    self->field_28 = -1e+01f;
    return self;
}

// 79C040
bool LuaObject_IsVector3Table(LuaObject* self) {
    if (!exe::LuaObject_IsTable(self)) return false;
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[20]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(self, &luaObject, &luaObject2);
    s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject);
    if (u8(isUnbound) != 0) {
        exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
        return false;
    }
    s32 value = 0;
    String string{};
    for (;;) {
        isUnbound = exe::LuaObject_IsString(&luaObject);
        if (u8(isUnbound) == 0) {
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
            return false;
        }
        isUnbound = exe::LuaObject_IsNumber(&luaObject2);
        if (u8(isUnbound) == 0) {
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
            return false;
        }
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject));
        auto* characters = string.characters.get();
        if ((!characters || exe::stricmp(characters, s32(game::exe::var::rdata::rdata_CEB488)) != 0) && !exe::NativeString_EqualsCStringInsensitive(&string, s32(game::exe::var::rdata::rdata_D045F8))) {
            isUnbound = exe::NativeString_EqualsCStringInsensitive(&string, s32(game::exe::var::rdata::rdata_CFD718));
            if (u8(isUnbound) == 0) {
                if (!characters) {
                    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
                    return false;
                }
                const s32 value2 = string.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                isUnbound = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
                exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
                return false;
            }
        }
        ++value;
        if (characters) {
            const s32 value3 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value3, 1);
        }
        exe::LuaObject_IterateNext(self, &luaObject, &luaObject2);
        isUnbound = exe::LuaObject_IsUnbound(&luaObject);
        if (u8(isUnbound) != 0) {
            if (value != 3) {
                exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
                return false;
            }
            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
            return true;
        }
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_GoAroundModifier_Evaluate), "auto_script", "GoAroundModifier_Evaluate", enter_791C90},
    {EXE_ROW(fn::other::BSP_PodPointerArray_Assign), "auto_script", "PodPointerArray_Assign", GAME_MEMBER(PodPointerArray_Assign)},
    {EXE_ROW(fn::app::BSP_KeyframeEventKilled_Construct), "auto_script", "KeyframeEventKilled_Construct", GAME_MEMBER(KeyframeEventKilled_Construct)},
    {EXE_ROW(fn::script::KeyframeEventKilled_Destruct), "auto_script", "KeyframeEventKilled_Destruct", GAME_MEMBER(KeyframeEventKilled_Destruct)},
    {EXE_ROW(fn::app::BSP_KeyframeEventSunk_Construct), "auto_script", "KeyframeEventSunk_Construct", GAME_MEMBER(KeyframeEventSunk_Construct)},
    {EXE_ROW(fn::script::BSP_LuaObject_IsVector3Table), "auto_script", "LuaObject_IsVector3Table", GAME_MEMBER(LuaObject_IsVector3Table)},
};
extern "C" const x32::Fn k3a_0079C040 = GAME_MEMBER(LuaObject_IsVector3Table); extern "C" void k3_0079C040(x32::Cpu& c) { k3a_0079C040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079A040 = GAME_MEMBER(KeyframeEventKilled_Construct); extern "C" void k3_0079A040(x32::Cpu& c) { k3a_0079A040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079A0E0 = GAME_MEMBER(KeyframeEventSunk_Construct); extern "C" void k3_0079A0E0(x32::Cpu& c) { k3a_0079A0E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
