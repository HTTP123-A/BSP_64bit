// scene_foliage_test.cpp - own/scene/foliage.cpp against the exe: made-up cells, cameras and materials; sections and meshes are the game's own.
#include "scene_texture_world.h"
#include "../../own/scene/foliage.h"
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;

namespace {
u32 things;
u32 counted(const char* kind) { auto* t = fresh<u32>(64); t[0] = things; t[1] = 1; names[addressOf(t)] = kind + std::to_string(++serial); return addressOf(t); }
std::string say(const CountedObject* c) { return c ? nameOf(addressOf(c)) + test::say("*%d ", c->users) : "- "; }
u32 lastMesh;
std::string lastPlanes;
struct World {
    Fakes fakes;
    Foliage* all;
    Camera* camera;
    HeightField* ground;
    explicit World(Random& r) {
        fakeLog.clear(); names.clear(); serial = 0; lastMesh = 0; lastPlanes.clear();
        things = addressOf(fresh<u32>(32));
        slot<1>(things, 0, FAKE { note("end " + nameOf(a.self()) + " "); return 0; });
        slot<0>(things, 8, FAKE { return 77 + (a.self() & 0); });
        slot<0>(things, 9, FAKE { return 99 + (a.self() & 0); });
        x32::m32(things) = fakeAddress<0>(FAKE { note("end " + nameOf(a.self()) + " "); return 0; });
        all = fresh<Foliage>();
        x32::m32(0xF8C210) = addressOf(all);
        all->sight = r.number(300, 900); all->nearSight = r.number(50, 400); all->bushShadows = r.chance(50); all->isShown = r.chance(80);
        camera = fresh<Camera>();
        camera->state = kPlaceKnown; camera->worldPlace = kNoChange; camera->worldPlace.place.v = {r.number(-99, 99), 20, r.number(-99, 99)};
        camera->kind = r.chance(70) ? 0 : static_cast<u32>(r.below(8)); camera->nearest = 0.5f; camera->farthest = 5000; camera->known = 0xFF;
        camera->planes.count = 6;
        for (int i = 0; i < 6; ++i) { const Vec3 n = unit({r.number(-1, 1), r.number(-0.3f, 0.3f), r.number(-1, 1)}); camera->planes.entries[i].plane = {n, r.number(-400, -20)}; }
        fakes.replace<0>(0xB70710, FAKE { const auto* c = x32::gp<Camera>(a.self()); const std::string now = test::say("planes %X ", c->known) + about(c->nearest) + about(c->farthest); if (now != lastPlanes) note(now); lastPlanes = now; return a.self() + 0x2F4; });
        ground = fresh<HeightField>(); ground->table = 0xD5D350;
        auto* node = fresh<SceneNode>(); node->state = kPlaceKnown; node->worldPlace = kNoChange; node->worldPlace.place.v = {r.number(-50, 50), 3, r.number(-50, 50)};
        setRef(ground->node, node);
    }
};
u32* newTestMesh() { auto* m = fresh<u32>(0x30); Run{false, 0, 0.0}(0xB73D70, m, {}, 0, false); names[addressOf(m)] = "mesh"; return m; }
std::string sayMesh(u32 at) {
    if (!at) return "no mesh ";
    const auto* m = x32::gp<Mesh>(at);
    std::string s = test::say("mesh*%d ", m->users);
    for (const Ref<Section>& r : m->sections) {
        const Section& c = *r.get();
        s += test::say("[%d: %d %d %d %d %d %d ", c.users, c.kind, c.firstIndex, c.vertices, c.firstVertex, c.triangles, c.copies) + say(c.material.get()) + about(c.distance) + say(c.layout.get());
        for (int i = 0; i < c.streamCount; ++i) s += say(c.streams[i].get()) + test::say("%X ", x32::m32(c.streams[i].address + 0x54));
        s += "] ";
    }
    return s;
}
BushCell* bushCell(Random& r, Vec3 middle, float half, int depth, int& next) {
    auto* c = fresh<BushCell>();
    c->middle = middle; c->half = {half, 10, half}; c->firstIndex = next;
    if (depth > 0 && r.chance(80)) {
        for (int i = 0; i < 4; ++i) if (r.chance(75)) { ++c->quarterCount; setRef(c->quarters[i], bushCell(r, {middle.x + (i & 1 ? half : -half) / 2, middle.y, middle.z + (i & 2 ? half : -half) / 2}, half / 2, depth - 1, next)); }
    } else next += 3 * (1 + r.below(50));
    c->lastIndex = next - 1;
    return c;
}
TreeCell* treeCell(Random& r, Area area, int depth, int& next) {
    auto* c = fresh<TreeCell>();
    c->area = area; c->low = -5; c->high = 25; c->firstTree = next;
    const float x = (area.lowX + area.highX) / 2, z = (area.lowZ + area.highZ) / 2;
    const Area areas[] = {{area.lowX, area.lowZ, x, z}, {x, area.lowZ, area.highX, z}, {x, z, area.highX, area.highZ}, {area.lowX, z, x, area.highZ}};
    if (depth > 0 && r.chance(80)) { for (int i = 0; i < 4; ++i) if (r.chance(75)) { ++c->quarterCount; setRef(c->quarters[i], treeCell(r, areas[i], depth - 1, next)); } }
    else next += 1 + r.below(50);
    c->lastTree = next - 1;
    return c;
}
BushGroup* bushGroup(World& w, Random& r) {
    auto* g = fresh<BushGroup>();
    setRef(g->ground, w.ground);
    int next = 0;
    setRef(g->cells, bushCell(r, {0, 5, 0}, 400, 3, next));
    auto* node = fresh<SceneNode>(); node->state = kPlaceKnown; node->worldPlace = kNoChange; node->worldPlace.place.v = {7, 8, 9}; setRef(g->node, node);
    g->vertices.address = counted("vertices"); g->nearMaterial.address = counted("near"); g->farMaterial.address = counted("far"); g->layout.address = counted("layout");
    g->isShown = r.chance(85);
    return g;
}
void fakeModels(World& w) {
    static u32 table; table = addressOf(fresh<u32>(32));
    slot<1>(table, 13, FAKE { note("place " + about(x32::gp<Matrix>(a[0])->place.v)); return 0; });
    slot<4>(table, 8, FAKE { note(nameOf(a[0]) + test::say(" draw %X %X %X ", a[1], a[2], a[3])); return 0; });
    w.fakes.replace<0>(0xB74EB0, FAKE { note(test::say("model %X ", a.self())); const u32 m = addressOf(fresh<u32>(0x70)); x32::m32(m) = table; names[m] = "model"; return m; });
    w.fakes.replace<1>(0xB75030, FAKE { const u32 self = a.self(); note("called " + text(a[0]) + " "); return self; });
    w.fakes.replace<4>(0xB75170, FAKE { note(test::say("geometry %d ", a[0]) + about(a.real(2)) + about(a.real(3))); lastMesh = a[1]; ++x32::m32(lastMesh + 4); return 0; });
    w.fakes.replace<0>(0xB6DFA0, FAKE { note("forget " + nameOf(a.self()) + " "); return 0; });
}
void fakeStreams(World& w) {
    w.fakes.replace<0>(0xB4B370, FAKE { note(test::say("stream %X ", a.self())); return counted("part"); });
    w.fakes.replace<4>(0xB4A9B0, FAKE { const u32 self = a.self(); note(test::say("part %d %d %X %d ", a[0], a[1], a[2], a[3])); return self; });
}
TreeGroup* treeGroup(World& w, Random& r) {
    auto* g = fresh<TreeGroup>(); int next = 0;
    setRef(g->ground, w.ground); auto* kind = fresh<TreeKind>(); kind->vertices = 44; kind->triangles = 22; setRef(g->kind, kind);
    setRef(g->cells, treeCell(r, {-400, -300, 400, 300}, 3, next));
    g->places.address = counted("places"); x32::m32(g->places.address + 0x58) = 0x1234; g->shape.address = counted("shape"); g->layout.address = counted("layout"); g->material.address = counted("material");
    g->mesh.address = addressOf(newTestMesh()); g->isShown = r.chance(80);
    return g;
}
void picture() {
    compare("sideOf", 0xAE05E0, 200, [](Run& go, Random& r) { auto* p = fresh<Plane>(6); for (int i = 0; i < 6; ++i) p[i] = {unit({r.number(-1, 1), r.number(-1, 1), r.number(-1, 1)}), r.number(-60, 5)}; auto* v = fresh<Vec3>(2); v[0] = {r.number(-20, 20), r.number(-20, 20), r.number(-20, 20)}; v[1] = {r.number(0, 30), r.number(0, 30), r.number(0, 30)};
        return test::say("%d", go(0xAE05E0, r.chance(10) ? 0 : 6, {v, v + 1}, p)); });
    compare("makeBushes", 0xAE1FB0, 60, [](Run& go, Random& r) { World w(r); fakeModels(w); BushGroup* g = bushGroup(w, r); std::string s;
        for (int i = 0; i < 2; ++i) { go(0xAE1FB0, g, {w.camera}); s += sayMesh(lastMesh) + test::say("%d ", g->drawn); }
        s += test::say("%d %d ", g->models.count, g->lock.depth) + about(w.camera->farthest) + test::say("%X ", w.camera->known) + fakeLog; fakeLog.clear();
        go(0xAE1C20, g); return s + test::say("%d ", g->models.count) + fakeLog; });
    compare("drawBushNode", 0xAE23F0, 20, [](Run& go, Random& r) { World w(r); fakeModels(w); BushGroup* g = bushGroup(w, r); if (r.chance(40)) w.camera->kind = 2; auto* node = fresh<u32>(0x70); node[0x184 / 4] = r.chance(80) ? addressOf(g) : 0; auto* order = fresh<u32>(8); order[2] = addressOf(w.camera); names[addressOf(order)] = "order";
        go(0xAE23F0, node, {order, 11, 12, 13}); return fakeLog + sayMesh(lastMesh); });
    compare("sideOfPlane", 0xAE2FE0, 200, [](Run& go, Random& r) { World w(r); auto* c = fresh<TreeCell>(); c->area = {-9, -8, 7, 6}; c->low = -3; c->high = 4; const Vec3 n = unit({r.number(-1, 1), r.number(-1, 1), r.number(-1, 1)}); return test::say("%d", go(0xAE2FE0, c, {n.x, n.y, n.z, r.number(-60, 60), w.ground})); });
    compare("showTrees", 0xAE4CF0, 80, [](Run& go, Random& r) { World w(r); fakeStreams(w); TreeGroup* g = treeGroup(w, r); std::string s;
        if (r.chance(20)) for (int i = 0; i < 6; ++i) w.camera->planes.entries[i].plane.distance = -5000;
        for (int i = 0; i < 2; ++i) { go(0xAE4CF0, g, {w.camera}); s += sayMesh(g->mesh.address) + test::say("%d ", g->drawn); }
        return s + about(w.camera->farthest) + about(w.camera->nearest) + test::say("%X %s%s", w.camera->known, say(g->places.get()).c_str(), say(g->material.get()).c_str()) + fakeLog; });
    compare("showFoliage", 0xAD7A30, 40, [](Run& go, Random& r) { World w(r); fakeModels(w); fakeStreams(w);
        auto fill = [&](auto& v, auto make) { const int n = r.below(3); auto* p = fresh<u32>(n + 1); for (int i = 0; i < n; ++i) p[i] = addressOf(make()); v.first.address = addressOf(p); v.last.address = v.limit.address = addressOf(p + n); };
        fill(w.all->trees, [&] { return treeGroup(w, r); }); fill(w.all->bushes, [&] { BushGroup* g = bushGroup(w, r); plain(0xAE1FB0, g, {w.camera}); return g; });
        w.all->showsCells = r.chance(30); if (r.chance(70)) w.all->effect.address = counted("effect");
        auto* renderer = fresh<u32>(2); renderer[0] = addressOf(fresh<u32>(64)); x32::m32(0xF8D394) = addressOf(renderer);
        slot<1>(renderer[0], 18, FAKE { note("find " + text(a[0]) + " "); return 0x5550; });
        w.fakes.replace<0>(0xAD72A0, FAKE { (void)a; note("cells "); return 0; });
        fakeLog.clear(); go(0xAD7A30, w.all, {r.chance(90) ? w.camera : nullptr, 5});
        std::string s = fakeLog + test::say("%X ", w.all->effect.address == 0x5550); if (w.all->effect && w.all->effect.address != 0x5550) for (u32 i : {0x13Cu, 0x140u, 0x148u, 0x158u}) s += test::say("%X ", x32::m32(w.all->effect.address + i));
        for (const auto& t : w.all->trees) s += sayMesh(t->mesh.address); return s; });
}
void life() {
    compare("readBushCell", 0xAE0F10, 40, [](Run& go, Random& r) { World w(r); static Random* dice; static int depth; dice = &r; depth = 0; auto* file = fresh<u32>(2); file[0] = addressOf(fresh<u32>(32));
        slot<1>(file[0], 14, FAKE { (void)a; return ++depth > 60 ? 0 : static_cast<u32>(dice->below(3)); });
        x32::m32(file[0] + 68) = [] { static u32 at = 0; if (!at) at = takeFakeAddress(); ori::put_fn(at, fakeNumber<1, decltype([](const FakeArguments&) -> double { return dice->number(-9, 9); })>); return at; }();
        auto* v = fresh<Vec3>(2); v[0] = {1, 2, 3}; v[1] = {64, 32, 16}; auto* c = fresh<BushCell>(); go(0xAE0F10, c, {file, v, v + 1, 4.5f});
        std::function<std::string(const BushCell*)> sayCell = [&](const BushCell* b) { std::string s = about(b->middle) + about(b->half) + test::say("%d %d %d (", b->firstIndex, b->lastIndex, b->quarterCount); for (const auto& q : b->quarters) s += q ? sayCell(q.get()) : "- "; return s + ")"; };
        const std::string s = sayCell(c); auto* at = fresh<Ref<BushCell>>(); auto* whole = static_cast<BushCell*>(allocate(sizeof(BushCell))); *whole = *c; setRef(*at, whole); go(0xAE08E0, at); return s + test::say("%d", at->address); });
    compare("readTreeCell", 0xAE5550, 40, [](Run& go, Random& r) { World w(r); static Random* dice; static int depth; dice = &r; depth = 0; auto* file = fresh<u32>(2); file[0] = addressOf(fresh<u32>(32));
        slot<1>(file[0], 14, FAKE { (void)a; return ++depth > 60 ? 0 : static_cast<u32>(dice->below(3)); });
        x32::m32(file[0] + 68) = [] { static u32 at = 0; if (!at) at = takeFakeAddress(); ori::put_fn(at, fakeNumber<1, decltype([](const FakeArguments&) -> double { return dice->number(-9, 9); })>); return at; }();
        auto* area = fresh<Area>(); *area = {-7, -8, 25, 56}; auto* c = fresh<TreeCell>(); go(0xAE5550, c, {file, area});
        std::function<std::string(const TreeCell*)> sayCell = [&](const TreeCell* b) { std::string s = about(b->area.lowX) + about(b->area.lowZ) + about(b->area.highX) + about(b->area.highZ) + about(b->low) + about(b->high) + test::say("%d %d %d (", b->firstTree, b->lastTree, b->quarterCount); if (b->quarterCount) for (const auto& q : b->quarters) s += q ? sayCell(q.get()) : "- "; return s + ")"; };
        const std::string s = sayCell(c); if (r.chance(50)) c->places.address = counted("places"); if (r.chance(50)) c->list.address = addressOf(allocate(20)); go(0xAE4F70, c); return s + test::say("%d %d %d ", c->places.address, c->list.address, c->quarterCount ? c->quarters[0].address : 0) + fakeLog; });
    compare("endBushes", 0xAE1C80, 20, [](Run& go, Random& r) { World w(r); fakeModels(w); BushGroup* g = fresh<BushGroup>(); g->lock.depth = r.below(3); for (auto* c : {&g->layout, &g->vertices, &g->unused2C, &g->farMaterial, &g->nearMaterial}) if (r.chance(60)) c->address = counted("part"); if (r.chance(50)) { auto* n = fresh<u32>(4); names[addressOf(n)] = "node"; g->node.address = addressOf(n); }
        if (r.chance(50)) g->picture.construct("leaf"); if (r.chance(50)) g->normals.construct("bump"); if (r.chance(50)) g->models.append({}); go(0xAE1C80, g); return fakeLog + test::say("%d %d %d %d", g->node.address, g->layout.address, g->models.count, g->lock.depth); });
    compare("setBrightness", 0xAD7140, 10, [](Run& go, Random& r) { World w(r); auto* list = fresh<u32>(3); for (int i = 0; i < 3; ++i) { auto* g = fresh<BushGroup>(); g->nearMaterial.address = counted("near"); g->farMaterial.address = counted("far"); names[addressOf(&g->brightness)] = "number" + std::to_string(i); list[i] = addressOf(g); } w.all->bushes.first.address = addressOf(list); w.all->bushes.last.address = addressOf(list + 3);
        w.fakes.replace<2>(0xB18B20, FAKE { note(nameOf(a.self()) + " " + text(a[0]) + " " + nameOf(a[1]) + about(*x32::gp<float>(a[1]))); return 0; }); go(0xAD7140, w.all, {r.number(0, 2)}); return fakeLog + about(w.all->brightness); });
    compare("refreshPictures", 0xAD60D0, 20, [](Run& go, Random& r) { World w(r); w.all->picturesChanged = r.chance(80); w.all->pictureName.construct("p"); w.all->normalsName.construct("n"); w.all->pictureAtlas.construct("pa"); w.all->normalsAtlas.construct("na"); if (r.chance(50)) w.all->picture.address = 5; if (r.chance(50)) w.all->normals.address = 6; x32::m32(0xF8C26C) = 0x4440;
        w.fakes.replace<1>(0xAF0060, FAKE { note(test::say("%X load ", a.self()) + text(a[0]) + " "); return 0; }); w.fakes.replace<1>(0xAEFA30, FAKE { note("unload " + text(a[0]) + " "); return 0; }); w.fakes.replace<1>(0xAEE150, FAKE { note("find " + text(a[0]) + " "); return 70u + static_cast<u32>(text(a[0]).size()); });
        go(0xAD60D0, w.all); return fakeLog + test::say("%d %X %X", w.all->picturesChanged, w.all->picture.address, w.all->normals.address); });
    for (u32 va : {0xAD5700u, 0xAD5720u}) compare("sight", va, 3, [va](Run& go, Random& r) { World w(r); go(va, w.all); return about(static_cast<float>(go.number)); });
    for (u32 va : {0xAD56F0u, 0xAD5710u}) compare("setSight", va, 3, [va](Run& go, Random& r) { World w(r); go(va, w.all, {3.5f}); return about(w.all->sight) + about(w.all->nearSight); });
}
Group g1("foliage_picture", picture), g2("foliage_life", life);
}  // namespace
