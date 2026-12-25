// sprite_jobs.h - the camera-facing particles (module hot_particle, camera_particles.cpp): their objects, the pure steps of one particle,
// and the drawing of a whole store of them in three phases ([perf] particle_jobs=1, perf_threads.h). Proof: clean/tests/sprite_jobs_test.cpp.
//
// The old loop (particle_layers.cpp ParticleStore::draw -> 0xB09510 emit for every row, farthest first) does per particle: a faint emitter or a
// full stream -> nothing; the place by now (written into the particle); the next pictures (game call 0xB0C8B0, a random number for kinds with
// random pictures when the picture wraps); size and opacity; the near fade (game call 0xB6FCB0 = the camera's cached inverse); too faint -> stop;
// colours; a light -> shineLight (game calls); four corners at the stream's cursor, cursor + 4, room - 1. The particles do not read each other.
//
// Here, for a store of kParallelSprites and more, when every particle is a sprite of ours:
//   0 (caller)  the first particle the old loop would bring to the near fade -> the camera's inverse is made fresh now (that first call)
//   A (helpers) prepare(): everything of one particle that needs no game call, into ITS scratch slot only. A light, or a picture step that
//               is not ours to repeat (another function at 0xB0C8B0, or a random number would be drawn) -> "fallback": the old call, in phase B
//   B (caller)  in row order: fallback -> the old call itself (game calls, random numbers, light, its corners at the live cursor);
//               else a full stream -> nothing; drawn -> it takes the cursor's place (cursor + 4 corners, room - 1)
//   C (helpers) commit(): the particles the old loop would have moved get their place and pictures; the drawn ones write their 4 corners
//               into the place B gave them. Disjoint writes.
// So the particles, the corners, the cursors, the random numbers and the lights end as after the old loop, whoever ran which part.
// The helpers get the caller's MXCSR (jobs.cpp open); all of it is SSE float, no x87.
#pragma once
#include "../hot_entry.h"
#include "../../jobs.h"
#include "../../perf_threads.h"
#include <algorithm>
#include <atomic>
#include <cmath>

namespace hot::sprite {
// a piece of a curve: from + x, x below length. Straight pieces use slope, the others a cubic
struct StraightPiece { float from, to, value, slope, area; };
struct CubicPiece { float from, to, area, cubic, square, slope, value; };
struct Curve {
    enum Kind : u16 { kConstant, kStraight, kCubic };
    u32 unknown00;
    union { float constant; u32 pieces; };
    u16 unknown08, kind;
    template <class Piece> const Piece& pieceAt(float time) const {
        const Piece* piece = x32::gp<Piece>(pieces);
        while (piece->to < time) ++piece;
        return *piece;
    }
    float straightAt(float time) const {
        const StraightPiece& p = pieceAt<StraightPiece>(time);
        return p.value + (time - p.from) * p.slope;
    }
    float cubicAt(float time) const {
        const CubicPiece& p = pieceAt<CubicPiece>(time);
        const float x = time - p.from;
        return x == 0.0f ? p.area : ((p.cubic * x + p.square) * x + p.slope) * x + p.value;   // sic: the wrong field at the start of a piece
    }
    float straightArea(float time) const {
        const StraightPiece& p = pieceAt<StraightPiece>(time);
        const float x = time - p.from;
        return (x * p.slope * 0.5f + p.value) * x + p.area;
    }
    float cubicArea(float time) const {
        const CubicPiece& p = pieceAt<CubicPiece>(time);
        const float x = time - p.from;
        return (((p.cubic * x * 0.25f + p.square / 3.0f) * x + p.slope * 0.5f) * x + p.value) * x + p.area;
    }
    float at(float time) const { return kind == kConstant ? constant : kind == kStraight ? straightAt(time) : cubicAt(time); }
    float areaUntil(float time) const {                                   // sum since the birth: speed -> way
        return kind == kConstant ? constant * time : kind == kStraight ? straightArea(time) : cubicArea(time);
    }
};
AT(Curve, constant, 4); AT(Curve, kind, 0x0A);

struct Picture { u8 unknown00[0x10]; u16 left, top, right, bottom, unknown18[2]; };   // place in the texture, half floats
static_assert(sizeof(Picture) == 28);
struct SpriteKind {
    u8 unknown00[0x2C];
    Ref<Curve> ownSpeed, cameraSpeed, windSpeed, opacity, red, green, blue, secondSpeed;
    u8 animated, unknown4D[3];
    s32 firstPicture, lastPicture;
    u32 unknown58;
    Ref<Curve> pictureSpeed;
    u8 unknown60, randomPictures, picturesRepeat, unknown63[2], inSecondStream, unknown66[2];
    Ref<Picture> pictures;
    u8 unknown6C[0x10];
    u32 blend;
    u32 unknown80;
    Ref<Curve> turning, size;
};
AT(SpriteKind, secondSpeed, 0x48); AT(SpriteKind, firstPicture, 0x50); AT(SpriteKind, pictureSpeed, 0x5C); AT(SpriteKind, randomPictures, 0x61);
AT(SpriteKind, picturesRepeat, 0x62); AT(SpriteKind, inSecondStream, 0x65); AT(SpriteKind, pictures, 0x68); AT(SpriteKind, blend, 0x7C); AT(SpriteKind, turning, 0x84);
constexpr u32 kAdditive = 1;

struct Corner {
    Vec3 centre;
    float angle;
    u32 colour;
    float one[3], pictureMix;
    u16 u, v, nextU, nextV;
    float size, turn;
    u16 zero, additive;
};
static_assert(sizeof(Corner) == 0x38);
struct QuadStream { s32 left; u32 unknown04; Ref<Corner> next; };
struct SpriteModel : Node {
    u8 unknown14C[0x64];
    u8 moves, unknown1B1[7];
    QuadStream quads;
    u8 unknown1C4[0x8];
    s32 secondLeft;
    Ref<Corner> secondNext;
    s32 roomIn(bool second) const { return second ? secondLeft : quads.left; }   // sprites the stream still takes
    Corner* takeQuad(bool second) {                                       // the next sprite's 4 corners in the stream; the stream moves on
        Ref<Corner>& next = second ? secondNext : quads.next;
        Corner* const corners = next.get();
        next.address += 4 * sizeof(Corner);
        --(second ? secondLeft : quads.left);
        return corners;
    }
};
AT(SpriteModel, moves, 0x1B0); AT(SpriteModel, quads, 0x1B8); AT(SpriteModel, secondLeft, 0x1CC); AT(SpriteModel, secondNext, 0x1D0);
struct SpriteLight : Node { u8 unknown14C[0xA0]; Vec3 at; float radius; };
AT(SpriteLight, at, 0x1EC);
struct Emitter { u8 unknown00[8]; Ref<SpriteModel> model; u8 unknown0C[0x18]; float opacity; };
AT(Emitter, opacity, 0x24);
struct Particle {
    Vec3 place, start, direction, secondDirection;
    float picture, pictureStart, nextPicture, pictureShare, age, life, cameraShare, windShare, angle, turnShare, size, opacity;
    Ref<SpriteLight> light;
    Ref<SpriteKind> kind;
    Ref<Emitter> emitter;
};
AT(Particle, picture, 0x30); AT(Particle, age, 0x40); AT(Particle, light, 0x60); AT(Particle, kind, 0x64); static_assert(sizeof(Particle) == 0x6C);
struct ViewAxis { u8 unknown00[0x10]; Vec3 towardsCamera; };
struct Scenery { u8 unknown00[0x1C]; Ref<Camera> camera; };
struct Row { u16 place, unused02; float depth; };                         // particle_model.h ParticleRow: the order of the store
static_assert(sizeof(Row) == 8);

constexpr float kPi = 3.14159274f, kDegree = kPi / 180.0f, kFaintest = 0.004f, kNotWorthDrawing = 0.007f, kSmallestLight = 0.01f;
constexpr u16 kHalfFloatOneBits = 0x3C00;                               // 1.0 as a half float

inline const Picture& pictureAt(const SpriteKind& kind, float number) {
    s32 index = static_cast<s32>(std::floor(number));
    const s32 count = kind.lastPicture - kind.firstPicture + 1;
    if (!kind.picturesRepeat) index = index < kind.firstPicture ? kind.firstPicture : std::min(index, kind.lastPicture);
    else index = count > 0 ? (index - kind.firstPicture) % count + kind.firstPicture : kind.firstPicture;
    return kind.pictures[std::clamp(index, kind.firstPicture, std::max(kind.firstPicture, kind.lastPicture))];  // memreview: a series that runs backwards (AnimPlaySpeed below 0) gives numbers before its first one; as particle_draw.cpp pictureOf
}
// the place by now; wind = the game's wind (exe var effects::wind)
inline __m128 movedPlace(const Particle& p, const SpriteKind& kind, const Vec3& towardsCamera, const Vec3& wind, float time, float life) {
    const auto way = [&](const Ref<Curve>& speed, float share) { return splat(speed->areaUntil(time) * life * share); };
    __m128 place = _mm_add_ps(load3(&p.start), _mm_mul_ps(load3(&p.direction), way(kind.ownSpeed, 1.0f)));
    place = _mm_add_ps(place, _mm_mul_ps(load3(&towardsCamera), way(kind.cameraSpeed, p.cameraShare)));
    place = _mm_add_ps(place, _mm_mul_ps(load3(&wind), way(kind.windSpeed, p.windShare)));
    if (kind.secondSpeed) place = _mm_add_ps(place, _mm_mul_ps(load3(&p.secondDirection), way(kind.secondSpeed, 1.0f)));
    return place;
}
// a particle that fills the screen is not drawn: 1 far away .. 0; inverse = the particle camera's view (B6FCB0)
inline float nearFadeOf(const Vec3& place, float size, float scale, const Matrix& inverse) {
    const float clear = 1.0f - limit(size * scale / depthOf(place, inverse));
    return clear * clear;
}
inline u32 packColour(const float (&colour)[4], float opacity, bool additive) {
    const auto byte = [](float v) { return static_cast<u32>(static_cast<s32>(v < 0.0f ? 0.0f : v > 255.0f ? 255.0f : v)); };
    const float scale = opacity * 255.0f;
    return byte(colour[2] * scale) | byte(colour[1] * scale) << 8 | byte(colour[0] * scale) << 16 | (additive ? 1u : byte(scale)) << 24;
}
struct Look { float size, turn; u32 colour; bool additive; };
inline void writeCorners(Corner* corners, const Particle& p, const SpriteKind& kind, const Look& look) {
    const Picture &now = pictureAt(kind, p.picture), &next = pictureAt(kind, p.nextPicture);
    const float mix = std::fmod(p.picture, 1.0f);
    constexpr float kAngle[4] = {-0.75f * kPi, -0.25f * kPi, 0.75f * kPi, 0.25f * kPi};
    for (int i = 0; i < 4; ++i) {
        const bool right = i & 1, top = i & 2;
        corners[i] = {p.place, look.turn + kAngle[i], look.colour, {1.0f, 1.0f, 1.0f}, mix,
                      right ? now.right : now.left, top ? now.top : now.bottom, right ? next.right : next.left, top ? next.top : next.bottom,
                      look.size, look.turn, 0, look.additive ? kHalfFloatOneBits : u16(0)};
    }
}

// ---- the next pictures as effect_cpp's row of 0xB0C8B0 makes them (src/game/effects/effect/cpp/curve.h advancePicture), the same
// operations in the same order. false = a random number would be drawn (random pictures, the picture wraps): that one stays the game's.
inline float wholePart(float v) { return v < 8388608.0f && v > -8388608.0f ? static_cast<float>(static_cast<int32_t>(v)) : v; }   // towards 0
inline float fraction(float v) { return v - wholePart(v); }
inline bool nextPictures(const Particle& p, const SpriteKind& kind, float& picture, float& nextPicture) {
    if (!kind.animated) return true;
    const float before = p.picture, exact = p.age * 100.0f / p.life, share = exact < 100.0f ? exact : 100.0f;
    const float now = kind.pictureSpeed->areaUntil(share) * (p.life / 100.0f) * p.pictureShare + p.pictureStart;
    if (!kind.randomPictures) {
        picture = now;
        nextPicture = now + 1.0f;
        return true;
    }
    const float step = now - before;
    if (fraction(now) + step > 1.0f) return false;
    picture = now;
    nextPicture = p.nextPicture;
    return true;
}

// ---- one store in three phases
enum State : u8 { kFaint, kFallback, kHidden, kDrawn, kFull };          // kFull: B found its stream full, the old loop would not touch it
struct Prepared {                                                         // one particle's scratch, written by the job of that particle only
    Vec3 place;
    float picture, nextPicture, share;
    Look look;
    Corner* out;                                                          // B: where its 4 corners go
    u8 state, second, picturesMove, helped;
};
struct Store {
    Particle* particles;
    const Row* rows;
    int count;
    const ViewAxis* view;                                                 // drawStore's space matrix: towardsCamera at +10h
    float scale;
    Vec3 wind;                                                            // copied by the caller (nobody writes it during the store)
    const Matrix* inverse;                                                // the particle camera's view, fresh before phase A
    bool nativePictures;                                                  // 0xB0C8B0 is effect_cpp's advancePicture, nobody wraps it
    Particle& at(int i) const { return particles[rows[i].place]; }
};
inline constexpr int kParallelSprites = 1024;                            // fewer: the old loop (sprite_jobs_test cost table)
inline constexpr int kSpritesPerRun = 128;
inline thread_local bool t_caller = false;                                // the thread that drives a store (for the cost line: did helpers take part)

// MT_JOB_BEGIN sprite_prepare  (runs on the jobs helpers; calls only the pure functions above: Curve, movedPlace, nextPictures, nearFadeOf, packColour)
// A: one particle, no game call, no write but q
inline void prepare(const Store& s, int i, Prepared& q) {
    const Particle& p = s.at(i);
    const Emitter& emitter = *p.emitter.get();
    q.share = std::min(p.age * 100.0f / p.life, 100.0f);                 // as particle_model.h Particle::share() hands it to 0xB09510
    q.picturesMove = 0;
    q.helped = !t_caller;
    if (emitter.opacity < kFaintest) { q.state = kFaint; return; }
    const SpriteKind& kind = *p.kind.get();
    q.second = kind.inSecondStream != 0;
    if (p.light) { q.state = kFallback; return; }
    const float time = q.share, life = p.life / 100.0f;
    Look& look = q.look;
    look.turn = p.turnShare * kind.turning->areaUntil(time) * kDegree * life + p.angle;
    store3(&q.place, movedPlace(p, kind, s.view->towardsCamera, s.wind, time, life));
    if (kind.animated) {
        if (!s.nativePictures || !nextPictures(p, kind, q.picture, q.nextPicture)) { q.state = kFallback; return; }
        q.picturesMove = 1;
    }
    const float opacity = p.opacity * kind.opacity->at(time) * emitter.opacity;
    look.size = p.size * kind.size->at(time);
    look.additive = kind.blend == kAdditive;
    const float fade = nearFadeOf(q.place, look.size, s.scale, *s.inverse);
    if (!kind.inSecondStream && fade * opacity < kNotWorthDrawing) { q.state = kHidden; return; }
    const float colour[4] = {kind.red->at(time), kind.green->at(time), kind.blue->at(time), 1.0f};
    look.colour = packColour(colour, opacity, look.additive);
    q.state = kDrawn;
}
inline void prepareRun(const Store& s, Prepared* scratch, int from, int to) {
    for (int i = from; i < to; ++i) prepare(s, i, scratch[i]);
}
// MT_JOB_END sprite_prepare
// B: in row order, on the caller. fallback(particle, share) = the old call of 0xB09510 for that particle; answers what it answers (0 / 1)
template <class Fallback> int assign(const Store& s, Prepared* scratch, Fallback&& fallback, int* helped = nullptr) {
    int total = 0;
    for (int i = 0; i < s.count; ++i) {
        Prepared& q = scratch[i];
        if (helped) *helped += q.helped;
        if (q.state == kFaint) continue;
        Particle& p = s.at(i);
        if (q.state == kFallback) { total += fallback(p, q.share); continue; }
        SpriteModel& model = *p.emitter->model.get();
        if (model.roomIn(q.second) <= 0) { q.state = kFull; continue; }
        if (q.state != kDrawn) continue;
        q.out = model.takeQuad(q.second);
        ++total;
    }
    return total;
}
// MT_JOB_BEGIN sprite_commit  (runs on the jobs helpers; calls only writeCorners / pictureAt above)
// C: one particle: what the old loop wrote into it, and its corners
inline void commit(const Store& s, int i, const Prepared& q) {
    if (q.state != kHidden && q.state != kDrawn) return;
    Particle& p = s.at(i);
    p.place = q.place;
    if (q.picturesMove) { p.picture = q.picture; p.nextPicture = q.nextPicture; }
    if (q.state == kDrawn) writeCorners(q.out, p, *p.kind.get(), q.look);
}
inline void commitRun(const Store& s, const Prepared* scratch, int from, int to) {
    for (int i = from; i < to; ++i) commit(s, i, scratch[i]);
}
// MT_JOB_END sprite_commit
// 0 (caller): ours(kind) = the kind's slot 10 is our emit; view() = the old loop's first call of 0xB6FCB0. false = a particle is not ours: nothing done
template <class Ours, class View> bool before(const Store& s, Ours&& ours, View&& view) {
    bool viewed = false;
    for (int i = 0; i < s.count; ++i) {
        const Particle& p = s.at(i);
        if (!ours(*p.kind.get())) return false;
        if (viewed || p.emitter->opacity < kFaintest) continue;
        if (p.emitter->model->roomIn(p.kind->inSecondStream != 0) > 0) viewed = true;
    }
    if (viewed) view();
    return true;
}
// a phase over runs of kSpritesPerRun on the helpers and the caller: everybody claims the next run from one counter (the caller too, so it never
// waits idle; what a helper has claimed close() waits for). false = the jobs pool is busy (another thread's piece): nothing was done
struct Claims { const Store* s; Prepared* scratch; int runs; std::atomic<int> next{0}; };
template <void (*RUN)(const Store&, Prepared*, int, int)> void claimRuns(Claims& c) {
    for (int r; (r = c.next.fetch_add(1, std::memory_order_relaxed)) < c.runs;)
        RUN(*c.s, c.scratch, r * kSpritesPerRun, std::min((r + 1) * kSpritesPerRun, c.s->count));
}
template <void (*RUN)(const Store&, Prepared*, int, int)> bool onHelpers(const Store& s, Prepared* scratch) {
    Claims c{&s, scratch, (s.count + kSpritesPerRun - 1) / kSpritesPerRun};
    const int wanted = std::min(jobs::helpers(), c.runs - 1);
    if (wanted <= 0) { claimRuns<RUN>(c); return true; }
    if (!jobs::open(wanted, 1, [](void* w, int, int) { claimRuns<RUN>(*static_cast<Claims*>(w)); }, &c)) return false;
    claimRuns<RUN>(c);
    jobs::close();
    return true;
}
inline void commitRunOf(const Store& s, Prepared* scratch, int from, int to) { commitRun(s, scratch, from, to); }
// the whole store; helpers = false: the same phases as plain loops on the caller. -1 = not taken (a particle is not ours), -2 = not taken
// (the jobs pool is busy: the old loop is cheaper than the phases alone; the camera's view may have been made, which the old loop does first anyway),
// else the number drawn
template <class Ours, class View, class Fallback>
int draw(const Store& s, Prepared* scratch, Ours&& ours, View&& view, Fallback&& fallback, bool helpers, int* helped = nullptr) {
    if (!before(s, ours, view)) return -1;
    t_caller = true;
    if (!helpers) prepareRun(s, scratch, 0, s.count);
    else if (!onHelpers<prepareRun>(s, scratch)) { t_caller = false; return -2; }
    const int total = assign(s, scratch, fallback, helped);
    if (!helpers || !onHelpers<commitRunOf>(s, scratch)) commitRun(s, scratch, 0, s.count);
    t_caller = false;
    return total;
}
}  // namespace hot::sprite
