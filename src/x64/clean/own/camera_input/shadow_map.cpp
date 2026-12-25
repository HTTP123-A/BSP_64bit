// shadow_map.cpp - the sun's shadow map: each frame the view and projection matrices of its four cascades are reset and, when the
// water renderer wants shadows, the four cameras get their viewports, the sun direction is made (not flatter than a lowest
// angle) and a view looking along it from the camera's place is built; the foliage is drawn into it and the cascades are sent.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/auto/auto_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_shadow_map {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct Vec { float x, y, z; };
struct SunTable { u8 unknown00[0xC]; u32 wantsShadows; };                 // slot 3: does the light cast shadows (asked with the render context word)
struct SunLight { Ref<SunTable> table; u8 unknown04[0x1DC]; Vec direction; };
static_assert(offsetof(SunLight, direction) == 0x1E0 && offsetof(SunTable, wantsShadows) == 0xC);
struct Camera;
struct Transform { u8 unknown00[4]; s32 users; u8 unknown08[0x54]; u8 flags; u8 unknown5D[0xC3]; Vec place; };
static_assert(offsetof(Transform, users) == 4 && offsetof(Transform, flags) == 0x5C && offsetof(Transform, place) == 0x120);
struct Renderer { u8 unknown00[0xC]; u8 shadows, shadowsReady, unknown0E[0xA]; Ref<void> shadowDepths; };   // shadowDepths: its own picture of depths, for all cascades
static_assert(offsetof(Renderer, shadows) == 0xC && offsetof(Renderer, shadowsReady) == 0xD && offsetof(Renderer, shadowDepths) == 0x18);
constexpr int kCascades = 4, kMatrixFloats = 16;
constexpr u32 kFirstCascade = 0x44, kCascadeBytes = 0x80, kMatrixBytes = 0x40;      // per cascade: the view matrix, then the projection matrix
struct ShadowMap {
    u8 unknown00[0xC]; Ref<SunLight> light; s32 viewport[kCascades]; Ref<Camera> camera[kCascades]; Ref<Transform> transform;
    u8 unknown34[4]; Vec sun;                                               // sun: unit vector toward the sun
    u8 unknown44[0x340]; Ref<void> depths;                                  // depths: the picture that is used without the water renderer's
};
static_assert(offsetof(ShadowMap, light) == 0xC && offsetof(ShadowMap, viewport) == 0x10 && offsetof(ShadowMap, camera) == 0x20);
static_assert(offsetof(ShadowMap, transform) == 0x30 && offsetof(ShadowMap, sun) == 0x38 && offsetof(ShadowMap, depths) == 0x384);

constexpr float kSunDistance = 100000.0f;                                  // how far the look-at target is put along the sun direction
constexpr u32 kLowestSunAngle = 1054828276;                                // a float word: the tangent of it is the sun's least height share
// the exe's frame of this function: the matrix being built, then the vectors it works with, then the inverse
struct Work {
    float view[kMatrixFloats];
    Vec sun;                    // 0x40: the sun direction scaled by its distance
    float lowestSun;            // 0x4C: the bound for the height share
    Vec place;                  // 0x50: the camera's place
    Vec target;                 // 0x5C: place + scaled sun direction
    Vec normalised;             // 0x68
    float inverse[kMatrixFloats];   // 0x74
};
static_assert(offsetof(Work, sun) == 0x40 && offsetof(Work, lowestSun) == 0x4C && offsetof(Work, place) == 0x50 && offsetof(Work, target) == 0x5C);
static_assert(offsetof(Work, normalised) == 0x68 && offsetof(Work, inverse) == 0x74 && sizeof(Work) == 0xB4);

const Renderer* waterRenderer() { return x32::gp<Renderer>(owners::waterRenderer<u32>()); }
u32 windows(u32 import) { return x32::m32(import); }                        // a function of Windows, through the game's import table
void hold(Transform* t) { call(windows(exe::var::imports::interlockedIncrement), 0, {&t->users}); }
void letGo(Transform* t, u32 decrement) { if (call<s32>(decrement, 0, {&t->users}) == 0) callVirtual(t, 0); }
void identity(float* m) {
    for (int i = 0; i < kMatrixFloats; ++i) m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}
// the unit vector of `from`, written to `into` (the game's Vector3f normalise); the answer is `into`
const Vec& normalise(Vec* into, const Vec* from) { return *callRegisters<const Vec*>(exe::fn::other::BSP_Vector3f_Normalize, into, from); }

// the sun direction: the light's own, as a unit vector; when it is not too steep it is squeezed up to the lowest height share
void makeSunDirection(ShadowMap* self, Work& w, SunLight* light) {
    const Vec& unit = normalise(&w.sun, &light->direction);
    self->sun.x = unit.x;
    self->sun.y = unit.y;
    self->sun.z = unit.z;
    float bounded;
    if (self->sun.y >= 0.0f) {                                           // above the horizon: at least the lowest height share
        w.lowestSun = callFloat(exe::fn::other::BSP_Math_TangentX87Float, 0, {kLowestSunAngle});
        w.sun.x = self->sun.x;
        bounded = callFloatRegisters(exe::fn::other::BSP_Math_MaxFloatByRef, &self->sun.y, &w.lowestSun);
    } else {                                                             // below it: at most minus the lowest share
        const float tangent = callFloat(exe::fn::other::BSP_Math_TangentX87Float, 0, {kLowestSunAngle});
        const float x = self->sun.x;
        w.lowestSun = -tangent;
        w.sun.x = x;
        bounded = callFloatRegisters(exe::fn::other::BSP_Math_MinFloatByRef, &self->sun.y, &w.lowestSun);
    }
    const float z = self->sun.z;
    w.sun.y = bounded;
    w.sun.z = z;
    const Vec& again = normalise(&w.normalised, &w.sun);
    self->sun.x = again.x;
    self->sun.y = again.y;
    self->sun.z = again.z;
}

// A8F3B0
// the matrices of the cascades are reset (the cascades fill them later); with shadows on, the sun's view is built from the
// camera's place: look-at from the place + the sun direction * 100 km, and its inverse
void updateViewFromCamera(ShadowMap* self, Transform* transform) {
    Work w{};
    for (int i = 0; i < kCascades * 2; ++i) {
        identity(w.view);
        call(exe::fn::other::BSP_Matrix_Copy4x4X87, addressOf(self) + kFirstCascade + static_cast<u32>(i / 2) * kCascadeBytes + static_cast<u32>(i % 2) * kMatrixBytes, {w.view});
    }
    const Renderer* renderer = waterRenderer();
    if (renderer->shadows == 0 || renderer->shadowsReady == 0) return;
    for (int i = 0; i < kCascades; ++i) call(exe::fn::render::setViewport, self->camera[i], {self->viewport[i]});

    Transform* const before = self->transform.get();
    const u32 decrement = global<u32>(exe::var::imports::interlockedDecrement);
    if (before != transform) {                                           // the shadow map holds the transform it is built for
        self->transform.address = addressOf(transform);
        hold(transform);
        if (before) letGo(before, decrement);
    }
    SunLight* const light = self->light.get();
    const u32 table = light->table.address;
    const u32 contextWord = call(exe::fn::render::BSP_Render_GetOverrideContextWord, 0);
    if (!call<bool>(x32::m32(table + offsetof(SunTable, wantsShadows)), light, {contextWord})) {
        self->sun = {0.0f, 1.0f, 0.0f};                                  // no sun for this context: straight up
    } else {
        makeSunDirection(self, w, light);
    }
    Transform* const held = self->transform.get();
    if (!(held->flags & 2)) call(exe::fn::node::refreshWorld, held);
    w.place.x = held->place.x;
    const float sunX = self->sun.x;
    w.place.y = held->place.y;
    w.place.z = held->place.z;
    w.sun.x = sunX * kSunDistance;
    w.sun.y = self->sun.y * kSunDistance;
    w.sun.z = kSunDistance * self->sun.z;
    w.target.x = w.sun.x + w.place.x;
    w.target.y = w.sun.y + w.place.y;
    w.target.z = w.sun.z + w.place.z;
    callRegisters(exe::fn::cameraInput::lookAt, w.view, &w.target, {&w.place, 0, 1.0f, 0});
    callRegisters(exe::fn::cameraInput::inverseOfPose, w.inverse, w.view);
    callWith<s32>(exe::fn::render::BSP_FoliageSystem_RenderForCamera_Provisional, {{&Cpu::ecx, owners::foliage<u32>()}, {&Cpu::ebx, transform}}, {transform, 1.0f});
    call(exe::fn::render::BSP_DirectionalShadowOwner_SubmitCascades, self);
    if (Transform* const last = self->transform.get()) {
        letGo(last, decrement);
        self->transform.address = 0;
    }
}

// A8FCF0
// the picture of depths that everything in the sun's light looks its shadow up in
void* depthPicture(const ShadowMap* self) {
    const Renderer* renderer = waterRenderer();
    return (renderer->shadows && renderer->shadowsReady ? renderer->shadowDepths : self->depths).get();
}

x32::Rep rows[] = {
    {0xA8F3B0, "camera_shadow_map", "updateViewFromCamera", GAME_MEMBER(updateViewFromCamera)},
    {EXE_ROW(fn::render::SystemShadowMap_GetDepthTexture), "camera_shadow_map", "depthPicture", GAME_MEMBER(depthPicture)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00A8F3B0 = GAME_MEMBER(updateViewFromCamera); extern "C" void k3_00A8F3B0(x32::Cpu& c) { k3a_00A8F3B0(c); }   // K3 direct target
}  // namespace
}  // namespace camera_shadow_map
