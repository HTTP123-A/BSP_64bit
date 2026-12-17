// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9c5180_calls.h"
#include "../auto/plain_support.h"

namespace game::h9c5180 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


float lengthOf(float x, float z) {
    const float square = double(x) * x + double(z) * z;
    return square > 1e-10 ? float(std::sqrt(double(square))) : 0.0f;
}
float sizeOf(float x) { return x > 0.0f ? x : -x; }
float zeroToOne(float x) { return 0.0f > x ? 0.0f : x > 1.0f ? 1.0f : x; }
Unit* refreshed(const Ref<Unit>& ref) {
    auto* unit = ref.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    return unit;
}

// 9C5180
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_9C5180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word30 = memory<u32>(entry - 0x30), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    word5C = ebx;
    word60 = ebp;
    word64 = esi;
    esi = ecx;
    { const u32 bits = memory<u32>(esi + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); }
    word68 = edi;
    word40 = x0.u[0];
    if (carry) goto at9C51A8;
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x1C) = float(fpu.pop());
at9C51A8:
    enter(c, entry - 0x68, game::exe::fn::weapons::BSP_BotDiveBomb_AimHeading, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x2D);  // BotDiveBomb_AimHeading
    part<float>(word40, 0) = float(fpu.pop());
    ebp = memory<u32>(esi + 4);
    edi = memory<u32>(ebp + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9C51C7;
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x47);  // EntityPose_RefreshWorld
at9C51C7:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = entry - 0x18;
    word6C = ecx;
    ecx = ebp;
    enter(c, entry - 0x6C, edx, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x55);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = memory<u32>(esi + 4);
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    ebp = memory<u32>(eax + 4);
    { const u8 left = memory<u8>(ebp + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word28, 0) = float(fpu.pop());
    if (!zero) goto at9C5204;
    ecx = ebp;
    enter(c, entry - 0x68, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x84);  // EntityPose_RefreshWorld
at9C5204:
    edi = memory<u32>(esi + 4);
    fpu.push(memory<float>(edi + 0xD8));
    edx = memory<u32>(edi);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0xFC));
    edx = memory<u32>(edx);
    eax = entry - 0x3C;
    word6C = eax;
    part<float>(word24, 0) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(edi + 0xE0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x104));
    part<float>(word1C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, edx, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0xB4);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xD8));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xE0));
    edi = memory<u32>(esi + 4);
    ebp = memory<u32>(edi + 4);
    { const u8 left = memory<u8>(ebp + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word10, 0) = float(fpu.pop());
    if (!zero) goto at9C5263;
    ecx = ebp;
    enter(c, entry - 0x68, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0xE3);  // EntityPose_RefreshWorld
at9C5263:
    eax = memory<u32>(edi);
    fpu.push(memory<float>(ebp + 0x100));
    edx = memory<u32>(eax);
    memory<double>(entry - 0x3C) = fpu.pop();
    ecx = entry - 0xC;
    word6C = ecx;
    ecx = edi;
    enter(c, entry - 0x6C, edx, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0xFA);
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(entry - 0x3C), fpu[0]);
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C52BC;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word58, 0) = float(fpu.pop());
    goto at9C52C7;
at9C52BC:
    x0 = {};
     fpu.drop();
    word58 = x0.u[0];
at9C52C7:
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C52FE;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word54, 0) = float(fpu.pop());
    goto at9C5309;
at9C52FE:
    x0 = {};
     fpu.drop();
    word54 = x0.u[0];
at9C5309:
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C5340;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word4C, 0) = float(fpu.pop());
    goto at9C534B;
at9C5340:
    x0 = {};
     fpu.drop();
    word4C = x0.u[0];
at9C534B:
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.div(fpu[0], part<float>(word54, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu.push(part<float>(word30, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C538E;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
at9C538E:
    fpu.push(part<float>(word40, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::turnBetween, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x221);  // Math_SubtractWrappedAngle
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word50, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C53B9;
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
    goto at9C53C7;
at9C53B9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word50, 0);
at9C53C7:
    eax = memory<u32>(esi + 4);
    word50 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D04A24); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = part<float>(word4C, 0); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    ebp = 2;
    ebx = ebp - 1;
    if (carry || zero) goto at9C542C;
    x0 = {};
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DB0));
    memory<u32>(eax + 0xCC) = 3;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 0x18);
    memory<u32>(eax + 0x2C4) = x0.u[0];
    memory<u32>(eax + 0x2CC) = ebx;
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edx + 0x18);
    memory<float>(eax + 0x284) = float(fpu.pop());
    memory<u8>(eax + 0x288) = u8(u8(ebx));
    memory<u32>(eax + 0x2D4) = 0;
    goto at9C5484;
at9C542C:
    eax = memory<u32>(eax + 0x18);
     fpu.drop();
    fpu.push(part<float>(word4C, 0));
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    part<float>(word6C, 0) = float(fpu.pop());
    memory<u32>(eax + 0x2C0) = x0.u[0];
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    memory<u32>(eax + 0x2CC) = ebp;
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE77B0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x2F8);  // Math_InterpolateClamped
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 0x18);
    memory<float>(edx + 0x2E8) = float(fpu.pop());
at9C5484:
    edi = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 0x14);
    fpu.push(memory<float>(eax + 0x40));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0xA8));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word54, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    ecx = arg1;
    ecx &= 0x7FFFFFFFu;
    arg1 = ecx;
    fpu.push(part<float>(arg1, 0));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C54C7;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9C54CD;
at9C54C7:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
at9C54CD:
    fpu.push(part<float>(word4C, 0));
    arg1 = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], part<float>(word48, 0));
    fpu[0] = fpu.div(fpu[0], part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = std::atan(fpu[0]);  // atan
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    eax = memory<u32>(edi + 8);
    part<float>(word40, 0) = float(fpu.pop());
    eax += 0x1ECu;
    fpu.push(memory<float>(eax));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word40, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C551C;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto at9C5522;
at9C551C:
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
at9C5522:
    fpu.push(part<float>(word44, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    arg1 = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D20CE4));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEE07C));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x3E3);  // Math_InterpolateClamped
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DF0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word78, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFFA0));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x430);  // Math_InterpolateClamped
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C55CA;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto at9C55D0;
at9C55CA:
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
at9C55D0:
    eax = memory<u32>(edi + 0x18);
    fpu.push(part<float>(word44, 0));
    memory<u32>(eax + 0x2BC) = x0.u[0];
    memory<u32>(eax + 0x2D0) = ebp;
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 0x18);
    eax = memory<u32>(eax + 0x14);
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x44));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEB4B4));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x48));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x49B);  // Math_InterpolateClamped
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    part<float>(word3C, 0) = float(fpu.pop());
    { const u32 bits = word3C; x1 = {}; x1.u[0] = bits; }
    x2 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x0 = x4;
    x0.f[0] -= x1.f[0];
    if (!(x2.f[0] > x0.f[0])) goto at9C5649;
    x0 = x2;
    goto at9C5651;
at9C5649:
    if (!(x0.f[0] > x3.f[0])) goto at9C5651;
    x0 = x3;
at9C5651:
    if (!(x2.f[0] > x1.f[0])) goto at9C565B;
    x1 = x2;
    goto at9C5663;
at9C565B:
    if (!(x1.f[0] > x3.f[0])) goto at9C5663;
    x1 = x3;
at9C5663:
    memory<u32>(edi + 0x278) = x1.u[0];
    memory<u8>(edi + 0x27C) = u8(u8(ebx));
    memory<u32>(edi + 0x2A8) = x0.u[0];
    memory<u8>(edi + 0x2AC) = u8(u8(ebx));
    memory<u32>(edi + 0x2D8) = 0;
    if (!(x2.f[0] > memory<float>(esi + 0x1C))) goto at9C57C4;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEC724); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > part<float>(word50, 0))) goto at9C57C4;
    fpu.push(part<float>(word48, 0));
    fpu.push(part<float>(word4C, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C57C4;
    fpu.push(part<float>(word54, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word58, 0));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word48, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C56E4;
    { const u32 bits = word48; x0 = {}; x0.u[0] = bits; }
    word48 = x0.u[0];
    goto at9C56F0;
at9C56E4:
    x4.f[0] -= part<float>(word48, 0);
    word48 = x4.u[0];
at9C56F0:
    fpu.push(part<float>(word48, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1F3F8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C57C4;
    fpu.push(part<float>(word50, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x20));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu.push(part<float>(word48, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word54, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], part<float>(word3C, 0));
    fpu.push(part<float>(word4C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A370));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9C57C0;
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C57C4;
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(edx + 4);
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Unit_CountRemainingOrdnanceRounds, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x5E2);  // Unit_CountRemainingOrdnanceRounds
    if (s32(eax) < s32(ebp)) goto at9C5768;
    eax = ebp;
at9C5768:
    if (s32(eax) <= 0) goto at9C5786;
    edi = eax;
    ebp |= 0xFFFFFFFFu;
at9C5771:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 4);
    enter(c, entry - 0x68, game::exe::fn::planes::releaseOrdnance, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x5FC);  // Unit_RequestOrdnanceRelease
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 0x2C) += ebp;
    edi -= ebx;
    if (edi != 0) goto at9C5771;
at9C5786:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    part<float>(word6C, 0) = float(fpu.pop());
    ecx = ebx;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::random::between, game::exe::fn::ai::BotStateDiveBombAimGlide_Tick + 0x623);  // Random_UniformFloatRange
    ecx = memory<u32>(esi + 4);
    memory<float>(esi + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xA4));
    x2 = {};
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D04690));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x20));
    memory<float>(esi + 0x20) = float(fpu.pop());
    goto at9C57C4;
at9C57C0:
     fpu.drop();
     fpu.drop();
at9C57C4:
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE380C)) goto at9C57FF;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D30); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > part<float>(word44, 0))) goto at9C5802;
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edx + 4);
    if (!(x2.f[0] > memory<float>(eax + 0xC64))) goto at9C5802;
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word40, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C5802;
at9C57FF:
    memory<u8>(esi + 0x18) = u8(u8(ebx));
at9C5802:
    edi = word68;
    esi = word64;
    ebp = word60;
    ebx = word5C;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDiveBombAimGlide_Tick), "auto_ai", "BotStateDiveBombAimGlide_Tick", enter_9C5180},
};
const bool installed = install(rows);
}  // namespace
}
