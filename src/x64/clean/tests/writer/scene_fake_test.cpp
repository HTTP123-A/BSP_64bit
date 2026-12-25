// scene_fake_test.cpp - functions of own/scene that work on living game objects: the objects and their functions are made up, the order and content of the calls is compared.
#include "fakes.h"
#include "../../own/scene/resources.h"
#include <cmath>
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
u32 at(u32 object, u32 offset) { return x32::m32(object + offset); }
std::string near(float v) { return say("%.4g ", static_cast<double>(v)); }
constexpr u32 kId = 0x1E0;                                                // every made-up object carries its number here
#define FAKE [](const FakeArguments& a) -> u32

u32* entityTable() {
    u32* t = fresh<u32>(80);
    t[0] = fakeAddress<0>(FAKE { note(say("delete %d ", at(a.self(), kId))); return 0; });
    t[2] = fakeAddress<0>(FAKE { note("make "); const u32 maker = a.self(); u32* e = fresh<u32>(256); e[0] = at(maker, 0); e[kId / 4] = 50 + at(maker, kId); return word(e); });
    t[23] = fakeAddress<1>(FAKE { note(say("kind? %d ", a[0])); return at(a.self(), 0x1E4); });
    t[38] = fakeAddress<3>(FAKE { std::string s = say("place %d %d ", a[0], a[1]); for (u32 i = 0; i < 16; ++i) s += say("%X ", at(a[2], 4 * i)); note(s); return 0; });
    t[40] = fakeAddress<0>(FAKE { note(say("start %d ", at(a.self(), kId))); return 0; });
    t[54] = fakeAddress<0>(FAKE { std::string s = say("refresh %d at ", at(a.self(), kId)); for (u32 i = 0; i < 16; ++i) s += say("%X ", at(a.self(), 0x74 + 4 * i)); note(s); return 0; });
    t[69] = fakeAddress<1>(FAKE { note(say("owner %d of %d ", a[0] ? at(a[0], kId) : 0, at(a.self(), kId))); return 0; });
    t[70] = fakeAddress<0>(FAKE { note("hide "); x32::m8(a.self() + 0x5C) = 0; return 0; });
    t[71] = fakeAddress<0>(FAKE { note("show "); x32::m8(a.self() + 0x5C) = 1; return 0; });
    return t;
}
u32* makeEntity(u32 number) { u32* e = fresh<u32>(256); e[0] = word(entityTable()); e[kId / 4] = number; return e; }

u32* game;                                                                // the game object
void startGame() {
    game = fresh<u32>(0x1EE0 / 4);
    global<u32>(0xE188A8) = word(game);
    game[0x19CC / 4] = 1234;
    fakeLog.clear();
}
u32 isInView;
void fakeView(Fakes& fakes) {
    fakes.replace<1>(0x4B48E0, FAKE { std::string s = "seen? "; for (u32 i = 0; i < 6; ++i) { float f; const u32 v = at(a[0], 4 * i); std::memcpy(&f, &v, 4); s += near(f); } note(s); return isInView; });
    fakes.replace<1>(0x926D90, FAKE { note(say("end %d by %d ", at(a.self(), kId), a[0])); return 0; });
}

void proxies() {
    compare("updateProxy", 0x484BC0, 100, [](Run& go, Random& r) {
        Fakes fakes; startGame(); fakeView(fakes);
        u32* proxy = makeEntity(3); proxy[8] = word(makeEntity(7)); if (r.chance(50)) proxy[9] = word(makeEntity(8));
        for (int i = 10; i < 32; ++i) reinterpret_cast<float*>(proxy)[i] = r.number(-5, 5);
        for (int i = 0; i < 3; ++i) { isInView = static_cast<u32>(r.below(2)); go(0x484BC0, proxy, {0}); note(say("has %d; ", proxy[9] != 0)); }
        return fakeLog; });
    compare("hideTraffic", 0x487940, 60, [](Run& go, Random& r) {
        Fakes fakes; startGame(); fakeView(fakes);
        u32* g = fresh<u32>(64); u32* list = fresh<u32>(5); const s32 n = r.below(5); g[9] = static_cast<u32>(n); g[29] = word(list); g[30] = word(list + n); g[37] = static_cast<u32>(r.below(2));
        for (s32 i = 0; i < n; ++i) if (r.chance(70)) list[i] = word(makeEntity(static_cast<u32>(i)));
        go(0x487940, g); for (s32 i = 0; i < n; ++i) note(say("%d", list[i] != 0)); return fakeLog + say(" %d", g[37]); });
    compare("updateSoldier", 0x48A010, 500, [](Run& go, Random& r) {
        Fakes fakes; startGame(); fakeView(fakes); isInView = r.chance(80);
        static float angle, settings[8]; angle = r.number(0, 1.5f); settings[3] = r.number(5, 30);
        fakes.replaceNumber<0>(0xB6FC30, [](const FakeArguments&) -> double { return angle; });
        fakes.replace<0>(0x414DB0, FAKE { note("fresh "); x32::m32(a.self() + 0xFC) = 0x41200000; return 0; });
        static u32 settingsAt; float* s = fresh<float>(8); s[3] = settings[3]; settingsAt = word(s);
        fakes.replace<0>(0x485520, [](const FakeArguments&) -> u32 { return settingsAt; });
        if (r.chance(90)) { u32* camera = fresh<u32>(80); game[0x1ED4 / 4] = word(camera); camera[50] = static_cast<u32>(r.below(2)); for (int i = 63; i < 66; ++i) reinterpret_cast<float*>(camera)[i] = r.number(-200, 200); }
        u32* soldier = makeEntity(4); soldier[0x5C / 4] = static_cast<u32>(r.below(2)); reinterpret_cast<float*>(soldier)[95] = r.number(0, 20);
        if (r.chance(80)) {
            u32* model = fresh<u32>(100); u32* figure = fresh<u32>(8); soldier[94] = word(model); model[88] = word(figure);
            if (r.chance(80)) { u32* geometry = fresh<u32>(8); u32* t = fresh<u32>(20); geometry[0] = word(t); geometry[7] = 0; reinterpret_cast<float*>(geometry)[5] = r.number(1, 12);
                t[18] = fakeAddress<0>(FAKE { return a.self() + 8; }); figure[3] = word(geometry); }
        }
        auto* p = fresh<Vec3>(); *p = {r.number(-200, 200), r.number(-20, 20), r.number(-200, 200)};
        const u32 answer = go(0x48A010, soldier, {p}) & 0xFF; return fakeLog + say("= %d %d", answer, soldier[0x5C / 4]); });
    compare("refreshTraffic", 0x498C40, 200, [](Run& go, Random& r) {
        Fakes fakes; startGame();
        static u32 member; member = word(makeEntity(5));
        fakes.replace<2>(0x498790, FAKE { note(say("member %d %d ", a[0], a[1])); x32::m32(member + 0xA4) = a[0] << 24; return member; });
        fakes.replaceNumber<2>(0x78CF20, [](const FakeArguments& a) -> double { note(say("water %X %X ", a[0], a[1])); return 2.5; });
        fakes.replace<2>(0x4879B0, FAKE { std::string s = say("cell %d ", at(a[0], 0)); for (u32 i = 0; i < 6; ++i) { float f; const u32 v = at(a[1], 4 * i); std::memcpy(&f, &v, 4); s += near(f); } note(s); return 0; });
        float* grid = fresh<float>(40); grid[16] = r.number(2, 5); grid[22] = r.number(-9, 9); grid[24] = r.number(-9, 9); grid[31] = r.number(5, 20);
        float* box = fresh<float>(6); for (int i = 0; i < 3; ++i) { box[i] = r.number(-9, 0); box[3 + i] = r.number(0, 9); }
        u32* blocks = fresh<u32>(); go(0x498C40, grid, {blocks, box}); go(0x498C40, grid, {blocks, box}); return fakeLog + say("%d", *blocks != 0); });
    compare("showUnit with children", 0x8781F0, 80, [](Run& go, Random& r) {
        Fakes fakes; startGame(); fakes.replace<2>(0xB6DA70, FAKE { note(say("node %d %g %d ", at(a.self(), 0), a.real(0), a[1])); return 0; });
        std::vector<u32*> units; const s32 n = 1 + r.below(6);
        for (s32 i = 0; i < n; ++i) {
            u32* u = fresh<u32>(256); u[0] = word(entityTable()); u[kId / 4] = static_cast<u32>(i); u[0x1E4 / 4] = r.chance(25);
            u32* part = fresh<u32>(4); u32* node = fresh<u32>(); *node = static_cast<u32>(i); part[3] = word(node); u32* list = fresh<u32>(); *list = word(part); u[224] = word(list); u[225] = u[226] = word(list + 1);
            if (i) { u32* parent = units[static_cast<size_t>(r.below(i))]; u[17] = parent[18]; parent[18] = word(u); }
            units.push_back(u);
        }
        go(0x8781F0, units[0], {r.below(2)}); return fakeLog; });
}
Group groupP("living", proxies);

// ---- bones: one skinned mesh, its names, nodes with boxes, and two streams of vertices
struct BoneWorld { u32 mesh, names, streams[2], bones[8], points, hasBoneNumber; } world;
void fakeModel(Fakes& fakes) {
    fakes.replace<1>(0xB74640, FAKE { return world.mesh; });
    fakes.replace<0>(0xB72730, FAKE { return world.names; });
    fakes.replace<1>(0xB90E30, FAKE { note(say("bones %d ", a[0])); return 0; });
    fakes.replace<2>(0xB90600, FAKE { note(say("bone %d = node %d ", a[0], at(a[1], kId))); world.bones[a[0] & 7] = a[1]; return 0; });
    fakes.replace<1>(0xB90620, FAKE { return world.bones[a[0] & 7]; });
    fakes.replace<0>(0xB72B20, FAKE { return 2; });
    fakes.replace<1>(0xB73260, FAKE { return world.streams[a[0]]; });
    fakes.replace<2>(0xB47C90, FAKE { note(say("part? %d %d %d ", a.self(), a[0], a[1])); return (world.hasBoneNumber >> a.self()) & 1; });
    fakes.replace<2>(0xB47C40, FAKE { note(say("offset %d %d ", a[0], a[1])); return 4; });
    fakes.replace<2>(0x4768D0, FAKE { for (u32 i = 0; i < 3; ++i) x32::m32(a[0] + 4 * i) = at(world.points, 12 * a[1] + 4 * i); return a[0]; });
    fakes.replace<0>(0xB6D800, FAKE { return a.self() + 0x100; });
}
void bones() {
    compare("bindBones", 0xB87E80, 200, [](Run& go, Random& r) {
        Fakes fakes; startGame(); fakeModel(fakes); world = {};
        world.hasBoneNumber = static_cast<u32>(r.below(4)); world.mesh = word(fresh<u32>(4));
        u32* nodeTable = fresh<u32>(24);
        nodeTable[3] = fakeAddress<1>(FAKE { return at(a.self(), 0x1E4); });
        nodeTable[19] = fakeAddress<1>(FAKE { for (u32 i = 0; i < 6; ++i) x32::m32(a[0] + 4 * i) = at(a.self(), 0x18 + 4 * i); return a[0]; });
        auto* name = fresh<String>(); name->construct("ship"); auto* resource = fresh<Resource>(); go(0xB88260, resource, {name}); auto* instance = fresh<ResourceInstance>(); go(0xB89F20, instance, {resource});
        const s32 n = 1 + r.below(5); std::vector<u32*> nodes;
        for (s32 i = 0; i < n; ++i) {
            u32* node = fresh<u32>(128); node[0] = word(nodeTable); node[kId / 4] = static_cast<u32>(i); node[0x1E4 / 4] = r.chance(30);
            for (int k = 6; k < 12; ++k) reinterpret_cast<float*>(node)[k] = r.number(-2, 2);
            reinterpret_cast<String*>(node + 64)->construct("Bone" + std::to_string(i)); nodes.push_back(node);
            Ref<SceneNode> ref; ref.address = word(node); instance->nodes.append(ref);
        }
        auto* names = fresh<Array<String>>(); for (s32 i = 0; i < n; ++i) { String s; s.construct((r.chance(50) ? "bone" : "Bone") + std::to_string(n - 1 - i)); names->append(s); }
        world.names = word(names);
        float* points = fresh<float>(36); for (int i = 0; i < 36; ++i) points[i] = r.number(-9, 9); world.points = word(points);
        for (u32 s = 0; s < 2; ++s) {
            u32* stream = fresh<u32>(24); u32* t = fresh<u32>(12); stream[0] = word(t); stream[2] = world.points; stream[3] = 12; stream[7] = s; float* data = fresh<float>(36); for (int i = 0; i < 12; ++i) data[3 * i + 1] = static_cast<float>(r.below(n)) + 0.25f; stream[8] = word(data);   // ours reads the plain positions of the stream itself
            t[9] = fakeAddress<0>(FAKE { return at(a.self(), 28); });
            t[4] = fakeAddress<3>(FAKE { note(say("open %d %d %d ", a[0], a[1], a[2])); return at(a.self(), 32); });
            t[5] = fakeAddress<0>(FAKE { note("close "); return 0; });
            t[8] = fakeAddress<0>(FAKE { return 12; });
            world.streams[s] = word(stream);
        }
        u32* itemTable = fresh<u32>(4); u32* item = fresh<u32>(4); item[0] = word(itemTable); item[1] = 1; item[2] = go(0xB931B0, 0); itemTable[2] = fakeAddress<0>(FAKE { return at(a.self(), 8); });
        go(0xB89E90, instance, {item, nodes[0]});
        go(0xB87E80, instance);
        for (u32* node : nodes) for (int k = 6; k < 12; ++k) note(near(reinterpret_cast<float*>(node)[k]));
        return fakeLog; });
}
Group groupB("bones", bones);

void smallAnimation() {
    compare("setAngles", 0xB76570, 20, [](Run& go, Random& r) { u32* o = fresh<u32>(16); auto* v = fresh<Vec3>(); *v = {r.number(0, 9), 2, 3}; go(0xB76570, o, {v}); std::string s; for (int i = 0; i < 16; ++i) s += say("%X ", o[i]); return s; });
    compare("packedNumber", 0xB75ED0, 5, [](Run& go, Random&) { return say("%d", go(0xB75ED0, fresh<u32>(16), {0, 1, 2, 3.0f}) & 0xFF); });
    compare("packedTellLengths", 0xB75EE0, 20, [](Run& go, Random& r) {
        Fakes fakes; fakeLog.clear(); fakes.replace<1>(0xB92610, FAKE { note(say("lengths %d %d", a.self(), a[0])); return 0; });
        u32* o = fresh<u32>(16); o[13] = static_cast<u32>(1 + r.below(5)); o[11] = 7; go(0xB75EE0, o); return fakeLog; });
    compare("registerNames", 0xB8A330, 30, [](Run& go, Random& r) {
        Fakes fakes; fakeLog.clear(); fakes.replace<0>(0xB75D20, FAKE { return a.self() + 100; }); fakes.replace<1>(0xB79740, FAKE { note(say("name %d %d ", a.self(), a[0])); return 0; });
        u32* o = fresh<u32>(8); auto& list = *reinterpret_cast<Array<u32>*>(o + 2); for (s32 i = r.below(5); i > 0; --i) list.append(static_cast<u32>(i)); go(0xB8A330, o, {77}); return fakeLog; });
    compare("loadWithOwnFiles", 0xB80D70, 10, [](Run& go, Random& r) {
        Fakes fakes; fakeLog.clear(); fakes.replace<2>(0xB80720, FAKE { note(say("load %d %d", a[0], a[1])); return 99; }); u32* o = fresh<u32>(8); o[1] = static_cast<u32>(r.below(9)); const u32 e = go(0xB80D70, o, {55}); return fakeLog + say(" %d", e); });
    for (u32 function : {0xB780D0u, 0xB786E0u, 0xB78720u, 0xB78D00u}) compare("delete animation objects", function, 30, [function](Run& go, Random& r) {
        fakeLog.clear(); u32* counted = makeEntity(9); counted[1] = static_cast<u32>(1 + r.below(2));
        if (function == 0xB78D00) { auto* g = fresh<AnimationGroup>(); auto* n = fresh<String>(); n->construct("move"); go(0xB78C40, g, {n}); const u32 e = go(function, g, {0}); return say("%d %X %d", e == addressOf(g), g->table, g->tracks.count); }
        u32* o = fresh<u32>(16); o[0] = 0xD62E60; if (r.chance(70)) o[11] = word(counted); reinterpret_cast<Array<u32>*>(o + 8)->resize(r.below(5)); go(function, o, {0}); return fakeLog + say("%X %d users %d", o[0], o[9], counted[1]); });
}
Group groupA("small_animation", smallAnimation);
}  // namespace
