// sprite_jobs_test [helpers] : a store of camera-facing particles drawn in the three phases of own/effects/sprite_jobs.h ([perf] particle_jobs=1,
// phases A and C on the jobs helpers) ends with the same bytes as the old loop (camera_particles.cpp emit for every row, copied below as `original`
// with the three game calls as stand-ins: the camera's cached inverse, effect_cpp's next pictures with its random numbers, the light colour).
// Compared: all memory the store reaches (particles, corners and the bytes after them, cursors and room of every model, lights, the camera),
// the random generator, the order of the light calls, the sum. Random stores of 0 .. 3000 particles, kinds of every sort, numbers with ties,
// signed zeros, NaN, infinities, denormals; full streams; random pictures that wrap; the native picture step on and off.
// Then the plants the same comparison must catch:
//   1 shared scratch: phase A writes every particle into ONE scratch and copies it to its slot (a race between helpers);
//   2 MXCSR: phase A on the helpers with flush-to-zero / denormals-are-zero, the caller without;
//   3 tail: phase C leaves out the last partial run;
//   4 random numbers on the helpers: the picture that wraps is stepped (random number drawn) in phase A instead of falling back;
//   5 cursor in phase A: each drawn particle takes its corners' place in phase A (atomic, so no torn values: only the order is wrong).
// Then what it costs: the old loop against the phases on the caller alone and with the helpers (the game's old loop is dearer: every particle
// costs it two or three calls through the guest dispatch, which the stand-ins here do not have).
// Build (x64 MSVC environment, from src/x64/clean):
//   (tests/jobs/run.py builds and runs it on both systems)  cl /nologo /std:c++20 /EHsc /O2 /fp:precise /I. tests/sprite_jobs_test.cpp jobs.cpp /Fe<out>/sprite_jobs_test.exe
#define NOMINMAX
#include "jobs_timer.h"
#include "own/effects/sprite_jobs.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <random>
#include <vector>

using namespace hot;
using namespace hot::sprite;

// ---- guest memory: Ref<T> holds 32-bit addresses, so the store lives below 4 GB
static u8* g_base; static u32 g_top, g_end;                              // g_top, g_end: offsets from g_base
static u32 take(u32 bytes) {
    g_top = (g_top + 15) & ~15u;
    const u32 at = addressOf(g_base) + g_top; g_top += bytes;
    if (g_top > g_end) { printf("arena full\n"); exit(2); }
    std::memset(x32::gp<void>(at), 0, bytes);
    return at;
}
template <class T> T& obj(u32 at) { return *x32::gp<T>(at); }

// ---- the game calls, as stand-ins with state
static Camera* g_camera;
static u32 g_random = 1, g_viewMade = 0;
static std::vector<u32> g_lightLog;
static u32 nextRandom() { g_random ^= g_random << 13; g_random ^= g_random >> 17; g_random ^= g_random << 5; return g_random; }
static void viewOfCamera(Camera& camera) {                                // B6FCB0: the cached inverse
    if (camera.flags & kInverseReady) return;
    for (int r = 0; r < 4; ++r) for (int k = 0; k < 4; ++k) camera.inverseWorld.row[r][k] = camera.world.row[k][r] * 0.5f - 0.25f * r;
    camera.flags |= kInverseReady;
    ++g_viewMade;
}
static float randomPicture(const SpriteKind& kind) {                      // effect_cpp curve.h
    const u32 count = static_cast<u32>(kind.lastPicture - kind.firstPicture + 1);
    return static_cast<float>(static_cast<int32_t>((count != 0 ? nextRandom() % count : 0) + static_cast<u32>(kind.firstPicture)));
}
static float advancePicture(Particle* self) {                             // effect_cpp curve.h advancePicture (0xB0C8B0), as it is there
    const SpriteKind& kind = *self->kind.get();
    if (!kind.animated) return self->picture;
    const float before = self->picture, exact = self->age * 100.0f / self->life, share = exact < 100.0f ? exact : 100.0f;
    const float now = kind.pictureSpeed->areaUntil(share) * (self->life / 100.0f) * self->pictureShare + self->pictureStart;
    self->picture = now;
    if (!kind.randomPictures) {
        self->nextPicture = now + 1.0f;
        return now;
    }
    const float step = now - before;
    if (fraction(now) + step > 1.0f) {
        self->picture = self->nextPicture;
        self->nextPicture = fraction(self->picture) + randomPicture(kind);
    }
    return step;
}
static void lightColour(const float (&colour)[4], SpriteLight& light) {   // 4B62E0
    std::memcpy(light.unknown14C, colour, sizeof colour);
    g_lightLog.push_back(addressOf(&light));
    for (float f : colour) { u32 b; std::memcpy(&b, &f, 4); g_lightLog.push_back(b); }
}

// ---- camera_particles.cpp before sprite_jobs.h (0e3e29a4f), the game calls replaced by the stand-ins above
namespace original {
void moveParticle(Particle& p, const SpriteKind& kind, const Vec3& towardsCamera, const Vec3& wind, float time, float life) {
    const auto way = [&](const Ref<Curve>& speed, float share) { return splat(speed->areaUntil(time) * life * share); };
    __m128 place = _mm_add_ps(load3(&p.start), _mm_mul_ps(load3(&p.direction), way(kind.ownSpeed, 1.0f)));
    place = _mm_add_ps(place, _mm_mul_ps(load3(&towardsCamera), way(kind.cameraSpeed, p.cameraShare)));
    place = _mm_add_ps(place, _mm_mul_ps(load3(&wind), way(kind.windSpeed, p.windShare)));
    if (kind.secondSpeed) place = _mm_add_ps(place, _mm_mul_ps(load3(&p.secondDirection), way(kind.secondSpeed, 1.0f)));
    store3(&p.place, place);
}
float nearFade(const Vec3& place, float size, float scale) {
    Camera& camera = *g_camera;
    viewOfCamera(camera);
    const float clear = 1.0f - limit(size * scale / depthOf(place, camera.inverseWorld));
    return clear * clear;
}
void shineLight(const Particle& p, SpriteModel& model, const float (&colour)[4], float size) {
    SpriteLight& light = *p.light.get();
    __m128 at = load3(&p.place);
    if (model.moves) {
        refreshWorld(model);
        at = _mm_add_ps(at, load3(&model.place()));
    }
    store3(&light.at, at);
    lightColour(colour, light);
    light.radius = std::max(size, kSmallestLight);
}
bool emit(const SpriteKind& kind, Particle& p, float time, const ViewAxis& view, float scale, const Vec3& wind) {
    const Emitter& emitter = *p.emitter.get();
    if (emitter.opacity < kFaintest) return false;
    SpriteModel& model = *emitter.model.get();
    const bool second = p.kind->inSecondStream != 0;
    s32& left = second ? model.secondLeft : model.quads.left;
    Ref<Corner>& corners = second ? model.secondNext : model.quads.next;
    if (left <= 0) return false;

    const float life = p.life / 100.0f;
    Look look;
    look.turn = p.turnShare * kind.turning->areaUntil(time) * kDegree * life + p.angle;
    moveParticle(p, kind, view.towardsCamera, wind, time, life);
    if (kind.animated) advancePicture(&p);
    const float opacity = p.opacity * kind.opacity->at(time) * emitter.opacity;
    look.size = p.size * kind.size->at(time);
    look.additive = kind.blend == kAdditive;
    const float fade = nearFade(p.place, look.size, scale);
    if (!p.kind->inSecondStream && fade * opacity < kNotWorthDrawing) return false;

    const float colour[4] = {kind.red->at(time), kind.green->at(time), kind.blue->at(time), 1.0f};
    if (p.light) shineLight(p, model, colour, look.size);
    look.colour = packColour(colour, opacity, look.additive);
    writeCorners(corners.get(), p, kind, look);
    corners.address += 4 * sizeof(Corner);
    --left;
    return true;
}
// particle_layers.cpp ParticleStore::draw's loop
int drawStore(const Store& s) {
    int total = 0;
    for (int i = 0; i < s.count; ++i) {
        Particle& p = s.at(i);
        total += emit(*p.kind.get(), p, std::min(p.age * 100.0f / p.life, 100.0f), *s.view, s.scale, s.wind);
    }
    return total;
}
}  // namespace original

// ---- random stores
static std::mt19937 rng(20261223);
static int g_odd = 0;                                                     // 0 plain numbers, 1 denormals, 2 NaN/inf/ties now and then
static float uni(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(rng); }
static bool chance(int n) { return rng() % n == 0; }
static float num(float lo, float hi) {
    if (g_odd == 1 && chance(3)) return uni(-1.0f, 1.0f) * 1e-39f;                 // denormal
    if (g_odd == 2 && chance(12)) {
        const float odd[] = {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), 0.0f, -0.0f, lo, hi, 1.0f};
        return odd[rng() % 8];
    }
    return uni(lo, hi);
}
static Vec3 vec(float m) { return {num(-m, m), num(-m, m), num(-m, m)}; }
static u32 curve(float lo, float hi) {
    const u32 k = take(sizeof(Curve));
    Curve& c = obj<Curve>(k);
    c.kind = static_cast<u16>(rng() % 3);
    if (c.kind == Curve::kConstant) { c.constant = num(lo, hi); return k; }
    const u32 n = 1 + rng() % 4, size = c.kind == Curve::kStraight ? sizeof(StraightPiece) : sizeof(CubicPiece), p = take(size * n);
    c.pieces = p;
    float from = 0;
    for (u32 i = 0; i < n; ++i) {
        const float to = i == n - 1 ? 100.0f : from + (100.0f - from) * uni(0.2f, 0.8f);
        float* f = x32::gp<float>(p + size * i);
        f[0] = from; f[1] = to;
        for (u32 j = 2; j < size / 4; ++j) f[j] = num(lo, hi) / (j > 3 ? 50.0f : 1.0f);
        from = to;
    }
    return k;
}
struct World { Store store; std::vector<u32> lightsOf; int kinds; };
static ViewAxis* g_view;
static World make(int count) {
    g_top = 0x1000; g_lightLog.clear(); g_random = 0x9E3779B9u ^ rng();
    World w{};
    const u32 cam = take(sizeof(Camera));
    g_camera = &obj<Camera>(cam);
    for (int r = 0; r < 4; ++r) for (int k = 0; k < 4; ++k) g_camera->world.row[r][k] = num(-2, 2) + (r == 3 ? uni(-500, 500) : 0.0f);
    for (int r = 0; r < 4; ++r) for (int k = 0; k < 4; ++k) g_camera->inverseWorld.row[r][k] = num(-1, 1);
    g_camera->flags = chance(2) ? kInverseReady : 0;
    const u32 view = take(0x40);
    g_view = &obj<ViewAxis>(view);
    g_view->towardsCamera = vec(1);
    const int models = 1 + rng() % 3, emitters = 1 + rng() % 4;
    w.kinds = 1 + rng() % 4;
    u32 model[3], emitter[4], kind[4];
    for (int i = 0; i < models; ++i) {
        model[i] = take(sizeof(SpriteModel));
        SpriteModel& m = obj<SpriteModel>(model[i]);
        m.moves = chance(2); m.flags = chance(2) ? kWorldReady : 0;
        for (int r = 0; r < 4; ++r) for (int k = 0; k < 4; ++k) { m.local.row[r][k] = num(-3, 3); m.world.row[r][k] = num(-3, 3); }
        const int room = chance(4) ? int(rng() % 8) : count + 2 - int(rng() % (count / 2 + 3)), room2 = chance(3) ? 0 : int(rng() % (count / 3 + 4));
        m.quads.left = room; m.secondLeft = room2;
        m.quads.next.address = take(sizeof(Corner) * 4 * u32(std::max(room, 0) + 1));
        m.secondNext.address = take(sizeof(Corner) * 4 * u32(std::max(room2, 0) + 1));
        std::memset(m.quads.next.get(), 0xCD, sizeof(Corner) * 4 * size_t(std::max(room, 0) + 1));
        std::memset(m.secondNext.get(), 0xCD, sizeof(Corner) * 4 * size_t(std::max(room2, 0) + 1));
    }
    for (int i = 0; i < emitters; ++i) {
        emitter[i] = take(sizeof(Emitter));
        obj<Emitter>(emitter[i]).model.address = model[rng() % models];
        obj<Emitter>(emitter[i]).opacity = chance(6) ? 0.003f : num(0.0f, 1.0f);
    }
    for (int i = 0; i < w.kinds; ++i) {
        kind[i] = take(sizeof(SpriteKind));
        SpriteKind& k = obj<SpriteKind>(kind[i]);
        for (Ref<Curve>* c : {&k.ownSpeed, &k.cameraSpeed, &k.windSpeed}) c->address = curve(-3, 3);
        k.opacity.address = curve(0, 1.2f); k.red.address = curve(0, 1.2f); k.green.address = curve(0, 1.2f); k.blue.address = curve(0, 1.2f);
        if (chance(2)) k.secondSpeed.address = curve(-1, 1);
        k.animated = !chance(3); k.firstPicture = rng() % 4; k.lastPicture = chance(8) ? k.firstPicture - 1 : k.firstPicture + rng() % 8;
        k.pictureSpeed.address = curve(0, chance(2) ? 0.3f : 6.0f);
        k.randomPictures = chance(2); k.picturesRepeat = chance(2); k.inSecondStream = chance(4) ? 1 : 0; k.blend = rng() % 3;
        const u32 pics = take(sizeof(Picture) * 48);                       // 16 before the first, as far as a bad index can reach
        for (u32 j = 0; j < sizeof(Picture) * 48 / 2; ++j) x32::gp<u16>(pics)[j] = static_cast<u16>(rng());
        k.pictures.address = pics + 16 * sizeof(Picture);
        k.turning.address = curve(-2, 2); k.size.address = curve(0.5f, 3);
    }
    const u32 parts = take(sizeof(Particle) * u32(count + 1)), rows = take(sizeof(Row) * u32(count + 1));
    Particle* ps = x32::gp<Particle>(parts);
    for (int i = 0; i < count; ++i) {
        Particle& p = ps[i];
        p.place = vec(2000); p.start = vec(2000); p.direction = vec(1); p.secondDirection = vec(1);
        p.life = chance(30) ? 0.0f : num(1, 20); p.age = num(0, 1) * p.life + (chance(10) ? 30.0f : 0.0f);
        p.picture = num(0, 10); p.pictureStart = num(0, 4); p.nextPicture = num(0, 10); p.pictureShare = num(0, 2);
        p.cameraShare = num(0, 1); p.windShare = num(0, 1); p.angle = num(-3, 3); p.turnShare = num(-1, 1); p.size = num(0.1f, 9); p.opacity = num(0, 1);
        if (chance(10)) p.light.address = take(sizeof(SpriteLight));
        p.kind.address = kind[rng() % w.kinds];
        p.emitter.address = emitter[rng() % emitters];
    }
    Row* rs = x32::gp<Row>(rows);
    for (int i = 0; i < count; ++i) rs[i] = {static_cast<u16>(i), 0, 0.0f};
    std::shuffle(rs, rs + count, rng);
    w.store = {ps, rs, count, g_view, num(0.5f, 2), vec(3), &g_camera->inverseWorld, !chance(4)};
    return w;
}

// ---- the result of one run: all memory + the stand-ins' state
struct Result { std::vector<u8> memory; u32 random, viewMade; std::vector<u32> lights; int total; };
static std::vector<u8> snapshot() { return std::vector<u8>(g_base, g_base + g_top); }
static void restore(const std::vector<u8>& m) { std::memcpy(g_base, m.data(), m.size()); }
static Result result(int total) { return {snapshot(), g_random, g_viewMade, g_lightLog, total}; }
#if defined(_MSC_VER)
static bool sameBytes(const std::vector<u8>& a, const std::vector<u8>& b) { return a == b; }
#else   // g++ orders the operands of + and * as it likes, once per copy of the code: of two NaNs either one's sign and payload stays. A NaN equals a NaN here
static bool sameBytes(const std::vector<u8>& a, const std::vector<u8>& b) {
    if (a.size() != b.size()) return false;
    const auto nan = [](u32 v) { return (v & 0x7FFFFFFFu) > 0x7F800000u; };
    for (size_t i = 0; i + 4 <= a.size(); i += 4) { u32 x, y; std::memcpy(&x, &a[i], 4); std::memcpy(&y, &b[i], 4); if (x != y && !(nan(x) && nan(y))) return false; }
    return true;
}
#endif
static bool same(const Result& a, const Result& b) { return sameBytes(a.memory, b.memory) && a.random == b.random && a.viewMade == b.viewMade && a.lights == b.lights && a.total == b.total; }

static std::vector<Prepared> g_scratch;
static auto ours = [](const SpriteKind&) { return true; };
static auto view = [] { viewOfCamera(*g_camera); };
// the fallback needs the store's scale and wind: kept here for the lambdas
static const Store* g_store;
static int oldCall(Particle& p, float share) { return int(original::emit(*p.kind.get(), p, share, *g_store->view, g_store->scale, g_store->wind)); }

using Phases = int (*)(const Store&);
static int phases(const Store& s, bool helpers) {
    g_store = &s;
    if (g_scratch.size() < size_t(s.count) + 1) g_scratch.resize(size_t(s.count) + 1);
    return draw(s, g_scratch.data(), ours, view, oldCall, helpers);
}
// one comparison: the old loop, then the phases on the same start
static bool compare(const World& w, int (*run)(const Store&), int* fallbacks = nullptr) {
    const std::vector<u8> start = snapshot();
    const u32 random = g_random, made = g_viewMade;
    g_lightLog.clear();
    const Result a = result(original::drawStore(w.store));
    restore(start); g_random = random; g_viewMade = made; g_lightLog.clear();
    const int total = run(w.store);
    const Result b = result(total);
    if (fallbacks) for (int i = 0; i < w.store.count; ++i) *fallbacks += g_scratch[i].state == kFallback;
    return same(a, b);
}

// ---- plants, built from the pieces of sprite_jobs.h
struct What { const Store* s; Prepared* q; };
static Prepared g_shared;
static int plantShared(const Store& s) {
    g_store = &s; Prepared* q = g_scratch.data(); What w{&s, q};
    if (!before(s, ours, view)) return -1;
    t_caller = true;
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) {
        const What& w = *static_cast<const What*>(p);
        for (int i = from; i < to; ++i) { prepare(*w.s, i, g_shared); for (volatile int k = 0; k < 30; ++k) {} w.q[i] = g_shared; }
    }, &w);
    const int total = assign(s, q, oldCall);
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) { const What& w = *static_cast<const What*>(p); commitRun(*w.s, w.q, from, to); }, &w);
    t_caller = false;
    return total;
}
static int plantMxcsr(const Store& s) {
    g_store = &s; Prepared* q = g_scratch.data(); What w{&s, q};
    if (!before(s, ours, view)) return -1;
    t_caller = true;
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) {
        const What& w = *static_cast<const What*>(p);
        const unsigned csr = _mm_getcsr(); if (!t_caller) _mm_setcsr(csr | 0x8040);
        prepareRun(*w.s, w.q, from, to);
        _mm_setcsr(csr);
    }, &w);
    const int total = assign(s, q, oldCall);
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) { const What& w = *static_cast<const What*>(p); commitRun(*w.s, w.q, from, to); }, &w);
    t_caller = false;
    return total;
}
static int plantTail(const Store& s) {
    g_store = &s; Prepared* q = g_scratch.data(); What w{&s, q};
    if (!before(s, ours, view)) return -1;
    t_caller = true;
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) { const What& w = *static_cast<const What*>(p); prepareRun(*w.s, w.q, from, to); }, &w);
    const int total = assign(s, q, oldCall);
    jobs::run(s.count - s.count % kSpritesPerRun, kSpritesPerRun, [](void* p, int from, int to) { const What& w = *static_cast<const What*>(p); commitRun(*w.s, w.q, from, to); }, &w);
    t_caller = false;
    return total;
}
static int plantRandom(const Store& s) {                                  // the wrapping random picture stepped on the helpers
    g_store = &s; Prepared* q = g_scratch.data(); What w{&s, q};
    if (!before(s, ours, view)) return -1;
    t_caller = true;
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) {
        const What& w = *static_cast<const What*>(p);
        for (int i = from; i < to; ++i) {
            Prepared& x = w.q[i];
            prepare(*w.s, i, x);
            const Particle& part = w.s->at(i);
            if (x.state != kFallback || part.light) continue;              // only the picture made it fall back: step it here, random number and all
            Particle copy = part;
            advancePicture(&copy);
            const SpriteKind& kind = *part.kind.get();
            const float time = x.share, life = part.life / 100.0f;
            x.look.turn = part.turnShare * kind.turning->areaUntil(time) * kDegree * life + part.angle;
            store3(&x.place, movedPlace(part, kind, w.s->view->towardsCamera, w.s->wind, time, life));
            x.picture = copy.picture; x.nextPicture = copy.nextPicture; x.picturesMove = 1;
            const float opacity = part.opacity * kind.opacity->at(time) * part.emitter->opacity;
            x.look.size = part.size * kind.size->at(time);
            x.look.additive = kind.blend == kAdditive;
            const float fade = nearFadeOf(x.place, x.look.size, w.s->scale, *w.s->inverse);
            if (!kind.inSecondStream && fade * opacity < kNotWorthDrawing) { x.state = kHidden; continue; }
            const float colour[4] = {kind.red->at(time), kind.green->at(time), kind.blue->at(time), 1.0f};
            x.look.colour = packColour(colour, opacity, x.look.additive);
            x.state = kDrawn;
        }
    }, &w);
    const int total = assign(s, q, oldCall);
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) { const What& w = *static_cast<const What*>(p); commitRun(*w.s, w.q, from, to); }, &w);
    t_caller = false;
    return total;
}
static int plantCursor(const Store& s) {                                  // corners' places taken in phase A, in whatever order the helpers come
    g_store = &s; Prepared* q = g_scratch.data(); What w{&s, q};
    if (!before(s, ours, view)) return -1;
    t_caller = true;
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) {
        const What& w = *static_cast<const What*>(p);
        for (int i = from; i < to; ++i) {
            Prepared& x = w.q[i];
            prepare(*w.s, i, x);
            if (x.state != kDrawn) continue;
            SpriteModel& m = *w.s->at(i).emitter->model.get();
            auto* left = reinterpret_cast<volatile long*>(x.second ? &m.secondLeft : &m.quads.left);
            auto* next = reinterpret_cast<volatile long*>(x.second ? &m.secondNext.address : &m.quads.next.address);
            if (_InterlockedDecrement(left) < 0) { _InterlockedIncrement(left); x.state = kFull; continue; }
            x.out = x32::gp<Corner>(static_cast<u32>(_InterlockedExchangeAdd(next, 4 * sizeof(Corner))));
            x.state = 7;                                                   // taken: B leaves it alone
        }
    }, &w);
    int total = 0;
    for (int i = 0; i < s.count; ++i) {
        Prepared& x = q[i];
        if (x.state == 7) { ++total; x.state = kDrawn; continue; }
        if (x.state == kFallback) total += oldCall(s.at(i), x.share);
        else if (x.state == kDrawn) { x.state = kFull; }                    // (not reached: drawn ones were all taken)
    }
    jobs::run(s.count, kSpritesPerRun, [](void* p, int from, int to) { const What& w = *static_cast<const What*>(p); commitRun(*w.s, w.q, from, to); }, &w);
    t_caller = false;
    return total;
}

int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const int helpers = argc > 1 ? atoi(argv[1]) : 7, rounds = argc > 2 ? atoi(argv[2]) : 1;
    const u32 size = 192u << 20;
    for (uintptr_t at = 0x20000000; !g_base && at < 0xC0000000; at += 0x10000000)
        g_base = static_cast<u8*>(VirtualAlloc(reinterpret_cast<void*>(at), size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!g_base) { printf("no memory below 4 GB\n"); return 2; }
    g_top = 0x1000; g_end = size;
    jobs::start(helpers);
    printf("helpers %d, arena %p\n", jobs::helpers(), static_cast<void*>(g_base));

    // 1. the same bytes
    int cases = 0, wrong = 0, fallbacks = 0, sprites = 0, helped = 0;
    const auto check = [&](int count, bool helpersToo) {
        World w = make(count);
        int fb = 0;
        const bool ok = compare(w, [](const Store& s) { return phases(s, false); }, &fb);
        if (!ok && ++wrong <= 5) printf("DIFFERENT (caller alone): %d particles, odd %d\n", count, g_odd);
        ++cases;
        if (helpersToo) {
            const bool ok2 = compare(w, [](const Store& s) { return phases(s, true); });
            for (int i = 0; i < count; ++i) helped += g_scratch[i].helped;
            if (!ok2 && ++wrong <= 5) printf("DIFFERENT (helpers): %d particles, odd %d\n", count, g_odd);
            ++cases;
        }
        fallbacks += fb; sprites += count;
    };
    for (int r = 0; r < rounds; ++r)
        for (g_odd = 0; g_odd < 3; ++g_odd) {
            for (int count = 0; count <= 300; ++count) check(count, true);
            for (int count = 301; count <= 3000; count += 1 + int(rng() % 37)) check(count, true);
            for (int k = 0; k < 150; ++k) check(int(rng() % 3001), true);
        }
    printf("same bytes: %d runs (%d sprites, %.1f %% fallbacks, %d prepared by helpers), %d different\n", cases, sprites, 100.0 * fallbacks / std::max(sprites, 1), helped, wrong);
    // a kind that is not ours: nothing is done
    {
        g_odd = 0; World w = make(500); g_store = &w.store;
        const std::vector<u8> start = snapshot();
        if (g_scratch.size() < 501) g_scratch.resize(501);
        const int r = draw(w.store, g_scratch.data(), [](const SpriteKind&) { return false; }, view, oldCall, true);
        const bool untouched = r == -1 && snapshot() == start;
        printf("a kind that is not ours: %s\n", untouched ? "not taken, nothing written" : "WRONG");
        if (!untouched) ++wrong;
    }
    // the jobs pool busy (another thread's piece): -2, and the old loop after it ends as the old loop alone
    {
        static std::atomic<bool> hold{true};
        g_odd = 0; World w = make(2500); g_store = &w.store;
        if (g_scratch.size() < 2501) g_scratch.resize(2501);
        const std::vector<u8> start = snapshot();
        const u32 random = g_random, made = g_viewMade;
        g_lightLog.clear();
        const Result a = result(original::drawStore(w.store));
        restore(start); g_random = random; g_viewMade = made; g_lightLog.clear();
        const bool opened = jobs::open(1, 1, [](void*, int, int) { while (hold.load()) _mm_pause(); }, nullptr);
        const int r = draw(w.store, g_scratch.data(), ours, view, oldCall, true);
        hold.store(false);
        if (opened) jobs::close();
        const int total = r == -2 ? original::drawStore(w.store) : -99;
        const bool ok = opened && r == -2 && same(a, result(total));
        printf("jobs pool busy: %s\n", ok ? "not taken (-2), the old loop after it gives the same bytes" : "WRONG");
        if (!ok) ++wrong;
    }
    // 2. the plants
    const auto plant = [&](const char* name, Phases f, int odd) {
        int caught = 0;
        for (int r = 0; r < 200; ++r) {
            g_odd = odd;
            World w = make((1500 + int(rng() % 1500)) | 1);
            if (g_scratch.size() < size_t(w.store.count) + 1) g_scratch.resize(size_t(w.store.count) + 1);
            caught += !compare(w, f);
        }
        printf("plant %s: caught in %d of 200 stores\n", name, caught);
        return caught;
    };
    const int c1 = plant("shared scratch (race between helpers)", plantShared, 0);
    const int c2 = plant("helpers with FTZ/DAZ", plantMxcsr, 1);
    const int c3 = plant("last partial run of phase C left out", plantTail, 0);
    const int c4 = plant("random picture stepped on the helpers", plantRandom, 0);
    const int c5 = plant("corners' places taken in phase A", plantCursor, 0);
    // 3. cost
    printf("%8s %10s %12s %12s %12s\n", "sprites", "old_us", "phases_caller", "phases_helpers", "helpers_cold");
    g_odd = 0;
    for (int count : {256, 512, 1024, 2048, 4096, 10000}) {
        World w = make(count);
        w.store.nativePictures = true;
        const std::vector<u8> start = snapshot();
        double t[4] = {1e18, 1e18, 1e18, 1e18};
        for (int mode = 0; mode < 4; ++mode)
            for (int k = 0; k < 31; ++k) {
                restore(start);
                if (mode == 3) { const double end = now() + 500; while (now() < end) _mm_pause(); }
                const double st = now();
                if (mode == 0) original::drawStore(w.store); else phases(w.store, mode >= 2);
                t[mode] = std::min(t[mode], now() - st);
            }
        int fb = 0; for (int i = 0; i < count; ++i) fb += g_scratch[i].state == kFallback;
        printf("%8d %10.1f %12.1f %12.1f %12.1f   (%.0f %% fallbacks)\n", count, t[0], t[1], t[2], t[3], 100.0 * fb / count);
    }
    const bool pass = wrong == 0 && helped > 0 && c1 > 0 && c2 > 0 && c3 > 0 && c4 > 0 && c5 > 0;
    printf("%s\n", pass ? "PASS" : "FAIL");
    return pass ? 0 : 1;
}
