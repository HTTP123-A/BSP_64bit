// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h4d8c00_calls.h"

namespace game::h4d8c00 {
namespace {
// 4D8C00
void GameInputContexts_SetLevel4Set(GameInputContexts* self, s32) {                // a list of contexts, closed by 0
    Vector<s32> contexts{};
    for (const s32* context = &argumentObject<s32>(2); *context != 0; ++context) {
        const s32 added = *context;
        exe::Vector_PushBack(&contexts, &added);
    }
    exe::Vector_Assign(&self->level4, &contexts);
    exe::GameInputContexts_ApplyLevels(self, 4);
    if (contexts.first) exe::free(contexts.first);
}

x32::Rep rows[] = {
    {0x4D8C00, "auto_camera_and_input", "GameInputContexts_SetLevel4Set", GAME_CDECL(GameInputContexts_SetLevel4Set)},
};
const bool installed = install(rows);
}  // namespace
}
