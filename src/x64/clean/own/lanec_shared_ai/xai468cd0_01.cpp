// xai468cd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai468cd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout468cd0 {
namespace {
// 9B75E0
BotApproachLevelBomb* BotApproachLevelBomb_Construct(BotApproachLevelBomb* self, Object_30* object, s32 arg2) {
    exe::BotApproachLevelBomb_ConstructBase(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_DC;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_B0 = self->field_B0;
    const s32 value_B4 = self->field_B4;
    self->speedRatio24 = kTable_BotApproachLevelBomb;
    botStateRegistry->profileWord00 = kTable_BotApproachLevelBomb_;
    exe::BotStateLevelBombMoveTo_Construct(&self->field_F0, self, arg2, x_B0 - 1e+02f, x_B0, value_B4);
    exe::BotStateFollow_Construct(as<BotStateFollow>(self->items_13C), self, 1e+02f);
    exe::BotStateLevelBombAttackRun_Construct(advance(self, 468), self);
    self->botApproachLevelBomb_200.address = addressOf(self);
    self->field_208 = 0;
    self->field_20C = 0;
    self->field_210 = 0;
    self->field_204 = 0;
    self->field_1FC = kTable_BotApproachLevelBomb__;
    self->field_215 = 0;
    self->field_214 = 0;
    auto* botStateFollow = as<BotStateFollow>(self->items_218);
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    botStateFollow->field_0 = kTable_BotApproachLevelBomb___;
    botStateFollow->field_A0 = 0;
    botStateFollow->field_98 = -1.0f;
    self->botApproachLevelBomb_2C0.address = addressOf(self);
    self->field_2C8 = 0;
    self->field_2CC = 0;
    self->field_2D0 = 0;
    self->field_2C4 = 0;
    self->field_2BC = kTable_BotApproachLevelBomb____;
    self->botApproachLevelBomb_2E4.address = addressOf(self);
    self->field_2EC = 0;
    self->field_2F0 = 0;
    self->field_2F4 = 0;
    self->field_2E8 = 0;
    self->field_2E0 = kTable_BotApproachLevelBomb_____;
    const float x_268 = self->botApproachLevelBomb_2E4->projtime74->field_268;
    self->field_2F8 = x_268 + x_268;
    exe::BotTaskLevelBomb_RegisterStateNames(self);
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotApproachLevelBomb_Construct), "lanec_shared_ai", "BotApproachLevelBomb_Construct", GAME_MEMBER(BotApproachLevelBomb_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
