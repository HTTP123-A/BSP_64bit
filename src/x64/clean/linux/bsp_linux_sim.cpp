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
#include "snapshot.h"
#include "posix_k32.h"
#include "../rep_rules.h"
#include "../own/weapons/parts/target_pick.h"
#include <array>
#include <cmath>
#include <limits>
#include <map>
#include <set>
#include <cstddef>
#include <sys/mman.h>
#include <sys/time.h>
#include <signal.h>
#include <ucontext.h>
#include <unistd.h>
#include <atomic>
#include <chrono>
// the Lua bridge's list of missiles in flight (own/weapons/missiles/missile_flight.cpp, Ultra.GetMissilesInFlight) is not part of this host:
// gun_fire.h tells it of each launch; here nobody asks, so a weak no-op (the real one wins when a build links it)
namespace weapons::missile { __attribute__((weak)) void launched(uint32_t, int32_t, int32_t, bool, bool, bool, int32_t) {} __attribute__((weak)) int guidedBy(int32_t, bool) { return 0; } __attribute__((weak)) bool shipHasRoom(int32_t, int32_t) { return true; } }   // same signatures as missile_flight.h (outOfRange: msl_fix; ordered, guidedBy: salvo plan)
// the native Linux player (linux/native_player, bsp_native): told of every served frame. A weak reference: 0 in ./sim, where nothing is collected
extern "C" __attribute__((weak)) void bsp_native_frame(int frame, uint64_t digest, const float* xyzk, int count);

// bsp_ultra.ini: dll/settings.cpp and ultra_x64.cpp as in the x64 player (IniInt with the preset / replace_all tables, Log -> glog); the file is
// G64_INI (linux_sim.sh stages the player's config/game/bsp_ultra.ini for LH_EXTRA=player builds), else none: every key its default
namespace x32 { std::wstring path_map(const std::wstring& guest, bool) { return guest; } }   // runtime/paths.cpp of the x64 program: the game folder is not here

// K3 direct calls (own/shared/k3_direct.h): targets without C++ in this host go to the translated exe (o/k3_exe.cpp, made by linux_sim.mk);
// the call counter of boot\count_calls.txt (clean/count_calls.cpp, Windows boot) is never on here
namespace x32 { bool k3_counting = false; void k3_count(u32) {} }

namespace {
using namespace test;
using test::u32; using test::u8; using test::u64;
constexpr u32 kTopSpeed = 0x80FC30, kShipStep = 0x825F20;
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
namespace ori { const std::string& stub_name(x32::u32 t); void put_fn(x32::u32 va, x32::Fn f); x32::Fn* slot_of(x32::u32 va); int enter(x32::Fn function, x32::Cpu& cpu, int budget); extern x32::u32 g_fault; extern std::string g_note; }
namespace x32 { extern int g_hook; }
namespace x32 { extern u32 g_at; extern Rep* g_rep; }                                           // the oracle's last guest block (rt.cpp): where a run stopped
// replace.ini as the player's game reads it (replace.cpp, rule in ../rep_rules.h): SERVE_INI=<file> (default replace.ini = config/game/replace.ini,
// staged by linux_sim.sh for an LH_EXTRA=player build, the only build that has all of the player's rows); SERVE_INI=all or no file: every row
// of the build (the narrow test builds of the gate, and rows not switched on yet, to test them before they are)
namespace x32 {
void own_first();                                                                                   // rt.cpp of the oracle: REPLACE() bodies before every row
static std::map<u32, const char*>& cameFrom() { static std::map<u32, const char*> m; return m; }
void rep_came_from(u32 va, const char* module) { cameFrom()[va] = module; }                         // weapon_groups.cpp names its old module
static const rep_rules::Switches& serveSwitches() {
    static const auto sw = [] { const char* p = std::getenv("SERVE_INI"); if (p && std::strcmp(p, "all") == 0) return rep_rules::Switches{{"all", 1}};
                                FILE* f = std::fopen(p ? p : "replace.ini", "r");
                                if (!f) return rep_rules::Switches{{"all", 1}};   // no replace.ini staged (linux_sim.sh: not an LH_EXTRA=player build): every row
                                auto s = rep_rules::read(f); std::fclose(f); return s; }();
    return sw;
}
bool rep_on(const char* module, u32 va) { const auto i = va ? cameFrom().find(va) : cameFrom().end(); return rep_rules::on(serveSwitches(), module, va, i != cameFrom().end() ? i->second : ""); }
bool rep_switched_off(const char* module) { const auto i = serveSwitches().find(module); return i != serveSwitches().end() && i->second == 0; }
// the player's choice of rows (replace.cpp replace_install): REPLACE() bodies first, then the newest row; the first one switched on counts. The rows
// not chosen leave the list, so every user of it (serve, the snapshot tests' harness putOurs) runs what the player runs. Rows of this host
// (linux_sim) stay as they are; shared_library rows compete as in the player (its getSingleton rows win 4C1130 / 424C40, lane B 17/12). Returns {addresses ours, addresses left to the exe}.
std::map<u32, std::string> rowsOff;                                       // address -> modules of its rows switched off (the profile names them)
void hooks_to_table();                                                    // ultra_x64.cpp: the Install() functions of the DLL's features register what they hook
std::pair<int, int> pickRowsAsThePlayer() {
    static std::pair<int, int> counts{-1, -1};
    if (counts.first >= 0) return counts;
    hooks_to_table();                                                       // as replace_install: first, so their rows are the newest
    own_first();
    // bisecting (ROWS_EXE=<file of hex addresses>): these stay the exe's on every side; ROWS_LIST=<file>: writes the addresses chosen
    std::set<u32> exeOnly;
    if (const char* p = std::getenv("ROWS_EXE")) if (FILE* f = std::fopen(p, "r")) { char l[64]; while (std::fgets(l, sizeof l, f)) if (const u32 va = static_cast<u32>(std::strtoul(l, nullptr, 16))) exeOnly.insert(va); std::fclose(f); }
    std::map<u32, int> seen;                                                // 1 = the rows seen are off, 2 = one is in
    for (Rep** link = &g_rep; *link;) {
        Rep* r = *link;
        if (std::strcmp(r->module, "linux_sim") == 0) { link = &r->next; continue; }
        int& s = seen[r->va];
        if (s != 2 && rep_on(r->module, r->va) && core_fn(r->va) && !exeOnly.count(r->va)) { s = 2; link = &r->next; continue; }
        if (s == 0) s = 1;
        if (s == 1) { std::string& m = rowsOff[r->va]; if (m.find(r->module) == std::string::npos) m += std::string(m.empty() ? "" : ",") + r->module; }
        *link = r->next;                                                    // off in replace.ini, an older row, or no translation there
    }
    counts = {0, 0};
    for (const auto& [va, s] : seen) ++(s == 2 ? counts.first : counts.second);
    if (const char* p = std::getenv("ROWS_LIST")) if (FILE* f = std::fopen(p, "w")) { for (Rep* r = g_rep; r; r = r->next) if (seen.count(r->va) && seen[r->va] == 2) std::fprintf(f, "%08X %s\n", r->va, r->module); std::fclose(f); }   // address, module
    if (const char* p = std::getenv("ROWS_OFF")) if (FILE* f = std::fopen(p, "w")) { for (const auto& [va, m] : rowsOff) if (seen[va] != 2) std::fprintf(f, "%08X %s\n", va, m.c_str()); std::fclose(f); }   // the addresses left to the exe, the modules of their rows
    return counts;
}
}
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
bool realStep = false;                                                   // group step: the game's ship step 0x825F20 drives instead of the parts below
// the eight function tables of a ship of each family (ships/families.cpp setTables: +0, +10h, +24h, +170h, +1E4h, +310h, +38Ch, +72Ch) and
// the table of its hull controller (its slot 0 = the water forces of that kind)
struct FamilyTables { s32 kind; u32 at[8]; u32 controller; };
constexpr FamilyTables kFamilies[] = {
    {7, {0xCFC3D0, 0xCFC3B8, 0xCFC3B0, 0xCFC3AC, 0xCFC3A4, 0xCFC38C, 0xCFC388, 0xCFC384}, 0xD19630},     // destroyer
    {8, {0xD0BF80, 0xD0BF68, 0xD0BF60, 0xD0BF5C, 0xD0BF54, 0xD0BF3C, 0xD0BF38, 0xD0BF34}, 0xD196EC},     // submarine
    {9, {0xD01630, 0xD01614, 0xD0160C, 0xD01608, 0xD01600, 0xD015E8, 0xD015E4, 0xD015E0}, 0xD19630},     // carrier
    {0xA, {0xCFB738, 0xCFB71C, 0xCFB714, 0xCFB710, 0xCFB708, 0xCFB6F0, 0xCFB6EC, 0xCFB6E8}, 0xD19630},   // cruiser
    {0xB, {0xCFA778, 0xCFA75C, 0xCFA754, 0xCFA750, 0xCFA748, 0xCFA730, 0xCFA72C, 0xCFA728}, 0xD19630},   // cargo
    {0xC, {0xCFFA30, 0xCFFA18, 0xCFFA10, 0xCFFA0C, 0xCFFA04, 0xCFF9EC, 0xCFF9E8, 0xCFF9E4}, 0xD196F4},   // landing ship
    {0xD, {0xCF90B0, 0xCF9094, 0xCF908C, 0xCF9088, 0xCF9080, 0xCF9068, 0xCF9064, 0xCF9060}, 0xD19630},   // battleship
    {0xE, {0xD0C648, 0xD0C630, 0xD0C628, 0xD0C624, 0xD0C61C, 0xD0C604, 0xD0C600, 0xD0C5FC}, 0xD196F0},   // torpedo boat
};
const FamilyTables& familyOf(s32 kind) { for (const FamilyTables& f : kFamilies) if (f.kind == kind) return f; return kFamilies[0]; }
void setFamilyTables(u8* unit, u8* controller, s32 kind) {
    constexpr u32 kAt[8] = {0, 0x10, 0x24, 0x170, 0x1E4, 0x310, 0x38C, 0x72C};
    const FamilyTables& f = familyOf(kind);
    for (int i = 0; i < 8; ++i) U(unit, kAt[i]) = f.at[i];
    U(controller, 0) = f.controller;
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
    if (realStep) setFamilyTables(world->unit, world->ctrl, kindOfType(d.type));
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
        if (realStep) {                                                    // stepShip 0x825F20 (own ships/motion.cpp): helm, forces, drive, steering, heading, wake ...
            run(kShipStep, A(world->unit) + 0x310, {dt});
            seaStep(run, t, dt);
            run(kSimulate, physicsWorld, {dt});
            unitFollowsBody();
            const u8* motion = x32::gp<u8>(*reinterpret_cast<const u32*>(body + 4));
            Sample s;
            std::memcpy(&s[0], body + 0x2C, 12); std::memcpy(&s[3], body + 8 + 24, 12); std::memcpy(&s[6], motion, 24); s[12] = Fl(world->unit, kHelmRudder);
            out.push_back(s);
            if (t % 100 == 99 || t == ticks - 1) { text += say("t%d leg %d throttle ", t + 1, static_cast<int>(leg)) + about(Fl(world->unit, kHelmThrottle)); for (float x : s) text += about(x); }
            continue;
        }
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
double rudderFloor = 1e-4;                                                 // snap: 1e-3 (a rudder of 1e-6 is no rudder; it is noise of an
                                                                          // almost-straight course: the player's ship of IJN12 differs by 9e-7)
struct Grade { double worst; int at; const char* what; int firstOff = 0; };   // firstOff: first tick where a group is more than 1e-3 apart
Grade gradeOf(int ticks) {
    static const char* const kGroups[] = {"place", "heading", "speed", "spin", "rudder"};
    static const int kFirst[] = {0, 3, 6, 9, 12, 13};
    Grade g{0.0, -1, "-"};
    if (trace[0].size() != static_cast<size_t>(ticks) || trace[1].size() != static_cast<size_t>(ticks)) return {1e9, 0, "length"};
    for (int k = 0; k < 5; ++k) {
        const double kFloor[] = {0.01, 1e-4, 1e-3, 1e-4, rudderFloor};       // metres, direction, m/s, rad/s, rudder: below these a difference is no difference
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
        const std::string name = (realStep ? "step " : captain ? "captain " : "ship ") + d.comment;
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
void stepGroup() { realStep = true; fleet(true); realStep = false; }
// ---- snap: the real ship step 0x825F20 and the physics step 0xC5C540 on the state of a real mission (world snapshot, linux/snapshot.cpp; §6 of
// LINUX_TEST_HOST.md). SNAP=<file> (.snp/.bin, .gz, .zst). Every ship of the snapshot (a unit with its family's tables at +0 and +310h) takes the
// game's step each tick, then the world takes the engine's step ([[0xE188A8]+18h], as the frame does at 0x875DFA); the ships' bodies are sampled
// and graded as the other groups (place, heading, speed, spin, rudder). Each case, exe and ours, starts from the loaded pages (ori::cool()).
// Stand-ins kept: the engine's task scheduler 0xC33140 runs tasks at once (as in physics_world.h); yawRateNow 0x811890 = yawFromExeParts (the
// translated RUDDER cave of the oracle returns early, see faultsim rudder_fix); the clock page. env TICKS (100), DT (the game's 0xD0DE84), SNAP_SHIPS (8),
// SNAP_WORLD=0 (no engine step), SNAP_MODE=frame (the game's fixed step 0x875BB0 in place of both), SNAP_X=1 (key X first), SNAP_TOL (1e-3: worse is FAIL).
// key X in the host (SNAP_X=1): the player's unit attacks the nearest unit of another side, by the X path of the game (target_pick.h
// pickUnderCrosshair: directorAllows 0x71C060, the order's kind, the player's +364 test, orderGiven), the exe's functions on both sides, with the
// target written where the game's pick leaves the unit under the crosshair (view +CCh -> +4Ch). The order lands in the unit's WeaponDirector:
// fireTarget +224h (watcher, unit at +238h) and fireTargetIsPrimary +23Ch, which the crew, the captain and the missile groups read.
struct HostMemory {                                                         // the environment of target_pick.h / weapon_groups.h in the host
    struct Result { u32 eax; };
    static u8 r8(u32 a) { return x32::m8(a); }
    static u32 r32(u32 a) { return x32::m32(a); }
    static float rf(u32 a) { return x32::mf(a); }
    static void w32(u32 a, u32 v) { x32::m32(a) = v; }
    static void w8(u32 a, u8 v) { x32::m8(a) = v; }
    static Result call(u32 function, u32 self, const u32* words, int count, int, u32 second = 0) {
        Cpu& c = cpu();
        const Cpu before = c;
        c.esp -= 4 + 4 * static_cast<u32>(count);
        x32::m32(c.esp) = 0x0FFF0000;
        for (int i = 0; i < count; ++i) x32::m32(c.esp + 4 + 4 * static_cast<u32>(i)) = words[i];
        c.ecx = self; c.edx = second;
        (*ori::slot_of(function))(c);
        const u32 eax = c.eax;
        c = before;
        return {eax};
    }
};
constexpr u32 kPlayer = 0xE188D8, kView = 0xE198C4, kSide = 0x54;
u32 directorOf(u32 unit) { HostMemory e; return e.call(e.r32(e.r32(unit) + 0x114), unit, nullptr, 0, 1).eax; }
struct XPick { u32 me = 0, target = 0, given = 0, director = 0, fireTarget = 0, weapons = 0, weaponsTarget = 0; u8 primary = 0; bool tookShip = false, bySetter = false; };
XPick pressX(const std::vector<std::pair<u32, s32>>& ships) {
    HostMemory e;
    XPick x;
    x.me = e.r32(kPlayer);
    const u32 view = e.r32(kView), pick = view ? e.r32(view + target_pick::at::viewUnitPick) : 0;
    if (!x.me || !pick) return x;
    // the player may steer a gun or a squadron at that moment: then he takes the helm of the first ship that has an enemy ship (as the ship
    // key would), so that the order lands in a ship's Director
    const auto isShip = [&](u32 unit) { for (const auto& sh : ships) if (sh.first == unit) return true; return false; };
    if (!isShip(x.me))
        for (const auto& [unit, kind] : ships) {
            bool hasEnemy = false;
            for (const auto& other : ships) hasEnemy |= e.r32(other.first + kSide) != e.r32(unit + kSide);
            if (hasEnemy) { x.me = unit; e.w32(kPlayer, unit); x.tookShip = true; break; }
        }
    const auto placeOf = [](u32 unit) { return std::array<float, 3>{x32::mf(unit + 0xCC + 0x30), x32::mf(unit + 0xCC + 0x34), x32::mf(unit + 0xCC + 0x38)}; };
    float best = 1e30f;
    for (const auto& [unit, kind] : ships)
        if (unit != x.me && e.r32(unit + kSide) != e.r32(x.me + kSide)) {
            const auto a = placeOf(unit), b = placeOf(x.me);
            const float d = std::hypot(a[0] - b[0], a[2] - b[2]);
            if (d < best) { best = d; x.target = unit; }
        }
    if (!x.target) return x;
    e.w32(pick + target_pick::at::pickUnderCrosshair, x.target);
    u32* record = fresh<u32>(8);
    x.given = target_pick::pickUnderCrosshair(e, A(record));
    x.director = e.r32(x.me + 0x738);                                      // Ship +738h: the Director (weapons/director), fireTarget watcher +224h
    if (!x.given && x.director) {                                          // the game refused the order of the player's path for this ship: the
        const u32 words[2] = {x.target, 1};                                // same field by the director's own setFireTarget 0x835860 (target, primary)
        e.call(0x835860, x.director, words, 2, 1);
        x.bySetter = true;
    }
    x.weapons = directorOf(x.me);                                          // WeaponDirector (unit vcall +114h): its fireTarget vcall +2Ch, as UnitGetAttackTarget
    if (x.weapons && linuxhost::inSnapshot(x.weapons)) x.weaponsTarget = e.call(e.r32(e.r32(x.weapons) + 0x2C), x.weapons, nullptr, 0, 1).eax;
    if (x.director && linuxhost::inSnapshot(x.director)) { x.fireTarget = e.r32(x.director + 0x224 + 0x14); x.primary = e.r8(x.director + 0x23C); }
    return x;
}
// the frame's job pool (appc_jobs.h): Dispatch 0xBE3150 (thiscall, byte wake, ret 4) wakes the workers (ResumeThread / events) and drains
// with DrainAndWait 0xBE2FA0. The host has no workers: the calling thread drains the queue in the exe's order (pending-1 down to 0: entry
// +24h target, +28h argument, target vcall 0) and returns; the same stand-in on both sides.
void dispatchAtOnce(Cpu& c) {
    const u32 pool = c.ecx, esp = c.esp;
    for (u32 n = x32::m32(pool + 0x20); n > 0; n = x32::m32(pool + 0x20)) {
        x32::m32(pool + 0x20) = n - 1;
        const u32 slot = pool + (n - 1) * 8, target = x32::m32(slot + 0x24), argument = x32::m32(slot + 0x28);
        callExe(c, x32::m32(x32::m32(target)), target, {argument});
        x32::m32(slot + 0x24) = 0; x32::m32(slot + 0x28) = 0;
    }
    c.esp = esp + 8;
}
// the engine's stop watch [0x109E9F8] is made per thread by the game; a snapshot may hold none: the tests' one (physics_world.h makeWorld)
// and so is the engine's +0Ch holder of the timing tree ([0x109E9FC] = the engine): in the snapshot of IJN12 both are 0 (taken between frames)
// The world of the 64-bit game has no tasks for the engine's threads (collisions +C0h, solver +45Ch: count 0; our C++ steps it on one
// thread), and the exe's step divides the work by that count (0xC57790 idiv): both sides get the two tasks of the tests' world
// (makeTasks, tables 0xD7A110 / 0xD7A088), which the scheduler stand-in runs at once.
void tasksIfNone(u32 worldAt) {
    if (!worldAt) return;
    auto* w = x32::gp<game::physics::World>(worldAt);
    game::physics::CollisionSystem* c = w->collisions.get();
    if (c && c->tasks.count == 0) { makeTasks(c->tasks, c->taskList, 0xD7A110, 2); for (game::physics::CollideTask& t : c->tasks) setRef(t.system, c); }
    if (w->tasks.count == 0) { makeTasks(w->tasks, w->taskList, 0xD7A088, 2); for (game::physics::SolveTask& t : w->tasks) setRef(t.world, w); }
}
// The collision system's 6x6 table of shape-pair testers: since 1547db327 our startCollisions fills it as the exe does (C38070), and snapshots
// from B10.30 on carry it. An older snapshot has an empty table, and the exe's collide_pairs 0xC44090 then finds no contacts (a ship sinks
// in the exe and rests on its contact in ours): such a snapshot is reported, not patched (the test-side fill is gone: one path).
bool collisionTestersEmpty(u32 worldAt) {
    const u32 c = worldAt ? x32::m32(worldAt + 0x444) : 0;
    if (!c) return false;
    for (u32 i = 0; i < 36; ++i) if (x32::m32(c + 4 * i)) return false;
    return true;
}
void stopWatchIfNone() {
    const u32 engine = x32::m32(0x109E9FC);
    if (x32::m32(0x109E9F8) && (!engine || x32::m32(engine + 0xC))) return;
    auto* nodes = fresh<u32>(0x200);
    nodes[0] = nodes[1] = addressOf(nodes);
    if (!x32::m32(0x109E9F8)) {
        auto* watch = fresh<u32>(0x40);
        for (int i = 1; i < 0x40; ++i) watch[i] = addressOf(nodes);
        x32::m32(0x109E9F8) = addressOf(watch);
    }
    if (engine && !x32::m32(engine + 0xC)) { auto* holder = fresh<u32>(4); holder[0] = addressOf(nodes); x32::m32(engine + 0xC) = addressOf(holder); }
}
// debugging (SNAP_TRACE=729BC0,...: up to 4 functions): the last calls of each (ecx, first stack words), printed after the exe's run, so a fault
// deep in a big translated function can be tied to the object it was given
int lastTick = 0; u32 lastHeap = 0;
struct TraceRow { u32 va = 0; x32::Fn old = nullptr; u32 calls = 0; u32 last[8][4] = {}; };
TraceRow traceRows[4];
template <int N> void traced(Cpu& c) {
    TraceRow& r = traceRows[N];
    u32* e = r.last[r.calls++ % 8];
    e[0] = c.ecx; e[1] = x32::m32(c.esp + 4); e[2] = x32::m32(c.esp + 8); e[3] = x32::m32(c.esp);
    r.old(c);
}
void installTraces() {
    static const x32::Fn kTraced[4] = {traced<0>, traced<1>, traced<2>, traced<3>};
    int n = 0;
    for (const char* k = std::getenv("SNAP_TRACE"); k && *k && n < 4;) {
        char* end; const u32 va = static_cast<u32>(std::strtoul(k, &end, 16)); if (end == k) break;
        traceRows[n].va = va; traceRows[n].old = x32::core_fn(va); x32::set_fn(va, kTraced[n], "linux_sim trace"); keepStandIn(va); ++n;
        k = *end ? end + 1 : end;
    }
}
void printTraces() {
    for (TraceRow& r : traceRows) {
        if (!r.va) continue;
        std::printf("  trace %08X: %u calls; last:", r.va, r.calls);
        for (u32 i = r.calls > 8 ? r.calls - 8 : 0; i < r.calls; ++i) std::printf(" [ecx %08X a1 %08X a2 %08X ret %08X]", r.last[i % 8][0], r.last[i % 8][1], r.last[i % 8][2], r.last[i % 8][3]);
        std::printf("\n");
        r.calls = 0;
    }
}
int tornLists(u32 physics, std::string& what);                            // below: torn snapshot check
constexpr u32 kPhysicsWorldOfGame = 0x18, kFrameStep = 0xD0DE84, kFixedStep = 0x875BB0;   // fixed step: stdcall (float frame seconds), ret 4
// the fixed step on our side: own/scene/step_jobs.cpp runFixedSteps (17/12; before, the exe's step ran with ours below it)
void snapGroup() {
    const auto [rowsOn, rowsOff] = x32::pickRowsAsThePlayer();
    std::printf("snap: our side runs the player's rows by %s: %d addresses ours, %d left to the exe\n", env("SERVE_INI", "replace.ini"), rowsOn, rowsOff);
    const char* path = std::getenv("SNAP");
    if (!path) { std::printf("INFRA snap: no SNAP=<file>\n"); return; }
    linuxhost::SnapshotInfo info;
    std::string error;
    if (!linuxhost::loadSnapshot(path, info, error)) { std::printf("INFRA snap: %s\n", error.c_str()); return; }
    std::printf("snapshot %s: mission clock %.1f s, %u regions, image data %llu KB, pages %llu MB in %u granules, lost %llu KB", path, info.missionClock, info.regions,
                info.imageData >> 10, info.heap >> 20, info.granules, info.lost >> 10);
    for (const auto& [area, bytes] : info.lostIn) std::printf(" [%s %llu KB]", area.c_str(), bytes >> 10);
    std::printf("\n");
    x32::set_fn(0xC33140, &runAtOnce, "tasks of the tests"); keepStandIn(0xC33140);
    x32::set_fn(0xBE3150, dispatchAtOnce, "linux_sim"); keepStandIn(0xBE3150);
    installTraces();
    // bisecting by module (SNAP_KEEP_MODULE=ship_hydro,ai_ships,...; SNAP_KEEP_MODULE=list prints the modules and their rows)
    if (const char* k = std::getenv("SNAP_KEEP_MODULE")) {
        std::map<std::string, int> rows;
        const std::string wanted = std::string(",") + k + ",";
        for (x32::Rep* r = x32::g_rep; r; r = r->next) {
            ++rows[r->module];
            if (wanted.find(std::string(",") + r->module + ",") != std::string::npos) keepStandIn(r->va);
        }
        if (std::string(k) == "list") for (const auto& [m, n] : rows) std::printf("  module %s: %d rows\n", m.c_str(), n);
        else std::printf("  exe on both sides: modules %s\n", k);
    }
    // the heel law, as in the fleet groups: our game's default [heel] model=1 (HEEL2) is another law on purpose; against the exe: its law
    // (HEEL2=1: ours, then the spin of floating ships differs by design)
    const bool heel2 = std::getenv("HEEL2") != nullptr;
    ships::hydro::setHeelLawForTest({heel2, heel2});
    // bisecting (SNAP_KEEP_EXE=9329C0,78C890,...): these functions stay the exe's on our side too, so a difference that goes away names its row
    for (const char* k = std::getenv("SNAP_KEEP_EXE"); k && *k;) { char* end; const u32 va = static_cast<u32>(std::strtoul(k, &end, 16)); if (end == k) break; keepStandIn(va); std::printf("  exe on both sides: %08X\n", va); k = *end ? end + 1 : end; }
    if (!std::getenv("YAW_CAVE")) { x32::set_fn(kYawRate, yawFromExeParts, "linux_sim"); keepStandIn(kYawRate); }
    mmap(reinterpret_cast<void*>(static_cast<uintptr_t>(kClock & ~0xFFFu)), 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    std::vector<std::pair<u32, s32>> ships;                                  // unit, kind
    for (const FamilyTables& f : kFamilies)
        for (u32 unit : linuxhost::findObjects(f.at[0], 0x310, f.at[5])) {
            const u32 controller = x32::m32(unit + 0x1018);
            const bool alive = controller && linuxhost::inSnapshot(controller) && linuxhost::inSnapshot(x32::m32(controller + 0x2C));
            std::printf("  ship %08X kind %X side %u class %08X controller %08X body %08X%s\n", unit, f.kind, x32::m32(unit + kSide), x32::m32(unit + 0x538), controller,
                        controller && linuxhost::inSnapshot(controller) ? x32::m32(controller + 0x2C) : 0, alive ? "" : " (no body in the snapshot: left out)");
            if (alive) ships.push_back({unit, f.kind});
        }
    const std::vector<std::pair<u32, s32>> allShips = ships;                // targets for key X: every ship
    ships.resize(std::min<size_t>(ships.size(), std::atoi(env("SNAP_SHIPS", "8"))));
    const u32 game = x32::m32(kGame), physics = game ? x32::m32(game + kPhysicsWorldOfGame) : 0;
    std::printf("Game %08X physics world %08X, %zu ships\n", game, physics, ships.size());
    if (ships.empty() || !linuxhost::inSnapshot(physics)) { std::printf("INFRA snap: no ship or no physics world in the snapshot\n"); return; }
    if (std::string torn; tornLists(physics, torn)) std::printf("snap: torn snapshot (INFRA for long runs), physics lists broken at load:%s\n", torn.c_str());
    const int ticks = std::atoi(env("TICKS", "100"));
    const float gameDt = x32::mf(kFrameStep), dt = std::getenv("DT") ? static_cast<float>(std::atof(env("DT", "0.05"))) : (gameDt > 0 && gameDt < 1 ? gameDt : 0.05f);
    const bool forcesInstead = std::getenv("SNAP_FORCES") != nullptr;      // debugging: the motion's force and torque (+38h) in place of speed and spin
    const bool pressKeyX = std::getenv("SNAP_X") != nullptr;                // SNAP_X=1: the player presses X on the nearest enemy before the ticks
    const bool wholeFrame = std::string(env("SNAP_MODE", "ships")) == "frame";
    const bool worldStep = std::string(env("SNAP_WORLD", "1")) != "0";                // SNAP_WORLD=0: the ship steps only (no engine step)
    // the same code on the same state for a few seconds of game: numbers (ULP .. 1e-3), not behaviour; SNAP_TOL=0.15 for long runs that may part
    const double tolerance = std::atof(env("SNAP_TOL", "1e-3"));
    rudderFloor = 1e-3;
    // frame mode: what the fixed step updates, from its own lists (5 waves at 0xF876C8 + 68h each: entry +8 next, +28h object; wave 1 = ships,
    // 2 = planes, 0 = shots, 3 = guns, 4 = other), ships and planes (SNAP_SHOTS=1: shots too). Sampled from the unit's world matrix (+CCh:
    // rows right, up, front, place): place, front, velocity by difference, up; graded as place / heading / speed / spin(= up) groups
    struct Actor { u32 at; const char* what; };
    std::vector<Actor> actors;
    if (wholeFrame) {
        const bool shots = std::getenv("SNAP_SHOTS") != nullptr;
        static const char* const kWave[] = {"shot", "ship", "plane", "gun", "other"};
        for (int w = 0; w < 5; ++w) {
            if (w == 3 || w == 4 || (w == 0 && !shots)) continue;
            const u32 head = 0xF876F4 + 0x68 * static_cast<u32>(w);
            int n = 0;
            for (u32 e = x32::m32(head - 0x2C); e != head && n < 5000 && linuxhost::inSnapshot(e); e = x32::m32(e + 8), ++n)
                if (const u32 o = x32::m32(e + 0x28); linuxhost::inSnapshot(o)) actors.push_back({o, kWave[w]});
        }
        std::printf("frame mode: %zu actors from the update lists\n", actors.size());
    } else
        for (const auto& [unit, kind] : ships) actors.push_back({unit, "ship"});
    std::vector<std::vector<Sample>> sampled[2];
    closeness = static_cast<float>(tolerance);
    for (int precision = 0; precision < 2; ++precision) {
        int round = 0;
        compare((std::string(wholeFrame ? "snap frame" : "snap ships") + (precision ? " pc53" : " pc24")).c_str(), wholeFrame ? kFixedStep : kShipStep, 1 + precision, [&](Run& run, Random&) {
            if (precision && round++ < 2) return std::string("skip");
            if (run.own && std::getenv("SNAP_EXE_ONLY")) { std::printf("  exe run: last guest block %08X, tick %d, oracle heap used %u KB of 32768 then\n", x32::g_at, lastTick, (lastHeap - 0x0D000000) >> 10); printTraces(); return std::string("skip"); }   // debugging: the exe's run alone (x32::g_at stays its own)
            linuxhost::backToSnapshot();
            stopWatchIfNone();
            tasksIfNone(physics);
            if (std::getenv("SNAP_SHOW_TESTERS") && !run.own && round <= 1) {      // the 6x6 table as the snapshot has it (before any fill)
                const u32 cs = physics ? x32::m32(physics + 0x444) : 0;
                std::printf("  testers of collision system %08X:", cs);
                for (u32 i = 0; cs && i < 36; ++i) if (x32::m32(cs + 4 * i)) std::printf(" [%u]=%08X", i, x32::m32(cs + 4 * i));
                std::printf("\n");
            }
            if (collisionTestersEmpty(physics) && round <= 1 && !run.own) std::printf("  snapshot without collision testers (older than B10.30): ships may rest or sink differently (INFRA for long runs)\n");
            *x32::gp<u64>(kClock) = std::strtoull(env("SNAP_CLOCK", "36000000000"), nullptr, 0);   // the clock page is not part of the snapshot: same start on both sides
            std::string text;
            if (pressKeyX) {
                const XPick x = pressX(allShips);
                text += say("X: player %08X target %08X given %08X director %08X fireTarget %08X primary %u weapons target %08X ", x.me, x.target, x.given, x.director, x.fireTarget, x.primary, x.weaponsTarget);
                if (!run.own) std::printf("  key X: player %08X%s (side %u) -> target %08X: order %s, director %08X fireTarget +224h -> %08X, +23Ch %u; WeaponDirector %08X fireTarget %08X\n", x.me, x.tookShip ? " (took the helm of this ship)" : "", x.me ? x32::m32(x.me + kSide) : 0,
                                          x.target, x.given ? "given (X path)" : x.bySetter ? "refused, set by 0x835860" : "NOT given", x.director, x.fireTarget, x.primary, x.weapons, x.weaponsTarget);
            }
            std::vector<std::vector<Sample>>& out = sampled[run.own ? 1 : 0];
            out.assign(actors.size(), {});
            for (int t = 0; t < ticks; ++t) {
                x32::m32(kStep) += 1;
                *x32::gp<u64>(kClock) += static_cast<u64>(dt * 1e7f);
                lastTick = t; lastHeap = x32::m32(0x0D000000);                 // where a run that stops stopped, and the oracle's heap then
                if (wholeFrame) run(kFixedStep, 0, {dt});                    // SNAP_MODE=frame: the game's whole fixed step (units, AI, weapons, engine, ...)
                else {
                    for (const auto& [unit, kind] : ships) run(kShipStep, unit + 0x310, {dt});
                    if (worldStep) run(kSimulate, physics, {dt});
                }
                for (size_t i = 0; i < actors.size() && wholeFrame; ++i) {
                    if (std::strcmp(actors[i].what, "ship") == 0) continue;      // ships: from their bodies below (speed and spin of the engine)
                    const u32 m = actors[i].at + 0xCC;
                    Sample s;
                    for (int k = 0; k < 3; ++k) { s[k] = x32::mf(m + 0x30 + 4 * k); s[3 + k] = x32::mf(m + 0x20 + 4 * k); s[9 + k] = x32::mf(m + 0x10 + 4 * k); }
                    for (int k = 0; k < 3; ++k) s[6 + k] = out[i].empty() ? 0.0f : (s[k] - out[i].back()[k]) / dt;
                    s[12] = 0.0f;
                    out[i].push_back(s);
                    if (t == ticks - 1) { text += say("%s %08X ", actors[i].what, actors[i].at); for (float x : s) text += about(x); }
                }
                for (size_t i = 0; i < actors.size(); ++i) {
                    if (wholeFrame && std::strcmp(actors[i].what, "ship") != 0) continue;
                    const u32 controller = x32::m32(actors[i].at + 0x1018), bodyAt = controller ? x32::m32(controller + 0x2C) : 0;
                    Sample s;
                    s.fill(std::numeric_limits<float>::quiet_NaN());                 // no body any more (sunk, removed): a gap the grade sees
                    if (!bodyAt || !x32::m32(bodyAt + 4)) { out[i].push_back(s); continue; }
                    const u8* body = x32::gp<u8>(bodyAt);
                    const u8* motion = x32::gp<u8>(*reinterpret_cast<const u32*>(body + 4));
                    std::memcpy(&s[0], body + 0x2C, 12); std::memcpy(&s[3], body + 8 + 24, 12); std::memcpy(&s[6], motion + (forcesInstead ? 0x38 : 0), 24); s[12] = x32::mf(actors[i].at + kHelmRudder);   // SNAP_FORCES=1: force, torque
                    out[i].push_back(s);
                    if (t == ticks - 1) { text += say("ship %08X ", actors[i].at); for (float x : s) text += about(x); }
                }
            }
            if (const char* d = std::getenv("SNAP_DIFF")) {                    // debugging: SNAP_DIFF=address,bytes: which words of it differ at the end
                static std::vector<u32> seen[2];
                char* end; const u32 at = static_cast<u32>(std::strtoul(d, &end, 16)), n = *end ? static_cast<u32>(std::strtoul(end + 1, nullptr, 16)) : 0x100;
                seen[run.own].assign(x32::gp<u32>(at), x32::gp<u32>(at) + n / 4);
                if (run.own) for (u32 k = 0; k < n / 4; ++k) if (seen[0][k] != seen[1][k])
                    std::printf("  diff %08X+%03X: exe %08X (%g) ours %08X (%g)\n", at, 4 * k, seen[0][k], std::bit_cast<float>(seen[0][k]), seen[1][k], std::bit_cast<float>(seen[1][k]));
            }
            if (run.own) {
                std::map<std::string, std::array<int, 2>> tally;                   // per kind: passed, failed
                int exeStopped = 0;
                for (size_t i = 0; i < actors.size(); ++i) {
                    if (sampled[0][i].size() != static_cast<size_t>(ticks) || sampled[1][i].size() != static_cast<size_t>(ticks)) {   // a side stopped early
                        if (sampled[0][i].size() != static_cast<size_t>(ticks)) { ++exeStopped; continue; }       // the exe itself stopped: no case (NOCASE below)
                        std::printf("  %s %s %08X: FAIL ours ended after %zu ticks\n", precision ? "pc53" : "pc24", actors[i].what, actors[i].at, sampled[1][i].size());
                        ++tally[actors[i].what][1];
                        continue;
                    }
                    trace[0] = sampled[0][i]; trace[1] = sampled[1][i];
                    const Grade g = gradeOf(ticks);
                    const bool bad = !(g.worst <= tolerance);
                    ++tally[actors[i].what][bad];
                    if (!bad && actors.size() > 16 && !std::getenv("SNAP_ALL")) continue;     // many actors: only those that fail are named
                    const Sample &e = trace[0].back(), &o = trace[1].back(), &s0 = trace[0].front();
                    std::printf("  %s %s %08X: %s worst %s %.2e at tick %d (first above 1e-3: %d) | start %.1f %.1f %.1f | end exe %.1f %.2f %.1f speed %.2f | ours %.1f %.2f %.1f speed %.2f\n",
                                precision ? "pc53" : "pc24", actors[i].what, actors[i].at, bad ? "FAIL" : verdict(g.worst), g.what, g.worst, g.at, g.firstOff, s0[0], s0[1], s0[2],
                                e[0], e[1], e[2], std::hypot(e[6], e[8]), o[0], o[1], o[2], std::hypot(o[6], o[8]));
                }
                if (exeStopped) std::printf("  %s: the exe's run stopped early for %d actors (state of the case below)\n", precision ? "pc53" : "pc24", exeStopped);
                if (exeStopped) std::printf("  %s: last guest block of the run %08X\n", precision ? "pc53" : "pc24", x32::g_at);
                if (exeStopped && lastHeap > 0x0D000000 + 0x2000000 - 0x10000)    // the oracle's heap (32 MB, never reused) is full: INFRA, not the game
                    std::printf("  INFRA %s: the oracle's heap is full at tick %d (about 22 KB a frame of IJN12): keep a snapshot case under ~500 ticks\n", precision ? "pc53" : "pc24", lastTick);
                for (const auto& [what, n] : tally) std::printf("  %s %ss: %d within %g, %d above it\n", precision ? "pc53" : "pc24", what.c_str(), n[0], tolerance, n[1]);
            }
            return text;
        });
    }
}
// ---- serve: the headless "game server" of the Ubuntu port. Loads a snapshot (SNAP=), runs SERVE_FRAMES whole fixed steps 0x875BB0 with every C++ row
// of this build in place (native) and the exe's translation for the rest, and writes one state digest per frame (SERVE_OUT, default serve_digest.txt):
// FNV-1a over the pose and speed of every ship body and the world matrix of every plane (and shot: SERVE_SHOTS=1). No exe side, no grading.
// SERVE_PROFILE=1 (default on): where the time goes (SIGPROF samples at 1 kHz, by host instruction pointer: x32::f_<va> = the exe's translation,
// the rest = our C++ or the runtime) and how often (every call that goes through x32::hooked, counted by target: translated or ours by what stands
// in its slot). Prints the share of each and the top translated functions by time: the port's next targets.
// Limits of the oracle runtime under it: 1.5 s CPU per stay in the guest (SERVE_CHUNK frames per stay, default 10) and its 32 MB bump heap that
// never reuses memory (~22 KB per IJN12 frame: about 500 frames from the gate snapshot), reported as INFRA when hit.
struct ServeSym { uint64_t at; u32 va; const char* name; };              // va != 0: the exe's translated function at va
std::vector<ServeSym> serveSyms;
std::vector<std::string> serveNames;
std::array<std::atomic<uint32_t>, 1 << 20>* serveSamples = nullptr;   // per index of serveSyms (capped)
std::atomic<uint64_t> serveTicks{0}, serveMisses{0};
std::map<u32, std::array<uint64_t, 2>> serveCalls;                      // target -> calls translated, calls ours
bool serveCounting = false;
void loadServeSymbols() {
    char self[4096] = {}; if (readlink("/proc/self/exe", self, sizeof self - 1) <= 0) return;
    FILE* f = popen((std::string("nm -n --defined-only -C '") + self + "' 2>/dev/null").c_str(), "r");
    if (!f) return;
    char line[4096];
    serveNames.reserve(80000);
    std::vector<std::pair<uint64_t, std::string>> rows;
    while (std::fgets(line, sizeof line, f)) {
        char* end; const uint64_t at = std::strtoull(line, &end, 16);
        if (end[0] != ' ' || !std::strchr("TtWw", end[1])) continue;
        std::string name(end + 3); while (!name.empty() && (name.back() == '\n' || name.back() == '\r')) name.pop_back();
        rows.push_back({at, name});
    }
    pclose(f);
    serveNames.resize(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        serveNames[i] = rows[i].second;
        u32 va = 0;
        if (serveNames[i].rfind("x32::f_00", 0) == 0) va = static_cast<u32>(std::strtoul(serveNames[i].c_str() + 7, nullptr, 16));
        serveSyms.push_back({rows[i].first, va, serveNames[i].c_str()});
    }
}
void onServeSample(int, siginfo_t*, void* context) {
    const uint64_t ip = static_cast<uint64_t>(static_cast<ucontext_t*>(context)->uc_mcontext.gregs[REG_RIP]);
    serveTicks.fetch_add(1, std::memory_order_relaxed);
    size_t lo = 0, hi = serveSyms.size();
    if (!hi || ip < serveSyms[0].at) { serveMisses.fetch_add(1, std::memory_order_relaxed); return; }
    while (hi - lo > 1) { const size_t m = (lo + hi) / 2; (serveSyms[m].at <= ip ? lo : hi) = m; }
    if (lo < serveSamples->size()) (*serveSamples)[lo].fetch_add(1, std::memory_order_relaxed);
}
}  // namespace
namespace { namespace serveheap { bool fake(u32 va); } namespace posiximports { bool fake(u32 va); } }
extern "C" void __real__ZN3x326hookedERNS_3CpuEjPFvS1_E(x32::Cpu& c, u32 target, x32::Fn fn);
extern "C" void __wrap__ZN3x326hookedERNS_3CpuEjPFvS1_E(x32::Cpu& c, u32 target, x32::Fn fn) {   // linux_sim.mk: -Wl,--wrap=x32::hooked
    if (serveCounting) {
        const x32::Fn* slot = ori::slot_of(target);
        const x32::Fn now = fn ? fn : slot ? *slot : nullptr;
        ++serveCalls[target][(now && now != x32::core_fn(target)) || serveheap::fake(target) || posiximports::fake(target) ? 1 : 0];   // fake: our import stand-ins
    }
    __real__ZN3x326hookedERNS_3CpuEjPFvS1_E(c, target, fn);
}
namespace {
// ---- the server's heap: HeapAlloc / HeapFree / HeapReAlloc / HeapSize of the game in an arena of its own that reuses freed blocks (size classes of
// 16 bytes up to 4 KB, then free blocks by size). The oracle's own heap only grows (32 MB, ~500 frames). The game's import table entries of the
// four functions are pointed at host functions (addresses kept in the dispatcher's far table); a block of the old heap goes to the old function.
namespace serveheap {
constexpr u32 kHeader = 16, kSmallest = 16, kSmallLimit = 4096;
u32 base = 0, size = 0, top = 0, inUse = 0, highWater = 0;
std::vector<u32> small[kSmallLimit / kSmallest + 1];
std::multimap<u32, u32> big;                                              // capacity -> block
u32 oldAlloc = 0, oldFree = 0, oldReAlloc = 0, oldSize = 0, oldQuery = 0;
u64 allocs = 0, frees = 0;
bool mine(u32 p) { return p >= base + kHeader && p < base + size; }
u32& requested(u32 p) { return x32::m32(p - 16); }                       // the same header word as the oracle's heap (its HeapSize reads it)
u32& capacity(u32 p) { return x32::m32(p - 12); }
void reset() { top = base; inUse = 0; for (auto& v : small) v.clear(); big.clear(); }
bool open() {
    if (base) return true;
    for (u32 bytes : {0x20000000u, 0x10000000u, 0x8000000u}) {           // wherever the kernel finds room below 2 GB (MAP_32BIT): guest pointers are 32 bits
        void* at = mmap(nullptr, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT | MAP_NORESERVE, -1, 0);
        if (at != MAP_FAILED) { base = static_cast<u32>(reinterpret_cast<uintptr_t>(at)); size = bytes; break; }
    }
    reset();
    return base != 0;
}
u32 take(u32 n, bool zero) {
    const u32 want = std::max(kSmallest, (n + 15) & ~15u);
    u32 p = 0;
    if (want <= kSmallLimit) {
        auto& list = small[want / kSmallest];
        if (!list.empty()) { p = list.back(); list.pop_back(); }
    } else if (auto it = big.lower_bound(want); it != big.end() && it->first <= want + want / 4) { p = it->second; big.erase(it); }   // up to a quarter too big
    if (!p) {
        if (top + kHeader + want > base + size) return 0;
        p = top + kHeader; top += kHeader + want; capacity(p) = want;
    }
    requested(p) = n; inUse += capacity(p); highWater = std::max(highWater, top - base); ++allocs;
    if (zero) std::memset(x32::gp(p), 0, n);
    return p;
}
void give(u32 p) {
    const u32 c = capacity(p); inUse -= c; ++frees;
    if (c <= kSmallLimit) small[c / kSmallest].push_back(p); else big.insert({c, p});
}
u32 arg(const Cpu& c, int i) { return x32::m32(c.esp + 4 + 4 * i); }
void back(Cpu& c, u32 result, int words) { c.eax = result; c.esp += 4 + 4 * words; }
void heapAlloc(Cpu& c) { back(c, take(arg(c, 2), arg(c, 1) & 8), 3); }   // (heap, flags, bytes): HEAP_ZERO_MEMORY = 8
// foreignFree (bsp_native, posix_k32.h mode): a block of the snapshot's heap (taken before the snapshot, by the oracle's heap at 0x0D000000) is
// given back here, as the oracle did (filled with DD, never reused), instead of through the oracle's import stand-in: the last one on the path
bool foreignFree = false; u64 foreignFrees = 0;
void heapFree(Cpu& c) {
    const u32 p = arg(c, 2); if (!p) return back(c, 1, 3);
    if (mine(p)) { give(p); return back(c, 1, 3); }
    if (!foreignFree) return x32::call(c, oldFree);
    constexpr u32 kOracleHeap = 0x0D000000, kOracleHeapBytes = 0x2000000;
    if (p >= kOracleHeap + 16 && p < kOracleHeap + kOracleHeapBytes && x32::m32(p - 16) <= kOracleHeap + kOracleHeapBytes - p) std::memset(x32::gp(p), 0xDD, x32::m32(p - 16));
    ++foreignFrees; back(c, 1, 3);
}
void heapSize(Cpu& c) { const u32 p = arg(c, 2); if (!mine(p)) return x32::call(c, oldSize); back(c, requested(p), 3); }
void heapReAlloc(Cpu& c) {                                               // (heap, flags, block, bytes)
    const u32 p = arg(c, 2), n = arg(c, 3);
    const bool zero = arg(c, 1) & 8;
    if (p && mine(p) && n <= capacity(p)) { const u32 was = requested(p); if (zero && n > was) std::memset(x32::gp(p + was), 0, n - was); requested(p) = n; return back(c, p, 4); }
    const u32 q = take(n, zero);
    if (q && p) {
        const u32 was = x32::m32(p - 16);                                // ours and the oracle's heap keep the size in the same header word
        std::memmove(x32::gp(q), x32::gp(p), std::min(was, n));
        if (mine(p)) give(p);
    }
    back(c, q, 4);
}
// VirtualQuery(address, info, bytes): the oracle has none (the hybrid's patch code at 0x1252B34 asks whether a page is there); the answer is
// one committed read-write page where the guest has memory, MEM_FREE where it has none
void virtualQuery(Cpu& c) {
    const u32 address = arg(c, 0), info = arg(c, 1), bytes = arg(c, 2);
    if (bytes < 28 || !info) return back(c, 0, 3);
    const u32 page = address & ~0xFFFu;
    unsigned char resident = 0;
    const bool mapped = mincore(x32::gp(page), 0x1000, &resident) == 0;
    const u32 answer[7] = {page, mapped ? page : 0, mapped ? 4u : 0u, 0x1000, mapped ? 0x1000u : 0x10000u, mapped ? 4u : 1u, mapped ? 0x20000u : 0u};
    std::memcpy(x32::gp(info), answer, sizeof answer);                    // base, allocation base, protection, size, MEM_COMMIT/MEM_FREE, PAGE_READWRITE/NOACCESS, MEM_PRIVATE
    back(c, 28, 3);
}
// points the game's import table entries at the functions above (again after every return to the snapshot: the table page may be restored)
int install() {
    if (!open()) return 0;
    struct Row { const char* name; x32::Fn fn; u32* old; u32 fake; };
    static Row rows[] = {{"HeapAlloc", heapAlloc, &oldAlloc, 0x0FFE0000}, {"HeapFree", heapFree, &oldFree, 0x0FFE0010},
                         {"HeapReAlloc", heapReAlloc, &oldReAlloc, 0x0FFE0020}, {"HeapSize", heapSize, &oldSize, 0x0FFE0030},
                         {"VirtualQuery", virtualQuery, &oldQuery, 0x0FFE0040}};
    int patched = 0;
    mprotect(reinterpret_cast<void*>(static_cast<uintptr_t>(0xCE2000)), 0x1000, PROT_READ | PROT_WRITE);   // the import table page of the image is read-only
    for (u32 at = 0xCE2000; at < 0xCE3000; at += 4)
        for (Row& r : rows) {
            const u32 v = x32::m32(at);
            if (v == r.fake) { ++patched; continue; }
            if (ori::stub_name(v) != r.name) continue;
            *r.old = v; ori::put_fn(r.fake, r.fn); x32::m32(at) = r.fake; ++patched;
        }
    return patched;
}
bool fake(u32 va) { return va - 0x0FFE0000u < 0x50u; }                   // one of the entries above (our C++, not the exe)
}  // namespace serveheap
// ---- kernel32 with Linux itself (plan P1, linux/posix_k32.h): locks, thread id, clock, interlocked calls. The import table entries of these
// names point at the functions below (fake addresses 0x0FFE0100 + 16 n, like serveheap) instead of the oracle's stand-ins (rt.cpp import()).
// SERVE_POSIX=1 (default in bsp_native, 0 in ./sim: the oracle's answers stay the reference of the gate); POSIX_K32_PLANT=cs_noop see posix_k32.h.
namespace posiximports {
std::atomic<uint64_t> calls{0}, stuck{0};
u32 arg(const Cpu& c, int i) { return x32::m32(c.esp + 4 + 4 * i); }
void back(Cpu& c, u32 result, int words) { c.eax = result; c.esp += 4 + 4 * words; ++calls; }
posixk32::Cs* cs(const Cpu& c) { return x32::gp<posixk32::Cs>(arg(c, 0)); }
int32_t* word(const Cpu& c) { return x32::gp<int32_t>(arg(c, 0)); }
void initCs(Cpu& c) { posixk32::csInit(cs(c), 0x020007D0); back(c, 0, 1); }
void initCsSpin(Cpu& c) { posixk32::csInit(cs(c), arg(c, 1) & 0xFFFFFF); back(c, 1, 2); }
void deleteCs(Cpu& c) { posixk32::csDelete(cs(c)); back(c, 0, 1); }
void enterCs(Cpu& c) { posixk32::csEnter(cs(c)); back(c, 0, 1); }
void tryCs(Cpu& c) { back(c, posixk32::csTry(cs(c), static_cast<int32_t>(posixk32::threadId())), 1); }
void leaveCs(Cpu& c) { posixk32::csLeave(cs(c)); back(c, 0, 1); }
void threadId(Cpu& c) { back(c, posixk32::threadId(), 0); }
void processId(Cpu& c) { back(c, posixk32::processId(), 0); }
void fileTime(Cpu& c) { x32::m64(arg(c, 0)) = posixk32::fileTimeNow(); back(c, 0, 1); }
void inc(Cpu& c) { back(c, static_cast<u32>(posixk32::increment(word(c))), 1); }
void dec(Cpu& c) { back(c, static_cast<u32>(posixk32::decrement(word(c))), 1); }
void xchg(Cpu& c) { back(c, static_cast<u32>(posixk32::exchange(word(c), static_cast<int32_t>(arg(c, 1)))), 2); }
void xadd(Cpu& c) { back(c, static_cast<u32>(posixk32::exchangeAdd(word(c), static_cast<int32_t>(arg(c, 1)))), 2); }
void cmpxchg(Cpu& c) { back(c, static_cast<u32>(posixk32::compareExchange(word(c), static_cast<int32_t>(arg(c, 1)), static_cast<int32_t>(arg(c, 2)))), 3); }
struct Row { const char* name; x32::Fn fn; };
const Row rows[] = {{"InitializeCriticalSection", initCs}, {"InitializeCriticalSectionAndSpinCount", initCsSpin}, {"DeleteCriticalSection", deleteCs},
                    {"EnterCriticalSection", enterCs}, {"TryEnterCriticalSection", tryCs}, {"LeaveCriticalSection", leaveCs},
                    {"GetCurrentThreadId", threadId}, {"GetCurrentProcessId", processId}, {"GetSystemTimeAsFileTime", fileTime},
                    {"InterlockedIncrement", inc}, {"InterlockedDecrement", dec}, {"InterlockedExchange", xchg}, {"InterlockedExchangeAdd", xadd},
                    {"InterlockedCompareExchange", cmpxchg}};
constexpr u32 kBase = 0x0FFE0100, kRows = sizeof rows / sizeof rows[0];
bool fake(u32 va) { return va - kBase < 16 * kRows; }
void onStuck(const posixk32::Cs* s, int32_t owner) {
    ++stuck;
    std::printf("posix: critical section %08X held by thread %d for over 1 s (rec %d, waiters %d; this thread %u)\n", static_cast<u32>(reinterpret_cast<uintptr_t>(s)), owner, s->rec, s->waiters, posixk32::threadId());
    std::fflush(stdout);
}
// the entries found by name (again after every return to the snapshot: the table page may be restored); returns how many point at us
int install(std::string& names) {
    posixk32::onStuck() = onStuck;
    int patched = 0;
    mprotect(reinterpret_cast<void*>(static_cast<uintptr_t>(0xCE2000)), 0x1000, PROT_READ | PROT_WRITE);
    for (u32 at = 0xCE2000; at < 0xCE3000; at += 4) {
        const u32 v = x32::m32(at);
        if (fake(v)) { ++patched; continue; }
        for (u32 k = 0; k < kRows; ++k) {
            if (ori::stub_name(v) != rows[k].name) continue;
            ori::put_fn(kBase + 16 * k, rows[k].fn); x32::m32(at) = kBase + 16 * k; ++patched;
            if (names.find(rows[k].name) == std::string::npos) names += std::string(names.empty() ? "" : " ") + rows[k].name;
        }
    }
    return patched;
}
}  // namespace posiximports
// ---- torn snapshots: a snapshot taken from another thread while the game runs (B10.25 gate.snp) can hold a list half relinked. The
// physics lists (bounds of the three axes, pairs, movable and fixed boxes) are walked by next from head to tail at load: every element's
// previous must be the one before it, the count must match, the bounds must be sorted. A broken list makes the broad phase loop for ever
// later (frame 669 of gate.snp), so the server reports such a snapshot as INFRA instead of running it (SNAP_TORN_OK=1 runs it anyway).
template <class T> int brokenLinks(const game::physics::Pool<T>& pool, const char* name, std::string& what, bool sorted) {
    int bad = 0, n = 0;
    const T* before = &pool.head;
    for (const T* at = pool.head.next.get(); at != &pool.tail; before = at, at = at->next.get(), ++n) {
        if (!at || !linuxhost::inSnapshot(addressOf(at)) || n > pool.count + 16) { what += say(" %s: next leaves the list after %d", name, n); return bad + 1; }
        if (at->previous.get() != before) ++bad;
        if constexpr (std::is_same_v<T, game::physics::Bound>) if (sorted && before != &pool.head && at->value < before->value) ++bad;
    }
    if (pool.tail.previous.get() != before) ++bad;
    if (n != pool.count) { what += say(" %s: %d by next, count %d", name, n, pool.count); ++bad; }
    if (bad) what += say(" %s: %d broken", name, bad);
    return bad;
}
int tornLists(u32 physics, std::string& what) {
    using namespace game::physics;
    const World& world = *x32::gp<World>(physics);
    if (!world.collisions || !linuxhost::inSnapshot(world.collisions.address)) return 0;
    const u32 broadAt = world.collisions->broadPhase.address;
    if (!broadAt || !linuxhost::inSnapshot(broadAt)) return 0;
    const BroadPhase& broad = *x32::gp<BroadPhase>(broadAt);
    int bad = 0;
    for (int axis = 0; axis < 3; ++axis) bad += brokenLinks(broad.bounds[axis], say("bounds[%d]", axis).c_str(), what, true);
    bad += brokenLinks(broad.pairs, "pairs", what, false);
    bad += brokenLinks(broad.movable, "movable", what, false);
    bad += brokenLinks(broad.fixed, "fixed", what, false);
    return bad;
}

// ---- live A/B of one row on the game's real objects (SERVE_AB=VA:bytes, e.g. 9E0270:1000): every call runs the exe's translation first on a
// copy of the state, then ours on the same state, and compares the bytes of `this` (ecx .. +bytes), the registers the caller sees, the stack
// words and a float left on the x87 stack. SERVE_AB_PTRS=k:n,... also compares n bytes behind argument word k (out pointers such as hit, side).
// A row the oracle cannot feed (its callees need a real ship) is checked this way over the calls of a real frame.
namespace liveab {
u32 va = 0, bytes = 0, calls = 0, differ = 0, shown = 0;
x32::Fn ours = nullptr;
std::vector<std::pair<int, u32>> outs;                                    // argument word, bytes behind it
void row(Cpu& c) {
    ++calls;
    const u32 self = c.ecx;
    std::vector<u8> before(bytes), exeAfter(bytes);
    std::memcpy(before.data(), x32::gp(self), bytes);
    std::vector<std::vector<u8>> outBefore, outExe;
    std::vector<u32> outAt;
    for (const auto& [k, n] : outs) {
        outAt.push_back(x32::m32(c.esp + 4 + 4 * k));
        outBefore.emplace_back(static_cast<const u8*>(x32::gp(outAt.back())), static_cast<const u8*>(x32::gp(outAt.back())) + n);
    }
    constexpr u32 kBelow = 0x400, kAbove = 0x80;                           // the stack around the call: locals below, argument words above (a callee may write them)
    std::vector<u8> stackBefore(kBelow + kAbove), stackExe(kBelow + kAbove);
    std::memcpy(stackBefore.data(), x32::gp(c.esp - kBelow), kBelow + kAbove);
    const Cpu start = c;
    x32::core_fn(va)(c);
    const Cpu exeCpu = c;
    std::memcpy(exeAfter.data(), x32::gp(self), bytes);
    std::memcpy(stackExe.data(), x32::gp(start.esp - kBelow), kBelow + kAbove);
    for (size_t i = 0; i < outs.size(); ++i) {
        const u8* now = static_cast<const u8*>(x32::gp(outAt[i]));
        outExe.emplace_back(now, now + outs[i].second);
    }
    std::memcpy(x32::gp(self), before.data(), bytes);
    std::memcpy(x32::gp(start.esp - kBelow), stackBefore.data(), kBelow + kAbove);
    for (size_t i = 0; i < outs.size(); ++i) std::memcpy(x32::gp(outAt[i]), outBefore[i].data(), outs[i].second);
    c = start;
    ours(c);
    bool outsSame = true;
    for (size_t i = 0; i < outs.size(); ++i)
        if (std::memcmp(x32::gp(outAt[i]), outExe[i].data(), outs[i].second)) {
            outsSame = false;
            if (shown < 6) std::printf("  A/B %08X call %u: out argument %d (%08X) differs\n", va, calls, outs[i].first, outAt[i]);
        }
    const bool floatLeft = exeCpu.top != start.top && c.top == exeCpu.top;
    const bool floatSame = !floatLeft || std::memcmp(&c.st[c.top & 7], &exeCpu.st[exeCpu.top & 7], sizeof(double)) == 0;
    if (!floatSame && shown < 6) std::printf("  A/B %08X call %u: x87 result exe %.9g ours %.9g\n", va, calls, exeCpu.st[exeCpu.top & 7], c.st[c.top & 7]);
    if (std::memcmp(x32::gp(start.esp), stackExe.data() + kBelow, kAbove) != 0 && shown < 6)   // the argument words as the exe leaves them
        for (u32 i = 0; i < kAbove; i += 4)
            if (std::memcmp(x32::gp(start.esp + i), stackExe.data() + kBelow + i, 4)) std::printf("  A/B %08X call %u: stack word +%X exe %08X ours %08X\n", va, calls + 0, i, *reinterpret_cast<u32*>(stackExe.data() + kBelow + i), x32::m32(start.esp + i));
    if (c.top != exeCpu.top && shown < 6) std::printf("  A/B %08X call %u: x87 depth exe %u ours %u\n", va, calls, exeCpu.top, c.top);
    const u8* now = static_cast<const u8*>(x32::gp(self));
    const bool same = std::memcmp(now, exeAfter.data(), bytes) == 0 && c.esp == exeCpu.esp && c.eax == exeCpu.eax && c.top == exeCpu.top && outsSame && floatSame;
    if (!same) {
        ++differ;
        if (shown++ < 6) {
            std::printf("  A/B %08X call %u this %08X:", va, calls, self);
            if (c.esp != exeCpu.esp) std::printf(" esp exe %08X ours %08X", exeCpu.esp, c.esp);
            if (c.eax != exeCpu.eax) std::printf(" eax exe %08X ours %08X", exeCpu.eax, c.eax);
            int n = 0;
            for (u32 i = 0; i + 4 <= bytes && n < 6; i += 4)
                if (std::memcmp(now + i, exeAfter.data() + i, 4)) { u32 e, o; std::memcpy(&e, exeAfter.data() + i, 4); std::memcpy(&o, now + i, 4); std::printf(" +%X exe %08X ours %08X", i, e, o); ++n; }
            std::printf("\n");
        }
    }
}
void install() {
    const char* e = std::getenv("SERVE_AB");
    if (!e || va) return;
    va = static_cast<u32>(std::strtoul(e, nullptr, 16));
    const char* colon = std::strchr(e, ':');
    bytes = colon ? static_cast<u32>(std::strtoul(colon + 1, nullptr, 16)) : 0x400;
    for (const char* o = std::getenv("SERVE_AB_PTRS"); o && *o;) {
        char* end; const int k = static_cast<int>(std::strtol(o, &end, 10));
        if (*end != ':') break;
        const u32 n = static_cast<u32>(std::strtoul(end + 1, &end, 16));
        outs.push_back({k, n});
        o = *end == ',' ? end + 1 : end;
    }
    x32::Fn* slot = ori::slot_of(va);
    if (!slot || *slot == x32::core_fn(va)) { std::printf("SERVE_AB: %08X has no C++ row in this build\n", va); va = 0; return; }
    ours = *slot;
    ori::put_fn(va, row);
}
}  // namespace liveab
struct ServeRun { int frames, chunk, done = 0; float dt; FILE* out; std::vector<std::pair<u32, const char*>> actors; bool stoppedHeap = false, prepared = false; u32 physics = 0; std::vector<uint64_t> digests; int repeat = 0, mismatches = 0; bool ownHeap = true; int heapEntries = 0; bool posix = false; int posixEntries = 0; std::string posixNames; };
ServeRun* serving = nullptr;
uint64_t digestOf(const std::vector<std::pair<u32, const char*>>& actors) {
    uint64_t h = 1469598103934665603ull;
    const auto add = [&](const void* p, size_t n) { const u8* b = static_cast<const u8*>(p); for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; } };
    for (const auto& [at, what] : actors) {
        if (std::strcmp(what, "ship") == 0) {
            const u32 controller = x32::m32(at + 0x1018), body = controller ? x32::m32(controller + 0x2C) : 0;
            if (!body || !linuxhost::inSnapshot(body) || !x32::m32(body + 4)) { add(&at, 4); continue; }
            add(x32::gp<u8>(body + 8), 0x30);                                // pose: rotation rows + place
            add(x32::gp<u8>(x32::m32(body + 4)), 0x18);                      // speed, spin
        } else add(x32::gp<u8>(at + 0xCC), 0x40);                           // world matrix
    }
    return h;
}
void nativeFrame(int frame, uint64_t digest, const std::vector<std::pair<u32, const char*>>& actors) {   // places as digestOf reads them
    std::vector<float> p; p.reserve(actors.size() * 4);
    for (const auto& [at, what] : actors) {
        u32 place = at + 0xCC + 0x30; float kind = std::strcmp(what, "shot") == 0 ? 0 : 2;   // world matrix, row 4
        if (std::strcmp(what, "ship") == 0) {
            const u32 controller = x32::m32(at + 0x1018), body = controller ? x32::m32(controller + 0x2C) : 0;
            if (!body || !linuxhost::inSnapshot(body)) continue;
            place = body + 8 + 0x24; kind = 1;                                // pose: rotation rows, then the place
        }
        const float* v = x32::gp<float>(place); p.insert(p.end(), {v[0], v[1], v[2], kind});
    }
    bsp_native_frame(frame, digest, p.data(), static_cast<int>(p.size() / 4));
}
void serveFrames(Cpu&) {
    ServeRun& s = *serving;
    if (!s.prepared) {                                                        // inside the guest: these call the game's own functions
        s.prepared = true;
        linuxhost::backToSnapshot();
        if (s.ownHeap) { serveheap::reset(); s.heapEntries = serveheap::install(); }
        if (s.posix) { s.posixEntries = posiximports::install(s.posixNames); serveheap::foreignFree = true; }
        liveab::install();
        stopWatchIfNone(); tasksIfNone(s.physics);
        if (collisionTestersEmpty(s.physics)) std::printf("serve: snapshot without collision testers (older than B10.30): INFRA for long runs\n");
        *x32::gp<u64>(kClock) = std::strtoull(env("SNAP_CLOCK", "36000000000"), nullptr, 0);
        if (std::getenv("SNAP_X")) {
            std::vector<std::pair<u32, s32>> ships;
            for (const FamilyTables& f : kFamilies) for (u32 unit : linuxhost::findObjects(f.at[0], 0x310, f.at[5])) ships.push_back({unit, f.kind});
            const XPick x = pressX(ships);
            std::fprintf(s.out, "key X: player %08X target %08X director %08X fireTarget %08X\n", x.me, x.target, x.director, x.fireTarget);
        }
    }
    for (int k = 0; k < s.chunk && s.done < s.frames; ++k, ++s.done) {
        if (x32::m32(0x0D000000) > 0x0D000000 + 0x2000000 - 0x40000) { s.stoppedHeap = true; return; }
        x32::m32(kStep) += 1;
        *x32::gp<u64>(kClock) += static_cast<u64>(s.dt * 1e7f);
        Cpu& c = *x32::cur();                                                 // the fixed step, stdcall (float seconds), ret 4: through its slot (ours stand there)
        const u32 sp = c.esp, ebx = c.ebx, esi = c.esi, edi = c.edi, ebp = c.ebp;
        c.esp -= 8; x32::m32(c.esp) = 0x0FFF0000; *x32::gp<float>(c.esp + 4) = s.dt;
        (*ori::slot_of(kFixedStep))(c);
        c.esp = sp; c.ebx = ebx; c.esi = esi; c.edi = edi; c.ebp = ebp;
        const uint64_t d = digestOf(s.actors);
        if (bsp_native_frame && s.repeat == 0) nativeFrame(s.done + 1, d, s.actors);
        if (s.repeat == 0) { s.digests.push_back(d); std::fprintf(s.out, "frame %d digest %016llx heap %u KB, own heap %u KB in use, %u KB reached\n", s.done + 1, static_cast<unsigned long long>(d), (x32::m32(0x0D000000) - 0x0D000000) >> 10, serveheap::inUse >> 10, serveheap::highWater >> 10); }
        else if (static_cast<size_t>(s.done) >= s.digests.size() || s.digests[s.done] != d) ++s.mismatches;   // the same frames again: the same states
    }
}
void serveGroup() {
    const char* path = std::getenv("SNAP");
    if (!path) { std::printf("INFRA serve: no SNAP=<file>\n"); return; }
    linuxhost::SnapshotInfo info; std::string error;
    if (!linuxhost::loadSnapshot(path, info, error)) { std::printf("INFRA serve: %s\n", error.c_str()); return; }
    std::printf("serve: snapshot %s, mission clock %.1f s, lost %llu KB\n", path, info.missionClock, info.lost >> 10);
    x32::set_fn(0xC33140, &runAtOnce, "tasks of the tests"); keepStandIn(0xC33140);
    x32::set_fn(0xBE3150, dispatchAtOnce, "linux_sim"); keepStandIn(0xBE3150);
    const bool heel2 = std::string(env("HEEL2", "1")) != "0";               // the game's default [heel] model=1: our law
    ships::hydro::setHeelLawForTest({heel2, heel2});
    if (!std::getenv("YAW_CAVE")) { x32::set_fn(kYawRate, yawFromExeParts, "linux_sim"); keepStandIn(kYawRate); }
    mmap(reinterpret_cast<void*>(static_cast<uintptr_t>(kClock & ~0xFFFu)), 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    const u32 game = x32::m32(kGame), physics = game ? x32::m32(game + kPhysicsWorldOfGame) : 0;
    if (!linuxhost::inSnapshot(physics)) { std::printf("INFRA serve: no physics world in the snapshot\n"); return; }
    if (std::string torn; tornLists(physics, torn)) {
        std::printf("INFRA serve: torn snapshot %s, physics lists broken at load:%s\n", path, torn.c_str());
        if (std::string(env("SNAP_TORN_OK", "0")) == "0") return;
    } else std::printf("serve: snapshot lists consistent (bounds x3, pairs, movable, fixed)\n");
    ServeRun s; s.physics = physics; s.ownHeap = std::string(env("SERVE_HEAP", "1")) != "0";   // SERVE_HEAP=0: the oracle's heap (only grows)
    s.posix = std::string(env("SERVE_POSIX", bsp_native_frame ? "1" : "0")) != "0";                  // kernel32 with Linux (posix_k32.h): default in bsp_native
    // ours in place once for the whole run, as in the game (the tests swap them per call: a third of the time); our stand-ins above stay
    const std::string keep = std::string(",") + env("SERVE_KEEP", "") + ",";   // SERVE_KEEP=module,module,9E0270,...: these stay the exe's
    const auto [rowsOn, rowsOff] = x32::pickRowsAsThePlayer();
    if (std::string(env("SERVE_EXE_ONLY", "0")) == "0")
        for (x32::Rep* r = x32::g_rep; r; r = r->next) {
            if (r->va == 0xC33140 || r->va == 0xBE3150 || r->va == kYawRate) continue;
            if (keep.find("," + std::string(r->module) + ",") != std::string::npos || keep.find(say(",%X,", r->va)) != std::string::npos) continue;   // SERVE_KEEP bisects
            if (x32::core_fn(r->va)) x32::set_fn(r->va, r->fn, r->name);
        }
    s.frames = std::atoi(env("SERVE_FRAMES", "100")); s.chunk = std::max(1, std::atoi(env("SERVE_CHUNK", "10")));
    const float gameDt = x32::mf(kFrameStep); s.dt = gameDt > 0 && gameDt < 1 ? gameDt : 0.05f;
    static const char* const kWave[] = {"shot", "ship", "plane"};
    for (int w = std::getenv("SERVE_SHOTS") ? 0 : 1; w < 3; ++w) {
        const u32 head = 0xF876F4 + 0x68 * static_cast<u32>(w); int n = 0;
        for (u32 e = x32::m32(head - 0x2C); e != head && n < 5000 && linuxhost::inSnapshot(e); e = x32::m32(e + 8), ++n)
            if (const u32 o = x32::m32(e + 0x28); linuxhost::inSnapshot(o)) s.actors.push_back({o, kWave[w]});
    }
    s.out = std::fopen(env("SERVE_OUT", "serve_digest.txt"), "w");
    if (!s.out) { std::printf("INFRA serve: cannot write %s\n", env("SERVE_OUT", "serve_digest.txt")); return; }
    int rows = 0; for (x32::Rep* r = x32::g_rep; r; r = r->next) ++rows;
    std::printf("serve: %d frames of %.4f s, %zu actors, %d C++ rows in this build, %d addresses ours by %s, %d left to the exe, chunks of %d frames\n", s.frames, s.dt, s.actors.size(), rows, rowsOn, env("SERVE_INI", "replace.ini"), rowsOff, s.chunk);
    const bool profile = std::string(env("SERVE_PROFILE", "1")) != "0";
    static std::array<std::atomic<uint32_t>, 1 << 20> samples;
    // time and calls in separate rounds (the counting itself costs a third of the time): rounds of the first half are sampled, the rest counted
    const auto timing = [&](bool on) { const itimerval t{{0, on ? 1000 : 0}, {0, on ? 1000 : 0}}; setitimer(ITIMER_PROF, &t, nullptr); };
    const auto counting = [&](bool on) { x32::g_hook = on; serveCounting = on; };
    if (profile) {
        loadServeSymbols(); serveSamples = &samples;
        struct sigaction a{}; a.sa_sigaction = onServeSample; a.sa_flags = SA_SIGINFO | SA_RESTART | SA_ONSTACK; sigaction(SIGPROF, &a, nullptr);
    }
    serving = &s;
    const auto t0 = std::chrono::steady_clock::now();
    int stays = 0, failed = 0;
    const int repeats = std::max(1, std::atoi(env("SERVE_REPEAT", "1")));   // SERVE_REPEAT=n: the same frames n times from the snapshot (more samples; digests must repeat)
    int frames = 0;
    for (s.repeat = 0; s.repeat < repeats; ++s.repeat) {
        s.done = 0; s.prepared = false;
        if (profile) { const bool timed = repeats == 1 || s.repeat < repeats / 2; timing(timed); counting(repeats == 1 || !timed); }
        while (s.done < s.frames && !s.stoppedHeap) {
            Cpu c; std::memset(static_cast<void*>(&c), 0, sizeof c); c.df = 1; c.cw = 0x7F; c.esp = 0x080EF000;
            const int before = s.done;
            const int state = ori::enter(serveFrames, c, 1 << 28); ++stays;
            if (state != 0) {
                if (s.repeat == 0) std::printf("serve: the stay of frames %d.. ended with state %d fault %08X at block %08X %s (after frame %d)\n", before + 1, state, ori::g_fault, x32::g_at, ori::g_note.c_str(), s.done);
                ++failed; break;
            }
        }
        frames += s.done;
        if (s.repeat == 0) s.frames = s.done;                                  // later rounds: only the frames the first one reached
    }
    const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    if (profile) { timing(false); counting(false); }
    std::fclose(s.out);
    if (liveab::va) std::printf("serve A/B %08X (this + %X bytes): %u calls, %u differ\n", liveab::va, liveab::bytes, liveab::calls, liveab::differ);
    if (s.ownHeap) std::printf("serve heap: %d import entries to the server's heap at %08X, %llu blocks taken, %llu given back, %u KB in use, %u KB reached; oracle heap %u KB\n",
                               s.heapEntries, serveheap::base, static_cast<unsigned long long>(serveheap::allocs), static_cast<unsigned long long>(serveheap::frees), serveheap::inUse >> 10, serveheap::highWater >> 10, (x32::m32(0x0D000000) - 0x0D000000) >> 10);
    if (s.posix) std::printf("serve posix: %d import entries to Linux (%s), %llu calls, %llu locks stuck over 1 s, %llu snapshot blocks given back\n", s.posixEntries, s.posixNames.c_str(),
                             static_cast<unsigned long long>(posiximports::calls.load()), static_cast<unsigned long long>(posiximports::stuck.load()), static_cast<unsigned long long>(serveheap::foreignFrees));
    if (s.stoppedHeap) std::printf("INFRA serve: the oracle's 32 MB heap is full after frame %d (it never reuses memory)\n", s.done);
    std::printf("serve: %d frames reached, %d run in %d rounds, %.2f s (%.2f ms a frame), %d stays%s, digests in %s; repeated rounds: %d frame digests differ\n", s.frames, frames, repeats, seconds,
                frames ? 1000 * seconds / frames : 0.0, stays, failed ? ", STOPPED (see above)" : "", env("SERVE_OUT", "serve_digest.txt"), s.mismatches);
    if (!profile) return;
    uint64_t byKind[3] = {};                                                // translated, ours, runtime/library
    std::vector<std::pair<uint64_t, size_t>> translated;
    for (size_t i = 0; i < serveSyms.size() && i < samples.size(); ++i) {
        const uint64_t n = samples[i].load(); if (!n) continue;
        const std::string& name = serveNames[i];
        const int kind = serveSyms[i].va ? 0 : name.rfind("x32::", 0) == 0 || name.rfind("ori::", 0) == 0 || name.rfind("std::", 0) == 0 || name.find("::") == std::string::npos ? 2 : 1;
        byKind[kind] += n;
        if (kind == 0) translated.push_back({n, i});
    }
    const uint64_t all = std::max<uint64_t>(1, byKind[0] + byKind[1] + byKind[2]);
    uint64_t calls[2] = {}; for (const auto& [va, n] : serveCalls) { calls[0] += n[0]; calls[1] += n[1]; }
    if (repeats > 1) std::printf("serve profile: rounds 1..%d timed, %d..%d counted\n", repeats / 2, repeats / 2 + 1, repeats);
    std::printf("serve profile: %llu samples (1 ms CPU): exe translation %.1f%%, our C++ %.1f%%, runtime/oracle/libc %.1f%% (%llu outside the program)\n",
                static_cast<unsigned long long>(all), 100.0 * byKind[0] / all, 100.0 * byKind[1] / all, 100.0 * byKind[2] / all, static_cast<unsigned long long>(serveMisses.load()));
    std::printf("serve calls through the call table: %llu translated, %llu ours (%.1f%% ours), %zu functions reached\n", static_cast<unsigned long long>(calls[0]), static_cast<unsigned long long>(calls[1]),
                100.0 * calls[1] / std::max<uint64_t>(1, calls[0] + calls[1]), serveCalls.size());
    std::sort(translated.rbegin(), translated.rend());
    std::vector<std::pair<uint64_t, size_t>> others;
    for (size_t i = 0; i < serveSyms.size() && i < samples.size(); ++i) if (!serveSyms[i].va && samples[i].load()) others.push_back({samples[i].load(), i});
    std::sort(others.rbegin(), others.rend());
    std::printf("serve top other functions by time (ours, runtime, library):\n");
    for (size_t k = 0; k < others.size() && k < 12; ++k) std::printf("      %5.1f%% %s\n", 100.0 * others[k].first / all, serveNames[others[k].second].substr(0, 140).c_str());
    std::printf("serve top translated functions by time (self samples):\n");
    for (size_t k = 0; k < translated.size() && k < static_cast<size_t>(std::atoi(env("SERVE_TOP", "20"))); ++k) {
        const u32 va = serveSyms[translated[k].second].va; const auto c = serveCalls.find(va);
        const auto off = x32::rowsOff.find(va);
        std::printf("  %2zu. %08X %5.1f%% %6llu samples, %8llu calls%s%s%s\n", k + 1, va, 100.0 * translated[k].first / all, static_cast<unsigned long long>(translated[k].first),
                    static_cast<unsigned long long>(c == serveCalls.end() ? 0 : c->second[0]), c == serveCalls.end() ? " (inside its caller: not through the table)" : "",
                    off != x32::rowsOff.end() ? " | row off in replace.ini: " : " | no C++ row here", off != x32::rowsOff.end() ? off->second.c_str() : "");
    }
    std::vector<std::pair<uint64_t, u32>> byCalls;                          // translated targets by calls (cheap ones never show in the samples)
    for (const auto& [va, n] : serveCalls) if (n[0]) byCalls.push_back({n[0], va});
    std::sort(byCalls.rbegin(), byCalls.rend());
    std::printf("serve translated targets by calls (%zu):\n", byCalls.size());
    for (size_t k = 0; k < byCalls.size() && k < static_cast<size_t>(std::atoi(env("SERVE_TOP", "20"))); ++k) {
        const auto off = x32::rowsOff.find(byCalls[k].second);
        std::printf("  %2zu. %08X %8llu calls%s%s\n", k + 1, byCalls[k].second, static_cast<unsigned long long>(byCalls[k].first),
                    off != x32::rowsOff.end() ? " | row off in replace.ini: " : " | no C++ row here", off != x32::rowsOff.end() ? off->second.c_str() : "");
    }
}
// every group runs the player's rows on its "ours" side (replace.ini, pickRowsAsThePlayer), not every row the build holds
// GROUP_PROFILE=1: SIGPROF samples (1 kHz, CPU time) over the whole group, then the 25 hottest functions of any kind (ours, translated x32::f_,
// runtime): where a test spends its time or spins ("endless loop" = the oracle's 1.5 s CPU budget of one stay ran out)
// GROUP_PROFILE=stay: only the samples taken inside a stay of the oracle (rsp on the guest stack, not within 64 MB of this host stack):
// where an "endless loop" spins
uintptr_t groupHostStack = 0;
void onGroupSample(int s, siginfo_t* i, void* context) {
    const uint64_t sp = static_cast<uint64_t>(static_cast<ucontext_t*>(context)->uc_mcontext.gregs[REG_RSP]);
    if (groupHostStack && sp + (64u << 20) > groupHostStack && sp < groupHostStack + (1u << 20)) return;
    onServeSample(s, i, context);
}
template <void (*G)()> void profiledGroup() {
    const std::string mode = env("GROUP_PROFILE", "0");
    if (mode == "0") { G(); return; }
    static std::array<std::atomic<uint32_t>, 1 << 20> samples;
    loadServeSymbols(); serveSamples = &samples;
    int here = 0; groupHostStack = mode == "stay" ? reinterpret_cast<uintptr_t>(&here) : 0;
    struct sigaction a{}; a.sa_sigaction = mode == "stay" ? onGroupSample : onServeSample; a.sa_flags = SA_SIGINFO | SA_RESTART | SA_ONSTACK; sigaction(SIGPROF, &a, nullptr);
    const itimerval on{{0, 1000}, {0, 1000}}, off{}; setitimer(ITIMER_PROF, &on, nullptr);
    G();
    setitimer(ITIMER_PROF, &off, nullptr);
    std::vector<std::pair<uint32_t, size_t>> top;
    for (size_t i = 0; i < serveSyms.size() && i < samples.size(); ++i) if (const uint32_t n = samples[i].load()) top.push_back({n, i});
    std::sort(top.rbegin(), top.rend());
    const uint64_t all = std::max<uint64_t>(1, serveTicks.load());
    std::printf("group profile: %llu samples\n", static_cast<unsigned long long>(all));
    for (size_t k = 0; k < top.size() && k < 25; ++k) std::printf("  %5.1f%% %s\n", 100.0 * top[k].first / all, serveNames[top[k].second].substr(0, 150).c_str());
}
template <void (*G)()> void asThePlayer() { x32::pickRowsAsThePlayer(); profiledGroup<G>(); }
const Group g1("ships", asThePlayer<ships>), g2("probe", asThePlayer<probe>), g3("captain", asThePlayer<captain>), g4("gunnery", asThePlayer<gunnery>),
    g5("integrate", asThePlayer<integrate>), g6("lead", asThePlayer<lead>), g7("step", asThePlayer<stepGroup>), g8("snap", profiledGroup<snapGroup>), g9("serve", serveGroup);
}  // namespace
