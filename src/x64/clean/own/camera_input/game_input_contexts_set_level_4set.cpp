// by hand: fix_scene, 15.12.2026; the judge: proven
#include "game_input_contexts_set_level_4set_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_game_input_contexts_set_level_4set {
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
    {EXE_ROW(fn::menu::inputLevel4), "camera_input_game_input_contexts_set_level_4set", "GameInputContexts_SetLevel4Set", GAME_CDECL(GameInputContexts_SetLevel4Set)},
};
extern "C" const x32::Fn k3a_004D8C00 = GAME_CDECL(GameInputContexts_SetLevel4Set); extern "C" void k3_004D8C00(x32::Cpu& c) { k3a_004D8C00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
