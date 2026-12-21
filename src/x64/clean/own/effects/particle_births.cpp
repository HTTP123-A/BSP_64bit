// particle_births.cpp - where and how fast new particles and emitters begin (cone, sphere, area), and the pool of a model's flying emitters.
#include "particle_model.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects {
// ---- a flying emitter
const Matrix& FlyingEmitter::space() const {
    if (kind->parent) return matrix;
    return model->isLocal ? model->local : model->world();
}
void FlyingEmitter::begin(ParticleModel* owner, EmitterKind* newKind, float time, Vec3 inheritedFrom) {
    setRef(model, owner);
    setRef(kind, newKind);
    born = time;
    age = 0.0f;
    unknown40 = unknown44 = 0;
    velocity = {0, 0, 0};
    inheritedVelocity = inheritedFrom;
    opacity = 1.0f;                                                       // 0xAFE1A0 leaves the speed, vertical and wind shares as they are
    std::memset(particlesLeft, 0, sizeof(particlesLeft));
    std::memset(emittersLeft, 0, sizeof(emittersLeft));
}
namespace {
Vec3 turned(const FlyingEmitter& from, Vec3 local) { return from.space().turn().apply(local); }

// ---- the three ways
Vec3* startFromCone(ConeKind* kind, const FlyingEmitter* from, Vec3* place, Vec3* velocity) {
    const float share = from->share(), widest = kind->angle->at(share) * kDegree;
    const float around = randomFraction() * kFullTurn, away = widest == 0.0f ? 0.0f : randomFraction() * widest;
    const Vec3 way = turned(*from, {std::sin(around) * std::sin(away), std::cos(away), std::cos(around) * std::sin(away)});
    const float outer = widest == 0.0f ? 0.0f : away / widest, inner = 1.0f - outer;
    *place = from->place + way * (kind->innerRadius->at(share) * inner + kind->outerRadius->at(share) * outer);
    *velocity = way * (kind->innerSpeed->at(share) * inner + kind->outerSpeed->at(share) * outer);
    return velocity;
}
Vec3* startFromSphere(SphereKind* kind, const FlyingEmitter* from, Vec3* place, Vec3* velocity) {
    const float share = from->share();
    const float height = 2.0f * randomFraction() - 1.0f, around = randomFraction() * kFullTurn - 0.5f * kFullTurn, flat = std::sqrt(1.0f - height * height);
    const Vec3 way{std::cos(around) * flat, height, std::sin(around) * flat};
    const float inner = kind->innerRadius->at(share), outer = kind->outerRadius->at(share);
    const float gap = outer - inner;                                   // the exe asks for a chance only when the gap is not exactly 0 (not a number too)
    *place = from->place + way * ((gap == 0.0f ? 0.0f : randomFraction() * gap) + inner);
    *velocity = way * kind->newSpeed->at(share);
    return velocity;
}
Vec3* startFromArea(AreaKind* kind, const FlyingEmitter* from, Vec3* place, Vec3* velocity) {
    const float share = from->share(), radius = kind->radius->at(share);
    const float part = randomFraction(), around = randomFraction() * kFullTurn;
    const float turns = kind->angleOverRadius->at(part * 100.0f) / 360.0f;
    const float away = turns * kFullTurn;
    const Vec3 outwards{std::cos(around), 0.0f, std::sin(around)};
    const Vec3 way = turned(*from, {std::sin(away) * outwards.x, std::cos(away), std::sin(away) * outwards.z});
    *place = from->place + outwards * radius * std::sqrt(part);
    const float speedShare = kind->speedOverRadius->at(part * 100.0f);
    *velocity = way * kind->newSpeed->at(share) * speedShare;
    return velocity;
}

// ---- the first emitter of a kind
FlyingEmitter* constructEmitter(FlyingEmitter* emitter, ParticleModel* model, EmitterKind* kind, float time) {   // 0xAFE0A0: as begin, but the
    emitter->begin(model, kind, time, emitter->inheritedVelocity);       // three shares start at 1 and the inherited velocity stays
    emitter->speedShare = emitter->verticalShare = emitter->windShare = 1.0f;
    return emitter;
}
FlyingEmitter* newEmitter(EmitterKind* kind, ParticleModel* model, float time) {
    auto* emitter = static_cast<FlyingEmitter*>(allocate(sizeof(FlyingEmitter)));
    std::memset(static_cast<void*>(emitter), 0, sizeof(*emitter));
    return constructEmitter(emitter, model, kind, time);
}

// ---- one that is set free by another
// the place between the last step and this one: part = 1 at the end of the step
void startFrom(const FlyingEmitter* from, Vec3* place, Vec3* velocity, Matrix* matrix, s32 /*number*/, float part) {
    constexpr int kStart = 4;
    callVirtual(from->kind.get(), kStart, {from, place, velocity, matrix});
    *place += (from->place - from->before) * (part - 1.0f);
}
void begin(FlyingEmitter* emitter, ParticleModel* model, EmitterKind* kind, float time, const Vec3* inherited) { emitter->begin(model, kind, time, *inherited); }
const Matrix* spaceOf(const FlyingEmitter* emitter) { return &emitter->space(); }
FlyingEmitter* constructEmpty(FlyingEmitter* emitter) {
    emitter->kind.address = emitter->model.address = 0;
    emitter->opacity = 1.0f;
    return emitter;
}
FlyingEmitter* copyEmitter(FlyingEmitter* to, const FlyingEmitter* from) { return static_cast<FlyingEmitter*>(std::memcpy(static_cast<void*>(to), from, sizeof(*to))); }
Vec3* placeOfModel(const ParticleModel* model, Vec3* out) {
    *out = model->isLocal ? model->local.place.v : model->world().place.v;
    return out;
}
}  // namespace

// ---- the pool
void EmitterPool::construct(ParticleModel* owner, s32 most) {
    setRef(model, owner);
    order = {};
    places = {};
    order.make(most);
    places.make(most);
    for (s32 i = 0; i < most; ++i) {
        order[i] = static_cast<u8>(i);
        constructEmpty(&places[i]);
    }
    count = 0;
}
void EmitterPool::append(const FlyingEmitter& emitter) {
    if (room() <= 0) return;
    copyEmitter(&next(), &emitter);
    ++count;
}
s32 EmitterPool::setFree(ParticleModel* owner, EmitterKind* kind, const FlyingEmitter* from, float wanted, float time) {
    // as AFD440: the whole part of wanted, at most the room; the place in the last step is i times one step of that number; the start
    // is worked out in locals and then copied; a full pool ends the loop
    s32 number = static_cast<s32>(std::floor(wanted));
    if (number <= 0) return 0;
    number = std::min(number, room());
    const float step = 1.0f / static_cast<float>(number);
    s32 made = 0;
    for (s32 i = 0; i < number && count < order.count; ++i) {
        FlyingEmitter& e = next();
        e.begin(owner, kind, time, owner->velocity);
        e.life = randomValue(kind->life.get());
        e.sharePerSecond = static_cast<float>(100.0 / e.life);
        Vec3 place, velocity;
        Matrix matrix;
        startFrom(from, &place, &velocity, &matrix, i, static_cast<float>(i) * step);
        e.before = place;
        e.start = e.before;
        e.place = e.start;
        e.ownVelocity = velocity;
        e.matrix = matrix;
        e.speedShare = randomFactor(kind->speed.get());
        e.verticalShare = randomFactor(kind->verticalSpeed.get());
        e.windShare = randomFactor(kind->wind.get());
        ++count;
        ++made;
    }
    return made;
}

namespace {
EmitterPool* constructPool(EmitterPool* pool, ParticleModel* model, s32 most) { pool->construct(model, most); return pool; }
void destroyPool(EmitterPool* pool) { pool->destroy(); }
void append(EmitterPool* pool, const FlyingEmitter* emitter) { pool->append(*emitter); }
s32 setFree(EmitterPool* pool, ParticleModel* model, EmitterKind* kind, const FlyingEmitter* from, float wanted, float time, u32) { return pool->setFree(model, kind, from, wanted, time); }
void makeOrder(CountedArray<u8>* order, s32 wanted) { order->make(wanted); }
void endOrder(CountedArray<u8>* order) { order->end(); }
void makePlaces(CountedArray<FlyingEmitter>* places, s32 wanted) {
    places->make(wanted);
    for (s32 i = 0; i < wanted; ++i) constructEmpty(&(*places)[i]);
}
void endPlaces(CountedArray<FlyingEmitter>* places) { places->end(); }

x32::Rep rows[] = {
    {0xAFCF50, "particle_births", "copyEmitter", GAME_MEMBER(copyEmitter)},
    {0xAFD0F0, "particle_births", "endOrder", GAME_MEMBER(endOrder)},
    {0xAFD130, "particle_births", "makeOrder", GAME_MEMBER(makeOrder)},
    {0xAFD1E0, "particle_births", "endPlaces", GAME_MEMBER(endPlaces)},
    {0xAFD220, "particle_births", "makePlaces", GAME_MEMBER(makePlaces)},
    {0xAFD2E0, "particle_births", "constructPool", GAME_MEMBER(constructPool)},
    {0xAFD370, "particle_births", "destroyPool", GAME_MEMBER(destroyPool)},
    {0xAFD410, "particle_births", "append", GAME_MEMBER(append)},
    {0xAFD440, "particle_births", "setFree", GAME_MEMBER(setFree)},
    {0xAFDA80, "particle_births", "spaceOf", GAME_MEMBER(spaceOf)},
    {0xAFDAC0, "particle_births", "constructEmpty", GAME_MEMBER(constructEmpty)},
    {0xAFDBF0, "particle_births", "startFrom", GAME_MEMBER(startFrom)},
    {0xAFE030, "particle_births", "placeOfModel", GAME_MEMBER(placeOfModel)},
    {0xAFE0A0, "particle_births", "constructEmitter", GAME_MEMBER(constructEmitter)},
    {0xAFE1A0, "particle_births", "begin", GAME_MEMBER(begin)},
    {0xB01CE0, "particle_births", "newAreaEmitter", GAME_MEMBER(newEmitter)},
    {0xB01EC0, "particle_births", "startFromArea", GAME_MEMBER(startFromArea)},
    {0xB02BC0, "particle_births", "newSphereEmitter", GAME_MEMBER(newEmitter)},
    {0xB02CE0, "particle_births", "startFromSphere", GAME_MEMBER(startFromSphere)},
    {0xB03970, "particle_births", "newConeEmitter", GAME_MEMBER(newEmitter)},
    {0xB03B60, "particle_births", "startFromCone", GAME_MEMBER(startFromCone)},
};
extern "C" const x32::Fn k3a_00AFD2E0 = GAME_MEMBER(constructPool); extern "C" void k3_00AFD2E0(x32::Cpu& c) { k3a_00AFD2E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
