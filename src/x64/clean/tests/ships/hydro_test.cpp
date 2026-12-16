// hydro_test.cpp - own/ships/hydro.cpp against the exe on made-up ships (as tests/shiptest.cpp makes them): the four force functions of the controllers,
// the engine and the rudder. After each call every word of the ship, its controller, body, class and leaks is compared; numbers within a small tolerance.
// Groups: "hydro" (the exe's heel law: HEEL patch + WAVEROLL), "heel2" (HEEL2 on: only says whether it runs and gives numbers).
// Runs on the Ubuntu machine with the oracle (tests/ships/hydro_ub.sh).
#include "../writer/notes.h"
#include "../../own/ships/hydro.h"
#include <cmath>
#include <cstddef>
#include <sys/mman.h>

namespace ultra {                                                         // the settings of bsp_ultra.ini: the defaults here
int IniInt(const char*, const char*, int value) { return value; }
float IniFloat(const char*, const char*, float value) { return value; }
void IniString(const char*, const char*, const char* value, char* out, unsigned size) { std::snprintf(out, size, "%s", value); }
void Log(const char*, ...) {}
}

namespace {
using namespace test;
using test::u32; using test::u8; using test::u64;
constexpr u32 kGame = 0xE188A8, kSettings = 0xF8753C, kModifiers = 0xF88C30, kModifiersOn = 0xE0C978, kStep = 0xF876B0;
constexpr u32 kWeather = 0x109FF00, kClock = 0x7FFE0008;
constexpr u32 kWaterHeight = 0x78CF20, kYawRate = 0x811890, kModifierProduct = 0x8E6430, kIsComputerPlayer = 0x927F10;
constexpr u32 kFunctions[] = {0x9329C0, 0x937440, 0x936DC0, 0x937630, 0x92D300, 0x92E8C0};
const char* const kNames[] = {"waterForces", "torpedoBoatForces", "submarineForces", "landingShipForces", "drive", "applySteering"};

struct World {                                                             // one ship and what it needs; all of it is compared
    alignas(64) u8 ctrl[0x400], unit[0x1300], body[0x90], mot[0xC0], cls[0x880], elem[0x24 * 12];
    float rate[8], water[8], places[24];
    u8 pilot[0x100], leader[0x200];
};
struct Fixed { u32 table[0x60]; u8 game[0x2000], waves[0x10], settings[0x800], modifiers[0x100]; };
World* world;
Fixed* fixed;

u32 A(const void* p) { return addressOf(p); }
u32& U(u8* p, u32 o) { return *reinterpret_cast<u32*>(p + o); }
float& Fl(u8* p, u32 o) { return *reinterpret_cast<float*>(p + o); }
void vec(Random& r, u8* p, u32 o, float most) { for (int i = 0; i < 3; ++i) Fl(p, o + 4 * i) = r.number(-most, most); }

// ---- stand-ins for what both sides call and the test cannot give real data to
void isKind(Cpu& c) { leaveStub(c, 1, argument(c, 1) == x32::m32(c.ecx + 0x704) ? 0x77000001u : 0x77000000u); }
void health(Cpu& c) { leaveStubFloat(c, 0, x32::mf(c.ecx + 0x708)); }
void where(Cpu& c) { const u32 out = argument(c, 1); std::memset(x32::gp(out), 0, 12); leaveStub(c, 1, out); }
void waterHeight(Cpu& c) { leaveStubFloat(c, 2, x32::mf(c.ecx) * std::sin(floatArgument(c, 1) * 0.05f + floatArgument(c, 2) * 0.03f)); }
void modifierProduct(Cpu& c) { leaveStubFloat(c, 2, x32::mf(argument(c, 2) + 0x70C + (argument(c, 1) & 1) * 4)); }
void yawRate(Cpu& c) { leaveStubFloat(c, 1, floatArgument(c, 1) * x32::mf(c.ecx + 0x9DC) * 0.1f); }
void computerPlayer(Cpu& c) { leaveStub(c, 1, x32::m32(c.ecx + 4)); }

void tune(Random& r) {                                                     // the rules of the game and the sea
    float* g = reinterpret_cast<float*>(fixed->settings);
    for (int i = 0; i < 0x200; ++i) g[i] = r.number(0.1f, 2.0f);
    for (int m = 0; m < 3; ++m) g[(0x50C + 0x38 * m) / 4] = r.chance(33) ? 0.5f : r.chance(50) ? 1.0f : 2.0f;
    g[0x220 / 4] = r.number(0.01f, 0.2f); g[0x438 / 4] = r.number(1, 4); g[0x43C / 4] = r.number(1.1f, 2); g[0x444 / 4] = r.number(0, 0.2f); g[0x44C / 4] = r.number(0.3f, 0.7f);
    g[0x588 / 4] = r.number(0, 0.01f);
    x32::mf(kWeather) = r.chance(33) ? 0.0f : r.number(0, 400); x32::mf(kWeather + 4) = r.number(0, 3); x32::m8(kWeather + 8) = r.chance(50);
    x32::mf(A(fixed->waves)) = r.number(0, 5);
}
// kind 0 ship, 1 submarine, 2 torpedo boat
void makeShip(Random& r, int kind) {
    World& q = *world;
    std::memset(static_cast<void*>(&q), 0, sizeof q);
    u8 *c = q.ctrl, *u = q.unit, *b = q.body, *m = q.mot, *k = q.cls;
    U(c, 0x1C) = A(u); U(c, 0x2C) = A(b); U(b, 4) = A(m); U(u, 0x1018) = A(c); U(u, 0x538) = A(k); c[0x14] = r.chance(4); Fl(c, 0x80) = r.number(-1, 1);
    for (int i = 0; i < 6; ++i) Fl(c, 0x68 + 4 * i) = r.number(-9, 9);
    U(u, 0) = A(fixed->table); U(u, 0x704) = kind == 1 ? 8 : kind == 2 ? 0xE : 7; Fl(u, 0x708) = r.number(-0.1f, 1.1f); Fl(u, 0x70C) = r.number(0.5f, 1.5f); Fl(u, 0x710) = r.number(0.5f, 1.5f);
    u[0x5D] = r.chance(12); u[0x61] = r.chance(50);
    const float a = r.number(-3.2f, 3.2f), e = r.number(-0.2f, 0.2f), h = r.number(-0.3f, 0.3f), sa = std::sin(a), ca = std::cos(a), sb = std::sin(e), cb = std::cos(e), sc = std::sin(h), cc = std::cos(h);
    const float rows[9] = {ca * cc + sa * sb * sc, cb * sc, ca * sb * sc - sa * cc, sa * sb * cc - ca * sc, cb * cc, sa * sc + ca * sb * cc, sa * cb, -sb, ca * cb};
    std::memcpy(b + 8, rows, 36);
    Fl(b, 0x2C) = r.number(-9000, 9000); Fl(b, 0x30) = kind == 1 ? r.number(-60, 5) : r.number(-6, 6); Fl(b, 0x34) = r.number(-9000, 9000);
    u[0xC8] = 1; for (int i = 0; i < 3; ++i) std::memcpy(u + 0xCC + 16 * i, rows + 3 * i, 12); std::memcpy(u + 0xFC, b + 0x2C, 12);
    U(b, 0x50) = r.next() & 0xFF; vec(r, m, 0, r.chance(16) ? 0.4f : 20); vec(r, m, 0xC, r.chance(33) ? 0.05f : 0.6f); vec(r, m, 0x38, 500); vec(r, m, 0x44, 500);
    for (int i = 0; i < 3; ++i) Fl(m, 0x54 + 4 * i) = r.number(1e-9f, 1e-6f);
    Fl(u, 0x984) = r.chance(33) ? Fl(c, 0x80) : r.number(-1, 1); Fl(u, 0x9C0) = r.number(5, 20); Fl(u, 0x9DC) = r.number(0.5f, 2); Fl(u, 0x1088) = r.number(-0.8f, 0.8f);
    Fl(u, 0x1030) = r.chance(50) ? 0.0f : r.number(0, 1); Fl(u, 0x1038) = r.chance(50) ? 0.0f : r.number(0, 1); u[0x9E4] = r.chance(11);
    const int n = 1 + r.below(12);
    U(k, 0x52C) = A(q.elem); U(k, 0x530) = A(q.elem) + 0x24 * n; Fl(k, 0xB0) = kind == 2 ? r.number(20, 99) : r.number(800, 40000); Fl(k, 0xA0) = r.number(15, 250); Fl(k, 0xA4) = r.number(4, 35);
    Fl(k, 0x4F8) = r.number(0.5f, 2); Fl(k, 0x500) = r.number(8, 20); Fl(k, 0x504) = r.number(0.1f, 2); Fl(k, 0x508) = r.number(0.1f, 3);
    for (int i = 0; i < n; ++i) {
        u8* p = q.elem + 0x24 * i;
        const float keel = r.number(-9, -1), line = keel + r.number(0.5f, 8);
        Fl(p, 0) = r.number(1, 900); Fl(p, 4) = line; Fl(p, 8) = line + r.number(0.5f, 6); Fl(p, 0xC) = keel; Fl(p, 0x18) = r.number(-15, 15); Fl(p, 0x1C) = r.chance(50) ? 0.0f : keel; Fl(p, 0x20) = r.number(-110, 110);
    }
    u8* l = u + 0x10D4;
    const int leaks = r.chance(50) ? 0 : 1 + r.below(8);
    U(l, 0x10) = A(u); U(l, 0x14) = leaks; U(l, 0x18) = A(q.rate); U(l, 0x1C) = A(q.water); U(l, 0x20) = A(q.places); Fl(l, 8) = r.number(0.2f, 2); Fl(l, 0xC) = r.number(5, 500); l[0x24] = r.chance(50);
    Fl(l, 0x28) = leaks ? r.number(0, 60) : 0.0f;
    for (int i = 0; i < leaks; ++i) { q.rate[i] = r.chance(20) ? 0.0005f : r.number(0, 3); q.water[i] = r.chance(33) ? 0.0f : r.number(0, 30); vec(r, reinterpret_cast<u8*>(q.places), 12 * i, 40); }
    // submarine: depth levels, the ground, the pilot
    Fl(c, 0x398) = r.number(-0.3f, 0.3f); u[0x1189] = 0;
    Fl(u, 0x1200) = r.number(-1, 1); Fl(u, 0x1204) = r.number(-14, -8); Fl(u, 0x1208) = r.number(-35, -20); Fl(u, 0x120C) = r.number(-70, -50); U(u, 0x1268) = r.below(4);
    Fl(u, 0x123C) = r.number(-60, 5); Fl(u, 0x1240) = r.number(0, 4); Fl(u, 0x1244) = r.number(0, 4); Fl(u, 0x1270) = r.number(-2, 2); Fl(u, 0x1274) = r.number(-1, 1);
    u[0x1278] = r.chance(50); u[0x126C] = r.chance(25); u[0x1281] = r.chance(25); U(u, 0x97C) = r.below(9);
    Fl(k, 0x510) = r.chance(50) ? 0.0f : 1.0f; Fl(k, 0x514) = r.chance(50) ? 0.0f : 1.0f; Fl(k, 0x824) = r.number(0.1f, 1); Fl(k, 0x82C) = r.number(1, 8); Fl(k, 0x830) = r.number(0.5f, 3); Fl(k, 0x834) = r.number(0.5f, 3);
    if (r.chance(50)) { U(u, 0x740) = A(q.pilot); U(q.pilot, 0x50) = A(q.leader); U(q.leader, 0x1B0) = r.chance(50) ? 8 : 3; U(q.leader, 4) = r.chance(50); }
}
void setUp() {
    static bool done = false;
    fixed = fresh<Fixed>();                                                // the heap starts the same for every case: so do these places
    world = fresh<World>();
    worldFirst = A(world); worldEnd = A(world + 1);
    if (!done) {
        done = true;
        x32::set_fn(kWaterHeight, waterHeight, "test"); x32::set_fn(kYawRate, yawRate, "test"); x32::set_fn(kModifierProduct, modifierProduct, "test");
        x32::set_fn(kIsComputerPlayer, computerPlayer, "test");
        for (u32 f : {kWaterHeight, kYawRate, kModifierProduct, kIsComputerPlayer}) keepStandIn(f);
    }
    static const u32 kindAt = addressFor(isKind), healthAt = addressFor(health), whereAt = addressFor(where);
    static const bool clock = (mmap(reinterpret_cast<void*>(static_cast<uintptr_t>(kClock & ~0xFFFu)), 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0), true);   // the oracle may not have the page
    (void)clock;
    fixed->table[0x5C / 4] = kindAt; fixed->table[0x110 / 4] = healthAt; fixed->table[0x34 / 4] = whereAt;
    x32::m32(kGame) = A(fixed->game); U(fixed->game, 0x19F0) = A(fixed->waves); x32::m32(kModifiers) = A(fixed->modifiers); x32::m32(kSettings) = A(fixed->settings);
}

// every word of the world: numbers with a tolerance, the rest exactly
std::string words(const void* from, u32 bytes) {
    std::string s;
    const u32* w = static_cast<const u32*>(from);
    for (u32 i = 0; i < bytes / 4; ++i) {
        const u32 v = w[i], size = v & 0x7FFFFFFF;
        if (size >= 0x00800000 && size < 0x7F800000) s += about(std::bit_cast<float>(v));
        else s += say("%X ", v);
    }
    return s;
}
// the force and the torque of the body are sums of large parts that cancel: compared as a size and a direction
std::string vector(const float* v) {
    const float size = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (!(size > 0.0f)) return words(v, 12);
    return "|" + about(size) + "| " + about(v[0] / size) + about(v[1] / size) + about(v[2] / size);
}
std::string everything() {
    const u8* const at = reinterpret_cast<const u8*>(world);
    const u32 force = static_cast<u32>(offsetof(World, mot)) + 0x38, after = force + 24;
    return words(at, force) + vector(reinterpret_cast<const float*>(at + force)) + vector(reinterpret_cast<const float*>(at + force + 12)) + words(at + after, sizeof(World) - after);
}
std::string runOne(Run& run, Random& r, int f) {
    setUp();
    tune(r);
    const int kind = f == 1 ? 2 : f == 2 ? 1 : r.below(3);
    makeShip(r, kind);
    x32::m32(kStep) = 1000 + r.below(1000);
    x32::m8(kModifiersOn) = r.chance(50); U(fixed->modifiers, 0xB8) = r.chance(50); U(fixed->modifiers, 0xC4) = r.chance(50);
    // the clock of WAVEROLL, the same on both sides. Kept below 2e10 (half an hour of 100 ns): with x87 at 24 bits the exe rounds clock x rate to a float, and the
    // angle of a later clock has a step of 1/16 rad and more (a day: 1/128); ours computes it in double. Behind that rounding there is no other difference (tested).
    *x32::gp<u64>(kClock) = 0x01234567ull * (1 + r.below(1000));
    if (f == 3) world->unit[0x1189] = r.chance(50);
    const float a = f < 4 ? (r.chance(7) ? 0.3f : 0.05f) : r.number(-1, 1) * (f == 4 ? 20.0f : 1.0f);
    if (f < 4) run(kFunctions[f], A(world->ctrl), {a});
    else run(kFunctions[f], A(world->ctrl), {a, 0.05f});
    return everything();
}

void hydro() {
    ships::hydro::setHeelLawForTest({std::getenv("MUTATE") != nullptr, false});    // MUTATE=1: ours with HEEL2, the test must see it
    closeness = std::getenv("CLOSE") ? static_cast<float>(std::atof(std::getenv("CLOSE"))) : 1e-3f;
    const int rounds = std::getenv("ROUNDS") ? std::atoi(std::getenv("ROUNDS")) : 400;
    for (int f = 0; f < 6; ++f) compare(kNames[f], kFunctions[f], rounds, [f](Run& run, Random& r) { return runOne(run, r, f); });
}
// HEEL2: another law than the exe's; it must run and give numbers. Compared: everything but the torque of the body
void heel2() {
    ships::hydro::setHeelLawForTest({true, true});
    closeness = 1e-3f;
    const int rounds = std::getenv("ROUNDS") ? std::atoi(std::getenv("ROUNDS")) : 400;
    for (int f = 0; f < 4; ++f)
        compare(kNames[f], kFunctions[f], rounds, [f](Run& run, Random& r) {
            runOne(run, r, f);
            const bool isNumber = std::isfinite(Fl(world->mot, 0x44)) && std::isfinite(Fl(world->mot, 0x48)) && std::isfinite(Fl(world->mot, 0x4C));
            Fl(world->mot, 0x44) = Fl(world->mot, 0x48) = Fl(world->mot, 0x4C) = 0.0f;   // the torque: HEEL2 against the exe's HEEL
            return everything() + (run.own && !isNumber ? "HEEL2 gave no number" : "");
        });
}
// ---- replay of a recording of the game (shipphys shadow mode, laptop 08/12: shiptrace.bin, MOD\migrate\physics\verify\replay_trace.py reads the same):
// each record holds what 0x9329C0 read (BspsHydroIn, 4028 bytes), the water heights it was given, and what the game's own code wrote. Both the exe and ours
// run on the record and must give what the game gave. TRACE=file, a part of the recording made by tools of lane E (every n-th record).
struct Record { u32 cw; const u8* in; const float* heights; u32 samples; const float *forceBefore, *torqueBefore, *forceAfter, *torqueAfter, *scratch; u8 hasWater; float waterSum, leakSum;
                const float *rates, *water; };
std::vector<Record> records() {
    static std::vector<u8> bytes;
    std::vector<Record> out;
    const char* path = std::getenv("TRACE");
    if (FILE* f = path ? std::fopen(path, "rb") : nullptr) { std::fseek(f, 0, SEEK_END); bytes.resize(static_cast<size_t>(std::ftell(f))); std::fseek(f, 0, SEEK_SET); std::fread(bytes.data(), 1, bytes.size(), f); std::fclose(f); }
    for (size_t o = 0; o + 30 <= bytes.size();) {
        const u8* h = &bytes[o];
        if (std::memcmp(h, "SHTR", 4) != 0 || *reinterpret_cast<const u32*>(h + 26) != 4028) break;
        Record r{};
        r.cw = *reinterpret_cast<const u16*>(h + 16);
        r.in = h + 30;
        const u8* p = r.in + 4028;
        r.samples = *reinterpret_cast<const u32*>(p); p += 4;
        r.heights = reinterpret_cast<const float*>(p); p += 12 * r.samples;
        r.forceBefore = reinterpret_cast<const float*>(p); r.torqueBefore = r.forceBefore + 3; r.forceAfter = r.forceBefore + 6; r.torqueAfter = r.forceBefore + 9; p += 48;
        r.scratch = reinterpret_cast<const float*>(p); p += 24;
        r.hasWater = *p++; std::memcpy(&r.waterSum, p, 4); std::memcpy(&r.leakSum, p + 4, 4); p += 8;
        const u32 leaks = *reinterpret_cast<const u32*>(r.in + 2644);
        r.rates = reinterpret_cast<const float*>(p); r.water = r.rates + leaks; p += 8 * leaks + 4;
        out.push_back(r);
        o = static_cast<size_t>(p - bytes.data());
    }
    return out;
}
struct Replay { alignas(64) u8 area[0x8400]; u8 unit[0x1300], body[0x90], mot[0xC0], cls[0x880], elem[0x24 * 64]; float rate[64], water[64], places[192]; };
const float* replayHeights; u32 replayNext;
void replayWater(Cpu& c) { leaveStubFloat(c, 2, replayHeights[replayNext++]); }
std::string near(const char* what, float mine, float game, float scale) {
    return std::fabs(mine - game) <= 1e-3f * std::max({std::fabs(game), scale, 1e-3f}) ? std::string() : say("%s %g game %g; ", what, mine, game);
}
std::string nearVector(const char* what, const float* mine, const float* game) {
    const float size = std::sqrt(game[0] * game[0] + game[1] * game[1] + game[2] * game[2]);
    std::string s;
    for (int k = 0; k < 3; ++k) s += near(what, mine[k], game[k], size);
    return s;
}
std::string replayOnce(Run& run, const Record& rec, u64 later);
void replay() {
    static const std::vector<Record> all = records();
    if (all.empty()) { std::printf("replay: no records (TRACE=file)\n"); return; }
    ships::hydro::setHeelLawForTest({false, false});
    static int calls;
    calls = 0;
    compare("waterForces replay", 0x9329C0, static_cast<int>(all.size()), [](Run& run, Random&) {
        const Record& rec = all[static_cast<size_t>(calls++ / 2)];
        std::string s = replayOnce(run, rec, 0);
        // the game read the clock of WAVEROLL a little after the recording took it: try a later clock (1 ms steps, up to 60 ms)
        for (u64 ms = 1; !s.empty() && ms <= 60 && std::getenv("LATER"); ++ms) if (replayOnce(run, rec, ms * 10000).empty()) s = say("CLOCK +%d ms ", static_cast<int>(ms));
        if (!s.empty() && std::getenv("EACH")) std::printf("  %s record %d: %s\n", run.own ? "ours" : "exe ", calls / 2, s.c_str());
        return s.empty() ? std::string("as the game") : s.rfind("CLOCK", 0) == 0 ? s : "not as the game: " + s;
    });
    x32::set_fn(kWaterHeight, waterHeight, "test");
}
std::string replayOnce(Run& run, const Record& rec, u64 later) {
        setUp();
        x32::set_fn(kWaterHeight, replayWater, "test");
        Replay& q = *fresh<Replay>();
        const u8* in = rec.in;
        const auto F = [&](u32 o) { float v; std::memcpy(&v, in + o, 4); return v; };
        const u32 phase = *reinterpret_cast<const u32*>(in + 4024);
        u8* const ctrl = reinterpret_cast<u8*>((reinterpret_cast<uintptr_t>(q.area) + 0x3FFF & ~uintptr_t{0x3FFF}) + 64 * phase);
        u8 *u = q.unit, *b = q.body, *m = q.mot, *k = q.cls;
        U(ctrl, 0x1C) = A(u); U(ctrl, 0x2C) = A(b); U(b, 4) = A(m); U(u, 0x1018) = A(ctrl); U(u, 0x538) = A(k); ctrl[0x14] = in[4]; u[0x5D] = in[5];
        U(u, 0) = A(fixed->table); U(u, 0x704) = in[6] ? 8 : 7; std::memcpy(u + 0x708, in + 192, 4);
        std::memcpy(fixed->settings + 0x4E0, in + 8, 168); std::memcpy(fixed->settings + 0x404, in + 176, 4);
        std::memcpy(k + 0xB0, in + 180, 4); std::memcpy(k + 0xA0, in + 184, 4); std::memcpy(k + 0xA4, in + 188, 4);
        u[0xC8] = 1; for (int i = 0; i < 4; ++i) std::memcpy(u + 0xCC + 16 * i, in + 196 + 12 * i, 12);
        std::memcpy(b + 8, in + 244, 48); std::memcpy(m, in + 292, 24); std::memcpy(m + 0x38, rec.forceBefore, 12); std::memcpy(m + 0x44, rec.torqueBefore, 12);
        const u32 n = *reinterpret_cast<const u32*>(in + 316);
        std::memcpy(q.elem, in + 320, 0x24 * n); U(k, 0x52C) = A(q.elem); U(k, 0x530) = A(q.elem) + 0x24 * n;
        u8* l = u + 0x10D4;
        const u32 leaks = *reinterpret_cast<const u32*>(in + 2644);
        std::memcpy(l + 8, in + 2624, 8); l[0x24] = in[2632]; std::memcpy(l + 0x28, in + 2636, 8); U(l, 0x14) = leaks; U(l, 0x10) = A(u);
        std::memcpy(q.rate, in + 2648, 4 * leaks); std::memcpy(q.water, in + 2904, 4 * leaks); std::memcpy(q.places, in + 3160, 12 * leaks);
        U(l, 0x18) = A(q.rate); U(l, 0x1C) = A(q.water); U(l, 0x20) = A(q.places);
        x32::m8(kWeather + 8) = in[3930]; std::memcpy(x32::gp(kWeather), in + 4008, 8); std::memcpy(x32::gp(kClock), in + 4016, 8); *x32::gp<u64>(kClock) += later;
        replayHeights = rec.heights; replayNext = 0;
        x32::m32(kStep) = 1000;
        run(0x9329C0, A(ctrl), {F(0)});
        float force[3], torque[3], gameForce[3], gameTorque[3];
        for (int i = 0; i < 3; ++i) {
            force[i] = Fl(m, 0x38 + 4 * i) - rec.forceBefore[i]; torque[i] = Fl(m, 0x44 + 4 * i) - rec.torqueBefore[i];
            gameForce[i] = rec.forceAfter[i] - rec.forceBefore[i]; gameTorque[i] = rec.torqueAfter[i] - rec.torqueBefore[i];
        }
        std::string s = nearVector("force", force, gameForce) + nearVector("torque", torque, gameTorque);
        if (!s.empty() && std::getenv("EACH")) s += say("[torque %g %g %g game %g %g %g; force %g %g %g; n %u sub %u wave %g chop %g rain %u cw %X dt %g] ", torque[0], torque[1], torque[2], gameTorque[0], gameTorque[1], gameTorque[2],
                                                    gameForce[0], gameForce[1], gameForce[2], n, in[6], F(4008), F(4012), in[3930], rec.cw, F(0));
        for (int i = 0; i < 6; ++i) s += near("scratch", Fl(ctrl, 0x68 + 4 * i), rec.scratch[i], 1.0f);
        s += near("water", Fl(l, 0x28), rec.waterSum, 1e-3f) + near("leak", Fl(l, 0x2C), rec.leakSum, 1e-3f) + (l[0x24] != rec.hasWater ? "has water; " : "");
        for (u32 i = 0; i < leaks; ++i) s += near("leak rate", q.rate[i], rec.rates[i], 1e-4f) + near("leak water", q.water[i], rec.water[i], 1e-4f);
        return s;
}
const Group g1("hydro", hydro), g2("heel2", heel2), g3("replay", replay);
}  // namespace
