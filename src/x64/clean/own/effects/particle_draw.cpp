// particle_draw.cpp - streaks and pictures on the water: four corners each in the vertex buffer of the model. Standing pictures are drawn by the module effect_cpp.
#include "particle_model.h"
#include "../exe/addresses.h"
#include "../shared/owners.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
namespace {

struct Look { u32 colour; bool isAdditive; const Picture *now, *next; float pictureMix; };
u32 packed(Vec3 colour, float opacity, bool isAdditive) {
    const auto byteOf = [](float v) { return static_cast<u32>(std::clamp(v, 0.0f, 255.0f)); };
    const float scale = opacity * 255.0f;
    return (isAdditive ? 1u : byteOf(scale)) << 24 | byteOf(colour.x * scale) << 16 | byteOf(colour.y * scale) << 8 | byteOf(colour.z * scale);
}
// guard: B06A90 gives a number below 0 for a wanted one before the series, and one behind the list for a series that names more pictures than it has
const Picture* pictureOf(const ParticleKind& kind, float number) {
    return &kind.pictures[std::clamp(kind.pictureNumber(static_cast<s32>(std::floor(number))), 0, kind.pictures.count - 1)];
}
// ---- water in the light of the scene ("Param SceneLight 1" of a particle file; 25.12). The game's particles have no light: the shader takes the colour of the file as
// it is, by day, in a storm and in a flash. Thrown water was therefore as white under a black sky as at noon, brighter than the foam it fell on, and looked
// like smoke. The sea lights its foam as a matt white surface under the sun and the sky (ocean_v5_game.hlsl v5FoamLight); so is this: the share of the file's
// colour that a white surface has in the scene's light, 1 at the most (a clear day).
struct SceneLights {                                                      // of the game object; as generated_effects/h8023b0_types.h, where the rain takes them from
    struct Ambient { u8 unknown00[0x18]; float colour[4]; };
    struct Sun { u8 unknown00[0x184]; float diffuse[4]; };
    u8 unknown0000[0x19F4];
    Ref<Ambient> ambient;
    Ref<Sun> sun;
};
static_assert(offsetof(SceneLights, ambient) == 0x19F4 && offsetof(SceneLights, sun) == 0x19F8);
constexpr float kOfAmbient = 1.0f, kOfSun = 0.35f;                        // measured against the foam beside it (tools/visuals/bow_judge.py)
Vec3 sceneLight() {
    const SceneLights* const scene = owners::game<Ref<SceneLights>>().get();
    if (!scene || !scene->ambient) return {1.0f, 1.0f, 1.0f};
    const auto part = [scene](int i) {
        const float light = kOfAmbient * scene->ambient->colour[i] + (scene->sun ? kOfSun * scene->sun->diffuse[i] : 0.0f);
        return std::isfinite(light) ? std::clamp(light, 0.0f, 1.0f) : 1.0f;
    };
    return {part(0), part(1), part(2)};
}
bool findLook(const ParticleKind& kind, Particle& p, float share, Look& look) {                                              // false: not to be seen
    if (kind.isAnimated) callFloat(exe::fn::effects::nextPictures, &p);
    const float opacity = kind.opacity->at(share) * p.opacityShare * p.layer->opacity;
    if (opacity < kFaintest || kind.pictures.isEmpty()) return false;
    look.isAdditive = kind.isAdditive == 1;
    Vec3 colour{kind.red->at(share), kind.green->at(share), kind.blue->at(share)};
    if (kind.system->takesSceneLight) {
        const Vec3 light = sceneLight();
        colour = {colour.x * light.x, colour.y * light.y, colour.z * light.z};
    }
    look.colour = packed(colour, opacity, look.isAdditive);
    look.now = pictureOf(kind, p.picture);
    look.next = pictureOf(kind, p.nextPicture);
    look.pictureMix = std::fmod(p.picture, 1.0f);
    return true;
}
template <class CORNER> void setPicture(CORNER& corner, const Look& look, bool isRight, bool isBottom) {
    const int u = isRight ? 2 : 0, v = isBottom ? 3 : 1;
    corner.colour = look.colour;
    corner.pictureMix = look.pictureMix;
    corner.u = look.now->half[u]; corner.v = look.now->half[v];
    corner.nextU = look.next->half[u]; corner.nextV = look.next->half[v];
}

// ---- on the water
u32 drawFloating(FloatingKind* kind, Particle* p, float share, u32, const Matrix*, float) {
    if (p->layer->opacity < kFaintest) return 0;
    ParticleModel& model = *p->layer->model.get();
    const float life = p->life / 100.0f;
    p->place = p->start + p->direction * (kind->speed->areaTo(share) * life);
    Look look;
    const bool isSeen = findLook(*kind, *p, share, look);
    if (!isSeen) return 0;
    p->place.y = 0.0f;
    if (model.floatingLeft <= 0) return 0;                                // the game wrote behind its buffer
    if (FloatingCorner* corner = model.nextFloating.get()) {
        constexpr float kHalfTurn = 3.14159274f;
        const float angle = p->angle + life * kind->turning->areaTo(share) * kDegree * p->turnShare, size = kind->size->at(share) * p->sizeShare;
        const float angles[4] = {kHalfTurn, -0.5f * kHalfTurn, 0.5f * kHalfTurn, 0.0f};
        for (int i = 0; i < 4; ++i, ++corner) {
            corner->centre = p->place;
            corner->angle = angle + angles[i];
            corner->size = size;
            setPicture(*corner, look, i == 0 || i == 2, i < 2);
        }
        setRef(model.nextFloating, corner);
    }
    --model.floatingLeft;
    return 1;
}

// ---- streaks
struct Extent { float far, near, left, right; };                          // along the axis and across it, from the place
Extent extentOf(const AxialKind& kind, const Particle& p, float share) {
    const float along = kind.length->at(share) * p.sizeShare, across = kind.width->at(share) * p.sizeShare;
    switch (kind.alignment) {
    case AxialKind::kCentre: return {along, -along, across, -across};
    case AxialKind::kBottom: return {2.0f * along, 0.0f, across, -across};
    case AxialKind::kTop: return {0.0f, -2.0f * along, across, -across};
    default: return {along, 0.0f, across, 0.0f};
    }
}
u32 drawAxial(AxialKind* kind, Particle* p, float share, u32, const Matrix* space, float) {
    constexpr u16 kOne = 0x3C00;
    if (p->layer->opacity < kFaintest) return 0;
    ParticleModel& model = *p->layer->model.get();
    const bool distorts = p->kind->distorts;                               // 122F46F: the particle's own kind, not the one drawing it
    s32& left = distorts ? model.distortingLeft : model.spritesLeft;
    Ref<SpriteCorner>& next = distorts ? model.nextDistorting : model.nextSprite;
    if (left <= 0) return 0;
    const float life = p->life / 100.0f;
    const Vec3 up = space->up.v;
    const auto wayAt = [&](auto value) {                                  // value: the sum of a curve so far, or its value now
        return (p->direction * value(*kind->speed.get()) + up * (value(*kind->verticalSpeed.get()) * p->verticalShare) + wind() * (value(*kind->wind.get()) * p->windShare)) * life;
    };
    p->place = p->start + wayAt([share](const Curve& c) { return c.areaTo(share); });
    Look look;
    if (!findLook(*kind, *p, share, look)) return 0;
    const Vec3 axis = kind->followsWay ? unit(wayAt([share](const Curve& c) { return c.at(share); })) : kind->axis;
    const Extent extent = extentOf(*kind, *p, share);
    SpriteCorner* corner = next.get();
    for (int i = 0; i < 4; ++i, ++corner) {
        corner->centre = p->place;
        corner->angle = 0.0f;
        corner->axis = axis;
        corner->along = i < 2 ? extent.far : extent.near;
        corner->across = i % 2 == 0 ? extent.left : extent.right;
        corner->isStreak = kOne;
        corner->isAdditive = look.isAdditive ? kOne : 0;
        setPicture(*corner, look, i % 2 == 1, i >= 2);
    }
    setRef(next, corner);
    --left;
    return 1;
}

x32::Rep rows[] = {
    {0xB06B10, "particle_draw", "drawAxial", GAME_MEMBER(drawAxial)},
    {0xB08210, "particle_draw", "drawFloating", GAME_MEMBER(drawFloating)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects
