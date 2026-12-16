// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h795ee0_calls.h"

namespace game::h795ee0 {
namespace {
// 795EE0
enum EntityFunction { kIsKindOf = 23 };
enum EntityKind { kGun = 6, kPlane = 15, kKind24 = 24 };
enum ViewFunction { kAdvance = 55, kGetMatrix = 69 };
constexpr float kAimDistance = 200.0f;

struct Step {
    float before, after;                                                  // the angles of the keys on both sides of now
    float part;                                                           // of the way between them
};

// behind the last key: part 0, so that its angle stays
Step findStep(GameCameraModifier* self, const Vector<CameraKey>& keys, float (*resolve)(Word, Word), float now) {
    Step step{};
    float before = 0.0f;
    for (s32 i = 0; i < keys.size(); ++i) {
        if (!(now >= keys[i].time)) {
            step.part = (now - before) / (keys[i].time - before);
            step.after = resolve(self, i);
            break;
        }
        before = keys[i].time;
        step.before = resolve(self, i);
    }
    return step;
}

float angleOf(const Step& step, float linear, float eased) {
    const float part = linear * step.part + (1.0f - linear) * eased;
    return (1.0f - part) * step.before + part * step.after;
}

float easeInOut(float x) {
    if (x < 0.0f) return 0.0f;
    if (x > 1.0f) return 1.0f;
    const float y = x < 0.5f ? x : 1.0f - x;
    const float square = y * y;
    return x < 0.5f ? square + square : 1.0f - (square + square);
}

// the angles from the entity of the camera to the target
void lookAtTarget(Entity* entity, Entity* target, float& rho, float& theta) {
    if (entity->hasInverse == 0) {
        exe::EntityPose_RefreshWorld(entity);
        entity->hasInverse = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&entity->inverse, &entity->world);
    }
    if (target->worldIsFresh == 0) exe::EntityPose_RefreshWorld(target);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&target->world.m[3], &place, &entity->inverse);
    rho = float(std::atan2(double(place.x), double(place.z)));
    const float square = place.x * place.x + place.z * place.z;
    const float distance = std::sqrt(square);
    theta = -float(std::atan2(double(place.y), double(distance)));
}

bool isKindOf(Entity* entity, EntityKind kind) { return callVirtual<bool>(entity, kIsKindOf, {kind}); }

void turnView(GameCameraModifier* self, Entity* entity, float rho, float theta) {
    View* view = self->view.get();
    if (!isKindOf(entity, kPlane) && !isKindOf(entity, kKind24)) {
        if (!isKindOf(entity, kGun) || view->field_3E8 != 0) return;
        view->gunRho = rho;
        view->gunTheta = theta;
    }
    else if (self->setsAngles == 0) {
        view->wantedTheta = theta;
        view->wantedRho = rho;
        view->theta = theta;
        view->rho = rho;
    }
    else {
        if (self->target) lookAtTarget(entity, self->target.get(), rho, theta);
        exe::Camera_SetAngles(view, rho, theta, 1);
    }
}

void publishView(GameCameraModifier* self) {
    Matrix world{};
    callVirtual(self->view.get(), kGetMatrix, {&world});
    GameCamera* camera = self->camera.get();
    const float (&m)[4][4] = world.m;
    camera->world = world;
    camera->isChanged = 1;
    camera->position = {m[3][0], m[3][1], m[3][2]};
    camera->up = {m[1][0], m[1][1], m[1][2]};
    AimPoint* aim = camera->aimPoint.get();
    if (!aim) return;
    const Vec3 way{m[2][0] * kAimDistance, m[2][1] * kAimDistance, m[2][2] * kAimDistance};
    aim->isChanged = 1;
    aim->up = aim->oldUp = camera->up;
    aim->place = aim->oldPlace = {way.x + camera->position.x, way.y + camera->position.y, way.z + camera->position.z};
}

void GameCameraModifier_Evaluate(GameCameraModifier* self, float time, u32, float offset) {
    const float now = time + offset;
    const float passed = now - self->lastTime;
    self->camera->field_CC = 0.0f;
    if (passed > 0.0f) {
        if (self->view) {
            const Step thetaStep = findStep(self, self->thetaKeys, &exe::GameCameraModifier_ResolveThetaKey, now);
            const float theta = angleOf(thetaStep, self->thetaLinear, exe::MovieCamera_EaseInOutQuad(thetaStep.part));
            const Step rhoStep = findStep(self, self->rhoKeys, &exe::GameCameraModifier_ResolveRhoKey, now);
            const float rho = angleOf(rhoStep, self->rhoLinear, easeInOut(rhoStep.part));
            Entity* entity = self->camera->entity.get();
            if (!self->rhoKeys.isEmpty() || !self->thetaKeys.isEmpty() || self->target) turnView(self, entity, rho, theta);
            if (self->setsAngles != 0 && entity && isKindOf(entity, kPlane)) exe::Plane_SyncCockpitCameraGunShake(entity, self->view);
            callVirtual(self->view.get(), kAdvance, {passed});
            publishView(self);
        }
        self->lastTime = now;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::GameCameraModifier_Evaluate), "auto_camera_and_input", "GameCameraModifier_Evaluate", GAME_MEMBER(GameCameraModifier_Evaluate)},
};
const bool installed = install(rows);
}  // namespace
}
