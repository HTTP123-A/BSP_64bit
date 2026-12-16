// streams_test.cpp - own/render/streams.cpp against the exe: streams of vertices and indexes, their buffers, layouts, copies.
#include "render_world.h"
#include "../../own/render/streams.h"

namespace {
using namespace test;
using namespace test::rec;
using render::CardIndexes, render::CardVertices, render::Declaration, render::Layout, render::Part;

u32& at(u32 address) { return global<u32>(address); }
struct Wish { bool noModel, isMaterialLast, hasNoMaterial, isSectionLast, arePartsLast, isStreamLast, isMemoryUnknown; } wish;     // what the next case wants from the stand-ins
u32 cardTable, madeTable, bufferTable, deviceTable, streamTable, indexTable;
void makesBuffer(Call& c, int place) { if (!wish.isMemoryUnknown) note("memory", {c.word(5)}); const u32 left = at(c.word(1) + 8); *c.at<u32>(place) = left ? 0 : thing(madeTable); if (left) --at(c.word(1) + 8); c.leave(left ? at(c.word(1) + 12) : 0u); }
void makeTables() {
    cardTable = makeTable({{26, "makeVertices", "wwwwxxw", [](Call& c) { makesBuffer(c, 6); }}, {27, "makeIndexes", "wwwwxxw", [](Call& c) { makesBuffer(c, 6); }}, {86, "makeLayout", "wxx", [](Call& c) {
        Record rec{"parts", {}, {}};
        const u32* part = c.at<u32>(2);
        do { rec.words.push_back(part[0]); rec.words.push_back(part[1]); part += 2; } while ((part[-2] & 0xFFFF) != 0xFF);
        records.push_back(rec);
        *c.at<u32>(3) = 0x8686;
    }}, {1, "", "w"}, {2, "", "w"}});
    madeTable = makeTable({{1, "", "w", [](Call& c) { ++at(c.word(1) + 4); }}, {2, "", "w", [](Call& c) { --at(c.word(1) + 4); }}});
    bufferTable = makeTable({{0, "die", "T"}, {2, "lock", "Twwwxb", [](Call& c) { c.leave(at(c.self() + 0x2C)); }}, {3, "unlock", "T"}, {5, "take", "Tiww"}, {6, "", "", [](Call& c) { c.leave(64u); }}, {7, "", "", [](Call& c) { c.leave(at(c.self() + 0x28)); }}});
    deviceTable = makeTable({{14, "parts", "Ts", [](Call& c) { c.leave(thing(kinds.counted, wish.arePartsLast ? 1 : 2)); }}, {23, "vertexStream", "Twwi", [](Call& c) { const u32 s = thing(streamTable, wish.isStreamLast ? 1 : 2); at(s + 8) = addressOf(make(0x200)); c.leave(s); }}, {24, "indexStream", "Twww", [](Call& c) { const u32 s = thing(indexTable, 2); at(s + 8) = addressOf(make(0x200)); c.leave(s); }}});
    const Act lock = [](Call& c) { c.leave(at(c.self() + 8)); };
    const Act usage = [](Call& c) { c.leave(at(c.self() + 12)); }, format = [](Call& c) { c.leave(at(c.self() + 16)); };
    streamTable = makeTable({{0, "die", "T"}, {4, "lock", "Twww", lock}, {5, "unlock", "T"}, {7, "", "", usage}, {8, "", "", usage}, {9, "", "", format}});
    indexTable = makeTable({{0, "die", "T"}, {3, "lock", "Twww", lock}, {4, "unlock", "T"}, {6, "", "", usage}, {7, "", "", usage}, {8, "", "", format}});
    const Act take = [](Call& c) { c.leave(c.c.ecx == 0x184 && wish.noModel ? 0 : addressOf(make(0x200))); };
    const Act built = [](Call& c) { at(c.self()) = kinds.counted; at(c.self() + 4) = 1; c.leave(c.self()); };
    replaceCalls({{0xB3E730, "", ""}, {0xB33AD0, "enter", "T", [](Call& c) { c.leave(1u); }}, {0xB33B00, "leave", "Tb"}, {0xB29670, "recreate", "T", [](Call&) {}}, {0xB23270, "lose", "T"}, {0xB23180, "lose", "T"},
        {0xB4B1E0, "addUser", "Ti"}, {0xB4B3F0, "removeUser", "Ti"}, {0xB28A40, "remember", "Ti"}, {0xB268E0, "forget", "Ti"}, {0xB48A00, "addDeclaration", "Ti"},
        {0xB74EB0, "", "", take}, {0xB73B60, "", "", take}, {0xB75030, "constructModel", "Ts", built}, {0xB73D70, "constructGeometry", "T", built}, {0xB75170, "giveGeometry", "Twwww"}, {0xB73BB0, "setStream", "Tww"}, {0xB73B70, "setIndexes", "Tw"},
        {0x535320, "material", "T", [](Call& c) { c.leave(wish.hasNoMaterial ? 0 : thing(kinds.counted, wish.isMaterialLast ? 1 : 2)); }}, {0x533FA0, "section", "", [](Call& c) { c.leave(thing(kinds.counted, wish.isSectionLast ? 1 : 2)); }}, {0xB865A0, "rebuild", "Tw"}, {0xB864C0, "setMaterial", "Tw"}, {0xB73C60, "addSection", "Tw"}});
}
u32 makeDevice(Random& r) {
    wish = {};
    const u32 d = addressOf(make(0x1D94));
    at(d) = deviceTable;
    at(d + 0x1A10) = thing(cardTable);
    constexpr u32 kErrors[] = {0x80004005, 0x80004005, 0x8876017C, 0x8007000E, 0};
    at(at(d + 0x1A10) + 8) = r.chance(40) ? 1 + static_cast<u32>(r.below(2)) : 0;                                           // how often it refuses, and why
    at(at(d + 0x1A10) + 12) = kErrors[r.below(5)];
    at(d + 0x1974) = thing(bufferTable, 3);
    global<u8>(0x108D6DC) = static_cast<u8>(r.below(2));
    global<u32>(::game::exe::var::mission::renderer) = d;
    at(0x108FEE0) = 70;
    return d;
}
Declaration* makeDeclaration(Random& r) {
    auto* d = make<Declaration>(sizeof(Declaration));
    d->table = kinds.counted; d->users = 2; d->stride = 16;
    for (int i = r.below(6); i > 0; --i) { Part p; p.offset = 4 * r.below(6); p.type = r.below(17); p.method = r.below(3); p.meaning = r.chance(50) ? 5 * r.below(3) : 3; d->parts.append(p); d->byMeaning[p.meaning].append(p); }
    return d;
}
u32 makeBuffer(Random& r) { const u32 b = thing(bufferTable, 1 + r.below(2)); at(b + 0x28) = r.chance(50) ? thing(madeTable) : 0; at(b + 0x2C) = block(r, 0x100); return b; }
template <class T> T* makeStream(Random& r) {
    auto* s = make<T>(sizeof(T));
    s->table = kinds.counted; s->users = 1;
    s->usage = r.chance(40) ? 0x1001 : static_cast<u32>(r.below(4)) | 0x100u * static_cast<u32>(r.below(6));
    s->count = 4;
    s->buffer.address = r.chance(85) ? makeBuffer(r) : 0;
    s->kept.address = addressOf(allocate(64));
    fillNumbers(s->kept.get(), 64, r, 50);
    return s;
}
void sayKept(Ref<u8>& kept) { if (!kept) return; Record rec{"kept", {}, {}}; addWords(rec, kept.address, 16); records.push_back(rec); kept.address = 0; }
u32 anyUsage(Random& r) {                                                // 4 kinds of memory; for others the exe hands on what lay on its stack
    const u32 memory = static_cast<u32>(r.below(5));
    wish.isMemoryUnknown = memory > 3;
    return memory | 0x10u * static_cast<u32>(r.below(2)) | 0x100u * static_cast<u32>(r.below(8)) | (r.chance(25) ? 0x1000u : 0u);
}

void testBuffers() {
    for (u32 f : {0xB49180u, 0xB492B0u}) check("createAgain", f, 300, 0, {}, [f](Run& run, Random& r) { const u32 d = makeDevice(r), b = makeBuffer(r); at(b + 0x14) = anyUsage(r); at(b + 0x18) = 640; run(f, b, {at(d + 0x1A10)}); });
    for (u32 f : {0xB4C250u, 0xB4C370u}) check("take", f, 20, 0, {}, [f](Run& run, Random& r) { const u32 b = makeBuffer(r); run(f, b, {r.chance(20) ? at(b + 0x28) : r.chance(80) ? thing(madeTable) : 0, 0x1001, 640}); });
    check("keepVertices", 0xB49D00, 40, 0, {}, [](Run& run, Random& r) { makeDevice(r); auto* s = makeStream<CardVertices>(r); s->kept.address = 0; run(0xB49D00, s); sayKept(s->kept); });
    check("keepIndexes", 0xB49F80, 40, 0, {}, [](Run& run, Random& r) { makeDevice(r); auto* s = makeStream<CardIndexes>(r); s->kept.address = 0; run(0xB49F80, s); sayKept(s->kept); });
    check("bringBackVertices", 0xB49DC0, 60, 0, {}, [](Run& run, Random& r) { at(at(makeDevice(r) + 0x1A10) + 8) = 0; auto* s = makeStream<CardVertices>(r); s->declaration.address = addressOf(makeDeclaration(r)); run(0xB49DC0, s); sayKept(s->kept); });
    check("bringBackIndexes", 0xB4A040, 60, 0, {}, [](Run& run, Random& r) { at(at(makeDevice(r) + 0x1A10) + 8) = 0; auto* s = makeStream<CardIndexes>(r); s->format = 100 + static_cast<u32>(r.below(4)); run(0xB4A040, s); sayKept(s->kept); });
}
void testStreams() {

    check("constructData", 0xB61E20, 60, 0, {0x108FEE0}, [](Run& run, Random& r) { makeDevice(r); run(0xB61E20, make(0x58), {makeDeclaration(r)}); });
    check("destructData", 0xB62010, 10, 0, {}, [](Run& run, Random& r) { auto* s = makeStream<CardVertices>(r); release(s->kept.get()); s->kept.address = 0; s->unknown4C.address = r.chance(50) ? thing(kinds.counted) : 0; if (r.chance(50)) s->ranges.address = addressOf(allocate(16)); run(0xB62010, s); });
    check("constructVertices", 0xB4BC00, 300, kResult | kHeapToo, {0x108FEE0}, [](Run& run, Random& r) { makeDevice(r); run(0xB4BC00, make(0x74), {40, makeDeclaration(r), anyUsage(r)}); });
    check("constructSharing", 0xB4A9B0, 10, kResult, {0x108FEE0}, [](Run& run, Random& r) { makeDevice(r); run(0xB4A9B0, make(0x74), {40, makeDeclaration(r), r.chance(80) ? makeBuffer(r) : 0u, 3}); });
    check("destructVertices", 0xB4B5D0, 20, 0, {}, [](Run& run, Random& r) { makeDevice(r); auto* s = makeStream<CardVertices>(r); release(s->kept.get()); s->kept.address = 0; if (!s->buffer) s->buffer.address = makeBuffer(r); s->declaration.address = addressOf(makeDeclaration(r)); run(0xB4B5D0, s); s->buffer.address = s->declaration.address = 0; });
    check("unlockVertices", 0xB49A80, 10, 0, {}, [](Run& run, Random& r) { makeDevice(r); auto* s = makeStream<CardVertices>(r); s->bytes.address = 5; run(0xB49A80, s); });
    check("constructIndexes", 0xB4BF30, 300, kResult | kHeapToo, {}, [](Run& run, Random& r) { makeDevice(r); run(0xB4BF30, make(0x24), {40, 100 + r.below(4), anyUsage(r)}); });
    for (u32 f : {0xB72A70u, 0xB729A0u}) check("copy", f, 20, kResult, {}, [f](Run& run, Random& r) {
        makeDevice(r);
        const u32 s = thing(f == 0xB72A70 ? streamTable : indexTable);
        at(s + 8) = block(r, 0x200); at(s + 12) = 4;
        at(s + 16) = f == 0xB72A70 ? addressOf(makeDeclaration(r)) : 8;
        if (f == 0xB729A0) { at(s + 12) = 9; at(s + 16) = 101 + static_cast<u32>(r.below(3)); }
        run(f, s);
    });
}
void testLayouts() {
    check("createFrom", 0xB60790, 40, 0, {}, [](Run& run, Random& r) { makeDevice(r); auto* l = make<Layout>(sizeof(Layout)); u32* key = make<u32>(0x18); key[4] = static_cast<u32>(r.below(4)); for (u32 i = 0; i < key[4]; ++i) key[i] = addressOf(makeDeclaration(r)); run(0xB60790, l, {key}); });
    check("createIfMissing", 0xB60A10, 40, 0, {}, [](Run& run, Random& r) { makeDevice(r); auto* l = make<Layout>(sizeof(Layout)); l->count = r.below(4); for (s32 i = 0; i < l->count; ++i) l->streams[i].declaration.address = addressOf(makeDeclaration(r)); l->made.address = r.chance(20) ? 5 : 0; run(0xB60A10, l); });
    check("loseLayout", 0xB600B0, 6, 0, {}, [](Run& run, Random& r) { auto* l = make<Layout>(sizeof(Layout)); l->made.address = r.chance(70) ? thing(madeTable) : 0; run(0xB600B0, l); });
    check("constructLayoutStream", 0xB47640, 2, kResult, {}, [](Run& run, Random& r) { run(0xB47640, block(r, 12)); });
    check("makeModel", 0xB4C700, 120, kResult, {}, [](Run& run, Random& r) {
        makeDevice(r);
        wish = {r.chance(20), r.chance(50), r.chance(20), r.chance(50), r.chance(50), r.chance(50), false};
        const auto text = [](const char* t) { auto* s = make<String>(); s->construct(t); return s; };
        run(0xB4C700, text("Sea"), {text("sea.mshd"), 4, r.chance(30) ? 0 : r.chance(50) ? 100 : 0x10000, 7, r.chance(50) ? 300 : 0}, addressOf(text("pf3.mvfm")));
    });
}
void start() { makeRenderWorld(true); makeTables(); }
const Group bufferGroup("cardbuffers", [] { start(); testBuffers(); });
const Group streamGroup("streams", [] { start(); testStreams(); });
const Group layoutGroup("cardlayouts", [] { start(); testLayouts(); });
}  // namespace
