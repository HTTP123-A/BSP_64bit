// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9cbb30_calls.h"

namespace game::h9cbb30 {
namespace {
// 9CBB30
// after the attack: away from the target, with new bank and pitch from time to time and now and then an evasive manoeuvre
void BotStateStrafeGoAway_Tick(BotStateStrafeGoAway* self, float seconds) {
    self->field_30 -= seconds;
    if (0.0f > self->field_30) {
        self->field_30 = exe::Random_UniformFloatRange(1, self->field_28, self->field_2C) + self->field_30;
        exe::BotStateStrafeGoAway_ReplanBank(self);
    }
    self->field_3C -= seconds;
    if (0.0f > self->field_3C) {
        self->field_3C = exe::Random_UniformFloatRange(1, self->field_34, self->field_38) + self->field_3C;
        exe::BotStateStrafeGoAway_ReplanPitch(self);
    }
    auto* command = self->botApproachStrafe_4->field_18.get();
    command->field_2C4 = self->field_1C;
    command->field_2CC = 1;
    command = self->botApproachStrafe_4->field_18.get();
    command->field_2BC = self->field_20;
    command->field_2D0 = 1;
    command = self->botApproachStrafe_4->field_18.get();
    command->field_278 = 1.0f;
    command->field_27C = 1;
    command->field_2A8 = 0.0f;
    command->field_2AC = 1;
    command->field_2D8 = 0;
    if (seconds >= self->field_44) {
        self->field_44 = double(self->field_40) - seconds + self->field_44;
        auto* approach = self->botApproachStrafe_4.get();
        const float farEnough = approach->field_34;
        self->field_24 = exe::BotApproachStrafe_HorizontalDistanceToAim(approach) > farEnough;
    }
    else {
        self->field_44 -= seconds;
    }
    auto* unit = self->botApproachStrafe_4->field_4.get();
    if (!callVirtual<bool>(unit, 23, {16}) && !callVirtual<bool>(unit, 23, {22}) && 1.0f > self->botApproachStrafe_4->field_44) {
        const float dice = exe::Random_UniformFloatRange(1, 0.0f, 1.0f);
        const float farEnough = self->botApproachStrafe_4->field_34;
        Vec3 target{};
        s32 task{};
        if (self->field_18 > dice) {
            const float distance = exe::Random_UniformFloatRange(1, 0.5f, 0.7f) * farEnough;
            s32 until = 0;
            if (auto* condition = as<BotCondition>(allocate(44u))) {
                callVirtual(self->botApproachStrafe_4.get(), 0 /* GetTargetPoint */, {&target});
                until = exe::BotCondition_PointDistance_Construct(condition, self->botApproachStrafe_4->field_4, &target, distance);
            }
            task = exe::BotTask_MakeFlikFlak(self->botApproachStrafe_4->botTask_10, until);
        }
        else {
            const bool left = 0.5f > exe::Random_UniformFloatRange(1, 0.0f, 1.0f);
            s32 until = 0;
            if (auto* condition = as<BotCondition>(allocate(40u))) {
                callVirtual(self->botApproachStrafe_4.get(), 0 /* GetTargetPoint */, {&target});
                until = exe::BotCondition_PointOffNose_Construct(condition, self->botApproachStrafe_4->field_4, target.x, target.y, target.z);
            }
            task = exe::BotTask_MakeTightTurn(self->botApproachStrafe_4->botTask_10, until, left);
        }
        if (task != 0) {
            self->botApproachStrafe_4->field_44 = 25.0f;
            exe::PilotBot_PrependActiveTask(self->botApproachStrafe_4->botTask_10, task);
        }
    }
    const float turnRate = exe::GameTuning_GetSingleton(0)->field_674;
    self->botApproachStrafe_4->bot_1C->field_40 = turnRate;
    auto* approach = self->botApproachStrafe_4.get();
    const float pitch = self->field_20;
    auto* bot = approach->bot_1C.get();
    exe::Bot_SetDirectionFromHeadingPitch(bot, exe::BotTask_CommandedHeading(approach->field_18), pitch);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateStrafeGoAway_Tick), "auto_ai", "BotStateStrafeGoAway_Tick", GAME_MEMBER(BotStateStrafeGoAway_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
