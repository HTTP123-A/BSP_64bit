// by hand: fix_ai, 15.12.2026; the judge: proven
#include "fish_school_model_update_camera_fade_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_fish_school_model_update_camera_fade {
namespace {
constexpr float kSightSquared = 90000.0f;
constexpr double kWorstGap = 5.0;                       // a fish so far from its place in the formation swims at high speed

void refresh(Transform* node) {
    if (!(node->flags & 2)) exe::Transform_RefreshWorldMatrix(node);
}

// turns a fish to its place in the formation and lets it swim
void followPlace(const FishSchoolModel* self, Fish& fish, Vec3 place, float blend, float seconds) {
    Vec3 toPlace = place - fish.place;
    const float gap = float(double(exe::Vector3f_Length(&toPlace)) + 0.005f);
    const Vec3 wanted{toPlace.x / gap, toPlace.y / gap, toPlace.z / gap};
    fish.direction += (wanted - fish.direction) * blend;
    exe::Geometry_NormalizeVectorWithFloor(&fish.direction);
    const float low = self->lowSpeed, high = self->highSpeed;
    float speed = float(gap / kWorstGap * (double(high) - low) + low);
    if (speed > high) speed = high;
    fish.speed = float((double(speed) - fish.speed) * blend + fish.speed);
    fish.place += fish.direction * (fish.speed * seconds);
}

// 707B00
// the swarm swims and is seen only while the camera is below the water and near
void FishSchoolModel_UpdateCameraFade(FishSchoolModel* self, float seconds) {
    if (seconds == 0.0f) return;
    auto* game = g_game.get();
    if (!game || !game->camera) return exe::SceneNode_SetVisibilityFactor(self->node, 0.0f, 0);
    auto* camera = game->camera.get();
    refresh(camera);
    game = g_game.get();
    if (camera->place.y > 0.0f) return exe::SceneNode_SetVisibilityFactor(self->node, 0.0f, 0);
    auto* node = self->node.get();
    refresh(node);
    game = g_game.get();
    Vec3 leaderPlace{};
    exe::Vector3f_TransformAffinePointViaScratch(&leaderPlace, self->fish, &node->world);
    camera = game->camera.get();
    refresh(camera);
    const Vec3 far = leaderPlace - camera->place;
    if (float(double(far.x) * far.x + double(far.y) * far.y + double(far.z) * far.z) > kSightSquared) return exe::SceneNode_SetVisibilityFactor(self->node, 0.0f, 0);
    exe::SceneNode_SetVisibilityFactor(self->node, 1.0f, 0);

    self->secondsLeft -= seconds;
    if (0.0f >= self->secondsLeft) exe::FishSchoolModel_RespawnFish(self);
    const float whole = 1.0f, part = self->agility * seconds;
    const float blend = exe::Math_MinFloatByRef(&whole, &part);
    Vec3 difference{};
    auto* direction = &self->fish->direction;
    *direction += *exe::Vector3f_SubtractTo(&self->goal, &difference, direction) * blend;
    exe::Geometry_NormalizeVectorWithFloor(&self->fish->direction);
    auto* leader = self->fish.get();
    const Vec3 step = leader->direction * (leader->speed * seconds);
    exe::Vector3f_AddInPlace(leader, &step);

    leader = self->fish.get();
    const Vec3 worldUp{0.0f, 1.0f, 0.0f};
    Vec3 result{};
    Vec3 side = *exe::Vector3f_Cross(&result, &worldUp, &leader->direction);
    Vec3 up = *exe::Vector3f_Cross(&result, &leader->direction, &side);
    exe::Geometry_NormalizeVectorWithFloor(&side);
    exe::Geometry_NormalizeVectorWithFloor(&up);
    for (s32 i = 1; i < self->fishCount; ++i) {
        const Vec3 offset = self->formation.get()[i];
        const Vec3 place = self->fish->place + leader->direction * offset.z + side * offset.x + up * offset.y;
        followPlace(self, leader[i], place, blend, seconds);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_FishSchoolModel_UpdateCameraFade), "camera_input_fish_school_model_update_camera_fade", "FishSchoolModel_UpdateCameraFade", GAME_MEMBER(FishSchoolModel_UpdateCameraFade)},
};
extern "C" const x32::Fn k3a_00707B00 = GAME_MEMBER(FishSchoolModel_UpdateCameraFade); extern "C" void k3_00707B00(x32::Cpu& c) { k3a_00707B00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
