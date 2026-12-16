// camera_particles.cpp (module hot_particle) - one particle that always faces the camera: where it is by now, how it looks, and its four corners in the vertex buffer.
// Every property of a particle kind is a curve over the share of its life (0 .. 100).
#include "../hot_entry.h"
#include "../exe/addresses.h"

namespace {
using namespace hot;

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
AT(SpriteKind, secondSpeed, 0x48); AT(SpriteKind, firstPicture, 0x50); AT(SpriteKind, pictureSpeed, 0x5C); AT(SpriteKind, picturesRepeat, 0x62);
AT(SpriteKind, pictures, 0x68); AT(SpriteKind, blend, 0x7C); AT(SpriteKind, turning, 0x84);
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
};
AT(SpriteModel, moves, 0x1B0); AT(SpriteModel, quads, 0x1B8); AT(SpriteModel, secondLeft, 0x1CC);
struct SpriteLight : Node { u8 unknown14C[0xA0]; Vec3 at; float radius; };
AT(SpriteLight, at, 0x1EC);
struct Emitter { u8 unknown00[8]; Ref<SpriteModel> model; u8 unknown0C[0x18]; float opacity; };
struct Particle {
    Vec3 place, start, direction, secondDirection;
    float picture, pictureStart, nextPicture, pictureShare, age, life, cameraShare, windShare, angle, turnShare, size, opacity;
    Ref<SpriteLight> light;
    Ref<SpriteKind> kind;
    Ref<Emitter> emitter;
};
AT(Particle, picture, 0x30); AT(Particle, light, 0x60); static_assert(sizeof(Particle) == 0x6C);
struct ViewAxis { u8 unknown00[0x10]; Vec3 towardsCamera; };
struct Scenery { u8 unknown00[0x1C]; Ref<Camera> camera; };

constexpr float kPi = 3.14159274f, kDegree = kPi / 180.0f, kFaintest = 0.004f, kNotWorthDrawing = 0.007f, kSmallestLight = 0.01f;
constexpr u16 kHalfFloatOneBits = 0x3C00;                               // 1.0 as a half float

// the two pictures it fades between, and how far it is. Returns the step
float advancePicture(Cpu& c, Particle& p) {
    const SpriteKind& kind = *p.kind.get();
    const float time = std::min(p.age * 100.0f / p.life, 100.0f), before = p.picture;
    const float now = kind.pictureSpeed->areaUntil(time) * (p.life / 100.0f) * p.pictureShare + p.pictureStart;
    p.picture = now;
    if (!kind.randomPictures) {
        p.nextPicture = now + 1.0f;
        return now;
    }
    const float step = now - before;
    if (std::fmod(now, 1.0f) + step > 1.0f) {
        p.picture = p.nextPicture;
        const u32 choice = static_cast<u32>(kind.lastPicture - kind.firstPicture + 1);
        p.nextPicture = std::fmod(p.picture, 1.0f) + static_cast<float>(static_cast<s32>(callGame(c, ::game::exe::fn::random::bits, {}) % choice + kind.firstPicture));
    }
    return step;
}
const Picture& pictureAt(const SpriteKind& kind, float number) {
    s32 index = static_cast<s32>(std::floor(number));
    const s32 count = kind.lastPicture - kind.firstPicture + 1;
    if (!kind.picturesRepeat) index = index < kind.firstPicture ? kind.firstPicture : std::min(index, kind.lastPicture);
    else index = count > 0 ? (index - kind.firstPicture) % count + kind.firstPicture : kind.firstPicture;
    return kind.pictures[index];
}
void moveParticle(Particle& p, const SpriteKind& kind, const Vec3& towardsCamera, float time, float life) {
    const auto way = [&](const Ref<Curve>& speed, float share) { return splat(speed->areaUntil(time) * life * share); };
    __m128 place = _mm_add_ps(load3(&p.start), _mm_mul_ps(load3(&p.direction), way(kind.ownSpeed, 1.0f)));
    place = _mm_add_ps(place, _mm_mul_ps(load3(&towardsCamera), way(kind.cameraSpeed, p.cameraShare)));
    place = _mm_add_ps(place, _mm_mul_ps(load3(&global<Vec3>(::game::exe::var::effects::wind)), way(kind.windSpeed, p.windShare)));
    if (kind.secondSpeed) place = _mm_add_ps(place, _mm_mul_ps(load3(&p.secondDirection), way(kind.secondSpeed, 1.0f)));
    store3(&p.place, place);
}
// a particle that fills the screen is not drawn: 1 far away .. 0
float nearFade(Cpu& c, const Vec3& place, float size, float scale) {
    Camera& camera = *global<Ref<Scenery>>(::game::exe::var::effects::particleWorld)->camera.get();
    if ((camera.flags & kInverseReady) == 0) callGame(c, ::game::exe::fn::cameraInput::viewOfCamera, {}, addressOf(&camera));
    const float clear = 1.0f - limit(size * scale / depthOf(place, camera.inverseWorld));
    return clear * clear;
}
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
u32 packColour(const float (&colour)[4], float opacity, bool additive) {
    const auto byte = [](float v) { return static_cast<u32>(static_cast<s32>(v < 0.0f ? 0.0f : v > 255.0f ? 255.0f : v)); };
    const float scale = opacity * 255.0f;
    return byte(colour[2] * scale) | byte(colour[1] * scale) << 8 | byte(colour[0] * scale) << 16 | (additive ? 1u : byte(scale)) << 24;
}
struct Look { float size, turn; u32 colour; bool additive; };
void writeCorners(Corner* corners, const Particle& p, const SpriteKind& kind, const Look& look) {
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
bool emit(Cpu& c, const SpriteKind& kind, Particle& p, float time, const ViewAxis& view, float scale) {
    const Emitter& emitter = *p.emitter.get();
    SpriteModel& model = *emitter.model.get();
    s32& left = kind.inSecondStream ? model.secondLeft : model.quads.left;
    Ref<Corner>& corners = kind.inSecondStream ? model.secondNext : model.quads.next;
    if (emitter.opacity < kFaintest || left <= 0) return false;

    const float life = p.life / 100.0f;
    moveParticle(p, kind, view.towardsCamera, time, life);
    if (kind.animated) advancePicture(c, p);
    Look look;
    look.size = p.size * kind.size->at(time);
    look.turn = p.turnShare * kind.turning->areaUntil(time) * kDegree * life + p.angle;
    look.additive = kind.blend == kAdditive;
    const float opacity = p.opacity * kind.opacity->at(time) * emitter.opacity;
    if (!kind.inSecondStream && nearFade(c, p.place, look.size, scale) * opacity < kNotWorthDrawing) return false;

    const float colour[4] = {kind.red->at(time), kind.green->at(time), kind.blue->at(time), 1.0f};
    if (p.light) shineLight(c, p, model, colour, look.size);
    look.colour = packColour(colour, opacity, look.additive);
    writeCorners(corners.get(), p, kind, look);
    corners.address += 4 * sizeof(Corner);
    --left;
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
}  // namespace
extern "C" int x64_keep_hot_particle() { return registered; }
