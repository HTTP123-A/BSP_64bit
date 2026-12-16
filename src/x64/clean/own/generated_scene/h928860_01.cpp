// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h928860_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h928860 {
namespace {
// 928860
void GameEntity_PlaceInWorld(Landscape* self, s32 arg1, s32 arg2, s32 arg3) {
    auto* lock = exe::EntityRegistry_GetSceneLock(self)->field_4.get();
    if (lock) {
        call(imported(kImport_EnterCriticalSection), 0, {lock});
        ++lock->field_18;
    }
    const s32 value_30 = self->field_30;
    const bool newParent = arg2 != value_30;
    if (newParent && value_30 != 0) callVirtual(self, 77 /* UnregisterFromWorldLists */);
    exe::SceneNode_AttachToParents(self, arg1, arg2, arg3);
    if (newParent && self->field_30 != 0) callVirtual(self, 76 /* RegisterInWorldLists */);
    if (lock) {
        --lock->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {lock});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_GameEntity_PlaceInWorld_00928860), "auto_scene", "GameEntity_PlaceInWorld", GAME_MEMBER(GameEntity_PlaceInWorld)},
};
extern "C" const x32::Fn k3a_00928860 = GAME_MEMBER(GameEntity_PlaceInWorld); extern "C" void k3_00928860(x32::Cpu& c) { k3a_00928860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
