#include "own/scene/world_state.h"
// by hand: fix_scene, 15.12.2026; the judge: proven
#include "world_destruct_calls.h"

namespace game::scene_world_destruct {
namespace {
// 904C40
void World_Destruct(World* self) {
    self->table = game::exe::var::rdata::rdata_CE7784;
    auto& state = ::world::stateOf(self);
    state.active = 0;
    g_E0AF20 = 0;
    for (auto* entity = self->entities->get(); entity; entity = entity->nextEntity.get()) exe::MissionEntity_Kill(entity, 7);
    exe::Game_RunExtraFixedStep(0);
    for (auto* node = self->nodes->get(); node; node = node->nextNode.get()) {
        if (node->field_5E == 0 || node->field_6C != 0) continue;
        const SceneNode* parent = node->parent.get();
        if (!parent || parent->field_5E == 0) exe::SceneNode_Kill(node);     // it takes its children with it
    }
    exe::Game_RunExtraFixedStep(0);
    for (s32 i = 0; i < 3; ++i) {                                         // what dies may leave something behind
        for (auto* node = self->nodes->get(); node; node = node->nextNode.get()) {
            if (node->field_5C != 0) callVirtual(node, 55, {0.0f});
        }
        exe::World_UpdateMatrixInterpolators(self, 0.0f);
        exe::Game_RunExtraFixedStep(0);
    }
    if (self->entities) {
        exe::free(self->entities);
        self->entities.address = 0;
    }
    if (self->nodes) {
        exe::free(self->nodes);
        self->nodes.address = 0;
    }
    if (state.retained) {
        letGo(pointer<Object_6>(state.retained));
        state.retained = 0;
    }
    ListNode* end = self->listEnd.get();
    ListNode* node = end->next.get();
    end->next = self->listEnd;
    end->before = self->listEnd;
    self->listCount = 0;
    while (node != self->listEnd.get()) {
        ListNode* next = node->next.get();
        exe::free(node);
        node = next;
    }
    exe::free(self->listEnd);
    self->listEnd.address = 0;
    ::world::end(self);
    exe::function_BF7C6E(&self->headers, 12, 97, game::exe::fn::other::BSP_ParentList_DestroyRawHeaderCallback);
    exe::ParentList_ClearRawHeaderStorage(&self->field_C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::World_Destruct), "scene_world_destruct", "World_Destruct", GAME_MEMBER(World_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
