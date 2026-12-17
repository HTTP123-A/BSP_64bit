// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_target_condition_save_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_target_condition_save {
namespace {
// 996CA0
void BotTargetCondition_Save(BotCondition* self, BotTargetCondition* archive) {
    auto* child_18 = self->field_18.get();
    if (child_18 && callVirtual<bool>(child_18, 23, {1})) {
        OnGameStack<EntityObserver, sizeof(EntityObserver)> target;        // the entity's list of observers points at it, the called function takes it out again
        exe::EntityObserver_CopyConstructBase(target.get(), &self->field_4);
        target.get()->table = game::exe::vtable::EntityWatcherC;
        callPlaced(game::exe::fn::ai::BSP_BotTargetCondition_SaveTargetRef, {{&Cpu::ecx, archive}}, {0, game::exe::var::text::pID}, target.get());
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTargetCondition_Save), "ai_bot_target_condition_save", "BotTargetCondition_Save", GAME_MEMBER(BotTargetCondition_Save)},
};
extern "C" const x32::Fn k3a_00996CA0 = GAME_MEMBER(BotTargetCondition_Save); extern "C" void k3_00996CA0(x32::Cpu& c) { k3a_00996CA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
