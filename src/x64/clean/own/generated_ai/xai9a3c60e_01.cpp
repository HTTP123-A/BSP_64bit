// xai9a3c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a3c60e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a3c60e {
namespace {
// 9A3C60
void BotStateDepthChargeGoAway_Enter(BotApproachDepthCharge* self) {
    const s32 value = g_F876B0 & 0x80000001u;
    bool yes = value == 0;
    if (value < 0) yes = ((value - 1) | 0xFFFFFFFEu) == 0xFFFFFFFFu;
    const float x = yes ? 1.0f : -1.0f;
    auto* planeClass_0 = as<BotApproachDepthCharge>(self->dropBalance2c.planeClass_0.get());
    self->range48 = x;
    float x_394{};
    if (planeClass_0->field_74 == 0) {
        x_394 = planeClass_0->aimAltSpread34->field_394;
    }
    else {
        x_394 = planeClass_0->runIn60;
    }
    self->flyAbove40.field_0 = x_394;
    planeClass_0->field_76 = 0;
    auto* planeClass_8 = as<Object_10>(self->dropBalance2c.planeClass_0->planeClass_8.get());
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 2e+02f, 4e+02f);
    self->attackRange44 = uniformFloatRange + planeClass_8->field_268;
}

// 9A3CF0
float BotStateDepthChargeGoAway_Heading(BotStateDepthChargeGoAway* self) {
    auto* child_4 = self->field_4.get();
    auto* entityPose_4 = child_4->entityPose_4.get();
    const s32 value_48 = child_4->field_48;
    const s32 value_1C = self->field_1C;
    Object_12 local{};
    const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(child_4, 0, {&local}), entityPose_4, value_1C, &self->field_20, value_48, 1.0f);
    auto* child_42 = self->field_4.get();
    local.field_C.x = 6e+01f;
    local.field_C.y = 5e+01f;
    local.field_C.z = 8e+01f;
    local.field_0 = 0.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    exe::Bot_NearFieldUnitAvoidanceProbe(child_42->bot_C, child_42->entityPose_4, &local.field_C, &local.field_24, &local.field_18, &local, 1);
    const float x = -local.field_24.x * local.field_18.y * local.field_18.z;
    float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(flyToPointHeading, callVirtualFloat(self->field_4->entityPose_4.get(), 20));
    if (-0.43633232f > subtractWrappedAngle) {
        subtractWrappedAngle = -0.43633232f;
    }
    else if (subtractWrappedAngle > 0.43633232f) subtractWrappedAngle = 0.43633232f;
    if ((subtractWrappedAngle > 0.0f && 0.0f > x) || (0.0f > subtractWrappedAngle && x > 0.0f)) {
        subtractWrappedAngle = x * 0.5235988f + subtractWrappedAngle;
    }
    return exe::Math_AddWrappedAngle(callVirtualFloat(self->field_4->entityPose_4.get(), 20), subtractWrappedAngle);
}

// 9A3E70
void BotStateDepthChargeGoAway_Tick(BotApproachDepthCharge* self, u32) {
    const s32 pilotCommand_18 = self->dropBalance2c.planeClass_0->pilotCommand_18.address;
    auto* pilotBot = &self->dropBalance2c;
    pointer<Object_15>(pilotCommand_18)->field_278 = 1.0f;
    pointer<Object_15>(pilotCommand_18)->field_27C = 1;
    pointer<Object_15>(pilotCommand_18)->field_2AC = 1;
    pointer<Object_15>(pilotCommand_18)->field_2A8 = 0.0f;
    pointer<Object_15>(pilotCommand_18)->field_2D8 = 0;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, self->flyAbove40.field_0, 1.0f);
    auto* pilotCommand_182 = pilotBot->planeClass_0->pilotCommand_18.get();
    pilotCommand_182->field_2C0 = exe::BotStateDepthChargeGoAway_Heading(self);
    pilotCommand_182->field_2CC = 2;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    pilotBot->planeClass_0->bot_1C->field_40 = singleton->field_674;
    auto* planeClass_0 = pilotBot->planeClass_0.get();
    auto* bot_1C = planeClass_0->bot_1C.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(planeClass_0->pilotCommand_18);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotStateDepthChargeGoAway_Heading(self), pitchTargetOrLive);
}

// 9A3FA0
bool BotApproachDepthCharge_InReleaseWindow(BotApproachDepthCharge* self) {
    if (!(self->field_5C + self->field_58 > self->field_60)) return false;
    return true;
}

// 9A3FE0
void BotStateDepthChargeAim_Enter(BotApproachDepthCharge* self) {
    part<u8>(self->flyAbove40.field_0, 0) = 0;
    self->attackRange44 = 0.0f;
    part<u8>(self->flyAbove40.field_0, 1) = 0;
    exe::BotApproachDepthCharge_PickAimOffset(self->dropBalance2c.planeClass_0);
    exe::BotApproachDepthCharge_UpdateStickHalfLength(self->dropBalance2c.planeClass_0);
}

// 9A4010
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9A4010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x48u;
    push(c, ebx);
    ebx = ecx;
    fpu.push(memory<float>(ebx + 0x1C));
    eax = memory<u32>(ebx + 4);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x50));
    push(c, esi);
    esi = ebx + 4;
    push(c, edi);
    memory<float>(ebx + 0x1C) = float(fpu.pop());
    { const u32 bits = memory<u32>(eax + 0x4C); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(eax + 0x60));
    eax = memory<u32>(eax + 4);
    edx = memory<u32>(eax);
    memory<float>(esp + 0x58) = float(fpu.pop());
    ecx = eax;
    eax = memory<u32>(edx + 0x50);
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x36);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3AE8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE5444));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x71);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    esp -= 0x14u;
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F6F8));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F4C8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE398C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEB4D4));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0xB2);  // Math_InterpolateClamped
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3808); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    eax = memory<u32>(esi);
    push(c, 1);
    memory<float>(esp + 0x34) = float(fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    memory<u32>(esp + 0x38) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE77B0); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x28;
    push(c, ecx);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    edx = esp + 0x50;
    push(c, edx);
    memory<u32>(esp + 0x44) = x0.u[0];
    x0 = {};
    ecx = esp + 0x48;
    push(c, ecx);
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    ecx = memory<u32>(eax + 4);
    edx = esp + 0x40;
    push(c, edx);
    push(c, ecx);
    ecx = memory<u32>(eax + 0xC);
    enter(c, esp, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x117);  // Bot_NearFieldUnitAvoidanceProbe
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    { const u32 bits = memory<u32>(esp + 0x3C); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    memory<u32>(esp + 0x20) = x1.u[0];
    edx = memory<u32>(esp + 0x20);
    edx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x20) = edx;
    fpu.push(memory<float>(esp + 0x20));
    memory<u32>(esp + 0xC) = x0.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A421A;
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = -fpu[0];
    fpu.push(memory<float>(esp + 0x4C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x50));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x48));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9A41AC;
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at9A41D1;
at9A41AC:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(esp + 0xC))) goto at9A41C9;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at9A41D1;
at9A41C9:
     fpu.drop();
    memory<u32>(esp + 0xC) = x0.u[0];
at9A41D1:
    fpu.push(memory<float>(esp + 0x58));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F4C8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3868));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x1F4);  // Math_InterpolateClamped
    fpu.push(memory<float>(esp + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D19628));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0xC) = float(fpu.pop());
at9A421A:
    fpu.push(memory<float>(esp + 0xC));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x221);  // Math_AddWrappedAngle
    memory<float>(esp + 0x10) = float(fpu.pop());
    esp -= 8;
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x23C);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9A4274;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    goto at9A4288;
at9A4274:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A4282;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9A4288;
at9A4282:
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
at9A4288:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, ebp);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x296);  // Math_AddWrappedAngle
    eax = memory<u32>(esi);
    memory<float>(esp + 0x14) = float(fpu.pop());
    eax = memory<u32>(eax + 0x18);
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(eax + 0x2C0) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x70));
    memory<u32>(eax + 0x2CC) = 2;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3814));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE397C));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE77B0));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x2EA);  // Math_InterpolateClamped
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx + 0x18);
    memory<float>(edx + 0x2C8) = float(fpu.pop());
    eax = memory<u32>(esi);
    fpu.push(memory<float>(esp + 0x5C));
    ebp = memory<u32>(eax + 4);
    { const u8 left = memory<u8>(ebp + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(eax + 0x5C));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x58));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DD8));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    if (!zero) goto at9A4338;
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x328);  // EntityPose_RefreshWorld
at9A4338:
    fpu.push(memory<float>(esp + 0x1C));
    edi = memory<u32>(esi);
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A4350;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9A4356;
at9A4350:
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
at9A4356:
    fpu.push(memory<float>(ebp + 0x100));
    memory<u32>(esp + 0x1C) = x0.u[0];
    fpu.push(memory<float>(edi + 0x3C));
    esp -= 0x14u;
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x34));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE7630));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF4848));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF6560));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x3A7);  // Math_InterpolateClamped
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(edi + 0x48));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x40));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x34));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x3D4);  // PilotBot_CommandCruiseAltitude
    edi = memory<u32>(esi);
    fpu.push(memory<float>(esp + 0x5C));
    eax = memory<u32>(edi + 8);
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x190));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F6F4));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x30));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x40D);  // Math_InterpolateClamped
    memory<float>(esp + 0x10) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7818));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x444);  // Math_InterpolateClamped
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3804));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3814));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F6F4));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x47B);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    ebp = memory<u32>(edi + 4);
    { const u8 left = memory<u8>(ebp + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (!zero) goto at9A44A6;
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x496);  // EntityPose_RefreshWorld
at9A44A6:
    fpu.push(memory<float>(ebp + 0x100));
    edi = memory<u32>(esi);
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x34));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x34));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF1440));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x4F5);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    ecx = memory<u32>(edi + 8);
    push(c, ecx);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x50D);  // PlaneClass_LevelFlightSpeed
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x52C);  // Math_InterpolateClamped
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    ecx = memory<u32>(esi);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF3F20));
    eax = memory<u32>(ecx + 0x18);
    memory<u8>(eax + 0x2B0) = u8(0);
    memory<u32>(eax + 0x2D8) = 1;
    ebp = pop(c);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xC));
    memory<float>(eax + 0x2B4) = float(fpu.pop());
    ecx = memory<u32>(esi);
    { const u32 bits = memory<u32>(ecx + 0x50); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE380C))) goto at9A4582;
    eax = 1;
    goto at9A4584;
at9A4582:
    eax = 0;
at9A4584:
    fpu.push(memory<float>(esp + 0x58));
    memory<u8>(ebx + 0x18) = u8(u8(eax));
    fpu.push(memory<float>(ecx + 0x5C));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x58));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x58));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE4D70));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A465D;
    memory<u8>(ecx + 0x76) = u8(1);
    edx = memory<u32>(esi);
    memory<u32>(edx + 0x78) = 3;
    edi = memory<u32>(esi);
    eax = memory<u32>(edi + 0x94);
    if (eax == 0) goto at9A4661;
    if (memory<u8>(eax + 0x5D) != 0) goto at9A4661;
    if (memory<u8>(edi + 0x74) == 0) goto at9A4661;
    x0 = {};
    if (!(x0.f[0] > memory<float>(ebx + 0x1C))) goto at9A4661;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_BotApproachDepthCharge_InReleaseWindow, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x5DA);  // BotApproachDepthCharge_InReleaseWindow
    if (u8(eax) == 0) goto at9A4661;
    fpu.push(memory<float>(edi + 0x3C));
    ecx = memory<u32>(edi + 4);
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x34));
    memory<float>(esp + 0x58) = float(fpu.pop());
    enter(c, esp, game::exe::fn::entity::worldPosition, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x5F0);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax + 4));
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DD8));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A4661;
    eax = memory<u32>(esi);
    ecx = memory<u32>(eax + 4);
    enter(c, esp, game::exe::fn::planes::releaseOrdnance, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x615);  // Unit_RequestOrdnanceRelease
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6448));
    esi = memory<u32>(esi);
    memory<u32>(esi + 0x2C) += 0xFFFFFFFFu;
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3860));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateDepthChargeAim_Tick + 0x63B);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    edi = pop(c);
    esi = pop(c);
    memory<float>(ebx + 0x1C) = float(fpu.pop());
    ebx = pop(c);
    esp += 0x48u;
    c.esp = esp + 8; return;
at9A465D:
    memory<u8>(ecx + 0x76) = u8(0);
at9A4661:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x48u;
    c.esp = esp + 8; return;
}


// 9A4680
// to polish: 3 places without a name
void BotTaskDepthCharge_DestructApproachBlock(BotTaskDepthCharge* self, s32 extra) {
    exe::LandSharedState_Destroy(&self->field_38C.field_1C, extra);
    exe::LandSharedState_Destroy(&self->field_38C, extra);
    auto* landSharedState = advance(&self->field_284, 104);
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    exe::LandSharedState_Destroy(advance(&self->field_284, 72), extra);
    exe::LandSharedState_Destroy(advance(&self->field_284, 36), extra);
    exe::LandSharedState_Destroy(&self->field_284, extra);
    auto* landSharedState2 = as<LandSharedState>(&self->field_14C.field_98);
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    auto* landSharedState3 = &self->field_14C;
    exe::FollowObserverMember_Destroy(&landSharedState3->field_18);
    exe::LandSharedState_Destroy(landSharedState3, extra);
    exe::LandMoveToState_Destroy(&self->field_110);
    auto* botStateRegistry = !self ? nullptr : &self->tt;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_7C);
}

// 9A4890
void BotStateDepthChargeDone_Enter(BotApproachDepthCharge* self) {
    self->field_98 = -1.0f;
    exe::BotStateFollow_Enter_Provisional(self);
    auto* bot_C = as<PlaneSquadron>(self->dropBalance2c.planeClass_0->bot_C.get());
    bot_C->field_3E4 = 4;
    exe::PlaneSquadron_AssignFormationIndices(bot_C);
    self->field_8C = 1.0f;
}

// 9A48D0
s32 BotStateDepthChargeDone_Exit(BotApproachDepthCharge* self) {
    if (self->field_98 >= 0.0f) {
        exe::Unit_RequestOrdnanceRelease(self->dropBalance2c.planeClass_0->entityPose_4);
        auto* planeClass_0 = as<BotApproachDepthCharge>(self->dropBalance2c.planeClass_0.get());
        --planeClass_0->elapsed54;
    }
    return exe::BotStateFollow_Exit(self);
}

// 9A4CE0
BotApproachDepthCharge* function_9A4CE0(BotApproachDepthCharge* self, s32 extra, u32 arg1) {
    exe::FollowObserverMember_Destroy(&self->flyAbove40);
    exe::LandSharedState_Destroy(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9A4DC0
BotApproachDepthCharge* BotApproachDepthCharge_ConstructWithStates(BotApproachDepthCharge* self, Object_25* object, s32 arg2) {
    exe::BotApproachDepthCharge_Construct(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_FC;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const s32 offTrack68 = self->offTrack68;
    const float x = self->fallLead64 + self->releaseBias5c;
    self->table = kTable_BotApproachDepthCharge;
    botStateRegistry->profileWord00 = kTable_BotApproachDepthCharge_;
    exe::BotStateMoveTo_Construct(&self->field_110, self, arg2, x, x, offTrack68);
    exe::BotStateFollow_Construct(&self->field_14C, self, 1e+02f);
    auto* botStateFollow = as<BotStateFollow>(&self->field_14C.field_98);
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    botStateFollow->field_0 = kTable_BotApproachDepthCharge__;
    botStateFollow->field_98 = -1.0f;
    botStateFollow->field_9C = 0;
    exe::BotStateDepthChargeAttackRun_Construct(&self->field_284, self);
    self->botApproachDepthCharge_2AC.address = addressOf(self);
    self->field_2B4 = 0;
    self->field_2B8 = 0;
    self->field_2BC = 0;
    self->field_2B0 = 0;
    self->field_2A8 = kTable_BotApproachDepthCharge___;
    self->botApproachDepthCharge_2D0.address = addressOf(self);
    self->field_2D8 = 0;
    self->field_2DC = 0;
    self->field_2E0 = 0;
    self->field_2D4 = 0;
    self->field_2CC = kTable_BotApproachDepthCharge____;
    self->field_2E4 = 0;
    self->field_2E5 = 0;
    self->field_2E8 = 0.0f;
    auto* botStateFollow2 = &self->field_2EC;
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    botStateFollow2->field_0 = kTable_BotApproachDepthCharge__;
    botStateFollow2->field_98 = -1.0f;
    botStateFollow2->field_9C = 0;
    self->botApproachDepthCharge_390.address = addressOf(self);
    self->field_398 = 0;
    self->field_39C = 0;
    self->field_3A0 = 0;
    self->field_394 = 0;
    self->field_38C = kTable_BotApproachDepthCharge_____;
    self->field_3A4 = 5.0f;
    self->botApproachDepthCharge_3AC.address = addressOf(self);
    self->field_3B4 = 0;
    self->field_3B8 = 0;
    self->field_3BC = 0;
    self->field_3B0 = 0;
    self->field_3A8 = kTable_BotApproachDepthCharge______;
    self->field_3C0 = 0.0f;
    exe::BotTaskDepthCharge_RegisterStateNames(self);
    return self;
}

// 9A5000
// to polish: 22 places without a name
BotTaskDepthCharge* BotTaskDepthCharge_ConstructApproachBlockFromStream(BotTaskDepthCharge* self, Object_26* object, ArchiveReaderRef* archiveReaderRef) {
    exe::BotApproachDepthCharge_ConstructFromStream(self, object->field_50, archiveReaderRef);
    auto* botStateRegistry = &self->tt;
    exe::BotStateRegistry_Construct(botStateRegistry);
    self->state = kTable_BotApproachDepthCharge;
    botStateRegistry->profileWord00 = kTable_BotApproachDepthCharge_;
    Object_28 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_state_moveTo);
    exe::BotState_ConstructBase(&self->field_110, self, local.field_0, local.field_4, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    exe::BotStateFollow_Construct(&self->field_14C, self, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    auto* landSharedState = as<LandSharedState>(&self->field_14C.field_98);
    exe::BotStateFollow_Construct(landSharedState, self, local.field_8);
    landSharedState->field_0 = kTable_BotApproachDepthCharge__;
    landSharedState->field_98 = -1.0f;
    landSharedState->field_9C = 0;
    exe::BotStateDepthChargeAttackRun_Construct(&self->field_284, self);
    at<s32>(&self->field_284, 40) = addressOf(self);
    at<s32>(&self->field_284, 48) = 0;
    at<s32>(&self->field_284, 52) = 0;
    at<s32>(&self->field_284, 56) = 0;
    at<s32>(&self->field_284, 44) = 0;
    at<s32>(&self->field_284, 36) = kTable_BotApproachDepthCharge___;
    at<s32>(&self->field_284, 76) = addressOf(self);
    at<s32>(&self->field_284, 84) = 0;
    at<s32>(&self->field_284, 88) = 0;
    at<s32>(&self->field_284, 92) = 0;
    at<s32>(&self->field_284, 80) = 0;
    at<s32>(&self->field_284, 72) = kTable_BotApproachDepthCharge____;
    at<u8>(&self->field_284, 96) = 0;
    at<u8>(&self->field_284, 97) = 0;
    at<float>(&self->field_284, 100) = 0.0f;
    local.field_8 = bitsOf(1e+02f);
    auto* landSharedState2 = advance(&self->field_284, 104);
    exe::BotStateFollow_Construct(landSharedState2, self, local.field_8);
    landSharedState2->field_0 = kTable_BotApproachDepthCharge__;
    landSharedState2->field_98 = -1.0f;
    landSharedState2->field_9C = 0;
    self->field_38C.botTaskDepthCharge_4.address = addressOf(self);
    self->field_38C.field_C = 0;
    self->field_38C.field_10 = 0;
    self->field_38C.field_14 = 0;
    self->field_38C.field_8 = 0;
    self->field_38C.field_0 = kTable_BotApproachDepthCharge_____;
    self->field_38C.field_18.field_0 = 5.0f;
    at<s32>(&self->field_38C, 32) = addressOf(self);
    at<s32>(&self->field_38C, 40) = 0;
    at<s32>(&self->field_38C, 44) = 0;
    at<s32>(&self->field_38C, 48) = 0;
    at<s32>(&self->field_38C, 36) = 0;
    self->field_38C.field_1C = 1.9282052e-38f;
    at<float>(&self->field_38C, 52) = 0.0f;
    exe::BotTaskDepthCharge_RegisterStateNames(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9A4680(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskDepthCharge_DestructApproachBlock(incoming<BotTaskDepthCharge*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_9A4CE0(Cpu& c) { enterPrivate(c, 1, [&] { return function_9A4CE0(incoming<BotApproachDepthCharge*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDepthChargeGoAway_Enter), "auto_ai", "BotStateDepthChargeGoAway_Enter", GAME_MEMBER(BotStateDepthChargeGoAway_Enter)},
    {EXE_ROW(fn::other::BSP_BotStateDepthChargeGoAway_Heading), "auto_ai", "BotStateDepthChargeGoAway_Heading", GAME_MEMBER(BotStateDepthChargeGoAway_Heading)},
    {EXE_ROW(fn::ai::BotStateDepthChargeGoAway_Tick), "auto_ai", "BotStateDepthChargeGoAway_Tick", GAME_MEMBER(BotStateDepthChargeGoAway_Tick)},
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_InReleaseWindow), "auto_ai", "BotApproachDepthCharge_InReleaseWindow", GAME_MEMBER(BotApproachDepthCharge_InReleaseWindow)},
    {EXE_ROW(fn::ai::BotStateDepthChargeAim_Enter), "auto_ai", "BotStateDepthChargeAim_Enter", GAME_MEMBER(BotStateDepthChargeAim_Enter)},
    {EXE_ROW(fn::ai::BotStateDepthChargeAim_Tick), "auto_ai", "BotStateDepthChargeAim_Tick", enter_9A4010},
    {s32(game::exe::fn::ai::BSP_BotTaskDepthCharge_DestructApproachBlock), "auto_ai", "BotTaskDepthCharge_DestructApproachBlock", enter_9A4680},
    {EXE_ROW(fn::ai::BotStateDepthChargeDone_Enter), "auto_ai", "BotStateDepthChargeDone_Enter", GAME_MEMBER(BotStateDepthChargeDone_Enter)},
    {EXE_ROW(fn::ai::BotStateDepthChargeDone_Exit), "auto_ai", "BotStateDepthChargeDone_Exit", GAME_MEMBER(BotStateDepthChargeDone_Exit)},
    {s32(game::exe::fn::AI::fn_9A4CE0), "auto_ai", "function_9A4CE0", enter_9A4CE0},
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_ConstructWithStates), "auto_ai", "BotApproachDepthCharge_ConstructWithStates", GAME_MEMBER(BotApproachDepthCharge_ConstructWithStates)},
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_ConstructApproachBlockFro), "auto_ai", "BotTaskDepthCharge_ConstructApproachBlockFromStream", GAME_MEMBER(BotTaskDepthCharge_ConstructApproachBlockFromStream)},
};
extern "C" const x32::Fn k3a_009A3CF0 = GAME_MEMBER(BotStateDepthChargeGoAway_Heading); extern "C" void k3_009A3CF0(x32::Cpu& c) { k3a_009A3CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5000 = GAME_MEMBER(BotTaskDepthCharge_ConstructApproachBlockFromStream); extern "C" void k3_009A5000(x32::Cpu& c) { k3a_009A5000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A4DC0 = GAME_MEMBER(BotApproachDepthCharge_ConstructWithStates); extern "C" void k3_009A4DC0(x32::Cpu& c) { k3a_009A4DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A3FA0 = GAME_MEMBER(BotApproachDepthCharge_InReleaseWindow); extern "C" void k3_009A3FA0(x32::Cpu& c) { k3a_009A3FA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009A4680 = &::game::xai9a3c60e::enter_9A4680; extern "C" void k3_009A4680(x32::Cpu& c) { k3a_009A4680(c); }   // K3 direct target (batch 6: adapter of this module)
