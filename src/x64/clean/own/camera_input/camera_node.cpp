// camera_node.cpp - what the scene's camera sees: projection, view, axes of the picture; aiming it and its settings.
#include "own/camera_input/lens.h"
#include "../shared/owners.h"
#include "camera_node.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
Matrix product(const Matrix& a, const Matrix& b) {                        // first a, then b
    const auto row = [&b](const Matrix::Row& r) -> Matrix::Row {
        return {b.right.v * r.v.x + b.up.v * r.v.y + b.front.v * r.v.z + b.place.v * r.w, b.right.w * r.v.x + b.up.w * r.v.y + b.front.w * r.v.z + b.place.w * r.w};
    };
    return {row(a.right), row(a.up), row(a.front), row(a.place)};
}
constexpr Vec3 kUpwards{0.0f, 1.0f, 0.0f};
enum { kSetLocal = 11, kSetPlace = 12, kSetMatrix = 13 };                 // virtual functions of a node
}  // namespace

const Matrix& CameraNode::projectionMatrix() {
    if (hasToCompute(kProjection)) {
        const auto& view = optics::camera(this);
        callRegisters(::game::exe::fn::cameraInput::perspective, &lens, 0, {view.angle, aspect, view.nearest, view.farthest});
        projection = lens;
    }
    return projection;
}
const Matrix& CameraNode::viewProjectionMatrix() {
    if (hasToCompute(kViewProjection)) viewProjection = product(*call<const Matrix*>(::game::exe::fn::cameraInput::viewOfCamera, this), projectionMatrix());
    return viewProjection;
}
const Matrix& CameraNode::inverseMatrix() {
    if (hasToCompute(kInverse)) callRegisters(::game::exe::fn::cameraInput::inverse, &inverseViewProjection, &viewProjectionMatrix());
    return inverseViewProjection;
}
void CameraNode::computeAxes() {
    if (kept & kAxes) return;
    const Vec3 front = world().front.v;
    up = normalizedAsExe(cross(cross(front, kUpwards), front));
    right = normalizedAsExe(cross(front, up));
    if (lengthAsExe(up) < 0.5f) {
        up = kUpwards;                                                    // it looks straight up or down
        right = {1.0f, 0.0f, 0.0f};
    }
    kept |= kAxes;
}
void CameraNode::rememberWay() {
    const Matrix& m = world();
    direction = m.front.v;
    target = m.place.v + direction;
}
void CameraNode::turnTo(Vec3 from) {
    Matrix view, pose;
    callRegisters(::game::exe::fn::cameraInput::lookAt, &view, &from, {&target, kUpwards.x, kUpwards.y, kUpwards.z});
    callRegisters(::game::exe::fn::cameraInput::inverseOfPose, &pose, &view);
    callVirtual(this, kSetMatrix, {&pose});
}

namespace {
const Matrix* projectionOf(CameraNode* camera) { return &camera->projectionMatrix(); }
const Matrix* viewProjectionOf(CameraNode* camera) { return &camera->viewProjectionMatrix(); }
const Matrix* inverseOf(CameraNode* camera) { return &camera->inverseMatrix(); }
const Vec3* upOf(CameraNode* camera) { camera->computeAxes(); return &camera->up; }
const Vec3* rightOf(CameraNode* camera) { camera->computeAxes(); return &camera->right; }
void setFieldOfView(CameraNode* camera, float angle) { camera->setLens(camera->fieldOfView, optics::camera(camera).angle = angle); }
void setAspect(CameraNode* camera, float aspect) { camera->setLens(camera->aspect, aspect); }
float widthOfView(const CameraNode* camera) { return camera->aspect * optics::camera(camera).angle; }
void setProjection(CameraNode* camera, const Matrix* m) { camera->setProjection(*m); }

// aiming
void lookFromTo(CameraNode* camera, const Vec3* place, const Vec3* target) {
    camera->kept &= ~CameraNode::kChangedWithPlace;
    callVirtual(camera, kSetPlace, {place});
    camera->target = *target;
    const Vec3 way = camera->target - *place;
    const float distance = lengthAsExe(way);                                 // B700E0: 419440
    camera->direction = way * (distance > 0.0f ? 1.0f / distance : 0.0f);     // NaN stays NaN, as in the exe
    camera->turnTo(*place);
}
void lookFromAlong(CameraNode* camera, const Vec3* place, const Vec3* direction) {
    camera->kept &= ~CameraNode::kChangedWithPlace;
    callVirtual(camera, kSetLocal, {place});
    camera->direction = *direction;
    camera->target = camera->direction + *place;
    camera->turnTo(*place);
}
void setLocalPlace(CameraNode* camera, const Vec3* place) {
    camera->kept &= ~CameraNode::kChangedWithPlace;
    call(::game::exe::fn::cameraInput::setLocalPlace, camera, {place});
    camera->rememberWay();
}
void setLocalMatrix(CameraNode* camera, const Matrix* matrix) {
    camera->kept &= ~CameraNode::kChangedWithPlace;
    call(::game::exe::fn::cameraInput::setLocalMatrix, camera, {matrix});
    camera->rememberWay();
}
void rememberWay(CameraNode* camera) { camera->rememberWay(); }

// settings
void* viewportOf(const CameraNode* camera) { return camera->viewport.get(); }
void setViewport(CameraNode* camera, CountedObject* viewport) { camera->viewport.set(viewport); }
void setRenderMode(CameraNode* camera, s32 mode) { camera->renderMode = mode; camera->renderMask = 1u << (mode & 31); }
u32 setClearFlags(CameraNode* camera, u32 flags) { camera->clearFlags = flags; return flags; }
void setClearDepth(CameraNode* camera, float depth) { camera->clearDepth = depth; }
void setClearColour(CameraNode* camera, u32 colour) { camera->clearColour = colour; }
u32* clearColourOf(const CameraNode* camera, u32* to) { *to = camera->clearColour; return to; }
void setClearStencil(CameraNode* camera, u32 stencil) { camera->clearStencil = stencil; }
void* depthScaleOf(const CameraNode* camera) { return optics::camera(camera).depth; }
void setDepthScale(CameraNode* camera, u32 scale) { optics::setDepth(camera, Ref<void>{scale}.get()); }
void clearPicture(CameraNode* camera) {
    constexpr int kClear = 2;
    callVirtual(owners::renderer<Ref<void>>().get(), kClear, {0, 0, camera->clearFlags, &camera->clearColour, camera->clearDepth, camera->clearStencil});
}

x32::Rep rows[] = {
    {0xB6FBB0, "camera_node", "setFieldOfView", GAME_MEMBER(setFieldOfView)},
    {0xB6FBD0, "camera_node", "setAspect", GAME_MEMBER(setAspect)},
    {0xB6FC30, "camera_node", "widthOfView", GAME_MEMBER(widthOfView)},
    {0xB6FCF0, "camera_node", "projectionOf", GAME_MEMBER(projectionOf)},
    {0xB6FD60, "camera_node", "setProjection", GAME_MEMBER(setProjection)},
    {0xB6FDE0, "camera_node", "viewportOf", GAME_MEMBER(viewportOf)},
    {0xB6FDF0, "camera_node", "setRenderMode", GAME_MEMBER(setRenderMode)},
    {0xB6FE10, "camera_node", "setClearFlags", GAME_MEMBER(setClearFlags)},
    {0xB6FE20, "camera_node", "setClearDepth", GAME_MEMBER(setClearDepth)},
    {0xB6FE50, "camera_node", "setClearColour", GAME_MEMBER(setClearColour)},
    {0xB6FE60, "camera_node", "clearColourOf", GAME_MEMBER(clearColourOf)},
    {0xB6FE70, "camera_node", "setClearStencil", GAME_MEMBER(setClearStencil)},
    {0xB6FEB0, "camera_node", "depthScaleOf", GAME_MEMBER(depthScaleOf)},
    {0xB6FEC0, "camera_node", "setDepthScale", GAME_MEMBER(setDepthScale)},
    {0xB700A0, "camera_node", "clearPicture", GAME_MEMBER(clearPicture)},
    {0xB700E0, "camera_node", "lookFromTo", GAME_MEMBER(lookFromTo)},
    {0xB70320, "camera_node", "lookFromAlong", GAME_MEMBER(lookFromAlong)},
    {0xB70490, "camera_node", "viewProjectionOf", GAME_MEMBER(viewProjectionOf)},
    {0xB70510, "camera_node", "inverseOf", GAME_MEMBER(inverseOf)},
    {0xB70660, "camera_node", "rememberWay", GAME_MEMBER(rememberWay)},
    {0xB70EA0, "camera_node", "upOf", GAME_MEMBER(upOf)},
    {0xB70FE0, "camera_node", "rightOf", GAME_MEMBER(rightOf)},
    {0xB713D0, "camera_node", "setLocalPlace", GAME_MEMBER(setLocalPlace)},
    {0xB71430, "camera_node", "setLocalMatrix", GAME_MEMBER(setLocalMatrix)},
    {0xB71990, "camera_node", "setViewport", GAME_MEMBER(setViewport)},
};
extern "C" const x32::Fn k3a_00B6FBB0 = GAME_MEMBER(setFieldOfView); extern "C" void k3_00B6FBB0(x32::Cpu& c) { k3a_00B6FBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FC30 = GAME_MEMBER(widthOfView); extern "C" void k3_00B6FC30(x32::Cpu& c) { k3a_00B6FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FD60 = GAME_MEMBER(setProjection); extern "C" void k3_00B6FD60(x32::Cpu& c) { k3a_00B6FD60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FDE0 = GAME_MEMBER(viewportOf); extern "C" void k3_00B6FDE0(x32::Cpu& c) { k3a_00B6FDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B700A0 = GAME_MEMBER(clearPicture); extern "C" void k3_00B700A0(x32::Cpu& c) { k3a_00B700A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B70510 = GAME_MEMBER(inverseOf); extern "C" void k3_00B70510(x32::Cpu& c) { k3a_00B70510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B70EA0 = GAME_MEMBER(upOf); extern "C" void k3_00B70EA0(x32::Cpu& c) { k3a_00B70EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B70FE0 = GAME_MEMBER(rightOf); extern "C" void k3_00B70FE0(x32::Cpu& c) { k3a_00B70FE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B71990 = GAME_MEMBER(setViewport); extern "C" void k3_00B71990(x32::Cpu& c) { k3a_00B71990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FCF0 = GAME_MEMBER(projectionOf); extern "C" void k3_00B6FCF0(x32::Cpu& c) { k3a_00B6FCF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B70490 = GAME_MEMBER(viewProjectionOf); extern "C" void k3_00B70490(x32::Cpu& c) { k3a_00B70490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FBD0 = GAME_MEMBER(setAspect); extern "C" void k3_00B6FBD0(x32::Cpu& c) { k3a_00B6FBD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FE10 = GAME_MEMBER(setClearFlags); extern "C" void k3_00B6FE10(x32::Cpu& c) { k3a_00B6FE10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FE20 = GAME_MEMBER(setClearDepth); extern "C" void k3_00B6FE20(x32::Cpu& c) { k3a_00B6FE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FE50 = GAME_MEMBER(setClearColour); extern "C" void k3_00B6FE50(x32::Cpu& c) { k3a_00B6FE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FE60 = GAME_MEMBER(clearColourOf); extern "C" void k3_00B6FE60(x32::Cpu& c) { k3a_00B6FE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FE70 = GAME_MEMBER(setClearStencil); extern "C" void k3_00B6FE70(x32::Cpu& c) { k3a_00B6FE70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FEB0 = GAME_MEMBER(depthScaleOf); extern "C" void k3_00B6FEB0(x32::Cpu& c) { k3a_00B6FEB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FEC0 = GAME_MEMBER(setDepthScale); extern "C" void k3_00B6FEC0(x32::Cpu& c) { k3a_00B6FEC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
