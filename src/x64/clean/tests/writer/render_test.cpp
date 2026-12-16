// render_test.cpp - own/render against the exe: pools, lights, geometry, materials, order of the batches, states, the render service.
#include "render_world.h"

namespace {
using namespace test;
using namespace test::rec;

u32 block(Random& r, u32 bytes = 0x200) { void* b = make(bytes); fillNumbers(b, bytes, r, 50); return addressOf(b); }
u32& at(u32 address) { return global<u32>(address); }
// functions that read or set fields of one object: the block, the answer and the memory tell all. Arguments: up to six numbers or blocks
void checkFields(const char* name, u32 f, int what, const char* arguments, u32 size = 0x200) {
    check(name, f, 12, what, {}, [=](Run& run, Random& r) {
        const u32 self = block(r, size);
        std::vector<Word> words;
        for (const char* p = arguments; *p; ++p) {
            if (*p == 'f') words.push_back(r.number(-9, 9));
            else if (*p == 'p') words.push_back(block(r, 0x80));
            else if (*p == 'b') words.push_back(static_cast<u32>(r.below(2)));
            else words.push_back(static_cast<u32>(*p - '0'));              // a digit stands for itself
        }
        while (words.size() < 6) words.push_back(0u);
        const size_t n = std::strlen(arguments);
        switch (n) {
            case 0: run(f, self); break;
            case 1: run(f, self, {words[0]}); break;
            case 2: run(f, self, {words[0], words[1]}); break;
            case 3: run(f, self, {words[0], words[1], words[2]}); break;
            default: run(f, self, {words[0], words[1], words[2], words[3], words[4], words[5]}); break;
        }
    });
}
// functions that put a counted object into a place
void checkPlace(const char* name, u32 f, u32 place, int index = -1) {
    check(name, f, 40, 0, {}, [=](Run& run, Random& r) {
        const u32 self = thing(kinds.counted), old = r.chance(70) ? thing(kinds.counted, 1 + r.below(2)) : 0, next = r.chance(20) ? old : r.chance(80) ? thing(kinds.counted, 1) : 0;
        const u32 i = index < 0 ? 0 : static_cast<u32>(r.below(3));
        at(self + place + 4 * i) = old;
        if (index < 0) run(f, (self), {next}); else run(f, (self), {i, next});
    });
}

// ---- pools: the doors call the same room keeper with the same pool
void testPools() {
    for (u32 inner : {0xB18200u, 0xB185A0u, 0xB85D30u, 0xB7B810u, 0xB7BAC0u, 0xB3ED40u, 0xB3EF60u, 0xB3F170u, 0xB41210u, 0xB62630u, 0xB48560u, 0xB4AC60u, 0xB4AE80u, 0xB4B0A0u, 0xB605B0u}) replaceCalls({{inner, "take", "T", [](Call& c) { c.leave(c.self() ^ 0x55); }}});
    for (u32 inner : {0xB17A80u, 0xB859B0u, 0xB7B1D0u, 0xB7B2F0u, 0xB3D860u, 0xB3D8D0u, 0xB3D940u, 0xB40A40u, 0xB62280u, 0xB47950u, 0xB479C0u, 0xB49500u, 0xB49570u, 0xB495E0u, 0xB60110u}) replaceCalls({{inner, "give", "Tw"}});
    for (u32 inner : {0xB192F0u, 0xB86420u, 0xB7C770u, 0xB7C5B0u, 0xB3F4E0u, 0xB3F2E0u, 0xB3EAD0u, 0xB3EB70u, 0xB454E0u, 0xB48B70u, 0xB48960u, 0xB4B900u, 0xB4BAB0u, 0xB4B5D0u, 0xB60700u, 0xB6E670u}) replaceCalls({{inner, "end", "T"}});
    for (u32 f : {0xB18780u, 0xB18790u, 0xB85EE0u, 0xB7BD30u, 0xB7BD40u, 0xB3F2A0u, 0xB3F2B0u, 0xB3F2C0u, 0xB3F2D0u, 0xB41820u, 0xB62760u, 0xB488C0u, 0xB4B350u, 0xB4B360u, 0xB4B370u, 0xB4B380u, 0xB606F0u})
        check(test::say("take %X", f).c_str(), f, 2, kResult, {}, [f](Run& run, Random&) { run(f, 0); });
    for (u32 f : {0xB17D70u, 0xB85B20u, 0xB7B600u, 0xB7B610u, 0xB3DCC0u, 0xB3DCD0u, 0xB3DCE0u, 0xB3DCF0u, 0xB41040u, 0xB623C0u, 0xB47C00u, 0xB49950u, 0xB49960u, 0xB49970u, 0xB60260u})
        check(test::say("give %X", f).c_str(), f, 2, 0, {}, [f](Run& run, Random&) { run(f, make()); });
    for (u32 f : {0xB194B0u, 0xB86690u, 0xB7C850u, 0xB7C820u, 0xB7C800u, 0xB3F5B0u, 0xB3F590u, 0xB3F410u, 0xB3F430u, 0xB46910u, 0xB48CA0u, 0xB48C80u, 0xB4C210u, 0xB4C230u, 0xB4BF10u, 0xB60770u})
        check(test::say("destroy %X", f).c_str(), f, 6, kResult, {}, [f](Run& run, Random& r) { run(f, make(), {r.below(4)}); });
}
const Group poolGroup("pools", [] { makeRenderWorld(true); testPools(); });

// ---- lights
constexpr u32 kReached = 0x1E0, kNodeLights = 0x164, kScenes = 8;
void fillList(u32 place, std::initializer_list<u32> all, Random& r) {
    auto& list = global<Array<u32>>(place);
    list = {{addressOf(make(0x100))}, 0, 0x40};
    for (u32 one : all) if (r.chance(70)) list.items[list.count++] = one;
    if (list.count && r.chance(30)) list.capacity = list.count;           // no room: the next one makes the list grow
}
void sayList(const char* name, u32 place) {
    const auto& list = global<Array<u32>>(place);
    Record rec{name, {static_cast<u32>(list.count)}, {}};
    for (u32 one : list) rec.words.push_back(one);
    records.push_back(rec);
}
void testLights() {
    replaceCalls({{0xB6EF20, "reach", "Tw"}, {0xB6F5A0, "startNode", "Ts"}, {0xB83700, "insert", "Txi"}, {0xB83E50, "erase", "Ti"}});
    for (u32 f : {0xB7AA00u, 0xB7AA10u, 0xB7AA70u, 0xB7AAA0u, 0xB7AAE0u, 0xB7AB10u, 0xB7AB40u, 0xB7AB50u, 0xB8F9C0u})
        check(test::say("type %X", f).c_str(), f, 2, kResult, {}, [f](Run& run, Random&) { for (u32 a = 0x1090110; a < 0x10901D0; a += 4) at(a) = a * 7; at(0x10903C8) = 77; run(f, 0); });
    for (u32 f : {0xB7C420u, 0xB7C580u, 0xB7C6D0u, 0xB7C740u})
        check(test::say("is %X", f).c_str(), f, 200, kAnswer, {}, [f](Run& run, Random& r) { for (u32 a = 0x1090110; a < 0x10901D0; a += 4) at(a) = a * 7; run(f, 0, {(0x1090110 + 4 * static_cast<u32>(r.below(48))) * 7}); });
    for (u32 f : {0xB7AF90u, 0xB7B010u}) checkFields("light strength", f, 0, "f");
    checkFields("setBaseDiffuse", 0x4B62E0, 0, "p");
    checkFields("shadowsOf", 0xB7AAB0, kResult, "");
    checkFields("directionFromAngles", 0x4B4D80, kResult, "ff");
    checkFields("ambientColour", 0xB7AA20, kResult, "");
    for (const char* face : {"0", "3", "5"}) checkFields("ambientFace", 0xB7AA40, kResult, face);
    checkFields("setAmbientColour", 0xB7AF20, 0, "p");
    checkFields("setThirdColour", 0xB7AF40, 0, "p");
    checkFields("setAmbientFace", 0xB7AF60, 0, "p4");
    const auto pair = [](u32 f, const char* name, u32 place, bool adds, bool other) {
        check(name, f, 60, 0, {}, [=](Run& run, Random& r) {
            const u32 self = thing(kinds.node), a = thing(kinds.node), b = thing(kinds.node), c = thing(kinds.node);
            if (!adds || r.chance(80)) fillList(self + place, {a, b, c, a}, r);
            const u32 back = other ? kReached : 0;
            if (back) fillList(a + back, {b, self}, r);
            run(f, (self), {a});
            sayList("list", self + place);
            if (back) sayList("back", a + back);
            at(self + place) = at(self + place + 8) = 0;
        });
    };
    pair(0xB7BE40, "addReached", kReached, true, false);
    pair(0xB7C1A0, "forgetReached", kReached, false, false);
    pair(0xB6EED0, "addLight", kNodeLights, true, true);
    pair(0xB6F3C0, "forgetLight", kNodeLights, false, false);
    pair(0xB7BF90, "addScene", kScenes, true, false);
    pair(0xB7BD50, "forgetScene", kScenes, false, false);
    check("forgetAllReached", 0xB7C160, 40, 0, {}, [](Run& run, Random& r) {
        const u32 self = thing(kinds.node), a = thing(kinds.node), b = thing(kinds.node);
        fillList(self + kReached, {a, b}, r);
        for (u32 n : {a, b}) fillList(n + kNodeLights, {b, self, a}, r);
        run(0xB7C160, (self));
        sayList("self", self + kReached); sayList("a", a + kNodeLights); sayList("b", b + kNodeLights);
    });
    for (u32 f : {0xB72140u, 0xB7B090u}) check("reachNodes", f, 40, 0, {}, [f](Run& run, Random& r) {
        const u32 scene = thing(kinds.node), light = thing(kinds.node);
        u32* link = &at(scene + 0xC);
        for (int i = r.below(4); i > 0; --i) { *link = makeNode(); link = &as<Node>(*link)->next.address; }
        if (r.chance(50)) fillList(light + kReached, {scene}, r);
        if (f == 0xB72140) run(f, (scene), {light}); else run(f, (light), {scene});
    });
    check("setAmbient", 0xB825D0, 60, 0, {}, [](Run& run, Random& r) {
        const u32 scene = thing(kinds.node), old = r.chance(70) ? thing(kinds.counted, 1 + r.below(2)) : 0, next = r.chance(20) ? old : r.chance(80) ? thing(kinds.counted) : 0;
        for (u32 light : {old, next}) if (light) fillList(light + kScenes, {scene}, r);
        at(scene + 0x10) = old;
        run(0xB825D0, (scene), {next});
        for (u32 light : {old, next}) if (light) sayList("scenes", light + kScenes);
    });
    for (u32 f : {0xB83D50u, 0xB83EC0u}) check("light list", f, 20, 0, {}, [f](Run& run, Random& r) { at(0x109018C) = 99; run(f, (thing(kinds.node)), {r.chance(60) ? makeModel() : makeNode()}); });
    for (u32 f : {0xB7C4C0u, 0xB7C6B0u, 0xB7C710u}) check("construct light", f, 4, f == 0xB7C4C0 ? 0 : kResult, {}, [f](Run& run, Random& r) { auto* name = make<String>(); name->construct("sun"); const u32 self = block(r, 0x200); run(f, (self), {name}); });
    check("destructPoint", 0xB7C770, 10, 0, {}, [](Run& run, Random& r) {
        const u32 self = thing(kinds.node), a = thing(kinds.node);
        auto& list = global<Array<u32>>(self + kReached);
        if (r.chance(70)) { list.append(a); fillList(a + kNodeLights, {self}, r); }
        run(0xB7C770, (self));
        list.items.address = 0; list.capacity = 0;
    });
    check("destructAmbient", 0xB7C450, 10, 0, {}, [](Run& run, Random& r) {
        const u32 self = thing(kinds.counted);
        auto& list = global<Array<u32>>(self + kScenes);
        if (r.chance(70)) list.append(5);
        run(0xB7C450, (self));
        list.items.address = 0; list.capacity = 0;
    });
}
const Group lightGroup("lights", [] { makeRenderWorld(); testLights(); });

// ---- sections, geometry, materials, targets. Their own functions are the ones under test: nothing of them is replaced here
void testGeometry() {
    check("constructSection", 0xB857F0, 4, kResult, {}, [](Run& run, Random&) { run(0xB857F0, make(0x64)); });
    resetGlobals = true;                                                  // the pool of the sections
    check("createSection", 0x533FA0, 4, 0, {}, [](Run& run, Random&) { run(0x533FA0, 0); });
    resetGlobals = false;
    checkPlace("setMaterial", 0xB864C0, 0x20);
    checkPlace("setLayout", 0xB86650, 0x50);
    checkPlace("setSectionStream", 0xB86500, 0x3C, 1);
    checkPlace("setTexture", 0xB189F0, 0x10, 1);
    checkPlace("setColourTarget", 0xB1FAB0, 8, 1);
    checkPlace("setDepthTarget", 0xB1FB00, 0x18);
    check("addStream", 0xB85B80, 20, 0, {}, [](Run& run, Random& r) { Section* s = makeSection(); s->streamCount = static_cast<u32>(r.below(3)); run(0xB85B80, s, {thing(kinds.counted)}); });
    check("clearStreams", 0xB86550, 60, 0, {}, [](Run& run, Random& r) { Section* s = makeSection(); s->streamCount = static_cast<u32>(r.below(3)); for (int i = 0; i < 2; ++i) { if (r.chance(30)) s->streams[i].address = 0; else s->streams[i]->users = 1 + r.below(2); } run(0xB86550, s); });
    checkFields("isIndexed", 0xB855F0, kAnswer, "");
    check("setStream", 0xB73BB0, 60, 0, {}, [](Run& run, Random& r) {
        const u32 self = thing(kinds.counted);
        const u32 count = static_cast<u32>(r.below(5));
        at(self + 0x7C) = count;
        for (u32 i = 0; i < count; ++i) at(self + 0x64 + 4 * i) = r.chance(70) ? thing(kinds.counted, 1 + r.below(2)) : 0;
        run(0xB73BB0, (self), {r.below(5), r.chance(80) ? thing(kinds.counted) : 0u});
    });
    for (const char* i : {"0", "3"}) checkFields("streamOf", 0xB73260, kResult, i);
    checkFields("streamCountOf", 0xB72B20, kResult, "");
    checkFields("forgetBounds", 0xB72B50, 0, "");
    check("forgetSections", 0xB73C10, 20, 0, {}, [](Run& run, Random& r) {
        Geometry* g = as<Node>(makeModel(1 + r.below(3)))->geometry.get();
        for (u32 i = 0; i < g->sectionCount; ++i) g->sections[i]->users = 1 + r.below(2);
        g->sectionRoom = 16;
        run(0xB73C10, g);
        for (int i = 0; i < 4; ++i) g->sections[i].address = 0;
    });
    check("setOwner", 0xB18A40, 60, 0, {}, [](Run& run, Random& r) {
        const u32 self = thing(kinds.counted);
        at(self + 0xC) = r.chance(70) ? thing(kinds.counted, 1 + r.below(2)) : 0;
        global<u8>(self + 0x10D) = static_cast<u8>(r.below(2));
        run(0xB18A40, (self), {r.chance(70) ? thing(kinds.counted) : 0u, r.below(2)});
    });
    check("setTexture count", 0xB189F0, 30, 0, {}, [](Run& run, Random& r) { const u32 self = thing(kinds.counted); at(self + 0x34) = static_cast<u32>(r.below(4)); run(0xB189F0, (self), {r.below(6), thing(kinds.counted)}); });
    check("textureCountOf", 0xB179C0, 4, kResult, {}, [](Run& run, Random& r) { const u32 self = thing(kinds.counted); at(self + 0x34) = 0xFFFF0000u + static_cast<u32>(r.below(4)); run(0xB179C0, (self)); });
    checkFields("setAlphaLimit", 0xB17310, 0, "7");
    checkFields("setLighting", 0xB179D0, 0, "0p");
    checkFields("lightingOf", 0xB179F0, kResult, "0");
    checkFields("effectName", 0xB172D0, kResult, "");
    checkFields("setEffectOrder", 0xB172E0, 0, "5");
    replaceCalls({{0xB17E10, "addParameter", "Tspww", [](Call& c) { c.leave(0x1234); }}});
    checkFields("constructTargets", 0xB1FBB0, kResult, "");
    for (const char* i : {"0", "2"}) checkFields("colourTarget", 0xB1F6D0, kResult, i);
    checkFields("hasGamma", 0xB1F710, kAnswer, "");
    checkFields("setCorner", 0xB1F920, 0, "p");
    checkFields("setSize", 0xB1F940, 0, "p");
    checkFields("setNearest", 0xB1F750, 0, "f");
    checkFields("setFarthest", 0xB1F760, 0, "f");
    checkFields("isCut", 0xB1F7D0, kAnswer, "");
    const auto number = [](const char* name, u32 f, bool isList) { check(name, f, 4, isList ? kResult : 0, {}, [=](Run& run, Random& r) { auto* n = make<String>(); n->construct("g_value"); if (isList) run(f, make(), {n, block(r), 3}); else run(f, make(), {n, block(r)}); }); };
    number("addFloat", 0xB18B20, false); number("addFloat2", 0xB18B00, false); number("addFloat3", 0xB18AE0, false);
    number("addFloat4", 0xB18AA0, false); number("addMatrix", 0xB18B40, false); number("addList", 0xB18AC0, true);
}
const Group geometryGroup("geometry", [] { makeRenderWorld(true); testGeometry(); });

// ---- every frame
struct Entry { float unknown0; u32 section, unknown8, model, camera; float distance, unknown18; u32 unknown1C, low, high; };
Entry* makeEntry(Random& r) {
    auto* e = make<Entry>();
    Section* s = makeSection();
    Material& m = *s->material.get();
    m.textureCount = static_cast<s16>(r.below(3));
    m.firstTexture.address = r.chance(80) ? makeTexture(8, 8) : 0;
    if (m.firstTexture) at(m.firstTexture.address + 0x20) = static_cast<u32>(r.below(0x2000));
    const u32 effect = block(r, 0x100);
    at(effect + 0xB0) = static_cast<u32>(r.below(70) - 4);
    global<u8>(effect + 0xC0) = static_cast<u8>(r.below(256));
    m.effect.address = effect;
    e->section = addressOf(s); e->distance = r.number(-10, 9000); e->low = static_cast<u32>(r.below(3)); e->high = static_cast<u32>(r.below(3));
    return e;
}
void testBatches() {
    replaceCalls({{0xB24460, "setState", "Tww"}, {0xB24610, "setSampler", "Twww"}, {0xB33AD0, "enter", "T", [](Call& c) { c.leave(1); }}, {0xB33B00, "leave", "Tb"}, {0xB1DDD0, "endCommand", "T"}});
    check("constructEntry", 0xB51A20, 80, 0, {}, [](Run& run, Random& r) {
        static const u32 table = makeTable({{18, "centre", "T", [](Call& c) { c.leave(&as<Node>(c.self())->world.place.v); }}});
        const u32 model = makeNode();
        at(model) = table;
        Section* s = makeSection();
        s->bounds[4] = r.number(-5, 5);
        run(0xB51A20, make(0x28), {r.number(0, 9), s, 5, model, makeNode(), r.number(0, 9), r.chance(50) ? r.number(1, 90) : -1.0f, 7});
    });
    checkFields("constructBatch", 0xB51D20, 0, "");
    check("addEntry", 0xB51CB0, 30, kHeapToo, {}, [](Run& run, Random& r) { const u32 b = thing(kinds.counted); if (r.chance(50)) fillList(b + 0xC, {5, 6, 7}, r); run(0xB51CB0, (b), {make()}); });
    check("destructBatch", 0xB51D50, 4, 0, {}, [](Run& run, Random&) { const u32 b = thing(kinds.counted); global<Array<u32>>(b + 0xC).append(5); run(0xB51D50, (b)); at(b + 0xC) = at(b + 0x14) = 0; });
    for (u32 f : {0xB51B00u, 0xB51AB0u}) check("isBefore", f, 300, kAnswer, {}, [f](Run& run, Random& r) { Entry *a = makeEntry(r), *b = makeEntry(r); if (r.chance(60)) at(as<Section>(a->section)->material->effect.address + 0xB0) = at(as<Section>(b->section)->material->effect.address + 0xB0); if (r.chance(20)) a->distance = b->distance; run(f, a, {}, b); });
    check("sortBatch", 0xB51DF0, 80, 0, {}, [](Run& run, Random& r) {
        const u32 b = thing(kinds.counted), count = static_cast<u32>(r.below(40));
        auto& list = global<Array<u32>>(b + 0xC);
        list = {{addressOf(make(0x100))}, static_cast<s32>(count), 64};
        for (u32 i = 0; i < count; ++i) list.items[static_cast<s32>(i)] = addressOf(makeEntry(r));
        const u32 rules = kinds.queue;
        std::memset(as<void>(rules), 0, 0x40);
        at(rules + 4) = at(rules + 12) = r.chance(90);
        run(0xB51DF0, (b), {r.below(2)});
    });
    const auto card = [](u32 renderer) {
        static const u32 table = makeTable({{102, "setStreamSourceFreq", "www"}, {92, "setVertexShader", "ww"}, {47, "setViewport", "wV"}, {75, "setScissorRect", "ww"}});
        at(renderer + 0x1A10) = thing(table);
    };
    for (u32 f : {0xB27A80u, 0xB27B90u}) check("bind states", f, 40, 0, {}, [f](Run& run, Random& r) {
        const u32 renderer = block(r, 0x1E00), place = f == 0xB27A80 ? 0x34 : 0x3C;
        const auto states = [&] { const u32 s = thing(kinds.counted, 1 + r.below(2)); at(s + 8) = block(r, 0x80); at(s + 12) = static_cast<u32>(r.below(5)); return s; };
        const u32 old = r.chance(80) ? states() : 0;
        at(renderer + place) = old;
        run(f, (renderer), {r.chance(20) ? old : r.chance(80) ? states() : 0});
    });
    const auto lock = [](Random& r) { global<u8>(0x108D6DC) = static_cast<u8>(r.below(2)); };
    check("setStreamRepeats", 0xB24A40, 40, 0, {}, [=](Run& run, Random& r) { lock(r); const u32 x = block(r, 0x1E00); card(x); const u32 i = static_cast<u32>(r.below(4)); if (r.chance(40)) at(x + 0x1780 + 16 * i) = 3; run(0xB24A40, (x), {i, 3}); });
    check("bindVertexShader", 0xB21D10, 60, 0, {}, [=](Run& run, Random& r) {
        lock(r);
        const u32 x = block(r, 0x1E00), a = block(r, 0x20), b = block(r, 0x20);
        card(x);
        at(x + 0x1BC0) = 5;
        at(a + 8) = 5; at(b + 8) = r.chance(50) ? 5 : 6;
        at(x + 0x1770) = r.chance(70) ? a : 0;
        run(0xB21D10, (x), {r.chance(70) ? b : 0});
    });
    check("bindViewport", 0xB26770, 30, 0, {}, [=](Run& run, Random& r) { lock(r); const u32 x = block(r, 0x1E00), v = block(r, 0x40); card(x); global<u8>(v + 0x20) = static_cast<u8>(r.below(2)); run(0xB26770, (x), {v}); });
    check("writeTransposed", 0xB404A0, 20, 0, {}, [](Run& run, Random& r) { const u32 out = block(r, 0x40); run(0xB404A0, (out), {block(r, 0x40)}); });
    static const u32 bufferTable = makeTable({{2, "useBuffer", "Twwwww", [](Call& c) { c.leave(0x777); }}});
    static const u32 userTable = makeTable({{2, "forgetPlace", "T"}});
    check("rewind", 0xB232B0, 20, 0, {}, [=](Run& run, Random& r) {
        lock(r);
        startRenderer();
        const u32 x = block(r, 0x40), count = static_cast<u32>(r.below(4));
        at(x + 8) = block(r, 0x40); at(x + 12) = count;
        for (u32 i = 0; i < count; ++i) at(at(x + 8) + 4 * i) = thing(userTable);
        run(0xB232B0, (x));
    });
    check("lockStream", 0xB49980, 80, kResult, {}, [=](Run& run, Random& r) {
        lock(r);
        startRenderer();
        const u32 x = block(r, 0x80), layout = block(r, 0x100);
        at(layout + 0xCC) = 12; at(x + 0x68) = layout; at(x + 0x64) = 9; at(x + 0x70) = 4;
        at(x + 0x58) = r.chance(80) ? thing(bufferTable) : 0;
        at(x + 0x60) = r.chance(50) ? 0x1000 : 0x2000;
        run(0xB49980, (x), {r.below(3) * 5, r.below(4), r.below(2) * 0x2000});
    });
}
const Group batchGroup("batches", [] { makeRenderWorld(); testBatches(); });

// ---- the service
void testService() {
    replaceCalls({{0xB4EF90, "addDistortion", "Tww"}, {0xB4F030, "releaseDistortion", "T"}, {0xB1DDD0, "endCommand", "T"}});
    checkFields("hdrOf", 0xB0CF30, kResult, "");
    checkFields("setHdr", 0xB0E9B0, 0, "p");
    checkFields("systemMatrixOf", 0xB0D100, kResult, "");
    checkFields("targetsOf", 0xB0D0D0, kResult, "");
    checkFields("setSightBlur", 0xB0CF80, 0, "ff", 0x300);
    check("setFade", 0xB0D6A0, 30, 0, {}, [](Run& run, Random& r) { const u32 s = block(r, 0x300); run(0xB0D6A0, (s), {1.0f, 3.0f, r.chance(30) ? 0.0f : 2.5f, 4.0f, 5.0f, 6.0f}); });
    checkFields("getFade", 0xB0CFC0, 0, "ppp", 0x300);
    checkFields("setMotionBlur", 0xB0EA20, 0, "p", 0x300);
    checkFields("setBlackBars", 0xB0D0B0, 0, "f", 0x300);
    checkFields("setSmallPicture", 0xB0D160, 0, "b", 0x300);
    for (u32 f : {0xB0FD70u, 0xB0FDC0u, 0xB0FE10u, 0xB0FE60u}) check("setRemap", f, 10, 0, {}, [f](Run& run, Random& r) {
        startRenderer();
        const u32 s = thing(kinds.counted);
        for (u32 i = 0; i < 4; ++i) at(s + 0x66C + 4 * i) = r.chance(60) ? thing(kinds.counted, 1 + r.below(2)) : 0;
        auto* name = make<String>(); name->construct("remap.dds");
        run(f, (s), {name});
    });
    const auto distortion = [](u32 f, const char* name, int arguments) { check(name, f, 20, 0, {}, [=](Run& run, Random& r) {
        const u32 s = block(r, 0x300), d = thing(kinds.node), scene = thing(kinds.node);
        at(d + 0x3C) = scene;
        at(s + 0x30) = r.chance(70) ? d : 0;
        if (arguments == 2) run(f, (s), {5, 6}); else if (arguments == 1) run(f, (s), {5}); else run(f, (s));
    }); };
    distortion(0xB0D170, "addDistortion", 2); distortion(0xB0D180, "forgetDistortion", 0); distortion(0xB0D190, "releaseDistortion", 0); distortion(0xB0D7B0, "setWatched", 1);
    // nodes take themselves out of the list: the recorder does it for them
    replaceCalls({{::game::exe::fn::ship::initModel, "leaveScene", "Tw", [](Call& c) { at(as<Node>(c.self())->parent.address + 0xC) = as<Node>(c.self())->next.address; }}});
    check("emptyScene", 0xB4EC90, 20, 0, {}, [](Run& run, Random& r) {
        const u32 d = thing(kinds.node), scene = thing(kinds.node);
        at(d + 0x3C) = scene;
        u32* link = &at(scene + 0xC);
        for (int i = r.below(4); i > 0; --i) { *link = makeNode(); as<Node>(*link)->parent.address = scene; link = &as<Node>(*link)->next.address; }
        run(0xB4EC90, (d));
    });
    static const u32 commandTable = makeTable({{0, "draw", "T", [](Call& c) { if (const u32 queue = at(c.self() + 0x44)) { if (at(c.self() + 0x48)) at(queue + 0x18) = 0; else at(at(queue + 0x14) + 4 * at(queue + 0x18) - 4) = 0; } }}});     // a command may empty its queue or take itself out
    const auto queue = [](Random& r) { const u32 q = thing(kinds.counted); at(q + 0x14) = addressOf(make(0x40)); const u32 count = static_cast<u32>(1 + r.below(3)); at(q + 0x18) = count; for (u32 i = 0; i < count; ++i) at(at(q + 0x14) + 4 * i) = thing(commandTable); at(q + 0x20) = static_cast<u32>(r.below(3)); return q; };
    for (const char* kind : {"0pp", "1pp"}) checkFields("howToSort", 0xB1CB30, 0, kind);
    checkFields("setLabel", 0xB1BF50, 0, "p");
    check("setLastLabel", 0xB1CB50, 10, 0, {}, [=](Run& run, Random& r) { const u32 q = queue(r); run(0xB1CB50, (q), {block(r, 0x20)}); });
    checkFields("modeOf", 0xB1BF90, kResult, "");
    static const u32 workerTable = makeTable({{3, "beginFrame", "T"}, {5, "endFrame", "T", [](Call& c) { c.leave(4); }}, {70, "startThread", "Twww", [](Call& c) { c.leave(3); }}, {71, "stopThread", "T"}});
    const auto worker = [] { global<u32>(::game::exe::var::mission::renderer) = thing(workerTable); };
    check("setMode", 0xB1C460, 30, 0, {}, [=](Run& run, Random& r) { worker(); const u32 q = queue(r); run(0xB1C460, (q), {r.below(3)}); });
    check("startThread", 0xB1C4A0, 2, kResult, {}, [=](Run& run, Random&) { worker(); run(0xB1C4A0, 0, {0x11, 0x22, 0x33}); });
    check("resetMode", 0xB1C4B0, 10, kResult, {}, [=](Run& run, Random& r) { worker(); const u32 q = queue(r); run(0xB1C4B0, (q)); });
    check("drawLast", 0xB1E6D0, 40, 0, {}, [=](Run& run, Random& r) {
        const u32 q = queue(r);
        const u32 last = at(q + 0x18) - 1;
        at(at(q + 0x14) + 4 * last) = addressOf(allocate(0x50));          // it is freed
        at(at(at(q + 0x14) + 4 * last)) = commandTable;
        at(at(at(q + 0x14) + 4 * last) + 0x44) = 0;
        if (r.chance(20)) at(q + 0x18) = 0;
        else if (r.chance(40)) { const u32 c = at(at(q + 0x14) + 4 * last); at(c + 0x44) = q; at(c + 0x48) = static_cast<u32>(r.below(2)); const u32 list = addressOf(make(0x50)) + 4; std::memcpy(as<void>(list), as<void>(at(q + 0x14)), 0x40); at(q + 0x14) = list; }                                     // a word of 0 before the list: the exe looks there when the queue is empty
        run(0xB1E6D0, (q));
    });
    checkFields("accept", 0x6EF890, kAnswer, "00");
    checkFields("constructDebugFlags", 0xB854D0, kResult, "");
    const auto declaration = [](Random& r) {
        const u32 d = thing(kinds.counted);
        for (u32 list = 0; list < 5; ++list) { const u32 parts = block(r, 0x80), count = static_cast<u32>(r.below(6)); at(d + 0xC + 12 * list) = parts; at(d + 0x10 + 12 * list) = count; for (u32 i = 0; i < 6; ++i) { at(parts + 20 * i) = 4 * i; at(parts + 20 * i + 4) = static_cast<u32>(r.below(8)); at(parts + 20 * i + 12) = static_cast<u32>(r.below(3)); } }
        at(d + 0xCC) = static_cast<u32>(r.below(60));
        return d;
    };
    for (u32 f : {0xB47C20u, 0xB47C40u, 0xB47C60u, 0xB47CE0u, 0xB47C90u}) check("part of vertex", f, 60, f == 0xB47C90 ? kAnswer : kResult, {}, [=](Run& run, Random& r) { const u32 d = declaration(r); run(f, (d), {r.below(3), r.below(3)}); });
    check("computeStride", 0xB47D20, 20, 0, {}, [=](Run& run, Random& r) { const u32 d = declaration(r); run(0xB47D20, (d)); });
    check("computeLayoutStride", 0xB47D60, 20, 0, {}, [=](Run& run, Random& r) { const u32 l = thing(kinds.counted); at(l + 0x38) = static_cast<u32>(r.below(5)); for (u32 i = 0; i < 4; ++i) at(l + 8 + 12 * i) = declaration(r); run(0xB47D60, (l)); });
    for (u32 f : {0xB5FF00u, 0xB48CD0u, 0xB48CE0u, 0xB48D10u, 0xB3CE70u, 0xB1FEB0u, 0xB1FEF0u, 0xB1FED0u, 0xB201C0u, 0xB1FFC0u, 0xB20090u, 0xB1FF50u, 0xB1FF60u, 0xB1FFF0u, 0xB20000u, 0xB5B820u, 0xB5B890u, 0xA8FDA0u, 0xA8FDB0u, 0xAD56D0u, 0xAD57D0u})
        checkFields(test::say("get %X", f).c_str(), f, kResult, "", 0x1E00);
    checkFields("hasBushShadows", 0xAD5760, kAnswer, "");
    checkFields("forgetPlace", 0xB48D40, 0, "");
    checkFields("forgetIndexPlace", 0xB48DD0, 0, "");
    checkFields("setPacking", 0xB61D90, 0, "5");
    checkFields("setToldSize", 0xB3CEB0, 0, "56");
    checkFields("setSampleCount", 0xB3CE20, 0, "5");
    checkFields("setUnknown13C", 0xB400C0, 0, "b");
    checkFields("setTextureDetail", 0xB1FFB0, 0, "5", 0x1E00);
    checkFields("setFoliageTime", 0xAF0450, 0, "f");
    checkFields("setCausticsScale", 0xBBCBC0, 0, "f");
}
const Group serviceGroup("service", [] { makeRenderWorld(true); testService(); });
}  // namespace
