// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h411170_calls.h"

namespace game::h411170 {
namespace {
// 411170
void BotStateRegistry_ReadCurrent(BotStateRegistry* self, Object_2* slot, Object_3* archive) {
    s32 index{};
    callVirtual(archive, 4, {0, kText_stateIndex, 1, &index});
    slot->field_4 = self->states[index].state;
    callVirtual(slot->field_4.get(), 1);
}

x32::Rep rows[] = {
    {0x411170, "auto_ai", "BotStateRegistry_ReadCurrent", GAME_MEMBER(BotStateRegistry_ReadCurrent)},
};
const bool installed = install(rows);
}  // namespace
}
