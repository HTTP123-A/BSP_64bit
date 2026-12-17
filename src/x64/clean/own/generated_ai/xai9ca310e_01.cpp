// xai9ca310e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ca310e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ca310e {
namespace {
// 9CA310
bool BotApproachStrafe_TargetNotBomberKind(BotApproachStrafe* self) {
    auto* entityPose_4 = self->entityPose_4.get();
    if (!callVirtual<bool>(entityPose_4, 23, {16}) && !callVirtual<bool>(entityPose_4, 23, {22})) return true;
    return false;
}

// 9CA3B0
void BotApproachStrafe_SeedGlide(BotApproachStrafe* self) {
    const float x = float(std::atan2(double(self->field_C->field_398), double(self->field_34)));
    float x_E0 = self->field_14->field_E0;
    if (x_E0 > x) x_E0 = x;
    const float x2 = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.2f))) * x_E0;
    self->field_2C = x2;
    self->field_30 = exe::Math_TangentX87Float(x2);
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -1e+01f, 4e+01f);
    self->field_40 = uniformFloatRange + self->field_30 * self->field_34;
}

// 9CA680
Vec3* BotApproachStrafe_GetTargetPoint(BotTaskStrafe* self, Vec3* to) {
    to->x = self->field_74;
    to->y = self->field_78;
    to->z = self->field_7C;
    return to;
}

// 9CA780
void BotApproachStrafe_RearmTargetPoint(BotApproachStrafe* self) {
    const float x_E4 = self->field_14->field_E4;
    auto* botApproachTargetRef = &self->field_58;
    botApproachTargetRef->field_50 = x_E4;
    botApproachTargetRef->field_4C = x_E4;
    botApproachTargetRef->field_48 = x_E4;
    botApproachTargetRef->field_41 = 1;
    auto* child_14 = self->field_14.get();
    const float x_EC = child_14->field_EC;
    const float x_F0 = child_14->field_F0;
    const float x_F4 = child_14->field_F4;
    botApproachTargetRef->field_64 = child_14->field_E8;
    botApproachTargetRef->field_68 = x_EC;
    botApproachTargetRef->field_6C = x_F0;
    botApproachTargetRef->field_70 = x_F4;
    exe::BotApproachTargetRef_PickBodyFrameAimOffset(botApproachTargetRef);
    const s32 value_30 = self->field_58.field_30;
    const s32 value_18 = self->field_58.field_18;
    exe::PilotBot_OpportunisticRocketSetTarget(self->pilotBot_20, value_18, self->field_58.field_28, self->field_58.field_2C, value_30);
}

// 9CA820
s32 BotStateStrafeGoTowards_Enter(BotTaskStrafe* self) {
    self->field_20 = 0;
    exe::BotApproachStrafe_SeedGlide(self->field_4.botTask_0);
    auto* botTask_0 = as<BotApproachStrafe>(self->field_4.botTask_0.get());
    auto* child_8 = botTask_0->field_8.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.1f)));
    botTask_0->field_48 = uniformFloatRange * child_8->field_18C;
    return exe::BotApproachStrafe_RearmTargetPoint(self->field_4.botTask_0);
}

// 9CAC80
BotStateStrafeAttackRun* BotStateStrafeAttackRun_Construct(BotStateStrafeAttackRun* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateStrafeAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 9CAD00
float BotApproachStrafe_HorizontalDistanceToAim(BotApproachStrafe* self, BotTask* botTask) {
    auto* entityPose_4 = self->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, botTask);
    u32 local[3]{};
    auto* result = callVirtual<Vec3*>(self, 0 /* GetTargetPoint */, {local});
    const float x = result->x - entityPose_4->field_FC;
    const float x2 = result->z - entityPose_4->field_104;
    const float x3 = x * x + 0.0f * 0.0f + x2 * x2;
    if (!(x3 > 1e-10)) return 0.0f;
    return std::sqrt(x3);
}

// 9CB0F0
void BotStateStrafeAim_Enter(BotTaskStrafe* self) {
    self->field_1D = 0;
    self->field_1C = 0;
    self->field_18 = exe::Random_UniformFloatRange(1, s32(floatBits(0.2f)), s32(floatBits(0.8f)));
}

// 9CB1B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9CB1B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x24u;
    push(c, ebp);
    ebp = ecx;
    ecx = memory<u32>(ebp + 4);
    eax = memory<u32>(ecx + 0x18);
    fpu.push(memory<float>(ecx + 0x48));
    push(c, esi);
    memory<float>(eax + 0x2B4) = float(fpu.pop());
    esi = ebp + 4;
    memory<u8>(eax + 0x2B0) = u8(0);
    memory<u32>(eax + 0x2D8) = 1;
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    push(c, edi);
    edx = esp + 0x24;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x38);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x44);  // PilotBot_CommandHeadingToPoint
    edx = memory<u32>(esi);
    edi = memory<u32>(edx + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9CB209;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x59);  // EntityPose_RefreshWorld
at9CB209:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x66);
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(esp + 0x2C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9CB27D;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at9CB288;
at9CB27D:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xC) = x0.u[0];
at9CB288:
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0xC));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x18);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(eax + 0x2D0) = 1;
    memory<float>(eax + 0x2BC) = float(fpu.pop());
    edx = memory<u32>(esi);
    edi = memory<u32>(edx + 4);
    if (memory<u8>(edi + 0x10C) != 0) goto at9CB2E7;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x11F);  // EntityPose_RefreshWorld
    edx = edi + 0xCC;
    ecx = edi + 0x110;
    memory<u8>(edi + 0x10C) = u8(1);
    enter(c, esp, game::exe::fn::math::invertAffine, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x137);  // Matrix_BuildOrthogonalScaledAffineInverse
at9CB2E7:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edx = esp + 0x24;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x144);
    edi += 0x110u;
    push(c, edi);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x159);  // Vector3f_TransformAffinePoint
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x20));
    memory<u32>(esp + 0x24) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9CB379;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at9CB384;
at9CB379:
    x1 = {};
     fpu.drop();
    memory<u32>(esp + 0xC) = x1.u[0];
at9CB384:
    fpu.push(memory<float>(esp + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CB3AE;
    { const u32 bits = memory<u32>(esp + 0x10); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esp + 0xC) = x2.u[0];
    goto at9CB3B4;
at9CB3AE:
    memory<u32>(esp + 0xC) = x0.u[0];
at9CB3B4:
    ecx = memory<u32>(esi);
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<float>(ecx + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9CB3C8;
    eax = 1;
    goto at9CB3CA;
at9CB3C8:
    eax = 0;
at9CB3CA:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(ebp + 0x1C) = u8(u8(eax));
    if (!carry && !zero) goto at9CB3E3;
    fpu.push(memory<float>(ecx + 0x3C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B58));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at9CB3E3;
    eax = 0;
    goto at9CB3E8;
at9CB3E3:
    eax = 1;
at9CB3E8:
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp + 0x1D) = u8(u8(eax));
    if (!zero) goto at9CB482;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x4C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9CB40D;
     fpu.drop();
    x0 = x1;
    goto at9CB42B;
at9CB40D:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE7630));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CB425;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38C8); x0 = {}; x0.u[0] = bits; }
    goto at9CB42B;
at9CB425:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at9CB42B:
    memory<u32>(ecx + 0x9C) = x0.u[0];
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    fpu.push(memory<float>(eax + 0x26C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9CB482;
    fpu.push(memory<float>(esp + 0x18));
    ecx = esp + 0x24;
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<u32>(esp + 0x2C) = x1.u[0];
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x1C), fpu[0]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x2B3);  // Vector3_LengthFloatThreshold
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEE07C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CB47B;
    eax = 1;
    memory<u8>(ebp + 0x1D) = u8(u8(eax));
    goto at9CB484;
at9CB47B:
    eax = 0;
    memory<u8>(ebp + 0x1D) = u8(u8(eax));
    goto at9CB484;
at9CB482:
     fpu.drop();
at9CB484:
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x2D9);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x678));
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx + 0x1C);
    memory<float>(edx + 0x40) = float(fpu.pop());
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edi = memory<u32>(ecx + 0x1C);
    edx = esp + 0x24;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x2F7);
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D30); x0 = {}; x0.u[0] = bits; }
    memory<float>(edi + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(edi + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(edi + 0x64) = float(fpu.pop());
    memory<u32>(edi + 0x28) = x0.u[0];
    esi = memory<u32>(esi);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x18);
    esi = memory<u32>(esi + 0x1C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotTask_CommandedHeading, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x32A);  // BotTask_CommandedHeading
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::ai::BotStateStrafeAim_Tick + 0x335);  // Bot_SetDirectionFromHeadingPitch
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    esp += 0x24u;
    c.esp = esp + 8; return;
}


// 9CB500
BotStateStrafeGoAway* BotStateStrafeGoAway_Construct(BotStateStrafeGoAway* self, BotTask* botTask) {
    self->field_4.botTask_0.address = addressOf(botTask);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateStrafeGoAway;
    self->field_24 = 0;
    self->field_28 = 2.0f;
    self->field_2C = 5.0f;
    self->field_30 = exe::Random_UniformFloatRange(1, 0, 5.0f);
    self->field_34 = 2.0f;
    self->field_38 = 5.0f;
    self->field_3C = exe::Random_UniformFloatRange(1, 0, 5.0f);
    self->field_40 = 1.0f;
    self->field_44 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_18 = exe::Random_UniformFloatRange(1, s32(floatBits(0.3f)), s32(floatBits(0.9f)));
    return self;
}

// 9CB650
void BotStateStrafeGoAway_ReplanPitch(BotStateStrafeGoAway* self) {
    auto* botTask_0 = self->field_4.botTask_0.get();
    auto* pilotBot = &self->field_4;
    if (botTask_0->entityPose_54 || botTask_0->entityPose_70) {
        auto* ownerBot = botTask_0->ownerBot.get();
        if (ownerBot->worldValid == 0) exe::EntityPose_RefreshWorld(ownerBot, botTask_0);
        if (!(3e+01f > ownerBot->field_100)) {
            auto* botTask_02 = pilotBot->botTask_0.get();
            auto* entityPose_54 = botTask_02->entityPose_54.get();
            if (!entityPose_54) entityPose_54 = botTask_02->entityPose_70.get();
            if (entityPose_54->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_54, botTask_02);
            const float pitchForAltitude = exe::PilotBot_PitchForAltitude(pilotBot, entityPose_54->field_100 + pilotBot->botTask_0->field_40);
            const float x = !(pitchForAltitude > 0.0f) ? pitchForAltitude : 0.0f;
            const float x2 = pitchForAltitude + 0.17453294f;
            float x_1EC = pilotBot->botTask_0->unit->field_1EC;
            if (x_1EC > x2) x_1EC = x2;
            self->field_20 = exe::Random_UniformFloatRange(1, x, x_1EC);
            return;
        }
    }
    self->field_20 = pilotBot->botTask_0->unit->field_1EC;
}

// 9CB8B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9CB8B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BotStateStrafeGoAway_Enter);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x24u;
    push(c, esi);
    push(c, edi);
    esi = ecx;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x21);  // GameTuning_GetSingleton
    ecx = memory<u32>(esi + 4);
    ecx = memory<u32>(ecx + 0x1C);
    { const u32 bits = memory<u32>(eax + 0x674); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x40) = x0.u[0];
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanBank, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x3B);  // BotStateStrafeGoAway_ReplanBank
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanPitch, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x42);  // BotStateStrafeGoAway_ReplanPitch
    eax = memory<u32>(esi + 4);
    memory<u8>(esi + 0x24) = u8(0);
    edi = memory<u32>(eax + 4);
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x10u);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x57);
    if (u8(eax) != 0) goto at9CBB1E;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x16u);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x6A);
    if (u8(eax) != 0) goto at9CBB1E;
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0x44));
    esp -= 8;
    memory<float>(esp + 0x10) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(esp + 0x10));
    memory<double>(esp + 0x14) = fpu.pop();
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6454));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0xA4);  // Random_UniformFloatRange
    fpu.push(memory<double>(esp + 0xC));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CBB1E;
    fpu.push(1.0);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0xCC);  // Random_UniformFloatRange
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(esi + 0x18));
    { const u32 bits = memory<u32>(ecx + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 8) = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CBA63;
    edi = memory<u32>(ecx + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9CB9B2;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x102);  // EntityPose_RefreshWorld
at9CB9B2:
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0x40));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu.push(memory<float>(esp + 0xC));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CBA63;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x14E);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 8));
    push(c, 0x2Cu);
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x15D);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0xC) = edi;
    eax = 0;
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x34) = eax;
    if (zero) goto at9CBA49;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edx = esp + 0x20;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x17E);
    fpu.push(memory<float>(esp + 8));
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 4);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x24;
    push(c, ecx);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_BotCondition_PointDistance_Construct, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x199);  // BotCondition_PointDistance_Construct
at9CBA49:
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(edx + 0x10);
    edx = eax;
    memory<u32>(esp + 0x34) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::weapons::BSP_BotTask_MakeFlikFlak, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x1AE);  // BotTask_MakeFlikFlak
    goto at9CBB0E;
at9CBA63:
    fpu.push(1.0);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x1CB);  // Random_UniformFloatRange
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<u8>(esp + 8) = u8(1);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9CBA91;
    memory<u8>(esp + 8) = u8(0);
at9CBA91:
    push(c, 0x28u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x1E8);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0xC) = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x34) = 1;
    if (zero) goto at9CBAF4;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edx = esp + 0x14;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x20B);
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 4);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_BotCondition_ConstructBase, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x219);  // BotCondition_ConstructBase
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi) = game::exe::var::rdata::rdata_D05870;
    memory<u32>(edi + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x24) = x0.u[0];
    edx = edi;
    goto at9CBAF6;
at9CBAF4:
    edx = 0;
at9CBAF6:
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 8);
    ecx = memory<u32>(ecx + 0x10);
    push(c, eax);
    memory<u32>(esp + 0x38) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::ai::BSP_BotTask_MakeTightTurn, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x25E);  // BotTask_MakeTightTurn
at9CBB0E:
    if (eax == 0) goto at9CBB1E;
    ecx = memory<u32>(esi + 4);
    ecx = memory<u32>(ecx + 0x10);
    push(c, eax);
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_PrependActiveTask, game::exe::fn::ai::BotStateStrafeGoAway_Enter + 0x26E);  // PilotBot_PrependActiveTask
at9CBB1E:
    ecx = memory<u32>(esp + 0x2C);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x30u;
    c.esp = esp + 4; return;
}


// ---- functions whose arguments come in registers
void enter_9CAD00(Cpu& c) { enterPrivate(c, 0, [&] { return BotApproachStrafe_HorizontalDistanceToAim(incoming<BotApproachStrafe*>(c.ecx), incoming<BotTask*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotApproachStrafe_TargetNotBomberKind), "auto_ai", "BotApproachStrafe_TargetNotBomberKind", GAME_MEMBER(BotApproachStrafe_TargetNotBomberKind)},
    {EXE_ROW(fn::other::BSP_BotApproachStrafe_SeedGlide), "auto_ai", "BotApproachStrafe_SeedGlide", GAME_MEMBER(BotApproachStrafe_SeedGlide)},
    {EXE_ROW(fn::ai::BotApproachStrafe_GetTargetPoint), "auto_ai", "BotApproachStrafe_GetTargetPoint", GAME_MEMBER(BotApproachStrafe_GetTargetPoint)},
    {EXE_ROW(fn::ai::BSP_BotApproachStrafe_RearmTargetPoint), "auto_ai", "BotApproachStrafe_RearmTargetPoint", GAME_MEMBER(BotApproachStrafe_RearmTargetPoint)},
    {EXE_ROW(fn::ai::BotStateStrafeGoTowards_Enter), "auto_ai", "BotStateStrafeGoTowards_Enter", GAME_MEMBER(BotStateStrafeGoTowards_Enter)},
    {EXE_ROW(fn::ai::BSP_BotStateStrafeAttackRun_Construct), "auto_ai", "BotStateStrafeAttackRun_Construct", GAME_MEMBER(BotStateStrafeAttackRun_Construct)},
    {s32(game::exe::fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim), "auto_ai", "BotApproachStrafe_HorizontalDistanceToAim", enter_9CAD00},
    {EXE_ROW(fn::ai::BotStateStrafeAim_Enter), "auto_ai", "BotStateStrafeAim_Enter", GAME_MEMBER(BotStateStrafeAim_Enter)},
    {EXE_ROW(fn::ai::BotStateStrafeAim_Tick), "auto_ai", "BotStateStrafeAim_Tick", enter_9CB1B0},
    {EXE_ROW(fn::other::BSP_BotStateStrafeGoAway_Construct), "auto_ai", "BotStateStrafeGoAway_Construct", GAME_MEMBER(BotStateStrafeGoAway_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateStrafeGoAway_ReplanPitch), "auto_ai", "BotStateStrafeGoAway_ReplanPitch", GAME_MEMBER(BotStateStrafeGoAway_ReplanPitch)},
    {EXE_ROW(fn::ai::BotStateStrafeGoAway_Enter), "auto_ai", "BotStateStrafeGoAway_Enter", enter_9CB8B0},
};
extern "C" const x32::Fn k3a_009CA3B0 = GAME_MEMBER(BotApproachStrafe_SeedGlide); extern "C" void k3_009CA3B0(x32::Cpu& c) { k3a_009CA3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CA780 = GAME_MEMBER(BotApproachStrafe_RearmTargetPoint); extern "C" void k3_009CA780(x32::Cpu& c) { k3a_009CA780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CAC80 = GAME_MEMBER(BotStateStrafeAttackRun_Construct); extern "C" void k3_009CAC80(x32::Cpu& c) { k3a_009CAC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CB500 = GAME_MEMBER(BotStateStrafeGoAway_Construct); extern "C" void k3_009CB500(x32::Cpu& c) { k3a_009CB500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CB650 = GAME_MEMBER(BotStateStrafeGoAway_ReplanPitch); extern "C" void k3_009CB650(x32::Cpu& c) { k3a_009CB650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009CAD00 = &::game::xai9ca310e::enter_9CAD00; extern "C" void k3_009CAD00(x32::Cpu& c) { k3a_009CAD00(c); }   // K3 direct target (batch 6: adapter of this module)
