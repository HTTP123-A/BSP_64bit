// by hand: W1 fix, 22.12.2026 (B20.0 judge: a World twin row whose body was a port that the judge cannot see); from the machine code of 481640
// entity_manager_update.cpp - the entity manager's step: nothing while the world is stopped (world::State.active, not the shell byte +4AC), else the
// step of the object it keeps at +8 (its function 1), with the time of the step.
#include "own/scene/world_state.h"
#include "own/shared/owners.h"
#include "own/shared/x87_copy.h"

namespace game::scene_entity_manager_update {
namespace {
#pragma pack(push, 1)
struct GameLink { u8 before[0x19CC]; u32 world; };
struct EntityManager { u8 before[8]; Ref<void> stepped; };
#pragma pack(pop)
// 481640
void EntityManager_Update(EntityManager* self, float dt) {
    const u32 world = ::owners::slot<GameLink>(::owners::game<u32>()).world;
    if (!::world::stateOf(world).active) return;
    callVirtual(self->stepped.get(), 1, {x87Copy(dt)});                    // fld / fstp of the argument
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_EntityManager_Update), "scene_entity_manager_update", "EntityManager_Update", GAME_MEMBER(EntityManager_Update)},
};
const bool installed = install(rows);
}  // namespace
}
