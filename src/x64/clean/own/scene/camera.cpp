// camera.cpp - making, turning and asking the camera; the six planes around what it sees.
#include "../shared/owners.h"
#include "camera.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "../shared/exe_frame.h"
#include "../shared/geometry.h"

#include "own/native64/marshal_camera_lens.h"
#include "own/native64/marshal_lens_fog.h"

namespace optics {
using namespace game::native64;
struct Link { std::uint32_t address; };
struct CameraLensShell {
    unsigned char node[376];
    float draw;
    unsigned char viewport[8];
    Link fog;
    unsigned char pose[60];
    float angle;
    unsigned char aspect[12];
    float nearest, farthest;
    unsigned char matrices[608];
    Link depth;
};
struct LensFogShell {
    unsigned char colours[104];
    float density, start, end, height, verticalDensity, bottom, top, falloff, low, high, blend;
};
template<class T> game::Owners<T>& ownersOf() {
    static game::Owners<T> owners;
    return owners;
}
template<class T, class Shell, class Marshal> T& adopt(const void* shell) {
    return *ownersOf<T>().adopt(shellAddress(shell), [shell](T& state) {
        Check check;
        if (!Marshal::importFrom(*static_cast<const Shell*>(shell), state, check))
            game::ownerStop(check.why, shell);
    });
}
CameraLens& camera(const void* shell) { return adopt<CameraLens, CameraLensShell, CameraLensMarshal>(shell); }
CameraLens& atAddress(unsigned address) { return camera(x32::gp(address)); }
LensFog& fog(const void* shell) { return adopt<LensFog, LensFogShell, LensFogMarshal>(shell); }
unsigned fogAddress(const void* shell) { return shellAddress(camera(shell).fog); }
unsigned depthAddress(const void* shell) { return shellAddress(camera(shell).depth); }
void beginFog(void* shell) {
    auto* state = ownersOf<LensFog>().make(shellAddress(shell));
    LensFogMarshal::exportTo(*state, *static_cast<LensFogShell*>(shell));
}
void endFog(void* shell) { ownersOf<LensFog>().drop(shellAddress(shell)); }
void setDepth(void* shell, void* depth) {
    camera(shell).depth = depth;
    static_cast<CameraLensShell*>(shell)->depth.address = shellAddress(depth);
}
const bool lensTwin = registerTwin<CameraLensShell, CameraLens, CameraLensMarshal, ownersOf<CameraLens>>();
const bool fogTwin = registerTwin<LensFogShell, LensFog, LensFogMarshal, ownersOf<LensFog>>();
}

namespace game {
namespace {
using namespace scene;

// ---- planes
s32 planeCount(PlaneSet* self) { return self->count; }
PlaneSet::Entry* planeAt(PlaneSet* self, s32 i) { return &self->entries[i]; }
PlaneSet* clearPlanes(PlaneSet* self) {
    for (PlaneSet::Entry& e : self->entries) e = {{{0, 1, 0}, 0}, 1};
    return self;
}
Plane planeFrom(const Matrix& m, int column, float sign, float ofDepth) { // what lies on the right side of it stays inside the picture on this side
    const auto side = [=](const Matrix::Row& r) { return sign * (&r.v.x)[column] + ofDepth * r.w; };
    const Plane p{{side(m.right), side(m.up), side(m.front)}, -side(m.place)};
    const float l = length(p.normal), scale = l > 0.0f ? 1.0f / l : 0.0f;
    return {p.normal * scale, p.distance * scale};
}
void setPlanes(PlaneSet& planes, const Matrix& toPicture) {
    constexpr int kX = 0, kY = 1, kZ = 2;
    constexpr u32 kGroup = 7;
    planes.entries[0] = {planeFrom(toPicture, kX, 1, 1), kGroup};
    planes.entries[1] = {planeFrom(toPicture, kX, -1, 1), kGroup};
    planes.entries[2] = {planeFrom(toPicture, kY, -1, 1), kGroup};
    planes.entries[3] = {planeFrom(toPicture, kY, 1, 1), kGroup};
    planes.entries[4] = {planeFrom(toPicture, kZ, 1, 0), kGroup};
    planes.entries[5] = {planeFrom(toPicture, kZ, -1, 1), kGroup};
}
PlaneSet* constructPlanes(PlaneSet* self) {
    clearPlanes(self);
    self->count = 6;
    setPlanes(*self, kNoChange);
    return self;
}
PlaneSet* planesOf(Camera* self) {
    if (!(self->known & kPlanesKnown)) {
        self->known |= kPlanesKnown;
        setPlanes(self->planes, *call<const Matrix*>(::game::exe::fn::planes::viewOfCamera, self));
    }
    return &self->planes;
}
PlaneSet::Entry* planeOfCamera(Camera* self, s32 i) { return &self->planes.entries[i]; }
s32 planeCountOfCamera(Camera* self) { return self->planes.count; }
u32 seesBox(Camera* self, const Box* box) { return call(::game::exe::fn::scene::boxInPlanes, planesOf(self), {box}); }   // 0x555 = maybe, 0xAAA = surely not

// ---- place. Every move makes the sums that follow from it unknown
// (with eye = target the game fills its matrix with NaN, here it is 0)
void turnTo(Camera* self, const Vec3* eye, const Vec3* target, Vec3 up) {
    self->known &= ~kAfterPlace;
    callVirtual(self, kSetWorldPosition, {eye});
    self->target = *target;
    const Vec3 way = self->target - *eye;
    const float l = lengthAsExe(way);                                         // 419440 in the exe
    self->direction = way * (l > 0.0f ? 1.0f / l : 0.0f);
    const Matrix place = inverseOf(viewFrom(*eye, self->target, up));
    callVirtual(self, kSetWorldPlace, {&place});
}
void lookAt(Camera* self, const Vec3* eye, const Vec3* target) { turnTo(self, eye, target, {0, 1, 0}); }
void lookAtTurned(Camera* self, const Vec3* eye, const Vec3* target, const Vec3* up) { turnTo(self, eye, target, *up); }
template <u32 OF_NODE> void move(Camera* self, const void* to) {
    self->known &= ~kAfterPlace;
    call(OF_NODE, self, {to});
    call(::game::exe::fn::scene::cameraMoved, self);
}
void setView(Camera* self, const Matrix* view) {
    self->known &= ~kAfterPlace;
    const Matrix place = inverseOf(*view);
    callVirtual(self, kSetWorldPlace, {&place});
    call(::game::exe::fn::scene::cameraMoved, self);
}
void animateCamera(Camera* self, s32 movement, float time, u32 children) {
    const u32 entry = cpu().esp;
    ExeFrame frame(8);
    if (self->animator) {
        constexpr int kNumberAt = 7;                                      // of the animator's table
        call(::game::exe::fn::scene::applyAnimation, self, {movement, time, children});
        float& zoom = frameWord<float>(entry, 12); // B70E1A reuses the children argument as the result slot
        if (callVirtual<bool>(self->animator.get(), kNumberAt, {&zoom, movement, kZoomFactor, time})) {
            self->known &= ~kAfterProjection;
            self->angle = optics::camera(self).angle = 2.0f * std::atan(1.0f / zoom);
        }
    }
    if (SceneNode* target = self->follows.get()) {
        placeInWorld(target);
        placeInWorld(self);
        lookAt(self, &self->worldPlace.place.v, &target->worldPlace.place.v);
    }
}

// ---- what it draws, and how
void setFarthest(Camera* self, float to) { self->known &= ~kAfterProjection; self->farthest = optics::camera(self).farthest = to; }
float angleAcross(Camera* self) { return self->ratio * optics::camera(self).angle; }
void setProjection(Camera* self, const Matrix* to) {
    self->givenProjection = self->projection = *to;
    self->known = (self->known & ~kAfterGivenProjection) | kProjectionKnown;
}
Vec3* directionOfCamera(Camera* self) { return &self->direction; }
u32 viewportOf(Camera* self) { return self->viewport.address; }
void setKind(Camera* self, u32 kind) { self->kind = kind; self->kindBit = 1u << (kind & 31); }
void setClearWhat(Camera* self, u32 to) { self->clearWhat = to; }
void setClearDepth(Camera* self, float to) { self->clearDepth = to; }
void clearColourOf(Camera* self, u32* to) { *to = self->clearColour; }
void setClearStencil(Camera* self, u32 to) { self->clearStencil = to; }
u32 depthScaleOf(Camera* self) { return native64::shellAddress(optics::camera(self).depth); }
void setDepthScale(Camera* self, float* to) { optics::setDepth(self, to); }
void setFog(Camera* self, CountedObject* to) { if (optics::camera(self).fog != to) { self->fog.set(to); optics::camera(self).fog = to; } }
void setViewport(Camera* self, CountedObject* to) { if (self->viewport.get() != to) self->viewport.set(to); }
void drawBelowCamera(Camera* self, u32 context, float detail, float visibility, u32 inside) { call(::game::exe::fn::scene::drawChildren, self, {context, detail, visibility, inside}); }

enum RendererFunction { kClear = 2, kScreen = 12, kSetCamera = 40, kUseViewport = 41 };

void clearScreen(Camera* self) { callVirtual(x32::gp<void>(owners::renderer<u32>()), kClear, {0, 0, self->clearWhat, &self->clearColour, self->clearDepth, self->clearStencil}); }
void beginPicture(Camera* self) {
    if (!self->clearsScreen) return;
    callVirtual(x32::gp<void>(owners::renderer<u32>()), kSetCamera, {self});
    callVirtual(x32::gp<void>(owners::renderer<u32>()), kUseViewport, {self->viewport});
    clearScreen(self);
}

// ---- making and ending
Camera* constructCamera(Camera* self, const String* name) {
    call(::game::exe::fn::node::construct, self, {name});
    self->table = ::game::exe::var::scene::tableOfCamera;
    auto* viewport = call<CountedObject*>(::game::exe::fn::crt::newMemory, 0, {0x34});
    if (viewport) viewport = call<CountedObject*>(::game::exe::fn::render::startViewport, viewport);
    setRef(self->viewport, viewport);
    self->fog.address = 0;
    self->unused1B8 = {0, 0, 0};
    constructPlanes(&self->planes);
    self->follows.address = 0;
    self->depthScale.address = 0;
    struct Screen { u8 a[0xC]; s32 width, height; };                      // the viewport takes all of it
    s32 corner[2]{0, 0};
    call(::game::exe::fn::scene::viewportSetOrigin, viewport, {corner});
    const s32 height = callVirtual<const Screen*>(x32::gp<void>(owners::renderer<u32>()), kScreen)->height, width = callVirtual<const Screen*>(x32::gp<void>(owners::renderer<u32>()), kScreen)->width;   // B71B46, B71B4D: asked twice
    s32 size[2]{width, height};
    call(::game::exe::fn::render::viewportSize, viewport, {size});
    call(::game::exe::fn::scene::viewportSetNearest, viewport, {0.0f});
    call(::game::exe::fn::scene::viewportSetFarthest, viewport, {1.0f});
    const Vec3 eye{0, 100, 0}, target{0, 100, 100};
    lookAt(self, &eye, &target);
    const auto& lens = *optics::ownersOf<optics::CameraLens>().make(native64::shellAddress(self));
    self->angle = lens.angle;                                            // 40 degrees
    self->ratio = 4.0f / 3.0f;
    self->unused1CC[0] = self->unused1CC[1] = 0.0f;
    self->nearest = lens.nearest;
    self->farthest = lens.farthest;
    self->unused178 = optics::initialDraw;
    self->known = 1;
    setKind(self, 0);
    self->clearWhat = self->clearColour = self->clearStencil = 0;
    self->clearsScreen = 1;
    self->clearDepth = 1.0f;
    self->unused1DC = 512.0f;
    const float rest[6]{0, 1, 0, 1, 0, 0};
    std::memcpy(self->unused440, rest, sizeof(rest));
    self->h[0] = 1;
    return self;
}
void destroyCamera(Camera* self) {
    self->table = ::game::exe::var::scene::tableOfCamera;
    const auto letGo = [](auto& place) { if (place) place.set(nullptr); };
    letGo(self->viewport);
    letGo(self->fog);
    letGo(self->follows);
    optics::ownersOf<optics::CameraLens>().drop(native64::shellAddress(self));
    call(::game::exe::fn::render::endNode, self);
}

#define ROW(VA, F) {VA, "scene_camera", #F, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xB65080, planeCount) ROW(0xB656F0, planeAt) ROW(0xB652D0, clearPlanes) ROW(0xB659D0, constructPlanes) ROW(0xB70710, planesOf)
    ROW(0xB6FDC0, planeOfCamera) ROW(0xB6FDD0, planeCountOfCamera) ROW(0xB71590, seesBox)
    ROW(0xB700E0, lookAt) ROW(0xB70200, lookAtTurned) ROW(0xB713D0, move<::game::exe::fn::cameraInput::setLocalPlace>) ROW(0xB71400, move<::game::exe::fn::scene::setNodeWorldPosition>)
    ROW(0xB71430, move<::game::exe::fn::cameraInput::setLocalMatrix>) ROW(0xB71460, move<::game::exe::fn::scene::setNodeWorldPlace>) ROW(0xB71490, setView) ROW(0xB70DE0, animateCamera)
    ROW(0xB6FC10, setFarthest) ROW(0xB6FC30, angleAcross) ROW(0xB6FC60, directionOfCamera) ROW(0xB6FD60, setProjection) ROW(0xB6FDE0, viewportOf)
    ROW(0xB6FDF0, setKind) ROW(0xB6FE10, setClearWhat) ROW(0xB6FE20, setClearDepth) ROW(0xB6FE60, clearColourOf) ROW(0xB6FE70, setClearStencil)
    ROW(0xB6FEB0, depthScaleOf) ROW(0xB6FEC0, setDepthScale) ROW(0xB71940, setFog) ROW(0xB71990, setViewport) ROW(0xB6FB80, drawBelowCamera)
    ROW(0xB700A0, clearScreen) ROW(0xB71360, beginPicture) ROW(0xB71A80, constructCamera) ROW(0xB71F10, destroyCamera)
};
extern "C" const x32::Fn k3a_00B65080 = (GAME_MEMBER(planeCount)); extern "C" void k3_00B65080(x32::Cpu& c) { k3a_00B65080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FC10 = (GAME_MEMBER(setFarthest)); extern "C" void k3_00B6FC10(x32::Cpu& c) { k3a_00B6FC10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FDC0 = (GAME_MEMBER(planeOfCamera)); extern "C" void k3_00B6FDC0(x32::Cpu& c) { k3a_00B6FDC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_00B656F0 = &x32::FnT<decltype(&::game::planeAt)>::adapt<x32::CC_THISCALL, &::game::planeAt>; extern "C" void k3_00B656F0(x32::Cpu& c) { k3a_00B656F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B70710 = &x32::FnT<decltype(&::game::planesOf)>::adapt<x32::CC_THISCALL, &::game::planesOf>; extern "C" void k3_00B70710(x32::Cpu& c) { k3a_00B70710(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B71360 = &x32::FnT<decltype(&::game::beginPicture)>::adapt<x32::CC_THISCALL, &::game::beginPicture>; extern "C" void k3_00B71360(x32::Cpu& c) { k3a_00B71360(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B71490 = &x32::FnT<decltype(&::game::setView)>::adapt<x32::CC_THISCALL, &::game::setView>; extern "C" void k3_00B71490(x32::Cpu& c) { k3a_00B71490(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B71940 = &x32::FnT<decltype(&::game::setFog)>::adapt<x32::CC_THISCALL, &::game::setFog>; extern "C" void k3_00B71940(x32::Cpu& c) { k3a_00B71940(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B71A80 = &x32::FnT<decltype(&::game::constructCamera)>::adapt<x32::CC_THISCALL, &::game::constructCamera>; extern "C" void k3_00B71A80(x32::Cpu& c) { k3a_00B71A80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6FDF0 = (GAME_MEMBER(::game::setKind)); extern "C" void k3_00B6FDF0(x32::Cpu& c) { k3a_00B6FDF0(c); }   // K3 direct target (17/12 lane A: rebound from generated_camera_and_input/xcamera_and_inputb1bf40e_01.cpp, the row replace_install uses since lane E2 pinned the auto text off)
