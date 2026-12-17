// by hand: fix_scene, 15.12.2026; the judge: proven
#include "game_input_contexts_set_level_2set_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_game_input_contexts_set_level_2set {
namespace {
// 4D8AE0
void GameInputContexts_SetLevel2Set(GameInputContexts* self, s32) {                // a list of contexts, closed by 0
    Vector<s32> contexts{};
    for (const s32* context = &argumentObject<s32>(2); *context != 0; ++context) {
        const s32 added = *context;
        exe::Vector_PushBack(&contexts, &added);
    }
    exe::GameInputContexts_SetLevelSet(self, 2, &contexts);
    if (contexts.first) exe::free(contexts.first);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::screens::closeList), "camera_input_game_input_contexts_set_level_2set", "GameInputContexts_SetLevel2Set", GAME_CDECL(GameInputContexts_SetLevel2Set)},
};
extern "C" const x32::Fn k3a_004D8AE0 = GAME_CDECL(GameInputContexts_SetLevel2Set); extern "C" void k3_004D8AE0(x32::Cpu& c) { k3a_004D8AE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
