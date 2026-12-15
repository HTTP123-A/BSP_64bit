// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7b7e10_calls.h"

namespace game::h7b7e10 {
namespace {
// 7B7E10
void BotTaskRocket_Destruct(BotTaskRocket* self) {
    exe::BotTaskRocket_DestroyStates(self ? &self->approach : nullptr);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {0x7B7E10, "auto_ai", "BotTaskRocket_Destruct", GAME_MEMBER(BotTaskRocket_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
