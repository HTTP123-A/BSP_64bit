// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_approach_strafe_construct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_approach_strafe_construct {
namespace {
// 9CA4A0
BotApproachStrafe* BotApproachStrafe_Construct(BotApproachStrafe* self, u32 bot, Object_3* target) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, bot, singleton->field_65C);
    auto* settings = self->field_14.get();
    self->field_0 = game::exe::var::rdata::rdata_D20FC8;
    float start = exe::Random_UniformFloatRange(1, 0.9f, 1.05f) * settings->field_DC;
    const float longest = exe::GameTuning_GetSingleton(0)->field_658 * 0.8f;
    if (start > longest) start = longest;
    settings = self->field_14.get();
    self->field_34 = start * self->field_24;
    self->field_38 = double(exe::Random_UniformFloatRange(1, 0.9f, 1.1f)) * settings->field_230 * self->field_24;
    settings = self->field_14.get();
    self->field_3C = double(exe::Random_UniformFloatRange(1, 0.9f, 1.1f)) * settings->field_D8 * self->field_24;
    self->field_44 = 3600.0f;
    self->field_50 = 0;
    self->field_54.address = 0;
    exe::BotApproachTargetRef_Construct(&self->field_58, target);
    self->field_CC = 1.0f;
    self->field_D0 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_4C = exe::Unit_MinKind21ComponentSpeed(self->unit_4);
    if (!target || !callVirtual<bool>(target, 23, {65})) target = nullptr;
    self->field_54.address = addressOf(target);
    exe::BotApproachStrafe_SeedGlide(self);
    auto* unit_4 = self->unit_4.get();
    if (callVirtual<bool>(unit_4, 23, {16}) || callVirtual<bool>(unit_4, 23, {22})) {
        self->field_34 *= 1.4f;
        self->field_3C = 1.4f * self->field_3C;
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachStrafe_Construct), "ai_bot_approach_strafe_construct", "BotApproachStrafe_Construct", GAME_MEMBER(BotApproachStrafe_Construct)},
};
extern "C" const x32::Fn k3a_009CA4A0 = GAME_MEMBER(BotApproachStrafe_Construct); extern "C" void k3_009CA4A0(x32::Cpu& c) { k3a_009CA4A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
