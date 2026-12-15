// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9bde40_calls.h"

namespace game::h9bde40 {
namespace {
// 9BDE40
void BotStateFollow_Exit(BotStateFollow* self) {
    exe::Plane_ClearTurboByte(self->field_4->plane_4);
    self->field_4->field_1C->field_4C = 0.0f;
}

x32::Rep rows[] = {
    {0x9BDE40, "auto_ai", "BotStateFollow_Exit", GAME_MEMBER(BotStateFollow_Exit)},
};
const bool installed = install(rows);
}  // namespace
}
