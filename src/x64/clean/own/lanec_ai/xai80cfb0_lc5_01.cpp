// xai80cfb0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai80cfb0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xai80cfb0_lc5 {
namespace {
// 80CFB0
// to be polished: plain form, because: plain form asked for
void enter_80CFB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg13 = memory<u32>(entry + 0x34), &arg12 = memory<u32>(entry + 0x30), &arg11 = memory<u32>(entry + 0x2C), &arg10 = memory<u32>(entry + 0x28);
    u32 &arg9 = memory<u32>(entry + 0x24), &arg8 = memory<u32>(entry + 0x20), &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18);
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0);
    u32 &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0);
    u32 &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0);
    u32 &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_TurnPathPlanner_Plan;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordB4 = ebx;
    wordB8 = ebp;
    wordBC = esi;
    wordC0 = edi;
    edi = ecx;
    ebx = 0;
    if (s32(memory<u32>(edi + 8)) >= s32(ebx)) goto at80CFDE;
    wordC4 = ebx;
    enter(c, entry - 0xC4, game::exe::fn::other::TMPL_Array44_Reserve_0080BC20, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x2E);  // TMPL_Array44_Reserve_0080BC20
at80CFDE:
    if (s32(memory<u32>(edi + 4)) <= s32(ebx)) goto at80CFEC;
at80CFE3:
    memory<u32>(edi + 4) += 0xFFFFFFFFu;
    if (s32(memory<u32>(edi + 4)) > s32(ebx)) goto at80CFE3;
at80CFEC:
    x0 = {};
    setLow(eax, part<u8>(arg4, 0));
    setLow(ecx, part<u8>(arg9, 0));
    memory<u32>(edi + 0xC) = x0.u[0];
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    edx = arg11;
    memory<u32>(edi + 4) = ebx;
    memory<u8>(edi + 0x10) = u8(u8(ebx));
    memory<u32>(game::exe::var::data::data_F87500) = x0.u[0];
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87504) = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87508) = x0.u[0];
    { const u32 bits = arg5; x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87510) = x0.u[0];
    { const u32 bits = arg6; x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87514) = x0.u[0];
    { const u32 bits = arg7; x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87518) = x0.u[0];
    { const u32 bits = arg8; x0 = {}; x0.u[0] = bits; }
    memory<u8>(game::exe::var::data::data_F8750C) = u8(u8(eax));
    eax = arg12;
    memory<u8>(game::exe::var::data::data_F87520) = u8(u8(ecx));
    ecx = arg13;
    memory<u32>(game::exe::var::data::data_F8751C) = x0.u[0];
    { const u32 bits = arg10; x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87524) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E0B510) = edx;
    memory<u32>(game::exe::var::data::data_E0B514) = eax;
    memory<u32>(game::exe::var::data::data_E0B518) = ecx;
    wordA4 = ebx;
    fpu.push(part<float>(arg5, 0));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    word4 = ebx;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(arg11, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(arg11, 0));
    { const u32 bits = arg11; x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    word84 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B510); x0 = {}; x0.u[0] = bits; }
    word74 = x0.u[0];
    fpu[0] = fpu.add(fpu[0], part<float>(arg3, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_E0B510));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F87510));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    edx = entry - 0xA4;
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    ecx = entry - 0x8C;
    word94 = x0.u[0];
    part<u8>(word80, 0) = u8(u8(ebx));
    fpu[0] = fpu.add(fpu[0], part<float>(arg3, 0));
    part<u8>(word90, 0) = u8(1);
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToPointCandidate, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x21A);  // TurnPathPlanner_AddCircleToPointCandidate
    edx = entry - 0xA4;
    ecx = entry - 0x9C;
    enter(c, entry - 0xC0, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToPointCandidate, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x227);  // TurnPathPlanner_AddCircleToPointCandidate
    if (memory<u8>(game::exe::var::data::data_F87520) == u8(ebx)) goto at80D435;
    fpu.push(memory<float>(game::exe::var::data::data_F87514));
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8751C); x0 = {}; x0.u[0] = bits; }
    part<float>(word6C, 0) = float(fpu.pop());
    word68 = x0.u[0];
    fpu.push(memory<float>(game::exe::var::data::data_E0B510));
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B510); x0 = {}; x0.u[0] = bits; }
    part<float>(wordA8, 0) = float(fpu.pop());
    word94 = x0.u[0];
    fpu.push(memory<float>(game::exe::var::data::data_F87524));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word6C, 0));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B510); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    word84 = x0.u[0];
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_E0B510));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F87524));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word6C, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    eax = (entry - 0xD0);
    memory<u32>(eax + 8) = x0.u[0];
    { const u32 bits = word7C; x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    memory<u8>(eax + 0xC) = u8(1);
    wordB0 = (entry - 0xD0);
    part<float>(word88, 0) = float(fpu.pop());
    ecx = entry - 0xA4;
    fpu.push(part<float>(word8C, 0));
    wordB0 = (entry - 0xE0);
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    eax = (entry - 0xE0);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word78; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word74; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    memory<u8>(eax + 0xC) = u8(1);
    enter(c, entry - 0xE0, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x358);  // TurnPathPlanner_AddCircleToCircleCandidate
    fpu.push(part<float>(word88, 0));
    { const u32 bits = word8C; x0 = {}; x0.u[0] = bits; }
    eax = (entry - 0xD0);
    memory<u32>(eax) = x0.u[0];
    memory<float>(eax + 4) = float(fpu.pop());
    { const u32 bits = word84; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    { const u32 bits = word60; x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0xC) = u8(1);
    wordB0 = (entry - 0xD0);
    eax = (entry - 0xE0);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word5C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = arg11; x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0xA4;
    wordB0 = (entry - 0xE0);
    memory<u32>(eax + 8) = x0.u[0];
    memory<u8>(eax + 0xC) = u8(u8(ebx));
    enter(c, entry - 0xE0, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x3BC);  // TurnPathPlanner_AddCircleToCircleCandidate
    { const u32 bits = word9C; x0 = {}; x0.u[0] = bits; }
    eax = (entry - 0xD0);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    { const u32 bits = word7C; x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0xC) = u8(u8(ebx));
    wordB0 = (entry - 0xD0);
    eax = (entry - 0xE0);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word78; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word74; x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0xA4;
    wordB0 = (entry - 0xE0);
    memory<u32>(eax + 8) = x0.u[0];
    memory<u8>(eax + 0xC) = u8(1);
    enter(c, entry - 0xE0, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x41E);  // TurnPathPlanner_AddCircleToCircleCandidate
    { const u32 bits = word9C; x0 = {}; x0.u[0] = bits; }
    eax = (entry - 0xD0);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    { const u32 bits = word60; x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0xC) = u8(u8(ebx));
    wordB0 = (entry - 0xD0);
    eax = (entry - 0xE0);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word5C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = arg11; x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0xA4;
    wordB0 = (entry - 0xE0);
    memory<u32>(eax + 8) = x0.u[0];
    memory<u8>(eax + 0xC) = u8(u8(ebx));
    enter(c, entry - 0xE0, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x485);  // TurnPathPlanner_AddCircleToCircleCandidate
at80D435:
    ebp = wordA4;
    edx = 0;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(wordA0, 3) = u8(1);
    if (zero) goto at80D5AF;
    ecx = memory<u32>(ebp);
    esi = memory<u32>(ebp + 4);
    eax = ecx;
    ebp = eax + esi * 4;
    if (ecx == ebp) goto at80D54C;
    goto at80D460;
at80D460:
    if (edx == ebx) goto at80D487;
    esi = memory<u32>(ecx);
    setLow(eax, memory<u8>(esi + 0x10));
    if (u8(eax) == u8(ebx)) goto at80D476;
    if (memory<u8>(edx + 0x10) == u8(ebx)) goto at80D490;
    if (u8(eax) != u8(ebx)) goto at80D47B;
at80D476:
    if (memory<u8>(edx + 0x10) != u8(ebx)) goto at80D487;
at80D47B:
    fpu.push(memory<float>(esi + 0xC));
    fpu.push(memory<float>(edx + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at80D490;
at80D487:
    edx = memory<u32>(ecx);
    setLow(eax, memory<u8>(edx + 0x10));
    part<u8>(wordA0, 3) = u8(u8(eax));
at80D490:
    ecx += 4;
    if (ecx != ebp) goto at80D460;
    if (edx == ebx) goto at80D54C;
    if (part<u8>(wordA0, 3) == u8(ebx)) goto at80D544;
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87500); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87504); x1 = {}; x1.u[0] = bits; }
    eax = memory<u32>(edi + 8);
    { const u32 left = memory<u32>(edi + 4), right = eax, result = u32(left - right); zero = result == 0; }
    esi = 1;
    word48 = x0.u[0];
    word44 = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87508); x1 = {}; x1.u[0] = bits; }
    word3C = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87518); x0 = {}; x0.u[0] = bits; }
    word50 = ebx;
    word4C = esi;
    word40 = x1.u[0];
    word34 = x1.u[0];
    word38 = x0.u[0];
    if (!zero) goto at80D51E;
    eax += eax;
    if (s32(eax) > s32(esi)) goto at80D516;
    eax = esi;
at80D516:
    wordC4 = eax;
    ecx = edi;
    enter(c, entry - 0xC4, game::exe::fn::other::TMPL_Array44_Reserve_0080BC20, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x56E);  // TMPL_Array44_Reserve_0080BC20
at80D51E:
    eax = memory<u32>(edi + 4);
    edx = memory<u32>(edi);
    ecx = eax;
    ecx = ecx << 4;
    ecx += eax;
    ecx = edx + ecx * 4;
    if (ecx == ebx) goto at80D53B;
    eax = entry - 0x50;
    wordC4 = eax;
    enter(c, entry - 0xC4, game::exe::fn::other::BSP_TurnPathSegment_Copy, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x58B);  // TurnPathSegment_Copy
at80D53B:
    memory<u32>(edi + 4) += esi;
    memory<u8>(edi + 0x10) = u8(1);
    goto at80D54C;
at80D544:
    wordC4 = edx;
    ecx = edi;
    enter(c, entry - 0xC4, game::exe::fn::other::BSP_TurnPathAssign, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x59C);  // TurnPathAssign
at80D54C:
    ecx = wordA4;
    ebp = memory<u32>(ecx);
    eax = ecx;
    ecx = memory<u32>(eax);
    eax = memory<u32>(eax + 4);
    eax = ecx + eax * 4;
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; }
    wordB0 = eax;
    if (zero) goto at80D5AB;
at80D564:
    esi = memory<u32>(ebp);
    if (esi == ebx) goto at80D5A4;
    if (s32(memory<u32>(esi + 8)) >= s32(ebx)) goto at80D578;
    wordC4 = ebx;
    ecx = esi;
    enter(c, entry - 0xC4, game::exe::fn::other::TMPL_Array44_Reserve_0080BC20, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x5C8);  // TMPL_Array44_Reserve_0080BC20
at80D578:
    if (s32(memory<u32>(esi + 4)) <= s32(ebx)) goto at80D589;
    ecx = ecx;
at80D580:
    memory<u32>(esi + 4) += 0xFFFFFFFFu;
    if (s32(memory<u32>(esi + 4)) > s32(ebx)) goto at80D580;
at80D589:
    edx = memory<u32>(esi);
    wordC4 = edx;
    memory<u32>(esi + 4) = ebx;
    enter(c, entry - 0xC4, game::exe::fn::crt::free, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x5E4);  // _free_00bf6989
    wordC8 = esi;
    enter(c, entry - 0xC8, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x5EA);  // _free
    eax = wordB0;
    memory<u32>(ebp) = ebx;
at80D5A4:
    ebp += 4;
    if (ebp != eax) goto at80D564;
at80D5AB:
    ebp = wordA4;
at80D5AF:
    ecx = memory<u32>(edi);
    eax = entry - 0x6C;
    wordC4 = eax;
    enter(c, entry - 0xC4, game::exe::fn::other::BSP_TurnPathSegmentEndPoint, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x60B);  // TurnPathSegmentEndPoint
    esi = 1;
    if (s32(memory<u32>(edi + 4)) <= s32(esi)) goto at80D5ED;
    ebp = 0x44u;
    ebx = ebx;
at80D5D0:
    ecx = entry - 0x6C;
    wordC4 = ecx;
    ecx = memory<u32>(edi);
    ecx += ebp;
    enter(c, entry - 0xC4, game::exe::fn::other::BSP_TurnPathSegmentEndPoint, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x62E);  // TurnPathSegmentEndPoint
    esi += 1;
    ebp += 0x44u;
    if (s32(esi) < s32(memory<u32>(edi + 4))) goto at80D5D0;
    ebp = wordA4;
at80D5ED:
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87500); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87504); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87508); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x1C) = x0.u[0];
    setLow(edx, memory<u8>(game::exe::var::data::data_F8750C));
    memory<u8>(edi + 0x20) = u8(u8(edx));
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87510); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x24) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87514); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87518); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8751C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x30) = x0.u[0];
    setLow(eax, memory<u8>(game::exe::var::data::data_F87520));
    memory<u8>(edi + 0x34) = u8(u8(eax));
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87524); x0 = {}; x0.u[0] = bits; }
    wordC4 = ebp;
    memory<u32>(edi + 0x38) = x0.u[0];
    enter(c, entry - 0xC4, game::exe::fn::crt::free, game::exe::fn::ai::BSP_TurnPathPlanner_Plan + 0x6BC);  // _free_00bf6989
    ecx = wordC;
    edi = wordC0;
    esi = wordBC;
    ebp = wordB8;
    memory<u32>(x32::g_fs) = ecx;
    ebx = wordB4;
    c.esp = entry + 0x38; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ai::BSP_TurnPathPlanner_Plan), "lanec_ai", "TurnPathPlanner_Plan", enter_80CFB0},
};
const bool installed = install(rows);
}  // namespace
}
