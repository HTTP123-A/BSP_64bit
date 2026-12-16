// xai996e10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai996e10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai996e10e {
namespace {
// 996E10
s32 BotConditionTurnTo_Save(BotConditionTurnTo* self, Object_2* object) {
    exe::BotTargetCondition_Save(self, object);
    callVirtual(object, 3, {0, kText_type, 0, kText_turnTo});
    callVirtual(object, 3, {0, kText_pos, 5, &self->field_1C});
    return callVirtual<s32>(object, 3, {0, kText_angle, 2, self->field_28});
}

// 996EB0
s32 BotConditionFarAway_Save(BotCondition* self, Object_2* object) {
    exe::BotTargetCondition_Save(self, object);
    callVirtual(object, 3, {0, kText_type, 0, kText_farAway});
    callVirtual(object, 3, {0, kText_pos, 5, &self->field_1C});
    return callVirtual<s32>(object, 3, {0, kText_dist2, 2, self->field_28});
}

// 997090
s32 BotConditionTurnAway_Load(BotCondition* self, BotTargetCondition* botTargetCondition) {
    if (callVirtual<bool>(botTargetCondition, 5, {0, kText_pID})) {
        exe::BotTargetCondition_LoadTarget(botTargetCondition, &self->field_4, 0, kText_pID);
    }
    return callVirtual<s32>(botTargetCondition, 4, {0, kText_pos, 5, &self->field_1C});
}

// 997110
s32 BotConditionTurnToHeading_Load(BotCondition* self, BotTargetCondition* botTargetCondition) {
    if (callVirtual<bool>(botTargetCondition, 5, {0, kText_pID})) {
        exe::BotTargetCondition_LoadTarget(botTargetCondition, &self->field_4, 0, kText_pID);
    }
    callVirtual(botTargetCondition, 4, {0, kText_heading, 2, &self->field_1C});
    return callVirtual<s32>(botTargetCondition, 4, {0, kText_angle, 2, &self->field_20});
}

// 9971B0
s32 BotConditionTurnTo_Load(BotConditionTurnTo* self, BotTargetCondition* botTargetCondition) {
    if (callVirtual<bool>(botTargetCondition, 5, {0, kText_pID})) {
        exe::BotTargetCondition_LoadTarget(botTargetCondition, &self->field_4, 0, kText_pID);
    }
    callVirtual(botTargetCondition, 4, {0, kText_pos, 5, &self->field_1C});
    return callVirtual<s32>(botTargetCondition, 4, {0, kText_angle, 2, &self->field_28});
}

// 997250
s32 BotConditionFarAway_Load(BotCondition* self, BotTargetCondition* botTargetCondition) {
    if (callVirtual<bool>(botTargetCondition, 5, {0, kText_pID})) {
        exe::BotTargetCondition_LoadTarget(botTargetCondition, &self->field_4, 0, kText_pID);
    }
    callVirtual(botTargetCondition, 4, {0, kText_pos, 5, &self->field_1C});
    return callVirtual<s32>(botTargetCondition, 4, {0, kText_dist2, 2, &self->field_28});
}

// 9995A0
void PilotBot_Attach(PilotBot* self, s32 arg1) {
    exe::GunBot_Attach(self, arg1);
    self->field_9C = 256.0f;
    self->field_B8 = 256.0f;
}

// 9998A0
// to polish: 3 places without a name
void PilotBot_Update(PilotBot* self, float dt) {
    if (self->field_270 == 2) {
        auto* child_274 = self->field_274.get();
        if (child_274 && at<u8>(child_274, g_F876B8 * 8 + 2498) != 0) return;
    }
    auto* pilotBot = advance(self, 4);
    exe::PilotBot_SeedPlanSlots(pilotBot);
    if (exe::BotTask_TickGatePasses(self)) {
        self->field_2E4 = 0;
        callVirtual(self, 25, {dt});
        exe::PilotBot_PlanControls(pilotBot, dt);
        return;
    }
    const float x_308 = self->field_308;
    if (dt >= x_308) {
        self->field_308 = x_308 + self->field_304 - dt;
        exe::BotTask_AbandonIfStale(self);
    }
    else {
        self->field_308 = x_308 - dt;
    }
    self->field_2E4 = 255;
    callVirtual(self, 25, {dt});
    if (self->field_2F4->field_C24 != 0) exe::BotTaskGun_Tick(&self->field_314, dt);
    exe::PilotBot_OpportunisticRocketTick(advance(self, 908), dt);
    exe::PilotBot_UpdateAvoidance(self, dt);
    exe::PilotBot_PlanControls(pilotBot, dt);
}

// 999AA0
// to polish: 2 places without a name
void PilotBot_OnHit(PilotBot* self, s32 arg1) {
    auto* child_58 = self->field_58.get();
    if (child_58 != advance(child_58, self->field_5C * 4)) {
        do {
            auto* child_0 = child_58->field_0.get();
            if (child_0 && callVirtual<bool>(child_0, 11, {arg1})) break;
            child_58 = advance(child_58, 4);
        } while (child_58 != advance(self->field_58.get(), self->field_5C * 4));
    }
}

// 999AE0
// to polish: 2 places without a name
float PilotBot_FirstTaskWaitValue(PilotBot* self) {
    auto* child_58 = self->field_58.get();
    if (child_58 != advance(child_58, self->field_5C * 4)) {
        do {
            auto* child_0 = child_58->field_0.get();
            if (child_0 && !callVirtual<bool>(child_0, 13)) return callVirtualFloat(child_0, 19);
            child_58 = advance(child_58, 4);
        } while (child_58 != advance(self->field_58.get(), self->field_5C * 4));
    }
    return -1.0f;
}

// 999B70
// to polish: 6 places without a name
float PilotBot_ThrowMul(PilotBot* self, Object_11* record) {
    if (!record) return 1.0f;
    const s32 value_8 = record->field_8;
    if (value_8 == 10) return at<float>(g_F8A30C, self->field_34 * 584 + 52);
    if (value_8 == 11) return at<float>(g_F8A30C, self->field_34 * 584 + 224);
    if (value_8 == 18) return at<float>(g_F8A30C, self->field_34 * 584 + 300);
    if (callVirtual<bool>(self->field_50.get(), 23, {16})) return at<float>(g_F8A30C, self->field_34 * 584 + 200);
    const float x = at<float>(g_F8A30C, self->field_34 * 584 + 120);
    return x;
}

// 999E40
void PilotBot_RetireAllActiveTasks(PilotBot* self) {
    auto* child_58 = self->field_58.get();
    if (child_58 != advance(child_58, self->field_5C * 4)) {
        u32 i{};
        do {
            const u32 value_6C = self->field_6C;
            if (self->field_68 == value_6C) {
                const u32 value = value_6C * 2 + 2;
                self->field_6C = value;
                auto* new_ = exe::operator_new(value * 4);
                auto* p = new_;
                for (i = 0u; i < self->field_68; ++i) {
                    if (p) p[i] = self->field_64.get()[i];
                }
                auto* child_64 = self->field_64.get();
                if (child_64) exe::free(child_64);
                self->field_64.address = addressOf(new_);
            }
            auto* p2 = as<Ref<Object_10>>(self->field_64.get() + s32(self->field_68));
            if (p2) (*p2).address = child_58->field_0.address;
            ++self->field_68;
            child_58 = advance(child_58, 4);
        } while (child_58 != advance(self->field_58.get(), self->field_5C * 4));
    }
    if (self->field_5C != 0) self->field_5C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotConditionTurnTo_Save), "auto_ai", "BotConditionTurnTo_Save", GAME_MEMBER(BotConditionTurnTo_Save)},
    {EXE_ROW(fn::ai::BotConditionFarAway_Save), "auto_ai", "BotConditionFarAway_Save", GAME_MEMBER(BotConditionFarAway_Save)},
    {EXE_ROW(fn::ai::BotConditionTurnAway_Load), "auto_ai", "BotConditionTurnAway_Load", GAME_MEMBER(BotConditionTurnAway_Load)},
    {EXE_ROW(fn::ai::BotConditionTurnToHeading_Load), "auto_ai", "BotConditionTurnToHeading_Load", GAME_MEMBER(BotConditionTurnToHeading_Load)},
    {EXE_ROW(fn::ai::BotConditionTurnTo_Load), "auto_ai", "BotConditionTurnTo_Load", GAME_MEMBER(BotConditionTurnTo_Load)},
    {EXE_ROW(fn::ai::BotConditionFarAway_Load), "auto_ai", "BotConditionFarAway_Load", GAME_MEMBER(BotConditionFarAway_Load)},
    {EXE_ROW(fn::ai::PilotBot_Attach), "auto_ai", "PilotBot_Attach", GAME_MEMBER(PilotBot_Attach)},
    {EXE_ROW(fn::planes::BSP_PilotBot_Update), "auto_ai", "PilotBot_Update", GAME_MEMBER(PilotBot_Update)},
    {EXE_ROW(fn::planes::hitPilot), "auto_ai", "PilotBot_OnHit", GAME_MEMBER(PilotBot_OnHit)},
    {EXE_ROW(fn::planes::BSP_PilotBot_FirstTaskWaitValue), "auto_ai", "PilotBot_FirstTaskWaitValue", GAME_MEMBER(PilotBot_FirstTaskWaitValue)},
    {EXE_ROW(fn::planes::BSP_PilotBot_ThrowMul), "auto_ai", "PilotBot_ThrowMul", GAME_MEMBER(PilotBot_ThrowMul)},
    {EXE_ROW(fn::planes::BSP_PilotBot_RetireAllActiveTasks), "auto_ai", "PilotBot_RetireAllActiveTasks", GAME_MEMBER(PilotBot_RetireAllActiveTasks)},
};
extern "C" const x32::Fn k3a_009998A0 = GAME_MEMBER(PilotBot_Update); extern "C" void k3_009998A0(x32::Cpu& c) { k3a_009998A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00999AE0 = GAME_MEMBER(PilotBot_FirstTaskWaitValue); extern "C" void k3_00999AE0(x32::Cpu& c) { k3a_00999AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00999B70 = GAME_MEMBER(PilotBot_ThrowMul); extern "C" void k3_00999B70(x32::Cpu& c) { k3a_00999B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00999E40 = GAME_MEMBER(PilotBot_RetireAllActiveTasks); extern "C" void k3_00999E40(x32::Cpu& c) { k3a_00999E40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
