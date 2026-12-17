// xphysicsc57020b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc57020b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysicsc57020b {
namespace {
// C5CAE0
// to be polished: plain form, because: plain form asked for
void enter_C5CAE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, overflow = false, less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0);
    u32 &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0);
    u32 &wordB4 = memory<u32>(entry - 0xB4), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4);
    u32 &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4);
    u32 &wordD8 = memory<u32>(entry - 0xD8);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::DYN_ConvexHull_BuildTriangles_00C5CAE0;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    eax = arg2;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u32 left = eax, right = 4, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    wordBC = ebx;
    wordC0 = ebp;
    ebp = arg1;
    wordC4 = esi;
    wordC8 = edi;
    if (less) goto atC5CEC2;
    ebx = 0;
    if (arg3 != ebx) goto atC5CB29;
    arg3 = 0x3B9ACA00u;
atC5CB29:
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(ebp);
    edx = memory<u32>(ebp + 4);
    wordA0 = ecx;
    ecx = memory<u32>(ebp + 8);
    word9C = edx;
    edx = memory<u32>(ebp);
    word98 = ecx;
    ecx = memory<u32>(ebp + 4);
    word88 = edx;
    edx = memory<u32>(ebp + 8);
    word84 = ecx;
    word80 = edx;
    word78 = ebx;
    word74 = ebx;
    word7C = ebx;
    if (zero) goto atC5CB70;
    esi = entry - 0x7C;
    enter(c, entry - 0xC8, game::exe::fn::other::DYN_Vector4_SetCapacity_0040EEF0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x8C);  // DYN_Vector4_SetCapacity_0040EEF0
    ebx = word7C;
atC5CB70:
    eax = arg2;
    ecx = 0;
    word4 = ecx;
    edi = 0;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    word60 = ecx;
    word5C = ecx;
    word64 = edi;
    if (zero) goto atC5CBA8;
    esi = entry - 0x64;
    enter(c, entry - 0xC8, game::exe::fn::other::DYN_Vector4_SetCapacity_0040EEF0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0xBB);  // DYN_Vector4_SetCapacity_0040EEF0
    edi = word64;
    eax = arg2;
    ecx = 0;
atC5CBA8:
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    part<u8>(word4, 0) = u8(1);
    if (less || zero) goto atC5CE2C;
    ecx = ebp + 4;
    wordB0 = ecx;
    wordA8 = eax;
atC5CBC3:
    edx = word5C;
    if (word60 != edx) goto atC5CC2E;
    eax = edx;
    if (eax == 0) goto atC5CBD7;
    eax += eax;
    goto atC5CBDC;
atC5CBD7:
    eax = 0x10u;
atC5CBDC:
    ecx = 0;
    word5C = eax;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    esi = edi;
    ecx = 0 - ecx;
    ecx |= eax;
    wordCC = ecx;
    enter(c, entry - 0xCC, game::exe::fn::memory::takeBytes, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x118);  // operator_new
    { const u32 left = word60, right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    edi = eax;
    word64 = edi;
    if (less || zero) goto atC5CC21;
    edx = word60;
    ecx = esi;
    ecx -= edi;
atC5CC10:
    ebx = memory<u32>(ecx + eax);
    memory<u32>(eax) = ebx;
    eax += 4;
    edx -= 1;
    if (edx != 0) goto atC5CC10;
    ebx = word7C;
atC5CC21:
    if (esi == 0) goto atC5CC2E;
    wordCC = esi;
    enter(c, entry - 0xCC, game::exe::fn::crt::free, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x14B);  // _free_00bf6989
atC5CC2E:
    eax = word60;
    memory<u32>(edi + eax * 4) = 1;
    eax += 1;
    word60 = eax;
    eax = word74;
    if (word78 != eax) goto atC5CCAE;
    if (eax == 0) goto atC5CC52;
    eax += eax;
    goto atC5CC57;
atC5CC52:
    eax = 0x10u;
atC5CC57:
    ecx = 0;
    word74 = eax;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    esi = ebx;
    ecx = 0 - ecx;
    ecx |= eax;
    wordCC = ecx;
    enter(c, entry - 0xCC, game::exe::fn::memory::takeBytes, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x193);  // operator_new
    { const u32 left = word78, right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = eax;
    word7C = ebx;
    if (less || zero) goto atC5CCA1;
    edx = word78;
    ecx = esi;
    ecx -= ebx;
    goto atC5CC90;
atC5CC90:
    ebx = memory<u32>(ecx + eax);
    memory<u32>(eax) = ebx;
    eax += 4;
    edx -= 1;
    if (edx != 0) goto atC5CC90;
    ebx = word7C;
atC5CCA1:
    if (esi == 0) goto atC5CCAE;
    wordCC = esi;
    enter(c, entry - 0xCC, game::exe::fn::crt::free, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x1CB);  // _free_00bf6989
atC5CCAE:
    eax = word78;
    fpu.push(part<float>(word98, 0));
    ecx = wordB0;
    memory<u32>(ebx + eax * 4) = 0;
    { const u32 bits = memory<u32>(ecx + 4); x0 = {}; x0.u[0] = bits; }
    wordA4 = x0.u[0];
    fpu.push(part<float>(wordA4, 0));
    eax += 1;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    word78 = eax;
    wordAC = x0.u[0];
    if (carry || zero) goto atC5CCEB;
    { const u32 bits = word98; x2 = {}; x2.u[0] = bits; }
    goto atC5CCEE;
atC5CCEB:
    x2 = x0;
atC5CCEE:
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word9C, 0));
    word30 = x0.u[0];
    fpu.push(part<float>(word30, 0));
    word94 = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC5CD1A;
    { const u32 bits = word9C; x1 = {}; x1.u[0] = bits; }
    goto atC5CD1D;
atC5CD1A:
    x1 = x0;
atC5CD1D:
    { const u32 bits = memory<u32>(ecx - 4); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(wordA0, 0));
    word2C = x0.u[0];
    fpu.push(part<float>(word2C, 0));
    wordB4 = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC5CD48;
    { const u32 bits = wordA0; x0 = {}; x0.u[0] = bits; }
atC5CD48:
    fpu.push(part<float>(wordAC, 0));
    word48 = x0.u[0];
    eax = word48;
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    word44 = x1.u[0];
    fpu.push(part<float>(word80, 0));
    edx = word44;
    word40 = x2.u[0];
    wordA0 = eax;
    eax = word40;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    word9C = edx;
    word98 = eax;
    if (carry || zero) goto atC5CDA2;
    { const u32 bits = word80; x2 = {}; x2.u[0] = bits; }
    goto atC5CDA8;
atC5CDA2:
    { const u32 bits = wordB0; x2 = {}; x2.u[0] = bits; }
atC5CDA8:
    fpu.push(part<float>(word94, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu.push(part<float>(word84, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC5CDC6;
    { const u32 bits = word84; x1 = {}; x1.u[0] = bits; }
    goto atC5CDCC;
atC5CDC6:
    { const u32 bits = wordB0; x1 = {}; x1.u[0] = bits; }
atC5CDCC:
    fpu.push(part<float>(wordB4, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu.push(part<float>(word88, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC5CDEA;
    { const u32 bits = word88; x0 = {}; x0.u[0] = bits; }
    goto atC5CDF0;
atC5CDEA:
    { const u32 bits = wordB0; x0 = {}; x0.u[0] = bits; }
atC5CDF0:
    word70 = x0.u[0];
    edx = word70;
    word6C = x1.u[0];
    eax = word6C;
    word68 = x2.u[0];
    word88 = edx;
    edx = word68;
    ecx += 0xCu;
    { const u32 left = wordA8, right = 1, result = u32(left - right); wordA8 = result; zero = result == 0; }
    word84 = eax;
    word80 = edx;
    wordB0 = ecx;
    if (!zero) goto atC5CBC3;
atC5CE2C:
    fpu.push(part<float>(word88, 0));
    wordCC = ecx;
    fpu[0] = fpu.sub(fpu[0], part<float>(wordA0, 0));
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word9C, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word80, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word98, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    fpu.push(part<float>(word94, 0));
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    part<float>(wordCC, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_SqrtFloat, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x39D);  // Math_SqrtFloat
    ecx = arg2;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A318));
    eax = entry - 0x64;
    wordCC = eax;
    wordD0 = ecx;
    part<float>(wordA8, 0) = float(fpu.pop());
    wordD4 = ebp;
    edx = entry - 0x58;
    wordD8 = edx;
    enter(c, entry - 0xD8, game::exe::fn::ships::DYN_ConvexHull_SelectSimplex_00C58920, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x3BF);  // DYN_ConvexHull_SelectSimplex_00C58920
    esi = word58;
    if (esi != 0xFFFFFFFFu) goto atC5CEC9;
    if (edi == 0) goto atC5CEB5;
    wordCC = edi;
    enter(c, entry - 0xCC, game::exe::fn::crt::free, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x3D2);  // _free_00bf6989
atC5CEB5:
    if (ebx == 0) goto atC5CEC2;
    wordCC = ebx;
    enter(c, entry - 0xCC, game::exe::fn::crt::free, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x3DF);  // _free_00bf6989
atC5CEC2:
    eax = 0;
    goto atC5D536;
atC5CEC9:
    ebx = word54;
    eax = ebx + ebx * 2;
    fpu.push(memory<float>(ebp + eax * 4));
    eax = ebp + eax * 4;
    ecx = esi + esi * 2;
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + ecx * 4));
    ecx = ebp + ecx * 4;
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 4));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = word50;
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 8));
    edx = eax + eax * 2;
    eax = ebp + edx * 4;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(word94, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = word4C;
    fpu[0] = fpu.add(fpu[0], part<float>(wordAC, 0));
    eax = eax + eax * 2;
    eax = ebp + eax * 4;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], part<float>(wordB4, 0));
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(word94, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], part<float>(wordAC, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A348));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word94, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(wordAC, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0xC8, game::exe::fn::other::Mit_PoolAllocator_36_128_Allocate_004077F0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x4BB);  // Mit_PoolAllocator_36_128_Allocate_004077F0
    edi = eax;
    wordB4 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atC5CFBE;
    ecx = word4C;
    eax = word50;
    edx = ebx;
    enter(c, entry - 0xC8, game::exe::fn::ships::DYN_ConvexHull_AppendTriangle_004060E0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x4DC);  // DYN_ConvexHull_AppendTriangle_004060E0
    goto atC5CFC0;
atC5CFBE:
    eax = 0;
atC5CFC0:
    part<u8>(word4, 0) = u8(1);
    ecx = 2;
    edx = 3;
    memory<u32>(eax + 0xC) = ecx;
    edi = 1;
    memory<u32>(eax + 0x10) = edx;
    memory<u32>(eax + 0x14) = edi;
    enter(c, entry - 0xC8, game::exe::fn::other::Mit_PoolAllocator_36_128_Allocate_004077F0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x505);  // Mit_PoolAllocator_36_128_Allocate_004077F0
    edi = eax;
    wordB4 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atC5D008;
    ecx = word50;
    eax = word4C;
    edx = esi;
    enter(c, entry - 0xC8, game::exe::fn::ships::DYN_ConvexHull_AppendTriangle_004060E0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x526);  // DYN_ConvexHull_AppendTriangle_004060E0
    goto atC5D00A;
atC5D008:
    eax = 0;
atC5D00A:
    part<u8>(word4, 0) = u8(1);
    ecx = 3;
    edx = 2;
    memory<u32>(eax + 0xC) = ecx;
    edi = 0;
    memory<u32>(eax + 0x10) = edx;
    memory<u32>(eax + 0x14) = edi;
    enter(c, entry - 0xC8, game::exe::fn::other::Mit_PoolAllocator_36_128_Allocate_004077F0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x54C);  // Mit_PoolAllocator_36_128_Allocate_004077F0
    edi = eax;
    wordB4 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atC5D04D;
    edx = word4C;
    ecx = ebx;
    eax = esi;
    enter(c, entry - 0xC8, game::exe::fn::ships::DYN_ConvexHull_AppendTriangle_004060E0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x56B);  // DYN_ConvexHull_AppendTriangle_004060E0
    goto atC5D04F;
atC5D04D:
    eax = 0;
atC5D04F:
    part<u8>(word4, 0) = u8(1);
    ecx = 0;
    edx = 1;
    memory<u32>(eax + 0xC) = ecx;
    edi = 3;
    memory<u32>(eax + 0x10) = edx;
    memory<u32>(eax + 0x14) = edi;
    enter(c, entry - 0xC8, game::exe::fn::other::Mit_PoolAllocator_36_128_Allocate_004077F0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x591);  // Mit_PoolAllocator_36_128_Allocate_004077F0
    edi = eax;
    wordB4 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto atC5D092;
    edx = word50;
    ecx = esi;
    eax = ebx;
    enter(c, entry - 0xC8, game::exe::fn::ships::DYN_ConvexHull_AppendTriangle_004060E0, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x5B0);  // DYN_ConvexHull_AppendTriangle_004060E0
    goto atC5D094;
atC5D092:
    eax = 0;
atC5D094:
    part<u8>(word4, 0) = u8(1);
    ecx = 1;
    memory<u32>(eax + 0xC) = ecx;
    ecx = word4C;
    edx = 0;
    memory<u32>(eax + 0x10) = edx;
    edx = word50;
    edi = 2;
    memory<u32>(eax + 0x14) = edi;
    eax = word7C;
    memory<u32>(eax + ecx * 4) = 1;
    memory<u32>(eax + edx * 4) = 1;
    memory<u32>(eax + ebx * 4) = 1;
    ebx = 0;
    memory<u32>(eax + esi * 4) = 1;
    if (s32(memory<u32>(game::exe::var::data::data_109EA04)) <= s32(ebx)) goto atC5D19E;
    goto atC5D0F0;
atC5D0F0:
    eax = memory<u32>(game::exe::var::data::data_109EA00);
    edi = memory<u32>(eax + ebx * 4);
    eax = memory<u32>(edi + 8);
    ecx = eax + eax * 2;
    eax = ebp + ecx * 4;
    ecx = memory<u32>(edi + 4);
    edx = ecx + ecx * 2;
    ecx = ebp + edx * 4;
    edx = memory<u32>(edi);
    edx = edx + edx * 2;
    edx = ebp + edx * 4;
    esi = entry - 0x3C;
    enter(c, entry - 0xC8, game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x641);  // DYN_ConvexHull_TriangleNormal_00C48170
    ecx = arg2;
    eax = entry - 0x64;
    wordCC = eax;
    wordD0 = ecx;
    wordD4 = ebp;
    enter(c, entry - 0xD4, game::exe::fn::render::DYN_ConvexHull_StableSupportVertex_0040C790, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x654);  // DYN_ConvexHull_StableSupportVertex_0040C790
    ecx = memory<u32>(edi);
    memory<u32>(edi + 0x1C) = eax;
    eax = eax + eax * 2;
    fpu.push(memory<float>(ebp + eax * 4));
    eax = ebp + eax * 4;
    edx = ecx + ecx * 2;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + edx * 4));
    ecx = ebp + edx * 4;
    ebx += 1;
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 4));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 8));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word6C, 0));
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word70, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word68, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi + 0x20) = float(fpu.pop());
    if (s32(ebx) < s32(memory<u32>(game::exe::var::data::data_109EA04))) goto atC5D0F0;
atC5D19E:
    eax = arg3;
    eax -= 4;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    arg3 = eax;
    if (less || zero) goto atC5D50F;
atC5D1B7:
    fpu.push(part<float>(wordA8, 0));
    wordCC = ecx;
    part<float>(wordCC, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::ships::DYN_ConvexHull_SelectExtrudable_00C32860, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x6E4);  // DYN_ConvexHull_SelectExtrudable_00C32860
    if (eax == 0) goto atC5D50F;
    eax = memory<u32>(eax + 0x1C);
    ecx = word7C;
    memory<u32>(ecx + eax * 4) = 1;
    edi = memory<u32>(game::exe::var::data::data_109EA04);
    { const u32 result = u32(edi); zero = result == 0; }
    wordB0 = eax;
    if (zero) goto atC5D256;
    goto atC5D1F0;
atC5D1F0:
    edx = memory<u32>(game::exe::var::data::data_109EA00);
    edi -= 1;
    if (memory<u32>(edx + edi * 4) == 0) goto atC5D252;
    fpu.push(part<float>(wordA8, 0));
    eax = edx;
    esi = memory<u32>(eax + edi * 4);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(esi);
    edx = memory<u32>(esi + 4);
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    word50 = eax;
    eax = wordB0;
    wordCC = ecx;
    word58 = ecx;
    part<float>(wordCC, 0) = float(fpu.pop());
    ecx = eax + eax * 2;
    word54 = edx;
    ebx = ebp + ecx * 4;
    ecx = entry - 0x58;
    edx = ebp;
    enter(c, entry - 0xCC, game::exe::fn::ships::DYN_ConvexHull_PointAboveTriangle_00C51740, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x764);  // DYN_ConvexHull_PointAboveTriangle_00C51740
    if (eax == 0) goto atC5D252;
    edx = wordB0;
    wordCC = edx;
    enter(c, entry - 0xCC, game::exe::fn::ships::DYN_ConvexHull_ExtrudeTriangle_00C51480, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x772);  // DYN_ConvexHull_ExtrudeTriangle_00C51480
atC5D252:
    if (edi != 0) goto atC5D1F0;
atC5D256:
    eax = memory<u32>(game::exe::var::data::data_109EA04);
    { const u32 result = u32(eax); zero = result == 0; }
    wordA4 = eax;
    if (zero) goto atC5D405;
atC5D267:
    eax = wordA4;
    ecx = memory<u32>(game::exe::var::data::data_109EA00);
    eax -= 1;
    { const u32 left = memory<u32>(ecx + eax * 4), right = 0, result = u32(left - right); zero = result == 0; }
    wordA4 = eax;
    if (zero) goto atC5D3FA;
    edx = ecx;
    esi = memory<u32>(edx + eax * 4);
    eax = wordB0;
    if (memory<u32>(esi) == eax) goto atC5D29D;
    if (memory<u32>(esi + 4) == eax) goto atC5D29D;
    if (memory<u32>(esi + 8) != eax) goto atC5D405;
atC5D29D:
    fpu.push(part<float>(wordA8, 0));
    ecx = memory<u32>(esi + 4);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    edx = memory<u32>(esi + 8);
    edi = memory<u32>(esi);
    wordCC = ecx;
    part<float>(wordB4, 0) = float(fpu.pop());
    word6C = ecx;
    fpu.push(part<float>(wordB4, 0));
    word68 = edx;
    ebx = entry - 0x1C;
    part<float>(wordCC, 0) = float(fpu.pop());
    ecx = entry - 0x70;
    edx = ebp;
    word70 = edi;
    enter(c, entry - 0xCC, game::exe::fn::ships::DYN_ConvexHull_PointAboveTriangle_00C51740, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x7F9);  // DYN_ConvexHull_PointAboveTriangle_00C51740
    if (eax != 0) goto atC5D3DB;
    ecx = word68;
    eax = word6C;
    ecx = ecx + ecx * 2;
    fpu.push(memory<float>(ebp + ecx * 4));
    ecx = ebp + ecx * 4;
    eax = eax + eax * 2;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + eax * 4));
    eax = ebp + eax * 4;
    edx = edi + edi * 2;
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 4));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    ecx = ebp + edx * 4;
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    wordCC = ecx;
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 4));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 8));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word40, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word98, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word44, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(wordA0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word88, 0));
    fpu.push(part<float>(word80, 0));
    fpu.push(part<float>(wordA8, 0));
    memory<double>(entry - 0x94) = fpu.pop();
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    part<float>(wordCC, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_SqrtFloat, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x8E9);  // Math_SqrtFloat
    fpu.push(memory<double>(entry - 0x94));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC5D3FA;
atC5D3DB:
    eax = wordB0;
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(game::exe::var::data::data_109EA00);
    esi = memory<u32>(edx + ecx * 4);
    wordCC = eax;
    enter(c, entry - 0xCC, game::exe::fn::ships::DYN_ConvexHull_ExtrudeTriangle_00C51480, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x911);  // DYN_ConvexHull_ExtrudeTriangle_00C51480
    eax = memory<u32>(game::exe::var::data::data_109EA04);
    wordA4 = eax;
atC5D3FA:
    if (wordA4 != 0) goto atC5D267;
atC5D405:
    edi = memory<u32>(game::exe::var::data::data_109EA04);
    if (edi == 0) goto atC5D4F6;
atC5D413:
    ecx = memory<u32>(game::exe::var::data::data_109EA00);
    ebx = memory<u32>(ecx + edi * 4 - 4);
    edi -= 1;
    if (ebx == 0) goto atC5D4EE;
    if (s32(memory<u32>(ebx + 0x1C)) >= 0) goto atC5D4F6;
    eax = memory<u32>(ebx + 8);
    ecx = memory<u32>(ebx + 4);
    edx = eax + eax * 2;
    eax = ebp + edx * 4;
    edx = memory<u32>(ebx);
    ecx = ecx + ecx * 2;
    edx = edx + edx * 2;
    ecx = ebp + ecx * 4;
    edx = ebp + edx * 4;
    esi = entry - 0x28;
    enter(c, entry - 0xC8, game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x97B);  // DYN_ConvexHull_TriangleNormal_00C48170
    ecx = arg2;
    eax = entry - 0x64;
    wordCC = eax;
    wordD0 = ecx;
    wordD4 = ebp;
    enter(c, entry - 0xD4, game::exe::fn::render::DYN_ConvexHull_StableSupportVertex_0040C790, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0x98E);  // DYN_ConvexHull_StableSupportVertex_0040C790
    edx = word7C;
    memory<u32>(ebx + 0x1C) = eax;
    if (memory<u32>(edx + eax * 4) == 0) goto atC5D484;
    memory<u32>(ebx + 0x1C) = 0xFFFFFFFFu;
    goto atC5D4EE;
atC5D484:
    ecx = memory<u32>(ebx);
    edx = eax + eax * 2;
    fpu.push(memory<float>(ebp + edx * 4));
    eax = ebp + edx * 4;
    ecx = ecx + ecx * 2;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + ecx * 4));
    ecx = ebp + ecx * 4;
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 4));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word38, 0));
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word3C, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word34, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ebx + 0x20) = float(fpu.pop());
atC5D4EE:
    if (edi != 0) goto atC5D413;
atC5D4F6:
    eax = arg3;
    eax -= 1;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    arg3 = eax;
    if (!less && !zero) goto atC5D1B7;
atC5D50F:
    eax = word64;
    if (eax == 0) goto atC5D520;
    wordCC = eax;
    enter(c, entry - 0xCC, game::exe::fn::crt::free, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0xA3D);  // _free_00bf6989
atC5D520:
    eax = word7C;
    if (eax == 0) goto atC5D531;
    wordCC = eax;
    enter(c, entry - 0xCC, game::exe::fn::crt::free, game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0 + 0xA4E);  // _free_00bf6989
atC5D531:
    eax = 1;
atC5D536:
    ecx = wordC;
    edi = wordC8;
    esi = wordC4;
    ebp = wordC0;
    memory<u32>(x32::g_fs) = ecx;
    ebx = wordBC;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_BuildTriangles_00C5CAE0), "auto_physics", "DYN_ConvexHull_BuildTriangles", enter_C5CAE0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00C5CAE0 = &::game::xphysicsc57020b::enter_C5CAE0; extern "C" void k3_00C5CAE0(x32::Cpu& c) { k3a_00C5CAE0(c); }   // K3 direct target (batch 6: adapter of this module)
