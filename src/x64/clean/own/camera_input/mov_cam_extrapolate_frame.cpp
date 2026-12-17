// by hand: fix_scene, 15.12.2026; the judge: proven
#include "mov_cam_extrapolate_frame_calls.h"

namespace game::camera_input_mov_cam_extrapolate_frame {
namespace {
// 79C200
constexpr u32 kMoverPart = 368;                                         // the function is virtual there
enum Mode { kZoomed = 2, kOnPath = 5, kBetweenPoints = 7 };
enum Action { kFirstButton = 120, kFirstAxis = 124, kButton2 = 129 };

void collectInput(MovCam* self) {
    for (s32 i = 0; i < 4; ++i) self->wasPressed[i] |= u8(exe::InputAction_WasPressedThisFrame(g_inputActions, kFirstButton + i));
    for (s32 i = 0; i < 5; ++i) self->axes[i] = exe::InputManager_GetSingleton()->state->actions[kFirstAxis + i].value;
    self->wasPressed2[0] |= u8(exe::InputAction_WasPressedThisFrame(g_inputActions, kButton2 + 1));
    self->wasPressed2[1] |= u8(exe::InputAction_WasPressedThisFrame(g_inputActions, kButton2 + 2));
    self->wasPressed2[2] |= u8(exe::InputAction_WasPressedThisFrame(g_inputActions, kButton2));
}

void turn(MovCam* self, float seconds) {
    if (self->isFollowing != 0) {
        exe::MovCam_FollowTarget(self, seconds);
    }
    else {
        const Angles way{self->angleSpeed.pitch * seconds, self->angleSpeed.yaw * seconds};
        self->angles = {self->oldAngles.pitch + way.pitch, self->oldAngles.yaw + way.yaw};
    }
    exe::MovCam_WrapAndClampAngles(self);
}

void moveFree(MovCam* self, float seconds) {
    const Vec3 way{self->speed.x * seconds, self->speed.y * seconds, self->speed.z * seconds};
    self->position = {self->oldPosition.x + way.x, self->oldPosition.y + way.y, self->oldPosition.z + way.z};
    turn(self, seconds);
}

void lookZoomed(MovCam* self, float seconds) {
    const float zoom = (seconds * self->zoomSpeed + 1.0f) * self->oldZoom;
    self->zoom = zoom;
    if (zoom < 1.0f) self->zoom = 1.0f;
    else if (zoom > 21.0f) self->zoom = 21.0f;
    exe::Camera_SetFieldOfView(self->camera, g_F889B4 / self->zoom);
    turn(self, seconds);
    const Matrix* carrier = exe::EntityPose_GetWorldMatrix(self->carrier);
    Matrix pitch, yaw, turned, shaken, world;
    const Matrix* product = exe::Matrix_SetRotationYNegated(&yaw, self->angles.yaw);
    product = exe::Matrix_Multiply4x4(exe::Matrix_SetRotationXNegated(&pitch, self->angles.pitch), &turned, product);
    product = exe::Matrix_Multiply4x4(product, &shaken, &self->shake);
    exe::Matrix_Assign(&self->local, exe::Matrix_Multiply4x4(product, &world, carrier));
}

void moveOnPath(MovCam* self, float seconds) {
    const float end = self->pathEnd, start = self->pathStart;
    if (start > end) {
        const float step = end + seconds * self->settings->pathSpeed, limit = start - 0.01f;
        self->pathPlace = exe::Math_MinFloatByRef(&limit, &step);
    }
    else if (end > start) {
        const float step = end - seconds * self->settings->pathSpeed, limit = start + 0.01f;
        self->pathPlace = exe::Math_MaxFloatByRef(&limit, &step);
    }
    if (self->isPathOwn == 0) {
        Vec3 direction{}, aim{};
        exe::CameraPath_SampleWorld(self->path, self->pathPlace, &self->position, &direction, 0);
        exe::Vector3f_AddTo(&self->position, &aim, &direction);
        exe::CameraPosition_AimAtPoint(self, aim.x, aim.y, aim.z);
    }
    else {
        exe::CameraPosition_UpdatePath(self);
    }
    if (!(seconds > 0.0001f)) return;
    Vec3 way{}, speed{};
    self->speed = *exe::Vector3f_DivideScalarTo(exe::Vector3f_SubtractTo(&self->position, &way, &self->oldPosition), &speed, seconds);
    const Angles turned{self->angles.pitch - self->oldAngles.pitch, self->angles.yaw - self->oldAngles.yaw};
    self->angleSpeed = {turned.pitch / seconds, turned.yaw / seconds};
}

// a point of the entity in the world; without an entity it is one of the world already
const Vec3& inWorld(Vec3& room, const Vec3& point, Entity* entity) {
    return entity ? *exe::Vector3f_TransformAffinePointViaScratch(&room, &point, exe::EntityPose_GetWorldMatrix(entity)) : point;
}

void lookBetweenPoints(MovCam* self) {
    Vec3 room{};
    self->position = inWorld(room, self->carrierPoint, self->carrier.get());
    const Vec3 aim = inWorld(room, self->targetPoint, self->target.get());
    exe::CameraPosition_AimAtPoint(self, aim.x, aim.y, aim.z);
}

// a picture between two logic steps: moves the camera on from the state of the last step
void MovCam_ExtrapolateFrame(void* mover, float seconds) {
    auto* self = pointer<MovCam>(addressOf(mover) - kMoverPart);
    collectInput(self);
    const s32 mode = self->mode;
    const bool isFree = mode == 0 || mode == 1 || mode == 3 || mode == 4 || mode == 6;
    if (isFree) moveFree(self, seconds);
    else if (mode == kZoomed) lookZoomed(self, seconds);
    else if (mode == kOnPath) moveOnPath(self, seconds);
    else if (mode == kBetweenPoints) lookBetweenPoints(self);
    if (isFree || mode == kOnPath || mode == kBetweenPoints) {
        exe::MovCam_KeepAboveGround(self);
        exe::MovCam_ApplyPositionAndAngles(self);
    }
    self->worldIsFresh = 0;
    self->hasInverse = 0;
    for (auto* child = self->firstChild.get(); child; child = child->nextSibling.get()) exe::SceneNode_InvalidateSubtreePose(child);
    exe::CameraMover_ApplyShakeAndPublishPose(self, seconds);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::MovCam_ExtrapolateFrame), "camera_input_mov_cam_extrapolate_frame", "MovCam_ExtrapolateFrame", GAME_MEMBER(MovCam_ExtrapolateFrame)},
};
const bool installed = install(rows);
}  // namespace
}
