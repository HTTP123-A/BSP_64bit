// camera_particles.cpp (module hot_particle) - one particle that always faces the camera: where it is by now, how it looks, and its four corners in the vertex buffer.
// Every property of a particle kind is a curve over the share of its life (0 .. 100). The objects and the pure steps are in sprite_jobs.h, with the
// drawing of a whole store on the jobs helpers ([perf] particle_jobs=1): drawStore() below, called by particle_layers.cpp ParticleStore::draw.
#include "../shared/owners.h"
#include "../hot_entry.h"
#include "sprite_jobs.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"
#include <atomic>
#include <chrono>
#include <cstring>
#include <vector>

namespace {
using namespace hot;
using namespace hot::sprite;
using hot::sprite::Curve; using hot::sprite::Particle; using hot::sprite::SpriteKind;   // the names the rows below use

// ---- what one particle and a whole store both ask the game for
const Vec3& windNow() { return global<Vec3>(::game::exe::var::effects::wind); }
Camera& particleCamera() { return *owners::particleWorld<Ref<Scenery>>()->camera.get(); }
const Matrix& freshView(Cpu& c, Camera& camera) {                        // B6FCB0 checks its own flag
    callGame(c, ::game::exe::fn::cameraInput::viewOfCamera, {}, addressOf(&camera));
    return camera.inverseWorld;
}

void moveParticle(Particle& p, const SpriteKind& kind, const Vec3& towardsCamera, float time, float life) {
    store3(&p.place, movedPlace(p, kind, towardsCamera, windNow(), time, life));
}
// a particle that fills the screen is not drawn: 1 far away .. 0. The exe asks the camera's view every time
float nearFade(Cpu& c, const Vec3& place, float size, float scale) { return nearFadeOf(place, size, scale, freshView(c, particleCamera())); }
void shineLight(Cpu& c, const Particle& p, SpriteModel& model, const float (&colour)[4], float size) {
    SpriteLight& light = *p.light.get();
    __m128 at = load3(&p.place);
    if (model.moves) {
        refreshWorld(model);
        at = _mm_add_ps(at, load3(&model.place()));
    }
    store3(&light.at, at);
    callGame(c, ::game::exe::fn::effects::lightColour, {addressOf(colour)}, addressOf(&light));
    light.radius = std::max(size, kSmallestLight);
}
// kind is the drawing kind (this); the stream and the second-stream test come from the particle's own kind, as in the exe (B0954D)
bool emit(Cpu& c, const SpriteKind& kind, Particle& p, float time, const ViewAxis& view, float scale) {
    const Emitter& emitter = *p.emitter.get();
    if (emitter.opacity < kFaintest) return false;
    SpriteModel& model = *emitter.model.get();
    const bool second = p.kind->inSecondStream != 0;
    if (model.roomIn(second) <= 0) return false;

    const float life = p.life / 100.0f;
    Look look;
    look.turn = p.turnShare * kind.turning->areaUntil(time) * kDegree * life + p.angle;
    moveParticle(p, kind, view.towardsCamera, time, life);
    if (kind.animated) callFloat(c, ::game::exe::fn::effects::nextPictures, {}, addressOf(&p));   // the game's own step, on the particle's kind
    const float opacity = p.opacity * kind.opacity->at(time) * emitter.opacity;
    look.size = p.size * kind.size->at(time);
    look.additive = kind.blend == kAdditive;
    const float fade = nearFade(c, p.place, look.size, scale);
    if (!p.kind->inSecondStream && fade * opacity < kNotWorthDrawing) return false;

    const float colour[4] = {kind.red->at(time), kind.green->at(time), kind.blue->at(time), 1.0f};
    if (p.light) shineLight(c, p, model, colour, look.size);
    look.colour = packColour(colour, opacity, look.additive);
    writeCorners(model.takeQuad(second), p, kind, look);
    return true;
}

// ---- the replaced functions
void emitAlone(Cpu& c) {
    const bool drawn = emit(c, *self<SpriteKind>(c), *pointer<Particle>(c, 0), argument<float>(c, 1), *pointer<ViewAxis>(c, 3), argument<float>(c, 4));
    leave(c, 5, drawn);
}
template <float (Curve::*VALUE)(float) const> void curveAlone(Cpu& c) { leaveFloat(c, 1, (self<Curve>(c)->*VALUE)(argument<float>(c, 0))); }

x32::Rep replaced[] = {
    {0xB09510, "hot_particle", "emit", emitAlone},
    {0xAFFA70, "hot_particle", "straightAt", curveAlone<&Curve::straightAt>},
    {0xAFFAE0, "hot_particle", "cubicAt", curveAlone<&Curve::cubicAt>},
    {0xAFFD20, "hot_particle", "straightArea", curveAlone<&Curve::straightArea>},
    {0xAFFCB0, "hot_particle", "cubicArea", curveAlone<&Curve::cubicArea>},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();

// ---- a whole store on the jobs helpers (sprite_jobs.h): which functions run at the store's game calls now
constexpr int kDrawSlot = 10;
u32 emitInExe() { return replaced[0].va; }                                // the row "emit" above is the one place that has its address
bool emitIsOurs() { return x32::find(emitInExe()) == &emitAlone; }        // switched on, and nobody wraps it
x32::Fn effectPictures() {                                                // effect_cpp's row of 0xB0C8B0 (curve.h advancePicture), if it has one
    static const x32::Fn row = [] {
        for (const x32::Rep* r = x32::rep_list(); r; r = r->next)
            if (r->va == ::game::exe::fn::effects::nextPictures && r->module && !std::strcmp(r->module, "effect_cpp")) return r->fn;
        return x32::Fn(nullptr);
    }();
    return row;
}
bool picturesAreOurs() { const x32::Fn row = effectPictures(); return row && x32::find(::game::exe::fn::effects::nextPictures) == row; }

// the cost line: one every 3600 big stores (guest64.log "particle jobs:"), for [perf] A/B flights. Both arms count: 0 = the old loop, 1 = the phases
struct Cost { std::atomic<unsigned long long> busy{0}, stores{0}, sprites{0}, fallbacks{0}, helped{0}, onHelpers{0}, ns{0}, oldStores{0}, oldSprites{0}, oldNs{0}; };
Cost g_cost;
using Clock = std::chrono::steady_clock;
long long nowNs() { return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now().time_since_epoch()).count(); }
void tell() {
    const unsigned long long s = g_cost.stores.load(), o = g_cost.oldStores.load();
    if (s + o == 0 || (s + o) % 3600 != 0) return;
    const double n = static_cast<double>(std::max(s, 1ull)), m = static_cast<double>(std::max(o, 1ull));
    const double sprites = static_cast<double>(std::max(g_cost.sprites.load(), 1ull)), oldSprites = static_cast<double>(std::max(g_cost.oldSprites.load(), 1ull));
    x32::glog("particle jobs: [perf] particle_jobs=%d | %llu stores of %d+ sprites by the phases: %.0f sprites, %.1f us each, %.2f us per 100 sprites, "
              "%.1f %% fallbacks, helpers in %.0f %% of the stores, %.1f %% of the sprites by helpers | %llu by the old loop (%llu of them: jobs pool busy): %.0f sprites, %.1f us each, %.2f us per 100",
              perf::particleJobs.load(), s, kParallelSprites, g_cost.sprites.load() / n, g_cost.ns.load() / n / 1000.0, g_cost.ns.load() / 10.0 / sprites,
              100.0 * g_cost.fallbacks.load() / sprites, 100.0 * g_cost.onHelpers.load() / n, 100.0 * g_cost.helped.load() / sprites,
              o, g_cost.busy.load(), g_cost.oldSprites.load() / m, g_cost.oldNs.load() / m / 1000.0, g_cost.oldNs.load() / 10.0 / oldSprites);
}
}  // namespace

namespace hot::sprite {
// [perf] particle_jobs: -1 (not given) = as before; 0 = the old loop with the cost line; 1 = the phases for stores of kParallelSprites and more
int modeFor(int count) {
    const int mode = perf::particleJobs.load(std::memory_order_relaxed);
    return mode < 0 || count < kParallelSprites ? -1 : mode > 0 && jobs::helpers() > 0 ? 1 : 0;
}
long long oldLoopBegins() { return nowNs(); }
void oldLoopEnded(int count, long long began) {
    g_cost.oldNs += static_cast<unsigned long long>(nowNs() - began);
    g_cost.oldSprites += static_cast<unsigned long long>(count);
    ++g_cost.oldStores;
    tell();
}
// the store's particles and rows (particle_model.h ParticleStore), the space matrix the old loop hands every particle (ViewAxis at +10h), and
// oldCall = the old loop's call of the kind's slot 10 for one particle (particle_layers.cpp). -1 = not taken: the caller runs the old loop
int drawStore(void* particles, const void* rows, int count, const void* space, float scale, int (*oldCall)(void* particle, float share, const void* space, float scale)) {
    if (!emitIsOurs()) return -1;
    const long long began = nowNs();
    Cpu& c = *x32::cur();
    Camera& camera = particleCamera();
    const Store store{static_cast<Particle*>(particles), static_cast<const Row*>(rows), count, static_cast<const ViewAxis*>(space), scale,
                      windNow(), &camera.inverseWorld, picturesAreOurs()};
    static thread_local std::vector<Prepared> scratch;                    // buildFrame runs on the frame pool's threads too
    if (scratch.size() < static_cast<size_t>(count)) scratch.resize(static_cast<size_t>(count));
    int fallbacks = 0, helped = 0;
    const auto ours = [emit = emitInExe()](const SpriteKind& kind) { return virtualFunction(&kind, kDrawSlot) == emit; };
    const auto view = [&] { freshView(c, camera); };
    const auto old = [&](Particle& p, float share) { ++fallbacks; return oldCall(&p, share, space, scale); };
    const int total = draw(store, scratch.data(), ours, view, old, true, &helped);
    if (total == -2) { ++g_cost.busy; return -1; }                        // the jobs pool was busy: the old loop (counted there)
    if (total < 0) return -1;
    g_cost.ns += static_cast<unsigned long long>(nowNs() - began);
    g_cost.sprites += static_cast<unsigned long long>(count);
    g_cost.fallbacks += static_cast<unsigned long long>(fallbacks);
    g_cost.helped += static_cast<unsigned long long>(helped);
    g_cost.onHelpers += helped > 0 ? 1u : 0u;
    ++g_cost.stores;
    tell();
    return total;
}
}  // namespace hot::sprite
extern "C" int x64_keep_hot_particle() { return registered; }
extern "C" const x32::Fn k3a_00AFFA70 = &::curveAlone<&Curve::straightAt>; extern "C" void k3_00AFFA70(x32::Cpu& c) { k3a_00AFFA70(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AFFAE0 = &::curveAlone<&Curve::cubicAt>; extern "C" void k3_00AFFAE0(x32::Cpu& c) { k3a_00AFFAE0(c); }   // K3 direct target (batch 6: adapter of this module)
