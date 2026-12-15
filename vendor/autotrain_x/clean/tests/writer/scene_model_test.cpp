// scene_model_test.cpp - own/scene/models.cpp against the exe. Nodes are made by the exe's own constructors; the pools, the file reader and the loaders of meshes are made up.
#include "fakes.h"
#include "../../own/scene/nodes.h"
#include <map>
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
#define FAKE [](const FakeArguments& a) -> u32
std::map<u32, std::string> names;
std::string nameOf(u32 address) { if (!address) return "-"; const auto i = names.find(address); return i == names.end() ? "?" : i->second; }
template <class T> std::string nameOf(const Ref<T>& r) { return nameOf(r.address); }
OwnedString& keep(const std::string& t) { auto* s = fresh<OwnedString>(); s->construct(t); return *s; }
u32 plain(u32 function, Word self, std::initializer_list<Word> arguments = {}) { Run run{false, 0, 0.0}; return run(function, self, arguments); }
template <class T> T* at(u32 address) { return x32::gp<T>(address); }

int serial;
constexpr u32 kGroupType = 0x10903C8;
u32 counted(const char* kind) {
    static u32 table;
    u32* c = fresh<u32>(64);
    u32* t = fresh<u32>(32);
    table = addressOf(t);
    t[0] = fakeAddress<0>(FAKE { note("gone " + nameOf(a.self()) + " "); return 0; });
    t[4] = fakeAddress<2>(FAKE { note("copy " + nameOf(a.self()) + say(" %X %d ", a[0], a[1])); return counted("copy"); });
    c[0] = table; c[1] = 1;
    names[addressOf(c)] = kind + std::to_string(++serial);
    return addressOf(c);
}
std::vector<float> numbers;                                               // what the file holds
size_t numberAt;
float nextNumber() { return numberAt < numbers.size() ? numbers[numberAt++] : 0.0f; }
struct World {
    Fakes fakes;
    explicit World(Random& r) {
        names.clear(); serial = 0; fakeLog.clear(); numberAt = 0; numbers.clear();
        for (int i = 0; i < 400; ++i) numbers.push_back(r.number(-9, 9));
        for (u32 take : {0xB8F310u, 0xB90800u, 0xB90AC0u}) fakes.replace<0>(take, FAKE { note(say("take %X ", a.self())); return addressOf(fresh<u32>(0x80)); });
        for (u32 give : {0xB8ED40u, 0xB90020u, 0xB90150u, 0xB6E490u}) fakes.replace<1>(give, FAKE { note(say("give %X ", a.self())); return 0; });
        fakes.replace<0>(0xB74EB0, FAKE { note(say("bytes %X ", a.self())); return addressOf(fresh<u32>(0x80)); });
        fakes.replaceNumber<0>(0xBE99D0, [](const FakeArguments&) -> double { return nextNumber(); });
        fakes.replace<0>(0xBE9A00, FAKE { (void)a; return static_cast<u32>(static_cast<s32>(nextNumber())); });
        fakes.replace<1>(0xBEA010, FAKE { at<String>(a[0])->construct("move" + std::to_string(numberAt)); return a[0]; });
        fakes.replace<1>(0xB94710, FAKE { const u32 to = a.self(); x32::m32(to) = counted("mesh"); x32::m32(to + 4) = 77; return to; });
        fakes.replace<1>(0xB79740, FAKE { note("register " + std::string(at<String>(a[0])->view()) + " "); return 0; });
        fakes.replace<0>(0xB8EBE0, FAKE { (void)a; note("add up "); return 0; });
        fakes.replace<0>(0xB6F310, FAKE { (void)a; note("let go "); return 0; });
        x32::m32(kGroupType) = 0x4711;
    }
};
SceneNode* known(SceneNode* node, const std::string& name) { names[addressOf(node)] = name; return node; }
// a table of the exe, in which a node can be asked what it is without the exe's list of classes
u32 tableLike(u32 original, bool isGroup, bool isModel) {
    static u32 made[4]; (void)made;
    u32* t = fresh<u32>(40);
    std::memcpy(t, at<u32>(original), 40 * 4);
    t[3] = isGroup ? fakeAddress<1>(FAKE { return a[0] == 0x4711; }) : isModel ? fakeAddress<1>(FAKE { return a[0] != 0x4711; }) : fakeAddress<1>(FAKE { (void)a; return 0; });
    t[4] = fakeAddress<2>(FAKE { note("copy " + nameOf(a.self()) + say(" %X to ", a[0]) + nameOf(a[1]) + " "); return 0; });
    return addressOf(t);
}
SceneNode* node(const std::string& name, SceneNode* parent, bool isGroup = false, bool isModel = false) {
    auto* n = reinterpret_cast<SceneNode*>(fresh<u32>(0x80));
    plain(0xB6F5A0, n, {&keep(name)});
    n->table = tableLike(n->table, isGroup, isModel);
    names[addressOf(n)] = name;
    if (parent) plain(0xB6E010, parent, {n});
    return n;
}
std::string say(const Matrix& m) { std::string s; for (int i = 0; i < 16; ++i) s += about((&m.right.v.x)[i]); return s; }
std::string children(const SceneNode* n) {
    std::string s = "children ";
    for (const SceneNode* c = n->firstChild.get(); c; c = c->next.get()) s += nameOf(addressOf(c)) + "(" + nameOf(c->previous) + ") ";
    return s;
}
std::string sayNode(const SceneNode& n) {
    return test::say("%X '", n.table) + std::string(n.name.view()) + test::say("' %g %g %g %g state %X size %X ", n.sphere.centre.x, n.sphere.centre.y, n.sphere.centre.z, n.sphere.radius, n.state, n.sizeState) + "parent " + nameOf(n.parent) + " group " + nameOf(n.group) + " " + children(&n);
}
std::string sayGroup(const GroupNode& g) {
    std::string s = sayNode(g) + test::say("%d %d %g members ", g.isPicture, g.findsOwnSize, g.ratio);
    for (const auto& m : g.members) s += nameOf(m) + " ";
    return s;
}
GroupNode* group(const std::string& name) { auto* g = reinterpret_cast<GroupNode*>(fresh<u32>(0x80)); plain(0xB8F5E0, g, {&keep(name)}); known(g, name); return g; }

void groups() {
    compare("constructGroup", 0xB8F5E0, 3, [](Run& go, Random& r) { World w(r); auto* g = reinterpret_cast<GroupNode*>(fresh<u32>(0x80)); go(0xB8F5E0, g, {&keep("ship")}); return sayGroup(*g); });
    auto filled = [](Random& r, SceneNode** some) {
        GroupNode* g = group("ship");
        for (int i = 0; i < 5; ++i) { some[i] = node("n" + std::to_string(i), nullptr); if (r.chance(70)) plain(0xB8F460, g, {some[i]}); }
        return g; };
    auto all = [](GroupNode* g, SceneNode** some) { std::string s = sayGroup(*g); for (int i = 0; i < 5; ++i) s += nameOf(some[i]->group) + " "; return s + fakeLog; };
    compare("enterGroup", 0xB8F460, 20, [=](Run& go, Random& r) { World w(r); SceneNode* some[5]; GroupNode* g = filled(r, some); for (auto* n : some) go(0xB8F460, g, {n}); return all(g, some); });
    compare("leaveGroup", 0xB8F4C0, 20, [=](Run& go, Random& r) { World w(r); SceneNode* some[5]; GroupNode* g = filled(r, some); for (int i = 0; i < 4; ++i) go(0xB8F4C0, g, {some[r.below(5)]}); return all(g, some); });
    compare("moveToGroup", 0xB8F4F0, 20, [=](Run& go, Random& r) {
        World w(r); SceneNode* some[5]; GroupNode* g = filled(r, some); GroupNode* child = group("child"); if (r.chance(60)) plain(0xB8F460, g, {child}); GroupNode* other = group("other");
        go(0xB8F4F0, child, {r.chance(30) ? nullptr : other}); return all(g, some) + sayGroup(*child) + sayGroup(*other); });
    compare("detachGroup", 0xB8F090, 10, [=](Run& go, Random& r) { World w(r); SceneNode* some[5]; GroupNode* g = filled(r, some); node("c", g); go(0xB8F090, g); return all(g, some); });
    compare("letGroupGo", 0xB8EEC0, 10, [=](Run& go, Random& r) { World w(r); SceneNode* some[5]; GroupNode* g = filled(r, some); go(0xB8EEC0, g); return all(g, some); });
    compare("findOwnSize", 0xB8F0F0, 2, [](Run& go, Random& r) { World w(r); GroupNode* g = group("g"); g->findsOwnSize = 0; go(0xB8F0F0, g); return sayGroup(*g) + fakeLog; });
    compare("endGroup", 0xB8F680, 10, [=](Run& go, Random& r) { World w(r); SceneNode* some[5]; GroupNode* g = filled(r, some); go(0xB8F680, g); return fakeLog; });
    compare("deleteGroup", 0xB8F8C0, 10, [=](Run& go, Random& r) { World w(r); SceneNode* some[5]; GroupNode* g = filled(r, some); go(0xB8F8C0, g, {r.below(2)}); return fakeLog; });
    compare("copyGroup", 0xB8F6F0, 60, [](Run& go, Random& r) {
        World w(r); GroupNode* g = group("ship"); int ordinary = 0;
        for (int i = r.below(7); i > 0; --i) { const bool isGroup = i > 1 || ordinary ? r.chance(40) : false; ordinary += !isGroup; node((isGroup ? "group" : "part") + std::to_string(i), g, isGroup); }
        g->isPicture = static_cast<u8>(r.below(2)); g->findsOwnSize = static_cast<u8>(r.below(2));
        auto* parent = r.chance(50) ? node("parent", nullptr) : nullptr;
        auto* copy = at<GroupNode>(go(0xB8F6F0, g, {r.chance(30) ? 0x20 : 1, parent}));
        known(copy, "new");
        return sayGroup(*g) + sayGroup(*copy) + fakeLog; });
    compare("readRatioItem", 0xB8EB50, 3, [](Run& go, Random& r) { World w(r); w.fakes.replace<0>(0xBE9C40, FAKE { (void)a; return 0; }); u32* f = fresh<u32>(4); auto* i = at<u32>(go(0xB8EB50, 0, {f})); return test::say("%X %d %X", i[0], i[1], i[2]); });
    compare("deleteModel", 0xB74B60, 4, [](Run& go, Random& r) { World w(r); go(0xB74B60, node("m", nullptr), {r.below(2)}); return fakeLog; });
}

std::string sayModel(const ModelNode& m) { return sayNode(m) + "material " + nameOf(m.material) + " geometry " + nameOf(m.geometry) + test::say(" %g %g ", m.geometryNumbers[0], m.geometryNumbers[1]); }
std::string sayBones(const BoneModel& m) { std::string s = sayModel(m) + "bones "; for (const auto& b : m.bones) s += nameOf(b) + " "; return s; }
std::string sayBinding(const SkinBinding& b) { return nameOf(b.node) + test::say(" %g %g %g %g %g %g ", b.position.x, b.position.y, b.position.z, b.angles.x, b.angles.y, b.angles.z) + say(b.toBone); }
std::string saySkin(const SkinModel& m) { std::string s = sayModel(m) + "bindings "; for (const auto& b : m.bindings) s += "\n  " + sayBinding(b) + test::say("length %g ", b.length); return s; }
template <class T> T* model(u32 constructor) { auto* m = reinterpret_cast<T*>(fresh<u32>(0x80)); plain(constructor, m, {&keep("model")}); known(m, "model"); return m; }
SkinModel* skin(Random& r, int bones) {
    auto* m = model<SkinModel>(0xB915E0);
    plain(0xB91460, &m->bindings, {bones});
    for (SkinBinding& b : m->bindings) { b.position = {r.number(-3, 3), r.number(-3, 3), r.number(-3, 3)}; b.angles = {r.number(-3, 3), r.number(-3, 3), r.number(-3, 3)}; b.length = r.number(0, 1); }
    return m;
}
void models() {
    for (u32 va : {0xB91220u, 0xB931F0u}) compare("new bone model", va, 2, [va](Run& go, Random& r) { World w(r); auto* m = fresh<u32>(0x80); const u32 x = go(va, m, {&keep("gun")}); return sayBones(*at<BoneModel>(x)) + fakeLog; });
    for (u32 va : {0xB915E0u, 0xB930F0u}) compare("new skin model", va, 2, [va](Run& go, Random& r) { World w(r); auto* m = fresh<u32>(0x80); const u32 x = go(va, m, {&keep("man")}); return saySkin(*at<SkinModel>(x)) + fakeLog; });
    compare("newModel", 0xB93020, 2, [](Run& go, Random& r) { World w(r); return sayModel(*at<ModelNode>(go(0xB93020, 0, {&keep("hull")}))) + fakeLog; });
    compare("endBoneModel", 0xB91280, 5, [](Run& go, Random& r) { World w(r); auto* m = model<BoneModel>(0xB91220); plain(0xB90630, &m->bones, {3}); m->geometry.address = counted("mesh"); go(0xB91280, m); return fakeLog; });
    compare("deleteBoneModel", 0xB915A0, 5, [](Run& go, Random& r) { World w(r); auto* m = model<BoneModel>(0xB91220); go(0xB915A0, m, {r.below(2)}); return fakeLog; });
    compare("copyBoneModel", 0xB912E0, 40, [](Run& go, Random& r) {
        World w(r); auto* m = model<BoneModel>(0xB91220); auto* old = node("old", nullptr); auto* parent = node("parent", nullptr);
        const int n = r.below(5); plain(0xB90630, &m->bones, {n});
        for (int i = 0; i < n; ++i) { const std::string name = "bone" + std::to_string(i); m->bones[i].address = addressOf(node(name, old)); auto* twin = node(name, parent); names[addressOf(twin)] = "new " + name; }
        if (r.chance(70)) m->geometry.address = counted("mesh");
        if (r.chance(50)) m->material.address = counted("material");
        m->geometryNumbers[0] = r.number(0, 9); m->geometryNumbers[1] = r.number(0, 9);
        m->sphere = {{1, 2, 3}, r.number(1, 9)};
        auto* copy = at<BoneModel>(go(0xB912E0, m, {0x20, parent})); known(copy, "copy");
        return sayBones(*copy) + fakeLog; });
    compare("endSkinModel", 0xB91650, 6, [](Run& go, Random& r) { World w(r); auto* m = skin(r, 3); m->bindings[1].node.address = counted("bone"); go(0xB91650, m); return fakeLog; });
    compare("deleteSkinModel", 0xB916C0, 6, [](Run& go, Random& r) { World w(r); auto* m = skin(r, 3); m->bindings[1].node.address = counted("bone"); go(0xB916C0, m, {r.below(2)}); return fakeLog; });
    compare("bind", 0xB90C30, 30, [](Run& go, Random& r) {
        World w(r); auto* m = skin(r, 3); const u32 bones[] = {counted("a"), counted("b"), 0};
        const Vec3 position{1, 2, 3}, angles{4, 5, 6}; auto* p = fresh<Vec3>(2); p[0] = position; p[1] = angles;
        for (int i = 0; i < 6; ++i) go(0xB90C30, m, {r.below(3), bones[r.below(3)], &p[0], &p[1], r.number(0, 5)});
        return saySkin(*m) + test::say("%d %d ", x32::m32(bones[0] + 4), x32::m32(bones[1] + 4)) + fakeLog; });
    auto skeleton = [](Random& r, SkinModel* m) {
        std::vector<SceneNode*> bones;
        for (int i = 0; i < m->bindings.count; ++i) {
            auto* parent = bones.empty() || r.chance(20) ? static_cast<SceneNode*>(m) : bones[static_cast<size_t>(r.below(static_cast<s32>(bones.size())))];
            bones.push_back(node("bone" + std::to_string(i), parent));
            if (r.chance(90)) m->bindings[i].node.address = addressOf(bones.back());
            auto* animator = fresh<u32>(32); animator[1] = 5;             // place at +8, angles wherever the exe writes them
            bones.back()->animator.address = addressOf(animator);
        }
        return bones; };
    compare("findMatricesBelow", 0xB90CC0, 60, [=](Run& go, Random& r) { World w(r); auto* m = skin(r, 1 + r.below(6)); auto bones = skeleton(r, m); m->bindings[0].toBone.place.v.x = 3; go(0xB90CC0, m, {bones[0], 0}); return saySkin(*m); });
    compare("finishBindings", 0xB91000, 60, [=](Run& go, Random& r) {
        World w(r); auto* m = skin(r, r.below(7)); auto bones = skeleton(r, m); go(0xB91000, m); std::string s = saySkin(*m);
        for (auto* b : bones) for (int i = 0; i < 32; ++i) s += about(reinterpret_cast<const float*>(b->animator.get())[i]);
        return s; });
    compare("reserveBindings", 0xB90EA0, 4, [](Run& go, Random& r) { World w(r); auto* m = skin(r, 3); go(0xB90EA0, &m->bindings, {r.below(9)}); return test::say("%d ", m->bindings.capacity) + saySkin(*m) + fakeLog; });
    compare("resizeBindings", 0xB91460, 10, [](Run& go, Random& r) { World w(r); auto* m = skin(r, 3); go(0xB91460, &m->bindings, {r.below(9)}); for (auto& b : m->bindings) b.length = 0; return test::say("%d ", m->bindings.capacity) + saySkin(*m) + fakeLog; });
    compare("copyQuadTree", 0xB91C40, 6, [](Run& go, Random& r) { World w(r); auto* q = node("tree", nullptr); node("child", q); auto* c = at<SceneNode>(go(0xB91C40, q, {1, node("parent", nullptr)})); return sayNode(*c) + fakeLog; });
    compare("deleteQuadTree", 0xB91C00, 6, [](Run& go, Random& r) { World w(r); go(0xB91C00, node("tree", nullptr), {r.below(2)}); return fakeLog; });
    compare("includeBoxes", 0xB91B20, 80, [](Run& go, Random& r) {
        World w(r); std::vector<SceneNode*> all;
        for (int i = 0; i < 6; ++i) {
            all.push_back(node("n" + std::to_string(i), i ? all[static_cast<size_t>(r.below(i))] : nullptr, false, r.chance(60)));
            auto* n = all.back();
            at<u32>(n->table)[19] = fakeAddress<1>(FAKE { *at<Box>(a[0]) = at<SceneNode>(a.self())->box; return a[0]; });
            n->box = {{r.number(-5, 0), r.number(-5, 0), r.number(-5, 0)}, {r.number(0, 5), r.number(0, 5), r.number(0, 5)}};
            n->visibility = r.chance(80) ? 1.0f : 0.0f;
            n->shownTo = r.chance(80) ? 1u << 30 : 0;
            n->place = kNoChange; n->place.place.v.x = r.number(-50, 50); n->place.place.v.y = r.chance(20) ? -300.0f : 2.0f;
        }
        auto* b = fresh<Box>(); *b = kNothing; go(0xB91B20, 0, {all[0], b});
        return about(b->low) + about(b->high); });
}
void items() {
    for (u32 va : {0xB94850u, 0xB94900u}) compare("readMeshItem", va, 2, [va](Run& go, Random& r) { World w(r); auto* i = at<u32>(go(va, 0, {fresh<u32>(4)})); return test::say("%X %d ", i[0], i[1]) + nameOf(i[2]) + test::say(" users %d, %d ", x32::m32(i[2] + 4), i[3]) + fakeLog; });
    compare("endMeshItem", 0xB93910, 3, [](Run& go, Random& r) { World w(r); auto* i = at<u32>(plain(0xB94850, 0, {fresh<u32>(4)})); go(0xB93910, i); return fakeLog; });
    struct Read { u32 function; int count; };
    for (const Read& q : {Read{0xB932E0, 4}, Read{0xB93310, 6}, Read{0xB936E0, 16}}) compare("readFloats", q.function, 2, [q](Run& go, Random& r) { World w(r); auto* to = fresh<float>(20); go(q.function, fresh<u32>(4), {}, to); std::string s = test::say("%d ", static_cast<int>(numberAt)); for (int i = 0; i < 20; ++i) s += test::say("%g ", to[i]); return s; });
    compare("readPackedFrame", 0xB92300, 2, [](Run& go, Random& r) { World w(r); auto* to = fresh<float>(20); go(0xB92300, to, {}, fresh<u32>(4)); std::string s = test::say("%d ", static_cast<int>(numberAt)); for (int i = 0; i < 20; ++i) s += test::say("%g ", to[i]); return s; });
    for (u32 va : {0xB93590u, 0xB935C0u}) compare("skipFloats", va, 2, [va](Run& go, Random& r) { World w(r); go(va, 0, {0, fresh<u32>(4)}); return test::say("%d", static_cast<int>(numberAt)); });
    // a file of movements: it ends after some numbers
    static size_t end;
    auto file = [](Random& r) {
        numbers.clear(); numbers.push_back(static_cast<float>(r.below(9)));
        for (int m = r.below(4); m > 0; --m) { numbers.push_back(r.number(0, 9)); const int n = r.below(4); numbers.push_back(static_cast<float>(n)); for (int i = 0; i < 12 * n; ++i) numbers.push_back(r.number(-1, 1)); }
        end = numbers.size();
        u32* part = fresh<u32>(16); u32* f = fresh<u32>(4); f[0] = addressOf(part);
        return f; };
    auto replaceFile = [](World& w, u32* f) {
        static u32 part; part = f[0];
        x32::m32(part + 0x20) = end > 1;
        w.fakes.replaceNumber<0>(0xBE99D0, [](const FakeArguments&) -> double { const float v = nextNumber(); x32::m32(part + 0x20) = numberAt < end; return v; });
        w.fakes.replace<0>(0xBE9A00, FAKE { (void)a; const float v = nextNumber(); x32::m32(part + 0x20) = numberAt < end; return static_cast<u32>(static_cast<s32>(v)); }); };
    auto sayPacked = [](u32 x) {
        struct Movement { float length; String name; Array<float> frames; };
        struct Item { u32 table; s32 users; u32 number; Array<Movement> movements; };
        const auto& i = *at<Item>(x); std::string s = test::say("%X %d %d ", i.table, i.users, i.number);
        for (const auto& m : i.movements) { s += test::say("{%g ", m.length) + std::string(m.name.view()) + test::say(" %d: ", m.frames.count); for (s32 k = 0; k < m.frames.count * 12; ++k) s += test::say("%g ", m.frames.items.get()[k]); s += "} "; }
        return s; };
    compare("readPackedItem", 0xB92F20, 40, [=](Run& go, Random& r) { World w(r); u32* f = file(r); replaceFile(w, f); return sayPacked(go(0xB92F20, 0, {f})); });
    compare("readPacked", 0xB92CD0, 20, [=](Run& go, Random& r) { World w(r); u32* f = file(r); replaceFile(w, f); u32* i = fresh<u32>(6); go(0xB92CD0, i, {f}); return sayPacked(addressOf(i)); });
    compare("registerMovements", 0xB925D0, 10, [=](Run& go, Random& r) { World w(r); u32* f = file(r); replaceFile(w, f); const u32 i = plain(0xB92F20, 0, {f}); go(0xB925D0, at<u32>(i), {fresh<u32>(8)}); return fakeLog; });
    compare("tellLengths", 0xB92610, 10, [=](Run& go, Random& r) {
        World w(r); u32* f = file(r); replaceFile(w, f); const u32 i = plain(0xB92F20, 0, {f}); u32* registry = fresh<u32>(16); go(0xB92610, at<u32>(i), {registry});
        const auto& l = *reinterpret_cast<const Array<float>*>(registry + 5); std::string s; for (float v : l) s += test::say("%g ", v); return s; });
    compare("endPacked", 0xB92EC0, 10, [=](Run& go, Random& r) { World w(r); u32* f = file(r); replaceFile(w, f); const u32 i = plain(0xB92F20, 0, {f}); go(0xB92EC0, at<u32>(i)); return fakeLog; });
}
Group g1("model_groups", groups), g2("model_bones", models), g3("model_items", items);
}  // namespace
