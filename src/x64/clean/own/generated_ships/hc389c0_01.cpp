// by hand: fix_rest, 15.12.2026; the judge: proven
#include "hc389c0_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hc389c0 {
namespace {
// C389C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_C389C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word214 = memory<u32>(entry - 0x214), &word21C = memory<u32>(entry - 0x21C), &word220 = memory<u32>(entry - 0x220), &word228 = memory<u32>(entry - 0x228);
    u32 &word22C = memory<u32>(entry - 0x22C), &word234 = memory<u32>(entry - 0x234), &word238 = memory<u32>(entry - 0x238), &word23C = memory<u32>(entry - 0x23C);
    u32 &word240 = memory<u32>(entry - 0x240), &word244 = memory<u32>(entry - 0x244), &word248 = memory<u32>(entry - 0x248), &word24C = memory<u32>(entry - 0x24C);
    u32 &word250 = memory<u32>(entry - 0x250), &word254 = memory<u32>(entry - 0x254), &word258 = memory<u32>(entry - 0x258), &word25C = memory<u32>(entry - 0x25C);
    u32 &word260 = memory<u32>(entry - 0x260), &word264 = memory<u32>(entry - 0x264), &word268 = memory<u32>(entry - 0x268), &word26C = memory<u32>(entry - 0x26C);
    u32 &word270 = memory<u32>(entry - 0x270), &word274 = memory<u32>(entry - 0x274), &word278 = memory<u32>(entry - 0x278), &word27C = memory<u32>(entry - 0x27C);
    u32 &word280 = memory<u32>(entry - 0x280);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::DYN_ConvexHull_BuildVertexAdjacency_00C389C0;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word264 = ebx;
    ebx = arg1;
    word268 = ebp;
    word26C = esi;
    esi = ecx;
    ebp = 0;
    { const u32 left = ebx, right = memory<u32>(esi + 4), result = u32(left - right); carry = left < right; zero = result == 0; }
    word270 = edi;
    if (carry || zero) goto atC38A58;
    if (ebx <= memory<u32>(esi + 8)) goto atC38A58;
    eax = ebx;
    eax = eax << 4;
    word274 = eax;
    memory<u32>(esi + 8) = ebx;
    enter(c, entry - 0x274, game::exe::fn::memory::takeBytes, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x42);  // operator_new
    edi = 0;
    { const u32 left = memory<u32>(esi + 4), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    word258 = eax;
    if (carry || zero) goto atC38A43;
    edx = 0;
    ecx = eax;
atC38A14:
    if (ecx == ebp) goto atC38A35;
    eax = memory<u32>(esi);
    ebp = memory<u32>(eax + edx);
    eax += edx;
    memory<u32>(ecx) = ebp;
    ebp = memory<u32>(eax + 4);
    memory<u32>(ecx + 4) = ebp;
    ebp = memory<u32>(eax + 8);
    memory<u32>(ecx + 8) = ebp;
    eax = memory<u32>(eax + 0xC);
    memory<u32>(ecx + 0xC) = eax;
    ebp = 0;
atC38A35:
    edi += 1;
    edx += 0x10u;
    ecx += 0x10u;
    if (edi < memory<u32>(esi + 4)) goto atC38A14;
atC38A43:
    eax = memory<u32>(esi);
    if (eax == ebp) goto atC38A52;
    word274 = eax;
    enter(c, entry - 0x274, game::exe::fn::crt::free, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x8F);  // _free_00bf6989
atC38A52:
    ecx = word258;
    memory<u32>(esi) = ecx;
atC38A58:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi + 0x18) = x0.u[0];
    memory<u32>(esi + 0x1C) = x0.u[0];
    memory<u32>(esi + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A244); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x24) = x0.u[0];
    memory<u32>(esi + 0x28) = x0.u[0];
    memory<u32>(esi + 0x2C) = x0.u[0];
    if (less || zero) goto atC38B7E;
    ecx = arg2;
    edx = 0;
    ecx += 8;
    edi = ebx;
atC38AA0:
    ebp = memory<u32>(ecx - 8);
    eax = memory<u32>(esi);
    memory<u32>(edx + eax) = ebp;
    ebp = memory<u32>(ecx - 4);
    memory<u32>(edx + eax + 4) = ebp;
    ebp = memory<u32>(ecx);
    memory<u32>(edx + eax + 8) = ebp;
    fpu.push(memory<float>(ecx - 8));
    part<float>(word260, 0) = float(fpu.pop());
    fpu.push(part<float>(word260, 0));
    fpu.push(memory<float>(esi + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC38AD4;
    { const u32 bits = word260; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x18) = x0.u[0];
atC38AD4:
    fpu.push(memory<float>(ecx - 4));
    part<float>(word260, 0) = float(fpu.pop());
    fpu.push(part<float>(word260, 0));
    fpu.push(memory<float>(esi + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC38AF3;
    { const u32 bits = word260; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C) = x0.u[0];
atC38AF3:
    fpu.push(memory<float>(ecx));
    part<float>(word260, 0) = float(fpu.pop());
    fpu.push(part<float>(word260, 0));
    fpu.push(memory<float>(esi + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC38B11;
    { const u32 bits = word260; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x20) = x0.u[0];
atC38B11:
    fpu.push(memory<float>(ecx - 8));
    part<float>(word260, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x24));
    fpu.push(part<float>(word260, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC38B30;
    { const u32 bits = word260; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x24) = x0.u[0];
atC38B30:
    fpu.push(memory<float>(ecx - 4));
    part<float>(word260, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x28));
    fpu.push(part<float>(word260, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC38B4F;
    { const u32 bits = word260; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x28) = x0.u[0];
atC38B4F:
    fpu.push(memory<float>(ecx));
    part<float>(word260, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2C));
    fpu.push(part<float>(word260, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC38B6D;
    { const u32 bits = word260; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2C) = x0.u[0];
atC38B6D:
    edx += 0x10u;
    ecx += 0xCu;
    edi -= 1;
    if (edi != 0) goto atC38AA0;
    ebp = 0;
atC38B7E:
    word254 = ebp;
    word250 = ebp;
    word24C = ebp;
    { const u32 left = ebx, right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    word4 = ebp;
    if (carry || zero) goto atC38BD0;
    edx = ebx + ebx * 2;
    edx += edx;
    edx += edx;
    word274 = edx;
    word24C = ebx;
    enter(c, entry - 0x274, game::exe::fn::memory::takeBytes, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x1E6);  // operator_new
    { const u32 left = ebx, right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    word254 = eax;
    if (carry || zero) goto atC38BD0;
    ecx = ebx;
atC38BB3:
    if (eax == ebp) goto atC38BBF;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = ebp;
    memory<u32>(eax + 8) = ebp;
atC38BBF:
    eax += 0xCu;
    ecx -= 1;
    if (ecx != 0) goto atC38BB3;
    goto atC38BD0;
atC38BD0:
    word274 = 0x200u;
    eax = entry - 0x210;
    word278 = ebp;
    word27C = eax;
    word250 = ebx;
    enter(c, entry - 0x27C, game::exe::fn::other::memset, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x224);  // _memset
    word10 = ebp;
    word248 = ebp;
    word244 = ebp;
    edi = arg3;
    ecx = edi + edi;
    part<u8>(word4, 0) = u8(3);
    word280 = ecx;
    word240 = edi;
    enter(c, entry - 0x280, game::exe::fn::memory::takeBytes, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x24F);  // operator_new
    { const u32 left = edi, right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    word23C = eax;
    word248 = eax;
    if (carry || zero) goto atC38C2F;
    ecx = edi;
atC38C20:
    if (eax == ebp) goto atC38C27;
    memory<u16>(eax) = u16(u16(ebp));
atC38C27:
    eax += 2;
    ecx -= 1;
    if (ecx != 0) goto atC38C20;
atC38C2F:
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word244 = edi;
    word25C = ebp;
    if (less || zero) goto atC38DA1;
    edx = arg4;
    edx += 8;
    word258 = edx;
    ecx = ecx;
atC38C50:
    eax = word258;
    edi = memory<u32>(eax - 4);
    ebp = memory<u32>(eax - 8);
    eax = memory<u32>(eax);
    word260 = eax;
    ebx = edi;
    eax = ebp;
    ecx = entry - 0x254;
    enter(c, entry - 0x270, game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x2AD);  // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    ebx = ebp;
    eax = edi;
    ecx = entry - 0x254;
    enter(c, entry - 0x270, game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x2BA);  // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    ebx = word260;
    eax = ebp;
    ecx = entry - 0x254;
    enter(c, entry - 0x270, game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x2C9);  // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    eax = word260;
    ebx = ebp;
    ecx = entry - 0x254;
    enter(c, entry - 0x270, game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x2D8);  // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    ebx = word260;
    eax = edi;
    ecx = entry - 0x254;
    enter(c, entry - 0x270, game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x2E7);  // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    eax = word260;
    ebx = edi;
    ecx = entry - 0x254;
    enter(c, entry - 0x270, game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x2F6);  // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    { const u16 left = u16(ebp), right = u16(edi), result = u16(left - right); carry = left < right; }
    word22C = 0;
    if (!carry) goto atC38CCF;
    part<u16>(word234, 0) = u16(u16(ebp));
    part<u16>(word234, 2) = u16(u16(edi));
    goto atC38CD9;
atC38CCF:
    part<u16>(word234, 2) = u16(u16(ebp));
    part<u16>(word234, 0) = u16(u16(edi));
atC38CD9:
    eax = word260;
    ecx = 0;
    { const u16 left = u16(ebp), right = u16(eax), result = u16(left - right); carry = left < right; }
    word220 = ecx;
    if (!carry) goto atC38CF4;
    part<u16>(word228, 0) = u16(u16(ebp));
    part<u16>(word228, 2) = u16(u16(eax));
    goto atC38CFE;
atC38CF4:
    part<u16>(word228, 2) = u16(u16(ebp));
    part<u16>(word228, 0) = u16(u16(eax));
atC38CFE:
    { const u16 left = u16(edi), right = u16(eax), result = u16(left - right); carry = left < right; }
    word214 = ecx;
    if (!carry) goto atC38D13;
    part<u16>(word21C, 0) = u16(u16(edi));
    part<u16>(word21C, 2) = u16(u16(eax));
    goto atC38D1D;
atC38D13:
    part<u16>(word21C, 2) = u16(u16(edi));
    part<u16>(word21C, 0) = u16(u16(eax));
atC38D1D:
    ebp = entry - 0x22C;
    word260 = 3;
    edi = 1;
    edi = edi;
atC38D30:
    ecx = entry - 0x210;
    ebx = ebp - 8;
    word274 = ecx;
    ecx = ebx;
    eax = entry - 0x238;
    enter(c, entry - 0x274, game::exe::fn::other::DYN_EdgeHashMap_Find_00407A50, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x383);  // DYN_EdgeHashMap_Find_00407A50
    eax = word238;
    if (eax == 0) goto atC38D5D;
    edx = memory<u32>(eax + 8);
    setWord(ecx, part<u16>(word25C, 0));
    memory<u16>(eax + edx * 2 + 4) = u16(u16(ecx));
    memory<u32>(eax + 8) += edi;
    goto atC38D7C;
atC38D5D:
    edx = memory<u32>(ebp);
    setWord(eax, part<u16>(word25C, 0));
    memory<u16>(ebp + edx * 2 - 4) = u16(u16(eax));
    memory<u32>(ebp) += 1;
    edi = entry - 0x210;
    enter(c, entry - 0x270, game::exe::fn::other::DYN_EdgeHashMap_FindOrInsert_00407AF0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x3B7);  // DYN_EdgeHashMap_FindOrInsert_00407AF0
    edi = 1;
atC38D7C:
    ebp += 0xCu;
    { const u32 left = word260, right = edi, result = u32(left - right); word260 = result; zero = result == 0; }
    if (!zero) goto atC38D30;
    eax = word25C;
    word258 += 0xCu;
    eax += edi;
    { const u32 left = eax, right = arg3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word25C = eax;
    if (less) goto atC38C50;
atC38DA1:
    eax = arg3;
    ebp = arg1;
    ebx = ebp + eax * 2;
    ebx += eax;
    edi = 0;
    if (ebx <= memory<u32>(esi + 0x10)) goto atC38E36;
    if (ebx <= memory<u32>(esi + 0x14)) goto atC38E13;
    ecx = ebx + ebx;
    word274 = ecx;
    memory<u32>(esi + 0x14) = ebx;
    enter(c, entry - 0x274, game::exe::fn::memory::takeBytes, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x40D);  // operator_new
    ebp = eax;
    eax = 0;
    if (memory<u32>(esi + 0x10) <= eax) goto atC38DF9;
    ecx = ebp;
    goto atC38DE0;
atC38DE0:
    if (ecx == 0) goto atC38DEE;
    edx = memory<u32>(esi + 0xC);
    setWord(edx, memory<u16>(edx + eax * 2));
    memory<u16>(ecx) = u16(u16(edx));
atC38DEE:
    eax += 1;
    ecx += 2;
    if (eax < memory<u32>(esi + 0x10)) goto atC38DE0;
atC38DF9:
    eax = memory<u32>(esi + 0xC);
    if (eax == 0) goto atC38E09;
    word274 = eax;
    enter(c, entry - 0x274, game::exe::fn::crt::free, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x446);  // _free_00bf6989
atC38E09:
    memory<u32>(esi + 0xC) = ebp;
    ebp = arg1;
atC38E13:
    eax = memory<u32>(esi + 0x10);
    if (eax >= ebx) goto atC38E36;
    ebx = ebx;
atC38E20:
    ecx = memory<u32>(esi + 0xC);
    ecx = ecx + eax * 2;
    if (ecx == 0) goto atC38E2F;
    memory<u16>(ecx) = u16(0);
atC38E2F:
    eax += 1;
    if (eax < ebx) goto atC38E20;
atC38E36:
    { const u32 result = u32(ebp); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esi + 0x10) = ebx;
    if (less || zero) goto atC38E97;
    edx = word254;
    word258 = 0;
    word25C = ebp;
    ecx = ecx;
atC38E50:
    eax = memory<u32>(esi);
    ecx = word258;
    memory<u16>(ecx + eax + 0xC) = u16(u16(edi));
    ecx = memory<u32>(edx + 4);
    eax = memory<u32>(esi + 0xC);
    memory<u16>(eax + edi * 2) = u16(u16(ecx));
    edi += 1;
    eax = 0;
    if (s32(ecx) <= 0) goto atC38E88;
    edi = edi;
atC38E70:
    ebx = memory<u32>(edx);
    setWord(ebx, memory<u16>(ebx + eax * 2));
    ebp = memory<u32>(esi + 0xC);
    memory<u16>(ebp + edi * 2) = u16(u16(ebx));
    eax += 1;
    edi += 1;
    if (s32(eax) < s32(ecx)) goto atC38E70;
atC38E88:
    word258 += 0x10u;
    edx += 0xCu;
    { const u32 left = word25C, right = 1, result = u32(left - right); word25C = result; zero = result == 0; }
    if (!zero) goto atC38E50;
atC38E97:
    ebp |= 0xFFFFFFFFu;
    ebx = ebx;
atC38EA0:
    eax |= 0xFFFFFFFFu;
    word25C = eax;
atC38EA7:
    ebx |= 0xFFFFFFFFu;
    ebx = ebx;
atC38EB0:
    if (ebp != 0) goto atC38EBC;
    if (eax != 0) goto atC38EBC;
    if (ebx == 0) goto atC38EFD;
atC38EBC:
    x0.f[0] = float(s32(ebp));
    word248 = x0.u[0];
    x0.f[0] = float(s32(word25C));
    word244 = x0.u[0];
    x0.f[0] = float(s32(ebx));
    word274 = esi;
    edi = entry - 0x248;
    word240 = x0.u[0];
    enter(c, entry - 0x274, game::exe::fn::render::DYN_ConvexHull_SupportVertex_00C35BF0, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x526);  // DYN_ConvexHull_SupportVertex_00C35BF0
    ecx = word25C;
    ecx = ecx + ebp * 2;
    ecx += ebp;
    edx = ebx + ecx * 2;
    edx += ecx;
    memory<u16>(esi + edx * 2 + 0x4A) = u16(u16(eax));
    eax = word25C;
atC38EFD:
    ebx += 1;
    if (s32(ebx) <= 1) goto atC38EB0;
    eax += 1;
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word25C = eax;
    if (less || zero) goto atC38EA7;
    ebp += 1;
    if (s32(ebp) <= 1) goto atC38EA0;
    eax = word23C;
    if (eax == 0) goto atC38F2A;
    word274 = eax;
    enter(c, entry - 0x274, game::exe::fn::crt::free, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x567);  // _free_00bf6989
atC38F2A:
    eax = entry - 0x210;
    word274 = eax;
    enter(c, entry - 0x274, game::exe::fn::other::DYN_EdgeHashMap_Clear_00408340, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x574);  // DYN_EdgeHashMap_Clear_00408340
    ebx = word254;
    if (ebx == 0) goto atC38F70;
    edi = arg1;
    { const u32 result = u32(edi); carry = false; zero = result == 0; }
    if (carry || zero) goto atC38F67;
    esi = ebx;
atC38F50:
    eax = memory<u32>(esi);
    if (eax == 0) goto atC38F5F;
    word274 = eax;
    enter(c, entry - 0x274, game::exe::fn::crt::free, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x59C);  // _free_00bf6989
atC38F5F:
    esi += 0xCu;
    edi -= 1;
    if (edi != 0) goto atC38F50;
atC38F67:
    word274 = ebx;
    enter(c, entry - 0x274, game::exe::fn::crt::free, game::exe::fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0 + 0x5AD);  // _free_00bf6989
atC38F70:
    ecx = wordC;
    edi = word270;
    esi = word26C;
    ebp = word268;
    ebx = word264;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0), "auto_ships", "DYN_ConvexHull_BuildVertexAdjacency", enter_C389C0},
};
extern "C" const x32::Fn k3a_00C389C0 = enter_C389C0; extern "C" void k3_00C389C0(x32::Cpu& c) { k3a_00C389C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
