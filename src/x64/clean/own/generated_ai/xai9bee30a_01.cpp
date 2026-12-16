// xai9bee30a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bee30a_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9bee30a {
namespace {
// 9BEE30
// to be polished: plain form, because: plain form asked for
void enter_9BEE30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x5Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 0x18);
    push(c, edi);
    edi = esi + 4;
    memory<u8>(ecx + 0x2E5) = u8(1);
    if (memory<u8>(esi + 0x85) == 0) goto at9BF9EA;
    edx = memory<u32>(edi);
    ebx = memory<u32>(edx + 4);
    if (memory<u8>(ebx + 0x10C) != 0) goto at9BEE83;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x3B);  // EntityPose_RefreshWorld
    edx = ebx + 0xCC;
    ecx = ebx + 0x110;
    memory<u8>(ebx + 0x10C) = u8(1);
    enter(c, esp, game::exe::fn::math::invertAffine, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x53);  // Matrix_BuildOrthogonalScaledAffineInverse
at9BEE83:
    ebx += 0x110u;
    push(c, ebx);
    eax = esp + 0x58;
    push(c, eax);
    ecx = esi + 0x30;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x67);  // Vector3f_TransformAffinePoint
    ecx = memory<u32>(edi);
    ebx = memory<u32>(ecx + 4);
    if (memory<u8>(ebx + 0x10C) != 0) goto at9BEEC4;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x7C);  // EntityPose_RefreshWorld
    edx = ebx + 0xCC;
    ecx = ebx + 0x110;
    memory<u8>(ebx + 0x10C) = u8(1);
    enter(c, esp, game::exe::fn::math::invertAffine, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x94);  // Matrix_BuildOrthogonalScaledAffineInverse
at9BEEC4:
    ebp = memory<u32>(esi + 0x2C);
    if (memory<u8>(ebp + 0xC8) != 0) goto at9BEED7;
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xA7);  // EntityPose_RefreshWorld
at9BEED7:
    eax = ebp + 0xCC;
    push(c, 0);
    ebx += 0x110u;
    push(c, ebx);
    edx = eax + 0x20;
    ecx = esp + 0x68;
    enter(c, esp, game::exe::fn::entity::intoWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xC2);  // Vector3f_TransformDirectionOptionalNormalize
    ebp = memory<u32>(esi + 0x2C);
    { const u32 result = u32(ebp); zero = result == 0; }
    edx = memory<u32>(edi);
    ebx = memory<u32>(edx + 4);
    if (zero) goto at9BF0EB;
    eax = memory<u16>(game::exe::var::pictureParity);
    if (memory<u8>(ebp + eax * 8 + 0x9C2) == 0) goto at9BF0EB;
    fpu.push(memory<float>(esp + 0x58));
    fpu.push(memory<float>(esp + 0x54));
    fpu.push(memory<float>(esp + 0x5C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D049FC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BF0EB;
    fpu.push(memory<float>(ebx + 0xC64));
    esp -= 8;
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0xC64));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x146);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BEF8E;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9BEF9C;
at9BEF8E:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x14);
at9BEF9C:
    fpu.push(memory<float>(ebx + 0xC68));
    esp -= 8;
    memory<float>(esp + 0x30) = float(fpu.pop());
    memory<u32>(esp + 0x3C) = x0.u[0];
    fpu.push(memory<float>(ebp + 0xC68));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x19D);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BEFE5;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9BEFF3;
at9BEFE5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x14);
at9BEFF3:
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x50);
    ecx = ebx;
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x1D2);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x50);
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x1E0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x1E9);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BF031;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9BF03F;
at9BF031:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x14);
at9BF03F:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x38);
    ecx = ebp;
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x21F);
    memory<double>(esp + 0x3C) = fpu.pop();
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x38);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x22C);
    fpu[0] = fpu.sub(memory<double>(esp + 0x3C), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BF078;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9BF086;
at9BF078:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x14);
at9BF086:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEDF5C); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(esp + 0x34))) goto at9BF0EB;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D20A18); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > memory<float>(esp + 0x28))) goto at9BF0EB;
    if (!(x1.f[0] > memory<float>(esp + 0x1C))) goto at9BF0EB;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9BF0EB;
    memory<u8>(ebx + 0x520) = u8(1);
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx + 0x18);
    memory<u32>(edx + 0x270) = ebp;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x2A9);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::planes::BSP_PlaneUnit_CopyLeaderVelocity_Provisional, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x2B1);  // PlaneUnit_CopyLeaderVelocity_Provisional
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x5Cu;
    c.esp = esp + 8; return;
at9BF0EB:
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax + 0x18);
    x0 = {};
    memory<u32>(ecx + 0x270) = 0;
    { const u8 left = memory<u8>(esi + 0x84), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x28) = x0.u[0];
    if (zero) goto at9BF29C;
    if (ebp == 0) goto at9BF29C;
    if (memory<u8>(ebp + 0xC8) != 0) goto at9BF12E;
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x2FE);  // EntityPose_RefreshWorld
at9BF12E:
    eax = ebp + 0xCC;
    push(c, eax);
    edx = esp + 0x40;
    push(c, edx);
    ecx = esi + 0x78;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x312);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    ecx = ebx;
    memory<u32>(esp + 0x50) = x0.u[0];
    enter(c, esp, game::exe::fn::entity::inverseOf, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x33D);  // EntityPose_GetDerivedAffineInverse
    push(c, eax);
    eax = esp + 0x40;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x34C);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A24C); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x50) = x0.u[0];
    if (carry || zero) goto at9BF29C;
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0x44));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x40), fpu[0]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x48));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BF1DB;
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
    goto at9BF1E9;
at9BF1DB:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x48);
at9BF1E9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7818); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9BF295;
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x3D3);  // Math_AbsFloatByRef_Provisional
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7818));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BF295;
    fpu.push(memory<float>(esp + 0x4C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D88));
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    memory<float>(esp + 0x20) = float(fpu.pop());
    edx = esp + 0x2C;
    ecx = esp + 0x20;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x41F);  // Math_ClampFloatByRef
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3814); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE7630));
    edx = esp + 0x34;
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05EA4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    edx = esp + 0x2C;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x45F);  // Math_ClampFloatByRef
    memory<float>(esp + 0x28) = float(fpu.pop());
    goto at9BF29C;
at9BF295:
    memory<u8>(esi + 0x84) = u8(0);
at9BF29C:
    eax = memory<u32>(esi + 0x2C);
    edx = memory<u32>(ebx);
    eax += 0xAB0u;
    memory<u32>(esp + 0x14) = eax;
    eax = memory<u32>(edi);
    eax = memory<u32>(eax + 4);
    eax += 0xAB0u;
    memory<u32>(esp + 0x10) = eax;
    eax = memory<u32>(edx + 0x50);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x48F);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x50);
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x49D);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x4A6);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x38) = float(fpu.pop());
    esp -= 8;
    fpu.push(memory<float>(ebx + 0xC70));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0xC70));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x4D5);  // Math_SubtractWrappedAngle
    { const u32 bits = memory<u32>(ebp + 0xC68); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x3C) = float(fpu.pop());
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9BF322;
    memory<u32>(esp + 0x34) = x0.u[0];
    goto at9BF334;
at9BF322:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    memory<u32>(esp + 0x34) = x1.u[0];
at9BF334:
    fpu.push(memory<float>(esp + 0x34));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x533);  // Math_InterpolateClamped
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    ecx = memory<u32>(esp + 0x14);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    edx = memory<u32>(esp + 0x10);
    eax = memory<u32>(esi + 0x6C);
    esp -= 8;
    memory<double>(esp + 0x50) = fpu[0];
    fpu.push(memory<float>(ecx + 0xA8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 0xA8));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x70));
    fpu.push(memory<float>(eax + 0x6C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu.push(memory<float>(eax + 0x74));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x5C));
    fpu.push(memory<float>(eax + 0x78));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x68));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0xC64));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0xC64));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x5C1);  // Math_SubtractWrappedAngle
    fpu.push(memory<float>(esp + 0x18));
    ecx = memory<u32>(esp + 0x14);
    { const double copy = fpu[0]; fpu.push(copy); }
    edx = memory<u32>(esp + 0x10);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    eax = memory<u32>(esi + 0x6C);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xA4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 0xA4));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x80));
    fpu.push(memory<float>(eax + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(eax + 0x84));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x58));
    fpu.push(memory<float>(eax + 0x88));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x64));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    esp -= 8;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0xC68));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0xC68));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x672);  // Math_SubtractWrappedAngle
    ecx = memory<u32>(esp + 0x14);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xA0));
    edx = memory<u32>(esp + 0x10);
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 0xA0));
    eax = memory<u32>(esi + 0x6C);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x90));
    fpu.push(memory<float>(eax + 0x8C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x98));
    fpu.push(memory<float>(eax + 0x94));
    eax = memory<u32>(esi + 0x2C);
    fpu[0] = fpu.mul(fpu[0], memory<double>(esp + 0x48));
    { const u32 bits = memory<u32>(eax + 0xC68); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x3C) = float(fpu.pop());
    if (carry || zero) goto at9BF518;
    x0 = x1;
    goto at9BF524;
at9BF518:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
at9BF524:
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_CE3800); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x10) = x0.u[0];
    if (carry || zero) goto at9BF6E9;
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx + 4);
    { const u8 left = memory<u8>(eax + 0x10C), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = eax;
    if (!zero) goto at9BF56C;
    ecx = eax;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x720);  // EntityPose_RefreshWorld
    eax = memory<u32>(esp + 0x18);
    edx = eax + 0xCC;
    ecx = eax + 0x110;
    memory<u8>(eax + 0x10C) = u8(1);
    enter(c, esp, game::exe::fn::math::invertAffine, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x73C);  // Matrix_BuildOrthogonalScaledAffineInverse
at9BF56C:
    edx = memory<u32>(esp + 0x18);
    edx += 0x110u;
    push(c, edx);
    eax = esp + 0x20;
    push(c, eax);
    ecx = esi + 0x44;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x754);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x50) = x0.u[0];
    if (!carry && !zero) goto at9BF5BB;
    memory<u32>(esp + 0x50) = x1.u[0];
at9BF5BB:
    edx = esp + 0x48;
    ecx = esp + 0x60;
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x798);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<u32>(esp + 0x4C) = x0.u[0];
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DB0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9BF613;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9BF634;
at9BF613:
    { const u32 bits = memory<u32>(esp + 0x1C); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9BF62E;
    memory<u32>(esp + 0x18) = x0.u[0];
    goto at9BF634;
at9BF62E:
    memory<u32>(esp + 0x18) = x1.u[0];
at9BF634:
    fpu.push(memory<float>(esp + 0x4C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BF65C;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    goto at9BF675;
at9BF65C:
    { const u32 bits = memory<u32>(esp + 0x1C); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9BF66F;
    memory<u32>(esp + 0x1C) = x0.u[0];
    goto at9BF675;
at9BF66F:
    memory<u32>(esp + 0x1C) = x1.u[0];
at9BF675:
    fpu.push(memory<float>(esp + 0x10));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x878);  // Math_InterpolateClamped
    memory<float>(esp + 0x34) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x8AF);  // Math_InterpolateClamped
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x28) = float(fpu.pop());
at9BF6E9:
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(esp + 0x28); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0x29C) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x34); x1 = {}; x1.u[0] = bits; }
    memory<u8>(eax + 0x2A0) = u8(1);
    ecx = 0;
    memory<u32>(eax + 0x2D0) = ecx;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    memory<u32>(eax + 0x284) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEE07C); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(eax + 0x288) = u8(1);
    memory<u32>(eax + 0x2D4) = ecx;
    if (carry || zero) goto at9BF75A;
    eax = memory<u32>(edi);
    eax = memory<u32>(eax + 0x18);
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x290) = x0.u[0];
    memory<u8>(eax + 0x294) = u8(1);
    memory<u32>(eax + 0x2CC) = ecx;
    goto at9BF793;
at9BF75A:
    ecx = memory<u32>(esi + 0x2C);
    fpu.push(memory<float>(ecx + 0xC68));
    edx = memory<u32>(esp + 0x14);
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 0xA0));
    ecx = esp + 0x34;
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x94A);  // Math_WrapAngleInPlace_Provisional
    eax = memory<u32>(edi);
    fpu.push(memory<float>(esp + 0x34));
    eax = memory<u32>(eax + 0x18);
    memory<float>(eax + 0x2C4) = float(fpu.pop());
    memory<u32>(eax + 0x2CC) = 1;
at9BF793:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x38);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x96D);
    memory<double>(esp + 0x48) = fpu.pop();
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x38);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0x97A);
    fpu[0] = fpu.sub(memory<double>(esp + 0x48), fpu[0]);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFBC84); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE6848); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3850); x2 = {}; x2.u[0] = bits; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    if (carry || zero) goto at9BF836;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9BF836;
    if (!(x0.f[0] > x2.f[0])) goto at9BF7FC;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    goto at9BF82A;
at9BF7FC:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9BF80F;
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    goto at9BF82C;
at9BF80F:
    if (!(x0.f[0] > x3.f[0])) goto at9BF81E;
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    goto at9BF82C;
at9BF81E:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
at9BF82A:
    std::swap(fpu[0], fpu[1]);
at9BF82C:
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    std::swap(fpu[0], fpu[1]);
at9BF836:
    { const u32 bits = memory<u32>(esp + 0x5C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x4 = {}; x4.u[0] = bits; }
    { const double left = x4.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x10) = x0.u[0];
    if (carry || zero) goto at9BF8B9;
    if (!(x0.f[0] > x1.f[0])) goto at9BF8B9;
    if (!(x0.f[0] > x2.f[0])) goto at9BF86F;
    fpu.push(memory<float>(esp + 0x5C));
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9BF8BB;
at9BF86F:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9BF88A;
     fpu.drop();
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9BF8BB;
at9BF88A:
    if (!(x0.f[0] > x3.f[0])) goto at9BF8A1;
     fpu.drop();
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9BF8BB;
at9BF8A1:
    fpu.push(memory<float>(esp + 0x5C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9BF8BB;
at9BF8B9:
     fpu.drop();
at9BF8BB:
    eax = memory<u32>(esi + 0x6C);
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0xA0));
    memory<float>(esi + 0x90) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x9C));
    eax = memory<u32>(edi);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esi + 0x94) = float(fpu[0]);
    ecx = memory<u32>(eax + 4);
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x90));
    edx = memory<u32>(ecx);
    esi = memory<u32>(eax + 8);
    eax = memory<u32>(edx + 0x38);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xACB);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xAE2);  // PlaneClass_LevelFlightSpeed
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D20A10));
    esp -= 8;
    ecx = esi;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xB03);  // PlaneClass_LevelFlightSpeed
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D20A08));
    push(c, ecx);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xB1A);  // Math_InterpolateClamped
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x34));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BF964;
    { const u32 bits = memory<u32>(esp + 0x34); x2 = {}; x2.u[0] = bits; }
    goto at9BF96A;
at9BF964:
    { const u32 bits = memory<u32>(esp + 0x28); x2 = {}; x2.u[0] = bits; }
at9BF96A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(edi);
    x1 = {};
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x0.f[0] -= x2.f[0];
    if (!(x1.f[0] > x0.f[0])) goto at9BF990;
    x0 = x1;
    goto at9BF998;
at9BF990:
    if (!(x0.f[0] > x3.f[0])) goto at9BF998;
    x0 = x3;
at9BF998:
    if (x1.f[0] > x2.f[0]) goto at9BF9AA;
    if (!(x2.f[0] > x3.f[0])) goto at9BF9A7;
    x1 = x3;
    goto at9BF9AA;
at9BF9A7:
    x1 = x2;
at9BF9AA:
    memory<u32>(eax + 0x278) = x1.u[0];
    memory<u8>(eax + 0x27C) = u8(1);
    memory<u32>(eax + 0x2A8) = x0.u[0];
    memory<u8>(eax + 0x2AC) = u8(1);
    memory<u32>(eax + 0x2D8) = 0;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xBA7);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x66C));
    edx = memory<u32>(edi);
    ecx = memory<u32>(edx + 0x1C);
    memory<float>(ecx + 0x40) = float(fpu.pop());
    goto at9BFD39;
at9BF9EA:
    ebp = esi + 0x44;
    push(c, ebp);
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xBC5);  // PilotBot_CommandHeadingToPoint
    edx = memory<u32>(esi + 0x6C);
    eax = memory<u32>(edi);
    fpu.push(memory<float>(edx + 0x38));
    ecx = memory<u32>(eax + 0x18);
    memory<float>(ecx + 0x2E8) = float(fpu.pop());
    edx = memory<u32>(edi);
    ebx = memory<u32>(edx + 4);
    if (memory<u8>(ebx + 0xC8) != 0) goto at9BFA1B;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xBEB);  // EntityPose_RefreshWorld
at9BFA1B:
    fpu.push(memory<float>(ebp));
    x0 = {};
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0xFC));
    ecx = esp + 0x54;
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x104));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xC17);  // Vector3_LengthFloatThreshold
    eax = memory<u32>(edi);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    ebx = memory<u32>(eax + 4);
    if (memory<u8>(ebx + 0xC8) != 0) goto at9BFA60;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xC30);  // EntityPose_RefreshWorld
at9BFA60:
    fpu.push(memory<float>(esi + 0x30));
    x0 = {};
    memory<float>(esp + 0x48) = float(fpu.pop());
    ecx = esp + 0x54;
    fpu.push(memory<float>(esi + 0x38));
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0xFC));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x104));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xC7C);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x3C));
    { const u32 bits = memory<u32>(esi + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 0x34));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BFADB;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9BFAE1;
at9BFADB:
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
at9BFAE1:
    fpu.push(memory<float>(esi + 0x48));
    ecx = memory<u32>(edi);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x64));
    ebx = memory<u32>(ecx + 4);
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x34) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x38) = float(fpu.pop());
    if (!zero) goto at9BFB0F;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xCDF);  // EntityPose_RefreshWorld
at9BFB0F:
    fpu.push(memory<float>(esi + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0xFC));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x104));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu.push(memory<float>(esp + 0x54));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9BFB60;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9BFB6B;
at9BFB60:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x10) = x0.u[0];
at9BFB6B:
    fpu.push(memory<float>(esp + 0x54));
    edx = memory<u32>(edi);
    fpu.push(memory<float>(esp + 0x10));
    ebx = memory<u32>(edx + 4);
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (!zero) goto at9BFBA2;
    ecx = ebx;
     fpu.drop();
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xD6E);  // EntityPose_RefreshWorld
    fpu.push(memory<float>(esp + 0x10));
at9BFBA2:
    { const u32 bits = memory<u32>(ebx + 0xEC); x0 = {}; x0.u[0] = bits; }
    eax = ebx + 0xCC;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x28); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0x6C);
    fpu.push(memory<float>(eax));
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BFBDE;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at9BFBE4;
at9BFBDE:
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
at9BFBE4:
    eax = memory<u32>(edi);
    ebx = memory<u32>(eax + 4);
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x34) = x0.u[0];
    if (!zero) goto at9BFBFF;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xDCF);  // EntityPose_RefreshWorld
at9BFBFF:
    fpu.push(memory<float>(esp + 0x34));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x100));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xDF6);  // PilotBot_CommandPitchToPoint_Provisional
    fpu.push(memory<float>(esp + 0x2C));
    ecx = memory<u32>(edi);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    ecx = memory<u32>(ecx + 8);
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xE16);  // PlaneClass_LevelFlightSpeed
    ecx = memory<u32>(esi + 0x2C);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A390));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xE2A);
    edx = memory<u32>(edi);
    memory<float>(esp + 0x34) = float(fpu.pop());
    eax = memory<u32>(edx + 8);
    fpu.push(memory<float>(eax + 0x188));
    ecx = memory<u32>(esi + 0x2C);
    eax += 0x188u;
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x34));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9BFC8B;
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    goto at9BFC91;
at9BFC8B:
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
at9BFC91:
    eax = memory<u32>(esi + 0x6C);
    fpu.push(memory<float>(esp + 0x10));
    esp -= 0xCu;
    memory<float>(esp + 8) = float(fpu.pop());
    memory<u32>(esp + 0x40) = x0.u[0];
    fpu.push(memory<float>(eax + 0x4C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xE95);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xEA6);  // Math_InterpolateClamped
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    esi = memory<u32>(esi + 0x6C);
    eax = memory<u32>(edi);
    ebx = memory<u32>(eax + 0x18);
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x28));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xEDF);  // Math_InterpolateClamped
    memory<float>(ebx + 0x2B4) = float(fpu.pop());
    memory<u8>(ebx + 0x2B0) = u8(0);
    memory<u32>(ebx + 0x2D8) = 1;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xEFB);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x670));
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx + 0x1C);
    memory<float>(edx + 0x40) = float(fpu.pop());
at9BFD39:
    edi = memory<u32>(edi);
    esi = memory<u32>(edi + 0x18);
    edi = memory<u32>(edi + 0x1C);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xF18);  // PilotCommand_GetPitchTargetOrLive
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotTask_CommandedHeading, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xF23);  // BotTask_CommandedHeading
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::other::BSP_BotStateFollow_CommandStep + 0xF2E);  // Bot_SetDirectionFromHeadingPitch
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x5Cu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_BotStateFollow_CommandStep), "auto_ai", "BotStateFollow_CommandStep", enter_9BEE30},
};
const bool installed = install(rows);
}  // namespace
}
