// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h811180_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h811180 {
namespace {
// 811180
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_811180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    eax = arg1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    word38 = ebx;
    word30 = x0.u[0];
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word2C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word2C, 0));
    word3C = esi;
    esi = ecx;
    word28 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word28, 0));
    eax = memory<u32>(esi + 0xF98);
    word40 = edi;
    edi |= 0xFFFFFFFFu;
    word24 = x0.u[0];
    fpu.push(part<float>(word24, 0));
    ecx = eax + 0x27;
    ebx = edi + 3;
    word1C = ecx;
    word44 = ebp;
at8111DA:
    eax = ecx + 1;
    edx = u32(s32(eax) >> 31);
    ebp = 0x28u;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    eax = edx + edx * 2;
    fpu.push(memory<float>(esi + eax * 8 + 0xBD8));
    eax = esi + eax * 8 + 0xBD8;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word8, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at811263;
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    edi = ebx - 2;
at811263:
    eax = ecx;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    edx = edx + edx * 2;
    fpu.push(memory<float>(esi + edx * 8 + 0xBD8));
    eax = esi + edx * 8 + 0xBD8;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word8, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at8112E6;
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    edi = ebx - 1;
at8112E6:
    eax = ecx - 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    eax = edx + edx * 2;
    fpu.push(memory<float>(esi + eax * 8 + 0xBD8));
    eax = esi + eax * 8 + 0xBD8;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word8, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at811369;
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    edi = ebx;
at811369:
    eax = ecx - 2;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    edx = edx + edx * 2;
    fpu.push(memory<float>(esi + edx * 8 + 0xBD8));
    eax = esi + edx * 8 + 0xBD8;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word8, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at8113ED;
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    edi = ebx + 1;
at8113ED:
    eax = ecx - 3;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    eax = edx + edx * 2;
    fpu.push(memory<float>(esi + eax * 8 + 0xBD8));
    eax = esi + eax * 8 + 0xBD8;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word8, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at811471;
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    edi = ebx + 2;
at811471:
    ebx += 5;
    edx = ebx - 2;
    ecx -= 5;
    if (s32(edx) < s32(ebp)) goto at8111DA;
    { const u32 result = u32(edi); zero = result == 0; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    if (!zero) goto at811494;
     fpu.drop();
    ecx = edi + 1;
    goto at811587;
at811494:
    if (edi != 0x27u) goto at8114A5;
    ecx = edi;
     fpu.drop();
    edi = ecx - 1;
    goto at811587;
at8114A5:
    ecx = memory<u32>(esi + 0xF98);
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx -= edi;
    eax = ecx + 0x27;
    edx = u32(s32(eax) >> 31);
    ebx = ebp;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebx); eax = u32(number / by); edx = u32(number % by); }
    eax = edx + edx * 2;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + eax * 8 + 0xBD8));
    edx = arg1;
    eax = esi + eax * 8 + 0xBD8;
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 4));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 8));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    eax = ecx + 0x29;
    edx = u32(s32(eax) >> 31);
    ecx = ebx;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    part<float>(word4, 0) = float(fpu.pop());
    edx = edx + edx * 2;
    fpu.push(memory<float>(esi + edx * 8 + 0xBD8));
    eax = esi + edx * 8 + 0xBD8;
    fpu[3] = fpu.sub(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 4));
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    { const double copy = fpu[5]; fpu.push(copy); }
    fpu[6] = fpu.mul(fpu[6], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[5] = fpu.add(fpu[5], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at811582;
    ecx = edi + 1;
    goto at811587;
at811582:
    ecx = edi;
    edi -= 1;
at811587:
    ebx = memory<u32>(esi + 0xF98);
    eax = ebx;
    eax -= ecx;
    eax += 0x28u;
    edx = u32(s32(eax) >> 31);
    ecx = ebp;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    eax = ebx;
    eax -= edi;
    eax += 0x28u;
    ebx = ebp;
    edx = edx + edx * 2;
    ecx = esi + edx * 8 + 0xBD8;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebx); eax = u32(number / by); edx = u32(number % by); }
    eax = edx + edx * 2;
    fpu.push(memory<float>(esi + eax * 8 + 0xBD8));
    eax = esi + eax * 8 + 0xBD8;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 4));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 8));
    ecx = entry - 0xC;
    part<float>(word4, 0) = float(fpu.pop());
    enter(c, entry - 0x44, game::exe::fn::math::normalize, game::exe::fn::ocean::BSP_Unit_DecomposeAgainstWake + 0x463);  // Geometry_NormalizeVectorWithFloor
    ecx = memory<u32>(esi + 0xF98);
    eax = ecx;
    eax -= edi;
    eax += 0x28u;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebx); eax = u32(number / by); edx = u32(number % by); }
    edx = edx + edx * 2;
    fpu.push(memory<float>(esi + edx * 8 + 0xBD8));
    eax = esi + edx * 8 + 0xBD8;
    fpu[0] = fpu.sub(fpu[0], part<float>(word2C, 0));
    edx = edi + 1;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], part<float>(word28, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = 0;
    { const u32 left = edx, right = 4, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    fpu[0] = fpu.sub(fpu[0], part<float>(word24, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word8, 0));
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word24, 0) = float(fpu.pop());
    if (less) goto at8116F1;
    ecx = word1C;
    ebx = edi + 1;
    ebx = ebx >> 2;
    eax = ebx * 4;
    word1C = eax;
at81167F:
    eax = ecx + 1;
    edx = u32(s32(eax) >> 31);
    ebp = 0x28u;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    eax = ecx;
    edx += 0x7Fu;
    edx = edx + edx * 2;
    fpu.push(memory<float>(esi + edx * 8));
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    edx += 0x7Fu;
    eax = edx + edx * 2;
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + eax * 8));
    eax = ecx - 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    eax = ecx - 2;
    ecx -= 4;
    edx += 0x7Fu;
    edx = edx + edx * 2;
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + edx * 8));
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    edx += 0x7Fu;
    { const u32 left = ebx, right = 1, result = u32(left - right); ebx = result; zero = result == 0; }
    eax = edx + edx * 2;
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + eax * 8));
    part<float>(arg1, 0) = float(fpu.pop());
    if (!zero) goto at81167F;
    ecx = memory<u32>(esi + 0xF98);
    eax = word1C;
at8116F1:
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ebp = word44;
    if (!less && !zero) goto at811723;
    ecx -= eax;
    edi -= eax;
    ecx += 0x28u;
    edi += 1;
at811700:
    eax = ecx;
    edx = u32(s32(eax) >> 31);
    ebx = 0x28u;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebx); eax = u32(number / by); edx = u32(number % by); }
    ecx -= 1;
    edx += 0x7Fu;
    { const u32 left = edi, right = 1, result = u32(left - right); edi = result; zero = result == 0; }
    edx = edx + edx * 2;
    fpu.push(memory<float>(esi + edx * 8));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    if (!zero) goto at811700;
at811723:
    x0 = {};
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    edi = word40;
    { const double copy = fpu[1]; fpu.push(copy); }
    esi = word3C;
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    ebx = word38;
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at81174D;
    word30 = 0xFFFFFFFFu;
    goto at811768;
at81174D:
    { const u32 bits = word20; x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word30 = 1;
    if (!carry && !zero) goto at811768;
    word30 = 0;
at811768:
    fpu.push(part<float>(word24, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    part<float>(word14, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[1]);
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word1C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at8117E9;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    part<float>(word20, 0) = float(fpu.pop());
    goto at8117F1;
at8117E9:
     fpu.drop();
    word20 = x0.u[0];
at8117F1:
    fpu.push(part<s32>(word30, 0));
    eax = arg2;
    ecx = arg3;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], part<float>(word20, 0));
    memory<float>(eax) = float(fpu.pop());
    memory<u32>(ecx) = x0.u[0];
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_Unit_DecomposeAgainstWake), "auto_ocean", "Unit_DecomposeAgainstWake", enter_811180},
};
extern "C" const x32::Fn k3a_00811180 = enter_811180; extern "C" void k3_00811180(x32::Cpu& c) { k3a_00811180(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
