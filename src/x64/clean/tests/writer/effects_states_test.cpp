// effects_states_test.cpp - own/effects: how particles begin, fly, are drawn and end (particle_states, particle_draw, particle_births) against the exe.
#include "effects_model_world.h"

namespace effects {
namespace {
template <int WORDS> void noteMatrix(Cpu& c) { notesOfCase += "matrix " + show(*x32::gp<Matrix>(argument(c, 1))); leaveStub(c, WORDS, 0); }
void notePlace(Cpu& c) { notesOfCase += "place " + show(*x32::gp<Vec3>(argument(c, 1))); leaveStub(c, 1, 0); }
void noteEnd(Cpu& c) { notesOfCase += say("end %X; ", c.ecx); leaveStub(c, 0, 0); }
void noteDelete(Cpu& c) { notesOfCase += say("delete %X %X; ", c.ecx, argument(c, 1)); leaveStub(c, 1, 0); }
ModelOfParticle* newObject() {
    auto* object = fresh<u32>(8);
    auto* node = fresh<SceneNode>();
    object[0] = noteTable({{0, noteEnd}});
    object[1] = 1;
    node->table = noteTable({{11, notePlace}, {14, noteMatrix<1>}});
    object[3] = addressOf(node);
    return reinterpret_cast<ModelOfParticle*>(object);
}
void makeInstance(Cpu& c) { notesOfCase += say("instance of %X %X %X; ", c.ecx, argument(c, 1), argument(c, 2)); leaveStub(c, 2, addressOf(newObject())); }
void addModels(ObjectKind* kind, Random& r) {
    const s32 count = r.below(4);
    setRef(kind->models.items, fresh<Counted<CountedObject>>(4));
    kind->models.count = kind->models.capacity = count;
    for (s32 i = 0; i < count; ++i) {
        auto* model = fresh<CountedObject>(2);
        model->table = noteTable({{2, makeInstance}});
        model->users = 1;
        setRef(kind->models[i], model);
    }
}

void begins() {
    closeness = 2e-5f;
    for (int shape : {1, 2}) {
        const u32 f = shape == 1 ? 0xB059C0 : 0xB077D0;
        check(shape == 1 ? "beginAxial" : "beginFloating", f, 100, [f, shape](Run& run, Random& r) { ModelWorld w(run, r); Particle* p = w.particle(w.kind(shape)); run(f, p->kind.get(), {p, 0}); return showFlight(*p) + showPicture(*p); });
    }
    check("beginObject", 0xAF90A0, 150, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        auto* kind = static_cast<ObjectKind*>(w.kind(3));
        addModels(kind, r);
        Particle* p = w.particle(kind);
        run(0xAF90A0, kind, {p, w.emitter(w.emitterKind(0))});
        return showFlight(*p) + say("%X %X ", p->object.address != 0, p->turnAtStart.address != 0) + (p->turnAtStart ? show(*p->turnAtStart.get()) : "");
    });
    check("spaceOfObjects", 0xAF8270, 10, [](Run& run, Random& r) { ModelWorld w(run, r); auto* out = fresh<Matrix>(); run(0xAF8270, w.emitter(w.emitterKind(0)), {out}); return show(*out); });
    check("anyTurn", 0xAF8440, 20, [](Run& run, Random& r) { ModelWorld w(run, r); auto* out = fresh<Matrix>(); run(0xAF8440, out); return show(*out); });
    check("turnObject", 0xAF8500, 20, [](Run& run, Random& r) { ModelWorld w(run, r); auto *start = fresh<Matrix>(), *out = fresh<Matrix>(); *start = w.matrix(); start->place.v = {0, 0, 0}; run(0xAF8500, start, {out, r.number(-9, 9)}); return show(*start) + show(*out); });
    check("moveObject", 0xAF85B0, 100, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        Particle* p = w.particle(w.kind(3));
        setRef(p->object, r.chance(10) ? nullptr : newObject());
        setRef(p->turnAtStart, fresh<Matrix>());
        *p->turnAtStart.get() = w.matrix();
        p->turnAtStart->place.v = {0, 0, 0};
        auto* space = fresh<Matrix>();
        *space = w.matrix();
        const u32 answer = run(0xAF85B0, p->kind.get(), {p, r.number(0, 100), 0, space, 1.0f});
        return say("%d ", answer) + showFlight(*p) + show(*p->turnAtStart.get());
    });
    check("endObject", 0xAF8B00, 10, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        Particle* p = w.particle(w.kind(3));
        setRef(p->object, newObject());
        reinterpret_cast<CountedObject*>(p->object.get())->users = 1 + r.below(2);
        p->turnAtStart.address = 0;
        return say("%d %X", run(0xAF8B00, p->kind.get(), {p, 0}) & 0xFF, p->object.address);
    });
    for (u32 f : {0xB00750u, 0xB007A0u, 0xB007F0u}) check("endPicture", f, 2, [f](Run& run, Random& r) { ModelWorld w(run, r); Particle* p = w.particle(w.kind(1)); return say("%d", run(f, p->kind.get(), {p, 0}) & 0xFF); });
    static constexpr std::pair<u32, int> spheres[] = {{0xAF82B0, 3}, {0xB05DD0, 1}, {0xB07BF0, 2}, {0xB0A3F0, 4}};
    for (const auto& [f, shape] : spheres)
        check(shape == 1 ? "axialSphere" : shape == 2 ? "floatingSphere" : shape == 3 ? "objectSphere" : "tracerSphere", f, 100, [f, shape](Run& run, Random& r) {
            ModelWorld w(run, r);
            Particle* p = w.particle(w.kind(shape));
            auto* out = fresh<float>(4);
            run(f, p->kind.get(), {out, p, r.number(0, 100)});
            return about(out[0]) + about(out[1]) + about(out[2]) + about(out[3]);
        });
}

// ---- tracers
void clockNow(Cpu& c) { auto* now = fresh<int64_t>(2); now[0] = 123456789; now[1] = 1000; leaveStub(c, 0, addressOf(now)); }
void setPoint(Cpu& c) { notesOfCase += say("point of %X ", c.ecx) + show(*x32::gp<Vec3>(argument(c, 1))) + about(floatArgument(c, 2)); leaveStub(c, 2, 0); }
void loadMaterial(Cpu& c) { notesOfCase += "material " + show(*nameArgument(c, 1)); leaveStub(c, 1, 0x3333); }
void drawingOf(Cpu& c) { const u32* wanted = x32::gp<u32>(argument(c, 1)); notesOfCase += say("drawing %X %X; ", wanted[0], wanted[4]); leaveStub(c, 1, 0x4444); }
void tracers() {
    closeness = 2e-5f;
    check("moveTracer", 0xB0A110, 60, [](Run& run, Random& r) {
        static const bool isSet = x32::set_fn(::game::exe::fn::effects::setTracePoint, setPoint, "point");
        (void)isSet;
        ModelWorld w(run, r);
        Particle* p = w.particle(w.kind(4));
        p->trace.address = r.chance(10) ? 0 : addressOf(fresh<Trace>());
        auto* clock = fresh<u32>(1);
        clock[0] = noteTable({{7, clockNow}});
        global<u32>(::game::exe::var::timer) = addressOf(clock);
        auto* space = fresh<Matrix>();
        *space = w.matrix();
        const u32 answer = run(0xB0A110, p->kind.get(), {p, r.number(0, 100), 0, space, 1.0f});
        return say("%d ", answer) + showFlight(*p);
    });
    check("endTracer", 0xB0A840, 30, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        Particle* p = w.particle(w.kind(4));
        auto* trace = fresh<Trace>();
        trace->points.address = r.below(2);
        setRef(p->trace, trace);
        auto* bullet = fresh<CountedObject>(2);
        bullet->table = noteTable({{0, noteDelete}});
        setRef(p->bullet, r.chance(30) ? nullptr : bullet);
        const u32 answer = run(0xB0A840, p->kind.get(), {p, r.below(2)}) & 0xFF;
        return say("%d %X %X %d %d", answer, p->trace.address, p->bullet.address, trace->isEnding, trace->runsAlone);
    });
    check("constructResources", 0xB0AB90, 3, [](Run& run, Random&) {
        auto* renderer = fresh<u32>(1);
        renderer[0] = noteTable({{14, loadMaterial}, {16, drawingOf}});
        global<u32>(::game::exe::var::mission::renderer) = addressOf(renderer);
        auto* t = fresh<u32>(6);
        run(0xB0AB90, t);
        return wordsOf(t, 0, 0x18);
    });
    for (u32 f : {0xB0ACA0u, 0xB0A420u})
        check(f == 0xB0ACA0 ? "destroyResources" : "destroyResourcesBase", f, 3, [f](Run& run, Random& r) {
            auto* t = fresh<u32>(6);
            for (int i : {1, 2}) { auto* object = fresh<CountedObject>(); object->table = noteTable({{0, noteEnd}}); object->users = 1 + r.below(2); t[i] = addressOf(object); }
            global<u32>(::game::exe::var::effects::tracerResources) = 5;
            run(f, t);
            return wordsOf(t, 0, 0x18) + say("%X", global<u32>(::game::exe::var::effects::tracerResources));
        });
}

// ---- drawing
void draws() {
    closeness = 2e-5f;
    for (int shape : {1, 2}) {
        const u32 f = shape == 1 ? 0xB06B10 : 0xB08210;
        check(shape == 1 ? "drawAxial" : "drawFloating", f, 400, [f, shape](Run& run, Random& r) {
            ModelWorld w(run, r);
            Particle* p = w.particle(w.kind(shape));
            auto* corners = fresh<u32>(64);
            w.model->spritesLeft = shape == 1 ? r.below(3) : 3; w.model->distortingLeft = r.below(3); w.model->floatingLeft = 1 + r.below(3);
            setRef(w.model->nextSprite, reinterpret_cast<SpriteCorner*>(corners));
            setRef(w.model->nextDistorting, reinterpret_cast<SpriteCorner*>(corners));
            setRef(w.model->nextFloating, reinterpret_cast<FloatingCorner*>(corners));
            auto* space = fresh<Matrix>();
            *space = w.matrix();
            const u32 answer = run(f, p->kind.get(), {p, p->share(), 0, space, 0.5f});
            std::string text = say("%d %d %d %d %X %X %X ", answer, w.model->spritesLeft, w.model->distortingLeft, w.model->floatingLeft, w.model->nextSprite.address, w.model->nextDistorting.address, w.model->nextFloating.address);
            text += showPicture(*p);
            const bool isFloat[2][14] = {{1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0}, {1, 1, 1, 1, 0, 0, 0, 1, 1}};
            const int words = shape == 1 ? 14 : 9;
            if (answer) for (int i = 0; i < words * 4; ++i) text += isFloat[shape - 1][i % words] ? about(reinterpret_cast<float*>(corners)[i]) : say("%X ", corners[i]);
            return text + show(p->place);
        });
    }
}

// ---- births
void births() {
    closeness = 2e-5f;
    struct Way { const char *start, *create; u32 startAt, createAt; };
    static constexpr Way ways[] = {{"startFromCone", "newConeEmitter", 0xB03B60, 0xB03970}, {"startFromSphere", "newSphereEmitter", 0xB02CE0, 0xB02BC0}, {"startFromArea", "newAreaEmitter", 0xB01EC0, 0xB01CE0}};
    for (int way = 0; way < 3; ++way) {
        check(ways[way].start, ways[way].startAt, 200, [way](Run& run, Random& r) { ModelWorld w(run, r); EmitterKind* k = w.emitterKind(way); auto* out = fresh<Vec3>(2); const u32 answer = run(ways[way].startAt, k, {w.emitter(k), out, out + 1}); return say("%d ", answer == addressOf(out + 1)) + show(out[0]) + show(out[1]); });
        check(ways[way].create, ways[way].createAt, 4, [way](Run& run, Random& r) {
            ModelWorld w(run, r);
            auto* e = x32::gp<FlyingEmitter>(run(ways[way].createAt, w.emitterKind(way), {w.model, 5.0f}));
            return show(*e);
        });
    }
    check("constructEmitter", 0xAFE0A0, 5, [](Run& run, Random& r) { ModelWorld w(run, r); FlyingEmitter* e = w.emitter(w.emitterKind(0)); run(0xAFE0A0, e, {w.model, 0x1234, 7.0f}); return show(*e); });
    check("begin", 0xAFE1A0, 5, [](Run& run, Random& r) { ModelWorld w(run, r); FlyingEmitter* e = w.emitter(w.emitterKind(0)); e->speedShare = e->verticalShare = e->windShare = 1; run(0xAFE1A0, e, {w.model, 0x1234, 7.0f, &w.model->velocity}); return show(*e); });
    check("constructEmpty", 0xAFDAC0, 2, [](Run& run, Random& r) { ModelWorld w(run, r); FlyingEmitter* e = w.emitter(w.emitterKind(0)); e->opacity = 5; run(0xAFDAC0, e); return show(*e); });
    check("copyEmitter", 0xAFCF50, 3, [](Run& run, Random& r) { ModelWorld w(run, r); FlyingEmitter *e = w.emitter(w.emitterKind(0)), *f = w.emitter(w.emitterKind(0)); run(0xAFCF50, e, {f}); return show(*e); });
    check("startFrom", 0xAFDBF0, 100, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        FlyingEmitter* e = w.emitter(w.emitterKind(r.below(3)));
        auto* out = fresh<Vec3>(2);
        auto* m = fresh<Matrix>();
        run(0xAFDBF0, e, {out, out + 1, m, 2, r.number(0, 1)});
        return show(out[0]) + show(out[1]) + show(*m);
    });
    check("spaceOf", 0xAFDA80, 30, [](Run& run, Random& r) { ModelWorld w(run, r); return show(*x32::gp<Matrix>(run(0xAFDA80, w.emitter(w.emitterKind(0))))); });
    check("placeOfModel", 0xAFE030, 30, [](Run& run, Random& r) { ModelWorld w(run, r); auto* out = fresh<Vec3>(); run(0xAFE030, w.model, {out}); return show(*out); });
    const auto newPool = [](Run& run, ModelWorld& w, s32 most) { auto* pool = fresh<EmitterPool>(); run.prepare(0xAFD2E0, pool, {w.model, most}); return pool; };
    const auto showAll = [](const EmitterPool& pool) { std::string text = say("%d %d %d: ", pool.count, pool.order.count, pool.places.count); for (s32 i = 0; i < pool.order.count; ++i) text += say("%d ", pool.order[i]) + (i < pool.count ? show(pool.places[pool.order[i]]) : ""); return text; };
    check("constructPool", 0xAFD2E0, 5, [showAll](Run& run, Random& r) { ModelWorld w(run, r); auto* pool = fresh<EmitterPool>(); const s32 most = r.below(20); run(0xAFD2E0, pool, {w.model, most}); return showAll(*pool) + say("%d %d", reinterpret_cast<s32*>(pool->places.items.get())[-1], reinterpret_cast<s32*>(pool->order.items.get())[-1]); });
    check("destroyPool", 0xAFD370, 3, [newPool](Run& run, Random& r) { ModelWorld w(run, r); auto* pool = newPool(run, w, 5); run(0xAFD370, pool); return wordsOf(pool, 4, 0x14); });
    for (u32 f : {0xAFD0F0u, 0xAFD1E0u}) check(f == 0xAFD0F0 ? "endOrder" : "endPlaces", f, 3, [f, newPool](Run& run, Random& r) { ModelWorld w(run, r); auto* pool = newPool(run, w, 5); run(f, f == 0xAFD0F0 ? static_cast<void*>(&pool->order) : &pool->places); return say("%d %d", pool->order.count, pool->places.count); });
    for (u32 f : {0xAFD130u, 0xAFD220u}) check(f == 0xAFD130 ? "makeOrder" : "makePlaces", f, 5, [f, newPool](Run& run, Random& r) { ModelWorld w(run, r); auto* pool = newPool(run, w, 5); const s32 wanted = r.below(9); void* at = f == 0xAFD130 ? static_cast<void*>(&pool->order) : &pool->places; run(f, at, {wanted}); auto* a = static_cast<CountedArray<FlyingEmitter>*>(at); return say("%d %d ", a->count, reinterpret_cast<s32*>(a->items.get())[-1]) + (f == 0xAFD220 && wanted ? show((*a)[wanted - 1]) : ""); });
    check("append", 0xAFD410, 20, [newPool, showAll](Run& run, Random& r) { ModelWorld w(run, r); auto* pool = newPool(run, w, 3); for (int i = r.below(6); i >= 0; --i) run(0xAFD410, pool, {w.emitter(w.emitterKind(0))}); return showAll(*pool); });
    check("setFree", 0xAFD440, 150, [newPool, showAll](Run& run, Random& r) {
        ModelWorld w(run, r);
        auto* pool = newPool(run, w, 6);
        pool->count = r.below(5);
        const s32 answer = static_cast<s32>(run(0xAFD440, pool, {w.model, w.emitterKind(r.below(3)), w.emitter(w.emitterKind(r.below(3))), r.number(-1, 5), 3.5f, 0}));
        return say("%d ", answer) + showAll(*pool);
    });
}
Group g1("effect_begins", begins), g2("effect_tracers", tracers), g3("effect_draws", draws), g4("effect_births", births);
}  // namespace
}  // namespace effects
