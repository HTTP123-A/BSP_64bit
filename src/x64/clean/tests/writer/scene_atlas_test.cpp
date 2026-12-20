// scene_atlas_test.cpp - texture_cache.cpp, texture_atlas.cpp and texture_animation.cpp against the exe, in the made-up world of scene_texture_world.h.
#include "scene_texture_world.h"
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
// ---- caches
std::string sayCache(const ResourceCache& c, bool withTexturePart) {
    std::string s = test::say("%X bytes %d entries %d ", c.table, c.bytes, c.entries.count);
    for (const CachedResource& e : c.entries) {
        s += "{" + std::string(e.name.view()) + ":";
        for (const String& n : e.names) s += std::string(n.view()) + ",";
        s += test::say(" %d %d ", e.date.parts[0], e.date.parts[4]) + nameOf(e.resource.address) + (e.resource ? test::say(" users %d", e.resource->users) : "") + "} ";
    }
    if (withTexturePart) { const auto& t = static_cast<const TextureCache&>(c); s += std::string(t.missingName.view()) + test::say(" %d ", t.isReady) + nameOf(t.missing.address); }
    return s;
}
struct CacheKind { u32 take, clear, end, table; bool isTexture; };
const CacheKind kTextures{0xB30B40, 0xB316C0, 0xB32370, 0xD5F088, true}, kEffects{0xB31090, 0xB31750, 0xB320F0, 0xD5F074, false}, kDeclarations{0xB305F0, 0xB31630, 0xB32030, 0xD5F060, false};
std::string cacheName(Random& r) { static const char* n[] = {"ship.dds", "SHIP.dds", "folder\\ship.dds", "folder/ship.dds", " sky.dds", "missing.dds", "missing2.dds", "broken.dds", "wave.dds"}; return n[r.below(9)]; }
bool isBrokenAllowed;
u32 loadFake(const FakeArguments& a) {
    const std::string name = text(a[0]);
    note("load " + name + " ");
    if (isBrokenAllowed && name.find("broken") != std::string::npos) return 0;
    u32* o = fresh<u32>(0x100);
    o[0] = tables.counted; o[1] = 1; o[2] = 100 + static_cast<u32>(name.size()); o[0xCC / 4] = 7;
    names[addressOf(o)] = "r" + std::to_string(++serial);
    return addressOf(o);
}
void replaceLoaders(World& w, bool broken) {
    isBrokenAllowed = broken;
    for (u32 va : {0xB2C2D0u, 0xB2EBB0u, 0xB2DBD0u}) w.fakes.replace<2>(va, FAKE { return loadFake(a); });
    w.fakes.replace<3>(0xB2E940, FAKE { x32::gp<String>(a[0])->construct("folder/" + text(a[1])); return a[0]; });
}
TextureCache* cacheOf(const CacheKind& k) { auto* c = fresh<TextureCache>(); c->table = k.table; return c; }
TextureCache* filled(const CacheKind& k, Random& r, World& w) {
    replaceLoaders(w, false);
    auto* c = cacheOf(k);
    for (int i = r.below(8); i > 0; --i) plain(k.take, c, {&keep(cacheName(r)), 0, r.chance(50), 1});
    return c;
}
void caches() {
    for (const CacheKind* k : {&kTextures, &kEffects, &kDeclarations}) {
        compare("take", k->take, 120, [k](Run& go, Random& r) {
            World w(r); replaceLoaders(w, true);
            auto* c = cacheOf(*k);
            std::string s;
            for (int i = 0; i < 12; ++i) s += nameOf(go(k->take, c, {&keep(cacheName(r)), 0, r.chance(50), r.chance(80)})) + " ";
            return s + sayCache(*c, k->isTexture) + fakeLog; });
        compare("clear", k->clear, 30, [k](Run& go, Random& r) { World w(r); auto* c = filled(*k, r, w); go(k->clear, c); return sayCache(*c, false) + fakeLog; });
        compare("endCache", k->end, 30, [k](Run& go, Random& r) { World w(r); auto* c = filled(*k, r, w); go(k->end, c); return fakeLog; });
    }
    compare("forget", 0xB31DC0, 60, [](Run& go, Random& r) { World w(r); auto* c = filled(kTextures, r, w); static const char* n[] = {"ship.dds", "folder/ship.dds", "sky.dds", "missing.dds", "wave.dds", "none.dds"}; for (int i = 0; i < 3; ++i) go(0xB31DC0, c, {&keep(n[r.below(6)])}); return sayCache(*c, true) + fakeLog; });
    compare("endTextures", 0xB32090, 10, [](Run& go, Random& r) { World w(r); auto* c = filled(kTextures, r, w); go(0xB32090, c); return fakeLog; });
    compare("endEffects", 0xB32200, 5, [](Run& go, Random& r) { World w(r); go(0xB32200, filled(kEffects, r, w)); return fakeLog; });
    compare("endDeclarations", 0xB321D0, 5, [](Run& go, Random& r) { World w(r); go(0xB321D0, filled(kDeclarations, r, w)); return fakeLog; });
    compare("prepareMissing", 0xB31BD0, 4, [](Run& go, Random& r) { World w(r); replaceLoaders(w, false); auto* c = cacheOf(kTextures); go(0xB31BD0, c); return sayCache(*c, true) + fakeLog; });
    compare("findTextureFile", 0xB31C20, 20, [](Run& go, Random& r) {
        World w(r); replaceLoaders(w, false); auto* c = cacheOf(kTextures); auto* s = fresh<String>();
        go(0xB31C20, c, {s, &keep(cacheName(r)), 0});
        return std::string(s->view()) + sayCache(*c, true) + fakeLog; });
    compare("copyName", 0xB2C280, 6, [](Run& go, Random& r) { World w(r); auto* s = fresh<String>(); go(0xB2C280, 0, {s, &keep(r.chance(30) ? "" : "Ship"), 0}); return std::string(s->view()); });
    // the name IS the target (B10.94 gate, faultsim 00B2C280 case 7): the exe empties the target first and copies nothing -> "", no pool block
    compare("copyNameSelf", 0xB2C280, 4, [](Run& go, Random& r) { World w(r); auto* s = &keep(r.chance(30) ? "" : "Ship"); go(0xB2C280, 0, {s, s, 0}); return test::say("%d %d ", s->length, s->characters ? 1 : 0) + std::string(s->view()); });
    for (u32 va : {0xB31D20u, 0xB31D80u}) compare("giveOut", va, 2, [va](Run& go, Random& r) { World w(r); const u32 c = counted("r"); go(va, 0, {c}); return test::say("%d", x32::m32(c + 4)); });
    for (u32 va : {0xB31D40u, 0xB31DA0u, 0xB32010u}) compare("takeBack", va, 6, [va](Run& go, Random& r) { World w(r); const u32 c = counted("r"); if (r.chance(50)) ++x32::m32(c + 4); go(va, 0, {c}); return test::say("%d", x32::m32(c + 4)) + fakeLog; });

    // the renderer's side: which cache is asked, with what
    struct Ask { u32 function; bool hasKind; };
    for (const Ask& q : {Ask{0xB319B0, true}, Ask{0xB31AC0, true}, Ask{0xB318B0, false}, Ask{0xB317E0, false}})
        compare("ask", q.function, 10, [q](Run& go, Random& r) {
            World w(r);
            w.fakes.replace<4>(0xB305F0, FAKE { note(test::say("declaration +%X ", a.self() - x32::m32(kRendererAt)) + text(a[0]) + test::say(" %d %d %d ", a[1], a[2], a[3])); return 77; });
            w.fakes.replace<4>(0xB30B40, FAKE { note(test::say("texture +%X ", a.self() - x32::m32(kRendererAt)) + text(a[0]) + test::say(" %d %d %d ", a[1], a[2], a[3])); return 78; });
            w.fakes.replace<4>(0xB31090, FAKE { note(test::say("effect +%X ", a.self() - x32::m32(kRendererAt)) + text(a[0]) + test::say(" %d %d %d ", a[1], a[2], a[3])); return 79; });
            const OwnedString& name = keep(cacheName(r));
            const u32 x = q.hasKind ? go(q.function, w.renderer, {&name, r.below(4)}) : go(q.function, w.renderer, {&name});
            return test::say("%d ", x) + fakeLog; });
    compare("forgetTextureName", 0xB32250, 6, [](Run& go, Random& r) {
        World w(r); w.fakes.replace<1>(0xB31DC0, FAKE { note(test::say("+%X ", a.self() - x32::m32(kRendererAt)) + text(a[0])); return 0; });
        go(0xB32250, w.renderer, {&keep(cacheName(r))});
        return fakeLog; });
    for (u32 va : {0xB300C0u, 0xB30130u, 0xB301A0u}) compare("appendEntry", va, 4, [va](Run& go, Random& r) {
        World w(r); auto* c = cacheOf(kTextures); auto* e = fresh<CachedResource>();
        Element<CachedResource>::begin(*e); e->name.assign("a"); e->names.append(keep("a")); e->names.append(keep("b")); e->date = {{1, 2, 3, 4, 5}}; e->resource.address = counted("r");
        for (int i = 0; i < 70; ++i) go(va, &c->entries, {e});
        return test::say("%d ", c->entries.capacity) + sayCache(*c, false); });
    static const u32 resize[][2] = {{0xB30270, 0xB305C0}, {0xB30340, 0xB305D0}, {0xB30410, 0xB305E0}};
    for (const auto& f : resize) {
        compare("resizeEntries", f[0], 6, [f](Run& go, Random& r) { World w(r); auto* c = cacheOf(kTextures); for (int i = 0; i < 4; ++i) { const s32 n = r.below(9); go(f[0], &c->entries, {n}); } for (CachedResource& e : c->entries) e.resource.address = 0; return sayCache(*c, false); });
        // a count below 0 (fault-sim 00B30270): the exe keeps it, makes no entry below it and takes no block; Array::resize would raise it to 0 first
        compare("resizeEntries below 0", f[0], 4, [f](Run& go, Random& r) {
            World w(r); auto* a = fresh<Array<CachedResource>>(); auto* block = fresh<CachedResource>(4);
            const s32 count = -1 - r.below(2), wanted = r.chance(50) ? count : count + 1;   // the exe makes the entries from count up to wanted only, ends none
            a->items.address = addressOf(block + 2); a->count = count; a->capacity = 2;
            go(f[0], a, {wanted});
            return test::say("count %d capacity %d at %d ", a->count, a->capacity, a->items.address - addressOf(block)) + std::string(block[0].names.head ? "made " : "") + (block[1].names.head ? "made" : ""); });
        compare("clearEntries", f[1], 3, [f](Run& go, Random& r) { World w(r); auto* c = cacheOf(kTextures); plain(f[0], &c->entries, {r.below(5)}); go(f[1], &c->entries); return sayCache(*c, false); });
    }
}

// ---- atlases
std::string say(const AtlasItem& i) {
    return std::string(i.atlas.view()) + "|" + std::string(i.name.view()) + "|" + nameOf(i.texture.address)
         + test::say(" %g %g %g %g %d %d %d %d %d %d; ", i.left, i.top, i.right, i.bottom, i.packedLeft, i.packedTop, i.packedRight, i.packedBottom, i.packedHeight, i.packedWidth);
}
std::string say(const Atlases& a) {
    std::string s = test::say("%d items ", a.items.count);
    for (const auto& i : a.items) s += say(*i.get());
    for (const auto& t : a.textures) s += nameOf(t.address) + (t ? test::say(" users %d, ", t->users) : ", ");
    return s;
}
AtlasItem* item(const std::string& name, u32 texture, const std::string& atlas) { return plain<AtlasItem*>(0xAEE4D0, fresh<AtlasItem>(), {&keep(name), texture, &keep(atlas)}); }
// the exe's reader of text files, its text set by hand
u32 textFile(const std::string& content, const std::string& path) {
    const u32 f = plain(0xAF5600, fresh<u32>(8));
    char* c = fresh<char>(static_cast<s32>(content.size()) + 4);
    std::memcpy(c, content.data(), content.size());
    x32::m32(f + 4) = 0;
    x32::m32(f + 8) = static_cast<u32>(content.size());
    x32::m32(f + 0x14) = addressOf(c);
    x32::gp<String>(f + 0xC)->construct(path);
    return f;
}
std::string itemText(Random& r) {                                         // all four edges: what the file does not say stays random in the exe
    static const char* edges[] = {"U1", "V1", "u2", "V2", "W"};
    std::string s = r.chance(80) ? "  {\n" : "\n\n {\n";
    for (const char* e : edges) {
        if (r.chance(10)) s += "\n";
        if (r.chance(10)) s += "  Other U1 5\n";
        s += std::string("    ") + (r.chance(50) ? "Param " : "param   ") + e + " " + std::to_string(r.number(0, 1)) + "\n";
    }
    if (r.chance(30)) s += "Param\n";
    return s + "  }\n";
}
std::string atlasText(Random& r) {
    static const char* pictures[] = {"gui/icon.dds", "gui/menu.back.tga", "plane", "ship.dds"};
    std::string s = r.chance(90) ? "TextureAtlas  Sheet.dds\n" : "Something Sheet.dds\n";
    s += "{\n";
    for (int i = r.below(4); i > 0; --i) s += std::string("TextureItem ") + pictures[r.below(4)] + "\n" + itemText(r) + (r.chance(10) ? "Else x\n" : "");
    return s + "}\n";
}
Atlases* someAtlases(Random& r) {
    auto* a = fresh<Atlases>();
    static const char* parts[] = {"gui/menu.ats", "gui/menu_1.ats", "gui/menux.ats", "hud/menu.ats", "gui\\MENU_2.ats"};
    static const char* pictures[] = {"gui/icon.dds", "gui/back.dds", "icon.dds", "units/ship.dds", "ship.dds", "a/b/ship.dds"};
    for (int t = 0; t < 4; ++t) {
        a->textures.append({counted("sheet")});
        const std::string part = parts[r.below(5)];
        for (int i = r.below(4); i > 0; --i) a->items.append({addressOf(item(pictures[r.below(6)], a->textures[t].address, part))});
    }
    return a;
}
void replaceFolder(World& w) {
    w.fakes.replace<4>(0x886280, FAKE {
        auto* l = x32::gp<List<String>>(a[0]);
        l->construct();
        note("in " + text(a[1]) + " " + text(a[2]) + test::say(" %d ", a[3] & 0xFF));
        for (const char* n : {"gui/menu.ats", "gui/menu_1.ats", "gui/other.ats", "gui/MENU_3.ats", "menu.ats"}) { const OwnedString s{std::string_view(n)}; l->append(s); }
        return a[0]; });
    w.fakes.replace<1>(0xAEF280, FAKE { note("add " + text(a[0]) + " "); return 0; });
}
void atlases() {
    static const char* files[] = {"gui/menu.ats", "gui/menu_1.ats", "gui\\Menu_22.ats", "gui/menux.ats", "menu.ats", "menu_1.ats", "gui/menu.txt", "gui/menu_1.txt", "hud/menu_1.ats", ".ats", "_1.ats", "a", "gui/sub/menu_1.ats"};
    compare("constructItem", 0xAEE4D0, 12, [](Run& go, Random& r) { World w(r); static const char* n[] = {"a.dds", "a/b", "", ".x", "a.b.c"}; auto* i = fresh<AtlasItem>(); go(0xAEE4D0, i, {&keep(n[r.below(5)]), counted("t"), &keep("m.ats")}); return say(*i); });
    compare("readItem", 0xAEE620, 60, [](Run& go, Random& r) { World w(r); auto* i = fresh<AtlasItem>(); const u32 f = textFile(itemText(r) + "rest\n", "x.ats"); go(0xAEE620, i, {f}); return test::say("%d ", x32::m32(f + 4)) + say(*i); });
    compare("readAtlas", 0xAEEAF0, 80, [](Run& go, Random& r) {
        World w(r); auto* a = fresh<Atlases>();
        const u32 f = textFile(atlasText(r), r.chance(60) ? "gui\\Pictures/menu.ats" : "gui/./x/../menu.ats");
        const u32 x = go(0xAEEAF0, a, {f}) & 0xFF;
        return test::say("%d ", x) + say(*a) + fakeLog; });
    compare("isPartOf", 0xAEF3C0, 300, [](Run& go, Random& r) { World w(r); const u32 x = go(0xAEF3C0, &keep(files[r.below(13)]), {}, &keep(files[r.below(13)])) & 0xFF; return test::say("%d", x); });
    compare("unload", 0xAEFA30, 100, [](Run& go, Random& r) { World w(r); auto* a = someAtlases(r); go(0xAEFA30, a, {&keep("gui/menu.ats")}); return say(*a) + fakeLog; });
    compare("findItem", 0xAEFB20, 300, [](Run& go, Random& r) {
        World w(r); auto* a = someAtlases(r);
        static const char* n[] = {"gui/icon.tga", "GUI\\Back.dds", "icon", "/ship.dds", "//units/ship", "x/ship.dds", "con.dds", "a/b", "", "nothing", "b/ship.dds", ".dds"};
        char* low = fresh<char>(64);
        std::strcpy(low, n[r.below(12)]);
        const u32 x = go(0xAEFB20, a, {low});
        return x ? say(*x32::gp<AtlasItem>(x)) : std::string("none"); });
    compare("itemHasName", 0xAEE0F0, 100, [](Run& go, Random& r) {
        World w(r); static const char* n[] = {"gui/icon", "icon", "con", "GUI/ICON", "ICON", "gui/icon2", ""};
        auto* i = item("gui/icon.dds", 0, "m");
        return test::say("%d", go(0xAEE0F0, i, {&keep(n[r.below(7)])}) & 0xFF); });
    compare("findTexture", 0xAEE150, 60, [](Run& go, Random& r) {
        World w(r); auto* a = fresh<Atlases>();
        for (const char* n : {"a/ship.dds", "", "b/sheet.dds", "c/ship2.dds"}) { FlatTexture* t = flat(r, 0); t->name.assign(n); names[addressOf(t)] = n; a->textures.append({addressOf(t)}); }
        static const char* p[] = {"ship", "sheet", "c/", ".dds"};
        return nameOf(go(0xAEE150, a, {&keep(p[r.below(4)])})); });
    compare("endItem", 0xAEE220, 4, [](Run& go, Random& r) { World w(r); go(0xAEE220, item("gui/icon.dds", 0, "m")); return fakeLog; });
    compare("endAtlases", 0xAEF090, 20, [](Run& go, Random& r) { World w(r); w.fakes.replace<0>(0x7375E0, FAKE { (void)a; note("base "); return 0; }); auto* a = someAtlases(r); go(0xAEF090, a); return fakeLog; });
    compare("addFile", 0xAEF280, 10, [](Run& go, Random& r) {
        World w(r);
        w.fakes.replace<1>(0xAF5850, FAKE { note(std::string("read ") + x32::gp<char>(a[0]) + " "); return 1; });
        w.fakes.replace<1>(0xAEEAF0, FAKE { note(test::say("into %X ", a.self())); return 1; });
        x32::m32(0xF8C26C) = 0x777;
        go(0xAEF280, 0, {&keep(r.chance(50) ? "gui/menu.ats" : "gui/missing.ats")});
        return fakeLog; });
    compare("loadFolder", 0xAEFF40, 4, [](Run& go, Random& r) { World w(r); replaceFolder(w); go(0xAEFF40, fresh<Atlases>(), {&keep("gui")}); return fakeLog; });
    compare("load", 0xAF0060, 30, [](Run& go, Random& r) {
        World w(r); replaceFolder(w); auto* a = fresh<Atlases>();
        static const char* n[] = {"gui/menu.ats", "GUI\\Menu.ats", "menu.ats", "gui/menu.dds", "gui/none.ats"};
        if (r.chance(30)) { FlatTexture* t = flat(r, 0); t->name.assign("gui/menu.ats"); a->textures.append({addressOf(t)}); }
        go(0xAF0060, a, {&keep(n[r.below(5)])});
        return fakeLog; });
}

// ---- animated textures
AnimatedTexture* someAnimation(Random& r) {
    auto* t = plain<AnimatedTexture*>(0xC30470, fresh<AnimatedTexture>());
    for (int i = r.below(5); i > 0; --i) t->pictures.append({counted("picture")});
    t->isLoaded = true;
    return t;
}
s32 picturesLeft, pictureNumber;
void animated() {
    compare("setTime", 0xC302A0, 100, [](Run& go, Random& r) { World w(r); auto* t = fresh<AnimatedTexture>(); t->perSecond = static_cast<float>(1 + r.below(30)); t->pictures.resize(r.below(6)); go(0xC302A0, t, {r.number(0, 100000)}); return test::say("%d", t->shown); });
    compare("construct", 0xC30470, 2, [](Run& go, Random& r) { World w(r); auto* t = fresh<AnimatedTexture>(); go(0xC30470, t); return test::say("%X %d %d %d %d", t->table, t->users, t->shown, t->pictures.count, t->isLoaded); });
    compare("shown", 0xC302F0, 20, [](Run& go, Random& r) { World w(r); auto* t = someAnimation(r); if (t->pictures.count) t->shown = r.below(t->pictures.count); return nameOf(go(0xC302F0, t)); });
    compare("clear", 0xC303B0, 10, [](Run& go, Random& r) { World w(r); auto* t = someAnimation(r); go(0xC303B0, t); return test::say("%d %d ", t->pictures.count, t->isLoaded) + fakeLog; });
    compare("end", 0xC304A0, 10, [](Run& go, Random& r) { World w(r); auto* t = someAnimation(r); go(0xC304A0, t); return test::say("%d", static_cast<int>(fakeLog.size())); });            // the exe lets them go from the last
    compare("load", 0xC30570, 20, [](Run& go, Random& r) {                // the script is made up: a table of some pictures
        World w(r);
        picturesLeft = r.below(5); pictureNumber = 0;
        w.fakes.replace<0>(0xB66BD0, FAKE { (void)a; note("script "); return 0; });
        w.fakes.replace<1>(0xB6A020, FAKE { note(test::say("open %d ", a[0])); return 0; });
        w.fakes.replace<2>(0xB69D40, FAKE { note("run " + text(a[0]) + test::say(" %d ", a[1])); return 0; });
        w.fakes.replace<0>(0xB669A0, FAKE { (void)a; note("close "); return 0; });
        w.fakes.replace<1>(0xB67980, FAKE { x32::m32(a[0]) = 1; return a[0]; });
        w.fakes.replace<2>(0xB67800, FAKE { const u32 level = x32::m32(a.self()); note(test::say("%d.", level) + x32::gp<char>(a[1]) + " "); x32::m32(a[0]) = level + 1; return a[0]; });
        w.fakes.replace<2>(0xB68100, FAKE { const u32 level = x32::m32(a.self()); note(test::say("%d.", level) + text(a[1]) + " "); x32::m32(a[0]) = level + 1; return a[0]; });
        w.fakes.replace<0>(0xB67700, FAKE { (void)a; return 0; });
        w.fakes.replace<0>(0xB65F50, FAKE { return a.self(); });
        w.fakes.replaceNumber<0>(0xB66270, [](const FakeArguments&) -> double { return 12.5; });
        w.fakes.replace<0>(0xB66A60, FAKE { (void)a; return pictureNumber % 3 != 2; });
        w.fakes.replace<0>(0xB66420, FAKE { (void)a; return picturesLeft <= 0; });
        w.fakes.replace<0>(0xB662B0, FAKE { (void)a; char* c = fresh<char>(32); std::snprintf(c, 32, "fire%d.dds", pictureNumber); return addressOf(c); });
        w.fakes.replace<2>(0xB67080, FAKE { (void)a; return 0; });
        w.fakes.replace<2>(0xB67190, FAKE { (void)a; --picturesLeft; ++pictureNumber; return 0; });
        auto* t = plain<AnimatedTexture*>(0xC30470, fresh<AnimatedTexture>());
        t->isLoaded = r.chance(20);
        go(0xC30570, t, {&keep("Fire")});
        std::string s = test::say("%d %g %d ", t->pictures.count, t->perSecond, t->isLoaded);
        for (const auto& p : t->pictures) s += nameOf(p.address) + " ";
        return s + fakeLog; });
}
Group g1("texture_caches", caches), g2("texture_atlases", atlases), g3("texture_animation", animated);
}  // namespace
