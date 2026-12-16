// render_more_test.cpp - own/render against the exe, second part: slabs, vertices, debug lines, buffers, order of entries.
#include "render_world.h"

namespace {
using namespace test;
using namespace test::rec;

u32& at(u32 address) { return global<u32>(address); }
float& number(u32 address) { return global<float>(address); }

// ---- slabs: rooms are taken and given back in any order
struct Kind { const char* name; u32 take, give, freeEmpty; bool takesOurs, givesOurs; };
void testSlabs() {
    for (const auto& [f, size] : {std::pair{0xB85650u, 0x1984u}, {0xB48DF0u, 0x644u}, {0xB48EB0u, 0xF44u}, {0xB5FF50u, 0x944u}, {0xB620F0u, 0x244u}})
        check("construct slab", f, 2, kResult, {}, [f, size](Run& run, Random&) { run(f, make(size), {7}); });
    for (const Kind& k : {Kind{"sections", 0xB85D30, 0xB859B0, 0xB85C90, true, false}, {"point lights", 0xB7B810, 0xB7B1D0, 0, true, true}, {"state lists", 0xB62630, 0xB62280, 0xB62590, true, true}, {"layouts", 0xB605B0, 0xB60110, 0xB60350, true, false},
            {"buffers", 0xB4AC60, 0xB49500, 0, true, false}, {"vertex streams", 0xB4AE80, 0xB49570, 0xB4A3F0, true, true}, {"passes", 0xB41210, 0xB40A40, 0, false, true}, {"direct lights", 0xB7BAC0, 0xB7B2F0, 0, false, true}})
        for (u32 f : {k.takesOurs ? k.take : 0, k.givesOurs ? k.give : 0, k.freeEmpty}) if (f) check(k.name, f, 60, 0, {}, [k](Run& run, Random& r) {
            const u32 pool = addressOf(make(0x40));
            at(pool + 0x34) = 0xFFFFFFFF;
            std::vector<u32> rooms;
            for (int i = 0; i < 180; ++i) {
                if (rooms.empty() || r.chance(i < 110 ? 75 : 12)) {
                    if (k.takesOurs) run(k.take, pool); else run.prepare(k.take, pool);
                    rooms.push_back(run.result);
                    note("took", {run.result});
                } else {
                    const size_t gone = static_cast<size_t>(r.below(static_cast<int>(rooms.size())));
                    if (k.givesOurs) run(k.give, pool, {rooms[gone]}); else run.prepare(k.give, pool, {rooms[gone]});
                    rooms[gone] = rooms.back();
                    rooms.pop_back();
                }
                note("pool", {at(pool + 0x24), at(pool + 0x2C), at(pool + 0x34)});
            }
            if (r.chance(60)) {                                           // whole slabs full, empty or between: the steps above seldom come to that
                const u32 most = k.take == 0xB85D30 ? 64 : 32;
                const auto giveAll = [&](const auto& isGone) { std::vector<u32> left; for (u32 room : rooms) if (isGone()) { if (k.givesOurs) run(k.give, pool, {room}); else run.prepare(k.give, pool, {room}); } else left.push_back(room); rooms = left; };
                const auto take = [&] { if (k.takesOurs) run(k.take, pool); else run.prepare(k.take, pool); rooms.push_back(run.result); note("took", {run.result}); };
                giveAll([] { return true; });
                for (u32 i = static_cast<u32>(r.below(5)) * most; i > 0; --i) take();
                u32 i = 0;
                int how = 0;
                giveAll([&] { if (i++ % most == 0) how = r.below(3); return how == 0 || (how == 1 && r.chance(30)); });
                for (u32 more = static_cast<u32>(r.below(static_cast<int>(2 * most))); more > 0; --more) take();
                if (r.chance(50)) { i = 0; giveAll([&] { if (i++ % most == 0) how = r.below(2); return how == 0; }); }
            }
            if (k.freeEmpty && r.chance(10)) { for (u32 room : rooms) run.prepare(k.give, pool, {room}); rooms.clear(); run.prepare(k.freeEmpty, pool); }                                     // no slab at all
            if (k.freeEmpty) run(k.freeEmpty, pool);
            note("end", {at(pool + 0x2C), at(pool + 0x34)});
            for (u32 room : rooms) run.prepare(k.give, pool, {room});     // the numbers of the slabs are still right
            for (u32 i = 0; i < at(pool + 0x2C); ++i) note("slab", {at(at(pool + 0x28) + 4 * i)});
        });
    check("declared layouts", 0xB48050, 25, 0, {}, [](Run& run, Random& r) {
        const u32 pool = addressOf(make(0x40)), slabs = addressOf(make(0x40)), count = static_cast<u32>(r.below(6));
        at(pool + 0x28) = slabs; at(pool + 0x2C) = count;
        for (u32 i = 0; i < count; ++i) { const u32 slab = at(slabs + 4 * i) = addressOf(allocate(0x8C4)); std::memset(as<void>(slab), 0, 0x8C4); at(slab + 0x8C0) = r.chance(50) ? 32 : static_cast<u32>(r.below(3)); }
        run(0xB48050, pool);
        for (u32 i = 0; i < at(pool + 0x2C); ++i) for (u32 k = 0; k < 32; ++k) note("room", {at(slabs + 4 * i), at(at(slabs + 4 * i) + 0x44 * k + 0x40)});
        std::memset(as<void>(slabs), 0, 0x40);                            // the game leaves other things behind the last one
    });
}
const Group slabGroup("slabs", [] { makeRenderWorld(true); testSlabs(); });

// ---- vertices
void testVertices() {
    const auto stream = [](Random& r, std::initializer_list<int> types, u32 placeAt) {
        const u32 s = block(r, 0x80), bytes = block(r, 0x200), ranges = block(r, 0x80);
        for (u32 i = 0; i < 0x80; ++i) at(bytes + 4 * i) = r.chance(50) ? at(bytes + 4 * i) : static_cast<u32>(r.next());
        at(s + 8) = bytes; at(s + 12) = 4 * static_cast<u32>(4 + r.below(5));
        at(s + 0x50) = ranges;
        at(s + placeAt) = 4 * static_cast<u32>(r.below(3)); at(s + placeAt + 4) = static_cast<u32>(*(types.begin() + r.below(static_cast<int>(types.size())))); at(s + placeAt + 8) = static_cast<u32>(r.below(4));
        return s;
    };
    const auto plain = [](u32 s) { at(s + 0x50) = 0; for (u32 i = 0; i < 0x80; ++i) at(at(s + 8) + 4 * i) = std::bit_cast<u32>(static_cast<float>(i)); };
    check("readPosition", 0x4768D0, 200, kResult, {}, [=](Run& run, Random& r) { const u32 s = stream(r, {5, 7, 8, 10, 12}, 0x10); if (r.chance(20)) plain(s); run(0x4768D0, s, {make(), r.below(8)}); });
    check("readNormal", 0x70FDB0, 200, kResult, {}, [=](Run& run, Random& r) { const u32 s = stream(r, {4, 5, 7, 8, 10, 12}, 0x1C); if (r.chance(20)) plain(s); run(0x70FDB0, s, {make(), r.below(8)}); });
    check("readPicturePlace", 0x7100A0, 200, kResult, {}, [=](Run& run, Random& r) { const u32 s = stream(r, {6, 9, 11}, 0x28); if (r.chance(20)) plain(s); run(0x7100A0, s, {make(), r.below(8)}); });
    check("readColour", 0x476180, 60, kResult, {}, [](Run& run, Random& r) {
        const u32 s = block(r, 0x80), bytes = block(r, 0x100);
        for (u32 i = 0; i < 0x40; ++i) number(bytes + 4 * i) = r.number(0, 1);
        at(s + 8) = bytes; at(s + 12) = 20; at(s + 0x34) = r.chance(50) ? 4 : 0xFFFFFFFF;
        for (u32 i = 0; i < 4; ++i) at(s + 0x38 + 4 * i) = 4 * i;
        run(0x476180, s, {make(), r.below(8)});
    });
    check("unpackThreeInOne", 0x475F80, 30, 0, {}, [](Run& run, Random& r) { run(0x475F80, 0, {static_cast<u32>(r.next()), make()}); });
}
const Group vertexGroup("vertices", [] { makeRenderWorld(true); testVertices(); });

// ---- debug lines
u32 colour(Random& r) { const u32 c = block(r, 16); for (u32 i = 0; i < 4; ++i) number(c + 4 * i) = r.number(0, 1); return c; }
void testLines() {
    static const u32 table = makeTable({{45, "line", "vvww"}});
    const auto start = [] { global<u32>(::game::exe::var::mission::renderer) = thing(table); at(0xE188A8) = addressOf(keep(16)); };
    start();
    static const u32 game = addressOf(keep(0x2000));
    const auto world = [] { global<u32>(::game::exe::var::mission::renderer) = thing(table); at(0xE188A8) = game; at(game + 0x19FC) = makeNode(); };
    for (u32 f : {0x85F990u, 0x85FB70u, 0x85FB30u, 0x85FFF0u}) check("line", f, 40, 0, {}, [=](Run& run, Random& r) {
        world();
        const u32 a = colour(r), b = colour(r), from = block(r, 12), to = block(r, 12);
        if (r.chance(25)) for (u32 i = 0; i < 12; i += 4) global<float>(to + i) = global<float>(from + i) + 8 * global<float>(at(game + 0x19FC) + 0xF0 + 0x20 + i) + (i == 0 && r.chance(60) ? 0.03f : 0);       // away from the camera: no head
        if (f == 0x85FB70 && r.chance(50)) run(f, from, {number(a), number(a + 4), number(a + 8), number(a + 12), number(b), number(b + 4), number(b + 8), number(b + 12)}, to);                  // the second time it knows its directions
        if (f == 0x85F990 || f == 0x85FB70) run(f, from, {number(a), number(a + 4), number(a + 8), number(a + 12), number(b), number(b + 4), number(b + 8), number(b + 12)}, to);
        else run(f, from, {number(a), number(a + 4), number(a + 8), number(a + 12)}, to);
    });
    slack = 5;
    check("arcInFrame", 0x860140, 30, 0, {}, [=](Run& run, Random& r) { world(); const u32 m = makeNode() + 0xF0; run(0x860140, m, {r.number(1, 9), r.number(-3, 3), r.number(-6, 6), 2 + r.below(20)}, colour(r)); });
    check("arcBetween", 0x860340, 30, 0, {}, [=](Run& run, Random& r) { world(); const u32 m = block(r, 12), a = block(r, 12), b = block(r, 12); run(0x860340, m, {b, r.number(-3, 3), r.number(0, 6), colour(r), 2 + r.below(20)}, a); });
    check("circle", 0x860710, 10, 0, {}, [=](Run& run, Random& r) { world(); const u32 m = block(r, 12); run(0x860710, m, {r.number(1, 9)}, colour(r)); });
    check("arcAroundAxis", 0x860AD0, 20, 0, {}, [=](Run& run, Random& r) { world(); const u32 m = block(r, 12), a = block(r, 12); run(0x860AD0, m, {r.number(1, 9), r.number(-3, 3), r.number(-6, 6), colour(r), 2 + r.below(20)}, a); });
    check("circleAroundAxis", 0x860BB0, 20, 0, {}, [=](Run& run, Random& r) { world(); const u32 m = block(r, 12), a = block(r, 12); run(0x860BB0, m, {r.number(1, 9), colour(r), 2 + r.below(20)}, a); });
}
const Group lineGroup("lines", [] { makeRenderWorld(); testLines(); });

// ---- buffers
void testBuffers() {
    static const u32 rendererTable = makeTable({{17, "forgetLayout", "Tw"}});
    static const u32 cardTable = makeTable({{2, "release", "w"}, {11, "lock", "wwwxw", [](Call& c) { *c.at<u32>(4) = 0x1234; }}, {12, "unlock", "w"}});
    const auto world = [] { global<u32>(::game::exe::var::mission::renderer) = thing(rendererTable); };
    replaceCalls({{0xB3E730, "", ""}, {0xB60790, "makeLayout", "Tw"}});
    const auto declaration = [](Random& r) {
        const u32 d = thing(kinds.counted, 2);
        for (int i = r.below(5); i > 0; --i) { struct Part { u32 words[5]; }; Part p; for (u32& w : p.words) w = static_cast<u32>(r.below(8)); global<Array<Part>>(d + 0xC).append(p); global<Array<Part>>(d + 0x18 + 12 * static_cast<u32>(r.below(15))).append(p); }
        at(d + 8) = 24;
        return d;
    };
    const auto forget = [](u32 d, bool isDestroyed) { if (isDestroyed) for (u32 i = 0xC; i < 0xCC; ++i) global<u8>(d + i) = 0; for (u32 i = 0; i < 16; ++i) { Record rec{"parts", {i, at(d + 0x10 + 12 * i)}, {}}; addWords(rec, at(d + 0xC + 12 * i), 5 * static_cast<int>(at(d + 0x10 + 12 * i))); records.push_back(rec); at(d + 0xC + 12 * i) = at(d + 0x14 + 12 * i) = 0; } };
    check("resizeParts", 0xB480F0, 30, 0, {}, [=](Run& run, Random& r) { const u32 d = declaration(r); run(0xB480F0, d + 0xC, {r.below(9)}); forget(d, false); });
    check("clearDeclaration", 0xB488E0, 10, 0, {}, [=](Run& run, Random& r) { const u32 d = declaration(r); run(0xB488E0, d); forget(d, false); });
    check("constructDeclaration", 0xB48AF0, 4, kResult, {}, [](Run& run, Random&) { run(0xB48AF0, make(0x100)); });
    check("destructDeclaration", 0xB48B70, 10, 0, {}, [=](Run& run, Random& r) { const u32 d = declaration(r); run(0xB48B70, d); forget(d, true); });
    check("addPart", 0xB48330, 60, 0, {}, [=](Run& run, Random& r) { const u32 d = declaration(r); run(0xB48330, d, {r.below(8), r.below(15), r.chance(50) ? -1 : 4 * r.below(5)}); forget(d, false); });
    const auto layout = [](Random& r) { const u32 l = thing(kinds.counted); const u32 count = static_cast<u32>(r.below(4)); at(l + 0x38) = count; if (r.chance(40)) at(l + 8 + 12 * count) = thing(kinds.counted, 1 + r.below(2)); for (u32 i = 0; i < count; ++i) at(l + 8 + 12 * i) = thing(kinds.counted, 1 + r.below(2)); at(l + 0x40) = r.chance(60) ? thing(cardTable) : 0; return l; };
    check("constructLayout", 0xB48C00, 4, 0, {}, [](Run& run, Random&) { run(0xB48C00, make(0x48)); });
    check("addDeclaration", 0xB48A00, 100, 0, {}, [=](Run& run, Random& r) { const u32 l = layout(r); const u32 old = at(l + 8 + 12 * at(l + 0x38)); run(0xB48A00, l, {old && r.chance(30) ? old : thing(kinds.counted, r.below(2))}); });
    check("destructLayout", 0xB48960, 20, 0, {}, [=](Run& run, Random& r) { world(); const u32 l = layout(r); run(0xB48960, l); for (u32 i = 0; i < 4; ++i) at(l + 8 + 12 * i) = 0; });
    check("constructMadeLayout", 0xB60CB0, 4, kResult, {}, [](Run& run, Random&) { run(0xB60CB0, make(0x48), {make()}); });
    check("destructMadeLayout", 0xB60700, 20, 0, {}, [=](Run& run, Random& r) { world(); const u32 l = layout(r); run(0xB60700, l); for (u32 i = 0; i < 4; ++i) at(l + 8 + 12 * i) = 0; });
    for (u32 f : {0xB4BB60u, 0xB4BBB0u}) check("construct buffer", f, 4, kResult, {}, [f](Run& run, Random&) { run(f, make(0x30)); });
    for (u32 f : {0xB4B530u, 0xB4B900u, 0xB4BAB0u}) check("destruct buffer", f, 10, 0, {}, [f](Run& run, Random& r) { const u32 b = thing(kinds.counted); global<Array<u32>>(b + 8).append(3); at(b + 0x28) = r.chance(60) ? thing(cardTable) : 0; run(f, b); at(b + 8) = at(b + 16) = 0; });
    check("lockBuffer", 0xB4B850, 60, kResult, {}, [](Run& run, Random& r) { const u32 b = thing(kinds.counted); at(b + 0x14) = r.chance(50) ? 0x1001 : 1; at(b + 0x18) = 0x1000; at(b + 0x1C) = static_cast<u32>(r.below(2) * 64); at(b + 0x28) = r.chance(80) ? thing(cardTable) : 0; run(0xB4B850, b, {48, at(b + 0x14) == 1 ? 16 : 0, 1, make(), r.below(2)}); });
    check("unlockBuffer", 0xB4B820, 10, 0, {}, [](Run& run, Random& r) { const u32 b = thing(kinds.counted); at(b + 0x20) = 1; at(b + 0x28) = r.chance(80) ? thing(cardTable) : 0; run(0xB4B820, b); });
}
const Group bufferGroup("buffers", [] { makeRenderWorld(true); testBuffers(); });

// ---- binding targets, order
void testCard() {
    static const u32 cardTable = makeTable({{107, "setPixelShader", "ww"}, {37, "setRenderTarget", "www"}, {39, "setDepth", "ww"}, {43, "clear", "wwwwwfw"}});
    replaceCalls({{0xB33AD0, "enter", "T", [](Call& c) { c.leave(1); }}, {0xB33B00, "leave", "Tb"}, {0xB1CD90, "", "", [](Call& c) { static const u32 lock = addressOf(keep(0x40)); at(lock + 4) = lock + 8; c.leave(lock); }}});
    const auto renderer = [](Random& r) { global<u8>(0x108D6DC) = static_cast<u8>(r.below(2)); const u32 x = block(r, 0x1E00); at(x + 0x1A10) = thing(cardTable); at(x + 0x197C) = block(r, 0x40); for (u32 counter = 0x1B90; counter < 0x1BF0; counter += 4) at(x + counter) = 5; return x; };
    check("bindPixelShader", 0xB21C20, 60, 0, {}, [=](Run& run, Random& r) { const u32 x = renderer(r), a = block(r, 0x20), b = block(r, 0x20); at(a + 8) = 5; at(b + 8) = r.chance(50) ? 5 : 6; at(x + 0x176C) = r.chance(70) ? a : 0; run(0xB21C20, x, {r.chance(70) ? b : 0}); });
    check("bindColour", 0xB23D80, 30, 0, {}, [=](Run& run, Random& r) { const u32 x = renderer(r); run(0xB23D80, x, {r.below(2), r.chance(60) ? block(r, 0x40) : 0}); });
    check("bindDepth", 0xB21690, 30, 0, {}, [=](Run& run, Random& r) { const u32 x = renderer(r); run(0xB21690, x, {r.chance(60) ? block(r, 0x40) : 0}); });
    check("clear", 0xB21430, 30, 0, {}, [=](Run& run, Random& r) { const u32 x = renderer(r); run(0xB21430, x, {0, 0, r.below(4), block(r, 4), 1.0f, 3}); });
    struct Entry { u32 a[2]; float b[3], distance; u32 c[2], low, high; };
    for (int byDistance = 0; byDistance < 2; ++byDistance) check("sortEntries", 0xB1DCE0, 60, 0, {}, [=](Run& run, Random& r) {      // all different: the order of equal ones is ours
        const u32 count = static_cast<u32>(r.below(90)), list = block(r, 0x200);
        for (u32 i = 0; i < count; ++i) {
            auto* e = make<Entry>();
            Section* s = makeSection();
            const u32 effect = block(r, 0x100);
            at(effect + 0xB0) = static_cast<u32>(r.below(3));
            s->material->effect.address = effect;
            e->a[1] = addressOf(s); e->distance = static_cast<float>((i * 37) % 97); e->high = static_cast<u32>(r.below(3)); e->low = (i * 37) % 97;
            at(list + 4 * i) = addressOf(e);
        }
        run(0xB1DCE0, list, {count, byDistance ? 0xB51AB0 : 0xB51B00}, list + 4 * count);
    });
    check("keepBatch", 0xB555E0, 10, kHeapToo, {}, [](Run& run, Random& r) { const u32 list = addressOf(make()); if (r.chance(50)) { at(list) = block(r, 0x40); at(list + 4) = at(list + 8) = 4; } run(0xB555E0, list, {make()}); });
}
const Group cardGroup("card", [] { makeRenderWorld(true); testCard(); });

// ---- lights in scenes, sections
void testScenes() {
    replaceCalls({{0xB83700, "insert", "Txi"}, {0xB83E50, "erase", "Ti"}, {0xB6F440, "endNode", "T"}, {::game::exe::fn::effects::endNode, "releaseNode", "T"}});
    static const u32 childTable = makeTable({{20, "enter", "Tww"}, {21, "leave", "Tww"}});
    const auto light = [](Random& r, u32 scene) {
        const u32 l = thing(kinds.node);
        auto& scenes = global<Array<u32>>(l + 0x178);
        for (int i = r.below(3); i > 0; --i) scenes.append(thing(kinds.counted, 1 + r.below(2)));
        if (scene && r.chance(50)) scenes.append(scene);
        if (r.chance(60)) { const u32 a = thing(childTable), b = thing(childTable); at(l + 0x34) = a; as<Node>(a)->next.address = b; }
        at(l + 0x174) = r.chance(50) ? thing(kinds.counted, 1 + r.below(2)) : 0;
        return l;
    };
    const auto forget = [](u32 l) { auto& scenes = global<Array<u32>>(l + 0x178); Record rec{"scenes", {static_cast<u32>(scenes.count)}, {}}; for (u32 s : scenes) rec.words.push_back(s); records.push_back(rec); at(l + 0x178) = at(l + 0x180) = 0; };
    check("destructLight", 0xB7C5B0, 30, 0, {}, [=](Run& run, Random& r) { const u32 l = light(r, 0); run(0xB7C5B0, l); forget(l); });
    for (u32 f : {0xB7C020u, 0xB7BD60u}) check(f == 0xB7C020 ? "enterScene" : "leaveScene", f, 60, 0, {}, [=](Run& run, Random& r) { const u32 scene = thing(kinds.counted, 3), l = light(r, scene); run(f, l, {scene, r.below(2)}); forget(l); });
    check("clearShadowNodes", 0xAE1C20, 20, 0, {}, [](Run& run, Random& r) { const u32 g = thing(kinds.counted); for (int i = r.below(5); i > 0; --i) global<Array<u32>>(g + 0x44).append(r.chance(70) ? makeNode() : 0); run(0xAE1C20, g); Record rec{"nodes", {}, {}}; addWords(rec, at(g + 0x44), 3); records.push_back(rec); at(g + 0x44) = at(g + 0x4C) = 0; });
    const auto section = [](Random& r) { Section* s = makeSection(); s->streamCount = static_cast<u32>(r.below(3)); for (u32 place : {0x38u, 0x5Cu}) at(addressOf(s) + place) = r.chance(50) ? thing(kinds.counted, 1 + r.below(2)) : 0; s->layout->users = 1 + r.below(2); s->material->users = 1 + r.below(2); for (int i = 0; i < 2; ++i) { if (r.chance(30)) s->streams[i].address = 0; else s->streams[i]->users = 1 + r.below(2); } if (r.chance(30)) s->layout.address = 0; if (r.chance(30)) s->material.address = 0; return s; };
    check("emptySection", 0xB86390, 100, 0, {}, [=](Run& run, Random& r) { run(0xB86390, section(r)); });
    check("destructSection", 0xB86420, 100, 0, {}, [=](Run& run, Random& r) { run(0xB86420, section(r)); });
    static const u32 streamTable = makeTable({{0, "deleteStream", "T"}, {9, "declarationOf", "T", [](Call& c) { c.leave(c.self() + 0x100); }}});
    static const u32 rendererTable = makeTable({{16, "layoutOf", "i", [](Call& c) { note("count of streams", {at(c.word(1) + 16)}); c.leave(0x4444); }}});
    check("rebuildLayout", 0xB865A0, 100, 0, {}, [=](Run& run, Random& r) { global<u32>(::game::exe::var::mission::renderer) = thing(rendererTable); Section* s = section(r); for (auto& stream : s->streams) if (stream) at(stream.address) = streamTable; const u32 g = thing(kinds.counted); at(g + 0x64) = thing(streamTable, 2); run(0xB865A0, s, {g}); });
}
const Group sceneGroup("scenes", [] { makeRenderWorld(true); testScenes(); });
}  // namespace

namespace {
// ---- passes of materials, shaders, queries
void testPasses() {
    static const u32 cardTable = makeTable({{91, "makeVertexShader", "www", [](Call& c) { *c.at<u32>(3) = 0x9191; }}, {106, "makePixelShader", "www", [](Call& c) { *c.at<u32>(3) = 0x9292; }}, {118, "makeQuery", "www", [](Call& c) { *c.at<u32>(3) = 0x9393; }}});
    static const u32 madeTable = makeTable({{1, "", "w"}, {2, "", "w"}, {4, "getFunction", "wxx", [](Call& c) { if (c.word(2)) std::memset(c.at<u8>(2), 7, *c.at<u32>(3)); else *c.at<u32>(3) = 24; }}});
    static const u32 queryTable = makeTable({{2, "release", "w"}, {6, "issue", "ww", [](Call& c) { c.leave(at(c.word(1) + 8)); }}, {7, "getData", "wwww", [](Call& c) { c.leave(at(c.word(1) + 8)); }}});
    static const u32 rendererTable = makeTable({{10, "forgetQuery", "Tw"}, {25, "loadTexture", "sw", [](Call& c) { c.leave(thing(kinds.counted)); }}, {65, "", "", [](Call& c) { c.leave(c.self() + 0x100); }}});
    const auto world = [](Random& r) { const u32 x = addressOf(make(0x1E00)); at(x) = rendererTable; at(x + 0x1A10) = thing(cardTable); global<u8>(x + 0x13D) = static_cast<u8>(r.below(2)); global<u32>(::game::exe::var::mission::renderer) = x; };
    replaceCalls({{0xB3E730, "", ""}, {0xB268C0, "forgetPixelShader", "Tw"}, {0xB268A0, "forgetVertexShader", "Tw"}, {0xB26500, "shareStates", "Tw", [](Call& c) { c.leave(c.word(1)); }}, {0xB265C0, "shareThirds", "Tw", [](Call& c) { c.leave(c.word(1)); }}, {0xB26680, "shareSamplers", "Tw", [](Call& c) { c.leave(c.word(1)); }}});
    struct Pair { u32 a, b; };
    struct Three { u32 a, b, c; };
    const auto sayArray = [](u32 list, int words) { Record rec{"array", {at(list + 4)}, {}}; addWords(rec, at(list), words * static_cast<int>(at(list + 4))); records.push_back(rec); at(list) = at(list + 8) = 0; };
    const auto pairs = [](Random& r, u32 list, int most) { for (int i = r.below(most); i > 0; --i) global<Array<Pair>>(list).append({static_cast<u32>(r.below(8)), static_cast<u32>(r.below(3))}); return list; };
    const auto threes = [](Random& r, u32 list, int most) { for (int i = r.below(most); i > 0; --i) global<Array<Three>>(list).append({static_cast<u32>(r.below(4)), static_cast<u32>(r.below(4)), static_cast<u32>(r.below(3))}); return list; };
    for (u32 f : {0xB41BD0u, 0xB41F40u}) check("destroy pairs", f, 20, 0, {}, [=](Run& run, Random& r) { const u32 a = pairs(r, addressOf(make()), 9); run(f, a); sayArray(a, 2); });
    check("destroy threes", 0xB41CA0, 20, 0, {}, [=](Run& run, Random& r) { const u32 a = threes(r, addressOf(make()), 9); run(0xB41CA0, a); sayArray(a, 3); });
    for (u32 f : {0xB41C10u, 0xB41E80u}) check("copy pairs", f, 20, 0, {}, [=](Run& run, Random& r) { const u32 a = pairs(r, addressOf(make()), 9), b = pairs(r, addressOf(make()), 12); run(f, a, {b}); sayArray(a, 2); sayArray(b, 2); });
    check("copy threes", 0xB41CE0, 20, 0, {}, [=](Run& run, Random& r) { const u32 a = threes(r, addressOf(make()), 9), b = threes(r, addressOf(make()), 12); run(0xB41CE0, a, {b}); sayArray(a, 3); sayArray(b, 3); });
    check("reservePairs", 0xB40CF0, 20, 0, {}, [=](Run& run, Random& r) { const u32 a = pairs(r, addressOf(make()), 9); run(0xB40CF0, a, {r.below(30)}); if (at(a + 8) < 10) note("too small", {1}); sayArray(a, 2); });
    check("addOnce", 0xB567B0, 60, 0, {}, [=](Run& run, Random& r) { const u32 a = pairs(r, addressOf(make()), 14); run(0xB567B0, a, {r.below(16), 5}); sayArray(a, 2); });
    const auto states = [=](Random& r, bool isPairs, int most) { const u32 s = thing(kinds.counted); if (isPairs) pairs(r, s + 8, most); else threes(r, s + 8, most); return s; };
    for (u32 f : {0xB420C0u, 0xB42140u, 0xB421C0u}) check("destruct states", f, 30, 0, {}, [=](Run& run, Random& r) { const u32 s = states(r, f == 0xB420C0, 9); run(f, s); sayArray(s + 8, f == 0xB420C0 ? 2 : 3); });
    for (u32 f : {0xB5EA10u, 0xB5EAA0u, 0xB5EB40u}) check("hasSameStates", f, 100, kAnswer, {}, [=](Run& run, Random& r) {
        const bool isPairs = f == 0xB5EA10;
        const u32 a = states(r, isPairs, 6), b = thing(kinds.counted);
        const u32 count = at(a + 12), size = isPairs ? 2 : 3;
        if (isPairs) for (u32 i = count; i-- > 0;) global<Array<Pair>>(b + 8).append(global<Array<Pair>>(a + 8)[static_cast<s32>(i)]); else for (u32 i = count; i-- > 0;) global<Array<Three>>(b + 8).append(global<Array<Three>>(a + 8)[static_cast<s32>(i)]);
        if (count && r.chance(50)) ++at(at(b + 8) + 4 * static_cast<u32>(r.below(static_cast<int>(count * size))));
        if (r.chance(10)) ++at(b + 12);
        run(f, a, {b});
        for (u32 x : {a, b}) at(x + 8) = at(x + 16) = 0;
    });
    const auto pass = [=](Random& r) {
        const u32 p = thing(kinds.counted);
        at(p + 0x18) = states(r, true, 12); at(p + 0x1C) = states(r, false, 5); at(p + 0x20) = states(r, false, 12);
        for (u32 place : {0x54u, 0x58u, 0x70u, 0x74u, 0x84u}) at(p + place) = r.chance(60) ? thing(kinds.counted, 1 + r.below(2)) : 0;
        pairs(r, p + 0x24, 4);
        return p;
    };
    const auto sayPass = [=](u32 p) { for (u32 place : {0x18u, 0x1Cu, 0x20u}) if (const u32 s = at(p + place)) { note("of", {place, at(s), at(s + 4)}); sayArray(s + 8, place == 0x18 ? 2 : 3); if (s >= 0x0D000000 && s < 0x0E000000) at(p + place) = 0; } for (u32 list : {0x24u, 0x30u}) sayArray(p + list, 2); for (u32 list : {0x3Cu, 0x48u}) sayArray(p + list, 3); };
    check("setState", 0xB5EC40, 60, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); run(0xB5EC40, p, {r.below(12), 77}); sayPass(p); });
    check("setSamplerState", 0xB5ED60, 60, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); run(0xB5ED60, p, {r.below(4), r.below(5), 77}); sayPass(p); });
    check("removeState", 0xB5EE00, 60, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); run(0xB5EE00, p, {r.below(9)}); sayPass(p); });
    check("removeSampler", 0xB5EFF0, 60, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); run(0xB5EFF0, p, {r.below(4)}); sayPass(p); });
    for (u32 f : {0xB5F160u, 0xB5F6A0u}) check("removeUnused", f, 100, 0, {}, [=](Run& run, Random& r) {
        world(r);
        const u32 p = pass(r);
        auto& list = global<Array<Pair>>(at(p + 0x18) + 8);
        list.count = 0;
        for (u32 state : {7, 14, 15, 19, 20, 22, 23, 24, 25, 27, 28, 35, 52, 53, 54, 55, 56, 57, 58, 59, 128, 129, 130, 131, 137, 139, 140, 141, 142, 143, 145, 146, 147, 148, 154, 171, 181, 206, 207, 208, 209}) if (r.chance(80)) list.append({state, static_cast<u32>(r.below(2))});
        run(f, p);
        sayPass(p);
    });
    for (u32 f : {0xB5F0C0u, 0xB5F080u}) check("set shader", f, 20, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); run(f, p, {r.chance(70) ? thing(kinds.counted) : 0u}); sayPass(p); });
    check("addTexture", 0xB5F100, 10, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); run(0xB5F100, p, {5, 1}); for (u32 i = 0; i < at(p + 0x28); ++i) at(at(p + 0x24) + 8 * i + 4) &= 0xFF; sayPass(p); });
    const auto text = [](const char* t) { auto* s = make<String>(); s->construct(t); return s; };
    const auto sayBinding = [](u32 b) { Record rec{"binding", {at(b), at(b + 4)}, say(global<String>(b + 8))}; records.push_back(rec); at(b + 8) = at(b + 12) = 0; };
    check("constructBinding", 0xB44690, 20, kResult, {}, [=](Run& run, Random& r) { const u32 b = addressOf(make(16)); run(0xB44690, b, {3, r.chance(70) ? thing(kinds.counted) : 0u, text(r.chance(70) ? "cColour" : "")}); sayBinding(b); });
    check("destructBinding", 0xB42250, 20, 0, {}, [=](Run& run, Random& r) { const u32 b = addressOf(make(16)); at(b + 4) = r.chance(70) ? thing(kinds.counted, 1 + r.below(2)) : 0; global<String>(b + 8).construct("x"); run(0xB42250, b); at(b + 8) = at(b + 12) = 0; });
    check("addBinding", 0xB44CF0, 4, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); at(p + 0x6C) = static_cast<u32>(r.below(4)); const u32 place = p + 0x5C + 4 * at(p + 0x6C); run(0xB44CF0, p, {3, thing(kinds.counted), text("cColour")}); sayBinding(at(place)); at(place) = 0; sayPass(p); });
    for (u32 f : {0xB5F720u, 0xB44B10u}) check("construct pass", f, 10, 0, {}, [=](Run& run, Random& r) { world(r); const u32 p = addressOf(make(0x88)); run(f, p); sayPass(p); });
    for (u32 f : {0xB5F510u, 0xB454E0u}) check("destruct pass", f, 150, 0, {}, [=](Run& run, Random& r) { const u32 p = pass(r); if (f == 0xB454E0 && r.chance(60)) { at(p + 0x6C) = 1; const u32 b = at(p + 0x5C) = addressOf(allocate(16)); std::memset(as<void>(b), 0, 16); at(b + 4) = thing(kinds.counted); } threes(r, p + 0x3C, 4); threes(r, p + 0x48, 4); pairs(r, p + 0x30, 4); for (u32 k : {0x18u, 0x1Cu, 0x20u}) { const u32 s = at(p + k); at(s + 4) = 1 + static_cast<u32>(r.below(2)); if (r.chance(20)) at(p + k) = 0; } run(f, p); sayPass(p); });
    const auto shader = [](Random& r) { const u32 s = thing(kinds.counted); at(s + 8) = r.chance(60) ? thing(madeTable) : 0; if (r.chance(50)) at(s + 12) = addressOf(allocate(24)); return s; };
    check("keepCode", 0xB5E750, 20, kHeapToo, {}, [=](Run& run, Random& r) { const u32 s = shader(r); run(0xB5E750, s); });
    for (u32 f : {0xB5E890u, 0xB5E8E0u}) check("makeAgain", f, 20, 0, {}, [=](Run& run, Random& r) { world(r); const u32 s = shader(r); run(f, s); });
    for (u32 f : {0xB5F410u, 0xB5F490u}) check("destructShader", f, 20, 0, {}, [=](Run& run, Random& r) { world(r); const u32 s = shader(r); run(f, s); });
    const auto query = [](Random& r) { const u32 q = thing(kinds.counted); at(q + 8) = static_cast<u32>(r.below(3)); const u32 made = r.chance(80) ? thing(queryTable) : 0; at(q + 16) = made; if (made) at(made + 8) = r.chance(50) ? 0 : r.chance(50) ? 1 : 0x80004005; return q; };
    check("constructQuery", 0xB5FE90, 4, kResult, {}, [=](Run& run, Random& r) { world(r); run(0xB5FE90, make(0x14)); });
    check("destructQuery", 0xB5FDA0, 10, 0, {}, [=](Run& run, Random& r) { world(r); run(0xB5FDA0, query(r)); });
    check("loseQuery", 0xB5FE20, 10, 0, {}, [=](Run& run, Random& r) { run(0xB5FE20, query(r)); });
    check("makeQuery", 0xB5FE60, 4, 0, {}, [=](Run& run, Random& r) { world(r); run(0xB5FE60, query(r)); });
    for (u32 f : {0xB5FC30u, 0xB5FC60u, 0xB5FCA0u}) check("query", f, 60, kAnswer, {}, [=](Run& run, Random& r) { run(f, query(r)); });
}
const Group passGroup("passes", [] { makeRenderWorld(true); testPasses(); });
}  // namespace
