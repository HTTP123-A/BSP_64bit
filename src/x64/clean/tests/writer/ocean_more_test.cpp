// ocean_more_test.cpp - surf, ship trails, sky colours, painted textures and the sea settings of a mission, against the exe.
#include "render_world.h"
#include "../../own/ocean/ocean_types.h"

namespace {
using namespace test;
using namespace test::rec;
using namespace game::ocean;

u32 block(Random& r, u32 bytes = 0x200) { void* b = make(bytes); fillNumbers(b, bytes, r, 50); return addressOf(b); }
u32& at(u32 address) { return global<u32>(address); }
float& number(u32 address) { return global<float>(address); }
String* newString(const char* text) { auto* s = make<String>(); s->construct(text); return s; }

// ---- surf
u32 makeCoast(Random& r) {                                                // lines of pieces that touch end to end, in any order and direction; the last line may be a ring
    const u32 coast = block(r, 0x100), count = static_cast<u32>(r.below(9)), links = block(r, 0x200);
    at(coast + 8) = links; at(coast + 12) = count; at(coast + 16) = 16;
    number(coast + 0x34) = 0.5f;
    const bool isRing = r.chance(30);
    const u32 step = r.chance(50) && count % 3 != 0 ? 3 : 1;              // the order in the list
    u32 point = 0;
    for (u32 k = 0; k < count; ++k) {
        const u32 link = links + 28 * ((k * step) % count), flip = static_cast<u32>(r.below(2));
        if (!isRing && r.chance(20)) point += 2;                          // a gap
        const u32 ends[2] = {point, isRing && k + 1 == count ? 0 : point + 1};
        for (u32 end = 0; end < 2; ++end) { number(link + 12 * (end ^ flip)) = static_cast<float>(ends[end]) + r.number(0, 0.2f); number(link + 12 * (end ^ flip) + 4) = number(link + 12 * (end ^ flip) + 8) = 0; }
        ++point;
        at(link + 24) = r.chance(85) ? 0 : 3;
    }
    return coast;
}
void testCoast() {
    check("setCoastTime", 0xBAEC50, 4, 0, {}, [](Run& run, Random& r) { const u32 c = block(r); run(0xBAEC50, c, {r.number(1, 9)}); });
    check("setCoastMeshTime", 0xBB0A90, 4, 0, {}, [](Run& run, Random& r) { const u32 c = block(r); run(0xBB0A90, c, {r.number(1, 9)}); });
    check("constructSegment", 0xBAED40, 40, kResult, {}, [](Run& run, Random& r) { const u32 c = block(r, 0x40), a = block(r, 12), b = r.chance(10) ? a : block(r, 12); run(0xBAED40, c, {a, b}); });
    check("findNeighbour", 0xBAF0C0, 300, kResult, {}, [](Run& run, Random& r) { const u32 c = makeCoast(r), p = block(r, 12); number(p) = static_cast<float>(r.below(8)); number(p + 4) = number(p + 8) = 0; run(0xBAF0C0, c, {p, make(), r.below(10) - 1}); });
    check("findStart", 0xBAFAA0, 300, kResult, {}, [](Run& run, Random& r) { const u32 c = makeCoast(r); run(0xBAFAA0, c, {make()}); });
    check("appendPoint", 0xBAFC00, 30, kHeapToo, {}, [](Run& run, Random& r) { const u32 list = addressOf(make()); if (r.chance(60)) { at(list) = block(r, 0x800); at(list + 4) = r.chance(50) ? 3 : 18; at(list + 8) = r.chance(50) ? 18 : 40; } run(0xBAFC00, list, {block(r, 0x2C)}); });
    check("destroySegments", 0xBB0240, 4, 0, {}, [](Run& run, Random&) { auto* a = make<Array<u32>>(); a->append(4); run(0xBB0240, a); a->items.address = 0; });
    replaceCalls({{::game::exe::fn::menu::setCorners, "setStream", "Tww"}, {::game::exe::fn::menu::rebuildLayout, "rebuildLayout", "Tw"}});
    check("drawTrail", 0xBABA50, 200, kAnswer, {}, [](Run& run, Random& r) {
        const u32 t = block(r, 0x7C0), view = block(r, 0x200), resource = thing(kinds.counted), geometry = as<Node>(makeModel())->geometry.address;
        at(view + 0x198) = r.chance(90) ? 4 : 3;
        at(t + 0x180) = as<Node>(makeModel())->geometry.address;
        at(t + 0x190) = resource; at(resource + 0xC) = geometry;
        number(t + 0x1C4) = r.number(20, 90);
        u32* link = &at(t + 0x1B8);
        for (int i = 1 + r.below(40); i > 0; --i) {                         // more than 40 points: the game writes past the end, ours stops
            const u32 p = block(r, 0x2C);
            for (u32 k = 0; k < 2; ++k) number(p + 8 + 4 * k) = r.chance(5) ? 0.0f : r.number(-2, 2);
            number(p + 0x10) = r.number(0, 19);
            *link = p;
            link = &at(p + 0x28);
        }
        *link = 0;
        global<u8>(t + 0x202) = static_cast<u8>(r.chance(30));
        global<u8>(t + 0x24C) = static_cast<u8>(r.below(3));
        at(t + 0x254) = r.chance(50) ? makeModel() : 0;
        run(0xBABA50, t, {view, 0});
    });
    check("makeProfile", 0xBAA0F0, 200, 0, {}, [](Run& run, Random& r) { const u32 m = block(r, 0x20); at(m + 0x10) = static_cast<u32>(2 + r.below(8)); run(0xBAA0F0, m, {make(), 1.5f, r.number(-9, 0), 2.5f, 3.5f}); });
    for (u32 f : {0xBAC8A0u, 0xBAE170u}) check("destruct resource", f, 20, 0, {}, [f](Run& run, Random& r) {
        const u32 x = thing(kinds.counted);
        const auto one = [&] { return r.chance(70) ? thing(kinds.counted, 1 + r.below(2)) : 0; };
        if (f == 0xBAE170) { at(x + 8) = one(); at(x + 12) = one(); }
        else { at(x + 12) = one(); at(x + 0x14) = one(); global<Array<u32>>(x + 0x18).append(2); global<Array<u32>>(x + 0x24).append(2); }
        run(f, x);
        if (f == 0xBAC8A0) at(x + 0x18) = at(x + 0x20) = at(x + 0x24) = at(x + 0x2C) = 0;
    });
}
const Group coastGroup("coast", [] { makeRenderWorld(); testCoast(); });

// ---- sky
void testSky() {
    static const u32 registry = addressOf(keep(16));
    static const u32 registryTable = makeTable({{1, "enlist", "Tsw"}});
    replaceCalls({{0xB1B730, "registry", "", [](Call& c) { at(registry) = registryTable; c.leave(registry); }}, {0xC30470, "startSource", "T"}});
    for (u32 f : {0xBBC5F0u, 0xBBC740u}) check("registerFactory", f, 2, 0, {}, [f](Run& run, Random&) { run(f, make(), {newString("a")}); });
    check("constructFactories", 0xBBC900, 2, kResult | kHeapToo, {}, [](Run& run, Random&) { run(0xBBC900, make()); });
    check("createFactories", 0xBBCB40, 2, kHeapToo, {0x1090900}, [](Run& run, Random&) { run(0xBBCB40, 0); });
    check("createSurfSource", 0xBBC810, 2, kResult, {}, [](Run& run, Random&) { run(0xBBC810, 0); at(run.result + 4) = 0; });
    check("isTextureSource", 0xBBC690, 40, kAnswer, {}, [](Run& run, Random& r) { for (u32 i = 0; i < 6; ++i) at(0x109E9D0 + 4 * i) = 10 + i; run(0xBBC690, 0, {9 + r.below(8)}); });
    check("ignoreConstants", 0xBBCBD0, 2, 0, {}, [](Run& run, Random&) { run(0xBBCBD0, 0, {1, 2, 3, 4, 5}); });
    check("mix", 0xBBF280, 30, kResult, {}, [](Run& run, Random& r) { const u32 out = block(r, 16), a = block(r, 16), b = block(r, 16), t = block(r, 4); number(t) = r.number(0, 1); run(0xBBF280, out, {b, t}, a); });
    check("sampleStrip", 0xBBF440, 300, 0, {}, [](Run& run, Random& r) {
        const u32 out = block(r, 16), strip = block(r, 16), bytes = block(r, 0x80), count = static_cast<u32>(2 + r.below(12));
        at(strip) = bytes; at(strip + 4) = count;
        run(0xBBF440, out, {r.number(0.6f / static_cast<float>(count), 0.999f), r.below(2)}, strip);
    });
    check("destroyStrip", 0xBBF690, 4, 0, {}, [](Run& run, Random&) { auto* a = make<Array<u32>>(); a->append(4); run(0xBBF690, a); a->items.address = 0; });
    check("constructWeatherBase", 0xBC7B60, 2, 0, {}, [](Run& run, Random& r) { const u32 x = block(r, 0x40); run(0xBC7B60, x); });
    check("constructWeather", 0xBC6430, 4, kResult, {}, [](Run& run, Random& r) { const u32 x = block(r, 0x40); run(0xBC6430, x, {5, block(r, 12), 2.0f, 3.0f}); });
    check("createWeather", 0xBC03C0, 4, kResult | kHeapToo, {}, [](Run& run, Random& r) { run(0xBC03C0, make(), {5, block(r, 12), 2.0f, 3.0f}); });
    static const u32 layerTable = makeTable({{2, "drawLayer", "Twww"}});
    for (u32 f : {0xBC33B0u, 0xBC3410u}) check("layers", f, 20, f == 0xBC3410 ? kResult : 0, {}, [f](Run& run, Random& r) {
        const u32 x = block(r, 0x100), list = block(r, 0x40);
        at(x + 0x1C) = list; at(x + 0x20) = static_cast<u32>(r.below(4));
        for (u32 i = 0; i < 4; ++i) { const u32 layer = thing(layerTable); at(layer + 8) = i * 3; at(list + 4 * i) = layer; }
        run(f, x, {r.below(4)});
    });
}
const Group skyGroup("sky", [] { makeRenderWorld(); testSky(); });

// ---- settings of a mission
void testEnvironment() {
    for (const Callee& c : {Callee{0xB96C50, "amplitude", "Tff"}, {0xB9A450, "wind", "Tff"}, {0xB9E8B0, "foam", "Tbffffffss"}, {0xB9A4C0, "patch", "Tfff"}, {0xB9A3F0, "layers", "TVV"}, {0xB9DE30, "smallWaves", "Ts"},
            {0xB9DB50, "sky", "Ts"}, {0xB9DBB0, "underWaterFog", "Twffff"}, {0xB9A0D0, "look3", "Tfff"}, {0xB9A030, "look0", "Tffff"}, {0xB9A130, "look1", "Tff"}, {0xB9A080, "look2", "Tfff"}, {0xB84C40, "fogColour", "TV"}, {0xB84FA0, "fogDirection", "TVw"},
            {0xB84D30, "fog74", "Tf"}, {0xB84D40, "fog78", "Tf"}, {0xB84D00, "fog68", "Tf"}, {0xB84D10, "fog6C", "Tf"}, {0xB84D20, "fog70", "Tf"}, {0xB84D50, "fog7C", "Tf"}, {0xB84D60, "fog80", "Tf"}, {0xB84D80, "fog84", "Tf"}, {0xB84DC0, "fog88", "Tf"}, {0xB84DE0, "fog8C", "Tf"}, {0xB84E00, "fog90", "Tf"},
            {0xBA6FB0, "createField", "TE", [](Call& c) { c.leave(thing(kinds.counted)); }}, {0xB97100, "startSpectrum", "T", [](Call& c) { at(c.self()) = kinds.counted; at(c.self() + 4) = 1; c.leave(c.self()); }}, {0xB9DD90, "setSpectrum", "Tw"}, {0xB84E50, "startFog", "T", [](Call& c) { c.leave(c.self()); }},
            {0xBA43B0, "startDust", "Ti", [](Call& c) { c.leave(c.self()); }}, {0xBA3A60, "startBeams", "Tii", [](Call& c) { c.leave(c.self()); }}, {0x78D940, "assignDust", "Tw"}, {0x78D9F0, "assignBeams", "Tw"}, {0xBA44F0, "initializeDust", "T"}, {0xBA3BD0, "initializeBeams", "T"}})
        replaceCalls({c});
    const auto environment = [](Random& r) {
        const u32 e = block(r, 0x100), field = block(r, 0x6BC);
        at(e) = kinds.counted; at(e + 4) = 1;
        at(e + 0xA8) = field;
        auto* f = as<WaveField>(field);
        f->watched.table = kinds.counted; f->watched.handle.address = thing(kinds.counted, 2);
        f->reflectionCamera.address = makeNode(); f->refractionCamera.address = makeNode();
        f->spectrum.address = thing(kinds.counted);
        at(e + 0xB4) = r.chance(80) ? thing(kinds.counted, 1 + r.below(2)) : 0;
        for (u32 i : {0xACu, 0xB0u}) at(e + i) = r.chance(60) ? thing(kinds.counted, 1) : 0;
        return e;
    };
    check("applySettings", 0x78C9B0, 30, 0, {}, [=](Run& run, Random& r) {
        const u32 e = environment(r), s = block(r, 0x290);
        if (!at(e + 0xB4)) at(e + 0xB4) = thing(kinds.counted);
        for (u32 text : {0x1Cu, 0x24u, 0x210u, 0x280u}) as<String>(s + text)->construct(say("file%X.dds", text));
        global<u8>(s + 0xC) = static_cast<u8>(r.below(2));
        for (u32 i = 0; i < 3; ++i) number(0xE1891C + 4 * i) = static_cast<float>(i) + 0.25f;
        run(0x78C9B0, e, {s});
    });
    check("environment construct", 0x78DAA0, 30, kResult, {0xE130BC}, [](Run& run, Random& r) { run(0x78DAA0, make(0xC0), {thing(kinds.counted), r.below(2)}); });
    check("environment destruct", 0x78D5D0, 20, 0, {}, [=](Run& run, Random& r) { const u32 e = environment(r); run(0x78D5D0, e); });
    for (u32 f : {0x78DBA0u, 0x78DCF0u}) check("initialize", f, 200, 0, {}, [=](Run& run, Random& r) {
        const u32 e = environment(r), scene = r.chance(80) ? thing(kinds.counted) : 0;
        if (scene) at(scene + 8) = thing(kinds.counted, 2);
        run(f, e, {scene, r.chance(70) ? block(r, 0x80) : 0u});
    });
}
const Group environmentGroup("environment", [] { makeRenderWorld(); testEnvironment(); });
}  // namespace
