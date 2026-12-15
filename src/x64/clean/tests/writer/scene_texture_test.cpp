// scene_texture_test.cpp - texture_objects.cpp and texture_loading.cpp against the exe, in the made-up world of scene_texture_world.h.
// Left out on purpose: the exe keeps the file of a loaded flat texture, ours does not; the exe never sets the height of a cube texture.
#include "scene_texture_world.h"
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
std::string say(const Surface& s) { return test::say("surface(%g %g %X %d %d %d %X %d %d) ", s.scaleX, s.scaleY, s.format, s.width, s.height, s.multisample, s.flags, s.isDepth, s.users) + nameOf(s.device.address) + " "; }
std::string say(const Texture& t) { return test::say("%X users %d '", t.table, t.users) + std::string(t.name.view()) + "' " + nameOf(t.device.address) + test::say(" %d %X %X no %d ", t.levels, t.format, t.flags, t.number); }
std::string sayFlat(const FlatTexture& t) {
    std::string s = say(t) + test::say("%d %d %d %d %d %d %d surfaces ", t.bytes, t.width, t.height, t.unused, t.fileWidth, t.fileHeight, t.levelsWanted);
    for (const LevelSurface& l : t.surfaces) s += test::say("[%d] ", l.level) + (l.surface ? say(*l.surface.get()) : "none ");
    return s;
}
std::string sayCube(const CubeTexture& t) { return say(t) + test::say("%d ", t.width) + nameOf(t.file.address); }
std::string sayVolume(const VolumeTexture& t) { return say(t) + test::say("%d %d %d ", t.width, t.height, t.depth) + nameOf(t.file.address); }
std::string sayLists(u32 renderer) {
    const auto& t = *x32::gp<Array<u32>>(renderer + 0x1B00);
    const auto& s = *x32::gp<Array<u32>>(renderer + 0x1B0C);
    return test::say("lists %d %d counters %u %u %u %u ", t.count, s.count, global<u32>(0x108DAF8), global<u32>(0x108DAFC), global<u32>(0x108D4BC), global<u32>(0x108D4C0));
}
std::string sayAny(u32 address) {
    if (!address) return "none ";
    switch (x32::m32(address)) {
        case 0xD61948: return sayFlat(*x32::gp<FlatTexture>(address));
        case 0xD61870: return sayCube(*x32::gp<CubeTexture>(address));
        case 0xD618B0: return sayVolume(*x32::gp<VolumeTexture>(address));
    }
    return "? ";
}
u32 anyFlags(Random& r) { return static_cast<u32>(r.below(4)) | (r.chance(40) ? 0x10u : 0) | static_cast<u32>(r.below(7)) << 8 | (r.chance(30) ? 0x1000u : 0) | (r.chance(30) ? 0x01000000u : 0); }
CubeTexture* cube(const std::string& name, u32 flags) { return plain<CubeTexture*>(0xB3CED0, fresh<CubeTexture>(), {&keep(name), thing(tables.cube, "cube"), flags}); }
VolumeTexture* volume(const std::string& name, u32 flags) { return plain<VolumeTexture*>(0xB3CFA0, fresh<VolumeTexture>(), {&keep(name), thing(tables.volume, "volume"), flags}); }
Surface* surface(u32 flags, bool isDepth) { return plain<Surface*>(0xB3F630, fresh<Surface>(), {thing(tables.surface, "surface"), flags, isDepth}); }

void objects() {
    static const u32 named[] = {0xB34120, 0xB34230, 0xB34280, 0xB342D0}, unnamed[] = {0xB33FC0, 0xB34020, 0xB340A0};
    for (u32 va : named) compare("constructNamed", va, 8, [va](Run& go, Random& r) {
        World w(r); auto* t = fresh<Texture>(); go(va, t, {&keep(r.chance(20) ? "" : "a/b.dds"), thing(tables.flat, "flat"), anyFlags(r)}); return say(*t) + fakeLog; });
    for (u32 va : unnamed) compare("constructUnnamed", va, 8, [va](Run& go, Random& r) { World w(r); auto* t = fresh<Texture>(); go(va, t, {thing(tables.flat, "flat"), anyFlags(r)}); return say(*t) + fakeLog; });
    compare("constructMade", 0xB3F7B0, 20, [](Run& go, Random& r) { World w(r); auto* t = fresh<FlatTexture>(); go(0xB3F7B0, t, {thing(tables.flat, "flat"), 300, 200, anyFlags(r)}); return sayFlat(*t) + sayLists(w.renderer) + fakeLog; });
    compare("constructLoaded", 0xB3F930, 20, [](Run& go, Random& r) { World w(r); auto* t = fresh<FlatTexture>(); go(0xB3F930, t, {&keep("a/b.dds"), thing(tables.flat, "flat"), 300, 200, anyFlags(r)}); return sayFlat(*t) + sayLists(w.renderer) + fakeLog; });
    compare("constructCube", 0xB3CED0, 10, [](Run& go, Random& r) { World w(r); auto* t = fresh<CubeTexture>(); go(0xB3CED0, t, {&keep("a/b.dds"), thing(tables.cube, "cube"), anyFlags(r)}); return sayCube(*t) + fakeLog; });
    compare("constructMadeCube", 0xB3D650, 10, [](Run& go, Random& r) { World w(r); auto* t = fresh<CubeTexture>(); go(0xB3D650, t, {thing(tables.cube, "cube"), anyFlags(r)}); return sayCube(*t) + fakeLog; });
    compare("constructVolume", 0xB3CFA0, 10, [](Run& go, Random& r) { World w(r); auto* t = fresh<VolumeTexture>(); go(0xB3CFA0, t, {&keep("a/b.dds"), thing(tables.volume, "volume"), anyFlags(r)}); return sayVolume(*t) + fakeLog; });
    compare("constructMadeVolume", 0xB3D720, 10, [](Run& go, Random& r) { World w(r); auto* t = fresh<VolumeTexture>(); go(0xB3D720, t, {thing(tables.volume, "volume"), anyFlags(r)}); return sayVolume(*t) + fakeLog; });
    compare("constructSurface", 0xB3F630, 20, [](Run& go, Random& r) {
        World w(r); auto* s = fresh<Surface>(); go(0xB3F630, s, {r.chance(80) ? thing(tables.surface, "surface") : nullptr, anyFlags(r), r.chance(50)}); return say(*s) + sayLists(w.renderer) + fakeLog; });
    compare("constructSurfaceEmpty", 0xB3F450, 2, [](Run& go, Random& r) { World w(r); auto* s = fresh<Surface>(); go(0xB3F450, s); return say(*s); });
    for (u32 va : {0xB3CE30u, 0xB3CE40u, 0xB3CE50u, 0xB3CE60u, 0xB3CE80u, 0xB3CE90u, 0xB3CEA0u, 0xB3CF60u, 0xB3CF70u, 0xB3CF80u, 0xB3CF90u, 0xB3D080u, 0xB3D090u, 0xB3D0A0u, 0xB3D0B0u, 0xB3D0C0u, 0xB33E50u, 0xB33E60u, 0xB33E70u})
        compare("number", va, 2, [va](Run& go, Random& r) { u32* o = fresh<u32>(32); for (int i = 0; i < 32; ++i) o[i] = static_cast<u32>(r.below(99999)); return test::say("%d", go(va, o)); });
    compare("isMadeWithLevels", 0xB33E90, 6, [](Run& go, Random& r) { u32* o = fresh<u32>(32); o[7] = r.chance(50) ? 0x02000000 : 0xFDFFFFFF; return test::say("%d", go(0xB33E90, o) & 0xFF); });
    compare("nameOf", 0xB33E40, 1, [](Run& go, Random&) { u32* o = fresh<u32>(32); return test::say("%d", go(0xB33E40, o) - addressOf(o)); });
}
void living() {
    compare("levelSurface", 0xB3FD80, 60, [](Run& go, Random& r) {
        World w(r); FlatTexture* t = flat(r, anyFlags(r)); std::string s;
        for (int i = 0; i < 4; ++i) s += say(*x32::gp<Surface>(go(0xB3FD80, t, {r.below(3), 0})));
        return s + sayFlat(*t) + sayLists(w.renderer) + fakeLog; });
    compare("faceSurface", 0xB3FE90, 20, [](Run& go, Random& r) { World w(r); auto* t = cube("a/b.dds", anyFlags(r)); return say(*x32::gp<Surface>(go(0xB3FE90, t, {r.below(5), r.below(6)}))) + fakeLog; });
    compare("afterReset", 0xB3DD90, 60, [](Run& go, Random& r) {
        World w(r); FlatTexture* t = flat(r, anyFlags(r) & ~1u);
        for (int i = r.below(4); i > 0; --i) plain(0xB3FD80, t, {i, 0});
        go(0xB3DD30, t);
        std::string s = sayFlat(*t);
        go(0xB3DD90, t, {x32::m32(w.renderer + 0x1A10)});
        return s + sayFlat(*t) + fakeLog; });
    compare("beforeReset", 0xB3DD30, 10, [](Run& go, Random& r) { World w(r); FlatTexture* t = flat(r, 0); plain(0xB3FD80, t, {1, 0}); go(0xB3DD30, t); return sayFlat(*t) + fakeLog; });
    compare("endFlat", 0xB3F2E0, 40, [](Run& go, Random& r) {
        World w(r); FlatTexture* t = flat(r, anyFlags(r));
        if (r.chance(50)) t->file.address = counted("file");
        if (r.chance(60)) plain(0xB3FD80, t, {1, 0});
        if (r.chance(20)) t->device.address = 0;
        go(0xB3F2E0, t);
        return sayLists(w.renderer) + fakeLog; });
    compare("endCube", 0xB3EAD0, 10, [](Run& go, Random& r) { World w(r); auto* t = cube("a/b.dds", 0); if (r.chance(50)) t->file.address = counted("file"); go(0xB3EAD0, t); return fakeLog; });
    compare("endVolume", 0xB3EB70, 10, [](Run& go, Random& r) { World w(r); auto* t = volume("a/b.dds", 0); if (r.chance(50)) t->file.address = counted("file"); go(0xB3EB70, t); return fakeLog; });
    compare("endBase", 0xB33F50, 5, [](Run& go, Random& r) { World w(r); FlatTexture* t = flat(r, 0); go(0xB33F50, t); return fakeLog; });
    compare("endSurface", 0xB3F4E0, 20, [](Run& go, Random& r) { World w(r); auto* s = surface(anyFlags(r), false); if (r.chance(50)) s->name.construct("x"); go(0xB3F4E0, s); return sayLists(w.renderer) + fakeLog; });
    compare("dropSurface", 0xB3D510, 6, [](Run& go, Random& r) { World w(r); auto* s = surface(0, false); if (r.chance(30)) s->device.address = 0; go(0xB3D510, s); return say(*s) + fakeLog; });
    compare("remakeSurface", 0xB3D550, 10, [](Run& go, Random& r) { World w(r); auto* s = surface(0, r.chance(50)); go(0xB3D550, s, {x32::m32(w.renderer + 0x1A10)}); return say(*s) + fakeLog; });
    compare("saveSurface", 0xB3DD00, 4, [](Run& go, Random& r) { World w(r); go(0xB3DD00, surface(0, false), {&keep(r.chance(50) ? "" : "x.bmp"), 3}); return fakeLog; });
    for (u32 va : {0xB3DF10u, 0xB3E050u}) compare("saveTexture", va, 4, [va](Run& go, Random& r) { World w(r); FlatTexture* t = flat(r, 0); go(va, t, {&keep(r.chance(50) ? "" : "x.bmp"), 3}); return fakeLog; });
    for (u32 va : {0xB3D7C0u, 0xB3D800u}) compare("dropHandle", va, 4, [va](Run& go, Random& r) { World w(r); FlatTexture* t = flat(r, 0); if (r.chance(50)) t->device.address = 0; go(va, t); return say(*t) + fakeLog; });
    for (u32 va : {0xB3D590u, 0xB3D030u}) compare("lock", va, 3, [va](Run& go, Random& r) { World w(r); FlatTexture* t = flat(r, 0); const u32 x = go(va, t, {1, 0x222, 0x333, 4}) & 0xFF; return test::say("%d ", x) + fakeLog; });
    for (u32 va : {0xB3D5C0u, 0xB3D060u}) compare("unlock", va, 3, [va](Run& go, Random& r) { World w(r); FlatTexture* t = flat(r, 0); go(va, t, {7}); return fakeLog; });
}

std::string anyName(Random& r) { static const char* n[] = {"ship.dds", "Detail.dds", "x/detail.dds", "noseart/a.dds", "interface/textures/gui/units/b.dds", "missing.dds", "", "sky.tga"}; return n[r.below(8)]; }
PictureInfo anyPicture(Random& r, u32 kind) { return {16 << r.below(6), 16 << r.below(6), 4, 1 + r.below(6), static_cast<u32>(r.chance(40) ? 20 : 21), kind, 4}; }
u32 whenReady() { return fakeAddress<0>(FAKE { note("ready " + std::string(x32::gp<Texture>(a.self())->name.view()) + " "); return 0; }); }
void files() {
    compare("loadTextureFile", 0xB2C2D0, 200, [](Run& go, Random& r) {
        World w(r);
        picture = anyPicture(r, static_cast<u32>(2 + r.below(4)));
        failures = r.chance(60) ? 0 : 1 + r.below(2);
        return sayAny(go(0xB2C2D0, 0, {&keep(anyName(r)), r.chance(50) ? whenReady() : 0})) + fakeLog; });
    compare("reloadFlat", 0xB3FA90, 100, [](Run& go, Random& r) { World w(r); FlatTexture* t = flat(r, 0); t->name.assign(anyName(r)); picture = anyPicture(r, 3); failures = r.chance(20); go(0xB3FA90, t); return sayFlat(*t) + fakeLog; });
    compare("reloadCube", 0xB3DF40, 30, [](Run& go, Random& r) { World w(r); auto* t = cube(anyName(r), 0); picture = anyPicture(r, 5); failures = r.chance(20); go(0xB3DF40, t); return sayCube(*t) + fakeLog; });
    compare("reloadVolume", 0xB3E080, 30, [](Run& go, Random& r) { World w(r); auto* t = volume(anyName(r), 0); picture = anyPicture(r, 4); failures = r.chance(20); go(0xB3E080, t); return sayVolume(*t) + fakeLog; });
    compare("remakeFlat", 0xB3E190, 30, [](Run& go, Random& r) {
        World w(r); FlatTexture* t = flat(r, 0);
        t->file.address = counted("file"); t->levelsWanted = 1 + r.below(5); t->device.address = 0;
        if (r.chance(50)) t->format = 20;
        go(0xB3E190, t);
        return sayFlat(*t) + fakeLog; });
    compare("remakeCube", 0xB3E1F0, 5, [](Run& go, Random& r) { World w(r); auto* t = cube("a.dds", 0); t->file.address = counted("file"); picture = anyPicture(r, 5); go(0xB3E1F0, t); return sayCube(*t) + fakeLog; });
    compare("remakeVolume", 0xB3E230, 5, [](Run& go, Random& r) { World w(r); auto* t = volume("a.dds", 0); t->file.address = counted("file"); picture = anyPicture(r, 4); go(0xB3E230, t); return sayVolume(*t) + fakeLog; });
    // made by the game; the exe does not survive two failures, so there is at most one
    compare("makeTexture", 0xB2A070, 100, [](Run& go, Random& r) {
        World w(r); failures = r.chance(30);
        static const u32 formats[] = {21, 25, 113, 0x31545844, 0x35545844, 99};
        const u32 t = go(0xB2A070, w.renderer, {16 << r.below(6), 16 << r.below(6), r.below(5), formats[r.below(6)], anyFlags(r)});
        return sayAny(t) + sayLists(w.renderer) + fakeLog; });
    compare("makeCubeTexture", 0xB2A380, 60, [](Run& go, Random& r) { World w(r); failures = r.chance(30); const u32 t = go(0xB2A380, w.renderer, {16 << r.below(6), r.below(5), 21, anyFlags(r)}); return sayAny(t) + sayLists(w.renderer) + fakeLog; });
    compare("makeVolumeTexture", 0xB2A5A0, 60, [](Run& go, Random& r) { World w(r); failures = r.chance(30); const u32 t = go(0xB2A5A0, w.renderer, {16 << r.below(6), 8, 4, r.below(5), 21, anyFlags(r)}); return sayAny(t) + sayLists(w.renderer) + fakeLog; });
    compare("makeRenderTarget", 0xB2A7C0, 60, [](Run& go, Random& r) { World w(r); failures = r.chance(30); const u32 t = go(0xB2A7C0, w.renderer, {16 << r.below(6), 16 << r.below(6), 21, r.below(5)}); return say(*x32::gp<Surface>(t)) + sayLists(w.renderer) + fakeLog; });
}
Group g1("texture_objects", objects), g2("texture_living", living), g3("texture_files", files);
}  // namespace
