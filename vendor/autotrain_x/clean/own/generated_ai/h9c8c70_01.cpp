// by hand: like, 15.12.2026; the judge: proven
#include "h9c8c70_calls.h"

namespace game::h9c8c70 {
namespace {
// 9C8C70
s32 BotTask_MakeTorpedo(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskTorpedo>(allocate(2016u));
    if (!allocate2) return 0;
    return exe::BotTaskTorpedo_Construct(allocate2, self, extra);
}

x32::Rep rows[] = {
    {0x9C8C70, "auto_ai", "BotTask_MakeTorpedo", GAME_REGISTERS(BotTask_MakeTorpedo)},
};
const bool installed = install(rows);
}  // namespace
}
