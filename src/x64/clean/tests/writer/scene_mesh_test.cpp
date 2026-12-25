// scene_mesh_test.cpp - own/scene/mesh.cpp against the exe, and mesh_levels.h (more than 4 LOD levels) by itself. Streams of vertices are made up.
#include "scene_texture_world.h"
#include "../../own/shared/mesh_levels.h"
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
struct MadeStream { u32 table; s32 users; u32 layout, count, kind, use, content; };
u32 streamTables[2];                                                      // indices, vertices
u32 stream(bool isVertices, u32 layout, u32 count, u32 kind, u32 use) {
    auto* s = fresh<MadeStream>();
    auto* content = fresh<u32>(512);
    for (u32 i = 0; i < 512; ++i) content[i] = 0;
    *s = {streamTables[isVertices], 1, layout, count, kind, use, addressOf(content)};
    names[addressOf(s)] = (isVertices ? "vertices" : "indices") + std::to_string(++serial);
    return addressOf(s);
}
#define STREAM x32::gp<MadeStream>(a.self())
bool isCardFull;
struct MeshWorld : World {
    explicit MeshWorld(Random& r) : World(r) {
        isCardFull = false;
        for (u32& t : streamTables) t = addressOf(fresh<u32>(32));
        for (int v : {0, 1}) {
            const u32 t = streamTables[v];
            slot<0>(t, 0, FAKE { note("gone " + nameOf(a.self()) + " "); return 0; });
            slot<3>(t, 3 + v, FAKE { note("lock " + nameOf(a.self()) + say(" %d %d %d ", a[0], a[1], a[2])); return STREAM->content; });
            slot<0>(t, 4 + v, FAKE { note("unlock " + nameOf(a.self()) + " "); return 0; });
            slot<0>(t, 6 + v, FAKE { return STREAM->use; });
            slot<0>(t, 7 + v, FAKE { return STREAM->count; });
            slot<0>(t, 8 + v, FAKE { return STREAM->kind ? STREAM->kind : STREAM->layout; });
        }
        const u32 table = x32::m32(renderer);
        slot<1>(table, 14, FAKE { note("layout " + text(a[0]) + " "); return layout(28); });
        slot<3>(table, 23, FAKE { note(say("new vertices %d %d ", a[0], a[1]) + nameOf(a[2]) + " "); return stream(true, a[2], a[0], 0, a[1]); });
        slot<3>(table, 24, FAKE { note(say("new indices %d %d %d ", a[0], a[1], a[2])); return stream(false, 0, a[0], a[2], a[1]); });
        fakes.replace<2>(0xB47C20, FAKE { return x32::m32(a.self() + 0xD0); });
        fakes.replace<2>(0xB47C40, FAKE { (void)a; return 4; });
        fakes.replace<0>(0xB47900, FAKE { (void)a; return 3; });
    }
    static u32 layout(u32 bytes, u32 kind = 2) {
        const u32 c = counted("layout");
        u32* larger = fresh<u32>(0x40);
        std::memcpy(larger, x32::gp<u32>(c), 16);
        larger[0xCC / 4] = bytes; larger[0xD0 / 4] = kind;
        names[addressOf(larger)] = nameOf(c);
        return addressOf(larger);
    }
};
std::string sayContent(u32 s) { std::string t = nameOf(s) + ": "; const auto* m = x32::gp<MadeStream>(s); for (u32 i = 0; i < 60; ++i) t += say("%X ", x32::m32(m->content + 4 * i)); return t; }
void fill(u32 s, Random& r) { auto* c = x32::gp<float>(x32::gp<MadeStream>(s)->content); for (int i = 0; i < 512; ++i) c[i] = r.number(-50, 50); }
u32* mesh(bool isCounted = true) { u32* m = fresh<u32>(0x30); Run run{false, 0, 0.0}; run(0xB73D70, m, {}, 0, isCounted); return m; }
std::string sayMesh(const u32* m) {
    std::string s = say("%X %d lod %X ", m[0], m[1], m[3]);
    for (int i = 4; i < 0x15; ++i) s += say("%X ", m[i]);
    for (const u32 v : *reinterpret_cast<const Array<u32>*>(m + 0x15)) s += nameOf(v) + say("*%d ", x32::m32(v + 4));
    s += say("room %d ", m[0x17]) + nameOf(m[0x18]) + " ";
    for (u32 i = 0; i < 6; ++i) s += i < m[0x1F] ? nameOf(m[0x19 + i]) + say("*%d ", x32::m32(m[0x19 + i] + 4)) : "";
    s += say("%d %d ", m[0x1F], m[0x20] & 0xFF);
    if (m[0x20] & 0xFF) for (int i = 0x21; i < 0x25; ++i) s += about(reinterpret_cast<const float*>(m)[i]);
    for (const String& n : *reinterpret_cast<const Array<String>*>(m + 0x2C)) s += say(n);
    return s;
}
// a structured file that gives what the test wrote down
std::vector<u32> numbers; size_t numberAt; std::vector<std::string> texts; size_t textAt;
void replaceFile(World& w) {
    numberAt = textAt = 0;
    w.fakes.replace<0>(0xBE99F0, FAKE { (void)a; return numberAt < numbers.size() ? numbers[numberAt++] : 0; });
    w.fakes.replace<1>(0xBEA010, FAKE { x32::gp<String>(a[0])->construct(textAt < texts.size() ? texts[textAt++] : ""); return a[0]; });
    w.fakes.replace<2>(0xBE9A20, FAKE { for (u32 i = 0; i < a[1] / 4; ++i) x32::m32(a[0] + 4 * i) = i * 77; note(say("bytes %d ", a[1])); return 0; });
    w.fakes.replace<0>(0xBE9C40, FAKE { (void)a; note("skip "); return 0; });
}
std::vector<MeshLevel> manyLevels(Random& r, int n);
void parts() {
    compare("setLodValue", 0xB72710, 2, [](Run& go, Random& r) { World w(r); u32* m = mesh(); go(0xB72710, m, {2.5f}); return sayMesh(m); });
    compare("copyIndices", 0xB729A0, 12, [](Run& go, Random& r) { MeshWorld w(r); const u32 s = stream(false, 0, 5 + r.below(20), 101 + static_cast<u32>(r.below(3)), r.below(3)); fill(s, r); const u32 n = go(0xB729A0, x32::gp<u32>(s)); return sayContent(n) + fakeLog; });
    compare("copyVertices", 0xB72A70, 8, [](Run& go, Random& r) { MeshWorld w(r); const u32 s = stream(true, MeshWorld::layout(20), 1 + r.below(9), 0, r.below(3)); fill(s, r); const u32 n = go(0xB72A70, x32::gp<u32>(s)); return sayContent(n) + fakeLog; });
    compare("setIndices", 0xB73B70, 12, [](Run& go, Random& r) { MeshWorld w(r); u32* m = mesh(); const u32 s[] = {stream(false, 0, 1, 101, 0), stream(false, 0, 1, 101, 0), 0}; for (int i = 0; i < 5; ++i) go(0xB73B70, m, {s[r.below(3)]}); return sayMesh(m) + say("%d %d ", x32::m32(s[0] + 4), x32::m32(s[1] + 4)) + fakeLog; });
    compare("readVertices", 0xB93E60, 20, [](Run& go, Random& r) {
        MeshWorld w(r); replaceFile(w); u32* m = mesh(); std::string s;
        const int n = 1 + r.below(5); numbers.clear(); texts.clear();
        for (int i = 0; i < n; ++i) { numbers.push_back(1 + static_cast<u32>(r.below(9))); texts.push_back(r.chance(30) ? "Rope.mvfm" : "ship.mvfm"); go(0xB93E60, 0, {m, fresh<u32>(4)}); s += sayContent(m[0x19 + i]); }
        return s + sayMesh(m) + fakeLog; });
    compare("readPackedLayout", 0xB93800, 3, [](Run& go, Random& r) {
        MeshWorld w(r); replaceFile(w); u32* m = mesh(); w.fakes.replace<1>(0xB61D90, FAKE { note("packing of " + nameOf(a.self()) + say(" %X %X ", x32::m32(a[0]), x32::m32(a[0] + 92))); return 0; });
        numbers = {3}; texts = {"a"}; plain(0xB93E60, 0, {m, fresh<u32>(4)}); go(0xB93800, 0, {m, fresh<u32>(4)}); return fakeLog; });
    compare("readLight", 0xB937A0, 5, [](Run& go, Random& r) {
        World w(r); replaceFile(w); numbers = {static_cast<u32>(r.below(4)), 5, 6, 7};
        w.fakes.replace<0>(0xB17840, FAKE { for (u32 i = 0; i < 16; ++i) x32::m32(a.self() + 4 * i) = i; return 0; });
        w.fakes.replace<0>(0xB93390, FAKE { x32::m32(a.c.edx + 8) = 99; return 0; });
        w.fakes.replace<2>(0xB179D0, FAKE { note(nameOf(a.self()) + say(" light %d: %d %d ", a[0], x32::m32(a[1] + 8), x32::m32(a[1] + 60))); return 0; });
        go(0xB937A0, 0, {counted("material"), fresh<u32>(4)}); return fakeLog; });
    compare("readTexture", 0xB93D30, 8, [](Run& go, Random& r) {
        World w(r); replaceFile(w); numbers = {2, 10, 11, 12, 13}; texts = {"hull.dds"}; static int partsLeft; partsLeft = r.below(4); static bool known; known = r.chance(50);
        w.fakes.replace<2>(0xB189F0, FAKE { note(nameOf(a.self()) + say(" texture %d ", a[0]) + nameOf(a[1]) + " "); return 0; });
        w.fakes.replace<0>(0x715BF0, FAKE { (void)a; return partsLeft > 0; });
        w.fakes.replace<1>(0xBEA680, FAKE { const u32 to = a[0]; u32* p = fresh<u32>(16); x32::gp<String>(addressOf(p) + 0x10)->construct(known ? "textureaddress" : "Other"); x32::m32(to) = addressOf(p); --partsLeft; return to; });
        w.fakes.replace<0>(0xBE9ED0, FAKE { (void)a; note("close "); return 0; });
        go(0xB93D30, 0, {counted("material"), fresh<u32>(4)}); return say("%d ", static_cast<int>(numberAt)) + fakeLog; });
    auto sectionOf = [](Random& r) {
        u32* s = fresh<u32>(24);
        for (int i = 2; i < 14; ++i) s[i] = static_cast<u32>(r.below(1000));
        auto maybe = [&](int i, const char* kind) { s[i] = r.chance(60) ? counted(kind) : 0; };
        s[0] = 0xD63194; s[1] = 1; maybe(8, "material"); maybe(14, "next"); s[19] = static_cast<u32>(r.below(5)); for (u32 i = 0; i < s[19]; ++i) s[15 + i] = counted("extra"); maybe(20, "instances"); s[21] = 7; s[22] = static_cast<u32>(r.below(2)); maybe(23, "generator");
        return s; };
    auto saySection = [](const u32* s, bool withUnknown) {
        std::string t = say("%X %d ", s[0], s[1]); const auto use = [](u32 c) { return nameOf(c) + (c ? say("*%d ", x32::m32(c + 4)) : " "); };
        for (int i = 2; i < 14; ++i) t += i == 8 ? use(s[i]) : say("%X ", s[i]);
        t += use(s[14]); for (u32 i = 0; i < s[19]; ++i) t += use(s[15 + i]);
        return t + use(s[20]) + (withUnknown ? say("%d ", s[21]) : "") + say("%d ", s[22] & 0xFF) + use(s[23]); };
    compare("copySection", 0xB85EF0, 20, [=](Run& go, Random& r) { World w(r); u32* s = sectionOf(r); u32* n = fresh<u32>(24); go(0xB85EF0, n, {s}); return saySection(n, true) + saySection(s, true) + fakeLog; });
    compare("assignSection", 0xB861D0, 30, [=](Run& go, Random& r) { World w(r); u32* s = sectionOf(r); u32* n = sectionOf(r); if (r.chance(30)) { n[8] = s[8]; if (s[8]) ++x32::m32(s[8] + 4); } go(0xB861D0, n, {s}); return saySection(n, true) + saySection(s, true) + say("%d", static_cast<int>(fakeLog.size())); });
    compare("constructSection", 0xB860E0, 6, [=](Run& go, Random& r) { World w(r); u32* n = fresh<u32>(24); auto* ball = fresh<Sphere>(); *ball = {{1, 2, 3}, 4}; go(0xB860E0, n, {r.chance(70) ? counted("material") : 0, 1, 2, 3, 4, 5, 6, ball, 9}); return saySection(n, false); });
    compare("appendSection", 0xB73C60, 6, [=](Run& go, Random& r) { World w(r); u32* m = mesh(); for (int i = r.below(11); i >= 0; --i) { const u32 s = counted("section"); go(0xB73C60, m, {s}); } return sayMesh(m); });
    compare("appendWeightMap", 0xB73D50, 3, [=](Run& go, Random& r) { World w(r); u32* m = mesh(); for (const char* n : {"arm", "leg", ""}) go(0xB73D50, m, {&keep(n)}); return sayMesh(m); });
    compare("findSphere", 0xB734D0, 30, [=](Run& go, Random& r) {
        MeshWorld w(r); u32* m = mesh(); const int n = r.below(4);
        for (int i = 0; i < n; ++i) { const u32 s = stream(true, MeshWorld::layout(20, i && r.chance(30) ? 1 : 2), 1 + r.below(20), 0, 0); fill(s, r); plain(0xB73BB0, m, {i, s}); }
        if (!n) return std::string("no vertices");                        // then the sphere is as large as numbers go
        go(0xB734D0, m); const std::string first = sayMesh(m); go(0xB734D0, m); return first + sayMesh(m) + fakeLog; });
    // a mesh with every part: indices, 0..6 vertex streams, sections, weight maps, a sphere, a box and 0..4 levels; the test drops its own hold on some streams
    struct Filled { u32* mesh; std::vector<u32> parts; };
    auto filled = [=](Random& r) {
        Filled f{mesh(), {}};
        u32* m = f.mesh;
        if (r.chance(70)) { const u32 s = stream(false, 0, 3 + r.below(9), 101, 0); fill(s, r); plain(0xB73B70, m, {s}); f.parts.push_back(s); }
        for (int i = 0, n = r.below(7); i < n; ++i) { const u32 s = stream(true, MeshWorld::layout(20), 1 + r.below(9), 0, 0); fill(s, r); plain(0xB73BB0, m, {i, s}); f.parts.push_back(s); }
        for (int i = r.below(3); i > 0; --i) plain(0xB73D50, m, {&keep(r.chance(50) ? "arm" : "leg")});
        if (r.chance(50)) { m[0x20] = (m[0x20] & ~0xFFu) | 1; for (int i = 0x21; i < 0x25; ++i) reinterpret_cast<float*>(m)[i] = r.number(-9, 9); }
        if (r.chance(50)) { m[0x25] = (m[0x25] & ~0xFFu) | 1; for (int i = 0x26; i < 0x2C; ++i) reinterpret_cast<float*>(m)[i] = r.number(-9, 9); }
        for (const MeshLevel& l : manyLevels(r, r.below(5))) { auto* low = fresh<MeshLevel>(); *low = l; plain(0xB73270, m, {low}); }
        for (const u32 part : f.parts) if (r.chance(40)) x32::m32(part + 4) -= 1;   // then the mesh holds the last reference to a stream
        for (int i = r.below(4); i > 0; --i) { u32* s = sectionOf(r); plain(0xB73C60, m, {s}); f.parts.push_back(addressOf(s)); }   // sections stay held: a made-up one cannot end
        return f; };
    auto users = [](const std::vector<u32>& parts) { std::string t; for (const u32 p : parts) t += nameOf(p) + say("*%d ", x32::m32(p + 4)); return t; };
    auto sameMaterials = [](World& w) {                                    // a Material is not made up here: taking and copying one are note takers
        w.fakes.replace<0>(0xB85EE0, FAKE { (void)a; return addressOf(fresh<u32>(24)); });
        w.fakes.replace<0>(0xB18780, FAKE { (void)a; return addressOf(fresh<u32>(0x44)); });
        w.fakes.replace<1>(0xB18B60, FAKE { note("copy material " + nameOf(a[0]) + " "); const u32 c = counted("material copy"); return c; }); };
    compare("destructMesh", 0xB73E60, 40, [=](Run& go, Random& r) {
        MeshWorld w(r); Filled f = filled(r); const std::string before = sayMesh(f.mesh);
        go(0xB73E60, f.mesh);
        return before + say("table %X ", f.mesh[0]) + users(f.parts) + fakeLog; });
    compare("copyMesh", 0xB73F50, 60, [=](Run& go, Random& r) {
        MeshWorld w(r); sameMaterials(w); Filled f = filled(r);
        u32* to = mesh(); if (r.chance(30)) { const u32 s = stream(false, 0, 2, 101, 0); plain(0xB73B70, to, {s}); f.parts.push_back(s); plain(0xB73D50, to, {&keep("old")}); }
        static const u32 flags[] = {0, 6, 8, 0x10, 0x1E, 0x18, 2};
        go(0xB73F50, f.mesh, {to, flags[r.below(7)]});
        std::string t = sayMesh(to) + sayMesh(f.mesh) + users(f.parts) + say("box %d ", to[0x25] & 0xFF);
        if (to[0x25] & 0xFF) for (int i = 0x26; i < 0x2C; ++i) t += about(reinterpret_cast<const float*>(to)[i]);
        t += "levels ";
        for (const MeshLevel& l : levelsOf(to)) t += about(l.from) + about(l.to) + say("%d %d ", l.firstSection, l.lastSection);
        for (s32 i = 0; i < x32::gp<Array<u32>>(addressOf(to) + 0x54)->count; ++i) { const u32 s = (*x32::gp<Array<u32>>(addressOf(to) + 0x54))[i]; t += "section " + nameOf(x32::m32(s + 0x20)) + say(" %X %d ", x32::m32(s), x32::m32(s + 4)); }
        return t + fakeLog; });
    for (u32 va : {0xB93980u, 0xB93A00u}) compare("constructItem", va, 2, [va](Run& go, Random& r) { World w(r); u32* i = fresh<u32>(4); const u32 m = counted("mesh"); go(va, i, {m, 5}); return say("%X %d %d ", i[0], i[1], i[3]) + nameOf(i[2]) + say(" %d", x32::m32(m + 4)); });
    static const u32 kinds[][2] = {{0xB939C0, 0x1090454}, {0xB93A40, 0x1090468}};
    for (const auto& k : kinds) compare("isItemKind", k[0], 8, [k](Run& go, Random& r) { for (u32 i = 0; i < 5; ++i) x32::m32(k[1] + 4 * i) = 100 + i; return say("%d", go(k[0], 0, {98 + r.below(9)}) & 0xFF); });
}

// ---- more than 4 levels: the exe would write over the mesh, so only ours is asked and must say "right"
std::vector<MeshLevel> manyLevels(Random& r, int n) {
    std::vector<MeshLevel> l; float at = 0;
    for (int i = 0; i < n; ++i) { const float to = at + r.number(0.01f, 0.1f); l.push_back({at, to, i * 2, i * 2 + 1}); at = to; }
    return l;
}
void levels() {
    compare("many levels", 0, 300, [](Run& go, Random& r) -> std::string {
        if (!go.own) return "right";
        World w(r); u32* m = mesh(false); m[0x20] = r.next() & 0xFFFFFF00;      // the three free bytes hold anything in a new mesh
        const auto wanted = manyLevels(r, r.below(12));
        for (const MeshLevel& l : wanted) { auto* low = fresh<MeshLevel>(); *low = l; go(0xB73270, m, {low}, 0, false); }
        if (!std::ranges::equal(levelsOf(m), wanted)) return "appended wrong";
        u32* copy = mesh(false); copy[0x20] = r.next() & 0xFFFFFF00;
        go(0xB72BD0, copy + 4, {m + 4}, 0, false);
        if (!std::ranges::equal(levelsOf(copy), wanted)) return "copied wrong";
        if (copy[0x14] != std::min<size_t>(wanted.size(), 4)) return "count";
        const auto& four = MeshLevels::of(copy);                          // what readers that know 4 levels get: no size without a level
        for (const MeshLevel& l : wanted) { bool any = false; const float middle = (l.from + l.to) / 2; for (int i = 0; i < four.count; ++i) any |= four.level[i].from <= middle && middle <= four.level[i].to; if (!any) return "hole"; }
        if (wanted.size() > 4 && four.level[3].to != wanted.back().to) return "end";
        u32* other = mesh(false); const auto few = manyLevels(r, r.below(5)); go(0xB72BD0, copy + 4, {other + 4}, 0, false);              // a mesh used again
        return levelsOf(copy).empty() ? "right" : "not emptied"; });
    compare("filled by the game", 0, 100, [](Run& go, Random& r) -> std::string {
        if (!go.own) return "right";
        World w(r); u32* m = mesh(false); m[0x20] = r.chance(50) ? r.next() & 0xFFFFFF00 : static_cast<u32>(r.below(3)) << 8;
        const auto four = manyLevels(r, 4); std::copy(four.begin(), four.end(), MeshLevels::of(m).level); MeshLevels::of(m).count = 4;
        return std::ranges::equal(levelsOf(m), four) ? "right" : "took a list that is not its own"; });
}
Group g1("mesh_parts", parts), g2("mesh_levels", levels);
}  // namespace
