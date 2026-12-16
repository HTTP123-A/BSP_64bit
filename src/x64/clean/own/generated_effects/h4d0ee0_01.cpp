// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h4d0ee0_calls.h"

namespace game::h4d0ee0 {
namespace {
// 4D0EE0
void SceneRecord_PreloadEffects(SceneRecord* self) {
    exe::EffectHandleVector_Resize(&self->effects, 0);
    for (s32 i = 0; i < self->effectCount; ++i) {
        Ref<Effect> effect{};
        exe::EffectHandleVector_PushBack(&self->effects, exe::EffectHandle_AcquireByName(&effect, &self->effectNames[i], 1));
        letGo(effect.get());
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::SceneRecord_PreloadEffects), "auto_effects", "SceneRecord_PreloadEffects", GAME_MEMBER(SceneRecord_PreloadEffects)},
};
const bool installed = install(rows);
}  // namespace
}
