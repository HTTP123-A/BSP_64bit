// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_approach_rocket_construct_base_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_approach_rocket_construct_base {
namespace {
// 7B41E0
BotApproachRocket* BotApproachRocket_ConstructBase(BotApproachRocket* self, u32 bot, Target* target) {
    const float speed = exe::GameTuning_GetSingleton(0)->field_668;
    exe::BotApproach_ConstructSpeedReference(self, bot, speed);
    self->field_0 = game::exe::var::rdata::rdata_D0577C;
    auto* settings = self->field_14.get();
    const float start = exe::Random_UniformFloatRange(1, 0.9f, 1.05f) * settings->field_FC;
    const float longest = exe::GameTuning_GetSingleton(0)->field_664 * 0.8f;
    settings = self->field_14.get();
    self->field_34 = (start > longest ? longest : start) * self->field_24;
    const double distance = settings->items_114[exe::Target_RocketFireDistIndex(target)];
    const double scale = self->field_24;
    self->field_38 = exe::Random_UniformFloatRange(1, 0.9f, 1.1f) * distance * scale;
    self->field_3C = scale * self->field_14->field_F8;
    self->field_44 = 3600.0f;
    self->field_4C = 0;
    exe::BotApproachTargetRef_Construct(&self->field_58, target);
    self->field_CC = 1.0f;
    self->field_D0 = -exe::Random_UniformFloatRange(1, 0.0f, 1.0f);
    self->field_D4 = 0;
    exe::BotApproachRocket_SeedGlide(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotApproachRocket_ConstructBase), "ai_bot_approach_rocket_construct_base", "BotApproachRocket_ConstructBase", GAME_MEMBER(BotApproachRocket_ConstructBase)},
};
extern "C" const x32::Fn k3a_007B41E0 = GAME_MEMBER(BotApproachRocket_ConstructBase); extern "C" void k3_007B41E0(x32::Cpu& c) { k3a_007B41E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
