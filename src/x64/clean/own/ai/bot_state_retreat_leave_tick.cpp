// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_state_retreat_leave_tick_calls.h"

namespace game::ai_bot_state_retreat_leave_tick {
namespace {
// 9C9990
s32 BotStateRetreatLeave_Tick(BotApproachRetreat* self, u32) {
    auto* child_0 = self->field_4.field_0.get();
    auto* pilotBot = &self->field_4;
    float x = 1.5707964f - float(std::atan2(double(child_0->field_5C), double(child_0->field_58)));
    if (0.0f > x) x += 6.2831855f;
    auto* child_02 = pilotBot->field_0.get();
    auto* pilotCommand_18 = child_02->pilotCommand_18.get();
    const float x_190 = child_02->field_8->field_190;
    pilotCommand_18->field_2B0 = 0;
    pilotCommand_18->field_2B4 = x_190;
    pilotCommand_18->field_2D8 = 1;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, pilotBot->field_0->field_2C, 1.0f);
    auto* pilotCommand_182 = pilotBot->field_0->pilotCommand_18.get();
    pilotCommand_182->field_2C0 = x;
    pilotCommand_182->field_2CC = 2;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* child_03 = pilotBot->field_0.get();
    auto* bot_1C = child_03->bot_1C.get();
    auto* pilotCommand_183 = child_03->pilotCommand_18.get();
    bot_1C->field_40 = singleton->field_66C;
    return exe::Bot_SetDirectionFromHeadingPitch(bot_1C, x, exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_183));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateRetreatLeave_Tick), "ai_bot_state_retreat_leave_tick", "BotStateRetreatLeave_Tick", GAME_MEMBER(BotStateRetreatLeave_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
