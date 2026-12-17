// by hand: fix_menu, 15.12.2026; the judge: proven
#include "unit_instance_retire_ai_sub_nodes_calls.h"

namespace game::ai_unit_instance_retire_ai_sub_nodes {
namespace {
// this part is not from the game: the exe jumps here to the code of our mod at 1252476
void modForget(const void* unit) {
    if (g_modOn == 0 || g_modUnit != addressOf(unit)) return;
    exe::Mod_unitGone();
    g_modUnit = 0;
    g_modState = 0;
    g_modFlag = 0;
}

void retire(Ref<Object>& node) {
    if (!node.get()) return;
    callVirtual(node.get(), 4);
    node.address = 0;
}

// 7B9590
void UnitInstance_RetireAiSubNodes(UnitInstance* self) {
    modForget(self);
    self->hasAi = 0;
    retire(self->ai);
    retire(self->helper);
    exe::UnitGameObject_OnKilledClearSceneHandle(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::UnitInstance_RetireAiSubNodes), "ai_unit_instance_retire_ai_sub_nodes", "UnitInstance_RetireAiSubNodes", GAME_MEMBER(UnitInstance_RetireAiSubNodes)},
};
const bool installed = install(rows);
}  // namespace
}
