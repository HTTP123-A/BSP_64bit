// xai9b5c80_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b5c80_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9b5c80_lc5 {
namespace {
// 9B5C80
// to be polished: plain form, because: plain form asked for
void enter_9B5C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x60u;
    push(c, ebp);
    ebp = ecx;
    eax = memory<u32>(ebp + 4);
    fpu.push(memory<float>(eax + 0xC0));
    eax = memory<u32>(eax + 4);
    edx = memory<u32>(eax);
    memory<float>(esp + 0xC) = float(fpu.pop());
    push(c, esi);
    esi = ebp + 4;
    ecx = eax;
    eax = memory<u32>(edx + 0x50);
    enter(c, esp, eax, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x23);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x3E);  // Math_SubtractWrappedAngle
    ecx = memory<u32>(esi);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xD0));
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xD8));
    eax = esp + 0x5C;
    push(c, eax);
    memory<float>(esp + 0x28) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x63);
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(esp + 0x28));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B5D3D;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x20) = float(fpu.pop());
    goto at9B5D3F;
at9B5D3D:
     fpu.drop();
at9B5D3F:
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x30));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9B5D76;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 8) = float(fpu.pop());
    goto at9B5D81;
at9B5D76:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 8) = x0.u[0];
at9B5D81:
    fpu.push(memory<float>(esp + 0x1C));
    push(c, edi);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x119);  // Math_SubtractWrappedAngle
    edi = memory<u32>(esi);
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    eax = memory<u32>(edi + 8);
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x268));
    x0 = {};
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D06874));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B5E7E;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    ecx = memory<u32>(esp + 0x2C);
    ecx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x2C) = ecx;
    fpu.push(memory<float>(esp + 0x2C));
    esp -= 0x14u;
    memory<double>(esp + 0x40) = fpu.pop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1FED0));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEC724));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x1A6);  // Math_InterpolateClamped
    fpu.push(memory<double>(esp + 0x2C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B5E80;
    if (memory<u8>(edi + 0xCE) == 0) goto at9B5E80;
    edx = memory<u32>(edi + 0xC);
    if (memory<u8>(edx + 0x3AE) == 0) goto at9B5E78;
    { const u32 bits = memory<u32>(esp + 0x10); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(ebp + 0x19) = u8(0);
    if (carry || zero) goto at9B5E5D;
    x0 = x1;
    goto at9B5E69;
at9B5E5D:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
at9B5E69:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE380C))) goto at9B5E80;
    memory<u8>(ebp + 0x18) = u8(1);
    goto at9B5E80;
at9B5E78:
    memory<u8>(ebp + 0x19) = u8(1);
    goto at9B5E80;
at9B5E7E:
     fpu.drop();
at9B5E80:
    if (memory<u8>(ebp + 0x19) != 0) goto at9B61B4;
    fpu.push(memory<float>(esp + 0x18));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3AE8));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D30));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05804));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x241);  // Math_InterpolateClamped
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFD710); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    push(c, 1);
    memory<float>(esp + 0x58) = float(fpu[0]);
    eax = esp + 0x4C;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    push(c, eax);
    ecx = esp + 0x68;
    push(c, ecx);
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<float>(esp + 0x54) = float(fpu.pop());
    memory<u32>(esp + 0x68) = x0.u[0];
    x0 = {};
    edx = esp + 0x48;
    push(c, edx);
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<u32>(esp + 0x60) = x0.u[0];
    ecx = memory<u32>(edi + 4);
    eax = esp + 0x64;
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(edi + 0xC);
    enter(c, esp, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x29C);  // Bot_NearFieldUnitAvoidanceProbe
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    x2 = {};
    memory<u32>(esp + 0x2C) = x0.u[0];
    edx = memory<u32>(esp + 0x2C);
    edx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x2C) = edx;
    fpu.push(memory<float>(esp + 0x2C));
    memory<u32>(esp + 0x10) = x2.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B603D;
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x64));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x68));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B5FB4;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
at9B5F8D:
    memory<u32>(esp + 0x24) = x0.u[0];
at9B5F93:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE3800))) goto at9B5FCF;
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9B5FF4;
at9B5FB4:
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9B5F8D;
    memory<u32>(esp + 0x24) = x1.u[0];
    goto at9B5F93;
at9B5FCF:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9B5FEE;
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9B5FF4;
at9B5FEE:
    memory<u32>(esp + 0x10) = x2.u[0];
at9B5FF4:
    fpu.push(memory<float>(esp + 0xC));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F4C8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7818));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3808));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x3A7);  // Math_InterpolateClamped
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D19628));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x10) = float(fpu.pop());
at9B603D:
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D20198));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1FAEC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B6102;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1FAEC); x0 = {}; x0.u[0] = bits; }
at9B6067:
    memory<u32>(esp + 0x1C) = x0.u[0];
at9B606D:
    fpu.push(memory<float>(esp + 0x10));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x404);  // Math_AddWrappedAngle
    memory<float>(esp + 0x14) = float(fpu.pop());
    esp -= 8;
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x41F);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x10) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF8858));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEDF5C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x45A);  // Math_InterpolateClamped
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x2C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B6124;
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    goto at9B6138;
at9B6102:
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9B6067;
    memory<u32>(esp + 0x1C) = x1.u[0];
    goto at9B606D;
at9B6124:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B6132;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9B6138;
at9B6132:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9B6138:
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu.push(memory<float>(esp + 0x14));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x4D5);  // Math_AddWrappedAngle
    eax = memory<u32>(esi);
    memory<float>(esp + 0x14) = float(fpu.pop());
    eax = memory<u32>(eax + 0x18);
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(eax + 0x2C0) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x2C));
    memory<u32>(eax + 0x2CC) = 2;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3814));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x529);  // Math_InterpolateClamped
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx + 0x18);
    memory<float>(edx + 0x2C8) = float(fpu.pop());
at9B61B4:
    eax = memory<u32>(esi);
    push(c, ebx);
    ebx = memory<u32>(eax + 4);
    if (memory<u8>(ebx + 0xC8) != 0) goto at9B61CA;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x54A);  // EntityPose_RefreshWorld
at9B61CA:
    edi = memory<u32>(esi);
    edx = memory<u32>(edi);
    edx = memory<u32>(edx);
    eax = esp + 0x64;
    push(c, eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x559);
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0xB0));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x100));
    ebx = pop(c);
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B620F;
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at9B621D;
at9B620F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x20);
at9B621D:
    fpu.push(memory<float>(esp + 0xC));
    memory<u32>(esp + 0x2C) = x0.u[0];
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D20190));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B6252;
    eax = memory<u32>(esi);
    eax = memory<u32>(eax + 0x18);
    x0 = {};
    memory<u32>(eax + 0x2BC) = x0.u[0];
    memory<u32>(eax + 0x2D0) = 2;
    goto at9B62E8;
at9B6252:
    edi = memory<u32>(esi);
    edx = memory<u32>(edi);
    edx = memory<u32>(edx);
    eax = esp + 0x60;
    push(c, eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x5E1);
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0xB0));
    esp -= 0x14u;
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D20188));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF6560));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7638));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x635);  // Math_InterpolateClamped
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE386C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x668);  // PilotBot_CommandCruiseAltitude
at9B62E8:
    eax = memory<u32>(esi);
    fpu.push(memory<float>(eax + 0xAC));
    eax = memory<u32>(eax + 8);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    ecx = eax;
    fpu.push(memory<float>(esp + 0x2C));
    memory<double>(esp + 0x2C) = fpu.pop();
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x686);  // PlaneClass_LevelFlightSpeed
    fpu[0] = fpu.sub(memory<double>(esp + 0x2C), fpu[0]);
    esp -= 0x14u;
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick + 0x6C5);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D20180); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x2C) = float(fpu.pop());
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    edx = 1;
    edi = pop(c);
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0xAC));
    memory<u8>(eax + 0x2B0) = u8(0);
    memory<u32>(eax + 0x2D8) = edx;
    memory<float>(eax + 0x2B4) = float(fpu.pop());
    if (carry || zero) goto at9B6390;
    setLow(eax, u8(edx));
    goto at9B6392;
at9B6390:
    setLow(eax, 0);
at9B6392:
    ecx = memory<u32>(esi);
    memory<u8>(ecx + 0xCC) = u8(u8(eax));
    if (memory<u8>(ebp + 0x18) != 0) goto at9B63FC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3AE8); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at9B63FC;
    { const u32 bits = memory<u32>(esp + 0x30); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(ebp + 0x18) = u8(0);
    if (carry || zero) goto at9B63C5;
    x0 = x1;
    goto at9B63D1;
at9B63C5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
at9B63D1:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D2017C))) goto at9B6428;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x14))) goto at9B6428;
    eax = memory<u32>(esi);
    ecx = memory<u32>(eax + 0xC);
    if (memory<u8>(ecx + 0x3AE) != 0) goto at9B6428;
    memory<u8>(ebp + 0x19) = u8(u8(edx));
    goto at9B6428;
at9B63FC:
    { const u32 bits = memory<u32>(esp + 0x30); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9B6410;
    x0 = x1;
    goto at9B641C;
at9B6410:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
at9B641C:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D20178))) goto at9B6428;
    memory<u8>(ebp + 0x18) = u8(u8(edx));
at9B6428:
    if (memory<u8>(ebp + 0x18) != 0) goto at9B6458;
    ecx = memory<u32>(esi);
    fpu.push(memory<float>(esp + 8));
    fpu.push(memory<float>(ecx + 0xB4));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B6458;
    esi = pop(c);
    memory<u32>(ecx + 0xC8) = 3;
    ebp = pop(c);
    esp += 0x60u;
    c.esp = esp + 8; return;
at9B6458:
    eax = memory<u32>(esi);
    esi = pop(c);
    memory<u32>(eax + 0xC8) = edx;
    ebp = pop(c);
    esp += 0x60u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotStateLevelBombAim_Tick), "lanec_ai", "BotStateLevelBombAim_Tick", enter_9B5C80},
};
const bool installed = install(rows);
}  // namespace
}
