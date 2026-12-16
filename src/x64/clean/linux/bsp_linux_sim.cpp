// bsp_linux_sim.cpp - the Linux test host, pilot (16.12.2026, MOD\docs\LINUX_TEST_HOST.md): whole ticks of ships from the game's real data, on Ubuntu, with g++.
//
//   Data   : scripts\datatables\autoload\vehicleclasses.lua and shipglobals.lua, read with the real Lua 5.1 (linux/assets.cpp), put where the game's own
//            readers put them (class: 0x960230 / 0x831840; settings: the key map of 0x83B5E0, linux/settings_keys.py). No capture, no made-up classes.
//   Code   : own/physics (the engine: world, bodies, step), own/ships/hydro.cpp (water forces 0x9329C0 / 0x937440 / 0x936DC0 / 0x937630, drive 0x92D300, rudder 0x92E8C0) and own/ships/helm.cpp,
//            the same files as the Windows build. What they still call in the exe runs as the translated exe (fn_ora, native g++ code, no emulator).
//   Oracle : the same N ticks run twice from the same start, once with the exe's functions, once with ours (tests/writer/harness.cpp), x87 at 24 and 53 bits.
//            Per tick: place, heading, speed, spin, rudder. Graded by the tolerance rules: ULP-level / 1e-3 / behaviour (15 %) / FAIL.
//   Shims  : the ini (defaults), the sea (flat or a swell, the same on both sides), the clock,
//            three virtual functions of the unit (kind, health, place), body inertia (box), the hull points (box profile from the class numbers instead of the model's hull).
//
//   ./sim ships [CLASS]       fixed levers;  ./sim captain [CLASS]  the computer's captain drives a route (TICKS default 2400 = 2 min)
//          env: GAME=<scripts folder>, KEYS=<settings_keys.tsv>, TICKS=600, DT=0.05, SWELL=0 (metres), HEEL2=1 (our heel law), STUB_YAW=1 (crude yaw stand-in), YAW_CAVE=1 (the translated RUDDER cave)
#include "../tests/writer/notes.h"
#include "../tests/writer/physics_world.h"
#include "../own/ships/hydro.h"
#include "assets.h"
#include "hull_lines.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <sys/mman.h>

namespace ultra {                                                         // shim: bsp_ultra.ini -> the defaults the code gives
int IniInt(const char*, const char*, int value) { return value; }
float IniFloat(const char*, const char*, float value) { return value; }
void IniString(const char*, const char*, const char* value, char* out, unsigned size) { std::snprintf(out, size, "%s", value); }
void Log(const char*, ...) {}
}

// K3 direct calls (own/shared/k3_direct.h): targets without C++ in this host go to the translated exe (o/k3_exe.cpp, made by linux_sim.mk);
// the call counter of boot\count_calls.txt (clean/count_calls.cpp, Windows boot) is never on here
namespace x32 { bool k3_counting = false; void k3_count(u32) {} }

namespace {
using namespace test;
using test::u32; using test::u8; using test::u64;
constexpr u32 kTopSpeed = 0x80FC30;
constexpr u32 kGame = 0xE188A8, kSettings = 0xF8753C, kModifiers = 0xF88C30, kModifiersOn = 0xE0C978, kStep = 0xF876B0;
constexpr u32 kWeather = 0x109FF00, kClock = 0x7FFE0008;                 // weather: wave height, choppiness, rain; clock: KUSER_SHARED_DATA (Windows)
constexpr u32 kWaterHeight = 0x78CF20, kYawRate = 0x811890, kModifierProduct = 0x8E6430, kIsComputerPlayer = 0x927F10;
constexpr u32 kWaterForces = 0x9329C0, kBoatForces = 0x937440, kSubForces = 0x936DC0, kLandingForces = 0x937630, kDrive = 0x92D300, kSteer = 0x92E8C0;
constexpr int kMostElements = 128;
constexpr u32 kCreateBody = 0xC5D580, kSimulate = 0xC5C540;
constexpr u32 kDeriveTurn = 0x828F20, kConstructHelm = 0x812D40, kStepHelm = 0x813020, kCaptainDrive = 0x9F3F80;   // class finish, helm, the captain's last step
constexpr u32 kHelm = 0x838, kHelmThrottle = 0x980, kHelmRudder = 0x984;                // physics: own/physics/world.cpp (ours) or the translated exe

struct ShipWorld {                                                         // one ship: controller, unit, body, motion, class, hull points, leaks
    alignas(64) u8 ctrl[0x400], unit[0x1300], body[0x90], mot[0xC0], cls[0x880], elem[0x24 * kMostElements];
    float rate[8], water[8], places[24];
};
struct Fixed { u32 table[0x60]; u8 game[0x2000], waves[0x100], settings[0x800], modifiers[0x200]; };
ShipWorld* world;
game::physics::World* physicsWorld;
Fixed* fixed;
std::vector<linuxhost::ShipClassData> classes;
std::vector<linuxhost::SettingValue> rules;
float swell = 0.0f;
game::physics::BodyDescription* bodyDescription;

u32 A(const void* p) { return addressOf(p); }
u32& U(u8* p, u32 o) { return *reinterpret_cast<u32*>(p + o); }
float& Fl(u8* p, u32 o) { return *reinterpret_cast<float*>(p + o); }
u8& U8(u8* p, u32 o) { return p[o]; }
const char* env(const char* name, const char* otherwise) { const char* v = std::getenv(name); return v && *v ? v : otherwise; }

// ---- shims for what both sides call
void isKind(Cpu& c) { leaveStub(c, 1, argument(c, 1) == x32::m32(c.ecx + 0x704) ? 0x77000001u : 0x77000000u); }        // unit vtable +0x5C
void health(Cpu& c) { leaveStubFloat(c, 0, x32::mf(c.ecx + 0x708)); }                                                     // unit vtable +0x110
// unit vtable +0x34 velocityOf(Vec3* out): a ship's is its physics body's (controller +1018h -> body +2Ch -> motion +4 -> speed); a target made by
// a test keeps its own at +3E0h
void velocity(Cpu& c) {
    const u32 out = argument(c, 1), controller = x32::m32(c.ecx + 0x1018);
    const u32 from = controller ? x32::m32(x32::m32(controller + 0x2C) + 4) : c.ecx + 0x3E0;
    std::memcpy(x32::gp(out), x32::gp(from), 12);
    leaveStub(c, 1, out);
}
void waterHeight(Cpu& c) {                                                 // sea::waveHeight 0x78CF20: flat sea, or one long swell
    const float x = floatArgument(c, 1), z = floatArgument(c, 2);
    leaveStubFloat(c, 2, swell * std::sin(x * 0.031f + z * 0.017f));
}
// a call from a stand-in into the translated exe, on the same guest stack (as Run::operator() does it)
}  // namespace
namespace ori { x32::Fn* slot_of(x32::u32 va); }
namespace {
double callExe(Cpu& c, u32 function, u32 self, std::initializer_list<u32> arguments) {
    const Cpu before = c;
    c.esp -= 4 + 4 * static_cast<u32>(arguments.size());
    u32 at = c.esp;
    x32::m32(at) = 0x0FFF0000;
    for (u32 a : arguments) x32::m32(at += 4) = a;
    c.ecx = self;
    (*ori::slot_of(function))(c);                                              // what stands there now: ours on our side (harness putOurs), else the exe
    const double result = ((c.top - before.top) & 7) ? c.st[c.top & 7] : 0.0;
    c.esp = before.esp; c.top = before.top; c.ebx = before.ebx; c.esi = before.esi; c.edi = before.edi; c.ebp = before.ebp;
    return result;
}
u32 bits(float f) { return std::bit_cast<u32>(f); }
// ---- the sea of a mission (SEA=<scene>, default the staged bsm_01): the game's own wave spectrum and wave field, so that 0x78CF20 runs as in the
// game: Environment (+A8h field) -> sampleHeight 0x78C890 (field: +24h scale, +B4h 1/patch, +BCh spectrum, +F9h simple) -> sampleGrid 0xB960C0, times
// coverage 0xB9CF50 (+620h list, none: open sea). The spectrum is built and moved by the exe on both sides (construct 0xB97100, setAmplitude 0xB96C50,
// setWind 0xB96C10, advance 0xB95D30 every 10 ticks); what ships ask (sampleHeight, sampleGrid, coverage) is compared. Numbers of the scene's
// "g_Ocean"/"Waves" block taken by name: WaveHeight -> amplitude, WindDirection (half turns) and WindSpeed -> wind, HeightScale -> scale,
// LayerScale -> patch size, TimeScale -> time rate. SEA=flat or SWELL=<m>: the old stand-in (no sea code runs).
struct SeaNumbers { bool real = false; float waveHeight = 0, windDirection = 0, windSpeed = 0, heightScale = 1, layerScale = 125, timeScale = 1; } sea;
constexpr u32 kSpectrumConstruct = 0xB97100, kSpectrumAmplitude = 0xB96C50, kSpectrumWind = 0xB96C10, kSpectrumAdvance = 0xB95D30, kSeaMoves = 0xE130B4;
u8* seaSpectrum;
bool readSea(const std::string& scene) {
    std::FILE* f = std::fopen(scene.c_str(), "rb");
    if (!f) return false;
    std::string text; char buffer[65536]; size_t n;
    while ((n = std::fread(buffer, 1, sizeof buffer, f)) > 0) text.append(buffer, n);
    std::fclose(f);
    const size_t ocean = text.find("\"g_Ocean\""), at = ocean == std::string::npos ? ocean : text.find("\"Waves\"", ocean);
    if (at == std::string::npos) return false;
    const size_t end = text.find('}', at);
    const auto number = [&](const char* key, float& out) {
        const size_t k = text.find(std::string(key) + " = F ", at);
        if (k != std::string::npos && k < end) out = std::strtof(text.c_str() + k + std::strlen(key) + 5, nullptr);
    };
    number("WaveHeight", sea.waveHeight); number("WindDirection", sea.windDirection); number("WindSpeed", sea.windSpeed);
    number("HeightScale", sea.heightScale); number("LayerScale", sea.layerScale); number("TimeScale", sea.timeScale);
    return sea.real = true;
}
void makeSea(Run& run) {                                                   // after setUp: the field in the Environment the game world points to
    if (!sea.real) return;
    seaSpectrum = fresh<u8>(0x100);
    run.prepare(kSpectrumConstruct, A(seaSpectrum));
    run.prepare(kSpectrumAmplitude, A(seaSpectrum), {bits(sea.waveHeight), bits(Fl(seaSpectrum, 0x88))});   // smallHeight kept (+88h)
    run.prepare(kSpectrumWind, A(seaSpectrum), {bits(sea.windDirection * 3.14159274f), bits(sea.windSpeed)});
    x32::m8(kSeaMoves) = 1;
    run.prepare(kSpectrumAdvance, A(seaSpectrum), {bits(0.0f)});
    u8* field = fresh<u8>(0x700);
    Fl(field, 0x24) = sea.heightScale; Fl(field, 0xB4) = 1.0f / sea.layerScale; U(field, 0xBC) = A(seaSpectrum); field[0xF9] = 0;
    U(fixed->waves, 0xA8) = A(field);
}
int seaEvery = 10;                                                        // ticks between two moves of the waves (the oracle's budget per case is 1.5 s CPU)
void seaStep(Run& run, int tick, float dt) {
    if (sea.real && tick % seaEvery == 0) run.prepare(kSpectrumAdvance, A(seaSpectrum), {bits(tick * dt * sea.timeScale)});
}
// ship::yawRateNow 0x811890 as UnitInstance_ComputeYawRateFromRudder (src/game/core/b8/b8_patched.cpp f811890) without the player's drawn rudder and
// the power-ups: the yaw curve of the class 0x82ECB0 (rudder, axis of the controller 0x92D730, steering power +9DC), both run as the translated exe.
// The translated RUDDER cave of bsp_hybrid.exe (jmp 0x122F100) leaves the stack of applySteering broken (fault 0x1030 in 0x825DE0): see LINUX_TEST_HOST.md
void yawFromExeParts(Cpu& c) {
    const u32 ship = c.ecx;
    const float rudder = floatArgument(c, 1);
    const float axis = static_cast<float>(callExe(c, 0x92D730, x32::m32(ship + 0x1018), {}));
    const float yaw = static_cast<float>(callExe(c, 0x82ECB0, x32::m32(ship + 0x538), {bits(rudder), bits(axis), bits(x32::mf(ship + 0x9DC))}));
    leaveStubFloat(c, 1, yaw);
}
void yawRate(Cpu& c) { leaveStubFloat(c, 1, floatArgument(c, 1) * x32::mf(c.ecx + 0x9DC) * x32::mf(x32::m32(c.ecx + 0x538) + 0x4F8)); }   // STUB_YAW=1 only
void computerPlayer(Cpu& c) { leaveStub(c, 1, 1); }
// the shims below stand only in the table of the made-up targets and guns of the lead group (fixed->table); ships use their family's real table
void headingOfUnit(Cpu& c) {                                               // unit vtable +0x50 (virtual 20): 0 = north (+z), clockwise, 0 .. 2 pi
    const float x = x32::mf(c.ecx + 0xCC + 32), z = x32::mf(c.ecx + 0xCC + 40);
    float h = std::atan2(x, z);
    if (h < 0.0f) h += 6.2831853f;
    leaveStubFloat(c, 0, h);
}

s32 kindOfType(const std::string& t) {                                     // Unit::is kinds (hydro.h, script::Kind)
    if (t == "Destroyer") return 7; if (t == "Submarine") return 8; if (t == "MotherShip") return 9; if (t == "Cruiser") return 0xA;
    if (t == "Cargo") return 0xB; if (t == "LandingShip") return 0xC; if (t == "BattleShip") return 0xD; if (t == "TorpedoBoat") return 0xE;
    return 7;
}
u32 forcesOf(s32 kind) { return kind == 0xE ? kBoatForces : kind == 8 ? kSubForces : kind == 0xC ? kLandingForces : kWaterForces; }

void setUp() {
    static bool done = false;
    fixed = fresh<Fixed>();
    world = fresh<ShipWorld>();
    worldFirst = A(world); worldEnd = A(world + 1);
    if (!done) {
        done = true;
        if (!sea.real) { x32::set_fn(kWaterHeight, waterHeight, "linux_sim"); keepStandIn(kWaterHeight); }
        x32::set_fn(kIsComputerPlayer, computerPlayer, "linux_sim"); keepStandIn(kIsComputerPlayer);
        if (std::getenv("STUB_YAW")) x32::set_fn(kYawRate, yawRate, "linux_sim");
        else if (!std::getenv("YAW_CAVE")) x32::set_fn(kYawRate, yawFromExeParts, "linux_sim");
        if (!std::getenv("YAW_CAVE")) keepStandIn(kYawRate);
    }
    static const u32 kindAt = addressFor(isKind), healthAt = addressFor(health), velocityAt = addressFor(velocity), headingAt = addressFor(headingOfUnit);
    static const bool clock = (mmap(reinterpret_cast<void*>(static_cast<uintptr_t>(kClock & ~0xFFFu)), 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0), true);
    (void)clock;
    fixed->table[0x5C / 4] = kindAt; fixed->table[0x110 / 4] = healthAt; fixed->table[0x34 / 4] = velocityAt; fixed->table[0x50 / 4] = headingAt;
    x32::m32(kGame) = A(fixed->game); U(fixed->game, 0x19F0) = A(fixed->waves); x32::m32(kModifiers) = A(fixed->modifiers); x32::m32(kSettings) = A(fixed->settings);
    for (const linuxhost::SettingValue& s : rules) Fl(fixed->settings, s.offset) = s.value;   // the rules of shipglobals.lua
    x32::m8(kModifiersOn) = 0;
    x32::mf(kWeather) = swell; x32::mf(kWeather + 4) = 0.0f; x32::m8(kWeather + 8) = 0;
    x32::mf(A(fixed->waves)) = swell;
    *x32::gp<u64>(kClock) = 0x01D9000000000000ull;
}

// the hull points from the model (step 4): the "bottomline" and "deckline" point groups of the class's .mmod (linux/hull_lines.cpp, mmodlib) go to
// the game's own ShipClass_BuildBuoyancyElements 0x82D040 (the exe's on both sides: the row of generated_ships is not linked), as ShipClass_BindModelData
// 0x82FE30 hands them over: (bottomline vector, deckline vector, Hull.WaterLineRatio). HULL=box: the box below instead.
constexpr u32 kBuildHull = 0x82D040;
std::vector<linuxhost::HullLines> hullLines;                               // one per class in `classes`
u32 guestVector(const std::vector<linuxhost::Point3>& points) {             // an MSVC vector<Vec3>: +4 first, +8 last, +C end
    u32* v = fresh<u32>(4);
    auto* p = fresh<float>(static_cast<s32>(3 * points.size() + 3));
    for (size_t i = 0; i < points.size(); ++i) std::memcpy(p + 3 * i, points[i].data(), 12);
    v[1] = A(p); v[2] = v[3] = A(p + 3 * points.size());
    return A(v);
}
int buildHullFromModel(Run& run, u8* cls, const linuxhost::HullLines& lines, float waterLineRatio) {
    U(cls, 0x50) = A(fresh<u32>(8));                                       // damageToDeath: no part shapes (their bounds are not used for the points)
    U(cls, 0x528) = U(cls, 0x52C) = U(cls, 0x530) = U(cls, 0x534) = 0;
    run.prepare(kBuildHull, A(cls), {guestVector(lines.bottom), guestVector(lines.deck), bits(waterLineRatio)});
    return static_cast<int>((U(cls, 0x530) - U(cls, 0x52C)) / 0x24);
}
// the hull points: ShipClass_BuildBuoyancyElements 0x82D040 with a box instead of the hull outline of the model (deck and keel the same along the hull).
// Per segment two points at +-width/2: strength = mass 10 / 2 / (waterline - keel) / segments, waterline = keel r + deck (1 - r), r = Hull.WaterLineRatio
int buildHull(u8* cls, u8* elem, const linuxhost::ShipClassData& d) {
    const float L = d.number("Length"), W = d.number("Width"), H = d.number("Height"), mass = d.number("Mass", 1.0f), r = d.number("WaterLineRatio", 0.35f);
    const int S = std::clamp(static_cast<int>(d.number("Segments", 5.0f)), 1, kMostElements / 2);
    const float keel = -H * (1.0f - r), deck = keel + H, line = keel * r + deck * (1.0f - r);
    int n = 0;
    for (int s = 0; s < S; ++s) {
        const float z = S <= 1 ? 0.0f : static_cast<float>(s) * L / static_cast<float>(S - 1) - L * 0.5f;
        for (float side : {0.5f, -0.5f}) {
            u8* p = elem + 0x24 * n++;
            Fl(p, 0) = static_cast<float>(mass * 10.0 * 0.5 / (line - keel) / S);
            Fl(p, 4) = line; Fl(p, 8) = deck; Fl(p, 0xC) = keel; Fl(p, 0x10) = deck - keel; Fl(p, 0x14) = line - keel;
            Fl(p, 0x18) = W * side; Fl(p, 0x1C) = deck; Fl(p, 0x20) = z;
        }
    }
    U(cls, 0x52C) = A(elem); U(cls, 0x530) = A(elem) + 0x24 * n;
    return n;
}

u32 familyTable(s32 kind) {                                                  // exe vtables of the ship families (exe/addresses.h vtable::)
    switch (kind) {
    case 7: return 0xCFC3D0; case 8: return 0xD0BF80; case 9: return 0xD01630; case 0xA: return 0xCFB738;      // destroyer, submarine, carrier, cruiser
    case 0xB: return 0xCFA778; case 0xC: return 0xCFFA30; case 0xD: return 0xCF90B0; case 0xE: return 0xD0C648;   // cargo, landing ship, battleship, torpedo boat
    }
    return 0xCFC3D0;
}
int lastHullPoints;
void makeShip(const linuxhost::ShipClassData& d, Run* run = nullptr) {
    ShipWorld& q = *world;
    u8 *c = q.ctrl, *u = q.unit, *b = q.body, *m = q.mot, *k = q.cls;
    for (const linuxhost::ClassField& f : d.fields) { if (f.isInteger) U(k, f.offset) = static_cast<u32>(f.value); else Fl(k, f.offset) = f.value; }
    const size_t which = static_cast<size_t>(&d - classes.data());
    if (run) makeSea(*run);
    if (run && which < hullLines.size() && !hullLines[which].deck.empty()) lastHullPoints = buildHullFromModel(*run, k, hullLines[which], d.number("WaterLineRatio", 0.35f));
    else lastHullPoints = buildHull(k, q.elem, d);
    const float mass = d.number("Mass", 1.0f), L = d.number("Length"), W = d.number("Width"), H = d.number("TotalHeight", d.number("Height"));
    U(c, 0x1C) = A(u); U(c, 0x2C) = A(b); U(b, 4) = A(m); U(u, 0x1018) = A(c); U(u, 0x538) = A(k);
    // the unit's own function table of its family (as ships/families.cpp setTables puts it), kind at +C4h; health = +370h / +36Ch.
    // Its +34h velocity (0x812090: speedAhead x local front), +50h heading (0x6DFD60: +1050h), +5Ch isKind (per family), +110h health (0x876260) run as the exe's.
    U(u, 0) = familyTable(kindOfType(d.type)); U(u, 0xC4) = static_cast<u32>(kindOfType(d.type)); Fl(u, 0x36C) = 1.0f; Fl(u, 0x370) = 1.0f;
    Fl(u, 0x70C) = 1.0f; Fl(u, 0x710) = 1.0f;
    (void)b; (void)m;
    const float rows[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};                      // right, up, front: heading north
    u[0xC8] = 1; for (int i = 0; i < 3; ++i) std::memcpy(u + 0xCC + 16 * i, rows + 3 * i, 12);
    // the body: made by the physics engine (createBody 0xC5D580) in a world like the game's (tests/writer/physics_world.h makeWorld: step 0.05, gravity -10).
    // Mass from the class; inertia of a box (the exe gives its own in unitLife::shipBody: still a stand-in); no shapes: open sea, nothing to touch
    const float ix = mass * (H * H + L * L) / 12.0f, iy = mass * (L * L + W * W) / 12.0f, iz = mass * (W * W + H * H) / 12.0f;
    auto* desc = fresh<game::physics::BodyDescription>();
    desc->mass = mass; desc->inertia = {ix, iy, iz};
    desc->pose = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}};
    desc->topSpeed = 1000.0f; desc->topSpin = 100.0f;
    bodyDescription = desc;
    Fl(u, 0x9C0) = d.number("MaxSpeed"); Fl(u, 0x9DC) = 1.0f;              // topSpeed, steeringPower (undamaged)
    u8* l = u + 0x10D4;                                                    // leaks: none, the hull holds its displacement
    U(l, 0x10) = A(u); U(l, 0x14) = 0; U(l, 0x18) = A(q.rate); U(l, 0x1C) = A(q.water); U(l, 0x20) = A(q.places); Fl(l, 8) = 1.0f; Fl(l, 0xC) = mass;
}

// the unit follows its body after the physics step (in the game: the vehicle part of the ship after the world step)
// the unit takes its body's pose: local matrix (+74h, a ship has no parent) and world matrix (+CCh), rows of 16 bytes; and its heading +1050h as
// stepShip 0x825F20 sets it after the drive (atan2 of the front, -pi .. pi). Until the host runs stepShip itself, this is that line of it.
void unitFollowsBody() {
    u8* body = x32::gp<u8>(U(world->ctrl, 0x2C));
    for (int i = 0; i < 3; ++i) { std::memcpy(world->unit + 0xCC + 16 * i, body + 8 + 12 * i, 12); std::memcpy(world->unit + 0x74 + 16 * i, body + 8 + 12 * i, 12); }
    std::memcpy(world->unit + 0xFC, body + 0x2C, 12); std::memcpy(world->unit + 0xA4, body + 0x2C, 12);
    const float* front = reinterpret_cast<const float*>(body + 0x20);
    Fl(world->unit, 0x1050) = std::atan2(front[0], front[2]);
}

// ---- N ticks; per tick 13 numbers: place 3, front 3, speed 3, spin 3, rudder
constexpr int kChannels = 13;
using Sample = std::array<float, kChannels>;
std::vector<Sample> trace[2];
struct Plan { float speedShare, rudder; };
Plan planAt(int t, int n) { return t < n / 3 ? Plan{1.0f, 0.0f} : t < 2 * n / 3 ? Plan{1.0f, 1.0f} : Plan{0.5f, -0.5f}; }   // full ahead, hard turn, half and back

std::string runShip(Run& run, const linuxhost::ShipClassData& d, int ticks, float dt) {
    setUp();
    makeShip(d, &run);
    physicsWorld = makeWorld();
    physicsWorld->step = dt;
    U(world->ctrl, 0x2C) = run(kCreateBody, physicsWorld, {bodyDescription});
    unitFollowsBody();
    const s32 kind = kindOfType(d.type);
    const u32 forces = forcesOf(kind);
    const float top = d.number("MaxSpeed");
    std::vector<Sample>& out = trace[run.own ? 1 : 0];
    out.clear();
    std::string text;
    for (int t = 0; t < ticks; ++t) {
        x32::m32(kStep) = 1000 + static_cast<u32>(t);
        *x32::gp<u64>(kClock) += static_cast<u64>(dt * 1e7f);
        const Plan p = planAt(t, ticks);
        run(forces, A(world->ctrl), {dt});
        run(kDrive, A(world->ctrl), {top * p.speedShare, dt});
        run(kSteer, A(world->ctrl), {p.rudder, dt});
        seaStep(run, t, dt);
        run(kSimulate, physicsWorld, {dt});                                // the engine's step: forces, gravity, places (own/physics on our side)
        unitFollowsBody();
        const u8* body = x32::gp<u8>(U(world->ctrl, 0x2C));
        const u8* motion = x32::gp<u8>(*reinterpret_cast<const u32*>(body + 4));
        Sample s;
        std::memcpy(&s[0], body + 0x2C, 12); std::memcpy(&s[3], body + 8 + 24, 12); std::memcpy(&s[6], motion, 24); s[12] = Fl(world->ctrl, 0x80);
        out.push_back(s);
        if (t % 50 == 49 || t == ticks - 1) { text += say("t%d ", t + 1); for (float x : s) text += about(x); }
    }
    return text;
}

// ---- the captain drives (step 2): the captain's last step 0x9F3F80 (own/ai/ship_drive.cpp) sets the levers of the helm, the helm 0x813020 (own/ships/helm.cpp)
// moves them, then the ship's engine and rudder get topSpeed x throttle and the rudder of the helm, as stepShip 0x825F20 does (own/ships/motion.cpp drive()).
// Above the captain (planner, orders, neighbours) a stand-in: two waypoints, the wanted heading towards the next one; nobody else on the sea.
struct Waypoint { float x, z; };
constexpr Waypoint kRoute[] = {{0, 900}, {700, 1300}, {700, 400}};
// a power-up in play (units/power_ups.cpp, factorFor 0x8E6430): one ship-speed modifier for side 0 in the manager's list of that value, as an item
// leaves it there (Modifier: +8 side, +0Ch class number 0 = any, +0Eh 0, +10h player -1 = any, +14h factor)
void speedPowerUp(float factor) {
    constexpr u32 kShipSpeed = 4, kLists = 0x80;
    u8* manager = fixed->modifiers;
    u32* list = reinterpret_cast<u32*>(manager + kLists + 12 * kShipSpeed);
    u32* head = fresh<u32>(2 + 6);                                         // sentinel: next, previous (no value)
    u32* node = fresh<u32>(2 + 6);
    head[0] = head[1] = A(node); node[0] = node[1] = A(head);
    u8* modifier = reinterpret_cast<u8*>(node + 2);
    U(modifier, 8) = 0; *reinterpret_cast<u16*>(modifier + 0xC) = 0; *reinterpret_cast<u16*>(modifier + 0xE) = 0; U(modifier, 0x10) = 0xFFFFFFFFu; Fl(modifier, 0x14) = factor;
    list[1] = A(head); list[2] = 1;
    x32::m8(kModifiersOn) = 1;
}
std::string runCaptain(Run& run, const linuxhost::ShipClassData& d, int ticks, float dt) {
    setUp();
    if ((&d - classes.data()) % 2) speedPowerUp(1.15f);                  // every other class sails with a speed power-up
    makeShip(d, &run);
    const int skip = std::atoi(env("CAPT_SKIP", "0"));                    // debugging: 1 class finish, 2 helm made, 4 captain, 8 helm step
    if (!(skip & 1)) run.prepare(kDeriveTurn, A(world->cls));         // the exe's on both sides (lane C's row is not linked here)                                       // ShipClass_DeriveTurnFields: turn angle and more, as the game finishes a class
    if (!(skip & 2)) run(kConstructHelm, A(world->unit + kHelm));
    physicsWorld = makeWorld();
    physicsWorld->step = dt;
    U(world->ctrl, 0x2C) = run(kCreateBody, physicsWorld, {bodyDescription});
    unitFollowsBody();
    u8* speedOrder = reinterpret_cast<u8*>(fresh<u8>(0x40));                // SpeedOrder (+0x73C): no order of speed (isSet +0x28 below 0)
    Fl(speedOrder, 0x28) = -1.0f;
    U(world->unit, 0x73C) = A(speedOrder);
    Fl(world->unit, 0x9CC) = d.number("Length");                           // ? the size the crowding is measured in (set when the ship is made)
    u8* brain = reinterpret_cast<u8*>(fresh<u8>(0xC00));
    u8* nav = brain + 8;
    U(nav, 0x3FC) = A(world->unit);
    nav[0x45] = 1;                                                         // no prices on the throttle: nobody near
    U(nav, 0x1C4) = 1; U(nav, 0x1C8) = 1;                                  // steering: hold the heading, throttle by the rules
    U(nav, 0x35C) = 1; nav[0x364] = 1;                                     // gear ahead, goes ahead (plannedAhead 0: no planned change of way)
    Fl(nav, 0x33C) = 1.0f; Fl(nav, 0x344) = 1.0f; Fl(nav, 0x348) = 1.0f;   // rudder not held; throttle and rudder limits
    Fl(nav, 0x368) = -1.0f; Fl(nav, 0x37C) = 10000.0f; Fl(nav, 0x380) = -1.0f; Fl(nav, 0x3C4) = d.number("MaxSpeed");
    const u32 forces = forcesOf(kindOfType(d.type));
    std::vector<Sample>& out = trace[run.own ? 1 : 0];
    out.clear();
    std::string text;
    size_t leg = 0;
    for (int t = 0; t < ticks; ++t) {
        x32::m32(kStep) = 1000 + static_cast<u32>(t);
        *x32::gp<u64>(kClock) += static_cast<u64>(dt * 1e7f);
        const u8* body = x32::gp<u8>(U(world->ctrl, 0x2C));
        const float px = *reinterpret_cast<const float*>(body + 0x2C), pz = *reinterpret_cast<const float*>(body + 0x34);
        if (std::hypot(kRoute[leg % std::size(kRoute)].x - px, kRoute[leg % std::size(kRoute)].z - pz) < 150.0f) ++leg;   // round and round: never on top of
        const Waypoint& next = kRoute[leg % std::size(kRoute)];                                                       // a point (the way to it is then undefined)
        float want = std::atan2(next.x - px, next.z - pz);
        if (want < 0.0f) want += 6.2831853f;
        Fl(nav, 0x324) = want; Fl(nav, 0x184) = px; Fl(nav, 0x188) = pz;
        if (!(skip & 4)) run(kCaptainDrive, A(nav), {dt});
        if (!(skip & 8)) run(kStepHelm, A(world->unit + kHelm), {dt});
        run(forces, A(world->ctrl), {dt});
        run(kTopSpeed, A(world->unit));                                    // topSpeedOf 0x80FC30 (own helm.cpp): class top speed x power-ups (factorFor 0x8E6430)
        const float top = static_cast<float>(run.number);
        run(kDrive, A(world->ctrl), {top * Fl(world->unit, kHelmThrottle), dt});   // as ships/motion.cpp drive(): engine runs, stern in the water
        run(kSteer, A(world->ctrl), {Fl(world->unit, kHelmRudder), dt});
        seaStep(run, t, dt);
        run(kSimulate, physicsWorld, {dt});
        unitFollowsBody();
        const u8* motion = x32::gp<u8>(*reinterpret_cast<const u32*>(body + 4));
        Sample s;
        std::memcpy(&s[0], body + 0x2C, 12); std::memcpy(&s[3], body + 8 + 24, 12); std::memcpy(&s[6], motion, 24); s[12] = Fl(world->unit, kHelmRudder);
        out.push_back(s);
        if (t % 100 == 99 || t == ticks - 1) { text += say("t%d leg %d top ", t + 1, static_cast<int>(leg)) + about(top) + say(" throttle ") + about(Fl(world->unit, kHelmThrottle)); for (float x : s) text += about(x); }
    }
    return text;
}

// per channel group: the largest difference over the run, as a share of the largest size of that quantity in the exe's run
struct Grade { double worst; int at; const char* what; int firstOff = 0; };   // firstOff: first tick where a group is more than 1e-3 apart
Grade gradeOf(int ticks) {
    static const char* const kGroups[] = {"place", "heading", "speed", "spin", "rudder"};
    static const int kFirst[] = {0, 3, 6, 9, 12, 13};
    Grade g{0.0, -1, "-"};
    if (trace[0].size() != static_cast<size_t>(ticks) || trace[1].size() != static_cast<size_t>(ticks)) return {1e9, 0, "length"};
    for (int k = 0; k < 5; ++k) {
        static const double kFloor[] = {0.01, 1e-4, 1e-3, 1e-4, 1e-4};       // metres, direction, m/s, rad/s, rudder: below these a difference is no difference
        double scale = kFloor[k];
        for (const Sample& s : trace[0]) for (int c = kFirst[k]; c < kFirst[k + 1]; ++c) scale = std::max(scale, static_cast<double>(std::fabs(s[c])));
        for (int t = 0; t < ticks; ++t)
            for (int c = kFirst[k]; c < kFirst[k + 1]; ++c) {
                const double e = std::fabs(static_cast<double>(trace[0][t][c]) - trace[1][t][c]) / scale;
                if (!(e <= 1e-3) && (!g.firstOff || t + 1 < g.firstOff)) g.firstOff = t + 1;
                if (!(e <= g.worst)) g = {std::isfinite(e) ? e : 1e9, t + 1, kGroups[k], g.firstOff};
            }
    }
    return g;
}
const char* verdict(double e) { return e <= 1e-5 ? "PASS ulp" : e <= 1e-3 ? "PASS 1e-3" : e <= 0.15 ? "PASS behaviour" : "FAIL"; }

void fleet(bool captain) {
    const std::string scripts = env("GAME", "gamedata/scripts"), keys = env("KEYS", "settings_keys.tsv");
    const std::vector<std::string> names = {"Fletcher 1943", "Atlanta 1942", "Iowa 1944", "Yamato 1945", "Hornet 1942", "Elco PT 80'"};
    std::string error;
    classes.clear(); rules.clear();
    if (!linuxhost::loadShipClasses(scripts, names, classes, error)) { std::printf("INFRA classes: %s\n", error.c_str()); return; }
    if (!linuxhost::loadShipSettings(scripts, keys, rules, error)) { std::printf("INFRA settings: %s\n", error.c_str()); return; }
    std::printf("data: %zu classes from vehicleclasses.lua, %zu rules from shipglobals.lua\n", classes.size(), rules.size());
    hullLines.assign(classes.size(), {});
    const bool boxHull = std::string(env("HULL", "model")) == "box";
    for (size_t i = 0; i < classes.size() && !boxHull; ++i) {
        std::string why;
        if (!linuxhost::readHullLines(scripts + "/..", classes[i].mesh, hullLines[i], why)) { std::printf("INFRA hull of %s: %s (box instead)\n", classes[i].comment.c_str(), why.c_str()); hullLines[i] = {}; }
        else std::printf("  hull %-14s %s: deckline %zu points, bottomline %zu points%s\n", classes[i].comment.c_str(), classes[i].mesh.c_str(), hullLines[i].deck.size(), hullLines[i].bottom.size(), hullLines[i].moved ? " (item matrix applied)" : "");
    }
    for (const linuxhost::SettingValue& s : rules)
        if ((s.offset >= 0x4E0 && s.offset < 0x598) || (s.offset >= 0x220 && s.offset < 0x22C) || (s.offset >= 0x438 && s.offset < 0x450) || s.offset == 0x404)
            std::printf("  rule %03X = %g  (%s)\n", s.offset, s.value, s.path.c_str());
    const int ticks = std::atoi(env("TICKS", captain ? "2400" : "600"));
    seaEvery = std::max(1, std::atoi(env("SEA_EVERY", captain ? "40" : "10")));   // captain: 2 min of sea in the case budget
    const float dt = static_cast<float>(std::atof(env("DT", "0.05")));
    swell = static_cast<float>(std::atof(env("SWELL", "0")));
    const std::string seaScene = env("SEA", "game/universe/scenes/missions/bsm/bsm_01_stationed_at_pearl.scn");
    if (swell == 0.0f && seaScene != "flat" && readSea(seaScene))
        std::printf("sea of %s: wave height %g, wind %g half turns at %g, height scale %g, patch %g m, time x%g\n", seaScene.c_str(), sea.waveHeight, sea.windDirection, sea.windSpeed, sea.heightScale, sea.layerScale, sea.timeScale);
    else std::printf("sea: %s\n", swell == 0.0f ? "flat (stand-in)" : "swell (stand-in)");
    // the heel law: the exe has the first law (+ HEEL / WAVEROLL patches); our default [heel] model=1 is HEEL2, a different law on purpose.
    // Against the oracle: the exe's law. HEEL2=1: our game's law, graded on the track only (place, heading, speed)
    const bool heel2 = std::getenv("HEEL2") != nullptr;
    ships::hydro::setHeelLawForTest({heel2, heel2});
    closeness = 0.15f;                                                     // the text compare: behaviour; the grade below is the finer one
    for (const linuxhost::ShipClassData& d : classes) {
        std::printf("%-22s %-11s L %.0f W %.0f H %.1f mass %.0f MaxSpeed %.2f MaxAccel %.2f MaxRot %.4f segments %.0f WLR %.2f\n", d.comment.c_str(), d.type.c_str(),
                    d.number("Length"), d.number("Width"), d.number("Height"), d.number("Mass"), d.number("MaxSpeed"), d.number("MaxAccel"), d.number("MaxRotAngle"),
                    d.number("Segments"), d.number("WaterLineRatio"));
        const std::string name = (captain ? "captain " : "ship ") + d.comment;
        for (int precision = 0; precision < 2; ++precision) {
            int round = 0;
            compare((name + (precision ? " pc53" : " pc24")).c_str(), forcesOf(kindOfType(d.type)), 1 + precision, [&](Run& run, Random&) {
                if (precision && round++ < 2) return std::string("skip");       // round 0 = 24 bits; with 2 rounds the second is 53 bits
                const std::string text = captain ? runCaptain(run, d, ticks, dt) : runShip(run, d, ticks, dt);
                if (run.own) {
                    const Grade g = gradeOf(ticks);
                    const Sample& e = trace[0].back();
                    const Sample& o = trace[1].back();
                    std::printf("  %s %s: hull %d points, worst %s %.2e at tick %d (first above 1e-3: %d) | end exe place %.1f %.2f %.1f speed %.2f | ours %.1f %.2f %.1f speed %.2f\n", precision ? "pc53" : "pc24",
                                verdict(g.worst), lastHullPoints, g.what, g.worst, g.at, g.firstOff, e[0], e[1], e[2], std::hypot(e[6], e[8]), o[0], o[1], o[2], std::hypot(o[6], o[8]));
                    if (g.firstOff && std::getenv("SHOW_SPLIT"))                   // the ticks where the two runs part: place, heading (front x z), helm rudder
                        for (int t = std::max(1, g.firstOff - 4); t <= std::min(ticks, g.firstOff + 2); ++t) {
                            const Sample &a = trace[0][t - 1], &b = trace[1][t - 1];
                            std::printf("    t%d exe %.3f %.3f front %.6f %.6f rudder %.4f | ours %.3f %.3f front %.6f %.6f rudder %.4f\n", t, a[0], a[2], a[3], a[5], a[12], b[0], b[2], b[3], b[5], b[12]);
                        }
                }
                return text;
            });
        }
    }
}
// probe: which exe function under the yaw rate (0x811890 = RUDDER cave, 0x92D730 axis of the controller, 0x82ECB0 class yaw curve) runs on our ship
void probe() {
    std::string error;
    classes.clear(); rules.clear();
    if (!linuxhost::loadShipClasses(env("GAME", "gamedata/scripts"), {"Fletcher 1943"}, classes, error) || !linuxhost::loadShipSettings(env("GAME", "gamedata/scripts"), env("KEYS", "settings_keys.tsv"), rules, error)) { std::printf("INFRA %s\n", error.c_str()); return; }
    const linuxhost::ShipClassData d = classes[0];
    compare("yawRateNow 811890", kYawRate, 1, [&](Run& run, Random&) { setUp(); makeShip(d); run(kYawRate, A(world->unit), {0.5f}); return say("%g", run.number); });
    compare("controller axis 92D730", 0x92D730, 1, [&](Run& run, Random&) { setUp(); makeShip(d); run(0x92D730, A(world->ctrl)); return say("%g", run.number); });
    compare("waterForces alone", kWaterForces, 1, [&](Run& run, Random&) { setUp(); makeShip(d); run(kWaterForces, A(world->ctrl), {0.05f}); return say("%g", Fl(world->mot, 0x3C)); });
    compare("drive alone", kDrive, 1, [&](Run& run, Random&) { setUp(); makeShip(d); run(kDrive, A(world->ctrl), {10.0f, 0.05f}); return say("%g", Fl(world->mot, 8)); });
    compare("steer alone", kSteer, 1, [&](Run& run, Random&) { setUp(); makeShip(d); run(kSteer, A(world->ctrl), {0.5f, 0.05f}); return say("%g", Fl(world->mot, 0x10)); });
    compare("class yaw 82ECB0", 0x82ECB0, 1, [&](Run& run, Random&) { setUp(); makeShip(d); run(0x82ECB0, A(world->cls), {0.5f, 1.0f, 1.0f}); return say("%g", run.number); });
}
// ---- gunnery (step 3): the guns of each class from deviceclasses.lua / bulletclasses.lua (realistic). The shell class is made as the game makes it
// (constructor by Type: Bullet/Artillery 0x6E8320, Flak 0x6EA470; Artillery: table 0xCFA440 kind 4, launch.cpp loadClass), filled through the reader's key map (0x6E8770), then:
//   deriveRange 0x6E9890 (own/weapons/shots/flight.cpp)       range, 45-degree speed, time scale, light/medium/heavy
//   meetingPoint 0x8FBB00, gravityArc 0x955630 (own weapons/aiming.h)   lead on a crossing target, low arc: pitch and yaw
// per target (distances up to the range, crossing at 8 m/s, our ship at 10 m/s). Stand-in: the shell's flight after the shot is the formula of
// placeBullet (flight.cpp) in the host, to say where it falls (miss distance: behaviour only).
constexpr u32 kFlakConstructor = 0x6EA470, kShellConstructor = 0x6E8320, kArtilleryTable = 0xCFA440, kDeriveRange = 0x6E9890, kMeetingPoint = 0x8FBB00, kGravityArc = 0x955630;
std::vector<linuxhost::GunData> guns;
struct GunResult { float range, speed, timeScale; u32 kind; std::vector<std::array<float, 6>> shots; };   // pitch, yaw, hit, aimX, aimZ, miss
GunResult gunResult[2];
std::string runGun(Run& run, const linuxhost::GunData& g) {
    setUp();
    GunResult& out = gunResult[run.own ? 1 : 0];
    out = {};
    u8* cls = reinterpret_cast<u8*>(fresh<u8>(0x100));
    const u32 constructor = g.bulletType == "Flak" ? kFlakConstructor : g.bulletType == "Rocket" ? 0x6EA330u : kShellConstructor;   // launch.cpp kShotKinds
    run.prepare(constructor, A(cls));
    if (g.bulletType == "Artillery") { U(cls, 0) = kArtilleryTable; U(cls, 8) = 4; }
    for (const linuxhost::ClassField& f : g.bullet) Fl(cls, f.offset) = f.value;
    run(kDeriveRange, A(cls));
    out.range = Fl(cls, 0x60); out.speed = Fl(cls, 0x50); out.timeScale = Fl(cls, 0x5C); out.kind = U(cls, 8);
    std::string text = say("kind %u ", out.kind) + about(out.range) + about(out.speed) + about(out.timeScale) + about(Fl(cls, 0x54));
    auto* v = fresh<float>(32);                                            // shooter, target, velocity, point, gun, pitch, yaw
    float *shooter = v, *target = v + 3, *velocity = v + 6, *point = v + 9, *gun = v + 12, *pitch = v + 15, *yaw = v + 16;
    const float speed = out.speed, reach = out.range > 0.0f ? out.range : 3000.0f;
    for (int i = 1; i <= 12; ++i) {
        const float d = reach * static_cast<float>(i) / 13.0f, bearing = 0.4f * static_cast<float>(i);
        shooter[0] = 0; shooter[1] = 8; shooter[2] = 0;
        target[0] = d * std::sin(bearing); target[1] = 0; target[2] = d * std::cos(bearing);
        velocity[0] = 8.0f * std::cos(bearing); velocity[1] = 0; velocity[2] = -8.0f * std::sin(bearing) - 10.0f;   // crossing, minus our own speed
        std::memcpy(gun, shooter, 12);
        const bool meets = (run(kMeetingPoint, A(shooter), {bits(speed), A(velocity), A(point)}, A(target)) & 0xFF) != 0;
        if (!meets) std::memcpy(point, target, 12);
        const bool inRange = (run(kGravityArc, 0u, {A(gun), bits(speed), A(pitch), A(yaw)}, A(point)) & 0xFF) != 0;
        // where the shell falls: placeBullet's formula (no air), from the gun along pitch / yaw (yaw: the game's sign, -yaw = way from +z to +x)
        const float p = *pitch, w = -*yaw, cp = std::cos(p);
        const float vx = speed * cp * std::sin(w), vy = speed * std::sin(p), vz = speed * cp * std::cos(w);
        const float t = (vy + std::sqrt(vy * vy + 2.0f * 9.81f * gun[1])) / 9.81f;
        const float fx = gun[0] + vx * t, fz = gun[2] + vz * t;
        const float tx = target[0] + velocity[0] * t, tz = target[2] + velocity[2] * t;
        out.shots.push_back({p, *yaw, static_cast<float>(meets * 2 + inRange), point[0], point[2], std::hypot(fx - tx, fz - tz)});
        text += say(" d%.0f %d%d", d, meets, inRange) + about(*pitch) + about(*yaw) + about(point[0]) + about(point[2]);
    }
    return text;
}
void gunnery() {
    const std::string scripts = env("GAME", "gamedata/scripts"), keys = env("KEYS", "settings_keys.tsv");
    std::string error;
    rules.clear();
    if (!linuxhost::loadShipSettings(scripts, keys, rules, error)) { std::printf("INFRA settings: %s\n", error.c_str()); return; }
    closeness = 1e-3f;                                                     // gravityArc in float loses ~1e-4 rad against x87 at short range (cancellation in `inner`)
    for (const char* ship : {"Fletcher 1943", "Atlanta 1942", "Iowa 1944", "Yamato 1945", "Hornet 1942", "Elco PT 80'"}) {
        guns.clear();
        if (!linuxhost::loadGuns(scripts, ship, guns, error)) { std::printf("INFRA guns of %s: %s\n", ship, error.c_str()); continue; }
        std::printf("%s: %zu kinds of bullets\n", ship, guns.size());
        for (const linuxhost::GunData& g : guns) {
            const std::string name = std::string("gun ") + ship + " / " + g.device + " / " + g.bulletName;
            compare(name.c_str(), kDeriveRange, 2, [&](Run& run, Random&) {
                const std::string text = runGun(run, g);
                if (run.own) {
                    const GunResult &e = gunResult[0], &o = gunResult[1];
                    double worst = 0, missE = 0, missO = 0;
                    int hits = 0;
                    for (size_t i = 0; i < e.shots.size() && i < o.shots.size(); ++i) {
                        for (int k = 0; k < 5; ++k) if (k != 2) worst = std::max(worst, std::fabs(static_cast<double>(e.shots[i][k]) - o.shots[i][k]) / std::max(1.0, std::fabs(static_cast<double>(e.shots[i][k]))));
                        if (e.shots[i][2] != o.shots[i][2]) worst = 1e9;
                        missE = std::max(missE, static_cast<double>(e.shots[i][5])); missO = std::max(missO, static_cast<double>(o.shots[i][5]));
                        hits += e.shots[i][2] == 3.0f;
                    }
                    std::printf("  %-34.34s %-12s V0 %4.0f Range %6.0f -> range %6.0f speed %6.1f scale %.3f kind %u/%u | %s %.1e | in reach %d/12, worst miss exe %.1f m ours %.1f m\n",
                                g.bulletName.c_str(), g.bulletType.c_str(), g.number("V0"), g.number("Range"), o.range, o.speed, o.timeScale, e.kind, o.kind,
                                verdict(worst), worst, hits, missE, missO);
                }
                return text;
            });
        }
    }
}
// ---- integrate: the two integrators of a physics step (own/physics/integrate.cpp) on worlds of random bodies: awake, resting, asleep, without
// gravity, without spin, at their top speeds, near the sleep limits. One case = moveSpeeds 0xC41550 then movePlaces 0xC5B1B0, three steps.
constexpr u32 kMoveSpeeds = 0xC41550, kMovePlaces = 0xC5B1B0;
std::string integrateCase(Run& run, Random& random) {
    setUp();
    World* w = makeWorld();
    w->gravity = {random.number(-1, 1), random.number(-12, -8), random.number(-1, 1)};
    w->sleepSpeed = random.number(0.0f, 0.3f); w->sleepSpin = random.number(0.0f, 0.3f); w->stepsToSleep = random.below(4);
    const float dt = random.chance(50) ? 0.05f : random.number(0.001f, 0.1f);
    const int count = 1 + random.below(6);
    std::vector<Body*> bodies;
    for (int i = 0; i < count; ++i) {
        auto* d = fresh<BodyDescription>();
        d->hasNoSpin = random.chance(20);
        d->mass = random.chance(10) ? 0.0f : random.number(1.0f, 5.0e6f);
        d->inertia = {random.number(1, 1e7f), random.number(1, 1e7f), random.number(1, 1e7f)};
        const float a = random.number(-3.1f, 3.1f), b = random.number(-0.3f, 0.3f);   // a turned pose: yaw a, then roll b
        d->pose.turn = {{std::cos(a), 0, -std::sin(a)}, {std::sin(a) * std::sin(b), std::cos(b), std::cos(a) * std::sin(b)}, {std::sin(a) * std::cos(b), -std::sin(b), std::cos(a) * std::cos(b)}};
        d->pose.place = {random.number(-1e3f, 1e3f), random.number(-5, 5), random.number(-1e3f, 1e3f)};
        const float fast = random.chance(30) ? 0.01f : 20.0f;                 // some slow enough to fall asleep
        d->speed = {random.number(-fast, fast), random.number(-fast, fast), random.number(-fast, fast)};
        d->spin = {random.number(-fast, fast) * 0.05f, random.number(-fast, fast) * 0.05f, random.number(-fast, fast) * 0.05f};
        d->flags = random.chance(20) ? 4u : 0u;                               // 4: no gravity
        d->speedDamping = random.number(0.0f, 2.0f); d->spinDamping = random.number(0.0f, 30.0f);
        d->topSpeed = random.chance(30) ? random.number(0.5f, 5.0f) : 1000.0f; d->topSpin = random.chance(30) ? random.number(0.01f, 0.2f) : 100.0f;
        auto* body = reinterpret_cast<Body*>(x32::gp<u8>(run.prepare(kCreateBody, w, {d})));
        Motion& m = *body->motion.get();
        m.force = {random.number(-1e6f, 1e6f), random.number(-1e6f, 1e6f), random.number(-1e6f, 1e6f)};
        m.torque = {random.number(-1e7f, 1e7f), random.number(-1e7f, 1e7f), random.number(-1e7f, 1e7f)};
        m.push = {random.number(-0.1f, 0.1f), 0, random.number(-0.1f, 0.1f)};
        m.pushSpin = {0, random.number(-0.01f, 0.01f), 0};
        body->stepsToSleep = random.below(3);
        if (random.chance(10)) body->flags |= kAsleep;
        bodies.push_back(body);
    }
    std::string text;
    for (int step = 0; step < 3; ++step) {
        run.esi = addressOf(w); run(kMoveSpeeds, 0u, {bits(dt)});
        run.ebx = addressOf(w); run(kMovePlaces, 0u, {bits(dt)});
        run.esi = 0x22222222; run.ebx = 0x11111111;
        for (Body* b : bodies) {
            const Motion& m = *b->motion.get();
            text += say(" f%X s%d", b->flags, b->stepsToSleep) + about(b->pose.place) + about(b->pose.turn.front) + about(b->pose.turn.up) + about(m.speed) + about(m.spin);
            for (const float* t = &m.inverseInertiaWorld.right.x; t < &m.inverseInertiaWorld.right.x + 9; ++t) text += about(*t);
        }
    }
    return text;
}
void integrate() {
    closeness = 1e-6f;
    compare("integrate speeds+places", kMoveSpeeds, 400, integrateCase);
}
// ---- lead and turret (step 3b): where a gun aims at a moving target, and how its turret gets there.
//   leadPoint 0x901C20 (own weapon_cpp aiming.h): gun place, target (a ship: its height speed is left out; a turning plane: it is taken to go on
//     turning), shell speed, own velocity -> point to aim at and its distance; target place, velocity and turn come from vtable +34h / +5Ch / Plane +AF8h.
//   orderAngles 0x85ABA0, step 0x85AD80, settle 0x859920 (own turret.h): the turret of a real gun (HorzRotSpeed / VertRotSpeed of deviceclasses.lua)
//     follows the angles to that point for 10 s, through a mount of 2-4 sectors with blind arcs.
constexpr u32 kLeadPoint = 0x901C20, kOrderAngles = 0x85ABA0, kTurretStep = 0x85AD80, kTurretSettle = 0x859920;
constexpr u32 kShipKind = 6, kPlaneKind = 0xF;
std::string leadCase(Run& run, Random& random, const linuxhost::GunData& g) {
    setUp();
    const float speed = g.number("V0", 800.0f) * (random.chance(20) ? 0.001f : 1.0f);   // some below 2 m/s: no lead at all
    auto* v = fresh<float>(16);
    float *gun = v, *own = v + 3, *point = v + 6, *distance = v + 9;
    gun[0] = random.number(-50, 50); gun[1] = random.number(5, 30); gun[2] = random.number(-50, 50);
    own[0] = random.number(-15, 15); own[1] = 0; own[2] = random.number(-15, 15);
    u8* target = fresh<u8>(0xC00);
    U(target, 0) = A(fixed->table);
    const bool plane = random.chance(50);
    U(target, 0x704) = plane ? kPlaneKind : kShipKind;
    U8(target, 0xC8) = 1;                                                  // world matrix is fresh
    const float range = random.number(200.0f, std::max(400.0f, g.number("Range", 8000.0f) * 0.8f));
    const float bearing = random.number(-3.1f, 3.1f);
    Fl(target, 0xFC) = gun[0] + range * std::sin(bearing); Fl(target, 0x100) = plane ? random.number(100, 3000) : 0.0f; Fl(target, 0x104) = gun[2] + range * std::cos(bearing);
    const float targetSpeed = plane ? random.number(50, 200) : random.number(0, 18), course = random.number(-3.1f, 3.1f);
    Fl(target, 0x3E0) = targetSpeed * std::sin(course); Fl(target, 0x3E4) = plane ? random.number(-20, 20) : random.number(-1, 1); Fl(target, 0x3E8) = targetSpeed * std::cos(course);
    if (plane && random.chance(60)) { Fl(target, 0xAF8) = random.number(-0.3f, 0.3f); Fl(target, 0xAFC) = random.number(-0.5f, 0.5f); Fl(target, 0xB00) = random.number(-0.3f, 0.3f); }
    run(kLeadPoint, A(gun), {bits(speed), A(own), A(point), A(distance)}, A(target));
    std::string text = say(plane ? "plane" : "ship") + about(point[0]) + about(point[1]) + about(point[2]) + about(*distance);

    // the turret: unit -> class -> mounts[0] with the sectors; gun +310h tick part
    u8* unit = fresh<u8>(0x1300); u8* cls = fresh<u8>(0x880); u8* mount = fresh<u8>(0x100); u8* gunObject = fresh<u8>(0x800); u8* gunClass = fresh<u8>(0x100);
    U(unit, 0) = A(fixed->table); U(unit, 0x538) = A(cls);
    auto* mounts = fresh<u32>(2); mounts[0] = A(mount);
    U(cls, 0x94) = A(mounts); U(cls, 0x98) = 1; U(cls, 0x9C) = 1;
    const int sectors = 2 + random.below(3);
    auto* s = fresh<float>(5 * sectors);                                   // allows, yawMin, yawMax, pitchMin, pitchMax, round the circle
    float from = -3.14159265f;
    for (int i = 0; i < sectors; ++i) {
        const float to = i + 1 == sectors ? 3.14159265f : from + random.number(0.5f, 6.28318531f / sectors);
        x32::m32(A(s + 5 * i)) = random.chance(25) ? 0u : (random.chance(80) ? 3u : 1u);   // blind, turn and fire, turn only
        s[5 * i + 1] = from; s[5 * i + 2] = to; s[5 * i + 3] = random.number(-0.2f, 0.0f); s[5 * i + 4] = random.number(0.6f, 1.4f);
        from = to;
    }
    U(mount, 0x3C) = A(s); U(mount, 0x40) = sectors;
    U(gunObject, 0) = A(fixed->table); U(gunObject, 0x704) = 0;            // not a remote gun
    U(gunObject, 0x3F0) = A(unit); U(gunObject, 0x3F4) = A(gunClass); U(gunObject, 0x38C) = 0;
    Fl(gunClass, 0x88) = g.horzRotSpeed; Fl(gunClass, 0x8C) = g.vertRotSpeed;
    Fl(gunObject, 0x488) = Fl(gunObject, 0x480) = random.number(-3.1f, 3.1f); Fl(gunObject, 0x48C) = Fl(gunObject, 0x484) = random.number(0.0f, 0.5f);
    const float dx = point[0] - gun[0], dy = point[1] - gun[1], dz = point[2] - gun[2];
    const float yaw = -std::atan2(dx, dz), pitch = std::atan2(dy, std::hypot(dx, dz)) + random.number(0.0f, 0.3f);   // a turret counts its yaw the other way round
    const u32 ordered = run(kOrderAngles, A(gunObject), {bits(yaw), bits(pitch)}) & 0xFF;
    text += say(" ordered %u", ordered);
    for (int tick = 0; tick < 200; ++tick) {
        run(kTurretStep, A(gunObject) + 0x310, {bits(0.05f)});
        run(kTurretSettle, A(gunObject) + 0x310);
        if (tick % 20 == 19) text += about(Fl(gunObject, 0x480)) + about(Fl(gunObject, 0x484));
    }
    return text;
}
void lead() {
    const std::string scripts = env("GAME", "gamedata/scripts"), keys = env("KEYS", "settings_keys.tsv");
    std::string error;
    rules.clear();
    if (!linuxhost::loadShipSettings(scripts, keys, rules, error)) { std::printf("INFRA settings: %s\n", error.c_str()); return; }
    closeness = 1e-4f;
    for (const char* ship : {"Fletcher 1943", "Iowa 1944", "Yamato 1945", "Elco PT 80'"}) {
        guns.clear();
        if (!linuxhost::loadGuns(scripts, ship, guns, error)) { std::printf("INFRA guns of %s: %s\n", ship, error.c_str()); continue; }
        for (const linuxhost::GunData& g : guns) {
            std::printf("  %s / %s: turret %.3f / %.3f rad/s, shell %.0f m/s\n", ship, g.device.c_str(), g.horzRotSpeed, g.vertRotSpeed, g.number("V0"));
            const std::string name = std::string("lead+turret ") + ship + " / " + g.device;
            compare(name.c_str(), kLeadPoint, 60, [&](Run& run, Random& random) { return leadCase(run, random, g); });
        }
    }
}
void ships() { fleet(false); }
void captain() { fleet(true); }
const Group g1("ships", ships), g2("probe", probe), g3("captain", captain), g4("gunnery", gunnery), g5("integrate", integrate), g6("lead", lead);
}  // namespace
