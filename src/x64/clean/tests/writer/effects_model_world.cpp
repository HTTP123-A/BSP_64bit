// effects_model_world.cpp - see effects_model_world.h.
#include "effects_model_world.h"

namespace effects {
std::string show(const Vec3& v) { return "(" + about(v.x) + about(v.y) + about(v.z) + ")"; }
std::string show(const Matrix& m) { return "[" + show(m.right.v) + show(m.up.v) + show(m.front.v) + show(m.place.v) + about(m.right.w) + about(m.up.w) + about(m.front.w) + about(m.place.w) + "]"; }
std::string showFlight(const Particle& p) {
    return show(p.place) + show(p.start) + show(p.direction) + show(p.inherited) + "age " + about(p.age) + about(p.life) + about(p.verticalShare) + about(p.windShare) + about(p.angle) + about(p.turnShare) +
        about(p.sizeShare) + about(p.opacityShare) + say("light %d ", p.light.address != 0);
}
std::string showPicture(const Particle& p) { return about(p.picture) + about(p.pictureAtStart) + about(p.nextPicture) + about(p.pictureShare); }
std::string show(const FlyingEmitter& e) {
    std::string text = show(e.place) + show(e.before) + show(e.start) + show(e.velocity) + about(e.born) + about(e.age) + about(e.life) + about(e.sharePerSecond) + say("%X %X ", e.unknown40, e.unknown44);
    text += show(e.ownVelocity) + show(e.inheritedVelocity) + show(e.matrix) + say("%X %X ", e.kind.address, e.model.address) + about(e.speedShare) + about(e.verticalShare) + about(e.windShare) + about(e.opacity);
    for (float f : e.particlesLeft) text += about(f);
    for (float f : e.emittersLeft) text += about(f);
    return text;
}
u32 noteTable(std::initializer_list<std::pair<int, x32::Fn>> slots) {
    static std::unordered_map<x32::Fn, u32> places;                       // the same function has the same address in every case
    auto* table = fresh<u32>(32);
    for (const auto& [slot, f] : slots) {
        u32& place = places[f];
        if (!place) place = addressFor(f);
        table[slot] = place;
    }
    return addressOf(table);
}

// ---- stand-ins
static u32 chance;
static u32 nextChance() { return chance = chance * 1664525 + 1013904223, chance ^ chance >> 13; }
static void randomWhole(Cpu& c) { leaveStub(c, 0, nextChance()); }
static void randomPart(Cpu& c) { leaveStubFloat(c, 0, static_cast<float>(nextChance() >> 8) / 16777216.0f); }
static void randomRange(Cpu& c) {
    const float low = floatArgument(c, 1), high = floatArgument(c, 2);
    leaveStubFloat(c, 2, low + (high - low) * static_cast<float>(nextChance() >> 8) / 16777216.0f);
}
static void lockOwner(Cpu& c) { leaveStub(c, 0, addressOf(fresh<u32>(2))); }
static void refreshWorld(Cpu& c) {
    auto* node = x32::gp<SceneNode>(c.ecx);
    notesOfCase += "refresh; ";
    node->flags |= SceneNode::kWorldIsFresh;
    node->worldMatrix = node->local;
    node->worldMatrix.place.v.x += 7.0f;
    leaveStub(c, 0, 0);
}
static void newLight(Cpu& c) { leaveStub(c, 0, addressOf(fresh<SceneNode>())); }
static void constructLight(Cpu& c) { notesOfCase += "light " + show(*nameArgument(c, 1)); leaveStub(c, 1, c.ecx); }
static void setRoot(Cpu& c) { notesOfCase += say("root %X %X; ", c.ecx, argument(c, 1)); leaveStub(c, 1, 0); }
static void endNode(Cpu& c) { notesOfCase += say("end node %X; ", c.ecx); leaveStub(c, 0, 0); }
static void lightOff(Cpu& c) { notesOfCase += say("light off %X; ", c.ecx); leaveStub(c, 0, 0); }
static void nothing(Cpu& c) { leaveStub(c, 0, 0); }

ModelWorld::ModelWorld(Run& newRun, Random& random) : run(newRun), r(random) {
    static const bool isSet = [] {
        for (const auto& [address, f] : std::initializer_list<std::pair<u32, x32::Fn>>{{::game::exe::fn::random::bits, randomWhole}, {::game::exe::fn::effects::randomFraction, randomPart}, {::game::exe::fn::random::between, randomRange},
                 {::game::exe::fn::effect::lockOwner, lockOwner}, {::game::exe::fn::node::refreshWorld, refreshWorld}, {::game::exe::fn::effects::newLight, newLight}, {::game::exe::fn::effects::lightConstruct, constructLight}, {::game::exe::fn::ship::initModel, setRoot},
                 {::game::exe::fn::effects::endNode, endNode}, {::game::exe::fn::effects::switchOffLight, lightOff}, {::game::exe::fn::counted::end, nothing}})
            x32::set_fn(address, f, "stand-in");
        return true;
    }();
    (void)isSet;
    chance = r.below(1 << 30);
    global<Vec3>(::game::exe::var::effects::wind) = {r.number(-3, 3), 0.1f, r.number(-3, 3)};
    system = newSystem(run, r);
    system->isLocal = static_cast<u8>(r.chance(30));
    system->isFakeLocal = static_cast<u8>(r.chance(20));
    for (int i = 0; i < 3; ++i) {
        LayerKind& l = *system->layers[i].get();
        l.unknown2C = static_cast<u8>(!r.chance(10));
        l.isSorted = static_cast<u8>(r.below(2));
        l.appearsAt = r.number(0, 5); l.appearsWithin = 5; l.vanishesAt = 200; l.vanishesWithin = r.number(10, 300);
    }
    model = fresh<ParticleModel>();
    model->local = matrix();
    model->worldMatrix = matrix();
    model->startMatrix = matrix();
    model->flags = r.chance(70) ? SceneNode::kWorldIsFresh : 0;
    model->root.address = 0x777;
    model->isLocal = system->isLocal;
    model->isFakeLocal = system->isFakeLocal;
    setRef(model->kind, system);
    model->opacity = r.number(0, 1); model->intensity = r.number(0, 1); model->distance = r.number(0, 300);
    model->velocity = {r.number(-5, 5), r.number(-5, 5), r.number(-5, 5)};
    layer = fresh<Layer>();
    layer->users = 2;
    setRef(layer->model, model);
    setRef(layer->kind, system->layers[0].get());
    layer->opacity = r.chance(10) ? 0.001f : r.number(0.3f, 1);
}
Matrix ModelWorld::matrix() {
    Vec3 right = unit(Vec3{r.number(-1, 1), r.number(-1, 1), r.number(0.2f, 1)}), up = unit(cross(right, Vec3{r.number(-1, 1), r.number(0.5f, 1), 0}));
    return Matrix::of({{right, up, cross(right, up)}, {r.number(-50, 50), r.number(-50, 50), r.number(-50, 50)}});
}
Curve* ModelWorld::positive(float low, float high) {
    Curve* c = newCurve(run, r);
    c->kind = Curve::kConstant;
    c->constant = r.number(low, high);
    c->spread = r.chance(50) ? 0 : 0.2f;
    return c;
}
ParticleKind* ModelWorld::kind(int shape) {
    static constexpr u32 kConstruct[] = {0xB08830, 0xB058E0, 0xB076F0, 0xAF89E0, 0xB0A0B0};
    static constexpr u32 kTables[] = {::game::exe::vtable::EffectsSprite, ::game::exe::vtable::EffectsAxial, ::game::exe::vtable::EffectsFloating, ::game::exe::vtable::EffectsObject, ::game::exe::vtable::EffectsTracer};
    auto* p = fresh<TracerKind>();
    run.prepare(kConstruct[shape], p, {newText("particle"), system, 0});
    p->table = kTables[shape];
    for (int at : {0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x5C}) if (at != 0x48 || r.chance(50)) setRef(*reinterpret_cast<Ref<Curve>*>(reinterpret_cast<u8*>(p) + at), newCurve(run, r));
    setRef(p->life, positive(0.5f, 5));
    setRef(p->opacity, positive(0.0f, 1));
    setRef(p->pictureSpeed, positive(0, 20));                             // before the first picture ours differs on purpose
    for (Ref<Curve>* c : {&p->red, &p->green, &p->blue}) setRef(*c, positive(-0.1f, 1.2f));
    p->firstPicture = r.below(3); p->lastPicture = p->firstPicture + r.below(4);
    for (u8* flag : {&p->turnsEitherWay, &p->isAnimated, &p->startsAnywhere, &p->randomPictures, &p->picturesRepeat, &p->hasLight, &p->distorts, &p->stops}) *flag = static_cast<u8>(r.below(2));
    p->isAdditive = r.below(2);
    Picture* one = fresh<Picture>();
    for (int i = 0; i < 8; ++i) {
        for (u16& h : one->half) h = static_cast<u16>(r.below(0x3C00));
        run.prepare(0xB00EE0, &p->pictures, {one});
    }
    const auto set = [&](int at) { setRef(*reinterpret_cast<Ref<Curve>*>(reinterpret_cast<u8*>(p) + at), newCurve(run, r)); };
    if (shape == 0 || shape == 2) for (int at : {0x80, 0x84, 0x88}) set(at);
    if (shape == 3) for (int at : {0x80, 0x84}) set(at);
    if (shape == 1) {
        auto* a = reinterpret_cast<AxialKind*>(p);
        set(0x8C); set(0x90);
        a->followsWay = static_cast<u8>(r.below(2));
        a->axis = unit(Vec3{r.number(-1, 1), 1, r.number(-1, 1)});
        a->alignment = static_cast<AxialKind::Alignment>(r.below(5));
    }
    return p;
}
EmitterKind* ModelWorld::emitterKind(int way) {
    static constexpr u32 kConstruct[] = {0xB03940, 0xB02B90, 0xB01CB0};
    auto* e = fresh<ConeKind>();
    run.prepare(kConstruct[way], e, {newText("emitter"), system, r.chance(50) ? 0x1000 : 0, 0});
    const int last[] = {0x90, 0x88, 0x8C};
    for (int at = 0x20; at <= 0x38; at += 4) setRef(*reinterpret_cast<Ref<Curve>*>(reinterpret_cast<u8*>(e) + at), newCurve(run, r));
    for (int at = 0x80; at <= last[way]; at += 4) setRef(*reinterpret_cast<Ref<Curve>*>(reinterpret_cast<u8*>(e) + at), newCurve(run, r));
    if (way == 0 && r.chance(20)) { e->angle->kind = Curve::kConstant; e->angle->constant = 0; }
    setRef(e->life, positive(0.5f, 5));
    return e;
}
Particle* ModelWorld::particle(ParticleKind* of) {
    auto* p = fresh<Particle>();
    p->start = {r.number(-20, 20), r.number(-20, 20), r.number(-20, 20)};
    p->place = p->start + Vec3{1, 1, 1};
    p->direction = {r.number(-3, 3), r.number(-3, 3), r.number(-3, 3)};
    p->inherited = {r.number(-3, 3), r.number(-3, 3), r.number(-3, 3)};
    p->life = r.number(0.5f, 5); p->age = p->life * r.number(0, 1.2f);
    p->verticalShare = r.number(0.5f, 1.5f); p->windShare = r.number(0.5f, 1.5f); p->angle = r.number(0, 6); p->turnShare = r.number(-1, 1); p->sizeShare = r.number(0.5f, 2); p->opacityShare = r.number(0.5f, 1);
    p->picture = p->pictureAtStart = static_cast<float>(of->firstPicture);
    p->nextPicture = p->picture + 1; p->pictureShare = 1;
    setRef(p->kind, of);
    setRef(p->layer, layer);
    return p;
}
FlyingEmitter* ModelWorld::emitter(EmitterKind* of) {
    auto* e = fresh<FlyingEmitter>();
    e->place = {r.number(-20, 20), r.number(-20, 20), r.number(-20, 20)};
    e->before = e->place + Vec3{r.number(-1, 1), r.number(-1, 1), r.number(-1, 1)};
    e->life = r.number(1, 5); e->age = e->life * r.number(0, 1.2f); e->sharePerSecond = 100 / e->life;
    e->matrix = matrix();
    setRef(e->kind, of);
    setRef(e->model, model);
    for (float& f : e->particlesLeft) f = r.number(0, 1);
    for (float& f : e->emittersLeft) f = r.number(0, 1);
    return e;
}
}  // namespace effects
