// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h996c00_calls.h"

namespace game::h996c00 {
namespace {
// 996C00
void BotConditionTimed_Load(BotConditionTimed* self, BotCondition* botCondition) {
    if (callVirtual<bool>(botCondition, 5, {0, kText_decorated})) {
        callVirtual(botCondition, 1, {0, kText_decorated});
        self->field_4 = exe::BotCondition_CreateFromArchive(botCondition);
        callVirtual(botCondition, 2);
    }
    float local{};
    callVirtual(botCondition, 4, {0, kText_timeLeft, 2, &local});
    self->field_8 = g_F876A4 + local;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotConditionTimed_Load), "auto_ai", "BotConditionTimed_Load", GAME_MEMBER(BotConditionTimed_Load)},
};
const bool installed = install(rows);
}  // namespace
}
