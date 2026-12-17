// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h41a200_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h41a200 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 41A200
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_41A200(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    x0 = {};
    word48 = ebx;
    word4C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    word50 = edi;
    edi = memory<u32>(esi);
    edx = ecx + eax * 4;
    { const u32 left = edi, right = edx, result = u32(left - right); zero = result == 0; }
    word3C = x0.u[0];
    if (zero) goto at41A4CE;
    word54 = ebp;
at41A224:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at41A22F;
    edx = memory<u32>(esi);
    goto at41A245;
at41A22F:
    if (edi != memory<u32>(esi)) goto at41A240;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    eax = edx + ecx * 4;
    eax += 0xFFFFFFFCu;
    goto at41A243;
at41A240:
    eax = edi - 4;
at41A243:
    edx = eax;
at41A245:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at41A250;
    ecx = memory<u32>(esi);
    goto at41A270;
at41A250:
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    ecx = eax + ecx * 4;
    ecx += 0xFFFFFFFCu;
    if (edi == ecx) goto at41A26E;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    ecx = eax + ecx * 4;
    if (edi == ecx) goto at41A26E;
    eax = edi + 4;
at41A26E:
    ecx = eax;
at41A270:
    eax = memory<u32>(edx);
    fpu.push(memory<float>(eax));
    ebx = memory<u32>(edi);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    eax = memory<u32>(ecx);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    ecx = entry - 0x20;
    part<float>(word2C, 0) = float(fpu.pop());
    wordC = x0.u[0];
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    enter(c, entry - 0x54, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding + 0xC6);  // Vector2f_ReciprocalLength
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu.push(part<float>(word40, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C, 0));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word30, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word2C, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word40, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at41A339;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    part<float>(word40, 0) = float(fpu.pop());
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    goto at41A33E;
at41A339:
    x0 = {};
     fpu.drop();
at41A33E:
    memory<u32>(ebx + 0x18) = x0.u[0];
    eax = memory<u32>(edi);
    fpu.push(memory<float>(eax + 0x18));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu.push(part<float>(word40, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word34, 0), fpu[0]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    memory<float>(eax + 8) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    memory<float>(eax + 0xC) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word28, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at41A3A9;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word40, 0) = float(fpu.pop());
    goto at41A3AB;
at41A3A9:
     fpu.drop();
at41A3AB:
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word38, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at41A3E2;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
at41A3E2:
    fpu.push(part<float>(word40, 0));
    part<float>(word58, 0) = float(fpu.pop());
    part<float>(word5C, 0) = float(fpu.pop());
    enter(c, entry - 0x5C, game::exe::fn::math::turnBetween, game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding + 0x1F5);  // Math_SubtractWrappedAngle
    edx = memory<u32>(edi);
    memory<float>(edx + 0x1C) = float(fpu.pop());
    eax = memory<u32>(edi);
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word38, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word34, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    memory<float>(eax + 0x10) = float(fpu.pop());
    ecx = memory<u32>(edi);
    fpu.push(part<float>(word38, 0));
    fpu[0] = -fpu[0];
    memory<float>(ecx + 0x14) = float(fpu.pop());
    ebp = memory<u32>(edi);
    ebx = ebp + 0x10;
    ecx = ebx;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding + 0x232);  // Vector2f_ReciprocalLength
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    edi += 4;
    fpu.push(part<float>(word40, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 4));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    memory<float>(ebx + 4) = float(fpu.pop());
    edx = memory<u32>(esi + 4);
    fpu.push(memory<float>(ebp + 0x1C));
    eax = memory<u32>(esi);
    fpu[0] = fpu.add(fpu[0], part<float>(word3C, 0));
    ecx = eax + edx * 4;
    { const u32 left = edi, right = ecx, result = u32(left - right); zero = result == 0; }
    part<float>(word3C, 0) = float(fpu.pop());
    if (!zero) goto at41A224;
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    ebp = word54;
    if (carry || zero) goto at41A4CE;
    if (part<u8>(arg1, 0) == 0) goto at41A4C3;
    eax = memory<u32>(esi + 4);
    eax -= 1;
    ecx = 0;
    if (s32(eax) <= 0) goto at41A4BA;
    goto at41A4A0;
at41A4A0:
    edx = memory<u32>(esi);
    ebx = memory<u32>(edx + eax * 4);
    edi = memory<u32>(edx + ecx * 4);
    memory<u32>(edx + ecx * 4) = ebx;
    edx = memory<u32>(esi);
    memory<u32>(edx + eax * 4) = edi;
    ecx += 1;
    eax -= 1;
    if (s32(eax) > s32(ecx)) goto at41A4A0;
at41A4BA:
    word54 = 0;
    ecx = esi;
    enter(c, entry - 0x54, game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding, game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding + 0x2C3);  // AvoidZone_DeriveCornerGeometryAndWinding
at41A4C3:
    edi = word50;
    esi = word4C;
    setLow(eax, 0);
    ebx = word48;
    c.esp = entry + 8; return;
at41A4CE:
    edi = word50;
    esi = word4C;
    setLow(eax, 1);
    ebx = word48;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding), "auto_ai", "AvoidZone_DeriveCornerGeometryAndWinding", enter_41A200},
};
extern "C" const x32::Fn k3a_0041A200 = enter_41A200; extern "C" void k3_0041A200(x32::Cpu& c) { k3a_0041A200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
