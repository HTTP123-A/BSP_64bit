// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9ab370_calls.h"

namespace game::h9ab370 {
namespace {
// 9AB370
void BotTaskDogfight_DestructBody(BotTaskDogfight* self) {
    auto* botTaskDogfight = !self ? nullptr : advance(self, 1016);
    exe::BotTaskDogfight_DestructApproachBlock(botTaskDogfight);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {0x9AB370, "auto_ai", "BotTaskDogfight_DestructBody", GAME_MEMBER(BotTaskDogfight_DestructBody)},
};
const bool installed = install(rows);
}  // namespace
}
