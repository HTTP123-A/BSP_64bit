// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h4d8b70_calls.h"

namespace game::h4d8b70 {
namespace {
// 4D8B70
void GameInputContexts_SetLevel3Set(GameInputContexts* self, s32) {                // a list of contexts, closed by 0
    Vector<s32> contexts{};
    for (const s32* context = &argumentObject<s32>(2); *context != 0; ++context) {
        const s32 added = *context;
        exe::Vector_PushBack(&contexts, &added);
    }
    exe::GameInputContexts_SetLevelSet(self, 3, &contexts);
    if (contexts.first) exe::free(contexts.first);
}

x32::Rep rows[] = {
    {0x4D8B70, "auto_camera_and_input", "GameInputContexts_SetLevel3Set", GAME_CDECL(GameInputContexts_SetLevel3Set)},
};
const bool installed = install(rows);
}  // namespace
}
