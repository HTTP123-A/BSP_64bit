// effects_layers_test.cpp - own/effects/particle_layers.cpp against the exe: stores, layers and models with a few particles in them.
#include "effects_model_world.h"

namespace effects {
namespace {
void noteEnd(Cpu& c) { notesOfCase += say("end %X; ", c.ecx); leaveStub(c, 0, 0); }
void noteDelete(Cpu& c) { notesOfCase += say("delete %X %X; ", c.ecx, argument(c, 1)); leaveStub(c, 1, 0); }
void noteDraw(Cpu& c) {
    const auto* p = x32::gp<Particle>(argument(c, 1));
    notesOfCase += "draw " + show(p->place) + about(floatArgument(c, 2)) + show(*x32::gp<Matrix>(argument(c, 4))) + about(floatArgument(c, 5));
    leaveStub(c, 5, static_cast<u32>(p->verticalShare * 100) % 3);
}
void noteRelease(Cpu& c) { notesOfCase += say("release %X %X; ", argument(c, 1), argument(c, 2)); leaveStub(c, 2, 1); }
void lockStream(Cpu& c) { notesOfCase += say("lock %X %d %d %d; ", c.ecx, argument(c, 1), argument(c, 2), argument(c, 3)); leaveStub(c, 3, c.ecx * 16); }
void unlockStream(Cpu& c) { notesOfCase += say("unlock %X; ", c.ecx); leaveStub(c, 0, 0); }
void layoutOf(Cpu& c) { auto* layout = fresh<u32>(64); layout[0xCC / 4] = 36; leaveStub(c, 0, addressOf(layout)); }
void partOfMesh(Cpu& c) { leaveStub(c, 1, c.ecx + 0x20); }
void streamOfMesh(Cpu& c) { leaveStub(c, 1, c.ecx); }
void showDistortion(Cpu& c) { notesOfCase += say("distortion %X %X %X; ", c.ecx, argument(c, 1), argument(c, 2)); leaveStub(c, 2, 0); }
void viewOfCamera(Cpu& c) { leaveStub(c, 0, c.ecx + 0x60); }
void fadeOfModel(Cpu& c) { notesOfCase += say("fade %X; ", argument(c, 1)); leaveStubFloat(c, 1, 0.75f); }
void forget(Cpu& c) { notesOfCase += say("forget %X %X; ", c.ecx, argument(c, 1)); leaveStub(c, 1, 0); }
void endModel(Cpu& c) { notesOfCase += say("model end %X; ", c.ecx); leaveStub(c, 0, 0); }
void setStubs() {
    static const bool isSet = [] {
        for (const auto& [address, f] : std::initializer_list<std::pair<u32, x32::Fn>>{{::game::exe::fn::effects::part, partOfMesh}, {::game::exe::fn::effects::vertexStream, streamOfMesh}, {::game::exe::fn::effects::geometry, streamOfMesh},
                 {::game::exe::fn::effects::showDistortion, showDistortion}, {::game::exe::fn::cameraInput::viewOfCamera, viewOfCamera}, {::game::exe::fn::effects::modelFade, fadeOfModel}, {::game::exe::fn::effects::forgetModel, forget}, {::game::exe::fn::effects::endModel, endModel}})
            x32::set_fn(address, f, "stand-in");
        return true;
    }();
    (void)isSet;
}
CountedObject* counted(Random& r) { auto* object = fresh<CountedObject>(8); object->table = noteTable({{0, noteEnd}, {4, lockStream}, {5, unlockStream}, {9, layoutOf}}); object->users = 1 + r.below(2); return object; }

ParticleStore* newStore(ModelWorld& w, s32 most) {
    auto* store = fresh<ParticleStore>();
    w.run.prepare(0xB053D0, store, {w.model, w.layer, most});
    setRef(w.layer->store, store);
    store->count = most > 0 ? w.r.below(most + 1) : 0;
    for (s32 i = 0; i < store->count; ++i) {
        ParticleKind* kind = w.kind(0);
        kind->table = noteTable({{7, noteRelease}, {10, noteDraw}});
        *w.model = *w.model;
        store->at(i) = *w.particle(kind);
        if (w.r.chance(30)) store->at(i).light.address = 0x8000 + static_cast<u32>(i);
    }
    return store;
}
std::string show(const ParticleStore& s) {
    std::string text = say("store %X %X %X %d/%d/%d %X %X drawn %d %X: ", s.table, s.model.address, s.layer.address, s.count, s.room, s.rows.count, s.unknown20, s.unknown24, s.drawn, s.instances.address);
    for (s32 i = 0; i < s.rows.count; ++i) text += say("%d ", s.rows[i].place) + about(s.rows[i].depth);
    return text;
}
Matrix* newView(ModelWorld& w) { auto* view = fresh<Matrix>(); *view = w.matrix(); return view; }

void stores() {
    closeness = 2e-5f;
    for (u32 f : {0xB04E30u, 0xB053D0u}) check(f == 0xB04E30 ? "constructStoreBase" : "constructStore", f, 5, [f](Run& run, Random& r) { ModelWorld w(run, r); auto* s = fresh<ParticleStore>(); run(f, s, {w.model, w.layer, r.below(9)}); return show(*s); });
    for (u32 f : {0xB04FC0u, 0xB05730u}) check(f == 0xB04FC0 ? "destroyStoreBase" : "destroyStore", f, 20, [f](Run& run, Random& r) {
        ModelWorld w(run, r);
        auto* s = newStore(w, r.below(6));
        if (f == 0xB05730 && r.chance(50)) setRef(s->instances, counted(r));
        run(f, s);
        return say("%X %X %d", s->table, s->instances.address, s->rows.count);
    });
    check("stopSome", 0xB05070, 60, [](Run& run, Random& r) { ModelWorld w(run, r); auto* s = newStore(w, 7); run(0xB05070, s); return show(*s); });
    check("stopLayer", 0xAFF570, 20, [](Run& run, Random& r) { ModelWorld w(run, r); auto* s = newStore(w, 7); if (r.chance(20)) w.layer->store.address = 0; run(0xAFF570, w.layer); return show(*s); });
    check("drawStore", 0xB05550, 100, [](Run& run, Random& r) { ModelWorld w(run, r); auto* s = newStore(w, r.below(8)); run(0xB05550, s, {newView(w), 0.5f}); return show(*s); });
    check("constructRow", 0xB04900, 2, [](Run& run, Random&) { auto* row = fresh<ParticleRow>(); row->place = 5; row->depth = 5; run(0xB04900, row); return say("%d ", row->place) + about(row->depth); });
    check("makeRows", 0xB04B50, 5, [](Run& run, Random& r) { auto* rows = fresh<CountedArray<ParticleRow>>(); run(0xB04B50, rows, {r.below(9)}); run(0xB04B50, rows, {r.below(9)}); return say("%d %d", rows->count, reinterpret_cast<s32*>(rows->items.get())[-1]); });
    check("endRows", 0xB04C40, 3, [](Run& run, Random& r) { auto* rows = fresh<CountedArray<ParticleRow>>(); if (r.chance(70)) run.prepare(0xB04B50, rows, {4}); run(0xB04C40, rows); return wordsOf(rows, 0, 8); });
    check("endParticles", 0xB04A80, 2, [](Run& run, Random&) { auto* p = fresh<u32>(2); p[1] = 5; run(0xB04A80, p); return wordsOf(p, 0, 8); });
}
void layers() {
    closeness = 2e-5f;
    setStubs();
    check("constructLayer", 0xAFF5F0, 3, [](Run& run, Random& r) { ModelWorld w(run, r); auto* l = fresh<Layer>(); run(0xAFF5F0, l, {w.model, w.system->layers[1]}); return wordsOf(l, 0, 0x24) + say("%d", w.system->layers[1]->users); });
    check("destroyLayer", 0xAFF8C0, 8, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        auto* s = fresh<CountedObject>(4);
        s->table = noteTable({{1, noteDelete}});
        w.layer->store.address = r.chance(30) ? 0 : addressOf(s);
        w.system->layers[0]->table = noteTable({{0, noteEnd}});
        run(0xAFF8C0, w.layer);
        return wordsOf(w.layer, 0x8, 0x24) + say("%d", w.system->layers[0]->users);
    });
    check("drawLayer", 0xAFF7F0, 100, [](Run& run, Random& r) { ModelWorld w(run, r); auto* s = newStore(w, 4); if (r.chance(10)) w.layer->store.address = 0; const u32 answer = run(0xAFF7F0, w.layer, {newView(w), r.number(0, 500), 0.5f}); return say("%d ", answer) + about(w.layer->opacity) + show(*s); });
    check("drawLayers", 0xAF5E90, 30, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        newStore(w, 4);
        setRef(w.model->layers.items, fresh<Ref<Layer>>(2));
        w.model->layers.count = r.below(3);
        for (int i = 0; i < 2; ++i) setRef(w.model->layers[i], w.layer);
        run(0xAF5E90, w.model, {newView(w), 0.25f});
        return about(w.layer->opacity);
    });
}
u32* newParticleWorld(ModelWorld& w) {
    auto* world = fresh<u32>(16);
    auto* camera = fresh<float>(0x80);
    *reinterpret_cast<Matrix*>(camera + 0x60 / 4) = w.matrix();
    camera[0x1C4 / 4] = w.r.number(0.5f, 2);
    world[0x1C / 4] = addressOf(camera);
    world[0x24 / 4] = w.r.chance(10) ? 0 : addressOf(counted(w.r));
    world[0x28 / 4] = 0x5000;
    global<u32>(::game::exe::var::effects::particleWorld) = addressOf(world);
    return world;
}
void models() {
    closeness = 2e-5f;
    setStubs();
    for (u32 f : {0xAF63A0u, 0xAF0520u})
        check(f == 0xAF63A0 ? "buildFrame" : "buildFrameForView", f, 100, [f](Run& run, Random& r) {
            ModelWorld w(run, r);
            u32* world = newParticleWorld(w);
            newStore(w, 4);
            ParticleModel& m = *w.model;
            setRef(m.layers.items, fresh<Ref<Layer>>(1));
            m.layers.count = 1;
            setRef(m.layers[0], w.layer);
            setRef(m.spriteMesh, counted(r));
            setRef(m.distortingMesh, counted(r));
            m.sprites = r.chance(40) ? 0 : r.chance(10) ? 20000 : r.below(9); m.distorting = r.chance(50) ? 0 : r.below(9); m.floating = r.chance(50) ? 0 : r.below(5);
            if (f == 0xAF63A0) run(f, &m, {world[7]}); else run(f, 0, {&m});
            return wordsOf(&m, 0x1B0, 0x1D8) + about(m.opacity) + wordsOf(&m, 0x1F0, 0x1FC) + wordsOf(m.spriteMesh.get(), 0, 0x40) + wordsOf(m.distortingMesh.get(), 0, 0x40) + wordsOf(world, 0x20, 0x30);
        });
    check("goForward", 0xAF0540, 10, [](Run& run, Random& r) { ModelWorld w(run, r); u32* world = newParticleWorld(w); run(0xAF0540, world, {r.below(99)}); return wordsOf(world, 0x20, 0x30); });
    check("floatingMeshOf", 0xAF1130, 2, [](Run& run, Random& r) { ModelWorld w(run, r); return say("%X", run(0xAF1130, newParticleWorld(w))); });
    for (u32 f : {0xAF6C50u, 0xAF7F40u})
        check(f == 0xAF6C50 ? "destroyModel" : "deleteModel", f, 20, [f](Run& run, Random& r) {
            ModelWorld w(run, r);
            newParticleWorld(w);
            auto& pool = global<Pool<PoolBlock<sizeof(ParticleModel), 32>>>(::game::exe::var::effects::modelPool);
            pool.blocks = {};
            pool.firstWithSpace = pool.kNone;
            auto* m = x32::gp<ParticleModel>(run.prepare(0xAF6B60, 0));
            std::memcpy(static_cast<void*>(m), w.model, sizeof(*m));
            auto* emitters = x32::gp<EmitterPool>(run.prepare(0xBF681B, 0, {0x18}));
            if (r.chance(80)) { run.prepare(0xAFD2E0, emitters, {m, 5}); setRef(m->emitters, emitters); }
            const s32 count = r.below(3);
            if (count) m->layers.items.address = run.prepare(0xBF681B, 0, {8});
            m->layers.count = m->layers.capacity = count;
            for (s32 i = 0; i < count; ++i) setRef(m->layers[i], reinterpret_cast<Layer*>(counted(r)));
            setRef(m->kind, reinterpret_cast<SystemKind*>(counted(r)));
            if (r.chance(50)) setRef(m->spriteMesh, counted(r));
            if (r.chance(50)) setRef(m->distortingMesh, counted(r));
            const s32 before = global<s32>(::game::exe::var::effects::modelCount);
            if (f == 0xAF6C50) run(f, m); else run(f, m, {r.below(2)});
            return say("%X %X %X %d ", m->table, m->spriteMesh.address, m->distortingMesh.address, global<s32>(::game::exe::var::effects::modelCount) - before) + say("free %d", pool.blocks[0]->freeCount);
        });
    for (u32 f : {0xAF60B0u, 0xAF62F0u, 0xAF6B60u})
        check(f == 0xAF60B0 ? "giveModel" : f == 0xAF62F0 ? "giveBackModel" : "newModelMemory", f, 10, [f](Run& run, Random& r) {
            ModelWorld w(run, r);
            auto& pool = global<Pool<PoolBlock<sizeof(ParticleModel), 32>>>(::game::exe::var::effects::modelPool);
            pool.blocks = {};
            pool.firstWithSpace = pool.kNone;
            std::vector<u32> places;
            std::string text;
            for (int i = 0; i < 40; ++i) { places.push_back(run(0xAF6B60, 0)); text += say("%X ", places.back()); }
            for (int i = 0; i < 5; ++i) { const s32 n = r.below(static_cast<s32>(places.size())); if (f == 0xAF62F0) run(f, places[n]); else run(0xAF60B0, ::game::exe::var::effects::modelPool, {places[n]}); places.erase(places.begin() + n); }
            for (int i = 0; i < 7; ++i) text += say("%X ", run(0xAF6B60, 0));
            return text + say("%d %d", pool.blocks.count, pool.firstWithSpace);
        });
    check("typeOfModel", 0xAF5AF0, 1, [](Run& run, Random&) { global<u32>(::game::exe::var::effects::modelTypes) = 0x77; return say("%X", run(0xAF5AF0, 0)); });
    check("nameOfModelType", 0xAF5B00, 1, [](Run& run, Random&) { global<u32>(::game::exe::var::effects::modelTypes + 16) = 0x78; return say("%X", run(0xAF5B00, 0)); });
    check("modelIsType", 0xAF6DA0, 10, [](Run& run, Random& r) { for (u32 i = 0; i < 5; ++i) global<u32>(::game::exe::var::effects::modelTypes + 4 * i) = 0x70 + i; return say("%d", run(0xAF6DA0, 0, {0x70 + r.below(6)}) & 0xFF); });
    check("materialFor", 0xAF10F0, 8, [](Run& run, Random& r) { auto* s = fresh<u32>(12); for (u32 i = 0; i < 12; ++i) s[i] = 0x100 + i; return say("%X", run(0xAF10F0, s, {r.below(2), r.below(2)})); });
    check("destroyShaders", 0xAF12A0, 10, [](Run& run, Random& r) {
        static const bool isSet = x32::set_fn(::game::exe::fn::effects::shaderSetEnd, endModel, "end");
        (void)isSet;
        auto* s = fresh<u32>(12);
        for (u32 i = 1; i < 12; ++i) s[i] = i > 1 && r.chance(20) ? 0 : addressOf(counted(r));
        std::vector<s32> users;
        std::vector<CountedObject*> all;
        for (u32 i = 1; i < 12; ++i) if (s[i]) all.push_back(x32::gp<CountedObject>(s[i]));
        run(0xAF12A0, s);
        std::string text = say("%X ", s[0]);
        for (auto* object : all) text += say("%d ", object->users);
        notesOfCase = say("%d", static_cast<int>(notesOfCase.size()));                                                       // the order does not matter
        return text;
    });
    check("copyTraceCorner", 0xAF1C20, 2, [](Run& run, Random& r) { auto* a = reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(fresh<float>(40)) + 15) & ~uintptr_t{15}); for (int i = 12; i < 24; ++i) a[i] = r.number(-5, 5); run(0xAF1C20, a, {a + 12}); return wordsOf(a, 0, 48); });
}
Group g1("effect_stores", stores), g2("effect_layers", layers), g3("effect_models", models);
}  // namespace
}  // namespace effects
