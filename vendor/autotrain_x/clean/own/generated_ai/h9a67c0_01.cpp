// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9a67c0_calls.h"

namespace game::h9a67c0 {
namespace {
// 9A67C0
void BotTaskDepthCharge_DestructBody(BotTaskDepthCharge* self) {
    exe::BotTaskDepthCharge_DestructApproachBlock(self ? &self->approach : nullptr);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {0x9A67C0, "auto_ai", "BotTaskDepthCharge_DestructBody", GAME_MEMBER(BotTaskDepthCharge_DestructBody)},
};
const bool installed = install(rows);
}  // namespace
}
