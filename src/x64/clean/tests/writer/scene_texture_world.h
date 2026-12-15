// scene_texture_world.h - a made-up Direct3D, file system and renderer for the texture tests. They write down every call; objects are named in the order they are made.
#pragma once
#include "fakes.h"
#include "../../own/scene/textures.h"
#include <map>

namespace test {
#define FAKE [](const FakeArguments& a) -> u32
constexpr u32 kRendererAt = 0xF8D394, kFilesAt = 0x109CEEC;
inline std::map<u32, std::string> names;
inline std::string nameOf(u32 address) { if (!address) return "-"; const auto i = names.find(address); return i == names.end() ? "?" : i->second; }
inline std::string text(u32 string) { return string ? std::string(x32::gp<String>(string)->view()) : "null"; }
inline OwnedString& keep(const std::string& t) { auto* s = fresh<OwnedString>(); s->construct(t); return *s; }
template <class T = u32> T plain(u32 function, Word self, std::initializer_list<Word> arguments = {}) {                          // the game's own version, for both sides
    Run run{false, 0, 0.0};
    return resultOf<T>(run(function, self, arguments));
}

// ---- a made-up Direct3D object: every kind has its own table
struct Thing { u32 table; s32 users; s32 width, height, depth, levels; u32 format; };
inline int serial, failures;                                              // the next failures creations fail
inline PictureInfo picture;
struct MadeUp { u32 flat, cube, volume, surface, device, file, counted; };
inline MadeUp tables;
inline Thing* thing(u32 table, const char* kind) {
    auto* t = fresh<Thing>();
    *t = {table, 1, 64, 32, 8, 5, 21};
    names[addressOf(t)] = kind + std::to_string(++serial);
    return t;
}
template <int POP, class F> void slot(u32 table, int i, F f) { x32::m32(table + 4 * static_cast<u32>(i)) = fakeAddress<POP>(f); }
inline u32 made(u32 out, u32 table, const char* kind, u32 w, u32 h, u32 d, u32 levels, u32 format) {
    if (failures > 0) { --failures; note("fails "); return 0x8876086A; }
    Thing* t = thing(table, kind);
    *t = {table, 1, static_cast<s32>(w), static_cast<s32>(h), static_cast<s32>(d), static_cast<s32>(levels), format};
    x32::m32(out) = addressOf(t);
    return 0;
}
#define THING x32::gp<Thing>(a[0])
inline u32 describeFlat(const FakeArguments& a) {
    const u32 v[] = {THING->format, 3, 0, 1, 0, 0, static_cast<u32>(THING->width), static_cast<u32>(THING->height)};
    std::memcpy(x32::gp<u32>(a[2]), v, sizeof v);
    return 0;
}
inline void common(u32 table) {
    slot<1>(table, 1, FAKE { ++THING->users; return 1; });
    slot<1>(table, 2, FAKE { if (--THING->users == 0) note("end " + nameOf(a[0]) + " "); return 0; });
    slot<1>(table, 13, FAKE { return static_cast<u32>(THING->levels); });
}
inline void makeTables() {
    auto table = [] { return addressOf(fresh<u32>(64)); };
    tables = {table(), table(), table(), table(), table(), table(), table()};
    common(tables.flat);
    common(tables.cube);
    common(tables.volume);
    common(tables.surface);
    slot<3>(tables.flat, 17, FAKE { return describeFlat(a); });
    slot<3>(tables.cube, 17, FAKE { return describeFlat(a); });
    slot<3>(tables.volume, 17, FAKE {
        const u32 v[] = {THING->format, 4, 0, 1, static_cast<u32>(THING->width), static_cast<u32>(THING->height), static_cast<u32>(THING->depth)};
        std::memcpy(x32::gp<u32>(a[2]), v, sizeof v);
        return 0; });
    slot<2>(tables.surface, 12, FAKE {
        const u32 v[] = {THING->format, 1, 0, 1, 2, 0, static_cast<u32>(THING->width), static_cast<u32>(THING->height)};
        std::memcpy(x32::gp<u32>(a[1]), v, sizeof v);
        return 0; });
    slot<3>(tables.flat, 18, FAKE { note(say("level %d of ", a[1]) + nameOf(a[0]) + " "); x32::m32(a[2]) = addressOf(thing(tables.surface, "surface")); return 0; });
    slot<4>(tables.cube, 18, FAKE { note(say("face %d level %d of ", a[1], a[2]) + nameOf(a[0]) + " "); x32::m32(a[3]) = addressOf(thing(tables.surface, "surface")); return 0; });
    for (u32 t : {tables.flat, tables.volume}) {
        slot<5>(t, 19, FAKE { note(say("lock %X %X %X %X ", a[1], a[2], a[3], a[4])); return 0; });
        slot<2>(t, 20, FAKE { note(say("unlock %X ", a[1])); return 0; });
    }
    slot<9>(tables.device, 23, FAKE { note(say("flat %d %d levels %d usage %X format %X pool %d %d ", a[1], a[2], a[3], a[4], a[5], a[6], a[8])); return made(a[7], tables.flat, "flat", a[1], a[2], 1, a[3], a[5]); });
    slot<10>(tables.device, 24, FAKE { note(say("volume %d %d %d levels %d usage %X format %X pool %d %d ", a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[9])); return made(a[8], tables.volume, "volume", a[1], a[2], a[3], a[4], a[6]); });
    slot<8>(tables.device, 25, FAKE { note(say("cube %d levels %d usage %X format %X pool %d %d ", a[1], a[2], a[3], a[4], a[5], a[7])); return made(a[6], tables.cube, "cube", a[1], a[1], 1, a[2], a[4]); });
    slot<9>(tables.device, 28, FAKE { note(say("target %d %d format %X multi %d %d %d %d ", a[1], a[2], a[3], a[4], a[5], a[6], a[8])); return made(a[7], tables.surface, "target", a[1], a[2], 1, 1, a[3]); });
    slot<9>(tables.device, 29, FAKE { note(say("depth %d %d format %X multi %d %d %d %d ", a[1], a[2], a[3], a[4], a[5], a[6], a[8])); return made(a[7], tables.surface, "depth", a[1], a[2], 1, 1, a[3]); });
    slot<0>(tables.counted, 0, FAKE { note("gone " + nameOf(a.self()) + " "); return 0; });
    slot<0>(tables.counted, 3, FAKE { return x32::m32(a.self() + 8); });
    slot<0>(tables.counted, 12, FAKE { (void)a; return 5000; });
    slot<0>(tables.file, 0, FAKE { (void)a; return 0; });
    slot<1>(tables.file, 1, FAKE { note(say("closed %d ", a[0])); return 0; });
    slot<0>(tables.file, 6, FAKE { return x32::m32(a.self() + 8); });
    slot<0>(tables.file, 12, FAKE { (void)a; return 5000; });
}
// something with a count of users; number = what it answers for its size
inline u32 counted(const char* kind, u32 number = 0) {
    u32* c = fresh<u32>(8);
    c[0] = tables.counted; c[1] = 1; c[2] = number;
    names[addressOf(c)] = kind + std::to_string(++serial);
    return addressOf(c);
}

struct World {
    Fakes fakes;
    u32 renderer;
    explicit World(Random& r) {
        names.clear(); serial = 0; failures = 0; fakeLog.clear();
        makeTables();
        u32* box = fresh<u32>(0x2000 / 4);
        renderer = addressOf(box);
        const u32 table = addressOf(fresh<u32>(64));
        box[0] = table;
        box[0x1A10 / 4] = addressOf(thing(tables.device, "device"));
        box[0x1D84 / 4] = static_cast<u32>(r.below(3));
        x32::m32(kRendererAt) = renderer;
        global<u8>(0x108D6DC) = r.chance(50);
        slot<2>(table, 25, FAKE { note("load " + text(a[0]) + say(" %d ", a[1])); return counted("picture"); });
        slot<1>(table, 27, FAKE { note("forget " + text(a[0]) + " "); return 0; });
        u32* files = fresh<u32>(4);
        files[0] = addressOf(fresh<u32>(64));
        x32::m32(kFilesAt) = addressOf(files);
        slot<2>(files[0], 1, FAKE {
            note("open " + text(a[0]) + say(" %d ", a[1]));
            u32* f = fresh<u32>(8);
            f[0] = tables.file; f[1] = 1; f[2] = text(a[0]).find("missing") == std::string::npos;
            return addressOf(f); });
        fakes.replace<0>(0xBEF750, FAKE { (void)a; u32* f = fresh<u32>(8); f[0] = tables.file; f[1] = 1; names[addressOf(f)] = "memory"; return addressOf(f); });
        fakes.replace<0>(0xBEF610, FAKE { (void)a; return 0x1234; });
        fakes.replace<3>(0xC2DFEC, FAKE { std::memcpy(x32::gp<u32>(a[2]), &picture, sizeof picture); return 0; });
        fakes.replace<15>(0xC2DFE6, FAKE {
            note("make flat ");
            for (int i = 1; i <= 13; ++i) note(say("%X ", a[i]));
            const u32 w = static_cast<s32>(a[3]) > 0 ? a[3] : static_cast<u32>(picture.width), h = static_cast<s32>(a[4]) > 0 ? a[4] : static_cast<u32>(picture.height);
            return made(a[14], tables.flat, "flat", w, h, 1, a[5], a[7] ? a[7] : 77); });
        fakes.replace<4>(0xC2DFE0, FAKE { note(say("make cube %X %X ", a[1], a[2])); return made(a[3], tables.cube, "cube", picture.width, picture.width, 1, picture.levels, picture.format); });
        fakes.replace<4>(0xC2DFDA, FAKE { note(say("make volume %X %X ", a[1], a[2])); return made(a[3], tables.volume, "volume", picture.width, picture.height, picture.depth, picture.levels, picture.format); });
        fakes.replace<4>(0xC2DFFE, FAKE { note(std::string("save ") + x32::gp<char>(a[0]) + say(" %d ", a[1]) + nameOf(a[2]) + say(" %d ", a[3])); return 0; });
        fakes.replace<5>(0xC2DFF8, FAKE { note(std::string("save ") + x32::gp<char>(a[0]) + say(" %d ", a[1]) + nameOf(a[2]) + say(" %d %d ", a[3], a[4])); return 0; });
        fakes.replace<0>(0xB29670, FAKE { (void)a; note("new device "); return 0; });
        fakes.replace<1>(0xB27D40, FAKE { (void)a; note("unregister "); return 0; });
        fakes.replace<1>(0xB27D60, FAKE { (void)a; note("unregister surface "); return 0; });
        fakes.replace<0>(0xBECCD0, FAKE { (void)a; return 0; });
        fakes.replace<0>(0x4254B0, FAKE { (void)a; return 0; });
        fakes.replace<1>(0xBDF4C0, FAKE {                                 // finds "x" as "folder/x", nothing with "missing"
            String* s = x32::gp<String>(a[0]);
            const std::string was(s->view());
            if (was.find("missing") != std::string::npos) return 0;
            if (was.find("folder/") == std::string::npos) s->assign("folder/" + was);
            return 1; });
        fakes.replace<2>(0xBDD340, FAKE { for (u32 i = 0; i < 5; ++i) x32::m32(a[0] + 4 * i) = i + static_cast<u32>(text(a[1]).size()); return a[0]; });
    }
};
inline FlatTexture* flat(Random& r, u32 flags) {
    const u32 h = addressOf(thing(tables.flat, "flat"));
    return plain<FlatTexture*>(0xB3F930, fresh<FlatTexture>(), {&keep("folder/ship.dds"), h, r.below(100), r.below(100), flags});
}
}  // namespace test
