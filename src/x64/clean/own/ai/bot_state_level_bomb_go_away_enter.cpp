// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_state_level_bomb_go_away_enter_calls.h"

namespace game::ai_bot_state_level_bomb_go_away_enter {
namespace {
// 9B5680
void BotStateLevelBombGoAway_Enter(BotApproachLevelBomb* self) {
    self->attackDistB4 = s32(g_F876B0) % 2 == 0 ? 1.0f : -1.0f;
    float range = exe::GameTuning_GetSingleton(self)->field_450;
    auto* unit = self->rounds2c->unit_48.get();
    if (unit && callVirtual<bool>(unit, 23, {5})) {
        const float gunRange = exe::Unit_LargestAaGunRange(unit);
        if (!(range > gunRange)) range = gunRange;
    }
    if (range > 3500.0f) range = 3500.0f;
    const double height = double(self->rounds2c->field_24) * range;
    self->dropAltB0 = height * exe::Random_UniformFloatRange(1, 1.05f, 1.2f);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLevelBombGoAway_Enter), "ai_bot_state_level_bomb_go_away_enter", "BotStateLevelBombGoAway_Enter", GAME_MEMBER(BotStateLevelBombGoAway_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
