// by hand: fix_network, 15.12.2026; the judge: proven
#include "h9b1420_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9b1420 {
namespace {
// 9B1420
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void patch12519E0_9B1420(Cpu& c);
// a patch of ours
void patch12519E0_9B1420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool carry = false, zero = false, negative = false, overflow = false, parity = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    goto at1252A22;
at1252A22:
    word4 = 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11;
    word8 = ecx;
    wordC = edx;
    ecx = memory<u32>(eax + 0x2F0);
    if (ecx < 0x10000u) goto at1252AAD;
    edx = memory<u32>(ecx + 0x538);
    if (edx < 0x10000u) goto at1252AAD;
    word14 = x0.u[0];
    word10 = x1.u[0];
    if (memory<u8>(edx + 0x144) != 0) goto at1252A69;
    { const u32 bits = memory<u32>(edx + 0x188); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= memory<float>(game::exe::var::ultra::ultra_125201C))) goto at1252A9F;
at1252A69:
    { const u32 bits = memory<u32>(edx + 0x184); x0 = {}; x0.u[0] = bits; }
    x0.f[0] *= memory<float>(game::exe::var::ultra::ultra_1252018);
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252020); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at1252A8A;
    x0.u[0] = x1.u[0];
at1252A8A:
    { const u32 bits = memory<u32>(eax + 0x2B4); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at1252A9F;
    memory<u32>(eax + 0x2B4) = x0.u[0];
at1252A9F:
    { const u32 bits = word14; x0 = {}; x0.u[0] = bits; }
    { const u32 bits = word10; x1 = {}; x1.u[0] = bits; }
at1252AAD:
    edx = wordC;
    ecx = word8;
    { const u32 bits = word4;  }
    c.esp = entry + 4; return;
}
void enter_9B1420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    esp -= 0x98u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    setLow(ebx, 0);
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x19);  // GameTuning_GetSingleton
    esi = eax + 0x4E0;
    eax = memory<u32>(ebp + 4);
    ecx = 0x14u;
    edi = esp + 0x58;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = memory<u32>(eax + 8);
    fpu.push(memory<float>(ecx + 0x1F0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu.push(memory<float>(esp + 0x2C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1476;
    { const u32 bits = memory<u32>(esp + 0x5C); x0 = {}; x0.u[0] = bits; }
    goto at9B147C;
at9B1476:
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
at9B147C:
    memory<u32>(esp + 0x2C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x2C));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_TangentX87Float, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x6F);  // Math_TangentX87Float
    memory<float>(esp + 0x20) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x60));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_TangentX87Float, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x8E);  // Math_TangentX87Float
    edx = memory<u32>(ebp + 4);
    memory<float>(esp + 0x18) = float(fpu.pop());
    ecx = memory<u32>(edx + 4);
    if (memory<u8>(ecx + 0xC8) != 0) goto at9B14C6;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0xA6);  // EntityPose_RefreshWorld
at9B14C6:
    esi = memory<u32>(ebp + 4);
    fpu.push(memory<float>(esi + 0xA8));
    { const u32 bits = memory<u32>(esi + 0x8C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x2C) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x40));
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x90); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<u32>(esp + 0x58) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x94); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1FF40));
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE5444));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x110);  // Math_InterpolateClamped
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9B1556;
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC8));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x3C) = float(fpu.pop());
    goto at9B155A;
at9B1556:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at9B155A:
    eax = memory<u16>(game::exe::var::pictureParity);
    ecx = memory<u32>(esi + 4);
    edx = eax * 8;
    edx -= eax;
    eax = memory<u32>(ecx + 0xDF4);
    esp -= 0x14u;
    fpu.push(memory<float>(eax + edx * 4 + 0x9C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x189);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    push(c, ecx);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D1FF38));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1FF30));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_TangentX87Float, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x1AE);  // Math_TangentX87Float
    fpu.push(memory<float>(esp + 0x2C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B15F2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9B15F8;
at9B15F2:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9B15F8:
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x30) = x0.u[0];
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A328));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1618;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D34); x0 = {}; x0.u[0] = bits; }
    goto at9B161E;
at9B1618:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
at9B161E:
    x1 = {};
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (carry || zero) goto at9B164C;
    memory<u32>(esp + 0x14) = x0.u[0];
    goto at9B165E;
at9B164C:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    x2.f[0] -= x0.f[0];
    memory<u32>(esp + 0x14) = x2.u[0];
at9B165E:
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu.push(memory<float>(esp + 0x40));
    if (carry || zero) goto at9B1680;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1699;
    x0 = x1;
    goto at9B169F;
at9B1680:
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1699;
    x0 = x1;
    goto at9B169F;
at9B1699:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9B169F:
    memory<u32>(esp + 0x10) = x0.u[0];
    ecx = memory<u32>(esp + 0x10);
    ecx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x40) = x0.u[0];
    memory<u32>(esp + 0x30) = ecx;
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9B179A;
    fpu.push(memory<float>(esp + 0x30));
    esi = memory<u32>(ebp + 4);
    memory<double>(esp + 0x30) = fpu.pop();
    esp -= 0x14u;
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x24));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D40));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x2F3);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    edx = memory<u32>(esi + 8);
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3DF0), fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x26C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.div(memory<double>(esp + 0x30), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFB0));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1752;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED9E0); x0 = {}; x0.u[0] = bits; }
    goto at9B1758;
at9B1752:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9B1758:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Geometry_AsinClamped, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x34B);  // Geometry_AsinClamped
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF87C0));
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (carry || zero) goto at9B179C;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x30);
    memory<u32>(esp + 0x30) = x0.u[0];
    goto at9B179C;
at9B179A:
     fpu.drop();
at9B179C:
    eax = memory<u32>(ebp + 4);
    fpu.push(memory<float>(eax + 0xA4));
    esp -= 8;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x3A0);  // Math_AddWrappedAngle
    ecx = memory<u32>(ebp + 4);
    memory<float>(esp + 0x10) = float(fpu.pop());
    ecx = memory<u32>(ecx + 4);
    fpu.push(memory<float>(esp + 0x10));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x3B9);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x3C2);  // Math_SubtractWrappedAngle
    ecx = memory<u32>(ebp + 4);
     fpu.drop();
    eax = memory<u32>(ecx + 0x18);
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(eax + 0x2C0) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x40));
    edi = 2;
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u32>(eax + 0x2CC) = edi;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3808));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEB4B0));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x416);  // Math_InterpolateClamped
    edx = memory<u32>(ebp + 4);
    eax = memory<u32>(edx + 0x18);
    memory<float>(eax + 0x2C8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9B1870;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    goto at9B1876;
at9B1870:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9B1876:
    memory<u32>(esp + 0x10) = x0.u[0];
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9B18A8;
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    goto at9B18B4;
at9B18A8:
    fpu[2] = fpu[0]; fpu.drop();
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
at9B18B4:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3930); x0 = {}; x0.u[0] = bits; }
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    { const u32 bits = memory<u32>(esp + 0x48); x1 = {}; x1.u[0] = bits; }
    std::swap(fpu[0], fpu[2]);
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<float>(esp + 0x30) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    if (carry || zero) goto at9B192D;
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9B192B;
    std::swap(fpu[0], fpu[3]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D88));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B190B;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
at9B190B:
    memory<u32>(esp + 0x18) = x0.u[0];
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x18));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[4] = fpu.sub(fpu[4], fpu[0]); fpu.drop();
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x30));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    goto at9B192F;
at9B192B:
     fpu.drop();
at9B192D:
    fpu[2] = fpu[0]; fpu.drop();
at9B192F:
    fpu.push(memory<float>(esp + 0x30));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[1]);
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ecx + 8);
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x1F0));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D049A8));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A250));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1986;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    goto at9B198C;
at9B1986:
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
at9B198C:
    fpu.push(memory<float>(esp + 0x10));
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B19A4;
    memory<u8>(ebp + 0x18) = u8(1);
at9B19A4:
    fpu.push(memory<float>(esp + 0x48));
    fpu.push(memory<float>(esp + 0x64));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B19E2;
    ecx = memory<u32>(ecx + 0x34);
    enter(c, esp, game::exe::fn::planes::setback, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x59A);  // AirOpsHolder_ApproachSetback
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D045F0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B19E2;
    memory<u8>(ebp + 0x18) = u8(1);
at9B19E2:
    eax = memory<u32>(ebp + 4);
    ecx = memory<u32>(eax + 4);
    esi = memory<u32>(eax + 8);
    eax = memory<u16>(game::exe::var::pictureParity);
    edx = eax * 8;
    edx -= eax;
    eax = memory<u32>(ecx + 0xDF4);
    fpu.push(memory<float>(eax + edx * 4 + 0x9C));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x5F3);
    memory<double>(esp + 0x18) = fpu.pop();
    fpu.push(memory<float>(esp + 0x20));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF87C8));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6630));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6448));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x62E);  // Math_InterpolateClamped
    ecx = esi;
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x639);  // PlaneClass_LevelFlightSpeed
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    fpu.push(memory<double>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B1AC7;
    ecx = memory<u32>(ebp + 4);
    fpu.push(memory<float>(esp + 0x48));
    ecx = memory<u32>(ecx + 4);
    memory<double>(esp + 0x20) = fpu.pop();
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x65C);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu.push(memory<double>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B1AC7;
    ecx = memory<u32>(ebp + 4);
    fpu.push(memory<float>(esp + 0x44));
    edx = memory<u32>(ecx + 4);
    eax = memory<u32>(edx + 0x538);
    fpu.push(memory<float>(eax + 0xA0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D045F0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B1AC7;
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    setLow(ebx, 1);
    memory<u32>(eax + 0x2D0) = 1;
    goto at9B1B1C;
at9B1AC7:
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ecx + 8);
    fpu.push(memory<float>(edx + 0x1F0));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B1AEF;
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at9B1B13;
at9B1AEF:
    fpu.push(memory<float>(edx + 0x1EC));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1B0D;
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at9B1B13;
at9B1B0D:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9B1B13:
    eax = memory<u32>(ecx + 0x18);
    memory<u32>(eax + 0x2D0) = edi;
at9B1B1C:
    { const u32 bits = memory<u32>(esp + 0x3C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0x2BC) = x0.u[0];
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at9B1C7E;
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(ebp + 4);
    { const u32 bits = memory<u32>(ecx + 0xA4); x1 = {}; x1.u[0] = bits; }
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u32>(esp + 0x2C) = x1.u[0];
    fpu.push(1.0);
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<float>(esp + 0xC) = float(fpu[0]);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D34));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x756);  // Math_InterpolateClamped
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF87C0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x48));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B1BA8;
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
    goto at9B1BAE;
at9B1BA8:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
at9B1BAE:
    memory<u32>(esp + 0x54) = x0.u[0];
    fpu.push(memory<float>(esp + 0x54));
    fpu.push(memory<float>(esp + 0x4C));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B1BEB;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
at9B1BEB:
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x7DE);  // Math_AddWrappedAngle
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B1C1E;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x30) = float(fpu.pop());
    goto at9B1C20;
at9B1C1E:
     fpu.drop();
at9B1C20:
    fpu.push(memory<float>(esp + 0x30));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x30));
    x32::x87_sin(&fpu[0]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<u32>(esp + 0x4C) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_TangentX87Float, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x842);  // Math_TangentX87Float
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    eax = memory<u32>(ebp + 4);
    push(c, ecx);
    ecx = memory<u32>(eax + 4);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x50;
    push(c, edx);
    enter(c, esp, game::exe::fn::planes::BSP_Plane_ArmDirectionHoldHeadingScaled, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x85E);  // Plane_ArmDirectionHoldHeadingScaled
at9B1C7E:
    eax = memory<u32>(ebp + 4);
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x5C));
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x874);  // GameTuning_GetSingleton
    fpu.push(memory<float>(esp + 0x2C));
    ecx = memory<u32>(ebp + 4);
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x38));
    esp -= 0xCu;
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x4EC));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotApproachLand_MinSpeed, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x8A4);  // BotApproachLand_MinSpeed
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38C8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x8B9);  // Math_InterpolateClamped
    ecx = memory<u32>(ebp + 4);
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotApproachLand_MinSpeed, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x8C5);  // BotApproachLand_MinSpeed
    memory<float>(esp + 0x20) = float(fpu.pop());
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x20));
    eax = memory<u32>(ebp + 4);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x4C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    if (zero) goto at9B1D33;
    eax = memory<u32>(eax + 4);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x38);
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateLandBegin_Steer + 0x8F3);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D09450));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B1D33;
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at9B1D39;
at9B1D33:
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
at9B1D39:
    ecx = memory<u32>(ebp + 4);
    eax = memory<u32>(ecx + 0x18);
    edi = pop(c);
    goto at1251A78;
at9B1D48:
    memory<u8>(eax + 0x2B0) = u8(1);
    memory<u32>(eax + 0x2D8) = 1;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at1251A78:
    memory<u32>(eax + 0x2B4) = x0.u[0];
    push(c, eax);
    enterPatch(c, esp, patch12519E0_9B1420, 19208838u /* 0x1251A86 */);
    eax = pop(c);
    goto at9B1D48;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateLandBegin_Steer), "auto_ai", "BotStateLandBegin_Steer", enter_9B1420},
};
extern "C" const x32::Fn k3a_009B1420 = enter_9B1420; extern "C" void k3_009B1420(x32::Cpu& c) { k3a_009B1420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
