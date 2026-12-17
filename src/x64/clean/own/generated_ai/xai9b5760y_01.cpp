// xai9b5760y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b5760y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b5760y {
namespace {
// 9B5760
// to polish: block left with break
void BotStateLevelBombGoAway_Tick(BotApproachLevelBomb* self, u32) {
    struct { Object_3 part; u8 rest[8]; } local_{};
    Object_3& local = local_.part;
    float subtractWrappedAngle{};
    float x{};
    PilotBot* pilotBot{};
    bool leave{};
    Object_4* child_0{};
    do {
        auto* child_02 = self->rounds2c.field_0.get();
        auto* child_4 = child_02->field_4.get();
        pilotBot = &self->rounds2c;
        const s32 value_BC = bitsOf(child_02->field_BC);
        const s32 dropAltB0 = self->dropAltB0;
        const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(child_02, 0, {&local}), child_4, dropAltB0, &self->attackDistB4, value_BC, s32(floatBits(0.6f)));
        auto* child_03 = pilotBot->field_0.get();
        local.field_C = 1e+02f;
        local.field_10 = 2e+02f;
        local.field_14 = 1.2e+02f;
        local.field_0 = 0.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        exe::Bot_NearFieldUnitAvoidanceProbe(child_03->bot_C, child_03->field_4, &local.field_C, &local.field_24, &local.field_18, &local, 1);
        x = -local.field_24 * local.field_1C * local.field_20;
        subtractWrappedAngle = exe::Math_SubtractWrappedAngle(flyToPointHeading, callVirtualFloat(pilotBot->field_0->field_4.get(), 20));
        child_0 = pilotBot->field_0.get();
        leave = false;
        if (3e+02f > child_0->field_BC) {
            subtractWrappedAngle = 0.0f;
        }
        else {
            if (-0.17453294f > subtractWrappedAngle) {
                subtractWrappedAngle = -0.17453294f;
            }
            else if (subtractWrappedAngle > 0.17453294f) subtractWrappedAngle = 0.17453294f;
            if (!(subtractWrappedAngle >= 0.0f)) break;
        }
        if (0.0f > x) {
            subtractWrappedAngle = x * 0.13962634f + subtractWrappedAngle;
            leave = true;
        }
    } while (false);
    if (!leave && 0.0f >= subtractWrappedAngle && x > 0.0f) subtractWrappedAngle = x * 0.13962634f + subtractWrappedAngle;
    const float addWrappedAngle = exe::Math_AddWrappedAngle(callVirtualFloat(child_0->field_4.get(), 20), subtractWrappedAngle);
    auto* pilotCommand_18 = pilotBot->field_0->pilotCommand_18.get();
    pilotCommand_18->field_278 = 1.0f;
    pilotCommand_18->field_27C = 1;
    pilotCommand_18->field_2A8 = 0.0f;
    pilotCommand_18->field_2AC = 1;
    pilotCommand_18->field_2D8 = 0;
    auto* child_04 = pilotBot->field_0.get();
    auto* result = callVirtual<Object_7*>(child_04, 0, {&local});
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, result->field_4 + child_04->field_B0, 1.0f);
    auto* pilotCommand_182 = pilotBot->field_0->pilotCommand_18.get();
    pilotCommand_182->field_2C0 = addWrappedAngle;
    pilotCommand_182->field_2CC = 2;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    pilotBot->field_0->bot_1C->field_40 = singleton->field_674;
    auto* child_05 = pilotBot->field_0.get();
    auto* bot_1C = child_05->bot_1C.get();
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, addWrappedAngle, exe::PilotCommand_GetPitchTargetOrLive(child_05->pilotCommand_18));
}

// 9C47D0
void BotStateDiveBombGoAway_UpdateTurnHeading(BotStateDiveBombGoAway* self) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    const s32 value_BC = child_4->field_BC;
    const s32 value_20 = self->field_20;
    struct { Object_3 part; u8 rest[8]; } local_{};
    Object_3& local = local_.part;
    const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(child_4, 0, {&local}), child_42, value_20, &self->field_18, value_BC, 1.0f);
    auto* child_43 = self->field_4.get();
    local.field_C = 8e+01f;
    local.field_10 = 5e+01f;
    local.field_14 = 1e+02f;
    local.field_0 = 0.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    exe::Bot_NearFieldUnitAvoidanceProbe(child_43->bot_C, child_43->field_4, &local.field_C, &local.field_24, &local.field_18, &local, 1);
    const float x = -local.field_24 * local.field_1C * local.field_20;
    float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(flyToPointHeading, callVirtualFloat(self->field_4->field_4.get(), 20));
    if (-0.5235988f > subtractWrappedAngle) {
        subtractWrappedAngle = -0.5235988f;
    }
    else if (subtractWrappedAngle > 0.5235988f) subtractWrappedAngle = 0.5235988f;
    if ((subtractWrappedAngle > 0.0f && 0.0f > x) || (0.0f > subtractWrappedAngle && x > 0.0f)) {
        subtractWrappedAngle = x * 0.69813174f + subtractWrappedAngle;
    }
    self->field_1C = exe::Math_AddWrappedAngle(callVirtualFloat(self->field_4->field_4.get(), 20), subtractWrappedAngle);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLevelBombGoAway_Tick), "auto_ai", "BotStateLevelBombGoAway_Tick", GAME_MEMBER(BotStateLevelBombGoAway_Tick)},
    {EXE_ROW(fn::weapons::BSP_BotStateDiveBombGoAway_UpdateTurnHeading), "auto_ai", "BotStateDiveBombGoAway_UpdateTurnHeading", GAME_MEMBER(BotStateDiveBombGoAway_UpdateTurnHeading)},
};
extern "C" const x32::Fn k3a_009C47D0 = GAME_MEMBER(BotStateDiveBombGoAway_UpdateTurnHeading); extern "C" void k3_009C47D0(x32::Cpu& c) { k3a_009C47D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
