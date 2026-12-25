// xplanes42cc30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "own/camera_input/view_bridge.h"
#include "gen_src/modules/camera64/cam_plane.h"
#include "xplanes42cc30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes42cc30e {
namespace {
// 42CC30
void PlaneChaseCamera_Reset(PlaneChaseCamera* self) {
    exe::Entity_InheritRaceAndActivate(self);
    if (self->field_3F8 != 0) return;
    self->field_2B8.field_134 = 0.0f;
    self->field_2B8.field_E4 = 0.0f;
    auto& pose = ::camera_input::mode(self);
    pose.slide = pose.distance = pose.offset = 0.0f;
    self->field_2B8.field_F8 = 0.0f;
    self->field_2B8.field_FC = 0.0f;
    self->field_2B8.field_100 = 0.0f;
    self->field_2B8.field_104 = 0.0f;
    self->field_2B8.field_108 = 0.0f;
    self->field_2B8.field_138 = 0;
    self->field_2B8.field_118 = 0.0f;
    self->field_2B8.field_110 = 0.0f;
    self->field_2B8.field_114 = 0.0f;
    self->field_2B8.field_10C = 0.0f;
    self->field_2B8.field_124 = 0.0f;
    self->field_2B8.field_11C = 0.0f;
    self->field_2B8.field_128 = 0.0f;
    self->field_2B8.field_120 = 0.0f;
    self->field_2B8.field_130 = 0.0f;
    self->field_2B8.field_12C = 0.0f;
    std::memcpy(pose.aim.data(), &self->field_74, sizeof(pose.aim));
    ::camera_input::publish(self);
}

// 42CD50
void PlaneChaseCamera_CopyStateIfSameTarget(PlaneChaseCamera* self, Object_4* object) {
    if (self->field_2B8.entityPose_D0.get() != object->field_2B8.entityPose_D0.get()) return;
    self->field_3F8 = 10;
    self->field_2B8.field_E0 = object->field_2B8.field_E0;
    auto* object2 = &object->field_2B8;
    self->field_2B8.field_E4 = object2->field_E4;
    auto* matrix = &self->field_2B8;
    const auto& source = ::camera_input::mode(object);
    auto& pose = ::camera_input::mode(self);
    pose.slide = source.slide;
    pose.distance = source.distance;
    pose.offset = source.offset;
    matrix->field_F4 = object2->field_F4;
    matrix->field_F8 = object2->field_F8;
    matrix->field_FC = object2->field_FC;
    matrix->field_100 = object2->field_100;
    matrix->field_104 = object2->field_104;
    matrix->field_10C = object2->field_10C;
    matrix->field_110 = object2->field_110;
    matrix->field_114 = object2->field_114;
    matrix->field_118 = object2->field_118;
    matrix->field_11C = object2->field_11C;
    matrix->field_120 = object2->field_120;
    matrix->field_124 = object2->field_124;
    matrix->field_128 = object2->field_128;
    matrix->field_12C = object2->field_12C;
    matrix->field_130 = object2->field_130;
    matrix->field_134 = object2->field_134;
    matrix->field_138 = object2->field_138;
    matrix->field_13C = object2->field_13C;
    pose.aim = source.aim;
    ::camera_input::publish(self);
}

// 42CEA0
void PlaneChaseCamera_AdoptFrom(PlaneChaseCamera* self, Object_4* result) {
    if (result) {
        if (!callVirtual<bool>(result, 23, {81})) {
            if (!callVirtual<bool>(result, 23, {84})) return;
            result = exe::function_798D70(result);
            if (!result || !callVirtual<bool>(result, 23, {81})) return;
        }
        exe::PlaneChaseCamera_CopyStateIfSameTarget(self, result);
    }
}

// 42DAF0
void RandomWander_Advance(RandomWander* self, float x1) {
    const float x_24 = self->field_24;
    if (!(x_24 > self->field_30)) {
        const float x = x_24 + x1;
        self->field_24 = x;
        if (x >= self->field_28) {
            for (;;) {
                const float x_28 = self->field_28;
                const float x_2C = self->field_2C;
                if (!(x_2C >= x_28)) break;
                const float x2 = self->field_24 - x_28;
                self->field_24 = x_28;
                self->field_2C = x_2C - x_28;
                exe::RandomWander_Evaluate(self);
                exe::RandomWander_Retarget(self);
                self->field_24 = x2;
                if (!(self->field_24 >= self->field_28)) {
                    exe::RandomWander_Evaluate(self);
                    return;
                }
            }
        }
        exe::RandomWander_Evaluate(self);
    }
}

// 42E030
void PlaneCockpitCamera_SetPlane(PlaneCockpitCamera* self, Object_8* object, Vec3* to, Vec3* to2) {
    auto* child_3C0 = self->field_3C0.get();
    if (child_3C0) {
        letGo(child_3C0);
        self->field_3C0.address = 0;
    }
    self->field_3C0.address = addressOf(object);
    hold(object);
    self->field_3C4 = to->x;
    self->field_3C8 = to->y;
    self->field_3CC = to->z;
    self->field_3D0 = to2->x;
    self->field_3D4 = to2->y;
    self->field_3D8 = to2->z;
    callVirtual(self, 55 /* Step */, {0});
}

// 42E180
// to polish: 11 places without a name
void CameraMover_BuildFrustumPlanes(CameraMover* self) {
    if (self->field_1F4 != 0) return;
    auto* object = as<Object_12>(&self->field_200.field_58);
    const float fovAspectProduct = exe::Camera_GetFovAspectProduct(self->camera);
    object->field_8 = -1.0f;
    object->field_0 = 0.0f;
    object->field_4 = 0.0f;
    auto* object2 = &object->field_10;
    at<float>(object2, -4) = optics::camera(self->camera.get()).nearest;
    object2->field_0 = 0.0f;
    object2->field_4 = 0.0f;
    object2->field_8 = 1.0f;
    auto* object3 = &object2->field_10;
    at<float>(object3, -4) = 3e+02f / optics::camera(g_E188A8->field_19FC.get()).angle;
    const float x = float(std::sin(double(optics::camera(self->camera.get()).angle * 0.5f)));
    const float x2 = float(std::cos(double(optics::camera(self->camera.get()).angle * 0.5f)));
    object3->field_0 = 0.0f;
    object3->field_4 = x2;
    object3->field_C = 0.0f;
    auto* object4 = &object3->field_10;
    const float x3 = -0.0f - x;
    const float x4 = fovAspectProduct * 0.5f;
    at<float>(object4, -8) = x3;
    object4->field_0 = 0.0f;
    object4->field_4 = -0.0f - x2;
    object4->field_8 = x3;
    object4->field_C = 0.0f;
    auto* object5 = &object4->field_10;
    const float x5 = float(std::cos(double(x4)));
    object5->field_0 = x5;
    object5->field_4 = 0.0f;
    object5->field_C = 0.0f;
    auto* object6 = &object5->field_10;
    const float x6 = -0.0f - float(std::sin(double(x4)));
    at<float>(object6, -8) = x6;
    object6->field_0 = -0.0f - x5;
    object6->field_4 = 0.0f;
    object6->field_8 = x6;
    object6->field_C = 0.0f;
    auto* camera = self->camera.get();
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    const float position = camera->position;
    const float x_124 = camera->field_124;
    const float x_128 = camera->field_128;
    auto* object7 = &self->field_200;
    s32 value = 6;
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    for (;;) {
        auto* camera2 = self->camera.get();
        if (!(camera2->flags & 2)) exe::Transform_RefreshWorldMatrix(camera2);
        auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &object7->field_58, &camera2->world, 0);
        at<float>(object7, -8) = result->x;
        object7 = advance(object7, 16);
        const s32 value2 = value - 1;
        at<float>(object7, -20) = result->y;
        at<float>(object7, -16) = result->z;
        const float x7 = at<float>(object7, -24) * position + at<float>(object7, -20) * x_124 + x_128 * at<float>(object7, -16);
        at<float>(object7, -12) = x7 + object7->field_54;
        if (value == 1) {
            self->field_1F4 = 1;
            return;
        }
        value = value2;
    }
}

// 42F760
s32 PlaneCockpitCamera_Reset(PlaneCockpitCamera* self) {
    exe::Entity_InheritRaceAndActivate(self);
    const s32 singleton = exe::GameTuning_GetSingleton(self);
    Object_21 local{};
    std::memcpy(&local, pointer<void>(singleton + 132), 52u);
    float x_4 = local.field_4;
    if (0.1f > local.field_4) x_4 = 0.1f;
    const float x_30 = local.field_30;
    self->field_390 = x_4;
    ::camera_input::mode(self).distance = x_4;
    ::camera_input::publish(self);
    self->field_3B8 = x_4;
    const float x_2C = local.field_2C;
    self->field_45C = x_2C;
    self->field_460 = x_2C;
    const float x_302 = local.field_30 > 0.001f ? local.field_30 : 0.001f;   // memreview: CockpitGunfireEffectTime of planeglobals.lua; the step of the shake takes it from the time that is left until none is, 0 never ends
    self->field_468 = x_302;
    self->field_46C = x_302;
    self->field_458 = x_30 + 0.2f;
    return singleton;
}

void PlaneChaseCamera_UpdateChase(PlaneChaseCamera* self, float seconds) {
    auto& state = self->field_2B8;
    auto& pose = ::camera_input::mover(self);
    // An exact multiple of the step includes a final pass at zero seconds.
    for (float left = seconds; left >= 0.0f; left -= 0.01f) {
        const float step = left >= 0.01f ? 0.01f : left;
        auto* offsets = state.entityPose_D0 ? exe::PlaneChaseCamera_UpdateOffsets(self, step) : nullptr;
        auto* plane = state.entityPose_D0.get();
        cam64::ChaseCam chase;
        cam64::ChaseIn in;
        if (plane && !plane->field_5D && !plane->field_911) {
            if (!plane->worldValid) exe::EntityPose_RefreshWorld(plane, offsets);
            std::memcpy(&in.focus.world, &plane->world, sizeof(in.focus.world));
            const auto* profile = plane->field_538.get();
            in.plane.behind = profile->field_168;
            in.plane.above = profile->field_16C;
            chase.zoom = state.field_CC;
            chase.orbitYawNow = state.field_114;
            chase.orbitPitchNow = state.field_118;
            chase.leanNow = state.field_F8;
            chase.slideNow = state.field_FC;
            chase.liftNow = state.field_100;
            chase.backNow = state.field_104;
            chase.headYawNow = state.field_124;
            chase.headPitchNow = state.field_128;
            cam64::ChaseAttached(chase, in);
        } else {
            state.field_130 = state.field_12C = 0.0f;
            chase.aim = std::bit_cast<cam64::Mat4>(pose.aim);
            chase.planePos = {state.field_D4, state.field_D8, state.field_DC};
            chase.follow = state.field_13C;
            if (plane && !plane->field_911) {
                chase.plane = state.entityPose_D0.address;
                in.plane.speed = callVirtualFloat(plane, 14);
            }
            cam64::ChaseLoose(chase, in, step);
            if (chase.plane) state.field_13C = chase.follow;
        }
        exe::Matrix_OrthonormalizeBasisRows(&chase.aim);                      // before the owner gets it: the shell never holds a newer pose than the owner
        pose.aim = std::bit_cast<::camera_input::MoverPose::Matrix>(chase.aim);
        ::camera_input::publish(self);
    }
}

// 43A290
bool Camera_PickWorldPointOnHorizontalPlane(Camera* self, Vec3* to, float x1, float x2, float x3, Vec3* to2) {
    Vec3 place{};
    if (exe::Camera_UnprojectScreenRay(self, &place, x1, x2, to2)) {
        const float x = place.x;
        const float x4 = to2->x - x;
        to2->x = x4;
        const float y = place.y;
        const float x5 = to2->y - y;
        to2->y = x5;
        const float z = place.z;
        const float x6 = to2->z - z;
        to2->z = x6;
        if (x5 != 0.0f) {
            const float x7 = (x3 - y) / x5;
            if (!(0.0f > x7)) {
                place.x = x + x4 * x7;
                place.y = y + x5 * x7;
                place.z = z + x7 * x6;
                to->x = place.x;
                to->y = place.y;
                to->z = place.z;
                return true;
            }
        }
    }
    return false;
}

// 43AB50
ScopedByteOverride* ScopedByteOverride_F8D394_Construct(ScopedByteOverride* self, s32 flag) {
    self->field_0 = kTable_ScopedByteOverride;
    self->field_4 = g_F8D394->field_10;
    g_F8D394->field_10 = u8(flag);
    return self;
}

// 43AB80
void ScopedByteOverride_F8D394_Destruct(ScopedByteOverride* self) {
    self->field_0 = kTable_ScopedByteOverride;
    g_F8D394->field_10 = self->field_4;
}

// 48CD50
s32 function_48CD50(Object_27* self) {
    u32 local[2]{};
    return exe::function_4887A0(self, local, self, *self->field_4.get());
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneChaseCamera_Reset), "auto_planes", "PlaneChaseCamera_Reset", GAME_MEMBER(PlaneChaseCamera_Reset)},
    {EXE_ROW(fn::planes::BSP_PlaneChaseCamera_CopyStateIfSameTarget), "auto_planes", "PlaneChaseCamera_CopyStateIfSameTarget", GAME_MEMBER(PlaneChaseCamera_CopyStateIfSameTarget)},
    {EXE_ROW(fn::planes::PlaneChaseCamera_AdoptFrom), "auto_planes", "PlaneChaseCamera_AdoptFrom", GAME_MEMBER(PlaneChaseCamera_AdoptFrom)},
    {EXE_ROW(fn::planes::RandomWander_Advance), "auto_planes", "RandomWander_Advance", GAME_MEMBER(RandomWander_Advance)},
    {EXE_ROW(fn::planes::BSP_PlaneCockpitCamera_SetPlane), "auto_planes", "PlaneCockpitCamera_SetPlane", GAME_MEMBER(PlaneCockpitCamera_SetPlane)},
    {EXE_ROW(fn::planes::BSP_CameraMover_BuildFrustumPlanes), "auto_planes", "CameraMover_BuildFrustumPlanes", GAME_MEMBER(CameraMover_BuildFrustumPlanes)},
    {EXE_ROW(fn::planes::PlaneCockpitCamera_Reset), "auto_planes", "PlaneCockpitCamera_Reset", GAME_MEMBER(PlaneCockpitCamera_Reset)},
    {EXE_ROW(fn::planes::PlaneChaseCamera_UpdateChase), "auto_planes", "PlaneChaseCamera_UpdateChase", GAME_MEMBER(PlaneChaseCamera_UpdateChase)},
    {EXE_ROW(fn::planes::Camera_PickWorldPointOnHorizontalPlane), "auto_planes", "Camera_PickWorldPointOnHorizontalPlane", GAME_REGISTERS(Camera_PickWorldPointOnHorizontalPlane)},
    {EXE_ROW(fn::other::BSP_ScopedByteOverride_F8D394_Construct), "auto_planes", "ScopedByteOverride_F8D394_Construct", GAME_MEMBER(ScopedByteOverride_F8D394_Construct)},
    {EXE_ROW(fn::other::BSP_ScopedByteOverride_F8D394_Destruct), "auto_planes", "ScopedByteOverride_F8D394_Destruct", GAME_MEMBER(ScopedByteOverride_F8D394_Destruct)},
    {EXE_ROW(fn::planes::function_48CD50), "auto_planes", "function_48CD50", GAME_MEMBER(function_48CD50)},
};
extern "C" const x32::Fn k3a_0042CD50 = GAME_MEMBER(PlaneChaseCamera_CopyStateIfSameTarget); extern "C" void k3_0042CD50(x32::Cpu& c) { k3a_0042CD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042E030 = GAME_MEMBER(PlaneCockpitCamera_SetPlane); extern "C" void k3_0042E030(x32::Cpu& c) { k3a_0042E030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042E180 = GAME_MEMBER(CameraMover_BuildFrustumPlanes); extern "C" void k3_0042E180(x32::Cpu& c) { k3a_0042E180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043AB50 = GAME_MEMBER(ScopedByteOverride_F8D394_Construct); extern "C" void k3_0043AB50(x32::Cpu& c) { k3a_0043AB50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043AB80 = GAME_MEMBER(ScopedByteOverride_F8D394_Destruct); extern "C" void k3_0043AB80(x32::Cpu& c) { k3a_0043AB80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
