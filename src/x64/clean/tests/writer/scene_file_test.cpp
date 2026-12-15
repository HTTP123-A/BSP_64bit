// scene_file_test.cpp - reading animations, bones and hierarchies: the test writes the bytes of a model file and lets the exe's own reader open them.
#include "harness.h"
#include "../../own/scene/resources.h"
#include <cmath>
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
struct Bytes {
    std::string data;
    Bytes& number(u32 v) { data.append(reinterpret_cast<const char*>(&v), 4); return *this; }
    Bytes& real(float v) { data.append(reinterpret_cast<const char*>(&v), 4); return *this; }
    Bytes& text(const std::string& t) { number(static_cast<u32>(t.size())); data += t; return *this; }
    Bytes& part(const std::string& name, const Bytes& content) { text(name); number(static_cast<u32>(content.data.size())); data += content.data; return *this; }
};
// a place in the file, at the content of the root part
u32* open(const Bytes& content) {
    Bytes file;
    file.part("Root", content);
    void* copy = allocate(static_cast<u32>(file.data.size()));
    std::memcpy(copy, file.data.data(), file.data.size());
    const u32 stream = call(0xBEFA40, copy, {static_cast<u32>(file.data.size()), 0});
    u32* reader = fresh<u32>(32);
    call(0xBEA0D0, reader, {stream});
    u32* place = fresh<u32>();
    call(0xBEA700, reader, {place});
    return place;
}
std::string rest(const u32* place) { return say("rest %d ", x32::m32(*place + 0x20)); }

Bytes keyBytes(Random& r, float time) {
    Bytes b;
    b.number(static_cast<u32>(r.below(6))).real(r.number(-9, 9)).real(time);
    for (int i = 0; i < 7; ++i) b.real(r.number(-1, 1));
    return b;
}
Bytes trackBytes(Random& r, int keysAtLeast) {
    static const char* names[] = {"Position.X", "Position.Y", "position.z", "Rotation.H", "Rotation.P", "Rotation.B", "Scale.X", "Scale.Y", "Scale.Z", "ZoomFactor", "Dissolve"};
    Bytes b;
    b.text(names[r.below(11)]).number(static_cast<u32>(r.below(6))).number(static_cast<u32>(r.below(6)));
    const s32 n = keysAtLeast + r.below(5);
    for (s32 i = 0; i < n; ++i) { if (r.chance(15)) b.part("Remark", Bytes().number(7)); b.part("AnimationKey", keyBytes(r, static_cast<float>(i) * 0.5f)); }
    return b;
}
std::string say(const AnimationTrack& t) {
    std::string s = test::say(t.name) + test::say("%d %d %X %d: ", t.before, t.after, t.table, t.users);
    for (const AnimationKey& k : t.keys) s += test::say("%d %g %g %g %g %g %g %g %g %g; ", k.shape, k.value, k.time, k.tension, k.continuity, k.bias, k.curve[0], k.curve[1], k.curve[2], k.curve[3]);
    return s;
}
std::string say(const AnimationGroup& g) {
    std::string s = test::say(g.name) + test::say("%g %d ", g.length, g.tracks.count);
    for (s32 i = 0; i < g.tracks.count; ++i) if (g.tracks[i]) s += test::say("[%d] ", i) + say(*g.tracks[i].get());
    return s;
}
std::string say(const AnimationItem& a) { std::string s = test::say("%d groups ", a.groups.count); for (const auto& g : a.groups) s += say(*g.get()); return s; }
Bytes animationBytes(Random& r) {
    Bytes b;
    const s32 groups = r.below(4);
    for (s32 g = 0; g < groups; ++g) {
        b.part("AnimationGroupName", Bytes().text("move" + std::to_string(g)));
        const s32 tracks = r.below(4);
        for (s32 t = 0; t < tracks; ++t) { b.part("ChannelAnimation", trackBytes(r, 1)); if (r.chance(20)) b.part("Else", Bytes().real(1)); }
    }
    return b;
}
void animationFiles() {
    compare("readKey", 0xB8A0A0, 100, [](Run& go, Random& r) {
        u32* f = open(keyBytes(r, 3)); auto* t = fresh<AnimationTrack>(); go(0xB8A0A0, 0, {f, t}); return rest(f) + say(*t); });
    compare("readTrack", 0xB8AAD0, 150, [](Run& go, Random& r) {
        u32* f = open(trackBytes(r, 1)); auto* g = fresh<AnimationGroup>(); g->tracks.resize(kTrackCount); go(0xB8AAD0, 0, {f, g}); return rest(f) + say(*g); });
    compare("readAnimation", 0xB8AD80, 150, [](Run& go, Random& r) {
        u32* f = open(animationBytes(r)); auto* a = fresh<AnimationItem>(); go(0xB8AD80, a, {f}); return rest(f) + say(*a); });
    compare("readAnimationItem, then end", 0xB8A910, 150, [](Run& go, Random& r) {
        u32* f = open(animationBytes(r)); auto* a = x32::gp<AnimationItem>(go(0xB8A910, 0, {f})); std::string s = rest(f) + test::say("%X ", a->table) + say(*a);
        go(0xB8A680, a); return s + test::say("end %d %X", a->groups.count, a->table); });
    compare("readBoneItem, then end", 0xB8A990, 100, [](Run& go, Random& r) {
        Bytes b; b.text("Bone" + std::to_string(r.below(99))); for (int i = 0; i < 7; ++i) b.real(r.number(-5, 5));
        u32* f = open(b); u32* o = x32::gp<u32>(go(0xB8A990, 0, {f})); std::string s = rest(f) + test::say("%X ", o[0]) + test::say(*reinterpret_cast<String*>(o + 2)); for (int i = 4; i < 11; ++i) s += test::say("%X ", o[i]);
        go(0xB8A8A0, o); return s + test::say("%X", o[0]); });
    compare("destroyTrack", 0xB8A7D0, 50, [](Run& go, Random& r) {
        u32* f = open(trackBytes(r, 1)); auto* g = fresh<AnimationGroup>(); g->tracks.resize(kTrackCount); go(0xB8AAD0, 0, {f, g});
        for (auto& t : g->tracks) if (t) { go(0xB8A7D0, t.get()); return test::say("%X", t->table); } return std::string(); });
}
Group groupF("file_animation", animationFiles);

Bytes itemBytes(Random& r) {
    Bytes b;
    if (r.chance(90)) b.part("Parent", Bytes().number(static_cast<u32>(r.below(9) - 1)));
    for (s32 i = r.below(7); i > 0; --i) b.part("Resource", Bytes().number(static_cast<u32>(r.below(50))));
    Bytes matrix; for (int i = 0; i < 16; ++i) matrix.real(r.number(-2, 2));
    b.part(r.chance(50) ? "Matrix" : "MATRIX", matrix);                   // always there: without it the exe shows old memory
    if (r.chance(90)) b.part("Name", Bytes().text("part" + std::to_string(r.below(99))));
    if (r.chance(50)) b.part("Flags", Bytes().number(r.next()));
    if (r.chance(60)) b.part("BoundingSphere", Bytes().real(r.number(-3, 3)).real(r.number(-3, 3)).real(r.number(-3, 3)).real(r.number(0, 5)));
    if (r.chance(40)) { Bytes box; for (int i = 0; i < 6; ++i) box.real(r.number(-3, 3)); b.part("BoundingBox", box); }
    if (r.chance(30)) b.part("Unknown", Bytes().number(1).number(2));
    return b;
}
std::string say(const HierarchyItem& h) {
    std::string s = test::say("%d ", h.parent) + test::say(h.name) + test::say("%X items %d ", h.flags, h.items.count);
    for (s32 i : h.items) s += test::say("%d ", i);
    for (int i = 0; i < 16; ++i) s += test::say("%g ", (&h.place.right.v.x)[i]);
    for (int i = 0; i < 10; ++i) s += test::say("%g ", (&h.sphere.centre.x)[i]);
    return s;
}
void hierarchyFiles() {
    for (u32 function : {0xB7EB90u, 0xB7F100u}) compare(function == 0xB7EB90 ? "readHierarchyItem" : "readHierarchy", function, 150, [function](Run& go, Random& r) {
        Bytes b; if (function == 0xB7EB90) b = itemBytes(r); else for (s32 i = r.below(5); i > 0; --i) { b.part("Item", itemBytes(r)); if (r.chance(20)) b.part("Other", Bytes()); }
        u32* f = open(b); auto* name = fresh<String>(); name->construct("ship"); auto* res = fresh<Resource>(); go(0xB88260, res, {name});
        u32* reader = fresh<u32>(12); reader[9] = addressOf(res);
        go(function, reader, {f});
        std::string s = rest(f) + test::say("%d ", res->hierarchy.count); for (auto& h : res->hierarchy) s += say(*h.get()); return s; });
    compare("destroyHierarchyItem", 0xB88180, 80, [](Run& go, Random& r) {
        u32* f = open(itemBytes(r)); auto* name = fresh<String>(); name->construct("ship"); auto* res = fresh<Resource>(); go(0xB88260, res, {name}); u32* reader = fresh<u32>(12); reader[9] = addressOf(res);
        go(0xB7EB90, reader, {f}); auto* h = res->hierarchy[0].get(); go(0xB88180, h); return test::say("%d ", h->parent); });
    compare("destroyResource", 0xB88430, 60, [](Run& go, Random& r) {
        Bytes b; for (s32 i = r.below(5); i > 0; --i) b.part("Item", itemBytes(r));
        u32* f = open(b); auto* name = fresh<String>(); name->construct("ship"); auto* res = fresh<Resource>(); go(0xB88260, res, {name}); u32* reader = fresh<u32>(12); reader[9] = addressOf(res); go(0xB7F100, reader, {f});
        u32* item = fresh<u32>(4); item[1] = 3; if (r.chance(60)) go(0xB87AA0, res, {item});
        auto* pool = x32::gp<u32>(0x1090238); std::string s; s += test::say("%d blocks ", pool[8]); u32 before = 0, after = 0;
        for (u32 i = 0; i < pool[8]; ++i) before += x32::m32(x32::m32(pool[7] + 4 * i) + 0x4500) & 0xFFFF;
        go(0xB88430, res); for (u32 i = 0; i < pool[8]; ++i) after += x32::m32(x32::m32(pool[7] + 4 * i) + 0x4500) & 0xFFFF;
        return s + test::say("given back %d, users %d, %X, first %d", after - before, item[1], res->table, pool[10]); });
}
Group groupH("file_hierarchy", hierarchyFiles);

void lodFiles() {
    compare("readRatio", 0xB8E580, 20, [](Run& go, Random& r) { u32* f = open(Bytes().part("Ratio", Bytes().real(r.number(0, 9)).real(1))); u32* place = fresh<u32>(); call(0xBEA680, f, {place}); u32* item = fresh<u32>(4); go(0xB8E580, item, {place}); return rest(f) + test::say("%X", item[2]); });
    compare("readPhases", 0xB93710, 200, [](Run& go, Random& r) {
        Bytes b; const s32 n = r.below(5); b.data.append(1, static_cast<char>(n)); b.data.append(3, 0); for (s32 i = 0; i < n; ++i) b.real(r.number(0, 9)).real(r.number(0, 900)).number(static_cast<u32>(i)).number(1);
        u32* f = open(b); u32* mesh = fresh<u32>(64); go(0xB93710, 0, {mesh, f}); u32* copy = fresh<u32>(64); go(0xB72BD0, copy, {mesh + 4});
        std::string s = rest(f); for (int i = 0; i < 24; ++i) s += test::say("%X ", mesh[i]); for (int i = 0; i < 17; ++i) s += test::say("%X ", copy[i]); return s; });
    compare("manager", 0xB81040, 40, [](Run& go, Random& r) {
        for (u32 at : {0x10901C4u, 0xF8D41Cu}) global<u32>(at) = 0;
        u32* m = x32::gp<u32>(go(0x4C1400, 0)); std::string s = test::say("%X %X %d %d ", m[0], x32::m32(m[1]), m[4], m[7]);
        s += test::say("again %d ", go(0xB80A50, m, {go(0xB7E1D0, 0)}) & 0xFF);
        auto* name = fresh<String>(); name->construct(r.chance(50) ? "Ship" : "Boat");
        go(0xB801C0, m, {name}); go(0xB806F0, m); s += test::say("%d ", m[7]);
        u32* g = x32::gp<u32>(go(0xB1B730, 0)); s += test::say("%X %d ", g[0], g[3]);
        u32* maker = fresh<u32>(4); go(0xB1B3A0, g, {name, maker}); go(0xB1B3A0, g, {name, maker + 1}); s += test::say("%d ", g[3]);
        auto* other = fresh<String>(); other->construct("Nobody"); s += test::say("%d ", go(0xB19E90, g, {other}));
        go(0xB1B5F0, g); s += test::say("%X %d %d ", g[0], g[3], global<u32>(0xF8D41C));
        x32::m32(addressOf(m) + 4) = 0; go(0xB80F10, m); return s + test::say("%X %d %d", m[0], m[4], global<u32>(0x10901C4)); });
    const u32 one[][2] = {{0x4C1570, 0xF878FC}, {0x875280, 0xF878CC}, {0x875340, 0xF878C8}, {0x924480, 0x109CE90}, {0x924810, 0xF899E4}, {0x9248D0, 0xF899E8}, {0x924990, 0xF899EC}, {0x928240, 0xF899FC}, {0xB3E730, 0x108FEDC}};
    for (const auto& o : one) compare("theObject", o[0], 10, [&o](Run& go, Random&) {
        global<u32>(o[1]) = 0; const u32 a = go(o[0], 0), b = go(o[0], 0); return test::say("%d %d %X", a == b, a == global<u32>(o[1]), x32::m32(a)); });
}
Group groupL("manager", lodFiles);

void visibility() {
    compare("sideOfPlane", 0xB917D0, 2000, [](Run& go, Random& r) {
        auto* n = fresh<float>(128); for (int i = 0; i < 3; ++i) { n[95 + i] = r.number(-9, 9); n[98 + i] = n[95 + i] + (i == 1 ? r.number(0, 9) : r.number(-9, 9)); }
        return test::say("%d", go(0xB917D0, n, {r.number(-1, 1), r.number(-1, 1), r.number(-1, 1), r.number(-12, 12)})); });
    compare("cellsOfBox", 0x47BA40, 2000, [](Run& go, Random& r) {
        auto* g = fresh<float>(40); g[16] = r.chance(50) ? 2.0f : r.number(1, 9); g[22] = r.number(-9, 9); g[24] = static_cast<float>(r.below(4));
        auto* b = fresh<float>(6); for (int i = 0; i < 6; ++i) b[i] = r.chance(50) ? static_cast<float>(r.below(40) - 20) : r.number(-40, 40);
        auto* o = fresh<s32>(4); go(0x47BA40, g, {b, o, o + 1, o + 2, o + 3}); return test::say("%d %d %d %d", o[0], o[1], o[2], o[3]); });
    compare("showUnit", 0x8781F0, 100, [](Run& go, Random& r) {
        u32* unit = fresh<u32>(256); const s32 n = r.below(4); u32* list = fresh<u32>(4); std::vector<u32> nodes;
        for (s32 i = 0; i < n; ++i) { u32* part = fresh<u32>(8); u32* name = fresh<u32>(2); nodes.push_back(call(0xB866C0, 0, {name})); part[3] = nodes.back(); list[i] = word(part); }
        unit[224] = word(list); unit[225] = unit[226] = word(list + n);
        std::string s; for (int show : {1, 0}) { go(0x8781F0, unit, {show}); for (u32 node : nodes) for (u32 i = 0xC; i < 0x174; i += 4) { const u32 v = x32::m32(node + i); s += v < 0x1200000 || v >= 0x3F000000 ? test::say("%X ", v) : "p "; } }
        return s; });
    compare("hideTraffic", 0x487940, 40, [](Run& go, Random& r) {          // without members that are alive: ending them needs the running game
        u32* g = fresh<u32>(64); u32* list = fresh<u32>(4); g[9] = 3; g[29] = word(list); g[30] = word(list + 3); g[37] = static_cast<u32>(r.below(2)); go(0x487940, g); return test::say("%d", g[37]); });
}
Group groupV("visibility", visibility);
}  // namespace
