// scene_camera_test.cpp - own/scene/node_places.cpp and camera.cpp: small trees of nodes and a camera; what they call is replaced and written down, the nodes are compared word by word.
#include "fakes.h"
#include "../../own/scene/camera.h"
#include "../../own/shared/geometry.h"
#include <map>
using namespace test;

namespace {
#define FAKE [](const FakeArguments& a) -> u32
std::map<u32, int>& ids() { static std::map<u32, int> m; return m; }
int idOf(u32 address) { const auto i = ids().find(address); return !address ? -1 : i == ids().end() ? 1000000 + static_cast<int>(address & 0xFFFFF) : i->second; }
template <class T> T* known(T* p, int id) { ids()[word(p)] = id; return p; }
std::string vec(u32 at, int n) { std::string s; for (int i = 0; i < n; ++i) s += about(*x32::gp<float>(at + 4 * static_cast<u32>(i))); return s; }

constexpr u32 kGroupType = 0x31, kModel = 0x32, kSkin = 0x33, kBone = 0x34;
u32 nodeTable() {
    u32* t = fresh<u32>(40);
    t[0] = fakeAddress<0>(FAKE { note(say("delete %d ", idOf(a.self()))); return 0; });
    t[3] = fakeAddress<1>(FAKE { note(say("kind? %X ", a[0])); return x32::m32(a.self() + 0x460) == a[0]; });
    t[6] = fakeAddress<0>(FAKE { note(say("release %d ", idOf(a.self()))); return 0; });
    t[7] = fakeAddress<1>(FAKE { note(say("group of %d = %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    t[8] = fakeAddress<4>(FAKE { note(say("draw %d %X ", idOf(a.self()), a[0]) + about(a.real(1)) + about(a.real(2)) + say("%X ", a[3])); return 0; });
    t[12] = fakeAddress<1>(FAKE { note(say("to %d ", idOf(a.self())) + vec(a[0], 3)); return 0; });
    t[13] = fakeAddress<1>(FAKE { note(say("world place %d ", idOf(a.self())) + vec(a[0], 16)); return 0; });
    t[14] = fakeAddress<1>(FAKE { note(say("place %d ", idOf(a.self())) + vec(a[0], 16)); return 0; });
    t[15] = fakeAddress<0>(FAKE { note(say("size of %d ", idOf(a.self()))); return 0; });
    t[16] = fakeAddress<0>(FAKE { note(say("parent changed %d ", idOf(a.self()))); return 0; });
    t[18] = fakeAddress<0>(FAKE { return a.self() + 0x13C; });
    t[20] = fakeAddress<2>(FAKE { note(say("lighting %d %d %d ", idOf(a.self()), idOf(a[0]), a[1])); return 0; });
    t[21] = fakeAddress<2>(FAKE { note(say("no lighting %d %d %d ", idOf(a.self()), idOf(a[0]), a[1])); return 0; });
    return word(t);
}
Matrix somePlace(Random& r, float size = 1.0f) {
    const Turn t = turnFromAngles(r.number(-1.5f, 1.5f), r.number(-3, 3), r.number(-3, 3));
    return Matrix::of({{t.right * size, t.up * size, t.front * size}, {r.number(-50, 50), r.number(-50, 50), r.number(-50, 50)}});
}
struct Forest { std::vector<SceneNode*> nodes; u32* scene; };
constexpr s32 kWords = 0x120;
SceneNode* someNode(Random& r, int id, u32 table) {
    u32* w = known(fresh<u32>(kWords), id); auto* n = reinterpret_cast<SceneNode*>(w);
    n->table = table; n->users = 1 + r.below(2); n->sphere = {{r.number(-5, 5), r.number(-5, 5), r.number(-5, 5)}, r.number(0, 9)};
    n->place = somePlace(r, r.number(0.5f, 2)); n->worldPlace = somePlace(r); n->inverseWorld = inverseOf(n->worldPlace); n->visibility = r.chance(20) ? 0.0f : r.number(0, 1);
    n->sizeState = r.next(); n->worldSphere = {{r.number(-9, 9), r.number(-9, 9), r.number(-9, 9)}, r.number(0, 9)};
    w[0x460 / 4] = r.chance(80) ? kGroupType + static_cast<u32>(r.below(4)) : 0;
    return n;
}
Forest grow(Random& r, int most) {                                        // what is known below a node is known above it, too
    ids().clear(); fakeLog.clear(); Forest f; const u32 table = nodeTable(); f.scene = known(fresh<u32>(16), 900);
    const s32 n = 2 + r.below(most);
    for (s32 i = 0; i < n; ++i) {
        SceneNode* node = someNode(r, i, table); setRef(node->root, reinterpret_cast<void*>(f.scene)); node->state = r.chance(60) ? 2 + 8 * static_cast<u32>(r.below(2)) : 0;
        if (i && r.chance(85)) {
            SceneNode* p = f.nodes[static_cast<size_t>(r.below(i))]; setRef(node->parent, p); node->next = p->firstChild; if (p->firstChild) setRef(p->firstChild->previous, node); setRef(p->firstChild, node); ++p->childCount;
            if (!(p->state & 2)) node->state = 0;
        }
        if (r.chance(30)) { auto* g = known(fresh<u32>(8), 800 + i); g[0] = table; node->group.address = word(g); }
        f.nodes.push_back(node);
    }
    return f;
}
std::string words(const void* object, u32 bytes) {
    const u32* w = static_cast<const u32*>(object); std::string s;
    for (u32 i = 1; i < bytes / 4; ++i) {
        const u32 at = 4 * i;
        const bool number = (at >= 8 && at < 0x30) || (at >= 0x60 && at < 0xA0) || (at >= 0xAC && at < 0x130) || (at >= 0x13C && at < 0x14C) || (at >= 0x1A0 && at < 0x2F0) || (at >= 0x2F4 && at < 0x434 && (at - 0x2F4) % 20 != 16) || at >= 0x440;
        if (number) s += about(std::bit_cast<float>(w[i])); else if (ids().count(w[i])) s += say("#%d ", idOf(w[i])); else if (w[i] < 0x10000 || at == 0x138) s += say("%X ", w[i]); else s += "other ";
    }
    return s;
}
std::string all(const Forest& f) { std::string s = fakeLog + say(" | scene %d ", idOf(f.scene[3])); for (SceneNode* n : f.nodes) s += "\n" + words(n, 0x174); return s; }
void replaceGame(Fakes& k) {
    k.replace<1>(0xB8F4C0, FAKE { note(say("leave group %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB6D890, FAKE { note(say("root %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB6D940, FAKE { note(say("unlink %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB6E010, FAKE { note(say("add %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<0>(0xB6D850, FAKE { note(say("leave groups %d ", idOf(a.self()))); return 0; });
    k.replace<0>(0xB8E600, FAKE { return kGroupType; }); k.replace<0>(0xB74310, FAKE { return kModel; }); k.replace<0>(0xB8F920, FAKE { return kSkin; }); k.replace<0>(0xB8F9C0, FAKE { return kBone; });
    k.replace<1>(0xB7C1A0, FAKE { note(say("light %d forgets %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB83D50, FAKE { note(say("enters %d %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB83EC0, FAKE { note(say("leaves %d %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB6EED0, FAKE { note(say("lit %d %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<0>(0xB8EBE0, FAKE { note(say("members of %d ", idOf(a.self()))); *x32::gp<float>(a.self() + 0x140) = 7; return 0; });
}
using Act = void (*)(Run&, Random&, Forest&);
void forest(const char* name, u32 function, int rounds, Act act) {
    compare(name, function, rounds, [act](Run& go, Random& r) { Forest f = grow(r, 8); Fakes k; replaceGame(k); act(go, r, f); return all(f); });
}
#define ACT [](Run& go, Random& r, Forest& f)
SceneNode* one(Random& r, Forest& f) { return f.nodes[static_cast<size_t>(r.below(static_cast<s32>(f.nodes.size())))]; }
CountedObject* counted(Random& r, int id, u32 table) { auto* o = reinterpret_cast<CountedObject*>(known(fresh<u32>(16), id)); *o = {table, 1 + r.below(2)}; return o; }

void places() {
    forest("setPlace", 0xB6DB10, 200, ACT { auto* m = fresh<Matrix>(); *m = somePlace(r); go(0xB6DB10, one(r, f), {m}); });
    forest("sizeChanged", 0xB6DBC0, 60, ACT { go(0xB6DBC0, one(r, f)); go(0xB6DBE0, one(r, f)); });
    forest("inverseWorld", 0xB6E0D0, 200, ACT { SceneNode* n = one(r, f); note(say("%d ", go(0xB6E0D0, n) == word(&n->inverseWorld))); });
    forest("placeFromWorld", 0xB6E7E0, 200, ACT { go(0xB6E7E0, one(r, f)); });
    forest("positionOf", 0xB6E0A0, 20, ACT { auto* v = fresh<Vec3>(); SceneNode* n = one(r, f); const u32 e = go(0xB6E0A0, n, {v}); note(say("%d ", e == word(v)) + about(*v) + say("%d ", go(0xB6D980, n))); });
    forest("group sphere", 0xB8F100, 200, ACT { SceneNode* n = one(r, f); if (r.chance(60)) n->sizeState &= ~0x30u; reinterpret_cast<u8*>(n)[0x175] = static_cast<u8>(r.below(2)); note(say("%d ", go(0xB8F100, n) == word(&n->worldSphere)));
        reinterpret_cast<u8*>(n)[0x175] = 0; });
    forest("setParent", 0xB6E680, 500, ACT { SceneNode* n = one(r, f); go(0xB6E680, n, {r.chance(70) ? word(one(r, f)) : r.chance(50) ? n->parent.address : 0}); });
    forest("addRoot", 0xB721F0, 40, ACT { SceneNode* a = one(r, f); SceneNode* b = one(r, f); go(0xB721F0, f.scene, {a}); if (b != a) go(0xB721F0, f.scene, {b}); });
    forest("drawChildren", 0xB6D990, 150, ACT { go(0xB6D990, one(r, f), {0x123, r.number(0, 1), r.number(0, 1), 0x555}); });
    forest("releaseNode", 0xB6F310, 200, ACT {
        SceneNode* n = one(r, f); if (r.chance(10)) n->isReleased = 1; for (s32 i = r.below(4); i > 0; --i) { Ref<void> l; l.address = word(known(fresh<u32>(4), 500 + i)); n->lights.append(l); }
        go(0xB6F310, n); note(say("lights %d ", n->lights.count)); n->lights = {}; });
    forest("setLighting", 0xB6ED80, 200, ACT { SceneNode* n = one(r, f); auto* x = counted(r, 600, n->table); auto* y = counted(r, 601, n->table); if (r.chance(60)) n->lighting.address = word(x);
        go(0xB6ED80, n, {r.chance(40) ? word(x) : r.chance(60) ? word(y) : 0, r.below(2)}); note(say("users %d %d ", x->users, y->users)); });
    forest("removeLighting", 0xB6EE10, 200, ACT { SceneNode* n = one(r, f); auto* x = counted(r, 600, n->table); auto* y = counted(r, 601, n->table); if (r.chance(70)) n->lighting.address = word(x);
        go(0xB6EE10, n, {r.chance(60) ? word(x) : r.chance(60) ? word(y) : 0, r.below(2)}); note(say("users %d %d ", x->users, y->users)); });
    forest("addLight", 0xB6EF20, 400, ACT { u32* light = known(fresh<u32>(160), 700); auto* s = reinterpret_cast<Sphere*>(light + 0x1EC / 4); *s = {{r.number(-9, 9), r.number(-9, 9), r.number(-9, 9)}, r.number(0, 15)}; go(0xB6EF20, f.nodes[0], {light}); });
    compare("eraseLight", 0xB6F090, 100, [](Run& go, Random& r) { auto* l = fresh<Array<u32>>(); for (s32 i = r.below(6); i > 0; --i) l->append(static_cast<u32>(r.below(5))); u32* v = fresh<u32>(); *v = static_cast<u32>(r.below(5));
        std::string s = say("%d ", go(0xB6F090, l, {v}) & 0xFF); for (u32 x : *l) s += say("%d ", x); return s; });
}
Group groupP("node_places", places);

void shapes() {
    compare("includePoint", 0x427D10, 100, [](Run& go, Random& r) { float* b = fresh<float>(12); for (int i = 0; i < 9; ++i) b[i] = r.number(-9, 9); const u32 e = go(0x427D10, b, {b + 6}); return say("%d ", e == word(b)) + vec(word(b), 6); });
    compare("containsPoint", 0x414F50, 300, [](Run& go, Random& r) { float* b = fresh<float>(8); b[0] = r.number(-9, 0); b[1] = r.number(-9, 0); b[2] = r.number(0, 9); b[3] = r.number(0, 9); b[4] = r.number(-9, 9); b[5] = r.number(-9, 9);
        if (r.chance(20)) b[4] = b[r.below(2) * 2]; if (r.chance(20)) b[5] = b[1 + r.below(2) * 2]; return say("%d", go(0x414F50, b, {b + 4})); });
    compare("matrixFromPose", 0xB64CE0, 100, [](Run& go, Random& r) { float* b = fresh<float>(32); for (int i = 16; i < 25; ++i) b[i] = r.number(-3, 3); const u32 e = go(0xB64CE0, b, {b + 19, b + 22}, b + 16); return say("%d ", e == word(b)) + vec(word(b), 16); });
    compare("toPicture", 0x439820, 100, [](Run& go, Random& r) { float* b = fresh<float>(32); for (int i = 0; i < 20; ++i) b[i] = r.number(1, 3); const u32 e = go(0x439820, b + 20, {b, r.chance(50) ? word(b + 24) : 0}, b + 16); return say("%d ", e == word(b + 20)) + vec(word(b + 20), 5); });
    compare("moveNodeOf", 0x955970, 120, [](Run& go, Random& r) {
        Forest f = grow(r, 2); u32* t = fresh<u32>(40); static Matrix turn; turn = somePlace(r); static u32 answer; answer = static_cast<u32>(r.below(2));
        t[35] = fakeAddress<0>(FAKE { return answer; }); t[36] = fakeAddress<1>(FAKE { *x32::gp<Matrix>(a[0]) = turn; return a[0]; });
        u32* o = fresh<u32>(0x130); u32* c = fresh<u32>(0x130); o[0] = c[0] = word(t);
        for (u32* e : {o, c}) { *reinterpret_cast<Matrix*>(e + 0x74 / 4) = somePlace(r); *reinterpret_cast<Matrix*>(e + 0xCC / 4) = somePlace(r); e[0xC8 / 4] = static_cast<u32>(r.below(2)); }
        if (r.chance(50)) o[0x3C / 4] = word(c); if (r.chance(90)) o[0x4A4 / 4] = word(f.nodes[0]); go(0x955970, o); return fakeLog + say("%d ", o[0xC8 / 4] & 0xFF) + vec(word(o + 0xCC / 4), 16); });
    compare("constructScene", 0xB724E0, 20, [](Run& go, Random& r) { u32* s = fresh<u32>(16); std::memset(s, 0x55, 36); auto* n = fresh<String>(); n->construct(r.chance(80) ? "world" : ""); const u32 e = go(0xB724E0, s, {n}); std::string x = say("%d %X ", e == word(s), s[0]); for (int i = 1; i < 10; ++i) if (i != 5) x += say("%X ", s[i]);
        return x + say(*reinterpret_cast<String*>(s + 4)) + say("%X", go(0xB72110, s)); });
    compare("types", 0xB6F110, 12, [](Run& go, Random& r) {
        u32* n = fresh<u32>(40); u32* x = n; std::string s; global<u32>(0x108FF54) = global<u32>(0x1090030) = global<u32>(0x1090340) = 0; for (u32 at = 0x108FF90; at < 0x10903F0; at += 4) if (at == 0x108FF90 || at == 0x108FF94 || (at >= 0x1090034 && at < 0x1090044)) global<u32>(at) = 0;
        Fakes k; static u32* counter; counter = fresh<u32>(2); counter[1] = 40; k.replace<0>(0x6FAC20, FAKE { return word(counter); }); k.replace<0>(0xBEA780, FAKE { global<u32>(a.self()) = 39; return 0; });
        for (u32 fn : {0xB911D0u, 0xB90FB0u, 0xB74F90u, 0xB6F110u}) { if (r.chance(70)) go(fn, x); x += 6; } for (u32* p = n; p != x; ++p) s += say("%X ", *p); return s + say("%d ", counter[1]) + say("%X %X", global<u32>(0x1090034), global<u32>(0x108FF90)); });
    compare("numbers of types", 0xB71CE0, 20, [](Run& go, Random& r) {
        for (u32 at : {0x108FF90u, 0x108FFA0u, 0x1090344u, 0x10903C8u, 0x10903E0u, 0x1090034u, 0x109032Cu}) for (u32 i = 0; i < 4; ++i) global<u32>(at + 4 * i) = at + i * 100 + static_cast<u32>(r.below(9));
        std::string s; for (u32 fn : {0xB6FB60u, 0xB6FB70u, 0xB74330u, 0xB8F940u, 0xB8F9E0u, 0xB8F9F0u, 0xB91710u}) s += say("%X ", go(fn, 0));
        for (u32 at = 0x108FF90; at < 0x108FFB0; at += 4) s += say("%d%d ", go(0xB71CE0, 0, {global<u32>(at)}) & 0xFF, go(0xB6F570, 0, {global<u32>(at)}) & 0xFF); u32* o = fresh<u32>(4); for (u32 fn : {0xB6DC50u, 0xB726A0u, 0xB75D20u}) s += say("%X ", go(fn, o) - word(o)); return s; });
    compare("deleteToPool", 0xB6F8D0, 12, [](Run& go, Random& r) { Fakes k; fakeLog.clear(); for (u32 e : {0xB6F440u, 0xB71F10u}) k.replace<0>(e, FAKE { note("end "); return 0; }); for (u32 g : {0xB6E490u, 0xB711E0u}) k.replace<1>(g, FAKE { note(say("give to %X %d ", a.self(), x32::m32(a[0]))); return 0; });
        u32* o = fresh<u32>(4); o[0] = 5; std::string s; for (u32 fn : {0xB6F8D0u, 0xB71FE0u}) s += say("%d ", go(fn, o, {r.below(4)}) == word(o)); return fakeLog + s; });
    compare("node pool", 0xB6E490, 20, [](Run& go, Random& r) { global<u32>(0xE188B4) = 0; u32* pool = fresh<u32>(16); go(0xB6E980, pool); std::vector<u32> live; std::string s;
        for (int i = 0; i < 120; ++i) if (r.chance(65) || live.empty()) { live.push_back(go(0xB6EB00, pool)); const u32 b = x32::m32(live.back() + 0x174); s += say("%d:%d ", b, (live.back() - x32::m32(pool[10] + 4 * b)) / 0x178); }
            else { const size_t q = static_cast<size_t>(r.below(static_cast<s32>(live.size()))); go(0xB6E490, pool, {live[q]}); live.erase(live.begin() + static_cast<long>(q)); s += say("first %d ", pool[13]); }
        return s; });
}
Group groupS("node_shapes", shapes);

// ---- camera
Camera* someCamera(Random& r, Forest& f) {
    auto* c = reinterpret_cast<Camera*>(f.nodes[0]); u32* w = reinterpret_cast<u32*>(c);
    for (u32 i = 0x174 / 4; i < 0x458 / 4; ++i) w[i] = 0;
    c->angle = r.number(0.2f, 1.5f); c->ratio = r.number(0.5f, 2); c->nearest = r.number(0.5f, 3); c->farthest = r.number(100, 5000); c->known = static_cast<u32>(r.below(2)) | (r.chance(30) ? 0x1E0 : 0);
    c->clearWhat = static_cast<u32>(r.below(8)); c->clearDepth = 1; c->clearColour = r.next() & 0xFFFF; c->clearStencil = 3; c->planes.count = 6; w[0x460 / 4] = 0;
    return c;
}
void look(const char* name, u32 function, int rounds, Act act) {
    compare(name, function, rounds, [act](Run& go, Random& r) {
        Forest f = grow(r, 3); Fakes k; someCamera(r, f);
        static u32 renderer; u32* o = fresh<u32>(2); u32* t = fresh<u32>(60); o[0] = word(t); global<u32>(0xF8D394) = renderer = word(o);
        t[2] = fakeAddress<6>(FAKE { note(say("clear %d %d %X %X ", a[0], a[1], a[2], x32::m32(a[3])) + about(a.real(4)) + say("%X ", a[5])); return 0; });
        t[12] = fakeAddress<0>(FAKE { u32* s = fresh<u32>(8); s[3] = 800; s[4] = 600; return word(s); });
        t[40] = fakeAddress<1>(FAKE { note(say("camera %d ", idOf(a[0]))); return 0; }); t[41] = fakeAddress<1>(FAKE { note(say("viewport %d ", idOf(a[0]))); return 0; });
        act(go, r, f); std::string s = fakeLog; for (SceneNode* n : f.nodes) s += "\n" + words(n, n == f.nodes[0] ? 0x458 : 0x174); return s; });
}
Camera* camera(Forest& f) { return reinterpret_cast<Camera*>(f.nodes[0]); }
void cameras() {
    look("lookAt", 0xB700E0, 100, ACT { float* v = fresh<float>(9); for (int i = 0; i < 9; ++i) v[i] = r.number(-99, 99); go(0xB700E0, camera(f), {v, v + 3}); });
    look("lookAtTurned", 0xB70200, 100, ACT { float* v = fresh<float>(9); for (int i = 0; i < 9; ++i) v[i] = r.number(-9, 9); go(0xB70200, camera(f), {v, v + 3, v + 6}); });
    look("moves", 0xB713D0, 150, ACT { auto* m = fresh<Matrix>(); *m = somePlace(r); static const u32 fn[] = {0xB713D0, 0xB71400, 0xB71430, 0xB71460, 0xB71490}; go(fn[r.below(5)], camera(f), {m}); });
    look("planes", 0xB70710, 150, ACT { Camera* c = camera(f); note(say("%d ", go(0xB70710, c) == word(&c->planes))); if (r.chance(50)) c->planes.entries[1].plane.distance = 9; go(0xB70710, c); const s32 i = r.below(6);
        note(say("%d %d %d %d ", go(0xB6FDC0, c, {i}) - word(&c->planes), go(0xB6FDD0, c), go(0xB656F0, &c->planes, {i}) - word(&c->planes), go(0xB65080, &c->planes))); });
    look("seesBox", 0xB71590, 300, ACT { Camera* c = camera(f); auto* b = fresh<Box>(); const Vec3 p = c->worldPlace.place.v + Vec3{r.number(-200, 200), r.number(-200, 200), r.number(-200, 200)}; *b = {p - Vec3{5, 9, 4}, p + Vec3{5, 9, 4}}; note(say("%X ", go(0xB71590, c, {b}))); });
    look("animateCamera", 0xB70DE0, 200, ACT {
        static u32 has; has = static_cast<u32>(r.below(2)); static float zoom; zoom = r.number(0.3f, 4); Camera* c = camera(f); Fakes k; k.replace<3>(0xB6E150, FAKE { note(say("node %d ", a[0]) + about(a.real(1)) + say("%d ", a[2])); return 0; });
        u32* an = fresh<u32>(4); u32* t = fresh<u32>(20); an[0] = word(t); an[1] = 1; t[7] = fakeAddress<4>(FAKE { note(say("at %d %d ", a[1], a[2]) + about(a.real(3))); if (has) *x32::gp<float>(a[0]) = zoom; return has; });
        if (r.chance(70)) c->animator.address = word(known(an, 333)); if (r.chance(60) && f.nodes.size() > 1) setRef(c->follows, f.nodes[1]); go(0xB70DE0, c, {3, r.number(0, 5), r.below(2)}); });
    look("setters", 0xB6FD60, 100, ACT {
        Camera* c = camera(f); c->known = r.next() & 0x1FF; auto* m = fresh<Matrix>(); *m = somePlace(r); const s32 w = r.below(4);
        if (w == 0) go(0xB6FD60, c, {m}); if (w == 1) go(0xB6FC10, c, {r.number(1, 9)}); if (w == 2) { go(0xB6FDF0, c, {r.below(40)}); go(0xB6FE10, c, {7}); go(0xB6FE20, c, {0.5f}); go(0xB6FE70, c, {8}); go(0xB6FEC0, c, {word(m)}); ids()[word(m)] = 77; note(say("%d ", idOf(go(0xB6FEB0, c)))); }
        go(0xB6FC30, c); note(about(static_cast<float>(go.number))); u32* out = fresh<u32>(); go(0xB6FE60, c, {out}); note(say("%X %d %d ", *out, go(0xB6FC60, c) - word(c), idOf(go(0xB6FDE0, c)))); });
    look("fog and viewport", 0xB71940, 150, ACT { Camera* c = camera(f); auto* x = counted(r, 600, c->table); auto* y = counted(r, 601, c->table); const bool fog = r.chance(50); if (r.chance(70)) (fog ? c->fog : c->viewport).address = word(x);
        go(fog ? 0xB71940 : 0xB71990, c, {r.chance(30) ? word(x) : r.chance(60) ? word(y) : 0}); note(say("%d %d", x->users, y->users)); });
    look("pictures", 0xB71360, 60, ACT { Camera* c = camera(f); c->viewport.address = word(counted(r, 600, c->table)); c->clearsScreen = static_cast<u8>(r.below(2)); go(0xB71360, c); go(0xB700A0, c); });
    look("drawBelow", 0xB6FB80, 40, ACT { go(0xB6FB80, camera(f), {0x123, r.number(0, 1), r.number(0, 1), 0x555}); });
    look("destroyCamera", 0xB71F10, 100, ACT { Camera* c = camera(f); Fakes k; k.replace<0>(0xB6F440, FAKE { note("end node "); return 0; }); auto* x = counted(r, 600, c->table); auto* y = counted(r, 601, c->table); auto* z = counted(r, 602, c->table);
        if (r.chance(70)) c->viewport.address = word(x); if (r.chance(70)) c->fog.address = word(y); if (r.chance(70)) c->follows.address = word(z); go(0xB71F10, c); note(say("%d %d %d %X ", x->users, y->users, z->users, c->table)); c->table = 0; });
    look("constructCamera", 0xB71A80, 10, ACT {
        auto* name = fresh<String>(); name->construct("eye"); u32* c = known(fresh<u32>(kWords), 50); const u32 e = go(0xB71A80, c, {name}); const u32* v = x32::gp<u32>(c[0x180 / 4]); ids()[word(v)] = 51;
        note(say("%d %X ", e == word(c), c[0]) + words(c, 0x458)); for (int i = 1; i < 13; ++i) note(say("%X ", v[i])); });
    compare("constructPlanes", 0xB659D0, 3, [](Run& go, Random&) { u32* p = fresh<u32>(90); const u32 e = go(0xB659D0, p); std::string s = say("%d %d ", e == word(p), p[80]); for (int i = 0; i < 80; ++i) s += i % 5 == 4 ? say("%d ", p[i]) : about(std::bit_cast<float>(p[i])); u32* q = fresh<u32>(90); s += say("%d ", go(0xB652D0, q) == word(q)); for (int i = 0; i < 81; ++i) s += say("%X ", q[i]); return s; });
}
Group groupC("cameras", cameras);
}  // namespace
