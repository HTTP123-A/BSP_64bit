#include "own/scene/world_state.h"
#include "airframe.h"
// by hand: fix_rest, 15.12.2026; the judge: proven
#include "plane_handle_state_message_kinds_calls.h"

namespace game::planes_plane_handle_state_message_kinds {
namespace {
// 7D0B80
void createDebris(Plane* self) { self->debris.address = addressOf(exe::PlaneDebrisSpawner_Create(g_session->debrisSpawner, self)); }

// fire and smoke in the middle of the lost wing
void burnWhereWingWas(Plane* self, NodeList& wing) {
    u32 effect{}, copy{};
    exe::EffectHandle_Acquire(&effect, 11, 1);
    Vec3 middle{};
    for (u32 i = 0; i < wing.size(); ++i) {
        Node* mesh = exe::NodeList_At(&wing, i)->get();
        Node* place = exe::NodeList_At(&wing, i)->get();
        if (!(place->flags & 2)) exe::Transform_RefreshWorldMatrix(place);
        Box24 box{};
        Vec3 center{}, inWorld{};
        const Vec3* local = exe::Aabb_Center(callVirtual<Box24*>(mesh, 19, {&box}), &center);
        exe::Vector3f_AddInPlace(&middle, exe::Vector3f_TransformAffinePoint(local, &inWorld, place->world));
    }
    exe::Vector3f_DivideByScalarInPlace(&middle, bitsOf(float(wing.size())));
    Vec3 inPlane{};
    const Vec3* at = exe::Vector3f_TransformAffinePoint(&middle, &inPlane, exe::Node_GetInverseWorldMatrix(self->root));
    Node* root = self->root.get();
    exe::EffectHandle_Copy(&copy, &effect);
    Ref<Effect> slot{};
    Effect* created = exe::PointEffect_Create(&slot, root, copy, at, 1, 0, 0)->get();
    exe::RefPtrSlot_Release(&slot);
    if (created) created->isOwn = 1;
    exe::RefCountedHandle_Release(&effect);
}

void loseWing(Plane* self, Node* model, u32 wingName, u32 aileronName, u32 motorName) {
    NodeList wing{};
    exe::Node_CollectChildrenByNamePrefix(model, &wing, wingName);
    Node* aileron = exe::Model_FindNoteNode(model, aileronName);           // exe_receivers: holder plane->model->root, as the exe
    if (aileron && wing.size() != 0) {
        exe::Plane_HideModel(aileron);
        if (wing.size() != 0) burnWhereWingWas(self, wing);
        for (u32 i = 0; i < wing.size(); ++i) exe::Plane_HideModel(exe::NodeList_At(&wing, i)->get());
    }
    NodeList broken{};                                                    // the torn off parts of this wing
    String name{};
    exe::NativeString_Assign(&name, motorName);
    exe::Node_CollectDescendantsMatching(self->root, &broken, &name);
    exe::NativeString_DestroyStorage(&name);
    for (u32 i = 0; i < broken.size(); ++i) exe::Plane_SpawnDebrisParts(self, exe::NodeList_At(&broken, i)->get(), -1);
    exe::NodeList_Destroy(&broken);
    exe::NodeList_Destroy(&wing);
}

void explode(Plane* self) {
    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self);
    if (self->height > -5.0f) {
        if (::world::stateOf(g_session->options.get()).active != 0 && self->removed == 0) {
            if (!self->debris) createDebris(self);
            if (self->debris) exe::PlaneDebris_Spawn(self->debris);
        }
        const s32 matrix = exe::EntityPose_GetWorldMatrix(self);
        const s32 root = g_session->effectRoot;
        u32 copy{};
        exe::EffectHandle_Copy(&copy, self->planeClass + 0x214);
        Ref<Effect> slot{};
        Effect* created = exe::PointEffect_CreateFromMatrix(&slot, root, copy, matrix, 0, 0)->get();
        exe::RefPtrSlot_Release(&slot);
        if (created) created->isOwn = 1;
    }
    exe::MissionEntity_Kill(self, 1);
    self->health = -1.0f;
}

// the host tells the state of a plane. 99: explodes, 100: crashes, 101: an engine is gone, 102: lands as a wreck, 103: a wing is gone
void Plane_HandleStateMessageKinds(Plane* self, StateMessage* message) {
    const auto isKind = [&](s32 kind) { return callVirtual<bool>(message, 3, {kind}); };
    if (g_session->role == 2 || self->dead == 0) self->health = message->health;
    if (self->removed != 0) return;
    Node* model = self->model ? self->model->root.get() : nullptr;

    if (isKind(102) || (self->health > 0.0f && call<bool>(self->wheels->areOnGround, &self->wheels) && isKind(99))) {
        exe::PlaneEngineList_StopAll(&self->engines);
        self->enginesStopped = 1;
        if (self->field_969 != 0 && model) self->field_969 = 0;
    }
    else if (isKind(99)) explode(self);
    else if (isKind(100)) {
        exe::Plane_BindCrashEffect(self);
        exe::PlaneEngineList_StopAll(&self->engines);
        self->enginesStopped = 1;
    }
    else if (isKind(101)) {
        exe::PlaneEngineList_DestroyEngineAt(&self->engines, message->engine);
        if (self->dead != 0 && self->removed == 0 && !self->debris) createDebris(self);
        return;
    }
    else {
        if (!isKind(103)) return;
        self->wingLost = 1;
        if (!model) return;
        if (message->rightWing != 0) {
            self->rightWingLost = 1;
            loseWing(self, model, game::exe::var::text::rwing, game::exe::var::text::aileron_r, game::exe::var::text::jobbszarny_letorik);
        }
        else {
            self->leftWingLost = 1;
            loseWing(self, model, game::exe::var::text::lwing, game::exe::var::text::aileron_l, game::exe::var::text::balszarny_letorik);
        }
        exe::Plane_HideOtherMeshHolders(self);
    }

    if (self->wreckReported != 0 || self->dead != 0) return;
    self->wreckReported = 1;
    callVirtual<s32>(self, 28, {1});
    if (0.17453294f > planes::airframeOf(reinterpret_cast<planes::Plane*>(self)).attitude.roll) self->field_9E8 = 0.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::Plane_HandleStateMessageKinds), "planes_plane_handle_state_message_kinds", "Plane_HandleStateMessageKinds", GAME_MEMBER(Plane_HandleStateMessageKinds)},
};
const bool installed = install(rows);
}  // namespace
}
