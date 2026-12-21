// by hand: fix_ai, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "own/ai/bot_states.h"
#include "h411170_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h411170 {
namespace {
// 411170
void BotStateRegistry_ReadCurrent(BotStateRegistry* self, Object_2* slot, Object_3* archive) {
    s32 index{};
    callVirtual(archive, 4, {0, kText_stateIndex, 1, &index});
    const auto& names = ai::statesOf(self);
    checked::checkIterator(u32(index) < names.items.size());
    slot->field_4.address = native64::shellAddress(names.items[u32(index)].state);
    callVirtual(slot->field_4.get(), 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateRegistry_ReadCurrent), "auto_ai", "BotStateRegistry_ReadCurrent", GAME_MEMBER(BotStateRegistry_ReadCurrent)},
};
extern "C" const x32::Fn k3a_00411170 = GAME_MEMBER(BotStateRegistry_ReadCurrent); extern "C" void k3_00411170(x32::Cpu& c) { k3a_00411170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
