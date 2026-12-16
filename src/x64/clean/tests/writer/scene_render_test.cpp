// scene_render_test.cpp - own/render/scene_render.cpp and the sorting of lists against the exe. Repeated sorts of one list are not compared: ours sorts once.
#include "render_world.h"
#include "../../own/render/order_check.h"

#if defined(__GNUC__)
namespace x32 { __attribute__((weak)) bool rep_on(const char*, u32) { return false; } }                                        // the test program has no switches
#endif
namespace {
using namespace test;
using namespace test::rec;

u32& at(u32 address) { return global<u32>(address); }
u32 rendererTable, batchTable, partTable, pictureTable, grainTable, commandTable;
void noteSort(u32 batch, u32 list) {                                       // only the first sort of a list: ours does not repeat it
    const Record sort{"sort", {batch, list}, {}};
    if (std::none_of(records.begin(), records.end(), [&](const Record& old) { return old.name == sort.name && old.words == sort.words; })) records.push_back(sort);
}
void makeTables() {
    rendererTable = makeTable({{11, "", "", [](Call& c) { c.leave(at(c.self() + 0x100)); }}, {38, "bindTargets", "Tw"}, {69, "mark", "Tv"}, {75, "", "", [](Call& c) { c.leave(0x7575u); }}, {76, "bindTexture", "Tww"}});
    batchTable = makeTable({{2, "draw", "Tww", [](Call& c) { const u32 camera = c.word(2); records.push_back({"camera", {at(camera + 0x188), at(camera + 0x190), at(camera + 0x194), at(camera + 0x198), at(camera + 0x19C)}, {}}); }}, {3, "", "x", [](Call& c) { noteSort(c.self(), c.word(1)); }}});
    partTable = makeTable({{4, "work", "T"}});
    pictureTable = makeTable({{15, "", "", [](Call& c) { c.leave(1600u); }}, {16, "", "", [](Call& c) { c.leave(900u); }}});
    grainTable = makeTable({{18, "", "", [](Call& c) { c.leave(256u); }}, {19, "", "", [](Call& c) { c.leave(128u); }}});
    commandTable = makeTable({{0, "drawCommand", "T", [](Call& c) { if (at(c.self() + 0x48)) { const u32 queue = at(c.self() + 0x48); at(c.self() + 0x48) = 0; global<Array<u32>>(queue + 0x14).append(at(c.self() + 0x4C)); }
        const u32 queue = at(c.self() + 0x40), view = at(c.self() + 0x28);
        switch (at(c.self() + 0x44)) {                                    // what a command may do to its queue
        case 1: at(queue + 0x30) = 0; break;
        case 2: if (view) --at(view + 4); break;
        case 3: { auto& commands = global<Array<u32>>(queue + 0x14); for (s32 i = 0; i < commands.count; ++i) if (commands[i] == c.self()) commands[i] = 0; break; }
        } }}});
    replaceCalls({{0xB20240, "", "", [](Call& c) { c.leave(at(c.self() + 0x1D90) == 0 && global<u8>(c.self() + 0x1D8A) == 0); }}, {0xB71360, "startCamera", "T"}, {0xB700A0, "showCamera", "T", [](Call& c) { records.push_back({"camera", {at(c.self() + 0x188), at(c.self() + 0x190), at(c.self() + 0x194)}, {}}); }},
        {0xB46A70, "useCamera", "TE"}, {0xB1DDD0, "endCommand", "T"}, {0xB10500, "sharpNode", "Tww"}, {0xB4DCC0, "draw", "Tw"}, {0xB4E2B0, "drawOn", "Tw"}, {0xB1FAB0, "setColour", "Tww"}, {0xB1FB00, "setDepth", "Tw"}, {0xB3CDA0, "copy", "Tw"}, {0xB189F0, "setTexture", "Tww"},
        {0xB70EA0, "", "", [](Call& c) { c.leave(c.self() + 0x440); }}, {0xB70FE0, "", "", [](Call& c) { c.leave(c.self() + 0x44C); }}, {0xB0DB00, "remember", "Tfw"}, {0xB70490, "", "", [](Call& c) { c.leave(c.self() + 0xF0); }}, {0xB6FBF0, "setNear", "Tf"},
        {0xB6FE10, "", "x", [](Call& c) { at(c.self() + 0x188) = c.word(1); }}, {0xB6FE50, "", "x", [](Call& c) { at(c.self() + 0x190) = c.word(1); }}, {0xB632D0, "invert", "E", [](Call& c) { for (u32 i = 0; i < 16; ++i) global<float>(c.c.ecx + 4 * i) = static_cast<float>(i) + 2; c.leave(c.c.ecx); }}, {0xB0EB10, "corners", "ww"}, {0xB3C960, "startCockpit", "Tww"}, {0xB3C6E0, "drawCockpit", "Tww"},
        {0xB50050, "measure", "Tf"}, {0xB548C0, "shine", "Twfffff"}, {0xB1F700, "writesGamma", "Tb"}, {0xB4F1C0, "bend", "Tw"}, {0xB4ED30, "", "x", [](Call& c) { c.at<float>(1)[0] = 3; c.at<float>(1)[1] = 4; c.leave(c.word(1)); }},
        {0xAA1FE0, "", "", [](Call& c) { global<float>(c.self()) = 1.5f; global<float>(c.self() + 4) = 0.75f; c.leave(c.self()); }}, {0xB529A0, "oldFilm", "Twwbff"}, {0xB151E0, "numbers", "T"},
        {0x4C1130, "", "", [](Call& c) { static const u32 table = makeTable({{1, "", "xx", [](Call& c) { noteSort(c.word(2), at(c.word(2) + 8)); }}, {2, "", "x"}}), pool = addressOf(keep(0x10)); at(pool + 4) = table; c.leave(pool); }}, {0xB0FFB0, "", "", [](Call& c) { c.leave(1u); }}});                 // jobs that sort
}
u32 makeRenderer(Random& r) {
    const u32 d = addressOf(make(0x1D94));
    at(d) = rendererTable;
    at(d + 0x100) = r.chance(90); at(d + 0x1D90) = r.chance(5);
    global<u32>(::game::exe::var::mission::renderer) = d;
    global<u8>(0x108D6DC) = r.chance(40);                                 // a second thread runs: then the exe never sorts with jobs
    return d;
}
u32 makeHolder(Random& r) { const u32 h = block(r, 0x20); at(h + 8) = thing(pictureTable); at(h + 0x14) = static_cast<u32>(r.below(2)); return h; }
u32 makeEffect(Random& r) { const u32 e = thing(partTable); at(e + 8) = block(r, 0x10); at(e + 0x14) = block(r, 0x10); at(e + 0x18) = makeHolder(r); return e; }
u32 makeCommand(Random& r) {
    const u32 c = addressOf(make(0x50)), view = thing(kinds.counted, 5), camera = makeNode();
    fillNumbers(as<void>(camera + 0x440), 0x18, r, 1);
    at(c) = commandTable; at(c + 4) = 0x5CE;
    at(c + 0xC) = thing(batchTable); at(c + 0x10) = thing(batchTable);
    for (u32 batch : {at(c + 0xC), at(c + 0x10)}) at(batch + 0x10) = static_cast<u32>(r.below(100));
    global<String>(c + 0x14).construct("MREF");
    at(c + 0x28) = view;
    at(view + 8) = camera; at(view + 0x14) = 0x7A7;
    at(camera + 0xA4) = 0x5CE; at(camera + 0x188) = 5; at(camera + 0x190) = 0x00112233; at(camera + 0x194) = 9; global<float>(camera + 0x1D4) = 2.5f;
    at(camera + 0x198) = r.chance(50) ? 0 : 1 + static_cast<u32>(r.below(4)); at(camera + 0x19C) = 1u << at(camera + 0x198);
    return c;
}
u32 makeService(Random& r, bool hasAll) {
    const u32 s = addressOf(make(0x6A0));
    fillNumbers(as<void>(s), 0x6A0, r, 3);
    global<String>(s + 0x684).construct();
    for (u32 place : {0x18u, 0x1Cu, 0x20u, 0x24u, 0x28u, 0x34u}) { at(s + place) = thing(partTable); }
    const u32 brightness = addressOf(make(0x240));
    at(brightness) = partTable; at(brightness + 0x23C) = makeHolder(r); at(s + 0x20) = brightness;
    const u32 blurred = thing(partTable); at(blurred + 0x20) = makeHolder(r); at(s + 0x2C) = blurred;
    for (u32 place : {0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu}) at(s + place) = makeHolder(r);
    for (u32 place : {0x54u, 0x58u, 0x5Cu, 0x1C0u, 0x1C8u, 0x1CCu, 0x1D4u, 0x668u, 0x66Cu, 0x670u, 0x674u, 0x678u}) at(s + place) = block(r, 0x10);
    for (u32 place : {0x60u, 0x64u}) { at(s + place) = thing(partTable); at(at(s + place) + 0xC) = makeHolder(r); }
    for (u32 place : {0x68u, 0x6Cu, 0x70u, 0x74u, 0x80u, 0x650u, 0x654u, 0x658u, 0x65Cu, 0x664u}) at(s + place) = makeEffect(r);
    at(s + 0x67C) = thing(grainTable);
    const u32 cockpit = addressOf(make(0x10)), model = addressOf(make(0x50));
    at(cockpit + 8) = r.chance(70) ? model : 0; global<u8>(model + 0x44) = r.chance(30);
    at(s + 0xC) = hasAll || r.chance(70) ? cockpit : 0;
    at(s + 0x30) = at(s + 0xC) && r.chance(60) ? makeEffect(r) : 0;       // the exe looks for the cockpit when it bends
    for (u32 flag : {0x21Au, 0x21Bu, 0x21Cu, 0x22Cu, 0x22Du}) global<u8>(s + flag) = r.chance(40);
    at(s + 0x220) = static_cast<u32>(r.below(4)); global<float>(s + 0x224) = r.chance(50) ? 0 : 0.1f;
    at(0xF8D39C) = s;
    return s;
}
void testSceneRender() {
    check("drawCommand", 0xB1D950, 200, 0, {}, [](Run& run, Random& r) { 
        makeRenderer(r);
        makeService(r, true);
        if (r.chance(20)) at(0xF8D39C) = 0;
        const u32 c = makeCommand(r);
        run(0xB1D950, c);
        for (u32 list : {0xCu, 0x10u}) at(at(c + list) + 8) = 0;          // which list it is: only the sorting jobs read it
    });
    check("drawQueue", 0xB1EBE0, 200, 0, {}, [](Run& run, Random& r) {
        makeRenderer(r);
        const u32 q = addressOf(make(0x40));
        at(q + 0x20) = static_cast<u32>(r.below(2)); at(q + 0x30) = r.chance(30) ? thing(kinds.counted, 1 + r.below(2)) : 0;
        for (int i = r.below(4); i > 0; --i) {
            const auto command = [&] { const u32 from = makeCommand(r), to = addressOf(allocate(0x50)); std::memcpy(as<void>(to), as<void>(from), 0x50); return to; };
            const u32 c = command();
            if (r.chance(20)) { at(c + 0x48) = q; at(c + 0x4C) = command(); }
            if (i == 1 && r.chance(40)) at(q + 0x30) = at(c + 0x28);      // the view of one command is there before it starts
            at(c + 0x40) = q; at(c + 0x44) = r.chance(50) ? static_cast<u32>(r.below(4)) : 0;
            if (at(c + 0x44) == 2 && at(c + 0x28)) at(at(c + 0x28) + 4) = 1;
            if (r.chance(10)) at(c + 0x28) = 0;
            global<Array<u32>>(q + 0x14).append(c);
        }
        run(0xB1EBE0, q);
        note("left", {at(q + 0x18)});
        at(q + 0x14) = at(q + 0x1C) = 0;
    });
    slack = 4;
    check("drawPicture", 0xB156C0, 200, 0, {}, [](Run& run, Random& r) { makeRenderer(r); const u32 s = makeService(r, false); at(0x1090AB0) = block(r, 0x10); 
        if (r.chance(10)) at(0xF8D39C) = 0;                               // no service: the steps have no name
        const u32 c = makeCommand(r);
        run(0xB156C0, s, {c});
        for (u32 list : {0xCu, 0x10u}) at(at(c + list) + 8) = 0;
        global<String>(s + 0x684).construct();
    });
}
const Group sceneRenderGroup("scenerender", [] { makeRenderWorld(); makeTables(); testSceneRender(); });

// ---- the exe's ways to put a list in order, against one look at each entry
struct Entry { u32 a[2]; float b[3], distance; u32 c[2], low, high; };
u32 makeEntry(Random& r, float distance, u32 effects, u32 groups) {
    auto* e = make<Entry>();
    Section* s = makeSection();
    const u32 effect = block(r, 0x100);
    at(effect + 0xB0) = effects;
    global<u8>(effect + 0xC0) = static_cast<u8>(groups);
    s->material->effect.address = effect;
    e->a[1] = addressOf(s);
    e->distance = distance;
    return addressOf(e);
}
u32 makeList(Random& r, u32 count, const std::function<u32(u32)>& entry) {
    const u32 b = thing(kinds.counted), list = block(r, 4 * count + 4);
    at(b + 0xC) = list; at(b + 0x10) = at(b + 0x14) = count;
    for (u32 i = 0; i < count; ++i) at(list + 4 * i) = entry(i);
    return b;
}
void forgetList(u32 b) { at(b + 0xC) = at(b + 0x14) = 0; }
void testSorting() {
    constexpr u32 kMostByInsertion = 32;                                  // up to here the exe's sort keeps equal entries as they came, above it mixes them
    replaceCalls({{0x4C11F0, "", "", [](Call& c) { c.leave(0x4C11u); }}, {0xB1CB30, "", "xxx", [](Call& c) { *c.at<u8>(2) = 1; *c.at<u32>(3) = 0; c.c.esp += 0; }}});
    for (u32 kind : {0u, 1u}) {
        check("sortBatch", 0xB51DF0, 60, 0, {}, [kind](Run& run, Random& r) {                                                 // all different: only then the exe's order is fixed
            const u32 b = makeList(r, static_cast<u32>(r.below(90)), [&](u32 i) { return makeEntry(r, 2 * static_cast<float>(static_cast<int>(i * 37 % 97) - (kind ? 48 : 0)), r.below(3), r.below(3)); });
            run(0xB51DF0, b, {kind});
            forgetList(b);
        });
        check("sortBatch, equal ones, short", 0xB51DF0, 200, 0, {}, [kind](Run& run, Random& r) {
            const u32 b = makeList(r, static_cast<u32>(r.below(kMostByInsertion + 1)), [&](u32) { return makeEntry(r, static_cast<float>(r.below(4)), r.below(2), r.below(2)); });
            run(0xB51DF0, b, {kind});
            forgetList(b);
        });
        check("sortBatch, equal ones, long", 0xB51DF0, 40, 0, {}, [kind](Run& run, Random& r) {                                    // ours alone: equal ones as they came, every time
            const u32 count = 40 + static_cast<u32>(r.below(300));
            std::vector<u32> came;
            const u32 b = makeList(r, count, [&](u32) { const u32 e = makeEntry(r, static_cast<float>(r.below(6)), 1, 0); came.push_back(e); as<Section>(at(e + 4))->material->textureCount = 0; return e; });
            const auto forgetOrder = [&] { std::memset(as<void>(at(b + 0xC)), 0, 4 * count); for (u32 e : came) at(e + 0x20) = at(e + 0x24) = 0; forgetList(b); };
            if (!run.own) { forgetOrder(); note("first other", {count}); return; }
            run(0xB51DF0, b, {kind}, 0, false);
            const auto distance = [](u32 e) { return as<Entry>(e)->distance; };
            std::stable_sort(came.begin(), came.end(), [&](u32 x, u32 y) { return kind == 0 ? distance(x) < distance(y) : distance(x) > distance(y); });
            u32 i = 0;
            while (i < count && at(at(b + 0xC) + 4 * i) == came[i]) ++i;
            forgetOrder();
            note("first other", {i});
        });
    }
    check("order check", 0xB51DF0, 2, 0, {}, [](Run& run, Random& r) {                // the counter itself: no function of the exe, so what must come out stands here
        if (!run.own) { note("counts", {1, 4, 1, 0, 2, 1, 1, 1}); return; }
        const u32 b = makeList(r, 4, [&](u32 i) { const float far[] = {9, 5, 5, 1}; return makeEntry(r, far[i], 0, 0); });
        const auto& batch = *as<render::Batch>(b);
        auto* check = new render::OrderCheck("test");
        check->beforeSort(batch, render::kClear);
        check->afterSort(batch, render::kClear);
        const u32 list = at(b + 0xC);
        as<Entry>(at(list + 12))->distance = 7;                           // a key changes: out of order too
        check->beforeLaterPass(batch, render::kClear);
        as<Entry>(at(list + 12))->distance = 1;
        std::swap(at(list + 4), at(list + 8));                            // another order
        check->beforeLaterPass(batch, render::kClear);
        const auto& c = check->counts(render::kClear);
        forgetList(b);
        note("counts", {u32(c.lists), u32(c.entries), u32(c.equalPairs), u32(c.wrongPlaces), u32(c.passes), u32(c.changedKeys), u32(c.changedLists), u32(c.outOfOrder)});
    });
}
const Group sortingGroup("sorting", [] { makeRenderWorld(true); testSorting(); });
}  // namespace
