// by hand: fix_scene, 15.12.2026; the judge: proven
#include "soldier_s_entity_init_calls.h"

namespace game::scene_soldier_s_entity_init {
namespace {
// 4AFFE0
// effects of the soldier's weapon are cut off from a certain distance on
void Soldier_SEntityInit(Soldier* self) {
    self->animation = -1;
    self->animated = self->soldierClass->field_30 != 0;
    exe::ClassEntity37_SEntityInitBase(self);
    const bool hasInner = exe::NativeTaggedB6_ReadDword38(self->model->field_160->node) != 0;
    const float distance = exe::SoldierGlobals_GetSingleton()->fireEfxClipDistance;
    Node* node = self->model->field_160->node.get();
    exe::Node_SetWord50(hasInner ? node->node_34.get() : node, distance);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Soldier_SEntityInit), "scene_soldier_s_entity_init", "Soldier_SEntityInit", GAME_MEMBER(Soldier_SEntityInit)},
};
const bool installed = install(rows);
}  // namespace
}
