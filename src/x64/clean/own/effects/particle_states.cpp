// particle_states.cpp - the life of one particle, by its kind: its chance values at birth, the way it flies, how large it is, its end.
#include "particle_model.h"

namespace effects {
namespace {
// ---- flying: speed curves are summed over the life so far, so the place does not depend on the steps of time
Vec3 flownWay(const ParticleKind& kind, const Particle& p, float share, Vec3 up) {
    Vec3 way = p.direction * kind.speed->areaTo(share) + up * (kind.verticalSpeed->areaTo(share) * p.verticalShare) + wind() * (kind.wind->areaTo(share) * p.windShare);
    if (kind.inheritedSpeed) way += p.inherited * kind.inheritedSpeed->areaTo(share);
    return way * (p.life / 100.0f);
}
void fly(const ParticleKind& kind, Particle& p, float share, Vec3 up) { p.place = p.start + flownWay(kind, p, share, up); }
void beginLife(const ParticleKind& kind, Particle& p) { p.life = randomValue(kind.life.get()); }
void beginWay(const ParticleKind& kind, Particle& p) {
    p.direction = p.direction * randomFactor(kind.speed.get());
    p.verticalShare = randomFactor(kind.verticalSpeed.get());
    p.windShare = randomFactor(kind.wind.get());
}
float anyPicture(const ParticleKind& kind) {
    // B05C67: an unsigned rest of the number of pictures (a last below the first gives a large number); none at all divided by 0 in
    // the game, here it is the first picture
    const u32 count = static_cast<u32>(kind.lastPicture - kind.firstPicture + 1);
    const u32 bits = call(exe::fn::random::bits, 0);
    return static_cast<float>(static_cast<s32>((count ? bits % count : 0) + static_cast<u32>(kind.firstPicture)));
}
void beginPictures(const ParticleKind& kind, Particle& p) {
    p.pictureShare = randomFactor(kind.pictureSpeed.get());
    p.picture = p.pictureAtStart = kind.startsAnywhere ? anyPicture(kind) : static_cast<float>(kind.firstPicture);
    p.nextPicture = kind.randomPictures ? anyPicture(kind) : p.picture + 1.0f;
}

// ---- streaks and pictures on the water
void beginAxial(AxialKind* kind, Particle* p, FlyingEmitter*) {
    beginLife(*kind, *p);
    beginWay(*kind, *p);
    p->sizeShare = randomFactor(kind->length.get());
    p->opacityShare = randomFactor(kind->opacity.get());
    beginPictures(*kind, *p);
}
void beginFloating(FloatingKind* kind, Particle* p, FlyingEmitter*) {
    beginLife(*kind, *p);
    p->angle = randomValue(kind->angle.get()) * kDegree;
    beginWay(*kind, *p);
    p->turnShare = randomFactor(kind->turning.get());
    p->sizeShare = randomFactor(kind->size.get());
    p->opacityShare = randomFactor(kind->opacity.get());
    beginPictures(*kind, *p);
    ++global<s32>(exe::var::effects::livingFloatings);
}
// the game counts the living particles of each shape (nothing reads the counts; axial ones are only counted down)
template <u32 COUNT> bool endPicture(ParticleKind*, Particle*, u32) {
    --global<s32>(COUNT);
    return true;
}

struct Sphere { Vec3 middle; float radius; };
Sphere* floatingSphere(FloatingKind* kind, Sphere* out, const Particle* p, float share) {
    *out = {p->place, kind->size->at(share) * p->sizeShare * 0.5f};
    return out;
}
Vec3 axisOfStreak(const AxialKind& kind, const Particle& p, float share) {
    if (!kind.followsWay) return kind.axis;
    Vec3 way = p.direction * kind.speed->at(share) + wind() * (kind.wind->at(share) * p.windShare);
    way.y += kind.verticalSpeed->at(share) * p.verticalShare;
    return unit(way * (p.life / 100.0f));
}
Sphere* axialSphere(AxialKind* kind, Sphere* out, const Particle* p, float share) {
    const float along = kind->length->at(share) * p->sizeShare, across = kind->width->at(share) * p->sizeShare;
    Vec3 middle = p->place;
    if (kind->alignment == AxialKind::kBottom) middle += axisOfStreak(*kind, *p, share) * along;
    if (kind->alignment == AxialKind::kTop) middle += axisOfStreak(*kind, *p, share) * -along;
    *out = {middle, std::sqrt(along * along + across * across)};
    return out;
}

// ---- objects: splinters that turn while they fly
Turn aboutX(float a) { const float s = std::sin(a), c = std::cos(a); return {{1, 0, 0}, {0, c, s}, {0, -s, c}}; }
Turn aboutY(float a) { const float s = std::sin(a), c = std::cos(a); return {{c, 0, -s}, {0, 1, 0}, {s, 0, c}}; }
Turn aboutZ(float a) { const float s = std::sin(a), c = std::cos(a); return {{c, s, 0}, {-s, c, 0}, {0, 0, 1}}; }
Matrix* anyTurn(Matrix* out) {
    const float pitch = randomBetween(0.0f, kFullTurn), heading = randomBetween(0.0f, kFullTurn), roll = randomBetween(0.0f, kFullTurn);
    *out = Matrix::of({aboutZ(roll).then(aboutX(pitch)).then(aboutY(heading)), {0, 0, 0}});
    return out;
}
// AF8500, sic: the start matrix is transposed in place at every call, all 16 numbers (so it changes between two from picture to
// picture, and a place in it becomes the fourth column); then start x turn about z x start, as whole 4x4 products (413920)
Matrix* turnObject(Matrix* start, Matrix* out, float angle) {
    auto* m = reinterpret_cast<float(*)[4]>(start);
    for (int i = 0; i < 4; ++i)
        for (int j = i + 1; j < 4; ++j) std::swap(m[i][j], m[j][i]);
    const Matrix turn = Matrix::of({aboutZ(angle), {0, 0, 0}});           // B64780
    *out = start->times(turn).times(*start);
    return out;
}
}  // namespace
Matrix* spaceOfObjects(const FlyingEmitter* from, Matrix* out) {
    *out = from->model->local.times(from->model->startMatrix);           // AF8270: the whole 4x4 product (413920)
    return out;
}
namespace {
u32 moveObject(ObjectKind* kind, Particle* p, float share, u32, const Matrix* space, float) {                                   // answers 0: no corners in a buffer
    constexpr int kSetPlace = 11, kSetLocal = 14;
    if (!p->object) return 0;
    // AF85B0, in its order: the area times pi/180 (a double constant), times the turn share, times the life in percent, plus the start angle
    const float perDegree = static_cast<float>(static_cast<double>(kind->turning->areaTo(share)) * 0.017453292519943295);
    const float angle = perDegree * p->turnShare * (p->life / 100.0f) + p->angle;
    fly(*kind, *p, share, space->up.v);
    Matrix turned;
    SceneNode* node = p->object->node.get();
    callVirtual(node, kSetLocal, {turnObject(p->turnAtStart.get(), &turned, angle)});
    callVirtual(p->object->node.get(), kSetPlace, {&p->place});          // AF88D2: the object and its node are read again after the first call
    return 0;
}
}  // namespace
SceneNode* newLight(const SystemKind& system) {
    const Guard guard(sceneLock());
    void* memory = call<void*>(exe::fn::effects::newLight, 0);
    if (!memory) return nullptr;
    const OwnedString name(std::string("dynamic_light_").append(system.name.view()));
    return call<SceneNode*>(exe::fn::effects::lightConstruct, memory, {&name});
}
namespace {
void beginModel(const ObjectKind& kind, Particle& p, const FlyingEmitter& from) {
    constexpr int kMakeInstance = 2;
    p.object.address = p.turnAtStart.address = 0;
    if (kind.models.isEmpty()) return;
    // AF94D3: truncated. Guard: a random number that rounds up to the end takes the last one, and a model that could not be loaded gives no object
    const s32 number = static_cast<s32>(randomBetween(0.0f, static_cast<float>(kind.models.count)));
    CountedObject* const model = kind.models[number == kind.models.count ? number - 1 : number].get();
    if (!model) return;
    setRef(p.object, callVirtual<ModelOfParticle*>(model, kMakeInstance, {0, 1.0f}));
    setRef(p.turnAtStart, anyTurn(static_cast<Matrix*>(allocate(sizeof(Matrix)))));
    if (!p.object) return;
    const Guard guard(sceneLock());
    call(exe::fn::ship::initModel, p.object->node, {from.model->root});
}
void beginObject(ObjectKind* kind, Particle* p, FlyingEmitter* from) {
    constexpr int kMove = 10;
    const SystemKind& system = *kind->system.get();
    if (kind->hasLight) setRef(p->light, newLight(system));
    beginLife(*kind, *p);
    p->angle = randomBetween(0.0f, kFullTurn);
    beginWay(*kind, *p);
    p->turnShare = randomFactor(kind->turning.get());
    if (kind->turnsEitherWay && randomFraction() < 0.5f) p->turnShare = -p->turnShare;
    p->sizeShare = kind->size->at(0.0f);
    beginModel(*kind, *p, *from);
    Matrix space = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}});
    if (!system.isLocal && !system.isFakeLocal) spaceOfObjects(from, &space);
    callVirtual(kind, kMove, {p, 0.0f, 0, &space, 0.0f});
}
bool endObject(ObjectKind*, Particle* p, u32) {
    const Guard guard(sceneLock());
    if (auto* object = reinterpret_cast<CountedObject*>(p->object.get()))
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->users)) == 0) callVirtual(object, 0);
    release(p->turnAtStart.get());
    p->object.address = p->turnAtStart.address = 0;
    return true;
}
Sphere* objectSphere(ObjectKind* kind, Sphere* out, const Particle* p, float share) {
    *out = {p->place, kind->size->at(share) * p->sizeShare * 0.5f};
    return out;
}

// ---- tracers
u32 moveTracer(TracerKind* kind, Particle* p, float share, u32, const Matrix* space, float) {
    constexpr int kNow = 7;
    if (!p->trace) return 1;
    fly(*kind, *p, share, space->up.v);
    const int64_t* now = callVirtual<const int64_t*>(global<Ref<void>>(exe::var::timer).get(), kNow);                                  // ticks, ticks in a second
    call(exe::fn::effects::setTracePoint, p->trace, {p, static_cast<float>(static_cast<double>(now[0]) / static_cast<double>(now[1]))});
    return 1;
}
Sphere* tracerSphere(TracerKind*, Sphere* out, const Particle* p, float) {
    *out = {p->place, 100.0f};
    return out;
}
bool endTracer(TracerKind*, Particle* p, bool atOnce) {                   // a trace that is still seen fades out by itself first: answers false
    constexpr int kDelete = 0;
    const Guard guard(sceneLock());
    if (p->trace && p->trace->points && !atOnce) {
        p->trace->isEnding = p->trace->runsAlone = 1;
        return false;
    }
    if (p->bullet) callVirtual(p->bullet.get(), kDelete, {1});
    p->bullet.address = 0;
    if (p->trace) call(exe::fn::effects::endNode, p->trace);
    p->trace.address = 0;
    return true;
}
TracerResources* constructResources(TracerResources* r) {
    constexpr int kLoadMaterial = 14, kDrawingOf = 16;
    r->table = exe::vtable::TracerResources;
    const OwnedString name("pf43uf43ccuf44uf41.mvfm");                    // the layout of a corner: place and normal, two pairs of numbers, colour ...
    setRef(r->material, callVirtual<CountedObject*>(global<Ref<void>>(exe::var::mission::renderer).get(), kLoadMaterial, {&name}));
    u32 wanted[5] = {r->material.address, 0, 0, 0, 1};
    setRef(r->drawing, callVirtual<CountedObject*>(global<Ref<void>>(exe::var::mission::renderer).get(), kDrawingOf, {wanted}));
    setRef(r->glow, findPicture("tr_glow_add.dds"));
    setRef(r->bullet, findPicture("tr_bullet.dds"));
    setRef(r->trail, findPicture("cloud_snake.dds"));
    return r;
}
void destroyResourcesBase(TracerResources* r) {
    global<u32>(exe::var::effects::tracerResources) = 0;
    r->table = exe::vtable::NoTable;
}
void destroyResources(TracerResources* r) {
    static_cast<Counted<CountedObject>&>(r->drawing).set(nullptr);
    static_cast<Counted<CountedObject>&>(r->material).set(nullptr);
    destroyResourcesBase(r);
}

x32::Rep rows[] = {
    {0xAF8270, "particle_states", "spaceOfObjects", GAME_MEMBER(spaceOfObjects)},
    {0xAF82B0, "particle_states", "objectSphere", GAME_MEMBER(objectSphere)},
    {0xAF8440, "particle_states", "anyTurn", GAME_MEMBER(anyTurn)},
    {0xAF8500, "particle_states", "turnObject", GAME_MEMBER(turnObject)},
    {0xAF85B0, "particle_states", "moveObject", GAME_MEMBER(moveObject)},
    {0xAF8B00, "particle_states", "endObject", GAME_MEMBER(endObject)},
    {0xAF90A0, "particle_states", "beginObject", GAME_MEMBER(beginObject)},
    {0xB00750, "particle_states", "endAxial", GAME_MEMBER(endPicture<exe::var::effects::livingAxials>)},
    {0xB007A0, "particle_states", "endFloating", GAME_MEMBER(endPicture<exe::var::effects::livingFloatings>)},
    {0xB007F0, "particle_states", "endSprite", GAME_MEMBER(endPicture<exe::var::effects::livingSprites>)},
    {0xB059C0, "particle_states", "beginAxial", GAME_MEMBER(beginAxial)},
    {0xB05DD0, "particle_states", "axialSphere", GAME_MEMBER(axialSphere)},
    {0xB077D0, "particle_states", "beginFloating", GAME_MEMBER(beginFloating)},
    {0xB07BF0, "particle_states", "floatingSphere", GAME_MEMBER(floatingSphere)},
    {0xB0A110, "particle_states", "moveTracer", GAME_MEMBER(moveTracer)},
    {0xB0A3F0, "particle_states", "tracerSphere", GAME_MEMBER(tracerSphere)},
    {0xB0A420, "particle_states", "destroyResourcesBase", GAME_MEMBER(destroyResourcesBase)},
    {0xB0A840, "particle_states", "endTracer", GAME_MEMBER(endTracer)},
    {0xB0AB90, "particle_states", "constructResources", GAME_MEMBER(constructResources)},
    {0xB0ACA0, "particle_states", "destroyResources", GAME_MEMBER(destroyResources)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects
