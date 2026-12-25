// plane_trails.cpp - the trails a plane draws behind itself, one step for each picture (7C4DD0):
//   contrails    from the "contrail" points of its model, at most 4: none below 598 m, over the next 300 m they grow from unseen to full
//   tip trails   from the "wingtip" points: vapour while the plane is faster than 200 km/h and its elevator is nearly at the stop. They appear and go
//                gradually, half of the full strength is the most. A film can order them.
// A trail is an effect whose part is a line; how strong the line is drawn is all that changes here. An effect that is let go ends when its line has faded.
#include "own/shared/containers.h"
#include "own/shared/owners.h"
#include "own/shared/vectors.h"
#include "own/exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace planes_plane_trails {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

// ---- the game's objects, the fields used here
using EffectKind = CountedObject;                                            // which effect of the table "Effects"
struct Effect : CountedObject { u8 isStopped, isReleased; };                 // isReleased: nobody needs it any more, it goes when its last part has faded
AT(Effect, isReleased, 0x9);
struct LineNode { u8 unknown000[0x19C]; float opacity; };
AT(LineNode, opacity, 0x19C);
struct TraceLine : CountedObject {                                           // the part of an effect that draws the line
    static constexpr int kSetOpacity = 5;                                    // its virtual function
    u8 unknown08[0x14];
    Ref<LineNode> node;
};
AT(TraceLine, node, 0x1C);
struct Trail { Counted<Effect> effect; Vec3 place; };                        // place: where on the plane it starts
static_assert(sizeof(Trail) == 0x10);
struct TipPoint { Ref<EffectKind> kind; Vec3 place; };
static_assert(sizeof(TipPoint) == 0x10);
struct PlaneClass {
    u8 unknown000[0x560];
    Vector<TipPoint> tips;                                                   // one for each trail in Plane::tipTrails
    u8 unknown570[0x30];                                                     // ? the "contrail" points
    s32 contrailCount;
    Ref<EffectKind> contrailKind;
};
AT(PlaneClass, tips, 0x560); AT(PlaneClass, contrailCount, 0x5A0); AT(PlaneClass, contrailKind, 0x5A4);
constexpr int kMostContrails = 4;
struct Plane {
    u8 unknown000[0x5D];
    u8 isDead, unknown05E[3], isInMovie;
    u8 unknown062[0x66];
    u8 poseIsFresh, unknown0C9[3];
    Matrix world;
    u8 unknown10C[0x42C];
    Ref<PlaneClass> cls;
    u8 unknown53C[0x42E];
    u8 movieShowsTipTrails;                                                  // set by the film's order "wing tip effect: On"
    u8 unknown96B[0x7D];
    float elevator;                                                          // of the pilot's input, -1 .. 1
    u8 unknown9EC[0x60];
    Vector<Trail> tipTrails;
    Trail contrails[kMostContrails];
    u8 unknownA9C[0x80];
    float speed;                                                             // of the flight model, m/s
};
AT(Plane, isDead, 0x5D); AT(Plane, isInMovie, 0x61); AT(Plane, poseIsFresh, 0xC8); AT(Plane, world, 0xCC); AT(Plane, cls, 0x538); AT(Plane, movieShowsTipTrails, 0x96A);
AT(Plane, elevator, 0x9E8); AT(Plane, tipTrails, 0xA4C); AT(Plane, contrails, 0xA5C); AT(Plane, speed, 0xB1C);
struct Game { u8 unknown0000[0x19EC]; Ref<void> effectRoot; };
AT(Game, effectRoot, 0x19EC);

constexpr float kLeastTipSpeedMps = 55.555557f;                              // 200 km/h
constexpr float kLeastTipElevator = 0.9f;
constexpr float kMostTipOpacity = 0.5f;                                      // reached at 1 per second

const Matrix& worldOf(const Plane* p) {
    if (!p->poseIsFresh) callVia<u32>(k3_00414DB0, fn::entity::refreshWorld, p);
    return p->world;
}
Vec3 startOf(const Trail& trail, const Plane* p) {                           // in the world
    const Matrix& world = worldOf(p);
    Vec3 at;
    callVia<u32>(k3_004142E0, fn::ship::showImpact, &trail.place, {&at, &world});   // the game's point times matrix
    return at;
}

// ---- one trail
void begin(Trail& trail, const Plane* p, EffectKind* kind) {
    Matrix at{{{1, 0, 0}, 0}, {{0, 1, 0}, 0}, {{0, 0, 1}, 0}, {startOf(trail, p), 1}};
    Counted<EffectKind> lent{};                                              // the call takes one count of the kind with it
    lent.set(kind);
    Counted<Effect> made;
    const Ref<void> root = owners::game<Ref<Game>>()->effectRoot;
    trail.effect.set(callRegistersVia<Ref<Effect>*>(k3_00868420, fn::effect::startAtMatrix, &made, root, {lent, &at, 0, 0})->get());
    made.set(nullptr);
}
void end(Trail& trail) {                                                     // the line fades away by itself
    Effect* const effect = trail.effect.get();
    callVia<u32>(k3_00867B10, fn::pointEffect::stopAllParts, effect);
    effect->isReleased = 1;
    trail.effect.set(nullptr);
}
class HeldLine {                                                             // the line of an effect, held while this lives; none: false
    Counted<TraceLine> line;
public:
    explicit HeldLine(const Trail& trail) {
        constexpr s32 kTraceLine = 3;                                        // the type of the part (effects/effect_parts.h)
        callVia<u32>(k3_00866E60, fn::effect::childOfKind, trail.effect, {&line, kTraceLine});
    }
    ~HeldLine() { line.set(nullptr); }
    HeldLine(const HeldLine&) = delete;
    HeldLine& operator=(const HeldLine&) = delete;
    explicit operator bool() const { return static_cast<bool>(line); }
    float opacity() const { return line->node->opacity; }
    void setOpacity(float share) { callVirtual(line.get(), TraceLine::kSetOpacity, {share}); }
};
float towards(float goal, float now, float step) {
    if (step > std::fabs(now - goal)) return goal;
    return goal > now ? now + step : now - step;
}

// ---- contrails
void stepContrails(Plane* p) {
    if (p->cls->contrailCount == 0) return;
    const float& lowest = global<float>(var::data::data_E0B044);             // m; from here on they are drawn,
    const float& band = global<float>(var::data::data_E0B048);               // and this much higher in full
    const bool isHighEnough = worldOf(p).place.v.y > lowest;
    for (s32 i = 0; i < p->cls->contrailCount; ++i) {
        Trail& trail = p->contrails[i];
        if (!isHighEnough) {
            if (trail.effect) end(trail);
            continue;
        }
        if (!trail.effect) begin(trail, p, p->cls->contrailKind.get());
        if (!trail.effect) continue;
        trail.effect->isReleased = 0;
        if (HeldLine line(trail); line) {
            const float full = band + lowest;
            const float share = (worldOf(p).place.v.y - lowest) * (1.0f / (full - lowest));
            line.setOpacity(share < 0.0f ? 0.0f : share > 1.0f ? 1.0f : share);
        }
    }
}

// ---- tip trails
bool drawsTipTrails(const Plane* p) {
    if (p->isInMovie && p->movieShowsTipTrails) return true;
    if (p->speed < kLeastTipSpeedMps || std::fabs(p->elevator) < kLeastTipElevator) return false;
    return !p->isDead;
}
EffectKind* tipKind(const PlaneClass* cls, u32 i) {
    if (i >= static_cast<u32>(cls->tips.exactSize())) call(fn::crt::invalidParameter, 0);   // the checked list of the exe's library
    return cls->tips[static_cast<s32>(i)].kind.get();
}
void growTipTrails(Plane* p, float seconds) {
    u32 i = 0;
    p->tipTrails.walkChecked([&](Trail& trail) {
        const u32 tip = i++;
        if (!trail.effect) {
            begin(trail, p, tipKind(p->cls.get(), tip));
            if (!trail.effect) return;
            trail.effect->isReleased = 0;
            if (HeldLine line(trail); line) line.setOpacity(0.0f);
            return;
        }
        if (HeldLine line(trail); line) line.setOpacity(towards(kMostTipOpacity, line.opacity(), seconds));
        else end(trail);
    });
}
void fadeTipTrails(Plane* p, float seconds) {
    p->tipTrails.walkChecked([&](Trail& trail) {
        if (!trail.effect) return;
        HeldLine line(trail);
        if (line) {
            const float opacity = towards(0.0f, line.opacity(), seconds);
            line.setOpacity(opacity);
            if (opacity != 0.0f) return;
        }
        end(trail);
    });
}

// 7C4DD0
void stepTrails(Plane* p, float seconds) {
    stepContrails(p);
    if (drawsTipTrails(p)) growTipTrails(p, seconds);
    else fadeTipTrails(p, seconds);
    const auto follow = [p](const Trail& trail) {
        if (!trail.effect) return;
        const Vec3 at = startOf(trail, p);
        callVia<u32>(k3_004842C0, fn::shot::touchWater, trail.effect, {&at});   // the game's "effect, go to this point"
    };
    p->tipTrails.walkChecked(follow);
    for (const Trail& trail : p->contrails) follow(trail);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::stepEngineEffects), "planes_plane_trails", "stepTrails", GAME_MEMBER(stepTrails)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace planes_plane_trails
