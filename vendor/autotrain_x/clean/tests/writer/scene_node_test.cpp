// scene_node_test.cpp - own/scene/nodes.cpp: made-up trees of nodes; calls into the rest of the game are replaced and written down, the whole tree is compared afterwards.
#include "fakes.h"
#include "../../own/scene/resources.h"
#include <cmath>
#include <map>
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
#define FAKE [](const FakeArguments& a) -> u32
constexpr u32 kId = 0x1E0;
std::map<u32, int>& ids() { static std::map<u32, int> m; return m; }
int idOf(u32 address) { if (!address) return -1; const auto i = ids().find(address); return i == ids().end() ? static_cast<int>(address & 0xFFFFFF) + 1000000 : i->second; }
u32* known(u32* p, int id) { ids()[word(p)] = id; return p; }

u32 nodeTable() {
    u32* t = fresh<u32>(40);
    t[0] = fakeAddress<0>(FAKE { note(say("delete %d ", idOf(a.self()))); return 0; });
    t[3] = fakeAddress<1>(FAKE { note(say("kind? %X ", a[0])); return x32::m32(a.self() + 0x1E4); });
    t[4] = fakeAddress<2>(FAKE { note(say("copy %d %X to %d ", idOf(a.self()), a[0], idOf(a[1]))); return 0; });
    t[7] = fakeAddress<1>(FAKE { note(say("group of %d = %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    t[9] = fakeAddress<3>(FAKE { note(say("animate %d %d %g %d ", idOf(a.self()), a[0], a.real(1), a[2])); return 0; });
    t[14] = fakeAddress<1>(FAKE { std::string s = say("place %d ", idOf(a.self())); for (u32 i = 0; i < 16; ++i) s += say("%X ", x32::m32(a[0] + 4 * i)); note(s); return 0; });
    t[16] = fakeAddress<0>(FAKE { note(say("parent changed %d ", idOf(a.self()))); return 0; });
    t[18] = fakeAddress<0>(FAKE { note(say("moved %d ", idOf(a.self()))); return 0; });
    t[20] = fakeAddress<2>(FAKE { note(say("layers %d %X %d ", idOf(a.self()), a[0], a[1])); return 0; });
    return word(t);
}
struct Forest { std::vector<u32*> nodes; u32* scene; };
Forest grow(Random& r, int most) {
    ids().clear(); fakeLog.clear(); Forest f; const u32 table = nodeTable(); static const char* names[] = {"Gun", "gun", "Turret", "Radar01", "radar", ""};
    f.scene = known(fresh<u32>(16), 900); f.scene[0] = table; f.scene[1] = 1 + static_cast<u32>(r.below(2));
    const s32 n = 2 + r.below(most);
    for (s32 i = 0; i < n; ++i) {
        u32* node = known(fresh<u32>(128), i); auto* real = reinterpret_cast<float*>(node); node[0] = table; node[1] = 1;
        for (u32 k = 2; k < 12; ++k) real[k] = r.number(-5, 5);
        for (u32 k = 0xB0 / 4; k < 0xF0 / 4; ++k) real[k] = r.number(-5, 5);
        real[0xAC / 4] = r.number(0, 1); node[0x48 / 4] = r.next(); real[0x4C / 4] = 2; real[0x50 / 4] = 3; node[0x5C / 4] = static_cast<u32>(r.below(16)); node[0x138 / 4] = r.next() & 0xFF; node[0x170 / 4] = static_cast<u32>(r.below(3));
        for (u32 k = 0x13C / 4; k < 0x14C / 4; ++k) real[k] = r.number(-5, 5);
        node[0xA0 / 4] = r.chance(30) ? word(known(fresh<u32>(8), 800 + i)) : 0; node[0xA4 / 4] = word(f.scene); node[0x1E4 / 4] = static_cast<u32>(r.below(2));
        reinterpret_cast<String*>(node + 0x54 / 4)->construct(names[r.below(6)]);
        if (i == 0 || r.chance(25)) { node[0x3C / 4] = f.scene[3]; if (f.scene[3]) x32::m32(f.scene[3] + 0x40) = word(node); f.scene[3] = word(node); }
        else { u32* p = f.nodes[static_cast<size_t>(r.below(i))]; node[0x30 / 4] = word(p); node[0x3C / 4] = p[0x34 / 4]; if (p[0x34 / 4]) x32::m32(p[0x34 / 4] + 0x40) = word(node); p[0x34 / 4] = word(node); ++p[0x38 / 4]; }
        f.nodes.push_back(node);
    }
    return f;
}
std::string say(const u32* n, u32 bytes) {                                // numbers as they are, addresses as the number of the object
    std::string s;
    for (u32 i = 1; i < bytes / 4; ++i) {
        if (i == 0x54 / 4) { s += test::say(*reinterpret_cast<const String*>(n + i)); ++i; continue; }
        if (i * 4 == 0x164) { const auto& l = *reinterpret_cast<const Array<u32>*>(n + i); s += test::say("lights %d:", l.count); for (u32 v : l) s += test::say("%d ", idOf(v)); i += 2; continue; }
        const bool link = i * 4 == 0x30 || i * 4 == 0x34 || i * 4 == 0x3C || i * 4 == 0x40 || i * 4 == 0xA0 || i * 4 == 0xA4 || i * 4 == 0x130;
        if (link) s += test::say("#%d ", idOf(n[i])); else if (n[i]) s += test::say("%X ", n[i]); else s += "0 ";
    }
    return s;
}
std::string all(const Forest& f) { std::string s = fakeLog + test::say(" | first %d users %d ", idOf(f.scene[3]), f.scene[1]); for (u32* n : f.nodes) s += "\n" + say(n, 0x174); return s; }
void replaceGame(Fakes& k) {
    k.replace<1>(0xB8F4C0, FAKE { note(test::say("leave group %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB8F460, FAKE { note(test::say("enter group %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB6D890, FAKE { note(test::say("root %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<0>(0xB6DA30, FAKE { note(test::say("forget %d ", idOf(a.self()))); return 0; });
    k.replace<0>(0xB6DB70, FAKE { note(test::say("find place %d ", idOf(a.self()))); return 0; });
    k.replace<1>(0xB6E680, FAKE { note(test::say("parent %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<1>(0xB7BE40, FAKE { note(test::say("light %d: %d ", idOf(a.self()), idOf(a[0]))); return 0; });
    k.replace<0>(0xB91D70, FAKE { note(test::say("quad tree %d ", idOf(a.self()))); return 0; });
    k.replace<0>(0xB916F0, FAKE { return 0x55; });
    k.replace<1>(0xB78670, FAKE { note(test::say("movement %X ", a.self())); return x32::m32(a[0]) == 3 ? 4u : 0xFFFFFFFFu; });
    k.replace<3>(0xB6E150, FAKE { note(test::say("all %d %d %g %d ", idOf(a.self()), a[0], a.real(1), a[2])); return 0; });
    k.replace<0>(0x925540, FAKE { note("weak owner ends "); return 0; });
    k.replace<0>(0xB6DFA0, FAKE { note(test::say("end %d ", idOf(a.self()))); const u32 scene = x32::m32(a.self() + 0xA4); x32::m32(scene + 12) = x32::m32(a.self() + 0x3C); return 0; });
}
using Act = void (*)(Run&, Random&, Forest&);
void forest(const char* name, u32 function, int rounds, Act act) {
    compare(name, function, rounds, [act](Run& go, Random& r) { Fakes k; replaceGame(k); Forest f = grow(r, 8); act(go, r, f); return all(f); });
}
#define ACT [](Run& go, Random& r, Forest& f)
u32* one(Random& r, Forest& f) { return f.nodes[static_cast<size_t>(r.below(static_cast<s32>(f.nodes.size())))]; }
String* text(const char* t) { auto* s = fresh<String>(); s->construct(t); return s; }
const char* someName(Random& r) { static const char* names[] = {"GUN", "Turret", "radar01", "Radar", "none", ""}; return names[r.below(6)]; }
std::string number(float v) { return test::say("%.4g ", std::fabs(v) < 1e-4f ? 0.0 : static_cast<double>(v)); }

void trees() {
    forest("setGroup", 0xB6D7B0, 150, ACT { go(0xB6D7B0, one(r, f), {r.chance(70) ? word(known(fresh<u32>(4), 850)) : 0}); });
    forest("detachAll", 0xB6D820, 50, ACT { go(0xB6D820, one(r, f)); });
    forest("leaveGroups", 0xB6D850, 80, ACT { go(0xB6D850, one(r, f)); });
    forest("unlinkChild", 0xB6D940, 200, ACT { u32* c = one(r, f); go(0xB6D940, r.chance(70) && c[12] ? c[12] : word(one(r, f)), {c}); });
    forest("setPosition", 0xB6DAB0, 40, ACT { auto* v = fresh<Vec3>(); *v = {r.number(-9, 9), 2, r.number(-9, 9)}; go(0xB6DAB0, one(r, f), {v}); });
    forest("addChild", 0xB6E010, 250, ACT { u32* c = known(fresh<u32>(128), 700); c[0] = f.nodes[0][0]; c[0x5C / 4] = static_cast<u32>(r.below(16)); c[0x138 / 4] = r.next(); c[0x170 / 4] = static_cast<u32>(r.below(2)); if (r.chance(30)) c[13] = word(known(fresh<u32>(128), 701)); u32* p = one(r, f); if (r.chance(10)) c[12] = word(p); f.nodes.push_back(c); go(0xB6E010, p, {c}); });
    forest("animateByName", 0xB6E110, 60, ACT { u32* n = one(r, f); u32* an = known(fresh<u32>(16), 600); an[11] = 0x77; an[1] = 1; n[0x130 / 4] = word(an); go(0xB6E110, n, {text(r.chance(50) ? "Run" : "Walk"), 1.5f}); });
    forest("refreshWorld", 0xB6E380, 80, ACT { go(0xB6E380, one(r, f)); });
    forest("findChild", 0xB6E750, 200, ACT { note(test::say("= %d", idOf(go(0xB6E750, one(r, f), {text(someName(r)), r.below(2)})))); });
    forest("setAnimator", 0xB6EE80, 100, ACT { u32* n = one(r, f); u32* x = known(fresh<u32>(16), 601); u32* y = known(fresh<u32>(16), 602); x[0] = y[0] = n[0]; x[1] = static_cast<u32>(1 + r.below(2)); y[1] = 1; if (r.chance(70)) n[0x130 / 4] = word(x); go(0xB6EE80, n, {r.chance(20) ? word(x) : r.chance(70) ? word(y) : 0}); note(test::say("users %d %d", x[1], y[1])); });
    const auto state = ACT {
        u32* n = one(r, f); u32* to = known(fresh<u32>(128), 703); to[0] = n[0]; f.nodes.push_back(to);
        u32* an = known(fresh<u32>(16), 603); an[0] = n[0]; an[1] = 1; if (r.chance(50)) n[0x130 / 4] = word(an); u32* old = known(fresh<u32>(16), 604); old[0] = n[0]; old[1] = 1; if (r.chance(50)) to[0x130 / 4] = word(old);
        auto& lights = *reinterpret_cast<Array<u32>*>(n + 0x164 / 4); for (s32 i = r.below(4); i > 0; --i) lights.append(word(known(fresh<u32>(2), 500 + i)));
        go(0xB6F150, n, {to, r.chance(50) ? 0x20 : 1, r.chance(60) ? word(one(r, f)) : 0}); note(test::say("users %d %d", an[1], old[1])); };
    forest("copyState", 0xB6F150, 200, state);
    forest("setName", 0xB6F960, 60, ACT { u32* n = one(r, f); go(0xB6F960, n, {r.chance(20) ? word(n + 21) : word(text(someName(r)))}); });
    forest("collectNamed", 0xB6F9A0, 200, ACT { auto* v = fresh<Vector<u32>>(); go(0xB6F9A0, one(r, f), {v, text(r.chance(30) ? "" : r.chance(50) ? "un" : "Radar")}); for (u32 n : *v) note(test::say("found %d ", idOf(n))); });
    forest("buildQuadTrees", 0xB72030, 60, ACT { go(0xB72030, f.scene); });
    forest("unlinkRoot", 0xB72220, 80, ACT { std::vector<u32*> roots; for (u32* n : f.nodes) if (!n[12]) roots.push_back(n); go(0xB72220, f.scene, {roots[static_cast<size_t>(r.below(static_cast<s32>(roots.size())))]}); });
    forest("letSceneGo", 0xB72250, 20, ACT { go(0xB72250, f.scene); });
    forest("findInScene", 0xB72270, 200, ACT { note(test::say("= %d", idOf(go(0xB72270, f.scene, {text(someName(r)), r.below(2)})))); });
    forest("findInSceneExcept", 0xB72300, 300, ACT { note(test::say("= %d", idOf(go(0xB72300, f.scene, {text(someName(r)), text(someName(r))})))); });
    forest("setSceneResource", 0xB723F0, 60, ACT { u32* x = known(fresh<u32>(16), 601); x[0] = f.scene[0]; x[1] = static_cast<u32>(1 + r.below(2)); u32* y = known(fresh<u32>(16), 602); y[1] = 1; if (r.chance(70)) f.scene[7] = word(x); go(0xB723F0, f.scene, {r.chance(60) ? word(y) : 0}); note(test::say("users %d %d %d", x[1], y[1], idOf(f.scene[7]))); });
    forest("destroyScene", 0xB72430, 60, ACT { if (r.chance(50)) { u32* x = known(fresh<u32>(16), 601); x[0] = f.scene[0]; x[1] = 1; f.scene[7] = word(x); } reinterpret_cast<String*>(f.scene + 4)->construct("scene"); go(0xB72430, f.scene); note(test::say("%X %d", f.scene[0], f.scene[7])); });
    forest("animateAll", 0xB8E690, 20, ACT { go(0xB8E690, one(r, f), {r.below(5), r.number(0, 3), 1}); });
    forest("forgetWorldSize", 0xB8E6B0, 20, ACT { go(0xB8E6B0, one(r, f)); });
    forest("small reads", 0xB6DC00, 40, ACT { u32* n = one(r, f); float* to = fresh<float>(12); go(0xB6DC00, n, {to}); go(0xB6DC20, n, {to + 4}); for (int i = 0; i < 10; ++i) note(number(to[i])); note(test::say("%d %d ", go(0xB6D800, n) - word(n), go(0xB6DB60, n) - word(n))); go(0xB6DCA0, n, {r.number(0, 9)}); go(0xB6DCB0, n); note(number(static_cast<float>(go.number))); });
}
Group groupT("trees", trees);

void parts() {
    compare("group sizes", 0xB8E6C0, 30, [](Run& go, Random& r) { u32* g = fresh<u32>(128); g[0x138 / 4] = r.next(); g[0x174 / 4] = 0x101; float* v = fresh<float>(6); for (int i = 0; i < 6; ++i) v[i] = r.number(-5, 5); if (r.chance(50)) go(0xB8E6C0, g, {v}); else go(0xB8E6F0, g, {v}); std::string s; for (int i = 0; i < 100; ++i) s += test::say("%X ", g[i]); return s; });
    compare("copyNode", 0xB6F8F0, 30, [](Run& go, Random&) { u32* name = fresh<u32>(2); reinterpret_cast<String*>(name)->construct("Mast"); const u32 n = go(0xB866C0, 0, {name}); const u32 e = go(0xB6F8F0, n, {0, 0}); std::string s = test::say("%d ", e != n) + test::say(*x32::gp<String>(e + 0x54)); for (u32 i = 0; i < 0x174; i += 4) { const u32 v = x32::m32(e + i); s += v < 0x1200000 || v > 0x30000000 ? test::say("%X ", v) : "p "; } return s; });
    compare("constructModel", 0xB743C0, 20, [](Run& go, Random&) { u32* m = fresh<u32>(128); const u32 e = go(0xB743C0, m, {text("Hull")}); return test::say("%d %X ", e == addressOf(m), m[0]) + test::say(*reinterpret_cast<String*>(m + 21)); });
    compare("directionOf", 0xB8E980, 100, [](Run& go, Random& r) { float* v = fresh<float>(8); if (r.chance(80)) for (int i = 0; i < 3; ++i) v[i] = r.number(-9, 9); const u32 e = go(0xB8E980, v + 4, {v + 3}, v); std::string s = test::say("%d ", e == addressOf(v + 4)); for (int i = 0; i < 7; ++i) s += number(v[i]); return s; });
    compare("includeSphere", 0xB8E9F0, 300, [](Run& go, Random& r) { float* v = fresh<float>(8); for (int i = 0; i < 8; ++i) v[i] = r.number(i % 4 == 3 ? 0.1f : -9.0f, 9); if (r.chance(20)) v[r.below(2) * 4 + 3] = 40; go(0xB8E9F0, v, {v + 4}); std::string s; for (int i = 0; i < 4; ++i) s += number(v[i]); return s; });
    compare("model parts", 0xB90600, 40, [](Run& go, Random& r) { u32* m = fresh<u32>(128); m[96] = r.next(); std::string s = test::say("%X ", go(0xB74640, m, {0})); const s32 n = 1 + r.below(6); go(0xB90E30, m, {n}); for (s32 i = 0; i < n; ++i) go(0xB90600, m, {i, 70 + i}); s += test::say("%d ", m[98]); for (s32 i = 0; i < n; ++i) s += test::say("%d ", x32::m32(m[97] + 4 * static_cast<u32>(i))); u32* q = fresh<u32>(128); go(0xB91590, q, {n}); return s + test::say("%d", q[98]); });
    compare("findMeshSize", 0xB732D0, 120, [](Run& go, Random& r) {
        Fakes k; fakeLog.clear(); k.replace<2>(0xB47C20, FAKE { return x32::m32(a.self()); }); k.replace<2>(0xB47C40, FAKE { return 4; });
        u32* m = fresh<u32>(64); m[31] = static_cast<u32>(r.below(4)); if (r.chance(10)) m[37] = 1; u32* t = fresh<u32>(12);
        t[9] = fakeAddress<0>(FAKE { return x32::m32(a.self() + 4); }); t[4] = fakeAddress<3>(FAKE { note("open "); return x32::m32(a.self() + 8); }); t[5] = fakeAddress<0>(FAKE { note("close "); return 0; }); t[8] = fakeAddress<0>(FAKE { return x32::m32(a.self() + 12); });
        for (u32 i = 0; i < m[31]; ++i) { u32* st = fresh<u32>(4); u32* layout = fresh<u32>(60); layout[0] = r.chance(70) ? 2 : 3; layout[51] = 20; float* v = fresh<float>(60); for (int q = 0; q < 60; ++q) v[q] = r.number(-9, 9); st[0] = word(t); st[1] = word(layout); st[2] = word(v); st[3] = static_cast<u32>(r.below(10)); m[25 + i] = word(st); }
        go(0xB732D0, m); std::string s = fakeLog + test::say("%d ", m[37]); for (int i = 38; i < 44; ++i) s += test::say("%X ", m[i]); return s; });
    compare("small ones", 0xB7C920, 60, [](Run& go, Random& r) {
        u32* o = fresh<u32>(64); std::string s = test::say("%d ", go(0xB732B0, o, {r.below(5)}) - word(o)); go(0xB868B0, o); s += test::say("%X %d ", o[0], o[1]); go(0xB86930, o); s += test::say("%X ", o[0]);
        o[9] = 800; o[10] = 800 + 8 * static_cast<u32>(r.below(5)); if (r.chance(20)) o[9] = o[10] = 0; s += test::say("%d ", go(0xB87200, o));
        float* v = fresh<float>(12); for (int i = 0; i < 12; ++i) v[i] = r.number(-5, 5); go(0xB75D80, o, {v}); go(0xB75DE0, o + 16, {}, v); for (int i = 2; i < 5; ++i) s += test::say("%X ", o[i]); for (int i = 16; i < 32; ++i) s += test::say("%X ", o[i]);
        u32* l = fresh<u32>(8); l[5] = word(v); o[11] = word(l); go(0xB77480, o, {r.below(12)}); s += number(static_cast<float>(go.number)); u32* z = fresh<u32>(4); z[0] = z[3] = 9; go(0xB74410, 0, {z}); s += test::say("%d%d%d%d ", z[0], z[1], z[2], z[3]);
        u32* e = fresh<u32>(8); e[1] = static_cast<u32>(r.below(100)); e[4] = static_cast<u32>(r.below(100)); return s + test::say("%d", go(0xB7C920, 0, {e, e + 3})); });
    compare("counted places", 0xB74ED0, 60, [](Run& go, Random& r) {
        fakeLog.clear(); ids().clear(); const u32 t = nodeTable(); u32* o = fresh<u32>(128); u32* x = known(fresh<u32>(8), 1); x[0] = t; x[1] = static_cast<u32>(1 + r.below(2)); u32* y = known(fresh<u32>(8), 2); y[1] = 1; if (r.chance(70)) o[93] = word(x); go(0xB74ED0, o, {r.chance(60) ? word(y) : 0});
        u32* q = fresh<u32>(8); if (r.chance(70)) { q[2] = word(x); x[1] = static_cast<u32>(1 + r.below(2)); } go(0xB74F20, q); return fakeLog + test::say("%d %d %d %d", x[1], y[1], idOf(o[93]), q[2]); });
    compare("ratio and generator", 0xB8EB20, 60, [](Run& go, Random& r) {
        Fakes k; fakeLog.clear(); k.replace<2>(0xB451D0, FAKE { note(test::say("attach %X %X ", a.self(), a[1])); return 0; }); global<u32>(0x109032C) = 0x66; u32* n = fresh<u32>(128); n[0] = nodeTable(); n[0x1E4 / 4] = static_cast<u32>(r.below(2)); float* p = fresh<float>(4); p[2] = r.number(0, 9);
        go(0xB8EB20, p, {0, 0, n, 0}); u32* sec = fresh<u32>(12); u32* mat = fresh<u32>(40); if (r.chance(70)) sec[8] = word(mat); if (r.chance(70)) mat[31] = 0x1234; go(0xB85610, sec, {0x99}); return fakeLog + test::say("%X", n[0x184 / 4]); });
}
Group groupQ("node_parts", parts);
}  // namespace
