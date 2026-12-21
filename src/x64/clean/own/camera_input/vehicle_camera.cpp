// vehicle_camera.cpp - the camera that rides on a vehicle: how far it may turn, and the rows of its settings table.
#include "own/shared/game.h"
#include "view_bridge.h"
#include "binoculars.h"
#include "own/native64/marshal_vehicle_camera_row.h"
#include "own/native64/marshal_camera_zoom.h"
#include "own/native64/marshal_camera_mover.h"
#include "own/native64/marshal_vehicle_camera_limits.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

using namespace game::native64;
template<class T> Owners<T>& views() {
    static Owners<T> owners;
    return owners;
}
template<class T, class Marshal, class Shell> T& view(const Shell* shell) {
    return *views<T>().adopt(shellAddress(shell), [shell](T& value) {
        Check check;
        if (!Marshal::importFrom(*shell, value, check)) ownerStop(check.why, shell);
    });
}
// Base movers stop before the angle fields. Only derived cameras have a mode.
struct ModeMarshal : CameraZoomMarshal {
    static bool covers(const MoverPose& pose) { return pose.hasMode; }
    static bool importFrom(const ModeShell& from, MoverPose& to, Check& check) {
        to.hasMode = true;
        return CameraZoomMarshal::importFrom(from, to, check);
    }
    static void exportTo(const MoverPose& from, ModeShell& to) {
        if (from.hasMode) CameraZoomMarshal::exportTo(from, to);
    }
};
const bool moverTwin = registerTwin<MoverShell, MoverPose, CameraMoverMarshal, views<MoverPose>>();
const bool modeTwin = registerTwin<ModeShell, MoverPose, ModeMarshal, views<MoverPose>>();
}

MoverPose& mover(void* camera) {
    return view<MoverPose, CameraMoverMarshal>(static_cast<MoverShell*>(camera));
}
MoverPose& mode(void* camera) {
    auto& pose = mover(camera);
    if (!pose.hasMode) {
        const auto& shell = *static_cast<ModeShell*>(camera);
        pose.slide = shell.slide;
        pose.distance = shell.distance;
        pose.offset = shell.offset;
        pose.hasMode = true;
    }
    return pose;
}
void setBinoculars(unsigned camera, bool on) {
    mode(reinterpret_cast<void*>(static_cast<uintptr_t>(camera))).setRaised(on);
}
void endMover(void* camera) {
    views<MoverPose>().drop(shellAddress(camera));
}
void beginMover(void* camera) {
    endMover(camera);
    mover(camera);
}
void publish(void* camera) {
    auto& pose = mover(camera);
    if (pose.hasMode) CameraZoomMarshal::exportTo(pose, *static_cast<ModeShell*>(camera));
    else CameraMoverMarshal::exportTo(pose, *static_cast<MoverShell*>(camera));
}
void lend(void* camera) {
    if (views<MoverPose>().of(shellAddress(camera))) publish(camera);
}
void takeBack(void* camera) {
    auto* pose = views<MoverPose>().of(shellAddress(camera));
    Check check;
    if (!pose) return;
    if (pose->hasMode) CameraZoomMarshal::importFrom(*static_cast<const ModeShell*>(camera), *pose, check);
    else CameraMoverMarshal::importFrom(*static_cast<const MoverShell*>(camera), *pose, check);
}
void takeMatrix(void* camera) {
    mover(camera).aim = static_cast<MoverShell*>(camera)->aim;
}

namespace {
LimitShell* initLimits(LimitShell* shell) {
    const auto address = shellAddress(shell);
    auto& owners = views<VehicleCameraLimits>();
    VehicleCameraLimitsMarshal::exportTo(*owners.make(address), *shell);
    owners.drop(address);
    return shell;
}

struct Text { u32 size; Ref<char> letters; };                             // the game's own text: length, then the letters
struct CameraRow {
    Text name;
    std::array<u32, 16> settings;
    VehicleCameraLimits limits;
    u8 flag;
};
static_assert(offsetof(CameraRow, settings) == 0x8 && offsetof(CameraRow, limits) == 0x48 && offsetof(CameraRow, flag) == 0x58);

const bool limitTwin = registerTwin<LimitShell, VehicleCameraLimits, VehicleCameraLimitsMarshal, views<VehicleCameraLimits>>();
const bool rowTwin = registerTwin<CameraRow, VehicleCameraRow, VehicleCameraRowMarshal, views<VehicleCameraRow>>();

// 5CD070
// copies a row of the vehicle camera table: the name through the game's text (sized, then its letters), the rest as it is
CameraRow* copyRow(CameraRow* self, const CameraRow* from) {
    self->name = {0, {0}};
    if (self != from) {
        call(::game::exe::fn::other::BSP_NativeString_Resize, self, {from->name.size, 1});
        if (from->name.size != 0) call(::game::exe::fn::other::memcpy, 0, {self->name.letters, from->name.letters, self->name.size});
    }
    const auto& row = view<VehicleCameraRow, VehicleCameraRowMarshal>(from);
    VehicleCameraRowMarshal::exportTo(row, *self);
    views<VehicleCameraRow>().drop(shellAddress(from));
    return self;
}

x32::Rep rows[] = {
    {0x78E230, "camera_vehicle", "initLimits", GAME_MEMBER(initLimits)},
    {0x5CD070, "camera_vehicle", "copyRow", GAME_MEMBER(copyRow)},
};
extern "C" const x32::Fn k3a_0078E230 = GAME_MEMBER(initLimits); extern "C" void k3_0078E230(x32::Cpu& c) { k3a_0078E230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CD070 = GAME_MEMBER(copyRow); extern "C" void k3_005CD070(x32::Cpu& c) { k3a_005CD070(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
