// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h7a5110_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7a5110 {
namespace {
// 7A5110
enum Mode { kFree = 0, kNearEntity = 1, kVehicleCamera = 2, kFromAbove = 3, kOrbit = 4, kOnPath = 5, kBehindToTarget = 6 };
enum EntityFunction { kGetSpeed = 13 };
enum MoverFunction { kReset = 3 };
constexpr float kLeadOfSettings = -1.0f;

const Matrix& worldOf(Entity* entity) {
    if (entity->worldIsFresh == 0) exe::EntityPose_RefreshWorld(entity);
    return entity->world;
}
Vec3 wayTo(Entity* entity, const Vec3& from) {
    const float* place = worldOf(entity).m[3];
    return {place[0] - from.x, place[1] - from.y, place[2] - from.z};
}

// goes on from where the camera of the player stands
void startAtPlayerCamera(MovCam* self) {
    PlayerCamera* camera = g_game->playerCamera.get();
    if ((camera->flags & 2) == 0) exe::Transform_RefreshWorldMatrix(camera);
    exe::Matrix_Copy4x4X87(&self->local, &camera->world);
    exe::MovCam_SeedFromMover(self);
}

void settle(MovCam* self) {
    exe::MovCam_ResetMotion(self);
    exe::MovCam_ApplyPositionAndAngles(self);
}

void goNearEntity(MovCam* self, bool moves) {
    const float radius = float(self->carrier->vehicleClass->size * 21.0);
    startAtPlayerCamera(self);
    Vec3 step = wayTo(self->carrier.get(), self->position);
    const float distance = exe::Vector3_LengthFloatThreshold(&step);
    if (!moves) return;
    const Vec3 way = wayTo(self->carrier.get(), self->position);
    const float part = float(1.0 - radius * 0.25 / distance);
    step = {way.x * part, way.y * part, way.z * part};
    self->position = {step.x + self->position.x, step.y + self->position.y, step.z + self->position.z};
    self->speed = *callVirtual<Vec3*>(self->carrier.get(), kGetSpeed, {&step});
    exe::CameraPosition_AimAtTargetOffset(self, self->carrier, kLeadOfSettings);
    self->followed = self->carrier;
    self->field_3E8 = 0.0f;
    exe::MovCam_WrapAndClampAngles(self);
    exe::MovCam_ApplyPositionAndAngles(self);
    exe::MovCam_ResetMotion(self);
}

// the place of the camera in the vehicle; a class without cameras has one above its middle
void placeInVehicle(MovCam* self) {
    VehicleClass* vehicle = self->carrier->vehicleClass.get();
    Matrix room;
    if (vehicle->cameras && vehicle->cameras->count > self->cameraIndex) {
        const Matrix& place = exe::VehicleCameraArray_At(vehicle->cameras, self->cameraIndex)->place;
        exe::Matrix_Copy4x4X87(&self->shake, exe::Transform_InitTranslation(&room, &place.m[3]));
        const String& name = exe::VehicleCameraArray_At(self->carrier->vehicleClass->cameras, self->cameraIndex)->name;
        String copy{};                                                    // by value: the callee destroys it
        exe::NativeString_CopyConstruct(&copy, &name);
        exe::MovCam_ShowModeText(self->settings, copy.length, copy.characters);
        return;
    }
    room = {{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, vehicle->size, 1.0f}}};
    exe::Matrix_Copy4x4X87(&self->shake, &room);
}

void goIntoVehicle(MovCam* self) {
    if (self->followed.address == self->carrier.address) self->followed.address = 0;
    exe::MovCam_SeedAnglesFromVehicleCamera(self, self->carrier);
    *exe::CameraIndexMap_At(self->settings->cameraIndices, &self->carrier) = self->cameraIndex;
    placeInVehicle(self);
    void* angles = exe::CameraAnglesMap_At(self->settings->cameraAngles, &self->carrier);
    self->angles = *exe::AnglesVector_At(angles, self->cameraIndex);
    const Matrix& vehicle = worldOf(self->carrier.get());
    Matrix pitch, yaw, turned, placed, world;
    const Matrix* product = exe::Matrix_SetRotationYNegated(&yaw, self->angles.yaw);
    product = exe::Matrix_Multiply4x4(exe::Matrix_SetRotationXNegated(&pitch, self->angles.pitch), &turned, product);
    product = exe::Matrix_Multiply4x4(product, &placed, &self->shake);
    exe::Matrix_Copy4x4X87(&self->local, exe::Matrix_Multiply4x4(product, &world, &vehicle));
    self->field_490 = 1;
    if (self->camera) exe::Camera_SetNearPlane(self->camera, 0.1f);
}

void goOnPath(MovCam* self) {
    if (self->isPathOwn != 0) {
        exe::CameraPosition_UpdatePath(self);
    }
    else {
        Vec3 direction{}, aim{};
        exe::CameraPath_SampleWorld(self->path, self->pathPlace, &self->position, &direction, 0);
        exe::Vector3f_AddTo(&self->position, &aim, &direction);
        exe::CameraPosition_AimAtPoint(self, aim.x, aim.y, aim.z);
    }
    settle(self);
}

void setOrbit(MovCam* self, Entity* entity, const void* point, float height) {
    CameraRef orbit{};
    exe::CameraRef_Assign(&self->orbit, exe::CameraRef_ConstructPoint(&orbit, entity, point));
    exe::CallbackOwner_Destroy(&orbit);
    self->orbit.point.y = height + self->orbit.point.y;
}

// the orbit point on the line from the target through the place where the carrier will be, behind the carrier
void orbitBehind(MovCam* self) {
    const Matrix* world = exe::EntityPose_GetWorldMatrix(self->carrier);
    Vec3 forward{}, led{}, ahead{}, place{}, normal{};
    const Vec3* way = exe::Vector3f_ScaleTo(&world->m[2], &forward, self->orbitDistance);
    way = exe::Vector3f_ScaleTo(way, &led, self->settings->lead);
    way = exe::Vector3f_DivideScalarTo(way, &ahead, self->zoom);
    exe::Vector3f_AddTo(exe::EntityPose_GetWorldPositionRefreshed(self->carrier), &place, way);
    const Vec3* target = exe::EntityPose_GetWorldPositionRefreshed(self->target);
    const Vec3 back{place.x - target->x, place.y - target->y, place.z - target->z};
    const Vec3* direction = exe::Vector3f_Normalize(&normal, &back);
    const float distance = self->orbitDistance;
    const Vec3 step{direction->x * distance, direction->y * distance, direction->z * distance};
    const Vec3 point{step.x + place.x, place.y + step.y, place.z + step.z};
    setOrbit(self, nullptr, &point, self->orbitHeight);
}

void goToOrbit(MovCam* self, bool moves) {
    startAtPlayerCamera(self);
    if (self->mode == kFromAbove) {
        self->followed.address = 0;
        self->orbitAngles = {-1.5707964f, self->angles.yaw};
        const Vec3 middle{};
        Entity* carrier = self->carrier.get();
        setOrbit(self, carrier, carrier ? static_cast<const void*>(&middle) : &self->local.m[3], g_library->tuning->orbitHeight);
    }
    else if (self->mode == kBehindToTarget) {
        orbitBehind(self);
    }
    if (!moves) return;
    Vec3 room{};
    self->position = *exe::CameraRef_Resolve(&self->orbit, &room, 1);
    self->speed = *callVirtual<Vec3*>(self->carrier.get(), kGetSpeed, {&room});
    if (self->mode == kFromAbove) {
        self->angles = self->orbitAngles;
    }
    else {
        const Ref<Entity> aim = self->target ? self->target : self->carrier;
        exe::CameraPosition_AimAtTargetOffset(self, aim, kLeadOfSettings);
        self->followed = aim;
        self->orbitAngles = self->angles;
    }
    settle(self);
}

// moves: the camera jumps to its new place at once
void MovCam_EnterMode(MovCam* self, u8 moves) {
    self->field_4B4 = 0;
    self->push = {};
    self->anglePush = {};
    self->zoom = 1.0f;
    if (self->camera) {
        exe::Camera_SetFieldOfView(self->camera, g_F889B4);
        exe::Camera_SetNearPlane(self->camera, 2.0f);
    }
    const u32 followed = self->followed.address;
    const bool isKnown = followed == self->target.address || followed == self->carrier.address;
    if (!isKnown || self->mode == kFree || self->mode == kOnPath) self->followed.address = 0;

    switch (self->mode) {
    case kFree:
        startAtPlayerCamera(self);
        break;
    case kNearEntity:
    case kVehicleCamera:
        if (!self->carrier) {
            self->mode = kFree;
            return;
        }
        if (self->mode == kNearEntity) goNearEntity(self, moves != 0);
        else goIntoVehicle(self);
        break;
    case kFromAbove:
    case kOrbit:
    case kBehindToTarget:
        goToOrbit(self, moves != 0);
        break;
    case kOnPath:
        goOnPath(self);
        break;
    }
    callVirtual(&self->mover, kReset, {});
    exe::WeatherConfig_ApplyCameraShake(g_game->weather, self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovCam_EnterMode), "auto_camera_and_input", "MovCam_EnterMode", GAME_MEMBER(MovCam_EnterMode)},
};
extern "C" const x32::Fn k3a_007A5110 = GAME_MEMBER(MovCam_EnterMode); extern "C" void k3_007A5110(x32::Cpu& c) { k3a_007A5110(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::h7a5110
