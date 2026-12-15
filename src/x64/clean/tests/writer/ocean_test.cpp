// ocean_test.cpp - own/ocean against the exe: the waves in numbers, then everything that draws, with a made-up renderer.
#include "render_world.h"
#include "../../own/ocean/ocean_types.h"

namespace {
using namespace test;
using namespace test::rec;
using namespace game::ocean;

// ---- made-up objects
template <class T> void fillVector(Vector<T>& v, int count, Random& r, float size) {
    v.construct();
    v.reserve(count);
    v.last = v.limit;
    fillNumbers(v.begin(), static_cast<u32>(count) * sizeof(T), r, size);
}
Spectrum* makeSpectrum(Random& r, bool full = true) {
    static const u32 table = makeTable({{0, "deleteSpectrum", "T"}, {2, "advance", "Tf"}, {3, "frameEnds", "Tf"}, {6, "refresh", "T"}});
    auto* s = make<Spectrum>();
    s->table = table;
    s->users = 1 + r.below(2);
    fillNumbers(&s->windCosine, 0x24, r, 3);
    if (full) for (auto* v : {&s->height, &s->slope}) fillVector(*v, kCells, r, 5);
    return s;
}
WaveField* makeField(Random& r, bool full = true) {
    static const u32 table = makeTable({{5, "reflectionSize", "x", [](Call& c) { *c.at<Size>(1) = {512, 512}; c.leave(c.word(1)); }}});
    static const u32 generatorTable = makeTable({{0, "deleteGenerator", "T"}, {3, "resizeGenerator", "Tww"}});
    auto* f = make<WaveField>();
    fillNumbers(f, sizeof(WaveField), r, 4);
    f->table = table;
    const auto clear = [&](void* from, void* to) { std::memset(from, 0, static_cast<size_t>(static_cast<u8*>(to) - static_cast<u8*>(from))); };
    f->watched.table = kinds.counted;
    f->foam.texture = f->foam.secondTexture = {};
    f->hasFoam = static_cast<u8>(r.below(2));
    f->isSimple = r.chance(20);
    f->reflectsAll = f->isUnderWater = f->hasSmallFloats = 0;
    f->spectrum = {{addressOf(makeSpectrum(r, full))}};
    f->scene = counted<Scene>(thing(kinds.counted, 2));
    f->refractionScene = counted<Scene>(thing(kinds.counted));
    f->reflectionScene = counted<Scene>(thing(kinds.counted));
    f->reflectionCamera.address = makeNode(); f->refractionCamera.address = makeNode(); f->shadowCamera.address = makeNode();
    f->grid.address = makeModel(); f->foamModel.address = r.chance(80) ? makeModel() : 0; f->heightModel.address = makeModel(); f->ringModel.address = makeModel();
    f->unknown600.address = r.chance(50) ? makeNode() : 0;
    for (auto* c : {&f->unknown610, &f->unknownF0, &f->unknown4E8, &f->unknown4F0, &f->underWaterFog}) c->address = r.chance(50) ? thing(kinds.counted, 1 + r.below(2)) : 0;
    f->gridPoints.address = r.chance(80) ? makeStream() : 0;
    f->gridLayout.address = thing(kinds.counted); f->aboveMaterial.address = thing(kinds.counted); f->underMaterial.address = thing(kinds.counted);
    for (auto* t : {&f->heights, &f->lastHeights, &f->reflection, &f->refraction, &f->shadow}) t->address = makeTexture(32, 32);
    f->depth.address = makeSurface(32, 32);
    for (auto* t : {&f->reflectionTargets, &f->refractionTargets, &f->shadowTargets}) t->address = thing(kinds.counted);
    f->gridSize = {static_cast<u32>(2 + r.below(6)), static_cast<u32>(2 + r.below(6))};
    clear(&f->unknown27C, &f->unknown27C + 1); clear(&f->levels, &f->levels + 1); clear(&f->rings, &f->rings + 1); clear(&f->terrains, &f->terrains + 1);
    clear(&f->floating, &f->floating + 1); clear(&f->coverage, &f->coverage + 1);
    auto* g = make<HeightGenerator>();
    g->table = generatorTable; g->users = 2;
    for (auto& t : g->targets) t.address = makeTexture(16, 16);
    for (auto& s : g->streams) s.address = makeStream();
    g->wavesScene.address = thing(kinds.counted); g->heightScene.address = thing(kinds.counted);
    f->generator.address = addressOf(g);
    return f;
}
HeightGenerator* makeGenerator(Random& r) {
    auto* g = make<HeightGenerator>();
    g->table = kinds.counted; g->users = 1;
    for (auto* s : {&g->wavesScene, &g->blurScene, &g->heightScene, &g->vertexScene}) s->address = thing(kinds.counted, 1 + r.below(2));
    for (auto* n : {&g->wavesCamera, &g->blurCamera, &g->heightCamera, &g->vertexCamera, &g->unknown20, &g->unknown38, &g->unknown50}) n->address = makeNode();
    for (auto* t : {&g->wavesTargets, &g->blurTargets, &g->heightTargets, &g->vertexTargets}) t->address = thing(kinds.counted);
    for (auto* m : {&g->blurMaterial, &g->heightMaterial, &g->vertexMaterial}) m->address = thing(kinds.counted);
    for (auto* t : {&g->waves, &g->copy, &g->targets[0], &g->targets[1]}) t->address = makeTexture(16, 16);
    g->vertexHeights.address = r.chance(80) ? makeTexture(16, 16) : 0;
    for (auto* s : {&g->wavesSurface, &g->vertexSurface, &g->copySurface, &g->targetSurfaces[0], &g->targetSurfaces[1]}) { s->address = makeSurface(16, 8); bytes(s->address) = addressOf(make(0x1000)); }
    for (auto& s : g->streams) s.address = makeStream();
    fillNumbers(bytes(g->copySurface.address) ? x32::gp<void>(bytes(g->copySurface.address)) : nullptr, 0x1000, r);
    g->filled = 1;
    WaveField* f = makeField(r, false);
    f->unknown18 = r.number(0.2f, 2);
    setRef(g->field, f);
    return g;
}
Vec4 anyVec(Random& r) { return {r.number(-9, 9), r.number(-9, 9), r.number(-9, 9), r.number(-9, 9)}; }
Vec4* newVec(Random& r) { auto* v = make<Vec4>(); *v = anyVec(r); return v; }
String* newString(const char* text) { auto* s = make<String>(); s->construct(text); return s; }

// ---- the waves in numbers
void testSpectrum() {
    replaceCalls({{0xB95750, "buildSpectrum", "T"}});
    slack = 20;
    check("transformLine", 0xB952D0, 60, 0, {}, [](Run& run, Random& r) {
        auto* line = make<float>(64 * 8);
        fillNumbers(line, 64 * 8, r, 5);
        run(0xB952D0, 0, {r.chance(50) ? 1 : -1, line, line + 64});
    });
    check("transform", 0xB95AA0, 12, 0, {}, [](Run& run, Random& r) {
        auto* v = make<Vector<Complex>>();
        v->reserve(kCells);
        v->last = v->limit;
        setRef(v->first, make<Complex>(kCells * 8));
        v->last.address = v->limit.address = v->first.address + kCells * 8;
        fillNumbers(v->begin(), kCells * 8, r, 2);
        run(0xB95AA0, 0, {-1, v});
    });
    slack = 1;
    check("strengthOf", 0xB94CA0, 400, kNumber, {}, [](Run& run, Random& r) {
        Spectrum* s = makeSpectrum(r, false);
        s->longest = r.number(0.5f, 3); s->shortest = r.number(0.01f, 0.3f); s->alignment = r.number(0.5f, 4); s->amplitude = r.number(1, 100);
        run(0xB94CA0, s, {r.chance(10) ? 0.0f : r.number(-2, 2), r.chance(10) ? 0.0f : r.number(-2, 2)});
    });
    for (const auto& [name, f] : {std::pair{"sampleGrid", 0xB960C0u}, {"sampleSlopeX", 0xB962E0u}, {"sampleSlopeZ", 0xB96450u}})
        check(name, f, 200, kNumber, {}, [f](Run& run, Random& r) { run(f, makeSpectrum(r), {r.chance(70) ? r.number(0, 0.999f) : r.number(-1.5f, 2), r.chance(70) ? r.number(0, 0.999f) : r.number(-1.5f, 2)}); });
    check("sampleHeight", 0x78C890, 200, kNumber, {}, [](Run& run, Random& r) { run(0x78C890, makeField(r), {r.number(-900, 900), r.number(-900, 900)}); });
    check("sampleSlope", 0xBA2B50, 200, 0, {}, [](Run& run, Random& r) { run(0xBA2B50, makeField(r), {make<Vec4>(), r.number(-900, 900), r.number(-900, 900)}); });
    check("setEverything", 0xB96B90, 50, 0, {}, [](Run& run, Random& r) { run(0xB96B90, makeSpectrum(r, false), {5, r.number(-3, 3), 1.5f, 2.5f, 3.5f, 4.5f, 5.5f}); });
    check("setWind", 0xB96C10, 50, 0, {}, [](Run& run, Random& r) { run(0xB96C10, makeSpectrum(r, false), {r.number(-3, 3), r.number(1, 30)}); });
    check("setAmplitude", 0xB96C50, 50, 0, {}, [](Run& run, Random& r) { run(0xB96C50, makeSpectrum(r, false), {r.number(-3, 3), r.number(1, 30)}); });
    check("fillComplex", 0xB96F80, 50, kHeapToo, {}, [](Run& run, Random& r) { run(0xB96F80, make(16), {r.below(40), newVec(r)}); });
    check("fillFloat", 0xB97030, 50, kHeapToo, {}, [](Run& run, Random& r) { run(0xB97030, make(16), {r.below(40), newVec(r)}); });
    check("construct", 0xB97100, 3, 0, {}, [](Run& run, Random&) {
        auto* s = make<Spectrum>();
        run(0xB97100, s);
        for (auto* v : {&s->initial, &s->height, &s->shift, &s->slope}) { record({0, "sizes", "T"}, cpu()); records.back().words = {static_cast<u32>(v->size()), static_cast<u32>(v->capacity())}; v->construct(); }
        for (auto* v : {&s->frequency, &s->choppiness}) { record({0, "sizes", "T"}, cpu()); records.back().words = {static_cast<u32>(v->size()), static_cast<u32>(v->capacity())}; v->construct(); }
    });
    check("destruct", 0xB96DA0, 10, 0, {}, [](Run& run, Random& r) { Spectrum* s = makeSpectrum(r, r.chance(50)); if (r.chance(50)) for (auto* v : {&s->initial, &s->shift}) fillVector(*v, 9, r, 5); if (r.chance(50)) for (auto* v : {&s->frequency, &s->choppiness}) fillVector(*v, 9, r, 5); run(0xB96DA0, s); });
}
const Group spectrumGroup("spectrum", [] { makeRenderWorld(); testSpectrum(); });

// ---- settings
void testSettings() {
    replaceCalls({{0xB95750, "buildSpectrum", "T"}});
    for (u32 f : {0xB99E60u, 0xB99E90u, 0xB99EC0u, 0xB99F00u, 0xB99F60u, 0xB99F90u, 0xB9A180u, 0xB99FC0u})
        check("colour", f, 10, 0, {}, [f](Run& run, Random& r) { WaveField* w = makeField(r, false); run(f, w, {newVec(r)}); });
    check("setUnderWaterIndex", 0xB9A2C0, 10, 0, {}, [](Run& run, Random& r) { run(0xB9A2C0, makeField(r, false), {r.number(1, 2)}); });
    check("setLayers", 0xB9A3F0, 30, 0, {}, [](Run& run, Random& r) { WaveField* w = makeField(r, false); Vec4* a = newVec(r); run(0xB9A3F0, w, {a, newVec(r)}); });
    check("fieldWind", 0xB9A450, 30, 0, {}, [](Run& run, Random& r) { run(0xB9A450, makeField(r, false), {r.number(-3, 3), r.number(1, 30)}); });
    check("setPatch", 0xB9A4C0, 30, 0, {}, [](Run& run, Random& r) { run(0xB9A4C0, makeField(r, false), {r.number(-3, 3), r.number(1, 30), r.number(1, 30)}); });
    check("setSpectrum", 0xB9DD90, 100, 0, {}, [](Run& run, Random& r) { WaveField* w = makeField(r, false); run(0xB9DD90, w, {r.chance(20) ? w->spectrum.get() : r.chance(80) ? makeSpectrum(r, false) : nullptr}); });
    for (u32 f : {0xB9DB50u, 0xB9DE30u}) check("setWaterTexture", f, 40, 0, {}, [f](Run& run, Random& r) { startRenderer(); run(f, makeField(r, false), {newString(r.chance(75) ? "sky.dds" : "")}); });
    check("setFoam", 0xB9E8B0, 200, 0, {}, [](Run& run, Random& r) {
        startRenderer();
        WaveField* w = makeField(r, false);
        String* a = newString(r.chance(80) ? "foam.dds" : "");
        run(0xB9E8B0, w, {r.below(2), r.number(1, 9), r.number(1, 9), r.number(1, 9), r.number(1, 9), r.number(1, 9), r.number(1, 9), a, newString(r.chance(75) ? "second.dds" : "")});
    });
    check("setUnderWaterFog", 0xB9DBB0, 30, 0, {}, [](Run& run, Random& r) { WaveField* w = makeField(r, false); run(0xB9DBB0, w, {r.chance(80) ? thing(kinds.counted) : 0u, 1.0f, 2.0f, 3.0f, 4.0f}); });
    check("reflectionSize", 0xB9A3B0, 3, kResult, {}, [](Run& run, Random&) { run(0xB9A3B0, 0, {make(16)}); });
    check("createPictures", 0xB9DC20, 60, 0, {}, [](Run& run, Random& r) {
        startRenderer();
        WaveField* w = makeField(r, false);
        auto* size = make<Size>();
        *size = {300, 200};
        run(0xB9DC20, w, {r.chance(50) ? 23 : 21, size});
    });
}
const Group settingsGroup("settings", [] { makeRenderWorld(); testSettings(); });

// ---- coverage
Coverage* makeCoverage(Coverage* c, Random& r) {
    *c = {};
    c->owner.address = makeNode();
    const int width = 1 + r.below(20), height = 1 + r.below(20);
    c->mask.resize(width * height);
    for (u8& m : c->mask) m = static_cast<u8>(r.below(256));
    c->low = {r.number(-100, 0), r.number(-100, 0)};
    c->high = {r.number(1, 100), r.number(1, 100)};
    c->inverseSize = {1 / (c->high.x - c->low.x), 1 / (c->high.y - c->low.y)};
    c->width = static_cast<float>(width); c->height = static_cast<float>(height);
    return c;
}
void addCoverages(WaveField* w, Random& r, int count) {
    for (int i = 0; i < count; ++i) { Coverage c; makeCoverage(&c, r); w->coverage.append(c); }
}
void sayCoverage(const Array<Coverage>& all) {
    for (const Coverage& c : all) {
        Record rec{"coverage", {c.owner.address, word(c.low.x), word(c.low.y), word(c.high.x), word(c.high.y), word(c.inverseSize.x), word(c.inverseSize.y), word(c.width), word(c.height)}, {}};
        for (u8 m : c.mask) rec.text += test::say("%02X", m);
        records.push_back(rec);
    }
}
void testCoverage() {
    check("averageOfFour", 0xB9A990, 40, 0, {}, [](Run& run, Random& r) { float* p[5]; for (float*& one : p) fillNumbers(one = make<float>(24), 24, r, 5); run(0xB9A990, p[0], {p[1], p[2], p[3], p[4], r.chance(20) ? 0.0f : r.number(-0.2f, 1)}); });
    check("coverageAt", 0xB9CF50, 500, kNumber, {}, [](Run& run, Random& r) { WaveField* w = makeField(r, false); addCoverages(w, r, r.below(3)); run(0xB9CF50, w, {r.number(-120, 120), r.number(-120, 120)}); });
    check("readMask", 0xB9E170, 150, kAnswer, {}, [](Run& run, Random& r) {
        startRenderer();
        const int size = r.chance(80) ? 4 << r.below(7) : 1024;
        const u32 t = r.chance(90) ? makeTexture(static_cast<u32>(size), static_cast<u32>(size), static_cast<u32>(r.below(6))) : 0;
        auto* c = make<Coverage>();
        run(0xB9E170, 0, {t, c});
        Array<Coverage> one{{addressOf(c)}, 1, 1};
        sayCoverage(one);
        c->mask = {};
    });
    const auto terrain = [](Random& r, bool damps) {
        const u32 m = makeModel(1 + r.below(3));
        Geometry& g = *as<Node>(m)->geometry.get();
        for (u32 i = 0; i < g.sectionCount; ++i) {
            Material& material = *g.sections[i]->material.get();
            auto* name = newString(damps && r.chance(60) ? "shaders/oceanwavedamp.mshd" : "shaders/land.mshd");
            material.effect.address = addressOf(name);
            material.textureCount = static_cast<s16>(r.below(2));
            material.firstTexture.address = makeTexture(8, 8, 3);
        }
        return m;
    };
    for (u32 f : {0xBA0C00u, 0xBA1370u}) check(f == 0xBA0C00 ? "addNode" : "addTerrain", f, 300, 0, {}, [=](Run& run, Random& r) {
        startRenderer();
        WaveField* w = makeField(r, false);
        const u32 parent = terrain(r, true), a = terrain(r, r.chance(50)), b = terrain(r, false);
        as<Node>(parent)->firstChild.address = a; as<Node>(a)->next.address = b;
        if (f == 0xBA0C00) run(f, w, {makeNode(), parent}); else run(f, w, {parent});
        sayCoverage(w->coverage);
        for (const Floating& x : w->floating) records.push_back({"floating", {x.owner.address, x.node.address}, {}});
        for (const auto& x : w->terrains) records.push_back({"terrain", {x.address}, {}});
        w->coverage = {}; w->floating = {}; w->terrains = {};
    });
    check("removeTerrain", 0xB9FE00, 200, 0, {}, [](Run& run, Random& r) {
        WaveField* w = makeField(r, false);
        addCoverages(w, r, r.below(5));
        const u32 gone = makeNode();
        for (Coverage& c : w->coverage) if (r.chance(50)) c.owner.address = gone;
        for (int i = r.below(5); i > 0; --i) w->floating.append({{r.chance(50) ? gone : makeNode()}, {makeNode()}});
        for (int i = r.below(5); i > 0; --i) w->terrains.append({r.chance(40) ? gone : makeNode()});
        run(0xB9FE00, w, {gone});
        sayCoverage(w->coverage);
        for (const Floating& x : w->floating) records.push_back({"floating", {x.owner.address, x.node.address}, {}});
        for (const auto& x : w->terrains) records.push_back({"terrain", {x.address}, {}});
        w->coverage.items.address = 0; w->floating.items.address = 0; w->terrains.items.address = 0;
        w->coverage.capacity = w->floating.capacity = w->terrains.capacity = 0;
    });
    const auto mask = [](Random& r) { auto* a = make<Array<u8>>(); a->resize(r.chance(20) ? 0 : r.below(60)); for (u8& m : *a) m = static_cast<u8>(r.below(256)); return a; };
    const auto sayMask = [](Array<u8>* a) { std::string t; for (u8 m : *a) t += test::say("%02X", m); records.push_back({"mask", {static_cast<u32>(a->count), static_cast<u32>(a->capacity)}, t}); a->items.address = 0; };
    for (u32 f : {0xB9D2B0u, 0xB9DF80u}) check("mask size", f, 60, 0, {}, [=](Run& run, Random& r) { auto* a = mask(r); run(f, a, {r.below(100)}); sayMask(a); });
    check("assignMask", 0xB9E5D0, 60, 0, {}, [=](Run& run, Random& r) { auto *a = mask(r), *b = mask(r); run(0xB9E5D0, a, {b}); sayMask(a); sayMask(b); });
    check("copyCoverage", 0xB9ED40, 30, 0, {}, [](Run& run, Random& r) { auto* a = make<Array<Coverage>>(); a->reserve(1); a->count = 1; auto* from = makeCoverage(make<Coverage>(), r); run(0xB9ED40, &(*a)[0], {from}); sayCoverage(*a); a->items.address = 0; });
    for (u32 f : {0xB9EDA0u, 0xB9EFA0u}) check("coverages size", f, 120, 0, {}, [f](Run& run, Random& r) { WaveField* w = makeField(r, false); addCoverages(w, r, r.below(4)); if (w->coverage.count && r.chance(40)) { Coverage& c = w->coverage[0]; release(c.mask.items.get()); c.mask.items.address = 0; c.mask.count = c.mask.capacity = 0; } run(f, &w->coverage, {r.below(6)}); if (f == 0xB9EDA0) sayCoverage(w->coverage); w->coverage.items.address = 0; });
    const auto level = [](Level* l, Random& r) { *l = {}; resizeLevel(l, 1 + r.below(5), 1 + r.below(5)); fillNumbers(l->cells.get(), static_cast<u32>(l->width * l->height) * 24, r); return l; };
    const auto sayLevel = [](Level* l, int w, int h) { Record rec{"level", {static_cast<u32>(l->width), static_cast<u32>(l->height)}, {}}; for (int y = 0; y < h; ++y) addWords(rec, addressOf(l->cells.get() + y * l->width), 6 * w); records.push_back(rec); l->cells.address = 0; };
    check("destroyCoverage", 0xB9E6B0, 10, 0, {}, [](Run& run, Random& r) { auto* c = make<Coverage>(); makeCoverage(c, r); run(0xB9E6B0, c); c->mask.items.address = 0; c->mask.count = c->mask.capacity = 0; });
    check("resizeLevel", 0xB9D490, 60, 0, {}, [=](Run& run, Random& r) { Level* l = level(make<Level>(), r); const int w = l->width, h = l->height, nw = 1 + r.below(9), nh = 1 + r.below(9); run(0xB9D490, l, {nw, nh}); sayLevel(l, std::min(w, nw), std::min(h, nh)); });
    check("assignLevel", 0xB9E0C0, 60, 0, {}, [=](Run& run, Random& r) { Level *a = level(make<Level>(), r), *b = level(make<Level>(), r); if (r.chance(10)) { run(0xB9E0C0, a, {a}); sayLevel(a, a->width, a->height); return; } if (r.chance(20)) (r.chance(50) ? b->width : b->height) = 0; run(0xB9E0C0, a, {b}); sayLevel(a, a->width, a->height); sayLevel(b, b->width, b->height); });
    for (u32 f : {0xB9E7A0u, 0xB9EF20u}) check("levels size", f, 40, 0, {}, [=](Run& run, Random& r) { auto* a = make<Array<Level>>(); for (int i = r.below(4); i > 0; --i) { Level l; level(&l, r); a->append(l); } run(f, a, {r.below(6)}); for (Level& l : *a) sayLevel(&l, l.width, l.height); a->items.address = 0; });
}
const Group coverageGroup("coverage", [] { makeRenderWorld(); testCoverage(); });

// ---- every frame
Ring* addTestRing(WaveField* w, Random& r) { auto* ring = make<Ring>(); fillNumbers(ring, sizeof(Ring), r, 20); ring->radius = std::fabs(ring->radius) + 1; ring->life = 3; w->rings.append({addressOf(ring)}); return ring; }
void testField() {
    replaceCalls({{0xB9AE00, "projector", "Tw"}, {0xB9F0A0, "reflections", "Tw"}, {0xB0D160, "smallPicture", "Tb"}, {0xBA5610, "fieldPictures", "T"}, {0xBA7530, "fillPasses", "Tww"}, {0xBA1400, "fieldBase", "Tw"},
        {0xC2DFCE, "toSmallFloats", "xVw", [](Call& c) { for (int i = 0; i < 4; ++i) c.at<u16>(1)[i] = static_cast<u16>(static_cast<s32>(c.at<float>(2)[i] * 10)); }}});
    check("computeCorners", 0xB9CA00, 40, 0, {}, [](Run& run, Random& r) { run(0xB9CA00, makeField(r, false)); });
    check("updateRings", 0xB9CB80, 40, 0, {}, [](Run& run, Random& r) { WaveField* w = makeField(r, false); for (int i = r.below(5); i > 0; --i) addTestRing(w, r); run(0xB9CB80, w); });
    check("addRing", 0xB9E3F0, 40, kResult | kHeapToo, {}, [](Run& run, Random& r) { WaveField* w = makeField(r, false); for (int i = r.below(5); i > 0; --i) addTestRing(w, r); Vec4* at = newVec(r); run(0xB9E3F0, w, {at, r.number(7, 90), r.number(1, 9), r.number(1, 9)}); });
    check("removeRing", 0xB9E4A0, 40, 0, {}, [](Run& run, Random& r) { WaveField* w = makeField(r, false); Ring* ring = nullptr; for (int i = r.below(5); i > 0; --i) ring = addTestRing(w, r); run(0xB9E4A0, w, {ring}); });
    check("computeProjections", 0xB9AB60, 20, 0, {}, [](Run& run, Random& r) { startRenderer(); run(0xB9AB60, makeField(r, false)); });
    check("update", 0xBA0090, 150, 0, {0x1090494}, [](Run& run, Random& r) {
        startRenderer();
        HeightGenerator* g = makeGenerator(r);
        WaveField* w = makeField(r, false);
        w->generator.address = addressOf(g); setRef(g->field, w); w->unknown18 = 0.7f;
        for (int i = r.below(3); i > 0; --i) { auto* f = reinterpret_cast<Floating*>(make(16)); f->owner.address = makeNode(); f->node.address = makeNode(); w->floating.append(*f); }
        run(0xBA0090, w, {makeNode(), r.number(0, 60)});
    });
    check("buildGrid", 0xBA5240, 100, 0, {}, [](Run& run, Random& r) { startRenderer(); run(0xBA5240, makeField(r, false)); });
    check("setQuality", 0xBA6BD0, 20, 0, {0xE130BC}, [](Run& run, Random& r) { startRenderer(); WaveField* w = makeField(r, false); w->isSimple = r.chance(70); run(0xBA6BD0, w, {r.below(3)}); });
    check("uploadHeights", 0xBA5030, 10, 0, {}, [](Run& run, Random& r) {
        WaveField* w = makeField(r, false);
        const u32 t = makeTexture(16, 16, 3);
        bytes(t) = addressOf(make(0x1000));
        w->heights.address = t;
        auto* levels = make<Level>(3 * sizeof(Level));
        for (int i = 0; i < 3; ++i) { levels[i] = {16 >> i, 16 >> i, {addressOf(make(256 * 24))}}; fillNumbers(levels[i].cells.get(), 256 * 24, r); }
        w->levels = {{addressOf(levels)}, 3, 3};
        run(0xBA5030, w);
    });
    check("nothing", 0xBA2470, 2, kResult, {}, [](Run& run, Random&) { run(0xBA2470, 0, {1, 2, 3}); });
    for (u32 f : {0xBA6C40u, 0xBA6FB0u}) check(f == 0xBA6C40 ? "field construct" : "field create", f, 10, kResult | kHeapToo, {}, [f](Run& run, Random& r) {
        startRenderer();
        WaveField* w = makeField(r, false);
        w->shadow.address = w->shadowTargets.address = w->shadowCamera.address = 0;
        if (f == 0xBA6C40) { run(f, w, {w->scene, r.below(2)}); return; }
        run(f, w->scene.get(), {}, r.below(2));
    });
    check("field destruct", 0xBA24B0, 200, 0, {}, [](Run& run, Random& r) {
        WaveField* w = makeField(r, r.chance(30));
        addCoverages(w, r, r.below(3));
        w->foam.texture.construct("a.dds");
        loseSome(w, sizeof(WaveField), r);
        run(0xBA24B0, w);
        for (u32* at : {&w->coverage.items.address, &w->foam.texture.characters.address, &w->foam.secondTexture.characters.address}) *at = 0;
        w->coverage.count = w->coverage.capacity = 0;
    });
}
const Group fieldGroup("field", [] { makeRenderWorld(); testField(); });

// ---- height generator
void testHeights() {
    replaceCalls({{0xBA7530, "fillPasses", "Tww"}});
    check("renderHeights", 0xBA8EE0, 100, 0, {}, [](Run& run, Random& r) { const u32 eye = makeNode(); as<Node>(eye)->flags = r.chance(50) ? 2 : 0; run(0xBA8EE0, makeGenerator(r), {makeTexture(8, 8), eye}); });
    check("readBack", 0xBB3CE0, 10, 0, {}, [](Run& run, Random& r) { startRenderer(); HeightGenerator* g = makeGenerator(r); if (!g->vertexHeights) g->vertexHeights.address = makeTexture(16, 16); run(0xBB3CE0, g); });
    check("createStreams", 0xBB3DB0, 60, 0, {}, [](Run& run, Random& r) { startRenderer(); HeightGenerator* g = makeGenerator(r); for (auto& s : g->streams) { if (r.chance(25)) s.address = 0; else s->users = 1 + r.below(2); } run(0xBB3DB0, g, {1 + r.below(5), 1 + r.below(6)}); });
    check("resizeHeights", 0xBB3EE0, 10, 0, {}, [](Run& run, Random& r) { startRenderer(); run(0xBB3EE0, makeGenerator(r), {5, 6}); });
    check("heights base", 0xBA94F0, 10, 0, {}, [](Run& run, Random& r) { startRenderer(); WaveField* w = makeField(r, false); auto* g = make<HeightGenerator>(); run(0xBA94F0, g, {w, 5, 6, newVec(r)}); });
    check("heights construct", 0xBB3AB0, 10, 0, {}, [](Run& run, Random& r) { startRenderer(); WaveField* w = makeField(r, false); auto* g = make<HeightGenerator>(); run(0xBB3AB0, g, {w, 5, 6, newVec(r)}); });
    check("heights create", 0xBB3C60, 10, kHeapToo | kResult, {}, [](Run& run, Random& r) { startRenderer(); WaveField* w = makeField(r, false); run(0xBB3C60, w, {6, newVec(r)}, 5); });
    check("heights destruct", 0xBA71C0, 200, 0, {}, [](Run& run, Random& r) { HeightGenerator* g = makeGenerator(r); const auto field = g->field; loseSome(g, sizeof(HeightGenerator), r); g->field = field; run(0xBA71C0, g); });
    for (u32 f : {0xBA7080u, 0xBA7090u}) check("which", f, 10, kResult, {}, [f](Run& run, Random& r) { HeightGenerator* g = makeGenerator(r); g->shown = static_cast<u32>(r.below(2)); if (f == 0xBA7080) run(f, g); else run(f, g, {r.below(2)}); });
    check("setWaveScale", 0xBA70F0, 10, 0, {}, [](Run& run, Random& r) { HeightGenerator* g = makeGenerator(r); run(0xBA70F0, g, {newVec(r)}); });
    check("setViewportSize", 0xBA7120, 10, 0, {}, [](Run& run, Random& r) { run(0xBA7120, makeGenerator(r), {5, 6}); });
}
const Group heightsGroup("heights", [] { makeRenderWorld(); testHeights(); });

// ---- under water
LayerSettings* makeSettings(LayerSettings* s, Random& r, u32 count) {
    s->texture.construct("beam.dds");
    s->count = count;
    s->speed = r.number(0.5f, 2);
    s->colour = {0.1f, 0.2f, 0.3f, 0.4f};
    for (float& v : s->values) v = r.number(0.05f, 0.9f);
    s->values[0] = 30; s->values[1] = r.chance(20) ? -1.0f : 4.0f; s->values[2] = 40; s->values[3] = 2; s->values[4] = 1.5f; s->values[5] = 300; s->values[6] = 900; s->values[7] = 2000; s->values[12] = r.chance(20) ? 0.0f : 2.0f; s->values[13] = r.chance(20) ? 0.0f : 3.0f;
    return s;
}
Handle* handleOf(void* object) { auto* h = as<Handle>(thing(kinds.counted, 2)); h->object.address = addressOf(object); return h; }
Beams* makeBeams(Random& r, u32 count) {
    auto* b = make<Beams>();
    b->table = kinds.counted; b->users = 1;
    makeSettings(&b->settings, r, count);
    WaveField* w = makeField(r, true);
    w->inversePatchSize = 0.01f;
    b->scene.address = addressOf(handleOf(x32::gp<void>(thing(kinds.counted))));
    b->field.address = addressOf(handleOf(&w->watched));
    b->model.address = makeModel(); b->geometry.address = thing(kinds.counted); b->section.address = addressOf(makeSection());
    b->indexes.address = makeIndexes(); b->points.address = makeStream(); b->layout.address = thing(kinds.counted);
    struct Light { u8 a[0x1E0]; Vec3 direction; };
    auto* light = make<Light>(); light->direction = {r.number(-1, 1), r.number(-1, -0.2f), r.number(-1, 1)};
    auto* node = make<u32>(16); node[2] = addressOf(light);
    auto* head = make<u32>(16); head[0] = addressOf(node);
    auto* group = make<u32>(0x40); group[7] = addressOf(head);
    as<u32>(b->model.address + 0x170)[0] = addressOf(group);
    b->count = b->shown = count;
    b->fadeIn = 2; b->fadeOut = 3; b->inverseFadeIn = 0.5f; b->inverseFadeOut = 1.0f / 3;
    b->now = r.chance(20) ? -1.0f : r.number(1, 4);
    setRef(b->memory, make<Beam>(count * sizeof(Beam) + 16));
    setRef(b->beams, make<Ref<Beam>>(count * 4 + 16));
    for (u32 i = 0; i < count; ++i) { Beam& beam = b->memory[i]; beam = {{r.number(-40, 40), 0, r.number(-40, 40)}, r.chance(20) ? -1.0f : r.number(0, 4), r.chance(50) ? -1.0f : r.number(0, 12)}; setRef(b->beams[i], &beam); }
    return b;
}
Dust* makeDust(Random& r, u32 count) {
    auto* d = make<Dust>();
    d->table = kinds.counted; d->users = 1;
    makeSettings(&d->settings, r, count);
    d->scene.address = addressOf(handleOf(x32::gp<void>(thing(kinds.counted))));
    d->model.address = makeModel(); d->indexes.address = makeIndexes(); d->points.address = makeStream(); d->layout.address = thing(kinds.counted);
    return d;
}
void forgetTexture(LayerSettings& s) { records.push_back({"texture", {}, test::say(s.texture)}); s.texture = {}; }
u32 dice;
void testUnderWater() {
    replaceCalls({{0xBA2C20, "random", "", [](Call& c) { c.leave(dice = dice * 1664525 + 1013904223); }},
        {0x4FB850, "", "x", [](Call& c) { *as<u32>(c.self()) = 0x11223344; c.leave(c.self()); }}});
    slack = 5;                                                            // made-up waves jump from cell to cell: the last digits of a place matter
    check("updateBeams", 0xBA2FF0, 300, 0, {}, [](Run& run, Random& r) {
        Beams* b = makeBeams(r, static_cast<u32>(r.below(6)));
        const u32 eye = makeNode();
        as<Node>(eye)->world.place.v = {r.number(-9, 9), r.chance(80) ? r.number(-30, -1) : 3.0f, r.number(-9, 9)};
        dice = 7;
        run(0xBA2FF0, b, {eye, r.number(4, 6)});
        b->settings.texture = {};
    });
    slack = 1;
    for (u32 f : {0x4C62A0u, 0x4C63E0u}) check("construct settings", f, 2, 0, {}, [f](Run& run, Random&) { auto* s = make<LayerSettings>(); run(f, s); forgetTexture(*s); });
    check("assignBeams", 0x78D9F0, 10, 0, {}, [](Run& run, Random& r) { Beams* b = makeBeams(r, 2); auto* s = makeSettings(make<LayerSettings>(), r, 4); run(0x78D9F0, b, {s}); forgetTexture(b->settings); });
    check("assignDust", 0x78D940, 10, 0, {}, [](Run& run, Random& r) { Dust* b = makeDust(r, 2); auto* s = makeSettings(make<LayerSettings>(), r, 4); run(0x78D940, b, {s}); forgetTexture(b->settings); });
    const auto handles = [](Random& r) { auto* h = make<Counted<Handle>>(32); for (int i : {0, 4}) if (r.chance(75)) { h[i].address = addressOf(handleOf(nullptr)); h[i]->users = 1 + r.below(2); } return h; };
    check("constructBeams", 0xBA3A60, 40, 0, {}, [=](Run& run, Random& r) { auto* b = make<Beams>(); auto* h = handles(r); run(0xBA3A60, b, {h, h + 4}); forgetTexture(b->settings); });
    check("constructDust", 0xBA43B0, 40, 0, {}, [=](Run& run, Random& r) { auto* b = make<Dust>(); run(0xBA43B0, b, {handles(r)}); forgetTexture(b->settings); });
    check("destructBeams", 0xBA2E60, 100, 0, {}, [](Run& run, Random& r) { Beams* b = makeBeams(r, 0); if (r.chance(50)) b->memory.address = 0; if (r.chance(50)) b->beams.address = 0; loseSome(b, sizeof(Beams), r); run(0xBA2E60, b); b->model.address = 0; b->settings.texture = {}; });
    check("destructDust", 0xBA42A0, 100, 0, {}, [](Run& run, Random& r) { Dust* b = makeDust(r, 2); loseSome(b, sizeof(Dust), r); run(0xBA42A0, b); b->model.address = 0; b->settings.texture = {}; });
    check("initializeBeams", 0xBA3BD0, 100, kHeapToo, {}, [](Run& run, Random& r) {
        startRenderer();
        Beams* b = makeBeams(r, static_cast<u32>(r.below(4)));
        if (r.chance(80)) b->points.address = b->indexes.address = 0;
        b->layout.address = b->section.address = b->geometry.address = 0;
        run(0xBA3BD0, b);
    });
    check("updateDust", 0xBA40F0, 30, 0, {}, [](Run& run, Random& r) { Dust* b = makeDust(r, static_cast<u32>(r.below(3))); const u32 eye = makeNode(); as<Node>(eye)->world.place.v.y = r.number(-9, 9); run(0xBA40F0, b, {eye, 5.0f}); b->settings.texture = {}; });
}
void testDust() {                                                         // with the real random numbers: the exe has them built in here
    resetGlobals = true;
    replaceCalls({{0x4FB850, "", "x", [](Call& c) { *as<u32>(c.self()) = 0x11223344; c.leave(c.self()); }}});
    check("initializeDust", 0xBA44F0, 60, 0, {}, [](Run& run, Random& r) { startRenderer(); Dust* b = makeDust(r, static_cast<u32>(r.below(4))); b->layout.address = 0; global<u32>(0xE13A88) = 0x270; run(0xBA44F0, b); b->settings.texture = {}; });
}
const Group dustGroup("dust", [] { makeRenderWorld(); testDust(); });
const Group waterGroup("underwater", [] { makeRenderWorld(); testUnderWater(); });
}  // namespace
