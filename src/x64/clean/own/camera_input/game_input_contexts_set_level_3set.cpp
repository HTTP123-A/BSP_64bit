// by hand: fix_scene, 15.12.2026; the judge: proven
#include "game_input_contexts_set_level_3set_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_game_input_contexts_set_level_3set {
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
    {EXE_ROW(fn::screens::openList), "camera_input_game_input_contexts_set_level_3set", "GameInputContexts_SetLevel3Set", GAME_CDECL(GameInputContexts_SetLevel3Set)},
};
extern "C" const x32::Fn k3a_004D8B70 = GAME_CDECL(GameInputContexts_SetLevel3Set); extern "C" void k3_004D8B70(x32::Cpu& c) { k3a_004D8B70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
