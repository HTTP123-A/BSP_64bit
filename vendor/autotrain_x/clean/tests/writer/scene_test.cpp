// scene_test.cpp - own/scene against the exe on made-up tracks, resources and instances.
#include "fakes.h"
#include "../../own/scene/resources.h"
#include <cmath>
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
constexpr float kInfinity = 1e30f;
std::string near(float v) { return std::isfinite(v) ? say("%.3g ", std::fabs(v) < 1e-3f ? 0.0 : static_cast<double>(v)) : "nan "; }
String makeName(Random& r) { String s; s.construct(std::string("Node") + static_cast<char>('a' + r.below(4))); return s; }

AnimationTrack* makeTrack(Random& r, int shapes) {
    auto* track = fresh<AnimationTrack>();
    track->table = 0xD632B0; track->users = 1;
    track->name.construct("Position.X");
    track->before = static_cast<u32>(r.below(6)); track->after = static_cast<u32>(r.below(6));   // other numbers: the exe reads past the keys
    const s32 count = r.chance(10) ? r.below(2) : 2 + r.below(7);
    const bool turns = (track->before >= 2 && track->before <= 4) || (track->after >= 2 && track->after <= 4);
    float time = turns || r.chance(50) ? 0.0f : r.number(0, 2);             // repeating tracks begin at 0: else the exe looks behind the last key
    for (s32 i = 0; i < count; ++i) {
        AnimationKey key{static_cast<u32>(shapes < 0 ? r.below(5) : shapes), r.number(-5, 5), time, r.number(-1, 1), r.number(-1, 1), r.number(-1, 1), {0, 0, 0, 0}};
        for (float& c : key.curve) c = r.number(-1, 1);
        if (shapes == 5) { key.curve[0] = -0.3f; key.curve[2] = 0.3f; }   // handles that stay between the keys
        track->keys.append(key);
        time += r.number(1, 2);
    }
    return track;
}
void animation() {
    for (int shape = -1; shape < 6; ++shape) compare(("sampleTrack shape " + std::to_string(shape)).c_str(), 0xB76CE0, 1500, [shape](Run& go, Random& r) {
        AnimationTrack* track = makeTrack(r, shape);
        go(0xB76CE0, track, {r.number(-12, 25)});
        return near(static_cast<float>(go.number)); });
    compare("samplePose", 0xB77220, 200, [](Run& go, Random& r) {
        auto* group = fresh<AnimationGroup>(); group->tracks.resize(kTrackCount);
        for (s32 i = 0; i < 9; ++i) if (r.chance(60)) setRef(group->tracks[i], makeTrack(r, -1));
        auto* v = fresh<float>(9); for (int i = 0; i < 9; ++i) v[i] = 77;
        go(0xB77220, group, {v, v + 3, v + 6, r.number(0, 8)});
        std::string s; for (int i = 0; i < 9; ++i) s += near(v[i]); return s; });
    const auto animator = [](Random& r) {
        auto* a = fresh<u32>(16); a[0] = 0xD62E60; a[1] = 1; for (int i = 2; i < 8; ++i) reinterpret_cast<float*>(a)[i] = r.number(-3, 3);
        auto& groups = *reinterpret_cast<Array<Ref<AnimationGroup>>*>(a + 8); groups.resize(3);
        for (s32 g = 0; g < 2; ++g) {
            auto* group = fresh<AnimationGroup>(); group->tracks.resize(kTrackCount); group->length = r.number(0, 9);
            for (s32 i = 0; i < kTrackCount; ++i) if (r.chance(60)) setRef(group->tracks[i], makeTrack(r, -1));
            setRef(groups[g], group);
        }
        auto* lengths = fresh<u32>(10); lengths[1] = 5; setRef(*reinterpret_cast<Ref<u32>*>(a + 11), lengths);
        return a; };
    compare("nodeMatrix", 0xB77360, 300, [animator](Run& go, Random& r) {
        u32* a = animator(r); auto* m = fresh<float>(16);
        const u32 ok = go(0xB77360, a, {m, r.below(4), r.number(0, 8)}) & 0xFF;
        std::string s = say("%d ", ok); for (int i = 0; i < 16; ++i) s += say("%.2f ", std::isfinite(m[i]) ? std::round(m[i] * 100) / 100 + 0.0 : 0.0); return s; });
    compare("nodeNumber", 0xB77430, 300, [animator](Run& go, Random& r) {
        u32* a = animator(r); auto* m = fresh<float>(); const u32 ok = go(0xB77430, a, {m, r.below(4), r.below(11), r.number(0, 8)}) & 0xFF; return say("%d ", ok) + near(*m); });
    compare("tellLengths", 0xB77990, 200, [animator](Run& go, Random& r) {
        u32* a = animator(r); go(0xB77990, a); auto& l = *x32::gp<Array<float>>(a[11] + 0x14); std::string s = say("%d ", l.count); for (float v : l) s += near(v); return s; });
    compare("includeLength", 0xB778C0, 200, [](Run& go, Random& r) {
        auto* l = fresh<u32>(10); for (int i = 0; i < 4; ++i) go(0xB778C0, l, {r.below(5), r.number(-2, 9)}); auto& a = *reinterpret_cast<Array<float>*>(l + 5); std::string s = say("%d ", a.count); for (float v : a) s += near(v); return s; });
    compare("keys", 0xB77870, 200, [](Run& go, Random& r) {
        AnimationTrack* t = makeTrack(r, -1); AnimationKey* k = fresh<AnimationKey>(); k->value = 3; k->time = 99; go(0xB77870, t, {k}); go(0xB76680, &t->keys, {r.below(20)}); go(0xB8A3C0, &t->keys, {r.below(12)});
        std::string s = say("%d %d ", t->keys.count, t->keys.capacity); for (auto& q : t->keys) s += near(q.value) + near(q.time); return s; });
    compare("publishTrack", 0xB771C0, 200, [](Run& go, Random& r) {
        auto* group = fresh<AnimationGroup>(); group->tracks.resize(kTrackCount); group->length = r.number(0, 9); AnimationTrack* t = makeTrack(r, 3); if (!t->keys.count) return std::string(); const s32 n = r.below(11);
        go(0xB771C0, group, {n, t}); return near(group->length) + say("%d", group->tracks[n].get() == t); });
}
Group groupA("animation", animation);

void animationObjects() {                                                 // a group of its own: the tests above use up the memory of the exe
    compare("group begin, end", 0xB78C40, 200, [](Run& go, Random& r) {
        auto* g = fresh<AnimationGroup>(); auto* n = fresh<String>(); *n = makeName(r); go(0xB78C40, g, {n});
        std::string s = say(g->name) + say("%d %g %X %d ", g->tracks.count, g->length, g->table, g->users); for (auto& t : g->tracks) s += say("%d", t.address);
        if (r.chance(60)) { AnimationTrack* t = makeTrack(r, 3); setRef(g->tracks[r.below(11)], t); } go(0xB78530, g); return s + say(" %d %X", g->tracks.count, g->table); });
    compare("packed animator", 0xB75E90, 100, [](Run& go, Random& r) {
        auto* a = fresh<u32>(16); a[12] = static_cast<u32>(r.below(2)); auto* track = fresh<u32>(6); if (r.chance(80)) a[13] = word(track);
        const s32 frames = 4 + r.below(5); auto* m = fresh<float>(12 * frames); for (int i = 0; i < 12 * frames; ++i) m[i] = r.number(-3, 3);
        auto* line = fresh<u32>(12); reinterpret_cast<float*>(line)[0] = 2.0f; line[3] = word(m); line[4] = static_cast<u32>(frames); track[2] = 1; track[3] = word(line); track[4] = 1;
        auto* to = fresh<float>(16); const u32 ok = go(0xB75E90, a, {to, 0, r.number(0, 5)}) & 0xFF; std::string s = say("%d ", ok); for (int i = 0; i < 16; ++i) s += near(to[i]); return s; });
}
Group groupO("objects", animationObjects);

ResourceInstance* makeInstance(Run& go, Random& r, Resource** resource) {
    auto* name = fresh<String>(); *name = makeName(r);
    auto* res = fresh<Resource>(); go(0xB88260, res, {name}); *resource = res;
    auto* i = fresh<ResourceInstance>(); go(0xB89F20, i, {res}); return i;
}
u32 itemWithType(u32 type) {                                              // an object whose function 2 answers its type; a real function of the exe that returns a stored number is used for it
    auto* table = fresh<u32>(4); auto* item = fresh<u32>(4); table[2] = type; item[0] = word(table); item[1] = 1; return word(item);
}
void resources() {
    compare("boxOfSphere", 0xB7D220, 100, [](Run& go, Random& r) {
        auto* s = fresh<Sphere>(); *s = {{r.number(-9, 9), r.number(-9, 9), r.number(-9, 9)}, r.number(0, 5)}; auto* b = fresh<float>(6); const u32 e = go(0xB7D220, b, {s}); std::string t = say("%d ", e == addressOf(b)); for (int i = 0; i < 6; ++i) t += near(b[i]); return t; });
    compare("boxOfSphere 2", 0xB7D160, 100, [](Run& go, Random& r) {
        auto* s = fresh<Sphere>(); *s = {{r.number(-9, 9), r.number(-9, 9), r.number(-9, 9)}, r.number(0, 5)}; auto* b = fresh<float>(6); go(0xB7D160, b, {}, s); std::string t; for (int i = 0; i < 6; ++i) t += near(b[i]); return t; });
    compare("constructResource", 0xB88260, 200, [](Run& go, Random& r) {
        Resource* res; ResourceInstance* i = makeInstance(go, r, &res);
        const s32 a = r.below(40), h = r.below(40); for (s32 k = 0; k < a; ++k) go(0xB87AA0, res, {k + 1}); for (s32 k = 0; k < h; ++k) go(0xB87AE0, res, {k + 7});
        std::string s = say(res->name) + say("%X %d %d/%d %d/%d %d ", res->table, res->users, res->items.count, res->items.capacity, res->hierarchy.count, res->hierarchy.capacity, res->state);
        for (auto& x : res->items) s += say("%d ", x.address); for (auto& x : res->hierarchy) s += say("%d ", x.address);
        auto* head = i->byType.head.get(); return s + say("| %X %d %d %d%d%d%d %d", i->table, i->users, i->byType.count, head->isEnd, head->left.get() == head, head->right.get() == head, head->parent.get() == head, i->resource.get() == res); });
    compare("newResource", 0xB88340, 50, [](Run& go, Random& r) { auto* name = fresh<String>(); *name = makeName(r); const u32 e = go(0xB88340, 0, {name}); return say(x32::gp<Resource>(e)->name) + say("%X", x32::gp<Resource>(e)->table); });
    const u32 typeFunctions[] = {0xB8A040, 0xB8A120, 0xB922C0, 0xB931B0};
    const u32 ranges[] = {0xB78810, 0xB788D0, 0xB78750, 0xB87CE0};
    for (u32 w = 0; w < 4; ++w) compare("bindings", ranges[w], 200, [=](Run& go, Random& r) {
        Resource* res; ResourceInstance* i = makeInstance(go, r, &res);
        std::vector<u32> items; const s32 n = r.below(12);
        for (s32 k = 0; k < n; ++k) { const u32 item = itemWithType(typeFunctions[r.below(4)]); items.push_back(item); go(0xB89E90, i, {item, 0x1000 + k}); }
        auto* range = fresh<u32>(4); const u32 e = go(ranges[w], range, {i});
        std::string s = say("%d %d %d ", e == addressOf(range), range[0] == addressOf(i), range[3]);
        if (range[3]) for (auto& b : x32::gp<Tree<BindingsOfType>::Node>(range[2])->value.list) s += say("%X ", b.node.address);
        for (s32 k = 0; k < n; ++k) s += say("%d", go(0xB87260, i, {k}) == items[static_cast<size_t>(k)]);
        return s + say(" %d %d nodes %d", i->bindings.size(), i->byType.count, go(0xB76510, i)); });
}
Group groupR("resources", resources);

const struct { u32 function, first, end; } kTypeTests[] = {
#define TYPE_TEST(VA, FIRST, END) {VA, FIRST, END},
#define DESCRIBE_TYPE(...)
#define PART_AT(...)
#define TYPE_NUMBER(...)
#define PARSER(...)
#define DELETE_PARSER(...)
#define DELETE_SINGLETON(...)
#define DELETE_WITH(...)
#define TOO_LONG(...)
#include "../../own/scene/simple_rows.inc"
};
#undef TYPE_TEST
#undef PARSER
#undef DELETE_PARSER
#undef DELETE_SINGLETON
#undef TYPE_NUMBER
#define TYPE_TEST(...)
#define TYPE_NUMBER(VA, AT) {VA, AT, 0},
#define PARSER(VA, AT, ...) {VA, AT, 1},
#define DELETE_PARSER(VA, AT, ...) {VA, AT, 2},
#define DELETE_SINGLETON(VA, AT) {VA, AT, 3},
const struct { u32 function, at; int kind; } kKept[] = {
#include "../../own/scene/simple_rows.inc"
};
void simple() {
    for (const auto& t : kTypeTests) compare("hasType", t.function, 60, [&t](Run& go, Random& r) {
        for (u32 a = t.first; a < t.end; a += 4) global<u32>(a) = static_cast<u32>(r.below(6)); return say("%d", go(t.function, 0, {r.below(7)}) & 0xFF); });
    for (const auto& t : kKept) compare(t.kind == 0 ? "typeNumber" : t.kind == 1 ? "theParser" : "delete kept", t.function, 20, [&t](Run& go, Random& r) {
        if (t.kind == 0) { global<u32>(t.at) = r.next(); return say("%X", go(t.function, 0)); }
        auto* o = fresh<u32>(2);
        if (t.kind == 1) { global<u32>(t.at) = r.chance(30) ? word(o) : 0; const u32 e = go(t.function, 0); const u32 e2 = go(t.function, 0); return say("%d %d %X %X", e == global<u32>(t.at), e == e2, x32::m32(e), x32::m32(e + 4)); }
        global<u32>(t.at) = word(o); const u32 e = go(t.function, o, {0}); return say("%d %X %X %X", e == addressOf(o), o[0], o[1], global<u32>(t.at)); });
}
Group groupS("simple", simple);

#undef TYPE_NUMBER
#undef PARSER
#undef DELETE_PARSER
#undef DELETE_SINGLETON
#undef DELETE_WITH
#define TYPE_NUMBER(...)
#define PARSER(...)
#define DELETE_PARSER(...)
#define DELETE_SINGLETON(...)
#define DELETE_WITH(VA, F, ...) {VA, F},
const struct { u32 function, end; } kDeleteWith[] = {
#include "../../own/scene/simple_rows.inc"
};
void deleting() {                                                         // the function that ends the content is replaced: it notes the table it finds
    for (const auto& row : kDeleteWith) compare("deleteWith", row.function, 4, [&row](Run& go, Random& r) {
        Fakes fakes; fakeLog.clear(); fakes.replace<0>(row.end, [](const FakeArguments& a) -> u32 { note(say("end %X ", x32::m32(a.self()))); x32::m32(a.self()) = 7; return 0; });
        u32* o = fresh<u32>(8); const u32 e = go(row.function, o, {r.below(4) & 2}); return fakeLog + say("%d %X", e == addressOf(o), o[0]); });
}
Group groupD("deleting", deleting);
void nodes() {
    for (u32 function : {0xB866C0u, 0xB86720u}) compare("new node, new model", function, 20, [function](Run& go, Random&) {
        u32* name = fresh<u32>(2); const u32 e = go(function, 0, {name}); std::string s; for (u32 i = 0; i < 0x174; i += 4) { const u32 v = x32::m32(e + i); s += v < 0x1200000 ? say("%X ", v) : "p "; } return s; });
}
Group groupN("nodes", nodes);
}  // namespace
