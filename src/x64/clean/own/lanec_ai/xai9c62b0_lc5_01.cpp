// xai9c62b0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c62b0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9c62b0_lc5 {
namespace {
// 9C62B0
// to be polished: plain form, because: plain form asked for
void enter_9C62B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x88u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, edi);
    edi = esi + 4;
    eax = esp + 0x50;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x21);
    fpu.push(memory<float>(eax));
    ecx = memory<u32>(edi);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = esp + 0x50;
    push(c, eax);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx += 0x30u;
    enter(c, esp, game::exe::fn::ai::BSP_BotApproachTargetRef_GetTargetVelocity, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x3D);  // BotApproachTargetRef_GetTargetVelocity
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x50));
    ebx = memory<u32>(edi);
    ebp = memory<u32>(ebx + 4);
    { const u8 left = memory<u8>(ebp + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x18) = float(fpu.pop());
    if (!zero) goto at9C631A;
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x6A);  // EntityPose_RefreshWorld
at9C631A:
    fpu.push(memory<float>(esp + 0x10));
    edx = memory<u32>(ebx);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    edx = memory<u32>(edx);
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    eax = esp + 0x8C;
    std::swap(fpu[0], fpu[1]);
    push(c, eax);
    ecx = ebx;
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x94);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0xFC));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x104));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu.push(memory<float>(esp + 0x50));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C63AC;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x28) = float(fpu.pop());
    goto at9C63B7;
at9C63AC:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x28) = x0.u[0];
at9C63B7:
    fpu.push(memory<float>(esp + 0x58));
    fpu.push(memory<float>(esp + 0x50));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C63EC;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    goto at9C63EE;
at9C63EC:
     fpu.drop();
at9C63EE:
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edx + 0x50);
    memory<u32>(esp + 0x44) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x156);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x171);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6439;
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    goto at9C6447;
at9C6439:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x1C);
at9C6447:
    ebp = memory<u32>(edi);
    ebx = memory<u32>(ebp + 4);
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    if (!zero) goto at9C6462;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x1B2);  // EntityPose_RefreshWorld
at9C6462:
    edx = memory<u32>(ebp);
    fpu.push(memory<float>(ebx + 0x100));
    edx = memory<u32>(edx);
    memory<double>(esp + 0x10) = fpu.pop();
    eax = esp + 0x8C;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x1CD);
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(edi);
    fpu[0] = fpu.sub(memory<double>(esp + 0x10), fpu[0]);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3990); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(ecx + 0xC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<float>(esp + 0x38) = float(fpu.pop());
    memory<u32>(esp + 0x34) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x20) = x0.u[0];
    if (zero) goto at9C64B2;
    { const u32 bits = memory<u32>(eax + 0x398); x0 = {}; x0.u[0] = bits; }
    goto at9C64C5;
at9C64B2:
    fpu.push(memory<float>(ecx + 0xAC));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x50));
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9C64C5:
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    if (zero) goto at9C64DD;
    setLow(eax, memory<u8>(eax + 0x3A8));
    memory<u8>(esp + 0x27) = u8(u8(eax));
    goto at9C64E2;
at9C64DD:
    memory<u8>(esp + 0x27) = u8(0);
at9C64E2:
    ecx = memory<u32>(ecx + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x14u);
    enter(c, esp, eax, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x23E);
    fpu.push(memory<float>(esp + 0x28));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x3C));
    if (!zero) goto at9C6530;
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(ecx + 0xD4));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at9C652E;
    fpu.push(memory<float>(ecx + 0xB4));
    { const double left = fpu[0], right = fpu[4]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C6528;
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); }
    fpu[2] = fpu[0]; fpu.drop();
    if (carry) goto at9C6530;
    setLow(ebx, 1);
    goto at9C6532;
at9C6528:
     fpu.drop();
    setLow(ebx, 1);
    goto at9C6532;
at9C652E:
     fpu.drop();
at9C6530:
    setLow(ebx, 0);
at9C6532:
    { const u8 left = memory<u8>(esi + 0x1B), right = 0, result = u8(left - right); zero = result == 0; }
    setLow(ecx, memory<u8>(esi + 0x1A));
    setLow(edx, memory<u8>(esi + 0x19));
    memory<u8>(esp + 0x4B) = u8(u8(ecx));
    memory<u8>(esp + 0x43) = u8(u8(edx));
    if (!zero) goto at9C67B6;
    setLow(edx, memory<u8>(esp + 0x27));
    if (u8(edx) == 0) goto at9C655A;
    if (u8(ebx) != 0) goto at9C67FF;
at9C655A:
    ebp = memory<u32>(edi);
    eax = memory<u32>(ebp + 0x14);
    fpu.push(memory<float>(eax + 0x40));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0xA8));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DF0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C658D;
    ecx = eax;
    fpu.push(memory<float>(ecx + 0x40));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0xA8));
    memory<float>(esp + 0x3C) = float(fpu.pop());
at9C658D:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3C64); x0 = {}; x0.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    memory<u8>(esi + 0x18) = u8(0);
    memory<u32>(esp + 0x34) = x0.u[0];
    if (carry || zero) goto at9C65B5;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    goto at9C65BB;
at9C65B5:
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
at9C65BB:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFFA0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4D70));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C65F4;
    x0 = {};
    goto at9C65FA;
at9C65F4:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9C65FA:
    esp -= 0x14u;
    memory<u32>(esp + 0x44) = x0.u[0];
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0xB4));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE398C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x393);  // Math_InterpolateClamped
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0xC) = float(fpu[0]);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE386C));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEC724));
    memory<float>(esp + 4) = float(fpu.pop());
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x3C4);  // Math_InterpolateClamped
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(ebp + 0x24));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D20D20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C66D3;
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u32>(ebp + 0xCC) = 3;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3814));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE4BC4));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFD710));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x416);  // Math_InterpolateClamped
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    memory<float>(eax + 0x2C8) = float(fpu.pop());
    goto at9C66D5;
at9C66D3:
     fpu.drop();
at9C66D5:
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x2C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C66F0;
    memory<u8>(esi + 0x1A) = u8(1);
    memory<u8>(esi + 0x19) = u8(0);
    goto at9C67BC;
at9C66F0:
    ebp = memory<u32>(edi);
    memory<u8>(esi + 0x1A) = u8(0);
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx);
    eax = esp + 0x8C;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x457);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0xD8));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0xE0));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu.push(memory<float>(esp + 0x50));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C6757;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
at9C6757:
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x4BA);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6782;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at9C6790;
at9C6782:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x10);
at9C6790:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D48));
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    x0 = {};
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9C67B0;
    if (!(x0.f[0] >= memory<float>(esp + 0x30))) goto at9C67BF;
at9C67B0:
    memory<u8>(esi + 0x19) = u8(1);
    goto at9C67BF;
at9C67B6:
     fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at9C67BC:
    x0 = {};
at9C67BF:
    if (u8(ebx) == 0) goto at9C6A37;
    fpu.push(memory<float>(esp + 0x38));
    setLow(edx, memory<u8>(esp + 0x27));
    ebp = 0;
at9C67D1:
    if (u8(edx) != 0) goto at9C67E8;
    if (memory<u8>(esi + 0x1A) == u8(edx)) goto at9C6A35;
    if (memory<u8>(esp + 0x4B) != u8(edx)) goto at9C6A35;
at9C67E8:
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(ecx + 0xD4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6808;
    eax = 1;
    goto at9C680A;
at9C67FF:
    x0 = {};
     fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    goto at9C67D1;
at9C6808:
    eax = 0;
at9C680A:
    { const u8 left = memory<u8>(esi + 0x1A), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x18) = u8(u8(eax));
    if (zero) goto at9C6816;
    memory<u8>(esi + 0x1B) = u8(u8(edx));
at9C6816:
    setLow(eax, memory<u8>(esp + 0x43));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3C64); x1 = {}; x1.u[0] = bits; }
    memory<u8>(esi + 0x1A) = u8(0);
    memory<u8>(esi + 0x19) = u8(u8(eax));
    ecx = memory<u32>(ecx + 0x18);
    memory<u32>(esp + 0x34) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D06874); x1 = {}; x1.u[0] = bits; }
    memory<u32>(ecx + 0x2E8) = x1.u[0];
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 8);
    fpu.push(memory<float>(eax + 0x268));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D045F0));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    x32::x87_sin(&fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (memory<u8>(esi + 0x1C) != 0) goto at9C6929;
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C689E;
    memory<u8>(esi + 0x19) = u8(0);
    memory<u32>(esp + 0x20) = x0.u[0];
    goto at9C691F;
at9C689E:
    ecx = memory<u32>(edi);
    memory<u32>(ecx + 0xCC) = 3;
    fpu.push(memory<float>(esp + 0x2C));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D1F3F8));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C6917;
    edx = memory<u32>(edi);
    std::swap(fpu[0], fpu[1]);
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u8>(esi + 0x19) = u8(0);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3990));
    eax = memory<u32>(edx + 8);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x268));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEDD00));
    memory<float>(esp + 4) = float(fpu.pop());
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x65E);  // Math_InterpolateClamped
    x0 = {};
    memory<float>(esp + 0x20) = float(fpu.pop());
    goto at9C691F;
at9C6917:
    fpu[1] = fpu[0]; fpu.drop();
    memory<u8>(esi + 0x1C) = u8(1);
     fpu.drop();
at9C691F:
    if (memory<u8>(esi + 0x1C) == 0) goto at9C6A37;
at9C6929:
    fpu.push(memory<float>(esp + 0x28));
    ecx = memory<u32>(edi);
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u32>(ecx + 0xCC) = ebp;
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05804));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE685C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x6B0);  // Math_InterpolateClamped
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3988));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEC724));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x6E3);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    x0 = {};
    { const u32 bits = memory<u32>(esp + 0x1C); x1 = {}; x1.u[0] = bits; }
    memory<float>(esp + 0x30) = float(fpu.pop());
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    ecx = 1;
    memory<u32>(eax + 0x2C4) = x0.u[0];
    memory<u32>(eax + 0x2CC) = ecx;
    if (carry || zero) goto at9C69CB;
    memory<u32>(esp + 0x10) = 0xFFFFFFFFu;
    goto at9C69D8;
at9C69CB:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x10) = ecx;
    if (!carry && !zero) goto at9C69D8;
    memory<u32>(esp + 0x10) = ebp;
at9C69D8:
    fpu.push(memory<s32>(esp + 0x10));
    eax = memory<u32>(edi);
    eax = memory<u32>(eax + 0x18);
    memory<u8>(eax + 0x288) = u8(u8(ecx));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    memory<float>(eax + 0x284) = float(fpu.pop());
    memory<u32>(eax + 0x2D4) = ebp;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3830));
    fpu.push(memory<float>(esp + 0x2C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6A3D;
    fpu.push(memory<float>(esp + 0x2C));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF180C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6A3D;
    setLow(ecx, memory<u8>(esi + 0x18));
    memory<u8>(esi + 0x19) = u8(u8(ecx));
    goto at9C6A3D;
at9C6A35:
     fpu.drop();
at9C6A37:
    { const u32 bits = memory<u32>(esp + 0x1C); x1 = {}; x1.u[0] = bits; }
at9C6A3D:
    { const u32 bits = memory<u32>(esp + 0x20); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x0.f[0])) goto at9C6AA3;
    if (!(x1.f[0] > x0.f[0])) goto at9C6A61;
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(0.0);
    goto at9C6A73;
at9C6A61:
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
at9C6A73:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9C6A7F;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9C6A7F:
    memory<u32>(esp + 0x1C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x7EC);  // Math_AddWrappedAngle
    x0 = {};
    memory<float>(esp + 0x44) = float(fpu.pop());
at9C6AA3:
    { const u8 left = memory<u8>(esi + 0x18), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4B0); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x5C) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE77B4); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x60) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1A918); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x64) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38C8); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<u32>(esp + 0x80) = x1.u[0];
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x0.u[0];
    if (!zero) goto at9C6B18;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x5C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D04A24); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
at9C6B18:
    eax = memory<u32>(edi);
    push(c, 1);
    edx = esp + 0x84;
    push(c, edx);
    ecx = esp + 0x7C;
    push(c, ecx);
    edx = esp + 0x74;
    push(c, edx);
    edx = memory<u32>(eax + 4);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = memory<u32>(eax + 0xC);
    push(c, edx);
    enter(c, esp, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x88F);  // Bot_NearFieldUnitAvoidanceProbe
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    { const u32 bits = memory<u32>(esp + 0x68); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    memory<u32>(esp + 0x10) = x0.u[0];
    eax = memory<u32>(esp + 0x10);
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x10) = eax;
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    memory<u32>(esp + 0x20) = x1.u[0];
    if (carry || zero) goto at9C6D40;
    fpu.push(memory<float>(esp + 0x68));
    setLow(ebx, memory<u8>(esi + 0x18));
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x78));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x7C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x74));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC160));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    if (zero) goto at9C6BC8;
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D10));
    memory<float>(esp + 0x2C) = float(fpu.pop());
at9C6BC8:
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE3800))) goto at9C6BE9;
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    goto at9C6C10;
at9C6BE9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x0.f[0])) goto at9C6C08;
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    goto at9C6C10;
at9C6C08:
     fpu.drop();
    memory<u32>(esp + 0x1C) = x1.u[0];
at9C6C10:
    if (u8(ebx) != 0) goto at9C6C22;
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(esp + 0x1C) = float(fpu.pop());
at9C6C22:
    fpu.push(memory<float>(esp + 0x28));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F4C8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3808));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x9A5);  // Math_InterpolateClamped
    memory<float>(esp + 0x20) = float(fpu.pop());
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D1F6C0));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (!zero) goto at9C6CAE;
     fpu.drop();
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3950));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE397C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0x9FE);  // Math_InterpolateClamped
at9C6CAE:
    { const u8 left = memory<u8>(esi + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (zero) goto at9C6D42;
    if (u8(ebx) == 0) goto at9C6D42;
    if (memory<u32>(esi + 0x20) != 0) goto at9C6D42;
    { const u32 bits = memory<u32>(esp + 0x68); x1 = {}; x1.u[0] = bits; }
    x2 = {};
    if (!(x1.f[0] > x2.f[0])) goto at9C6CE0;
    memory<u32>(esp + 0x10) = x1.u[0];
    goto at9C6CEC;
at9C6CE0:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
at9C6CEC:
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x74));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6D0C;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at9C6D1A;
at9C6D0C:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x10);
at9C6D1A:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A238))) goto at9C6D29;
    memory<u8>(esi + 0x19) = u8(0);
    goto at9C6D42;
at9C6D29:
    if (!(x1.f[0] >= x2.f[0])) goto at9C6D36;
    eax |= 0xFFFFFFFFu;
    memory<u32>(esi + 0x20) = eax;
    goto at9C6D42;
at9C6D36:
    eax = 1;
    memory<u32>(esi + 0x20) = eax;
    goto at9C6D42;
at9C6D40:
     fpu.drop();
at9C6D42:
    fpu.push(memory<float>(esp + 0x20));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xAA9);  // Math_AddWrappedAngle
    memory<float>(esp + 0x44) = float(fpu.pop());
    esp -= 8;
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xAC4);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C6D9C;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    goto at9C6DB0;
at9C6D9C:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6DAA;
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    goto at9C6DB0;
at9C6DAA:
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
at9C6DB0:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xB1D);  // Math_AddWrappedAngle
    { const u8 left = memory<u8>(esi + 0x1C), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esp + 0x44) = float(fpu.pop());
    edx = 2;
    if (!zero) goto at9C6DF5;
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2C0) = x0.u[0];
    memory<u32>(eax + 0x2CC) = edx;
at9C6DF5:
    if (memory<u8>(esi + 0x18) != 0) goto at9C6E10;
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x2E8) = x0.u[0];
at9C6E10:
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(ecx + 0xAC));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C6E30;
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    goto at9C6E36;
at9C6E30:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9C6E36:
    fpu.push(memory<float>(esp + 0x38));
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xAC));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x50));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C6E65;
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    goto at9C6E6B;
at9C6E65:
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
at9C6E6B:
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6618));
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xB0));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu.push(memory<float>(esp + 0x30));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6E9B;
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    goto at9C6EA1;
at9C6E9B:
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
at9C6EA1:
    memory<u32>(esp + 0x34) = x0.u[0];
    x0 = {};
    if (!(x0.f[0] > memory<float>(esp + 0x10))) goto at9C6F09;
    fpu.push(memory<float>(esp + 0x28));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C6ECD;
    memory<u32>(esp + 0x34) = x0.u[0];
    goto at9C6ED9;
at9C6ECD:
    { const u32 bits = memory<u32>(esp + 0x28); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x34) = x1.u[0];
at9C6ED9:
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9C6EFD;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9C6EFD:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    goto at9C6F6D;
at9C6F09:
    fpu.push(memory<float>(esp + 0x34));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C6F84;
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6F2D;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9C6F33;
at9C6F2D:
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
at9C6F33:
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6F5D;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE74F8); x0 = {}; x0.u[0] = bits; }
    goto at9C6F63;
at9C6F5D:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9C6F63:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
at9C6F6D:
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xCD2);  // PilotBot_CommandPitchFromAltitude
    goto at9C6F97;
at9C6F84:
    ecx = memory<u32>(ecx + 0x18);
     fpu.drop();
    memory<u32>(ecx + 0x2BC) = x0.u[0];
    memory<u32>(ecx + 0x2D0) = edx;
at9C6F97:
    eax = memory<u32>(edi);
    fpu.push(memory<float>(eax + 0xA4));
    eax = memory<u32>(eax + 8);
    memory<float>(esp + 0x10) = float(fpu.pop());
    ecx = eax;
    fpu.push(memory<float>(esp + 0x10));
    memory<double>(esp + 0x10) = fpu.pop();
    enter(c, esp, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xD05);  // PlaneClass_MinControlSpeed
    fpu[0] = fpu.sub(memory<double>(esp + 0x10), fpu[0]);
    { const u32 bits = memory<u32>(esp + 0x2C); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (carry || zero) goto at9C6FD7;
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A378));
    goto at9C6FDF;
at9C6FD7:
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
at9C6FDF:
    ecx = memory<u32>(edi);
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0xA4));
    eax = memory<u32>(ecx + 0x18);
    memory<u8>(eax + 0x2B0) = u8(0);
    memory<u32>(eax + 0x2D8) = 1;
    memory<float>(eax + 0x2B4) = float(fpu.pop());
    if (memory<u8>(esi + 0x18) == 0) goto at9C7011;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE386C); x1 = {}; x1.u[0] = bits; }
    goto at9C7019;
at9C7011:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1F980); x1 = {}; x1.u[0] = bits; }
at9C7019:
    memory<u32>(esp + 0x10) = x1.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x28));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C706F;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xD82);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x66C));
    edx = memory<u32>(edi);
    ecx = memory<u32>(edx + 0x1C);
    memory<float>(ecx + 0x40) = float(fpu.pop());
    edi = memory<u32>(edi);
    ecx = memory<u32>(edi + 0x18);
    edi = memory<u32>(edi + 0x1C);
    enter(c, esp, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xD9D);  // PilotCommand_GetPitchTargetOrLive
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick + 0xDB2);  // Bot_SetDirectionFromHeadingPitch
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x88u;
    c.esp = esp + 8; return;
at9C706F:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x1C);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(eax + 0x40) = x0.u[0];
    ebx = pop(c);
    esp += 0x88u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotStateDiveBombFlyAbove_Tick), "lanec_ai", "BotStateDiveBombFlyAbove_Tick", enter_9C62B0},
};
const bool installed = install(rows);
}  // namespace
}
