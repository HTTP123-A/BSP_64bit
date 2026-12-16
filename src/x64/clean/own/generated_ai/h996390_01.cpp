// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h996390_calls.h"

namespace game::h996390 {
namespace {
// 996390
void BotConditionSimpleTimed_Load(BotCondition* self, Object_2* object) {
    float local{};
    callVirtual(object, 4, {0, kText_timeLeft, 2, &local});
    self->field_4 = g_F876A4 + local;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotConditionSimpleTimed_Load), "auto_ai", "BotConditionSimpleTimed_Load", GAME_MEMBER(BotConditionSimpleTimed_Load)},
};
const bool installed = install(rows);
}  // namespace
}
