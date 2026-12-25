// mov_cam_enter_mode.cpp - the free / follow camera takes up its mode (7A5110): the fixed values are reset, then by mode
// (0 = free, 1 = behind a target, 2 = a vehicle's own camera, 3/4/6 = fixed in the world, 5 = along a path) the camera is put at its
// starting place and aimed. The weather's camera shake is applied last.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"

namespace camera_input_mov_cam_enter_mode {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace rdata = ::game::exe::var::rdata;

struct Node { u8 pad[0x5C]; u8 flags; u8 pad5D[0x93]; u8 world[0x40]; };            // 5C bit 2 = world matrix fresh, F0 world matrix
static_assert(offsetof(Node, flags) == 0x5C && offsetof(Node, world) == 0xF0);
struct VehicleCameras { u8 pad[4]; s32 count; };
struct Vehicle { u8 pad[0xA0]; float cameraHeight; u8 padA4[0x18]; Ref<VehicleCameras> cameras; };
static_assert(offsetof(Vehicle, cameraHeight) == 0xA0 && offsetof(Vehicle, cameras) == 0xBC);
struct Target {                                                                    // an entity the camera can follow
    u8 pad[0xC8]; u8 worldFresh; u8 padC9[3]; u8 world[0x30]; float x, y, z;       // C8 0 = stale, CC world matrix, FC place
    u8 pad108[0x430]; Ref<Vehicle> vehicle;                                        // 538
};
static_assert(offsetof(Target, worldFresh) == 0xC8 && offsetof(Target, world) == 0xCC && offsetof(Target, x) == 0xFC && offsetof(Target, vehicle) == 0x538);
struct Game { u8 pad[0x19FC]; Ref<Node> viewNode; u8 pad1A00[0x7C4]; u32 weather; };   // 19FC, 21C4
static_assert(offsetof(Game, viewNode) == 0x19FC && offsetof(Game, weather) == 0x21C4);
struct ViewCamera { u8 pad[0x5C]; float zoom; };
struct View { u8 pad[0x98]; Ref<ViewCamera> camera; };
struct Sub { u32 table; };
struct Hud { u8 pad[0x54]; float f54; u8 pad58[0xC]; u8 vehicleList[0xC]; u8 modeInfo[1]; };   // 54, 64, 70
static_assert(offsetof(Hud, vehicleList) == 0x64 && offsetof(Hud, modeInfo) == 0x70);
struct MovCam {
    u8 pad00[0x74]; u8 view[0x40];                                                 // 74 matrix of the view
    u8 pad[0xFC - 0x40]; Sub sub;                                                  // 170 member object with a table
    u8 pad174[0x1BC - 0x174]; u32 camera;                                          // 1BC the game camera (fov, near plane)
    u8 pad1C0[0x384 - 0x1C0]; s32 mode; s32 index;                                 // 384, 388
    Ref<Target> target; Ref<Target> target2;                                       // 38C, 390
    float x, y, z;                                                                 // 394 the place
    float aimX, aimY, aimZ;                                                        // 3A0
    float f3AC, f3B0, f3B4;
    u8 pad3B8[0x3C4 - 0x3B8]; float angleA, angleB;                                // 3C4, 3C8
    u8 pad3CC[8]; float f3D4, f3D8;
    u8 pad3DC[8]; u32 follow; float f3E8;                                          // 3E4 the entity being followed
    u8 pad3EC[4]; u8 pointRef[0x1C];                                               // 3F0 camera reference object
    float f40C; u8 pad410[8]; float f418, f41C; u8 local[0x40];                    // 40C, 418, 41C, 420 a matrix
    float f460; u32 path; float pathTime; u8 pad46C[8]; u32 pathMode;              // 460, 464, 468, 474
    u8 pad478[0x10]; float f488, f48C; u8 f490; u8 pad491[0x23]; u8 f4B4;          // 488, 48C, 490, 4B4
    u8 pad4B5[0x1B]; u32 hud;                                                      // 4D0
};
static_assert(offsetof(MovCam, view) == 0x74 && offsetof(MovCam, sub) == 0x170 && offsetof(MovCam, camera) == 0x1BC);
static_assert(offsetof(MovCam, mode) == 0x384 && offsetof(MovCam, target) == 0x38C && offsetof(MovCam, x) == 0x394 && offsetof(MovCam, aimX) == 0x3A0);
static_assert(offsetof(MovCam, f3AC) == 0x3AC && offsetof(MovCam, angleA) == 0x3C4 && offsetof(MovCam, f3D4) == 0x3D4 && offsetof(MovCam, follow) == 0x3E4);
static_assert(offsetof(MovCam, pointRef) == 0x3F0 && offsetof(MovCam, f40C) == 0x40C && offsetof(MovCam, f418) == 0x418 && offsetof(MovCam, local) == 0x420);
static_assert(offsetof(MovCam, f460) == 0x460 && offsetof(MovCam, path) == 0x464 && offsetof(MovCam, pathMode) == 0x474);
static_assert(offsetof(MovCam, f488) == 0x488 && offsetof(MovCam, f490) == 0x490 && offsetof(MovCam, f4B4) == 0x4B4 && offsetof(MovCam, hud) == 0x4D0);

constexpr u32 kFrameBytes = 420;                             // 3 EH words, sub esp 188, ebx ebp esi edi
constexpr s32 kSpare = -392;                                 // a vector the exe builds in its frame (and hands to helpers)
constexpr s32 kPlace = -304, kDir = -380, kPoint = -368, kPoseOut = -292;
constexpr s32 kHeightCopy = -396, kScratch = -400, kLength = -404;      // single floats the exe keeps in its frame
constexpr s32 kRotY = -268, kRotX = -76, kRotMid = -204, kRotLow = -140, kScaled = -280;   // 4x4 matrices / vectors it builds
constexpr s32 kTemp = -432, kString = -428;                              // a 3 word value / an 8 byte string passed by value
float f(double v) { return static_cast<float>(v); }
float quiet(float v) { return x87Copy(v); }

// 7A5110
u32 enterMode(MovCam* self, u32 seedFlag) {
    Cpu& c = cpu();
    const u32 entry = c.esp;
    ExeFrame frame(kFrameBytes);
    const bool seed = (seedFlag & 255) != 0;
    const u32 me = addressOf(self);
    const auto word = [&](s32 offset) -> float& { return frameWord<float>(entry, offset); };
    const auto at = [&](s32 offset) { return entry + static_cast<u32>(offset); };


    self->f4B4 = 0;
    self->f3AC = 0.0f; self->f3B0 = 0.0f; self->f3B4 = 0.0f;
    self->f3D4 = 0.0f; self->f3D8 = 0.0f;
    self->f460 = global<float>(rdata::rdata_D7A24C);
    if (self->camera != 0) {
        call(fn::camera::setValue1C4, self->camera, {quiet(global<float>(::game::exe::var::settings::debugCameraValue))});
        call(fn::camera::setValue1D4, self->camera, {quiet(global<float>(rdata::rdata_CE3958))});
    }

    // the followed entity is dropped unless it is one of the targets and the camera is free or on a path
    const u32 followed = self->follow;
    const bool kept = (self->target2.address == followed || self->target.address == followed) && self->mode != 0 && self->mode != 5;
    if (!kept) self->follow = 0;

    const auto refreshed = [&](Target* target) {
        if (target->worldFresh == 0) call(fn::entity::refreshWorld, target);
    };
    // the view node's world matrix goes into the camera, then the mover seeds the camera from it
    const auto seedFromView = [&] {
        Node* node = x32::gp<Game>(owners::game<u32>())->viewNode.get();
        if ((node->flags & 2) == 0) call(fn::node::refreshWorld, node);
        call(fn::other::BSP_Matrix_Copy4x4X87, me + offsetof(MovCam, view), {addressOf(node) + offsetof(Node, world)});
        call(fn::other::BSP_MovCam_SeedFromMover, me);
    };
    // 59B3: the common end of every mode
    const auto tail = [&]() -> u32 {
        callVirtual(&self->sub, 3);
        return call(fn::camera::BSP_WeatherConfig_ApplyCameraShake, x32::gp<Game>(owners::game<u32>())->weather, {me});
    };
    // 59A5
    const auto resetAndApply = [&]() -> u32 {
        call(fn::other::BSP_MovCam_ResetMotion, me);
        call(fn::other::BSP_MovCam_ApplyPositionAndAngles, me);
        return tail();
    };

    switch (self->mode) {
    case 0:
        seedFromView();
        return tail();
    case 1: {                                                   // behind a target
        Target* target = self->target.get();
        if (!target) { self->mode = 0; return 0; }
        Vehicle* vehicle = target->vehicle.get();
        word(kHeightCopy) = f(double(vehicle->cameraHeight) * global<double>(rdata::rdata_CE4D78));
        seedFromView();
        target = self->target.get();
        refreshed(target);
        word(kSpare) = f(double(target->x) - self->x);
        word(kSpare + 4) = f(double(target->y) - self->y);
        word(kSpare + 8) = f(double(target->z) - self->z);
        const float distance = callFloat(fn::math::length, at(kSpare));
        word(kLength) = distance;
        if (!seed) return tail();
        target = self->target.get();
        refreshed(target);
        word(kDir) = f(double(target->x) - self->x);
        word(kDir + 4) = f(double(target->y) - self->y);
        word(kDir + 8) = f(double(target->z) - self->z);
        // the camera is pulled in by the fraction (1 - closeness / distance) of that direction
        const float pull = f(1.0 - double(word(kDir)) * global<double>(rdata::rdata_D7A348) / word(kLength));
        word(kLength) = pull;
        word(kSpare) = f(double(word(kDir)) * pull);
        word(kSpare + 4) = f(double(word(kDir + 4)) * pull);
        word(kSpare + 8) = f(double(pull) * word(kDir + 8));
        self->x = f(double(word(kSpare)) + self->x);
        self->y = f(double(self->y) + word(kSpare + 4));
        self->z = f(double(word(kSpare + 8)) + self->z);
        const float* look = callVirtual<float*>(self->target.get(), 13, {at(kSpare)});
        self->aimX = quiet(look[0]);
        self->aimY = quiet(look[1]);
        self->aimZ = quiet(look[2]);
        call(fn::ai::BSP_CameraPosition_AimAtTargetOffset, me, {self->target.address, quiet(global<float>(rdata::rdata_D7A260))});
        self->follow = self->target.address;
        self->f3E8 = 0.0f;
        call(fn::other::BSP_MovCam_WrapAndClampAngles, me);
        call(fn::other::BSP_MovCam_ApplyPositionAndAngles, me);
        call(fn::other::BSP_MovCam_ResetMotion, me);
        return tail();
    }
    case 2: {                                                   // the vehicle's own camera
        Target* target = self->target.get();
        if (!target) { self->mode = 0; return 0; }
        if (self->follow == self->target.address) self->follow = 0;
        call(fn::camera::BSP_MovCam_SeedAnglesFromVehicleCamera, me, {self->target.address});
        const VehicleCameras* known = target->vehicle->cameras.get();
        if (self->index < 0 || (self->index > 0 && self->index >= (known ? known->count : 0))) {      // memreview: MovCam_HandMode_Deck with a name or a number the class has not
            x32::glog("camera: this unit has no camera %d, it takes the first one", self->index + 1);
            self->index = 0;
        }
        const u32 place = call(fn::camera_and_input::fn_7A0AC0, self->hud + offsetof(Hud, vehicleList), {me + offsetof(MovCam, target)});
        x32::m32(place) = static_cast<u32>(self->index);
        target = self->target.get();
        Vehicle* vehicle = target->vehicle.get();
        VehicleCameras* cameras = vehicle->cameras.get();
        const u32 localMatrix = me + offsetof(MovCam, local);
        if (cameras && cameras->count > self->index) {
            const u32 slot = call(fn::camera::BSP_VehicleCameraArray_At, vehicle->cameras, {self->index});
            const u32 offset = callRegisters(fn::app::BSP_Transform_InitTranslation_0047e540, at(kPoint), slot + 56);
            call(fn::other::BSP_Matrix_Copy4x4X87, localMatrix, {offset});
            vehicle = self->target.get()->vehicle.get();
            const u32 named = call(fn::camera::BSP_VehicleCameraArray_At, vehicle->cameras, {self->index});
            const u32 text = at(kString);                     // a string handed to the hud by value (2 words)
            { ExeFrame hold(8); call(fn::other::BSP_NativeString_CopyConstruct, text, {named}); }
            call(fn::hud::BSP_MovCam_ShowModeText, self->hud, {frameWord<u32>(entry, kString), frameWord<u32>(entry, kString + 4)});
        } else {
            // no such camera: the starting matrix is the identity lifted by the vehicle's camera height
            const float height = vehicle->cameraHeight;
            const float one = global<float>(rdata::rdata_D7A24C);
            float* m = &word(kPoint);
            for (int i = 0; i < 16; ++i) m[i] = 0.0f;
            m[0] = one; m[5] = one; m[10] = one; m[15] = one;
            m[14] = height;
            call(fn::other::BSP_Matrix_Copy4x4X87, localMatrix, {at(kPoint)});
        }
        const u32 info = call(fn::camera_and_input::fn_7A4E10, self->hud + offsetof(Hud, modeInfo), {me + offsetof(MovCam, target), self->index});
        const float* angles = call<const float*>(fn::camera_and_input::fn_418170, info, {self->index});
        self->angleA = quiet(angles[0]);
        self->angleB = quiet(angles[1]);
        target = self->target.get();
        refreshed(target);
        // the camera matrix = target world * vehicle camera matrix * local * rotations by the two angles
        const u32 rotY = call(fn::other::BSP_Matrix_SetRotationYNegated, at(kRotY), {quiet(self->angleB)});
        const u32 rotX = call(fn::other::BSP_Matrix_SetRotationXNegated, at(kRotX), {quiet(self->angleA)});
        const u32 m1 = call(fn::ship::multiplied, rotX, {at(kRotMid), rotY});
        const u32 m2 = call(fn::ship::multiplied, m1, {at(kRotLow), localMatrix});
        const u32 m3 = call(fn::ship::multiplied, m2, {at(kPoint), addressOf(target) + offsetof(Target, world)});
        call(fn::other::BSP_Matrix_Copy4x4X87, me + offsetof(MovCam, view), {m3});
        self->f490 = 1;
        if (self->camera != 0) call(fn::camera::setValue1D4, self->camera, {quiet(global<float>(rdata::rdata_D7A2F0))});
        return tail();
    }
    case 5:                                                     // along a path
        if (self->pathMode != 0) {
            call(fn::camera::BSP_CameraPosition_UpdatePath, me);
        } else {
            call(fn::camera::BSP_CameraPath_SampleWorld_007b04c0, self->path, {quiet(self->pathTime), me + offsetof(MovCam, x), at(kPoseOut), 0});
            { ExeFrame hold(12); call(fn::other::BSP_Vector3f_AddTo, me + offsetof(MovCam, x), {at(kTemp), at(kPoseOut)}); }
            call(fn::camera::BSP_CameraPosition_AimAtPoint, me, {frameWord<u32>(entry, kTemp), frameWord<u32>(entry, kString), frameWord<u32>(entry, kString + 4)});
        }
        return resetAndApply();
    case 3: case 4: case 6: {
        seedFromView();
        const s32 mode = self->mode;
        if (mode == 3) {                                        // fixed: the last view angles and the zoom are kept
            self->follow = 0;
            self->f418 = quiet(self->angleA);
            self->f41C = quiet(self->angleB);
            Target* target = self->target.get();
            self->f418 = global<float>(rdata::rdata_CE3CCC);
            if (target) { word(kSpare) = 0.0f; word(kSpare + 4) = 0.0f; word(kSpare + 8) = 0.0f; }
            const u32 offset = target ? at(kSpare) : me + offsetof(MovCam, view) + 48;
            const u32 point = call(fn::camera::BSP_CameraRef_ConstructPoint, at(kPoint), {self->target.address, offset});
            call(fn::camera::BSP_CameraRef_Assign, me + offsetof(MovCam, pointRef), {point});
            call(fn::observer::end, at(kPoint));
            View* view = x32::gp<View>(owners::view<u32>());
            self->f40C = f(double(view->camera.get()->zoom) + self->f40C);
        } else if (mode == 6) {                                 // behind the target at an offset along its world matrix
            const u32 world = call(fn::other::BSP_EntityPose_GetWorldMatrix, self->target.address);
            Hud* hud = x32::gp<Hud>(self->hud);
            const u32 a = call(fn::other::BSP_Vector3f_ScaleTo, world + 32, {at(kPlace), quiet(self->f488)});
            const u32 b = call(fn::other::BSP_Vector3f_ScaleTo, a, {at(kScaled), quiet(hud->f54)});
            const u32 d = call(fn::other::BSP_Vector3f_DivideScalarTo, b, {at(kSpare), quiet(self->f460)});
            const u32 pos = call(fn::entity::worldPosition, self->target.address);
            call(fn::other::BSP_Vector3f_AddTo, pos, {at(kDir), d});
            const float* other = x32::gp<float>(call(fn::entity::worldPosition, self->target2.address));
            word(kLength) = f(double(word(kDir)) - other[0]);
            word(kHeightCopy) = f(double(word(kDir + 4)) - other[1]);
            word(kScratch) = f(double(word(kDir + 8)) - other[2]);
            word(kSpare) = quiet(word(kLength));
            word(kSpare + 4) = quiet(word(kHeightCopy));
            word(kSpare + 8) = quiet(word(kScratch));
            const float* unit = x32::gp<float>(callRegisters(fn::other::BSP_Vector3f_Normalize, at(kPlace), at(kSpare)));
            word(kScratch) = quiet(self->f488);
            const float lead = word(kScratch);
            word(kScratch) = f(double(unit[0]) * lead);
            word(kLength) = f(double(unit[1]) * lead);
            word(kHeightCopy) = f(double(lead) * unit[2]);
            word(kScratch) = f(double(word(kScratch)) + word(kDir));
            word(kLength) = f(double(word(kDir + 4)) + word(kLength));
            word(kHeightCopy) = f(double(word(kDir + 8)) + word(kHeightCopy));
            word(kSpare) = quiet(word(kScratch));
            word(kSpare + 4) = quiet(word(kLength));
            word(kSpare + 8) = quiet(word(kHeightCopy));
            const u32 point = call(fn::camera::BSP_CameraRef_ConstructPoint, at(kPoint), {0, at(kSpare)});
            call(fn::camera::BSP_CameraRef_Assign, me + offsetof(MovCam, pointRef), {point});
            call(fn::observer::end, at(kPoint));
            self->f40C = f(double(self->f48C) + self->f40C);
        }
        if (!seed) return tail();
        const float* here = x32::gp<float>(call(fn::camera::BSP_CameraRef_Resolve, me + offsetof(MovCam, pointRef), {at(kPlace), 1}));
        self->x = quiet(here[0]);
        self->y = quiet(here[1]);
        self->z = quiet(here[2]);
        if (!self->target.get()) return resetAndApply();        // memreview: MovCam_RefPos(nil, place): there it stands and looks where it looked
        const float* look = callVirtual<float*>(self->target.get(), 13, {at(kPlace)});
        self->aimX = quiet(look[0]);
        self->aimY = quiet(look[1]);
        self->aimZ = quiet(look[2]);
        if (self->mode == 3) {
            self->angleA = quiet(self->f418);
            self->angleB = quiet(self->f41C);
        } else {
            u32 aimed = self->target2.address;
            if (aimed == 0) aimed = self->target.address;
            call(fn::ai::BSP_CameraPosition_AimAtTargetOffset, me, {aimed, quiet(global<float>(rdata::rdata_D7A260))});
            self->follow = aimed;
            self->f418 = quiet(self->angleA);
            self->f41C = quiet(self->angleB);
        }
        return resetAndApply();
    }
    default:
        return tail();
    }
}

x32::Rep rows[] = {
    {0x7A5110, "camera_input_mov_cam_enter_mode", "enterMode", GAME_MEMBER(enterMode)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_007A5110 = GAME_MEMBER(enterMode); extern "C" void k3_007A5110(x32::Cpu& c) { k3a_007A5110(c); }   // K3 direct target
}  // namespace
}  // namespace camera_input_mov_cam_enter_mode
