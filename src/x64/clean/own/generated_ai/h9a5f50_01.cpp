// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9a5f50_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9a5f50 {
namespace {
Vec2 wayTo(const Vec3* to, const Vec3& from) { return {to->x - from.x, to->z - from.z}; }

// 9A5F50
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_9A5F50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x2Cu;
    push(c, esi);
    esi = ecx;
    if (memory<u32>(esi + 4) == 0) goto at9A62EE;
    eax = memory<u32>(esi + 0xC);
    if (eax == 0) goto at9A62EE;
    if (memory<u8>(eax + 0x3AD) != 0) goto at9A5F8A;
    x0 = {};
    memory<u32>(esi + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x31);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x49C));
    memory<float>(esi + 0x38) = float(fpu.pop());
at9A5F8A:
    ecx = memory<u32>(esi + 0xC);
    fpu.push(memory<float>(ecx + 0x394));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 4));
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A5FB4;
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    goto at9A5FBA;
at9A5FB4:
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
at9A5FBA:
    memory<u32>(esi + 0x3C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x394));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x38));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<float>(esp + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A5FE6;
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    goto at9A5FEC;
at9A5FE6:
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
at9A5FEC:
    ecx = memory<u32>(esi + 4);
    push(c, edi);
    push(c, 0);
    memory<u32>(esi + 0x38) = x0.u[0];
    enter(c, esp, game::exe::fn::armedPlane::carriesDepthCharge, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0xAC);  // WeaponController_HasDepthChargeOrdnance
    memory<u8>(esi + 0x74) = u8(u8(eax));
    eax = memory<u32>(esi + 0x94);
    if (eax == 0) goto at9A62D7;
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(ecx + 0x54);
    edx = edx * 0x34u;
    { const u8 left = memory<u8>(edx + eax + 0x1F8), right = 0, result = u8(left - right); zero = result == 0; }
    eax = edx + eax + 0x1E8;
    if (zero) goto at9A602C;
    eax = memory<u32>(eax + 8);
    goto at9A602F;
at9A602C:
    eax = memory<u32>(eax + 4);
at9A602F:
    if (s32(eax) < 1) goto at9A6299;
    fpu.push(memory<float>(esp + 0x38));
    push(c, ecx);
    ecx = esi + 0x7C;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0xF8);  // BotApproachTargetRef_Update
    x0 = {};
    memory<u32>(esi + 0x70) = x0.u[0];
at9A6050:
    edi = memory<u32>(esi + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9A6063;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x113);  // EntityPose_RefreshWorld
at9A6063:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x120);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    ecx = esp + 0x1C;
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x152);  // Vector2f_LengthWithCutoff
    ecx = esp + 0x1C;
    memory<float>(esi + 0x48) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Geometry_HeadingAngle, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x15E);  // Geometry_HeadingAngle
    memory<float>(esi + 0x4C) = float(fpu.pop());
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    enter(c, esp, edx, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x16B);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x4C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x17D);  // Math_SubtractWrappedAngle
    { const u8 left = memory<u8>(esi + 0x75), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esi + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x48));
    fpu.push(memory<float>(esi + 0x44));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    if (zero) goto at9A62F5;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9A62FF;
    ecx = memory<u32>(esi + 0xC);
    enter(c, esp, game::exe::fn::pilotControl::altLoadoutActive, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x1A8);  // PilotControl_AltLoadoutActive
    if (u8(eax) != 0) goto at9A62FF;
at9A6100:
    eax = 0;
at9A6102:
    { const u8 left = memory<u8>(esi + 0x74), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x75) = u8(u8(eax));
    if (zero) goto at9A63F2;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_BotApproachDepthCharge_UpdateFallLead, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x1C6);  // BotApproachDepthCharge_UpdateFallLead
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x1D0);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x48));
    edx = esp + 0x1C;
    memory<double>(esp + 8) = fpu.pop();
    ecx = esp + 0x10;
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x1F6);  // Math_MaxFloatByRef
    fpu[0] = fpu.div(memory<double>(esp + 8), fpu[0]);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3930); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x1C;
    ecx = esp + 0x10;
    memory<u32>(esp + 0x10) = x0.u[0];
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x219);  // Math_MinFloatByRef
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x6C));
    push(c, ecx);
    ecx = esi + 0x7C;
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotApproachTargetRef_SetProjTimeClamped, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x230);  // BotApproachTargetRef_SetProjTimeClamped
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(esi + 0x64));
    eax = memory<u32>(ecx);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    eax = memory<u32>(eax + 0x34);
    edx = esp + 0x10;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x246);
    fpu.push(memory<float>(eax));
    fpu.push(memory<float>(esp + 0x1C));
    edi = memory<u32>(esi + 4);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (!zero) goto at9A61C9;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x279);  // EntityPose_RefreshWorld
at9A61C9:
    fpu.push(memory<float>(esp + 0x28));
    x0 = {};
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0xFC));
    eax = esp + 0x1C;
    push(c, eax);
    ecx = esi;
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esi + 0xF8) = float(fpu.pop());
    edx = memory<u32>(esi);
    edx = memory<u32>(edx);
    memory<u32>(esi + 0xF4) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x2D9);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xF0));
    ecx = esp + 0x10;
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xF8));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0x14) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x30B);  // Vector2f_LengthWithCutoff
    edi = memory<u32>(esi + 4);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::other::BSP_Geometry_HeadingAngle, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x31B);  // Geometry_HeadingAngle
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x50);
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x328);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x331);  // Math_SubtractWrappedAngle
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A6309;
    { const u32 bits = memory<u32>(esp + 8); x0 = {}; x0.u[0] = bits; }
    goto at9A6317;
at9A6299:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED724); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esi + 0x48))) goto at9A6050;
    fpu.push(memory<float>(esi + 0x70));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esi + 0x70) = float(fpu.pop());
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x36A);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x4BC));
    fpu.push(memory<float>(esi + 0x70));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A6050;
    push(c, 0);
    ecx = esi + 0x7C;
    enter(c, esp, game::exe::fn::ai::BSP_BotApproachTargetRef_SetTarget, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x387);  // BotApproachTargetRef_SetTarget
at9A62D7:
    x0 = {};
    memory<u8>(esi + 0x75) = u8(0);
    memory<u32>(esi + 0x68) = x0.u[0];
at9A62E3:
    fpu.push(memory<float>(esi + 0x54));
    edi = pop(c);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esi + 0x54) = float(fpu.pop());
at9A62EE:
    esi = pop(c);
    esp += 0x2Cu;
    c.esp = esp + 8; return;
at9A62F5:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A6100;
at9A62FF:
    eax = 1;
    goto at9A6102;
at9A6309:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 8);
at9A6317:
    fpu.push(memory<float>(esp + 0x1C));
    memory<u32>(esp + 0x10) = x0.u[0];
    memory<u32>(esi + 0x68) = x0.u[0];
    memory<double>(esp + 0x28) = fpu.pop();
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4B0); x0 = {}; x0.u[0] = bits; }
    edi = esi + 0x58;
    edx = edi;
    ecx = esp + 8;
    memory<u32>(esp + 8) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x3F6);  // Math_MaxFloatByRef
    fpu.push(memory<double>(esp + 0x28));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A6370;
    fpu.push(memory<float>(esi + 0x48));
    x0 = {};
    memory<float>(esi + 0x60) = float(fpu.pop());
    edi = pop(c);
    fpu.push(memory<float>(esi + 0x54));
    memory<u32>(esi + 0x5C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esi + 0x54) = float(fpu.pop());
    esi = pop(c);
    esp += 0x2Cu;
    c.esp = esp + 8; return;
at9A6370:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 8) = x0.u[0];
    fpu.push(memory<float>(esp + 8));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esi + 0x60) = float(fpu[0]);
    fpu.push(memory<float>(edi));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9A63D6;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A210));
    edi = pop(c);
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    memory<float>(esi + 0x60) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x5C));
    memory<float>(esi + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x54));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esi + 0x54) = float(fpu.pop());
    esi = pop(c);
    esp += 0x2Cu;
    c.esp = esp + 8; return;
at9A63D6:
    x0 = {};
     fpu.drop();
    fpu.push(memory<float>(esi + 0x54));
    edi = pop(c);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<u32>(esi + 0x5C) = x0.u[0];
    memory<float>(esi + 0x54) = float(fpu.pop());
    esi = pop(c);
    esp += 0x2Cu;
    c.esp = esp + 8; return;
at9A63F2:
    fpu.push(0.0);
    push(c, ecx);
    ecx = esi + 0x7C;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotApproachTargetRef_SetProjTimeClamped, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x4B0);  // BotApproachTargetRef_SetProjTimeClamped
    edi = memory<u32>(esi + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9A6413;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x4C3);  // EntityPose_RefreshWorld
at9A6413:
    fpu.push(memory<float>(edi + 0xFC));
    x0 = {};
    memory<float>(esi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    memory<float>(esi + 0xF8) = float(fpu.pop());
    edi = memory<u32>(esi + 0xC);
    ecx = edi;
    memory<u32>(esi + 0x58) = x0.u[0];
    memory<u32>(esi + 0x68) = x0.u[0];
    enter(c, esp, game::exe::fn::pilotControl::altLoadoutActive, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x4FE);  // PilotControl_AltLoadoutActive
    if (u8(eax) != 0) goto at9A62E3;
    ecx = memory<u32>(edi + 0x3D0);
    if (ecx == memory<u32>(esi + 4)) goto at9A64B7;
    enter(c, esp, game::exe::fn::entity::worldPosition, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x516);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x10) = float(fpu.pop());
    ecx = esp + 0x28;
    fpu.push(memory<float>(eax + 8));
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x530);
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    ecx = esp + 8;
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::other::BSP_BotApproachDepthCharge_Update + 0x55E);  // Vector2f_LengthWithCutoff
    fpu.push(memory<float>(esi + 0x44));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A64DD;
at9A64B7:
    fpu.push(memory<float>(esi + 0x48));
    fpu.push(memory<float>(esi + 0x44));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A64DD;
    fpu.push(memory<float>(esi + 0x54));
    eax = 1;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x38));
    edi = pop(c);
    memory<u8>(esi + 0x75) = u8(u8(eax));
    memory<float>(esi + 0x54) = float(fpu.pop());
    esi = pop(c);
    esp += 0x2Cu;
    c.esp = esp + 8; return;
at9A64DD:
    fpu.push(memory<float>(esi + 0x54));
    eax = 0;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x38));
    edi = pop(c);
    memory<u8>(esi + 0x75) = u8(u8(eax));
    memory<float>(esi + 0x54) = float(fpu.pop());
    esi = pop(c);
    esp += 0x2Cu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_Update), "auto_ai", "BotApproachDepthCharge_Update", enter_9A5F50},
};
extern "C" const x32::Fn k3a_009A5F50 = enter_9A5F50; extern "C" void k3_009A5F50(x32::Cpu& c) { k3a_009A5F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
