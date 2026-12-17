// by hand: fix_ai, 15.12.2026; the judge: proven
#include "planner_defend_debug_draw_stripped_calls.h"

namespace game::ai_planner_defend_debug_draw_stripped {
namespace {
// A25CB0
// the drawing itself was taken out of the sold game: only the sums and the refreshed places are left
void AiPlanner_Defend_DebugDrawStripped(AiPlanner* self) {
    const s32 worldSet = self->field_1C->field_24;
    Object_4 members{};
    members.field_4.address = addressOf(exe::function_4C1630());
    auto* groups = &self->field_20;
    for (auto* node = groups->field_4->field_0.get(); node != groups->field_4.get(); node = node->field_0.get()) {
        exe::AiGroup_CollectMembersInWorldSet(node->aiGroup_8, worldSet, &members);
    }
    for (auto* node = members.field_4->field_0.get(); node != members.field_4.get(); node = node->field_0.get()) {
        auto* member = node->field_8.get();
        String text{};
        exe::AiPlanner_StrategicGain(self->aiPlanner_30, member, 0, &text);
        if (!(g_F8A9D0 & 1)) {
            g_F8A9D0 |= 1;
            g_F8A9C0 = 1.0f;
            g_F8A9C4 = 1.0f;
            g_F8A9C8 = 1.0f;
            g_F8A9CC = 1.0f;
        }
        if (member->worldValid == 0) {
            if (member->entityPose_3C) exe::EntityPose_RefreshWorld(member->entityPose_3C);
            Matrix product{};
            auto* parent = member->entityPose_3C.get();
            member->world = parent ? *exe::Matrix_Multiply4x4(&member->field_74, &product, &parent->world) : member->field_74;
            member->worldValid = 1;
            member->field_10C = 0;
        }
        text.destroy();
    }
    auto* end = members.field_4.get();
    auto* node = end->field_0.get();
    end->field_0.address = addressOf(end);
    end->field_4.address = addressOf(end);
    while (node != end) {
        auto* next = node->field_0.get();
        exe::free(node);
        node = next;
    }
    exe::free(end);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiPlanner_Defend_DebugDrawStripped), "ai_planner_defend_debug_draw_stripped", "AiPlanner_Defend_DebugDrawStripped", GAME_MEMBER(AiPlanner_Defend_DebugDrawStripped)},
};
const bool installed = install(rows);
}  // namespace
}
