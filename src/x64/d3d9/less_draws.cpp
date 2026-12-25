// less_draws.cpp - fewer draws for the same picture, decided before the game makes its draw entries (clean/own/scene/scene_walk.h), so the walk, the binding and the renderer all save. Needs hot_scene=1 and less_draws=1 (replace.ini).
//   less_small=1: a mesh whose sphere covers less than so many pixels of the picture it goes into is left out. Tenths of a pixel, 0 = keep all: less_main=10 less_reflection=20 less_shadow=30.
//   less_cascades=1: the two far shadow pictures (100-300 m, 300-1000 m) take turns, one of them a frame. The other keeps its picture and the matrices it was drawn with.
//     Both are drawn when the camera turned or moved much, the sun moved or frames were not consecutive.
//   less_ab=60: off and on by turns, 60 frames each; frame time and draws of both at the end of the run.
#define NOMINMAX
#include "../d3d9/frame_audit.h"
#include "../clean/own/scene/scene_walk.h"
#include "../clean/own/shared/stock.h"
#include "facade.h"
#include "ring.h"
#include <windows.h>
#include <vector>

namespace {
using namespace hot; using x32::u64;

bool active = true;                                                       // less_ab switches it

// ---- small things
struct { u32 camera = 0, frame = 0, kind = 0; float scale = 0; float least = 0; } view;    // of the walk in work
float leastMain, leastReflection, leastShadow;
u64 seen, left;
struct Target { u8 unknown00[0x10]; u32 width, height; };
constexpr u32 kTargetOfCamera = 0x180, kMakeViewProjection = 0xB70490;

constexpr float kRealSize = 0.05f;                                        // metres

bool tooSmall(Cpu& c, Camera& camera, const Sphere& sphere) {
    if (!active) return false;
    const u32 frame = x32::ring::frame();
    if (view.camera != addressOf(&camera) || view.frame != frame) {
        if (!(camera.state & kViewProjectionReady)) callGame(c, kMakeViewProjection, {}, addressOf(&camera));
        const u32 target = x32::m32(addressOf(&camera) + kTargetOfCamera);
        if (frameaudit::enabled) {
            const auto* size=target ? x32::gp<Target>(target) : nullptr;
            frameaudit::target={&camera,size ? size->width : 0u,size ? size->height : 0u};
        }
        const float height = target ? static_cast<float>(x32::gp<Target>(target)->height) : 0.0f;
        view = {addressOf(&camera), frame, camera.kind, std::sqrt(longestRowSquared(camera.viewProjection)) * height, camera.kind == kShadow ? leastShadow : camera.kind == kReflection ? leastReflection : leastMain};
        const Matrix& v = camera.viewProjection;
        if (camera.kind != kShadow && v.row[0][3] == 0 && v.row[1][3] == 0 && v.row[2][3] == 0) view.least = 0;   // no perspective: pictures laid over the scene
        if (!(height >= 256.0f && height <= 8192.0f)) view.least = 0;      // small pictures of single things (menus, maps)
    }
    if (!(view.least > 0) || !(sphere.radius > kRealSize)) return false;  // the sea and the quads of the last passes have no real bounds
    const Matrix& m = camera.viewProjection;
    const float w = sphere.centre.x * m.row[0][3] + sphere.centre.y * m.row[1][3] + sphere.centre.z * m.row[2][3] + m.row[3][3];
    ++seen;
    if (!(w > 0.01f) || !(sphere.radius * view.scale < view.least * w)) return false;
    ++left;
    return true;
}

// ---- the far shadow pictures take turns
constexpr u32 kShadowPictures = 0xA8EA20, kRenderers = 0x4C11F0, kEndRenderer = 0xB1DDD0, kFree = 0xBF65AC;
constexpr int kPictures = 4, kFirstFar = 2;
struct ShadowMap {                                                        // the game's object for the sun's shadows
    u8 unknown00[0x20];
    Ref<Camera> cameras[kPictures];
    Ref<Camera> eye;
    u32 scene;
    Vec3 light;
    Matrix fit[kPictures], receive[kPictures], tile[kPictures];
    u8 unknown344[0x4C];
    float limits[4];
    u8 behind[4];
    u8 unknown3A4[0x108];
    float depth[kPictures][4];
};
AT(ShadowMap, light, 0x38); AT(ShadowMap, fit, 0x44); AT(ShadowMap, receive, 0x144); AT(ShadowMap, limits, 0x390); AT(ShadowMap, behind, 0x3A0); AT(ShadowMap, depth, 0x4AC);
struct RendererList { u8 unknown00[0x14]; Ref<u32> items; s32 count; };
struct Kept { Matrix fit, receive; float depth[4]; u8 behind; bool good; };
struct {
    u32 map = 0, frame = 0;
    Matrix eye;
    Vec3 light;
    Kept kept[kPictures];
    u32 skippedCamera = 0;                                                // its walk is left out
    OwnWalk next = nullptr;
    u64 frames, saved;
} far_;

bool walkOrNot(Cpu& c, const Scene& scene, const Walk& walk) {
    if (far_.skippedCamera && walk.camera.address == far_.skippedCamera) return true;
    return far_.next && far_.next(c, scene, walk);
}
bool steady(const ShadowMap& map, const Camera& eye) {
    constexpr float kTurn = 0.99985f, kMove = 12.0f, kSun = 0.999999f;    // cosine of 1 degree, metres
    if (far_.map != addressOf(&map) || far_.frame + 1 != x32::ring::frame()) return false;
    for (int i = 0; i < 3; ++i) if (!(dot3(load3(eye.world.row[i]), load3(far_.eye.row[i])) > kTurn)) return false;
    const __m128 step = _mm_sub_ps(load3(eye.world.row[3]), load3(far_.eye.row[3]));
    return dot3(step, step) < kMove * kMove && dot3(load3(&map.light), load3(&far_.light)) > kSun;
}
void dropRenderer(Cpu& c, u32 camera) {                                   // the list of renderers the frame runs through later: out with the one of this camera, as the game itself ends one
    RendererList& list = *x32::gp<RendererList>(callGame(c, kRenderers, {}));
    for (s32 i = list.count - 1; i >= 0; --i) {
        const u32 address = list.items[i];
        const Walk* walk = x32::gp<Renderer>(address)->walk.get();
        if (!walk || walk->camera.address != camera) continue;
        for (s32 k = i; k + 1 < list.count; ++k) list.items[k] = list.items[k + 1];
        --list.count;
        callGame(c, kEndRenderer, {}, address);
        enter(c, kFree, {address}, 0);
        return;
    }
}
void drawShadowPictures(Cpu& c) {
    ShadowMap& map = *self<ShadowMap>(c);
    Camera& eye = *map.eye.get();
    if (frameaudit::enabled) for (int i=0;i<4;++i) frameaudit::tiles[i]=map.cameras[i].get();
    refreshWorld(eye);
    const u32 frame = x32::ring::frame();
    const int wait = active && steady(map, eye) ? kFirstFar + (frame & 1) : -1;
    const bool skip = wait >= 0 && far_.kept[wait].good;
    far_.skippedCamera = skip ? map.cameras[wait].address : 0;
    stock_00A8EA20(c);
    far_.skippedCamera = 0;
    for (int i = kFirstFar; i < kPictures; ++i) {
        Kept& kept = far_.kept[i];
        if (skip && i == wait) {
            const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
            dropRenderer(c, map.cameras[i].address);
            c.eax = eax; c.ecx = ecx; c.edx = edx;
            map.fit[i] = kept.fit; map.receive[i] = kept.receive; memcpy(map.depth[i], kept.depth, sizeof kept.depth); map.behind[i] = kept.behind;
            kept.good = false;                                            // never two frames old
            ++far_.saved;
        } else {
            kept.fit = map.fit[i]; kept.receive = map.receive[i]; memcpy(kept.depth, map.depth[i], sizeof kept.depth); kept.behind = map.behind[i];
            kept.good = true;
        }
    }
    far_.map = addressOf(&map); far_.frame = frame; far_.eye = eye.world; far_.light = map.light; ++far_.frames;
}
int period;                                                                 // frames of one period, 0 = no comparison
struct { std::vector<float> ms; u64 draws = 0; } half[2];
x32::Rep replaced{kShadowPictures, "less_draws", "drawShadowPictures", drawShadowPictures};
const bool registered = x32::rep_own(&replaced);
}  // namespace

namespace x32::gfx {
void less_start() {
    period = cfg("less_ab", 0);
    const bool walk = rep_on("hot_scene", 0x00B72190); (void)registered;
    if (cfg("less_small", 1) && walk && rep_on("less_draws", kShadowPictures)) {
        leastMain = cfg("less_main", 10) * 0.1f; leastReflection = cfg("less_reflection", 20) * 0.1f; leastShadow = cfg("less_shadow", 30) * 0.1f; hot::tooSmall = ::tooSmall;
    }
    const bool turns = rep_on("less_draws", kShadowPictures) && walk;
    if (turns) { far_.next = hot::ownWalk; hot::ownWalk = walkOrNot; }
    glog("less_draws: small things %s (main %.1f, reflection %.1f, shadow %.1f pixels), far shadow pictures %s", hot::tooSmall ? "left out" : "kept", leastMain, leastReflection, leastShadow, turns ? "take turns" : "every frame");
}
void less_report();
void less_frame(u32 draws) {                                              // once a frame, before it is closed
    if (!period) return;
    static u32 frame; static LARGE_INTEGER last, rate; LARGE_INTEGER now; QueryPerformanceCounter(&now);
    if (!rate.QuadPart) QueryPerformanceFrequency(&rate);
    const float ms = last.QuadPart ? float(double(now.QuadPart - last.QuadPart) * 1000 / rate.QuadPart) : 0; last = now;
    if (frame % period > 4 && ring::mission_clock() > 5) { half[active].ms.push_back(ms); half[active].draws += draws; }   // the first frames of a turn still hold the other's work
    active = ++frame / period & 1;
    if (frame % 900 == 0) less_report();
}
void less_report() {
    if (period) for (int i = 0; i < 2; ++i) if (auto& v = half[i].ms; !v.empty()) { std::sort(v.begin(), v.end()); double sum = 0; for (float f : v) sum += f; glog("less_ab: %s: %zu frames, mean %.2f ms, median %.2f, 95 %% %.2f, %llu draws a frame", i ? "on " : "off", v.size(), sum / v.size(), v[v.size() / 2], v[v.size() * 95 / 100], half[i].draws / v.size()); }
    glog("less_draws: %llu of %llu meshes were too small, %llu shadow pictures saved in %llu frames", left, seen, far_.saved, far_.frames); }
}
