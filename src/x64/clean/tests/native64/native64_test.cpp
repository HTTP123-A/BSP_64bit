// native64_test.cpp - Step 2a S3a/S3b: the marshal rules and the life of the first two native objects, without the game.
//   1. every rule of tools/native64/marshal_gen.py (copy, ptr->ptr, ptr->handle, String->std::string, Array->vector) imports, gives back and refuses garbage
//   2. OceanLife through its real rows (ocean/field_life*.cpp): construct, quality, destruct, construct again at the same address; each object let go once
//   3. CloudPuffs (effects/cloud_puffs.cpp) with a fake bridge: the game's growth of the list, the exe's NaN order, the game's qsort, taking over a kind, the list in the shell and back, ending
//   4. the curves' pool (effects/curve_pool.cpp, S4): the exe's order of places, a generation for every place (a stale handle finds nothing), a place given twice, the growth of the list of blocks
//   5. what a director knows (weapons/director/director_owner.cpp): its owners and that of the automatic target of a ship, the rows that reach it through another object, its end and a new one at the same address
//   6. the target a gun crew was told to shoot at (weapons/crews/crew_base.cpp): import, export, its end and a new crew at the same address
// The game behind it is fake: x32::call answers with fresh objects below 4 GB. Built and run by tools/checks/native64_unit.py, also with planted faults.
#include "own/input/input.h"
#include <algorithm>
#include "own/ocean/ocean_life.h"
#include "own/weapons/projectile/projectile.h"
#include "own/weapons/gun_owner/gun.h"
#include "own/weapons/director/state/settings.h"
#include "own/weapons/director/state/progress.h"
#include "own/native64/marshal_director_progress.h"
#include "own/native64/marshal_director_settings.h"
#include "own/native64/marshal_director_target_rule.h"
#include "own/native64/marshal_director_ship_settings.h"
#include "own/native64/marshal_gun.h"
#include "own/ships/leak_curve.h"
#include "own/ships/wake.h"
#include "own/ships/estimate.h"
#include "own/ships/unit_state.h"
#include "own/ships/role_state.h"
#include "own/scene/world_state.h"
#include "own/ships/lever_rates.h"
#include "own/native64/marshal_estimate.h"
#include "own/native64/marshal_lever_rates.h"
#include "own/ships/repair_orders.h"
#include "own/native64/marshal_wake.h"
#include "own/native64/marshal_repair_orders.h"
#include "own/native64/marshal_leak_curve.h"
#include "own/weapons/shots/shots_types.h"
#include "own/native64/marshal_projectile.h"
#include "own/effects/cloud_puffs.h"
#include "own/effects/curve_pool.h"
#include "own/shared/weak_pool.h"
#include "own/shared/strings.h"
#include "own/native64/marshal_cloud_puffs.h"
#include "own/planes/planes_types.h"
#include "own/native64/marshal_squadron_record.h"
#include "own/weapons/director/state/orders.h"
#include "own/native64/marshal_director_orders.h"
#include "own/weapons/director/state/squadron.h"
#include "own/weapons/director/state/target_search.h"
#include "own/native64/marshal_director_squadron.h"
#include "own/native64/marshal_director_target_search.h"
#include "own/weapons/crews/state/target.h"
#include "own/native64/marshal_crew_target.h"
#include <cmath>
#include "own/ocean/shadow_parts.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <thread>
#include <vector>
#if !defined(_WIN32)
#include <sys/mman.h>
#endif

namespace {
using namespace game;
int bad = 0;
void expect(bool ok, const char* what) { if (!ok) { ++bad; std::printf("FAIL %s\n", what); } }

// ---- memory below 4 GB, never given out twice
constexpr u32 kLow = 0x30000000, kRoom = 64u << 20;
u32 used = kLow;
void* lowBlock(u32 bytes) { const u32 at = used; used += (bytes + 31) & ~15u; if (used > kLow + kRoom) { std::printf("FAIL the fake heap is full\n"); std::exit(2); } return x32::gp<void>(at); }
bool open(u32 at, u32 bytes) {
#if defined(_WIN32)
    return VirtualAlloc(reinterpret_cast<void*>(static_cast<uintptr_t>(at)), bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != nullptr;
#else
    return mmap(reinterpret_cast<void*>(static_cast<uintptr_t>(at)), bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != MAP_FAILED;
#endif
}
// the heap, and the pages of the exe's fixed data that the settings twin reads and writes (this program itself lies above 4 GB)
constexpr u32 kPage = 1u << 16;
u32 pageOf(u32 address) { return address & ~(kPage - 1); }
bool openLow() { return open(kLow, kRoom) && open(pageOf(game::exe::var::ocean::hasHalfFloats), kPage) && open(pageOf(game::exe::var::ocean::quality), kPage); }
int known(u32 address, u32 bytes) { return address >= kLow && static_cast<u64>(address) + bytes <= used; }

// ---- the fake game
constexpr u32 kSlots = 0xF0000000u, kObjectBytes = 0x800, kPoints = 2u << 20;
u32 table = 0;
std::map<u32, int> deleted;                                               // how often the game was asked to delete an object
std::vector<x32::Rep*>& installed() { static std::vector<x32::Rep*> all; return all; }
u32 object() {
    const u32 at = addressOf(lowBlock(kObjectBytes));
    x32::m32(at) = table;
    x32::m32(at + 4) = 1;
    return at;
}
}  // namespace

namespace x32 {
void (*k3_unused)() = nullptr;
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void glog(const char*, ...) {}
void call(Cpu& c, u32 function) {
    if (function == kSlots) { ++deleted[c.ecx]; return; }                 // slot 0: delete
    static const u32 points = addressOf(lowBlock(kPoints));
    if (function == kSlots + 3 || function == kSlots + 4) { c.eax = points; return; }   // the locks of both kinds of buffers
    c.eax = object();
}
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(nullptr) {}
bool rep_own(Rep* r) { installed().push_back(r); return true; }
}  // namespace x32
namespace game {
void* allocate(u32 bytes) { return lowBlock(bytes); }
std::vector<u32>& released() { static std::vector<u32> blocks; return blocks; }
void release(void* block) { if (block) released().push_back(addressOf(block)); }   // the blocks given back, for the tests that count them
void* poolAllocate(u32 bytes) { return lowBlock(bytes); }
void poolRelease(void*, u32) {}
void String::resize(s32 wanted, bool) { if (wanted != length) { setRef(characters, static_cast<char*>(wanted ? lowBlock(static_cast<u32>(wanted) + 1) : nullptr)); length = wanted; } }
void String::assign(std::string_view from) { resize(static_cast<s32>(from.size()), false); if (!from.empty()) { std::memcpy(characters.get(), from.data(), from.size()); characters.get()[from.size()] = 0; } }
bool retire(std::uint32_t, std::uint32_t, const char*) { return true; }
}  // namespace game
namespace game::ocean {
Vec2 sampleSlope(const WaveField&, float x, float z) { return {x, z}; }
Level* resizeLevel(Level* self, s32, s32) { return self; }
}  // namespace game::ocean

// ---- 1. the rules
namespace {
struct OtherShell;
struct ProbeShell { u32 table; float left, right; Ref<OtherShell> other; String text; Array<u32> list; Ref<void> plain; };
struct OtherShell { u32 table; s32 value; Ref<ProbeShell> back; };
struct ProbeNative { float left = 0, right = 0; game::Handle other; OwnedText text; OwnedVector<u32> list; void* plain = nullptr; };
struct OtherNative { s32 value = 0; game::Handle back; };
Owners<ProbeNative>& probes() { static Owners<ProbeNative> owners; return owners; }
Owners<OtherNative>& others() { static Owners<OtherNative> owners; return owners; }
}  // namespace
#include "marshal_rule_probe.h"                                           // generated into the build folder from tests/native64/types; they name each other's owners
#include "marshal_other_probe.h"
#include "own/native64/marshal_ocean_settings.h"
using ProbeTwin = native64::Twin<ProbeShell, ProbeNative, native64::RuleProbeMarshal, &probes>;
using OtherTwin = native64::Twin<OtherShell, OtherNative, native64::OtherProbeMarshal, &others>;

namespace {
void testRules() {
    auto* other = static_cast<OtherShell*>(lowBlock(sizeof(OtherShell)));
    auto* probe = static_cast<ProbeShell*>(lowBlock(sizeof(ProbeShell)));
    *other = {7, 41, {addressOf(probe)}};                                 // the two point at each other
    *probe = {9, 1.5f, -2.5f, {addressOf(other)}, {}, {}, {addressOf(lowBlock(16))}};
    probe->text.construct("deep sea");
    for (u32 n : {5u, 6u, 7u}) probe->list.append(n);
    const u32 self = addressOf(probe), otherAt = addressOf(other);
    const ProbeShell before = *probe;
    char why[240] = "";
    static const bool added = ProbeTwin::add() && OtherTwin::add();
    (void)added;

    expect(ProbeTwin::checkShell(self, known, why, sizeof why) == 1, why);
    bsp_owners_reset();
    expect(ProbeTwin::importShell(self, known, why, sizeof why) == 1, why);
    ProbeNative* n = probes().of(self);
    OtherNative* o = others().of(otherAt);
    expect(n && n->left == 1.5f && n->right == -2.5f, "copy: each float in its own member");
    expect(n && n->text == "deep sea" && n->list.size() == 3 && n->list[2] == 7 && n->plain == probe->plain.get(), "text, list and plain pointer imported");
    expect(o && o->value == 41 && n && others().get(n->other) == o, "ptr->handle: the other object is adopted from its own shell");
    expect(o && probes().get(o->back) == n, "ptr->handle: a pointer back finds the owner that is being imported");
    expect(n && native64::shellAddress(n->plain) == probe->plain.address && (reinterpret_cast<uintptr_t>(n) >> 32) != 0, "the owner lies above 4 GB, its shells below");
    native64::exportEverything();
    expect(std::memcmp(&before, probe, sizeof before) == 0, "an unchanged object comes back word for word (its text and list blocks, too)");
    if (n && o) {
        n->left = 8; n->text = "a longer text than before"; n->list.push_back(9); o->value = 42;
#if defined(_WIN32) && !defined(BSP_CHECK_ADDRESSES)
        for (const void* p : {static_cast<const void*>(n), static_cast<const void*>(o),
                              static_cast<const void*>(n->text.data()), static_cast<const void*>(n->list.data())})
            expect(reinterpret_cast<uintptr_t>(p) >= (8ull << 30), "owners and grown buffers start at or above 8 GB");
#endif
        native64::exportEverything();
        expect(probe->left == 8 && probe->text.view() == "a longer text than before" && probe->list.count == 4 && probe->list[3] == 9, "changes go back to the shell");
        expect(other->value == 42 && probe->other.address == otherAt && other->back.address == self, "a change of the OTHER owner goes back, too");
    }
    // garbage is refused, with the field's name
    const ProbeShell good = *probe;
    const auto refused = [&](const char* field) {
        bsp_owners_reset(); why[0] = 0;
        expect(ProbeTwin::importShell(self, known, why, sizeof why) == 0 && std::strstr(why, field), field);
        expect(probes().size() == 0, "a refused import leaves no owner");
        *probe = good;
    };
    probe->other.address = 0x3F800000; refused("other +C");
    probe->text.length = -3; refused("text +10");
    probe->text.characters.address = 0x12; refused("text +10 characters");
    probe->list.count = 99; refused("list +18");
    probe->list.items.address = 0x40; refused("list +18 items");
    probe->plain.address = 0xFFFFFFFF; refused("plain +24");
    bsp_owners_reset();
}

// ---- the settings: words at fixed places of the exe, over to the owner and back; a value that is no bool comes back as it was
using SettingsTwin = native64::FixedTwin<ocean::OceanSettings, native64::OceanSettingsMarshal, &ocean::settings>;
void testSettings() {
    u8& floats = *x32::gp<u8>(game::exe::var::ocean::hasHalfFloats);
    s32& quality = *x32::gp<s32>(game::exe::var::ocean::quality);
    char why[240] = "";
    floats = 0x37; quality = -5;
    expect(SettingsTwin::checkFixed(why, sizeof why) == 1, "fixed words: the round trip holds for every value");
    SettingsTwin::importFixed();
    expect(ocean::settings().hasHalfFloats == 0x37 && ocean::settings().askedQuality == -5, "fixed words imported");
    ocean::forgetQuality();
    native64::exportEverything();
    expect(quality == 0 && floats == 0x37, "fixed words go back with every export");
    bsp_owners_reset();
    expect(ocean::settings().hasHalfFloats == 0 && ocean::settings().askedQuality == 0, "a reset forgets the settings, too");
    quality = 2;
    native64::exportEverything();                                         // a run that never took the settings in (the occlusion rows, 20.12)
    expect(quality == 2 && floats == 0x37, "settings that were not taken in leave the exe's words alone");
}

// ---- 2. the life of the sea
using ocean::OceanLife; using ocean::Legacy32_OceanLife; using ocean::seas;
enum Row : u32 { kConstruct = 0xBA6C40, kDestruct = 0xBA24B0, kQuality = 0xBA6BD0 };
void row(u32 va, u32 self, std::initializer_list<u32> arguments) {
    for (x32::Rep* r : installed()) {
        if (r->va != va) continue;
        x32::Cpu& c = *x32::cur();
        static const u32 stack = addressOf(lowBlock(1u << 16)) + (1u << 15);
        c.esp = stack; c.ecx = self;
        u32 at = stack;
        for (u32 a : arguments) x32::m32(at += 4) = a;
        r->fn(c);
        return;
    }
    expect(false, "a row of the sea is missing");
}
template <class T> void fill(Ref<T>& place) { place.address = object(); }
Legacy32_OceanLife* prepared() {                                          // what the exe's base constructor and material function would have made
    auto* sea = static_cast<Legacy32_OceanLife*>(lowBlock(sizeof(Legacy32_OceanLife)));
    return sea;
}
void furnish(Legacy32_OceanLife* sea) {
    std::memset(static_cast<void*>(sea), 0, sizeof *sea);
    fill(sea->reflectionTargets); fill(sea->refractionTargets); fill(sea->reflection); fill(sea->refraction); fill(sea->depth); fill(sea->grid);
    sea->grid->geometry.address = object();
    fill(sea->generator);
    fill(sea->generator->streams[0]);
}
struct LeakProbe {
    u32 table;
    float oldSpacing;
    float mostPerSecond, displacement;
    Ref<ships::Ship> ship;
    s32 count;
    Ref<float> leak, water;
    Ref<hot::Vec3> places;
    u8 hasWater, unused[3];
    float waterSum, leakSum;
    float oldSlope, oldScale, oldDamage, oldSeconds;
};
Owners<ships::LeakCurve>& leakOwners() {
    static Owners<ships::LeakCurve> owners;
    return owners;
}
void testLeaks() {
    using T = native64::Twin<LeakProbe, ships::LeakCurve, native64::LeakCurveMarshal, leakOwners>;
    const u32 address = object();
    auto* shell = x32::gp<LeakProbe>(address);
    *shell = {};
    shell->table = 1;
    shell->oldSpacing = 20; shell->mostPerSecond = 7;
    shell->oldSlope = 0.5f; shell->oldScale = 100; shell->oldDamage = 200; shell->oldSeconds = 60;
    shell->count = 6;
    fill(shell->water); fill(shell->leak); fill(shell->places);
    shell->waterSum = 17; shell->leakSum = 19; shell->hasWater = 1;
    char why[128]{};
    expect(T::checkShell(address, nullptr, why, sizeof why), "leak shell round trip");
    expect(T::importShell(address, nullptr, why, sizeof why), "leak shell import");
    auto* curve = leakOwners().of(address);
    expect(curve && curve->spacing == 20 && curve->slope == 0.5f && curve->scale == 100
           && curve->damage == 200 && curve->seconds == 60, "leak fields");
    float limit = 1, total = 100;
    curve->setRates(0.5f, 6000, limit);
    expect(limit == 100 && curve->add(200, 2, total) == 300 && total == 400, "leak rate delta");
    const float forward[] = {0, 0, 1};
    expect(curve->zone(1, 0, 30, forward, 60, 6) == 5, "leak side and clamp");
    expect(curve->count == 6 && curve->water == shell->water.get() && curve->leak == shell->leak.get()
           && curve->places == shell->places.get() && curve->waterSum == 17 && curve->leakSum == 19 && curve->hasWater, "leak storage");
    curve->waterSum = 13; curve->hasWater = 0;
    curve->damage = 25;
    T::exportAll();
    expect(shell->oldDamage == 25 && shell->mostPerSecond == 7 && shell->waterSum == 13 && !shell->hasWater, "leak export");
    leakOwners().drop(address);
}

struct WakeProbe {
    u32 table;
    Ref<void> lock;
    ships::WakePoint points[40];
    int current;
    u8 oldShortening, padding[3];
    float oldX, oldY, oldZ;
};
struct RepairProbe {
    struct Failure;
    game::Ref<ships::Ship> ship;
    game::Vector<game::Counted<game::CountedObject>> effects;
    struct { u32 allocator; Ref<Failure> first, last, limit; } failures;
    s32 first;
    float hullRate, waterRate, fireRate, water, fire, fireSum, waterSum;
    u8 isReported, oldHull, oldFailures, padding;
    struct Spot { struct { float x, y, z; } place; u8 isKnown, padding[3]; };
    Spot magazine, engine, rudder;
};
Owners<ships::Wake>& wakeOwners() {
    static Owners<ships::Wake> table;
    return table;
}
Owners<ships::RepairOrders>& repairOwners() {
    static Owners<ships::RepairOrders> table;
    return table;
}
// A unit in the exe's layout, as its constructor finds it: the words in front are none of the owner's.
void testWorld() {
    const u32 key = object();
    void* self = x32::gp<void>(key);
    std::memset(self, 0x37, 0x4BC);
    auto& state = ::world::start(self);
    expect(state.chainMode == 0x37 && state.retained == 0x37373737 && state.active == 0x37, "world at birth");
    x32::m32(key + 12) = 1;
    x32::m32(key + 16) = 2;
    x32::m32(key + 20) = 3;
    x32::m32(key + 24) = 4;
    state.active = 1;
    state.chainMode = 5;
    state.retained = 6;
    expect(::world::stateOf(key).active && x32::m8(key + 0x4AC) == 0x37, "world owns active");
    native64::exportEverything();
    expect(x32::m32(key + 12) == 1 && x32::m32(key + 16) == 2 && x32::m32(key + 20) == 3 &&
           x32::m32(key + 24) == 4 && x32::m8(key + 0x4A4) == 5 && x32::m32(key + 0x4A8) == 6 &&
           x32::m8(key + 0x4AC) == 1 && x32::m32(key + 8) == 0x37373737 && x32::m32(key + 0x4B0) == 0x37373737, "world table export");
    state.retained = 7;
    state.active = 0;
    ::world::end(self);
    expect(x32::m32(key + 0x4A8) == 7 && !x32::m8(key + 0x4AC), "world final export");
    x32::m32(key + 0x4A8) = 8;
    expect(::world::stateOf(key).retained == 8, "world address reused");
    ::world::end(self);
}

void testUnitState() {
    const u32 unit = object();
    const auto word = [unit](u32 at) -> float& { return *x32::gp<float>(unit + at); };
    std::memset(x32::gp<void>(unit), 0, 0x72C);
    word(0x640) = 7; word(0x6F4) = 3; word(0x364) = 80; word(0x524) = 5; word(0x728) = 9; word(0x6F8) = 6; word(0x6FC) = 8;
    x32::m8(unit + 0x62C) = 1; x32::m32(unit + 0x630) = 9; x32::m32(unit + 0x634) = 9; x32::m32(unit + 0x638) = 9;   // as the memory was: only the launching flag is kept
    units::startState(x32::gp<void>(unit));
    auto& made = units::stateOf(unit);
    expect(made.fire.triggerAt == 7 && made.fire.spread == 1 && made.fire.firedAt == -1 && made.border.zone == units::kInside && made.border.seconds == 60, "unit times at birth");
    expect(made.clocks.healthSeen == 80 && made.clocks.age == 0 && made.fire.artilleryPause == 0 && made.fire.torpedoPause == 0 && made.clocks.effectCheck == 0 && made.clocks.failureSeconds == 0, "unit clocks at birth");
    expect(made.launch.launching == 1 && made.launch.lastSlot == -1 && made.launch.catapultStock == 0 && made.lockedWeapons == 0, "unit launches at birth");
    units::savedTime(made, 0) = 11; units::savedTime(made, 1) = 12; units::savedTime(made, 2) = 13;
    expect(made.border.seconds == 11 && made.fire.firedAt == 12 && made.fire.smokeAt == 13, "unit times of a save");
    made.clocks.age = 31; made.fire.artilleryPause = 0.5f; made.fire.torpedoPause = 2; made.clocks.failureSeconds = 4; made.clocks.effectCheck = 0.2f; made.clocks.healthSeen = 70;
    made.border.zone = units::kMustLeave; made.fire.artilleryAt = 14; made.fire.spread = 0.5f; made.fire.triggerWasHeld = 1;
    made.launch.lastSlot = 4; made.launch.catapultStock = 6; made.lockedWeapons = 5;
    native64::exportEverything();
    expect(word(0x63C) == 0.5f && word(0x640) == 7 && x32::m8(unit + 0x644) == 1 && x32::m32(unit + 0x6EC) == 3 && word(0x6F0) == 11 && word(0x6F4) == 3 && word(0x700) == 12 && word(0x704) == 13 && word(0x708) == 14, "unit times go back");
    expect(word(0x364) == 70 && word(0x524) == 31 && word(0x6D8) == 0.2f && word(0x728) == 4 && word(0x6F8) == 0.5f && word(0x6FC) == 2, "unit clocks go back");
    expect(x32::m8(unit + 0x62C) == 1 && x32::m32(unit + 0x630) == 4 && x32::m32(unit + 0x634) == 5 && x32::m32(unit + 0x638) == 6, "unit launches go back");
    units::endState(x32::gp<void>(unit));
    word(0x6F0) = 21;
    expect(units::stateOf(unit).border.seconds == 21, "unit times end with the unit");
    units::endState(x32::gp<void>(unit));
}
// The role owner layer of a unit, squadron, bomb or torpedo (77EED0): its constructor gives every moved word its value, the owner starts with them.
void testRoleState() {
    const u32 role = object();
    const auto word = [role](u32 at) -> float& { return *x32::gp<float>(role + at); };
    std::memset(x32::gp<void>(role), 0, 0x310);
    const auto bits = [role](u32 at) -> u32& { return *x32::gp<u32>(role + at); };
    word(0x308) = 9; word(0x304) = 3;                                    // as the memory was: the constructor's own sell time is 0, the cost it leaves
    bits(0x2CC) = 4; bits(0x2D8) = 5; bits(0x2E8) = 6;                   // the last hit: the constructor's own values are 19, -1, -1
    bits(0x2D4) = 10; bits(0x2DC) = 3; bits(0x2E0) = 0x10022;            // the weapon, the owner and the attacker's number it leaves (the half word behind stays the shell's)
    bits(0x28C) = 66;                                                    // the spawn request: the constructor's own value is 0
    bits(0x294) = 77;                                                    // the step it came into the game: the constructor's own value is 0
    bits(0x284) = 0x0D123450;                                            // the unit group: the constructor's own value is 0 (no group)
    bits(0x288) = 0x5A5A5A21;                                            // the replication priority (a byte): the constructor's own value is 0; the three bytes behind stay the shell's
    bits(0x290) = 0x5A5A5A01;                                            // the player command (a byte) the constructor leaves as the memory was; the three bytes behind stay the shell's
    bits(0x30C) = 55;                                                    // the power-up player: the constructor's own value is -1 (none)
    bits(0x2EC) = 88;                                                    // the quick sync step: the constructor's own value is -1 (never)
    bits(0x2F0) = 0x5A5A5A01;                                            // the forced visibility (a byte): the constructor's own value is 0; the three bytes behind stay the shell's
    word(0x2F4) = 0.75f; word(0x2F8) = 0.5f;                             // the visibility and its target: the constructor's own values are 0
    bits(0x2FC) = 2; word(0x300) = 12.0f;                                // the best sight level and its time: the constructor's own values are 0 and -1e10
    units::startRole(role);
    const units::LastHit& last = units::roleOf(role).lastHit;
    expect(units::roleOf(role).sellTime == 0, "role state at birth");
    expect(units::roleOf(role).cost == 3, "role cost as the memory was at birth");
    expect(last.attackerCategory == 0x13 && last.attackerSide == 2 && last.player == 0xFFFFFFFFu && last.time == -1e10f && last.credit == -1, "role last hit at birth");
    expect(last.weapon == 10 && last.owner == 3 && last.attackerNumber == 0x22, "role last hit as the memory was at birth");
    expect(units::roleOf(role).activeStep == 0, "role step of coming at birth");
    expect(units::roleOf(role).spawnRequest == 0, "role spawn request at birth");
    expect(units::roleOf(role).playerCommand == 1, "role player command as the memory was at birth");
    expect(units::roleOf(role).syncPriority == 0, "role replication priority at birth");
    expect(units::roleOf(role).group == 0, "role unit group at birth");
    expect(units::roleOf(role).powerUpPlayer == -1, "role power-up player at birth");
    expect(units::roleOf(role).quickSyncUntil == -1, "role quick sync step at birth");
    expect(units::roleOf(role).forcedVisible == 0 && units::roleOf(role).visibility == 0 && units::roleOf(role).visibilityTarget == 0, "role visibility at birth");
    expect(units::roleOf(role).bestLevel == 0 && units::roleOf(role).bestTime == -1e10f, "role best sight level at birth");
    units::roleOf(role).sellTime = 5; units::roleOf(role).cost = 7;
    units::roleOf(role).lastHit = {12, 1, 9, 2, 6, 0x123, 80.5f, 1};
    units::roleOf(role).activeStep = 4321;
    units::roleOf(role).spawnRequest = 31;
    units::roleOf(role).syncPriority = 64;                               // send at once (77B280)
    units::roleOf(role).group = 0x0D0A0B00;                              // joins a group (70EF30)
    units::roleOf(role).playerCommand = 0;                               // the script's SetAiControl
    units::roleOf(role).powerUpPlayer = 3;                               // called up by player 3's power-up (8EABB0)
    units::roleOf(role).quickSyncUntil = 900;                            // raised from its squadron (7F3BA0)
    units::roleOf(role).forcedVisible = 1;                               // the script's Force3dVisibility (8B2AD0)
    units::roleOf(role).visibility = 0.25f; units::roleOf(role).visibilityTarget = 1.0f;   // fading in (779C60, 956600)
    units::roleOf(role).bestLevel = 3; units::roleOf(role).bestTime = 40.0f;
    native64::exportEverything();
    expect(word(0x308) == 5, "role state goes back");
    expect(word(0x304) == 7, "role cost goes back");
    expect(bits(0x2CC) == 12 && bits(0x2D0) == 1 && bits(0x2D4) == 9 && bits(0x2D8) == 2 && bits(0x2DC) == 6 && bits(0x2E0) == 0x10123 && word(0x2E4) == 80.5f && bits(0x2E8) == 1, "role last hit goes back");
    expect(bits(0x294) == 4321, "role step of coming goes back");
    expect(bits(0x28C) == 31, "role spawn request goes back");
    expect(bits(0x290) == 0x5A5A5A00, "role player command goes back");
    expect(bits(0x288) == 0x5A5A5A40, "role replication priority goes back");
    expect(bits(0x284) == 0x0D0A0B00, "role unit group goes back");
    expect(bits(0x30C) == 3, "role power-up player goes back");
    expect(bits(0x2EC) == 900, "role quick sync step goes back");
    expect(bits(0x2F0) == 0x5A5A5A01 && word(0x2F4) == 0.25f && word(0x2F8) == 1.0f, "role visibility goes back");
    expect(bits(0x2FC) == 3 && word(0x300) == 40.0f, "role best sight level goes back");
    units::endRole(x32::gp<void>(role));
    word(0x308) = 21;
    expect(units::roleOf(role).sellTime == 21, "role state ends with the object");
    units::endRole(x32::gp<void>(role));
}
void testCrewAndWake() {
    using W = native64::Twin<WakeProbe, ships::Wake, native64::WakeMarshal, wakeOwners>;
    using R = native64::Twin<RepairProbe, ships::RepairOrders, native64::RepairOrdersMarshal, repairOwners>;
    const u32 wake = object(), repair = object();
    auto* w = x32::gp<WakeProbe>(wake);
    auto* r = x32::gp<RepairProbe>(repair);
    fill(w->lock); w->points[17].turn = 8;
    w->oldX = 3; w->oldY = 4; w->oldZ = 5; w->oldShortening = 1;
    *r = {};
    r->effects.first.address = object();
    r->effects.last.address = r->effects.limit.address = r->effects.first.address + 8;
    r->failures.first.address = object();
    r->failures.last.address = r->failures.limit.address = r->failures.first.address + 16;
    r->hullRate = 2; r->waterRate = 3; r->fireRate = 4;
    r->water = 5; r->fire = 6; r->waterSum = 11; r->fireSum = 12; r->isReported = 1;
    r->oldHull = 1; r->oldFailures = 0;
    char why[128]{};
    expect(W::checkShell(wake, nullptr, why, sizeof why) && W::importShell(wake, nullptr, why, sizeof why), "wake twin");
    ++r->failures.last.address;
    expect(!R::checkShell(repair, nullptr, why, sizeof why), "crew rejects a reversed range");
    --r->failures.last.address;
    expect(R::checkShell(repair, nullptr, why, sizeof why) && R::importShell(repair, nullptr, why, sizeof why), "crew twin");
    auto& trail = *wakeOwners().of(wake);
    auto& crew = *repairOwners().of(repair);
    expect(trail.x == 3 && trail.y == 4 && trail.z == 5 && trail.shortening, "wake displacement");
    expect(crew.hull && !crew.failures, "crew permissions");
    expect(trail.lock == w->lock.get() && trail.points[17].turn == 8, "wake lock and turn");
    trail.fill(0, 0, 100, 0);
    expect(crew.hullRate == 2 && crew.isReported && crew.waterSum == 11, "crew damage import");
    crew.damage.last = crew.damage.first;
    crew.resetSpots(1, 2, 3);
    *crew.spotFor(6) = {4, 5, 6, 1};
    expect(!crew.spotFor(7) && crew.spotFor(8) == &crew.magazine && crew.spotFor(5) == &crew.rudder, "repair spot kinds");
    crew.addFire(1); crew.addWater(2);
    const auto exact = [](double value) { return value; };
    expect(crew.fatal(48, exact) && !crew.fatal(49, exact), "crew damage threshold");
    crew.allowHull(0); crew.allowFailures(1);
    W::exportAll(); R::exportAll();
    expect(!w->oldShortening && w->current == 39 && w->points[38].z == 50 && !w->points[39].distance, "wake fill");
    expect(trail.next(39) == 0 && trail.previous(0) == 39, "wake wrap");
    expect(r->failures.last.address == r->failures.first.address && r->effects.first.get() == crew.effects.first, "crew buffers export");
    expect(r->engine.isKnown && r->engine.place.y == 5 && !r->rudder.isKnown && r->magazine.place.z == 3, "repair spot export");
    expect(r->water == 7 && r->waterSum == 7 && r->fire == 7 && r->fireSum == 13 && !r->isReported, "crew damage export");
    expect(!r->oldHull && r->oldFailures, "crew orders export");
    expect(crew.completed(4, 0, 0, 0) && !crew.completed(4, 0, 0, 1), "crew reports once");
    wakeOwners().drop(wake); repairOwners().drop(repair);
}

struct EstimateProbe {
    float heading;
    hot::Vec3 place;
    u8 oldFirst, padding[3];
    float oldSpeed;
    ships::SmoothedValue throttle, rudder;
    float oldTime;
    Ref<ships::Ship> ship;
};
struct LeverProbe {
    ships::HelmOrder orders[10];
    s32 current, newest;
    float throttle, rudder;
    u8 isEmergency, padding[3];
    float oldThrottleSpeed, oldRudderSpeed;
    float lastThrottle, lastRudder;
    u8 lastIsEmergency, tail[3];
};
Owners<ships::Estimate>& estimateOwners() {
    static Owners<ships::Estimate> table;
    return table;
}
Owners<ships::LeverRates>& leverOwners() {
    static Owners<ships::LeverRates> table;
    return table;
}
void testControls() {
    using E = native64::Twin<EstimateProbe, ships::Estimate, native64::EstimateMarshal, estimateOwners>;
    using H = native64::Twin<LeverProbe, ships::LeverRates, native64::LeverRatesMarshal, leverOwners>;
    const u32 estimate = object(), helm = object();
    auto* e = x32::gp<EstimateProbe>(estimate);
    auto* h = x32::gp<LeverProbe>(helm);
    e->heading = 1; e->place = {2, 3, 4}; e->throttle.value = 5; e->rudder.rate = 6;
    e->oldFirst = 0; e->oldSpeed = 9; e->oldTime = 17;
    h->current = 9; h->newest = 1; h->orders[2].throttle = 3;
    h->oldThrottleSpeed = 6; h->oldRudderSpeed = 3;
    char why[128]{};
    expect(E::checkShell(estimate, nullptr, why, sizeof why) && E::importShell(estimate, nullptr, why, sizeof why), "estimate twin");
    expect(H::checkShell(helm, nullptr, why, sizeof why) && H::importShell(helm, nullptr, why, sizeof why), "helm twin");
    auto& state = *estimateOwners().of(estimate);
    auto& rates = *leverOwners().of(helm);
    expect(state.speed == 9 && !state.first && state.elapsed(18) == 1, "estimate import");
    expect(rates.throttle == 6 && rates.rudder == 3 && rates.next(9) == 0, "helm speeds and wrap");
    expect(state.heading == 1 && state.x == 2 && state.y == 3 && state.z == 4 && state.throttle.value == 5 && state.rudder.rate == 6, "estimate pose import");
    state.x = 7; state.rudder.rate = 8;
    state.elapsed(4);
    ships::LeverRates::immediate(rates.controls, 0.5f);
    rates.rudder = 2;
    E::exportAll(); H::exportAll();
    expect(e->place.x == 7 && e->rudder.rate == 8, "estimate pose export");
    expect(e->oldFirst && !e->oldSpeed && e->oldTime == 4, "estimate clock reset");
    expect(h->orders[9].throttle == 0.5f && h->orders[0].throttle == 0.5f && h->orders[1].throttle == 0.5f && h->orders[2].throttle == 3, "helm ring export");
    expect(h->oldThrottleSpeed == 6 && h->oldRudderSpeed == 2, "helm export");
    ships::SmoothedValue value{0, -1, 1, 0, 1, 2};
    value.integrateRate(1, 0.25f);
    expect(value.value == 0.125f && value.rate == 0.5f, "estimate acceleration");
    estimateOwners().drop(estimate); leverOwners().drop(helm);
}

// A squadron's words behind its planes (formation +3E4 = word 5, tightness +3E8 = word 6) live in the owner; a row's call ends with the export,
// so a writer inside the call must write the owner (Roster::setWord) or the export takes the old value back (word watch, B10.106).
struct SquadronProbe {
    u8 unknown000[0x3B8]; u8 leaderReturned; u8 unknown3B9[7]; float interval, untilCount; s32 fullCount;
    planes::PlaneList planes; u8 unknown3EC[0x18]; Ref<u8> home; u8 unknown408[4];
};
static_assert(offsetof(SquadronProbe, planes) == 0x3CC && offsetof(SquadronProbe, home) == 0x404 && sizeof(SquadronProbe) == 0x40C);
Owners<planes::SquadronRecord>& rosterOwners() {
    static Owners<planes::SquadronRecord> table;
    return table;
}
void testRoster() {
    using S = native64::Twin<SquadronProbe, planes::SquadronRecord, native64::SquadronRecordMarshal, rosterOwners>;
    const u32 squadron = addressOf(lowBlock(0x410));
    auto* s = x32::gp<SquadronProbe>(squadron);
    s->planes.count = 2; s->planes.items[0].address = object(); s->planes.items[1].address = object();
    s->planes.items[5].address = 3; s->planes.items[6].address = std::bit_cast<u32>(0.5f);
    char why[128]{};
    expect(S::checkShell(squadron, nullptr, why, sizeof why) && S::importShell(squadron, nullptr, why, sizeof why), "roster twin");
    auto& roster = rosterOwners().of(squadron)->roster;
    expect(roster.count == 2 && roster.formation() == 3 && roster.tightness() == 0.5f, "roster import");
    roster.setWord(5, 1);                                                 // the follow state enters (9BEDDA)
    roster.setWord(6, std::bit_cast<u32>(0.75f));                         // findStation
    S::exportAll();                                                       // the end of the row's call
    expect(s->planes.items[5].address == 1 && s->planes.items[6].address == std::bit_cast<u32>(0.75f), "roster write survives the export");
    expect(s->planes.count == 2 && s->planes.items[0].address == roster.wordAt(0), "roster planes stay");
    rosterOwners().drop(squadron);
    s->planes.count = 0; s->planes.items[0].address = object();          // no plane, the first place still holds a word: the exe's leader (6C5640 reads +3D0)
    expect(S::importShell(squadron, nullptr, why, sizeof why) && rosterOwners().of(squadron)->roster.wordAt(0) == s->planes.items[0].address, "leader word without planes");
    rosterOwners().drop(squadron);
    // The import after an exe call (a meeting, comeBackAll) keeps the judge's known blocks of the row's import: a float in a pointer is refused, not followed (9EB660).
    const native64::KnownBlocks before = native64::judgeKnown(); native64::judgeKnown() = nullptr;   // earlier tests imported with a list of their own
    expect(native64::Check{}.known == nullptr, "the game (no list remembered) checks nothing");
    native64::rememberKnown(+[](u32 at, u32 bytes) -> int { return at >= 0x10000 && at + bytes <= 0x7FFFFFFF; });
    s->home.address = std::bit_cast<u32>(-1.0f);
    planes::SquadronRecord later{};
    native64::Check meeting;
    expect(!native64::SquadronRecordMarshal::importFrom(*s, later, meeting), "a float in a pointer after an exe call is refused in the judge");
    native64::judgeKnown() = before; s->home.address = 0;
}

void testGun() {
    namespace gun = weapons::gun;
    namespace vt = game::exe::vtable;
    const u32 body = object(), tick = body + 0x310;
    void* shell = x32::gp<void>(body);
    const auto* direct = fs_twin_find(exe::fn::gun::baseCanFire);
    const auto* step = fs_twin_find(exe::fn::gun::fixedStep);
    for (const auto& spec : native64::GunMarshal::kRows)
        expect(fs_twin_find(spec.va) != nullptr, "gun twin registration");
    if (!direct || !step) return;
    char why[256]{};
    const auto refused = [&](const FsTwinRow* twin, u32 at) {
        const int before = twin->check_shell(at, known, why, sizeof why);
        const int during = twin->import_shell(at, known, why, sizeof why);
        return !before && !during;
    };
    expect(refused(direct, 0) && refused(step, tick), "gun refuses a fabricated tick");
    x32::m32(body) = vt::Gun;
    x32::m32(tick) = vt::Gun_at310;
    x32::m32(body + 0x424) = vt::ShotDecision;
    x32::m32(body + 0x428) = body + 4;
    expect(refused(direct, body) && refused(step, tick), "gun refuses a foreign decision");
    x32::m32(body + 0x428) = body;
    x32::m32(body + 0x420) = 2;
    x32::mf(body + 0x478) = 0.125f;
    expect(step->check_shell(tick, known, why, sizeof why) == 1 && step->import_shell(tick, known, why, sizeof why) == 1, "gun tick import");
    auto& owner = gun::of(shell);
    expect(!owner.orderExpired() && owner.orderExpired() && !owner.orderExpired(), "gun order expires once");
    expect(owner.waiting(), "gun positive pause");
    owner.ageTrigger(0.125f);
    expect(!owner.waiting(), "gun pause countdown");
    direct->export_shell(body);
    expect(!x32::m32(body + 0x420) && !x32::m32(body + 0x478) && x32::m32(body + 0x428) == body, "gun timer export");
    gun::end(shell);
    x32::m32(body + 0x420) = 9;
    direct->export_shell(body);
    expect(x32::m32(body + 0x420) == 9, "gun teardown drops owner");
    gun::begin(shell);
    expect(!gun::of(shell).orderSteps && !gun::of(shell).waiting(), "gun address reuse");
    gun::end(shell);
}

// ---- what a director knows beside its orders
const FsTwinRow* twinOf(u32 va, const char* type) {
    for (const auto* t = fs_twin_find(va); t; t = t->next) if (t->va == va && !std::strcmp(t->type, type)) return t;
    return nullptr;
}
void testDirector() {
    namespace director = weapons::director;
    for (const auto& spec : native64::DirectorSettingsMarshal::kRows) expect(twinOf(spec.va, "DirectorSettings") != nullptr, "director settings registration");
    for (const auto& spec : native64::DirectorTargetRuleMarshal::kRows) expect(twinOf(spec.va, "DirectorTargetRule") != nullptr, "director target rule registration");
    for (const auto& spec : native64::DirectorShipSettingsMarshal::kRows) expect(twinOf(spec.va, "DirectorShipSettings") != nullptr, "director ship settings registration");
    const auto *flags = twinOf(0x71C0A0, "DirectorSettings"), *link = twinOf(0x861970, "DirectorSettings"), *aim = twinOf(0x9F5610, "DirectorSettings");
    const auto *rule = twinOf(0x8360C0, "DirectorTargetRule"), *ship = twinOf(0x835AC0, "DirectorShipSettings");
    if (!flags || !link || !aim || !rule || !ship) { expect(false, "director rows to test with"); return; }
    char why[256]{};
    const auto takes = [&](const FsTwinRow* t, u32 at) { return t->check_shell(at, known, why, sizeof why) == 1 && t->import_shell(at, known, why, sizeof why) == 1; };
    const u32 body = object(), holder = object(), hunter = object();
    const auto byteAt = [&](u32 offset) -> u8& { return x32::m8(body + offset); };
    constexpr u32 switches[] = {0x3C, 0x3D, 0x220, 0x221, 0x222, 0x223, 0x23C, 0x23D, 0x240, 0x241, 0x242, 0x243};
    const auto write = [&](u32 salt) {
        for (u32 i = 0; i < std::size(switches); ++i) byteAt(switches[i]) = static_cast<u8>(salt + 7 * i);
        x32::m32(body + 0x1CC) = 0x01020304u * (salt + 1);
        for (u32 i = 0; i < 20; ++i) x32::mf(body + 0x1D0 + 4 * i) = static_cast<float>(salt) + 0.25f * static_cast<float>(i);
        x32::mf(body + 0x244) = static_cast<float>(salt) + 0.5f;
        x32::mf(body + 0x248) = static_cast<float>(salt) - 0.5f;
    };
    write(3);
    x32::m32(holder + 4) = body;
    x32::m32(hunter + 12) = body;
    expect(!flags->check_shell(used + 64, known, why, sizeof why), "director outside every block is refused");
    expect(takes(flags, body) && takes(rule, body) && takes(ship, body), "director import");
    const auto& may = director::settingsOf(body);
    expect(may.mayFire == 3 && may.mayMove == 10, "director fire and move import");
    expect(may.artillery == 17 && may.antiAir == 24 && may.torpedoes == 31 && may.depthCharges == 38, "director weapon switches import");
    bool times = may.orderFlags == 0x04080C10u;
    for (int i = 0; i < 20; ++i) times = times && may.lastShot[i] == 3.0f + 0.25f * static_cast<float>(i);
    expect(times, "director flags and shot times import");
    expect(director::targetRuleOf(body).isPrimary == 45 && director::targetRuleOf(body).showsTarget == 52, "director target rule import");
    const auto& sails = director::shipSettingsOf(body);
    expect(sails.avoidsTorpedoes == 59 && sails.avoidsShips == 66 && sails.avoidsLand == 73 && sails.cruiseIsHeading == 80 && sails.cruiseSteerOrHeading == 3.5f && sails.cruiseThrust == 2.5f, "director cruise import");
    write(100);
    expect(may.mayFire == 3 && director::settingsOf(body).orderFlags == 0x04080C10u, "director shell is not read again");
    director::settingsOf(body).lastShot[19] = 77.0f;
    director::targetRuleOf(body).showsTarget = 0xFE;
    director::shipSettingsOf(body).cruise(0.0f, 1.25f, 0.75f);
    flags->export_shell(body); rule->export_shell(body); ship->export_shell(body);
    expect(byteAt(0x3C) == 3 && byteAt(0x220) == 17 && byteAt(0x223) == 38 && x32::mf(body + 0x21C) == 77.0f && x32::mf(body + 0x1D0) == 3.0f, "director settings export");
    expect(byteAt(0x23C) == 45 && byteAt(0x23D) == 0xFE && byteAt(0x242) == 73 && byteAt(0x243) == 1 && x32::mf(body + 0x244) == 1.25f && x32::mf(body + 0x248) == 0.75f, "director ship export");
    director::endDirector(x32::gp<void>(body));                           // a holder only brings in a director that has no owner yet
    write(20);
    expect(takes(link, holder) && director::settingsOf(body).mayFire == 20 && director::settingsOf(body).lastShot[4] == 21.0f, "director through its link");
    director::endDirector(x32::gp<void>(body));
    write(30);
    expect(takes(aim, hunter) && director::settingsOf(body).mayMove == 37, "director through the automatic target");
    x32::m32(holder + 4) = 0;
    expect(!link->check_shell(holder, known, why, sizeof why), "link without a director is refused");
    director::endDirector(x32::gp<void>(body));
    write(40);
    flags->export_shell(body); rule->export_shell(body); ship->export_shell(body);
    expect(byteAt(0x3C) == 40 && byteAt(0x23C) == 82 && byteAt(0x240) == 96, "director end drops every owner");
    director::beginSettings(x32::gp<void>(body)); director::beginTargetRule(x32::gp<void>(body)); director::beginShipSettings(x32::gp<void>(body));
    const auto& fresh = director::settingsOf(body);
    expect(!fresh.mayFire && !fresh.mayMove && fresh.artillery == 1 && fresh.orderFlags == 511 && fresh.newestShot() == -1e10f && director::shipSettingsOf(body).avoidsLand == 1 && !director::targetRuleOf(body).isPrimary, "director address reuse starts anew");
    director::endDirector(x32::gp<void>(body));
}

void testDirectorProgress() {
    namespace director = weapons::director;
    for (const auto& spec : native64::DirectorProgressMarshal::kRows) expect(twinOf(spec.va, "DirectorProgress") != nullptr, "director progress registration");
    const auto *restart = twinOf(0x71C130, "DirectorProgress"), *aim = twinOf(0x9F5DA0, "DirectorProgress"), *search = twinOf(0x9F3670, "DirectorProgress");
    if (!restart || !aim || !search) { expect(false, "director progress rows to test with"); return; }
    char why[256]{};
    const auto takes = [&](const FsTwinRow* t, u32 at) { return t->check_shell(at, known, why, sizeof why) == 1 && t->import_shell(at, known, why, sizeof why) == 1; };
    const u32 body = object(), hunter = object();
    const auto write = [&](s32 salt) {
        x32::m32(body + 0x30) = static_cast<u32>(salt);
        x32::mf(body + 0x40) = static_cast<float>(salt) + 0.5f;
        x32::m8(body + 0x44) = static_cast<u8>(salt + 1);
        x32::m32(body + 0x48) = static_cast<u32>(salt + 2);
        x32::m8(body + 0x4C) = static_cast<u8>(salt + 3);
        x32::m32(body + 0x50) = static_cast<u32>(salt + 4);
    };
    write(-7);
    expect(takes(restart, body), "director progress import runs");
    auto& progress = director::progressOf(body);
    expect(progress.active == -7 && progress.overrideLock == -6.5f, "director active order and lock import");
    expect(progress.queue.runs == 250 && progress.queue.stage == -5 && progress.direct.runs == 252 && progress.direct.stage == -3, "director runs and stages import");
    write(50);
    expect(progress.queue.stage == -5, "director progress is not read again");
    progress.direct.stage = ::weapons::kDone;
    progress.of(true).restart();
    restart->export_shell(body);
    expect(x32::m32(body + 0x30) == static_cast<u32>(-7) && x32::mf(body + 0x40) == -6.5f && x32::m8(body + 0x44) == 0 && x32::m32(body + 0x48) == 0 && x32::m8(body + 0x4C) == 252 && x32::m32(body + 0x50) == 2, "director progress export");
    director::endDirector(x32::gp<void>(body));
    write(60);
    restart->export_shell(body);
    expect(x32::m32(body + 0x30) == 60, "director end drops the progress");
    x32::m32(hunter + 12) = body;
    expect(takes(aim, hunter) && director::progressOf(body).active == 60, "director progress through the automatic target");
    director::endDirector(x32::gp<void>(body));
    director::beginProgress(x32::gp<void>(body));
    const auto& fresh = director::progressOf(body);
    expect(fresh.active == ::weapons::kNothing && fresh.overrideLock == -1.0f && !fresh.queue.runs && !fresh.direct.runs && fresh.queue.stage == ::weapons::kRuns && fresh.direct.stage == ::weapons::kRuns, "director progress starts anew");
    director::endDirector(x32::gp<void>(body));
}

void testDirectorOrders() {
    namespace director = weapons::director;
    for (const auto& spec : native64::DirectorOrdersMarshal::kRows) expect(twinOf(spec.va, "DirectorOrders") != nullptr, "director orders registration");
    const auto *now = twinOf(0x71BE40, "DirectorOrders"), *link = twinOf(0x9F7C90, "DirectorOrders"), *aim = twinOf(0x9F5610, "DirectorOrders"), *way = twinOf(0x9E5770, "DirectorOrders");
    if (!now || !link || !aim || !way) { expect(false, "director order rows to test with"); return; }
    char why[256]{};
    const auto takes = [&](const FsTwinRow* t, u32 at) { return t->check_shell(at, known, why, sizeof why) == 1 && t->import_shell(at, known, why, sizeof why) == 1; };
    constexpr u32 firstSlot = 0x54, slotBytes = 28, direct = 0x188, firstPath = 0x1A4;
    constexpr int kSlots = director::Orders::kSlots;
    const u32 body = object(), holder = object(), hunter = object();
    const auto writeSlot = [&](u32 at, u32 salt) {
        x32::m32(at) = 0x00E08F00u + 8 * salt;
        x32::m8(at + 4) = static_cast<u8>(salt & 1); x32::m8(at + 5) = static_cast<u8>(salt & 2);
        x32::m16(at + 6) = static_cast<u16>(1000 + salt);
        x32::m32(at + 8) = 0;
        for (u32 k = 0; k < 4; ++k) x32::mf(at + 12 + 4 * k) = static_cast<float>(salt) + 0.25f * static_cast<float>(k);
    };
    const auto write = [&](u32 salt) {
        for (u32 i = 0; i <= static_cast<u32>(kSlots); ++i) writeSlot(body + firstSlot + slotBytes * i, salt + i);
        writeSlot(body + direct, salt + 50);
        for (u32 i = 0; i < static_cast<u32>(kSlots); ++i) x32::m32(body + firstPath + 4 * i) = holder + 8 * i;
    };
    const auto holds = [](const weapons::OrderSlot& slot, u32 salt) {
        const auto& t = slot.target;
        return slot.order.address == 0x00E08F00u + 8 * salt && t.isEntity == (salt & 1) && t.isPlace == (salt & 2) && t.id == 1000 + salt && !t.entity
            && t.place.x == static_cast<float>(salt) && t.place.y == static_cast<float>(salt) + 0.25f && t.place.z == static_cast<float>(salt) + 0.5f && t.unknown14 == static_cast<float>(salt) + 0.75f;
    };
    write(1);
    expect(takes(now, body), "director orders import runs");
    auto& orders = director::ordersOf(body);
    bool slots = true, paths = true;
    for (int i = 0; i <= kSlots; ++i) slots = slots && holds(orders.slots[i], static_cast<u32>(1 + i));
    for (int i = 0; i < kSlots; ++i) paths = paths && orders.paths[i].address == holder + 8 * static_cast<u32>(i);
    expect(slots, "director queue import");
    expect(holds(orders.override, 51), "director direct order import");
    expect(paths, "director paths import");
    expect(orders.filled() == kSlots && orders.pathOf(kSlots) == nullptr, "director full queue");
    write(20);
    expect(holds(orders.slots[0], 1), "director orders are not read again");
    orders.slots[kSlots] = orders.slots[3];
    orders.override.order.address = 0;
    orders.paths[9].address = 0;
    now->export_shell(body);
    expect(x32::m32(body + firstSlot + slotBytes * kSlots) == 0x00E08F20u && x32::m16(body + firstSlot + slotBytes * kSlots + 6) == 1004 && x32::mf(body + firstSlot + 12) == 1.0f
        && !x32::m32(body + direct) && x32::mf(body + direct + 12) == 51.0f && !x32::m32(body + firstPath + 36) && x32::m32(body + firstPath + 32) == holder + 64, "director orders export");
    director::endDirector(x32::gp<void>(body));
    write(30);
    now->export_shell(body);
    expect(x32::m32(body + firstSlot) == 0x00E08FF0u, "director end drops the orders");
    x32::m32(holder + 4) = body;
    expect(takes(link, holder) && holds(director::ordersOf(body).slots[0], 30), "director orders through the link");
    director::endDirector(x32::gp<void>(body));
    write(40);
    x32::m32(hunter + 12) = body;
    expect(takes(aim, hunter) && holds(director::ordersOf(body).override, 90), "director orders through the automatic target");
    x32::m32(hunter + 4) = 0;
    expect(!way->check_shell(hunter, known, why, sizeof why), "a task without a captain is refused");
    director::endDirector(x32::gp<void>(body));
    director::beginOrders(x32::gp<void>(body));
    const auto& fresh = director::ordersOf(body);
    expect(!fresh.filled() && !fresh.current() && !fresh.override.order && !fresh.override.target.isEntity && !fresh.override.target.isPlace && !fresh.paths[0] && !fresh.lastPath(), "director orders start anew");
    director::endDirector(x32::gp<void>(body));
}

void testDirectorSquadron() {
    namespace director = weapons::director;
    for (const auto& spec : native64::DirectorSquadronMarshal::kRows) expect(twinOf(spec.va, "DirectorSquadron") != nullptr, "director squadron registration");
    const auto* step = twinOf(0x84E010, "DirectorSquadron");
    if (!step) { expect(false, "director squadron rows to test with"); return; }
    char why[256]{};
    const auto takes = [&](const FsTwinRow* t, u32 at) { return t->check_shell(at, known, why, sizeof why) == 1 && t->import_shell(at, known, why, sizeof why) == 1; };
    constexpr u32 sentHome = 0x228;
    const u32 body = object();
    x32::m8(body + sentHome) = 1;
    x32::m8(body + sentHome + 1) = 0x5A;
    expect(takes(step, body), "director squadron import runs");
    auto& squadron = director::squadronOf(body);
    expect(squadron.sentHome == 1, "director squadron import");
    x32::m8(body + sentHome) = 7;
    expect(squadron.sentHome == 1, "director squadron is not read again");
    squadron.sentHome = 0;
    step->export_shell(body);
    expect(x32::m8(body + sentHome) == 0 && x32::m8(body + sentHome + 1) == 0x5A, "director squadron export");
    director::endDirector(x32::gp<void>(body));
    x32::m8(body + sentHome) = 3;
    step->export_shell(body);
    expect(x32::m8(body + sentHome) == 3, "director end drops the squadron");
    director::beginSquadron(x32::gp<void>(body));
    expect(director::squadronOf(body).sentHome == 0, "director squadron starts anew");
    director::endDirector(x32::gp<void>(body));
}

void testTargetSearch() {
    namespace director = weapons::director;
    for (const auto& spec : native64::DirectorTargetSearchMarshal::kRows) expect(twinOf(spec.va, "DirectorTargetSearch") != nullptr, "target search registration");
    const auto* look = twinOf(0x9F5DA0, "DirectorTargetSearch");
    if (!look) { expect(false, "target search rows to test with"); return; }
    char why[256]{};
    const auto takes = [&](const FsTwinRow* t, u32 at) { return t->check_shell(at, known, why, sizeof why) == 1 && t->import_shell(at, known, why, sizeof why) == 1; };
    constexpr u32 interval = 0x34, timeLeft = 0x38, scoreNow = 0x3C, givesOrder = 0x30;
    const u32 hunter = object();
    const auto write = [&](float salt) {
        x32::mf(hunter + interval) = salt;
        x32::mf(hunter + timeLeft) = salt - 0.25f;
        x32::mf(hunter + scoreNow) = salt * 4.0f;
    };
    x32::m32(hunter + givesOrder) = 0xA5A5A501u;
    write(1.5f);
    expect(takes(look, hunter), "target search import runs");
    auto& search = director::targetSearchOf(hunter);
    expect(search.interval == 1.5f && search.timeLeft == 1.25f && search.scoreNow == 6.0f, "target search import");
    write(9.0f);
    expect(search.timeLeft == 1.25f, "target search is not read again");
    search.timeLeft = -0.5f;
    search.scoreNow = 2.0f;
    look->export_shell(hunter);
    expect(x32::mf(hunter + interval) == 1.5f && x32::mf(hunter + timeLeft) == -0.5f && x32::mf(hunter + scoreNow) == 2.0f && x32::m32(hunter + givesOrder) == 0xA5A5A501u, "target search export");
    director::endTargetSearch(x32::gp<void>(hunter));
    write(11.0f);
    look->export_shell(hunter);
    expect(x32::mf(hunter + interval) == 11.0f, "the end of an automatic target drops its search");
    auto& fresh = director::beginTargetSearch(x32::gp<void>(hunter));
    expect(fresh.interval == 0.0f && fresh.timeLeft == 0.0f && fresh.scoreNow == 0.0f && &director::targetSearchOf(hunter) == &fresh, "target search starts anew");
    director::endTargetSearch(x32::gp<void>(hunter));
}

void testCrewTarget() {
    for (const auto& spec : native64::CrewTargetMarshal::kRows) expect(twinOf(spec.va, "CrewTarget") != nullptr, "crew target registration");
    const auto* end = twinOf(0x7293D0, "CrewTarget");
    if (!end) { expect(false, "crew target rows to test with"); return; }
    char why[256]{};
    const auto takes = [&](const FsTwinRow* t, u32 at) { return t->check_shell(at, known, why, sizeof why) == 1 && t->import_shell(at, known, why, sizeof why) == 1; };
    constexpr u32 level = 0x34, ordered = 0x38, unit = 0x50;
    const u32 crew = object(), entity = object();
    const auto write = [&](u32 salt) {
        x32::m8(crew + ordered) = static_cast<u8>(salt);
        x32::m8(crew + ordered + 1) = static_cast<u8>(salt + 1);
        x32::m16(crew + ordered + 2) = static_cast<u16>(0x100 * salt + 3);
        x32::m32(crew + ordered + 4) = salt & 1 ? entity : 0;
        for (u32 i = 0; i < 4; ++i) x32::mf(crew + ordered + 8 + 4 * i) = static_cast<float>(salt) + 0.5f * static_cast<float>(i);
    };
    x32::m32(crew + level) = 0xA5A5A502u;
    x32::m32(crew + unit) = 0x5A5A5A5Au;
    write(5);
    expect(takes(end, crew), "crew target import runs");
    auto& target = weapons::crewTargetOf(crew);
    expect(target.isEntity == 5 && target.isPlace == 6 && target.id == 0x503 && target.entity.address == entity, "crew target import");
    expect(target.place.x == 5.0f && target.place.y == 5.5f && target.place.z == 6.0f && target.unknown14 == 6.5f, "crew target place import");
    write(8);
    expect(target.id == 0x503 && &weapons::crewTargetOf(x32::gp<void>(crew)) == &target, "crew target is not read again");
    target.isEntity = 0;
    target.isPlace = 1;
    target.id = 0x777;
    target.entity.address = entity;                                       // the shell has none now
    target.place.y = -2.0f;
    target.unknown14 = 9.0f;
    end->export_shell(crew);
    expect(x32::m8(crew + ordered) == 0 && x32::m8(crew + ordered + 1) == 1 && x32::m16(crew + ordered + 2) == 0x777 && x32::m32(crew + ordered + 4) == entity, "crew target export");
    expect(x32::mf(crew + ordered + 8) == 5.0f && x32::mf(crew + ordered + 12) == -2.0f && x32::mf(crew + ordered + 20) == 9.0f, "crew target place export");
    expect(x32::m32(crew + level) == 0xA5A5A502u && x32::m32(crew + unit) == 0x5A5A5A5Au, "crew target export leaves the rest of the crew");
    weapons::endCrewTarget(x32::gp<void>(crew));
    write(11);
    end->export_shell(crew);
    expect(x32::m16(crew + ordered + 2) == 0xB03, "the end of a crew drops its target");
    weapons::crewTargetOf(crew).id = 0x123;                               // a crew that ended unseen
    write(14);
    weapons::beginCrewTarget(x32::gp<void>(crew));
    const auto& fresh = weapons::crewTargetOf(crew);
    expect(fresh.id == 0xE03 && fresh.isEntity == 14 && fresh.entity.address == 0 && fresh.place.x == 14.0f, "crew target starts anew");
    weapons::endCrewTarget(x32::gp<void>(crew));
}

void testProjectile() {
    namespace shot = weapons::projectile;
    namespace vt = game::exe::vtable;
    const u32 body = object(), self = body + 0x170;
    auto* shell = x32::gp<weapons::shots::Flight>(self);
    char why[256]{};
    const auto* direct = fs_twin_find(exe::fn::other::BSP_ProjectileShot_Destruct);
    for (const auto& spec : native64::ProjectileMarshal::kRows)
        expect(fs_twin_find(spec.va) != nullptr, "projectile twin registration");
    if (!direct) return;
    const auto refused = [&](u32 address) {
        return !direct->check_shell(address, known, why, sizeof why) && !direct->import_shell(address, known, why, sizeof why);
    };
    expect(refused(self) && refused(0), "refuse a fabricated projectile");
    x32::m32(body) = vt::FlakShell;
    shell->table = vt::FlakShell_at170;
    shell->entity.address = body + 4;
    expect(refused(self), "refuse the wrong projectile body");
    shell->entity.address = body;
    shell->oldFlag21 = 7;
    for (u32 i = 0; i < 6; ++i) shell->oldAim[i] = 10 + i;
    expect(direct->check_shell(self, known, why, sizeof why) == 1 && direct->import_shell(self, known, why, sizeof why) == 1, "live projectile import");
    auto& owner = shot::of(shell);
    expect(owner.flag21 == 7 && owner.aim[3] == 13, "projectile aim import");
    const float aim[] = {-0.0f, 1.0f, 2.0f, 3.0f, 4.0f, -0.125f};
    owner.rememberAim(aim);
    direct->export_shell(self);
    expect(shell->oldAimSet == 1 && !std::memcmp(shell->oldAim, aim, sizeof aim), "projectile aim export");
    const u32 inputs[] = {0xC45D2F14, 0x43AD9431, 0x44881EE7};
    std::memcpy(&shell->velocity, inputs, sizeof inputs);
    const float narrow = owner.speed(false), wide = owner.speed(true);
    u32 narrowBits, wideBits;
    std::memcpy(&narrowBits, &narrow, sizeof narrow);
    std::memcpy(&wideBits, &wide, sizeof wide);
    expect(narrowBits == 0x44B4AC24 && wideBits == 0x44B4AC25, "projectile speed precision");
    shell->velocity = {1e-5f, 2.5e-9f, 0};
    expect(owner.speed(false) > 0, "projectile speed threshold");
    shell->velocity = {3, 4, 0};
    expect(owner.speed(false) == 5 && owner.speed(true) == 5, "projectile speed");
    owner.drag(0.25f);
    expect(shell->velocity.x == 2.25f && shell->velocity.y == 3.0f, "projectile drag");
    shell->ownerIsSafe = 0.25f;
    expect(!owner.graceExpired(0.25f) && owner.graceExpired(0.125f), "projectile grace boundary");
    const u32 air = object(), water = object();
    shell->airTrail.address = air;
    shell->waterTrail.address = water;
    row(direct->va, self, {});
    shell->oldFlag21 = 91;
    direct->export_shell(self);
    expect(shell->oldFlag21 == 91 && deleted[air] == 1 && deleted[water] == 1, "projectile ends once");
    shot::begin(shell);
    direct->export_shell(self);
    expect(!shell->oldFlag21 && !shell->oldAimSet && !std::memcmp(shell->oldAim, aim, sizeof aim) && shot::of(shell).damage() == 1.0f, "projectile address reuse");
    row(direct->va, self, {});
}

void testLife() {
    Legacy32_OceanLife* sea = prepared();
    const u32 self = addressOf(sea);
    ownerSink() = [](const char* text, bool fatal) { if (fatal) throw text; };
    furnish(sea);
    ocean::settings() = {};
    *x32::gp<u8>(game::exe::var::ocean::hasHalfFloats) = 1;                // as the start of the program leaves it; nobody told the settings
    row(kConstruct, self, {0, 0});
    expect(ocean::settings().hasHalfFloats == 1, "a sea takes the word of the exe when it is made");
    const game::Handle first = seas().handleOf(self);
    OceanLife* life = seas().get(first);
    expect(life && life->shadow && life->shadowCamera && life->shadowTargets && !life->gridPoints, "construct: the owner has the shadow camera, its picture and targets");
    expect(sea->shadow.address == 0 && sea->shadowCamera.address == 0 && sea->shadowTargets.address == 0, "the shell holds no second pointer to what the owner has");
    if (!life) return;
    const ocean::ShadowParts parts = ocean::shadowPartsOf(sea);
    expect(parts.camera && parts.picture == native64::shellAddress(life->shadow) && parts.camera == native64::shellAddress(life->shadowCamera) && parts.targets == native64::shellAddress(life->shadowTargets), "the drawing of the sea gets the shadow parts of the owner");
    row(kQuality, self, {1});
    const u32 grid1 = native64::shellAddress(life->gridPoints);
    row(kQuality, self, {2});
    const u32 grid2 = native64::shellAddress(life->gridPoints);
    expect(grid1 && grid2 && grid1 != grid2 && deleted[grid1] == 1 && deleted[grid2] == 0, "a new grid lets go of the old one, once");
    expect(ocean::settings().askedQuality == 2 && sea->gridPoints.address == 0, "the quality asked for is kept; the shell's word of the grid stays empty");
    const u32 shadow = native64::shellAddress(life->shadow), targets = native64::shellAddress(life->shadowTargets);
    row(kDestruct, self, {});
    expect(seas().size() == 0 && seas().get(first) == nullptr && seas().of(self) == nullptr, "destruct: the owner is gone, its old handle finds nothing");
    expect(deleted[grid2] == 1 && deleted[shadow] == 1 && deleted[targets] == 1, "destruct lets go of grid, picture and targets, once each");

    furnish(sea);
    row(kConstruct, self, {0, 1});                                        // the same address again
    const game::Handle second = seas().handleOf(self);
    OceanLife* fresh = seas().get(second);
    expect(fresh && !(second == first) && fresh->gridPoints == nullptr && native64::shellAddress(fresh->shadow) != shadow && seas().get(first) == nullptr,
           "a sea at the same address gets a fresh owner; the old handle still finds nothing");
    row(kDestruct, self, {});
    expect(seas().size() == 0, "no owner is left");

    furnish(sea);                                                         // a sea made before its owner (a captured state)
    fill(sea->gridPoints); fill(sea->shadow); fill(sea->shadowCamera); fill(sea->shadowTargets);
    const u32 taken = sea->gridPoints.address;
    row(kQuality, self, {0});
    expect(deleted[taken] == 1 && seas().size() == 1 && sea->shadow.address == 0 && seas().of(self)->shadow != nullptr, "a sea without an owner is taken over: one holder only");
    row(kDestruct, self, {});
    expect(seas().size() == 0, "and it ends like any other");
}
}  // namespace

// the game's qsort (crt2008_shim.cpp) is linked as it is; the maths of that unit is not used here
extern "C" {
#define STUB1(n) double crt2008_##n(double x, unsigned) { return x; }
#define STUB2(n) double crt2008_##n(double x, double, unsigned) { return x; }
STUB1(sin) STUB1(cos) STUB1(tan) STUB1(asin) STUB1(acos) STUB1(atan) STUB1(exp) STUB1(log) STUB1(log10) STUB1(sinh) STUB1(cosh) STUB1(tanh) STUB2(atan2) STUB2(pow) STUB2(fmod)
int crt2008_mut = 0; unsigned crt2008_bad_access = 0;
}
// ---- 3. the puffs of a kind of cloud: native methods, with the game behind the bridge faked
namespace effects::bridge {
std::map<u32, int> letGone;                                               // puffs let go, by address
std::map<u32, int> freed;                                                 // blocks of the game's heap given back
int madeCount = 0;
Puff* makePuff(s32 number, Vec3 place, float angle, float size) {
    auto* puff = static_cast<Puff*>(lowBlock(sizeof(Puff)));
    std::memset(static_cast<void*>(puff), 0, sizeof *puff);
    puff->users = 1; puff->number = number; puff->place = place; puff->angle = angle; puff->size = size;
    ++madeCount;
    return puff;
}
void letGoPuff(Puff* puff) { ++letGone[native64::shellAddress(puff)]; }
void releaseBlock(u32 block) { ++freed[block]; }
void lookAt(Matrix* view, Vec3, Vec3, Vec3) { std::memset(static_cast<void*>(view), 0, sizeof *view); }
float random(float low, float high) { static float at = 0.25f; at = at * 3.7f - std::floor(at * 3.7f); return low + (high - low) * at; }
void writeQuad(const Legacy32_CloudKind*, const Puff*, u32) {}
}  // namespace effects::bridge
namespace {
using effects::CloudKind; using effects::CloudPuffs; using effects::Puff; using effects::cloudKinds; using effects::puffsOf;
using CloudMarshal = native64::CloudPuffsMarshal;
CloudKind* newKind() {
    auto* kind = static_cast<CloudKind*>(lowBlock(sizeof(CloudKind)));
    std::memset(static_cast<void*>(kind), 0, sizeof *kind);
    kind->lowest = {1e10f, 1e10f, 1e10f}; kind->highest = {-1e10f, -1e10f, -1e10f};
    return kind;
}
std::string order(const CloudPuffs& owner) { std::string text; for (const Puff* puff : owner.puffs) text += std::to_string(puff->number) + " "; return text; }
void testClouds() {
    bsp_owners_reset();
    CloudKind* shell = newKind();
    const u32 at = addressOf(shell);
    CloudPuffs& owner = puffsOf(shell);
    expect(cloudKinds().of(at) == &owner && (reinterpret_cast<uintptr_t>(&owner) >> 32) != 0 && owner.puffs.empty(), "a kind gets an owner above 4 GB");
    int rooms[5], i = 0;
    for (const float x : {0.0f, 100.0f, 200.0f, 300.0f, 400.0f}) { owner.addPuff({x, 0, 0}, 0, 10); rooms[i++] = owner.room; }
    expect(rooms[0] == 1 && rooms[1] == 2 && rooms[2] == 4 && rooms[3] == 4 && rooms[4] == 8, "the room of the list grows as the game's list does: twice, at least 1");
    const int made = effects::bridge::madeCount;
    owner.addPuff({1, 0, 0}, 0, 10);
    expect(owner.puffs.size() == 5 && effects::bridge::madeCount == made, "a puff where one is already is not made");
    expect(shell->radius == 410.0f && shell->lowest.x == -10.0f && shell->highest.x == 410.0f, "the radius and the box of the kind (in the shell) follow the puffs");
    // the exe's larger of two (BC4053): a not-a-number puff gives not-a-number, std::max would keep the old radius
    CloudKind* nanKind = newKind();
    CloudPuffs& nanOwner = puffsOf(nanKind);
    nanOwner.addPuff({std::nanf(""), 0, 0}, 0, 10);
    expect(std::isnan(nanKind->radius), "the exe's order of larger of two: a not-a-number place gives a not-a-number radius");

    // the game's qsort over plain indices: puffs less than 1 m apart count as equal and stay where the exe's qsort leaves them
    CloudKind* sortKind = newKind();
    CloudPuffs& sorted = puffsOf(sortKind);
    sortKind->radius = 100.0f;
    const float xs[] = {14.4f, 0.3f, 20.0f, 5.2f, 9.9f, 0.0f, 20.5f, 10.5f, 5.0f, 14.0f, 0.6f, 9.0f, 33.0f, 33.4f};
    for (const float x : xs) { auto* puff = effects::bridge::makePuff(static_cast<s32>(sorted.puffs.size()), {x, 0, 0}, 0, 1); sorted.puffs.push_back(puff); }
    sorted.room = 16;
    sorted.sortFrom({1, 0, 0});
    expect(order(sorted) == "1 10 5 3 8 4 11 7 0 9 2 6 13 12 " || (std::printf("order: %s\n", order(sorted).c_str()), false), "the farthest first, equal ones in the order of the game's qsort");

    // taking over a kind the game made before its owner: its list goes to the owner, the shell keeps none, the block of the game goes back once
    bsp_owners_reset();
    CloudKind* old = newKind();
    old->puffs.capacity = 4; old->puffs.count = 3;
    old->puffs.items.address = addressOf(lowBlock(16));
    for (int k = 0; k < 3; ++k) old->puffs.items.get()[k].address = addressOf(effects::bridge::makePuff(k, {float(k), 0, 0}, 0, 1));
    const u32 block = old->puffs.items.address;
    CloudPuffs& taken = puffsOf(old);
    expect(taken.puffs.size() == 3 && taken.room == 4 && old->puffs.items.address == 0 && old->puffs.count == 0 && old->puffs.capacity == 0, "a kind made before its owner: one holder only");
    expect(effects::bridge::freed[block] == 1, "the exe's block of the list is given back once");

    // the list in the shell and back (the twin judge)
    bsp_owners_reset();
    CloudKind* twin = newKind();
    twin->puffs.capacity = 4; twin->puffs.count = 2;
    twin->puffs.items.address = addressOf(lowBlock(16));
    Puff* first = effects::bridge::makePuff(0, {0, 0, 0}, 0, 1);
    Puff* second = effects::bridge::makePuff(1, {50, 0, 0}, 0, 1);
    twin->puffs.items.get()[0].address = addressOf(first); twin->puffs.items.get()[1].address = addressOf(second);
    native64::Check check; check.known = known;
    CloudPuffs mirror(twin);
    expect(CloudMarshal::importFrom(*twin, mirror, check) && mirror.puffs.size() == 2 && mirror.room == 4 && mirror.puffs[1] == second, "the list of a shell is imported");
    CloudKind* copy = newKind(); *copy = *twin;
    CloudMarshal::exportTo(mirror, *copy);
    expect(std::memcmp(copy, twin, sizeof *copy) == 0, "an unchanged list comes back word for word");
    mirror.room = 8; mirror.puffs.push_back(effects::bridge::makePuff(2, {80, 0, 0}, 0, 1)); mirror.puffs.push_back(effects::bridge::makePuff(3, {90, 0, 0}, 0, 1));
    CloudMarshal::exportTo(mirror, *copy);
    expect(copy->puffs.count == 4 && copy->puffs.capacity == 8 && copy->puffs.items.address != twin->puffs.items.address && copy->puffs.items.get()[3].address == addressOf(mirror.puffs[3]), "a longer list goes back with the capacity the game would have: its room");
    CloudPuffs roomier(twin); native64::Check again; again.known = known;
    CloudKind* same = newKind(); *same = *twin;
    CloudMarshal::importFrom(*twin, roomier, again);
    roomier.room = 16;                                                    // the same puffs, a larger room: the game grew its list once
    CloudMarshal::exportTo(roomier, *same);
    expect(same->puffs.capacity == 16 && same->puffs.count == 2 && same->puffs.items.get()[1].address == addressOf(second), "the room alone is given back, too");
    const auto refused = [&](const char* what, const char* field) {
        CloudPuffs again(twin); native64::Check bad; bad.known = known;
        expect(!CloudMarshal::importFrom(*twin, again, bad) && std::strstr(bad.why, field), what);
    };
    twin->puffs.count = 9; refused("a count above the room is refused", "puffs +1C");
    twin->puffs.count = 2; twin->puffs.items.get()[1].address = 0x3F800000; refused("a puff that lies in no block is refused", "puffs +1C item");
    twin->puffs.items.get()[1].address = 0; refused("an empty place in the list is refused (the judge: the exe reads address 0C there)", "puffs +1C item");
    twin->puffs.items.get()[1].address = addressOf(second);
    {                                                                     // a made-up count of 2^30 pointers is 0 bytes in 32 bits: it passed the check, and the import then walked 2^30 places (judge, BC3EF0, 20.12)
        native64::Check wide; wide.known = known;
        expect(!wide.block(addressOf(lowBlock(16)), 0x40000000, 4, "wide") && std::strstr(wide.why, "4 GB"), "a count of 2^30 pointers is a block of 4 GB, not 0 bytes");
        expect(wide.block(addressOf(lowBlock(16)), 2, 4, "narrow"), "a small list in a known block passes");
    }

    // ending: every puff let go once, in order
    bsp_owners_reset();
    CloudKind* ending = newKind();
    CloudPuffs& last = puffsOf(ending);
    Puff* a = effects::bridge::makePuff(0, {0, 0, 0}, 0, 1); Puff* b = effects::bridge::makePuff(1, {9, 0, 0}, 0, 1);
    last.puffs.push_back(a); last.puffs.push_back(b);
    last.end();
    expect(effects::bridge::letGone[addressOf(a)] == 1 && effects::bridge::letGone[addressOf(b)] == 1 && last.puffs.empty(), "ending lets go of every puff, once");
    bsp_owners_reset();
}

// ---- 4. the curves' pool: its blocks come from the fake game's heap, 0x904 bytes, the number of the block in the word behind each place
}  // namespace
namespace effects::bridge {
void* makeSlab() { return lowBlock(CurvePool::kSlabBytes); }
void numberSlab(void* slab, std::uint32_t number) { for (u32 i = 0; i < CurvePool::kPlaces; ++i) x32::m32(addressOf(slab) + 16 * i + 12) = number; }
std::uint32_t blockNumberOf(const void* place) { return x32::m32(addressOf(place) + 12); }
}  // namespace effects::bridge
namespace shared_weak_owner::bridge {
void* makeSlab() { return effects::bridge::makeSlab(); }
void numberSlab(void* p, std::uint32_t n) { effects::bridge::numberSlab(p, n); }
std::uint32_t blockNumberOf(const void* p) { return effects::bridge::blockNumberOf(p); }
}
namespace {
void testCurvePool() {
    auto& weak = shared_weak_owner::WeakHandleOwner::get().pool;
    game::Handle old;
    auto* slot = weak.take(&old);
    expect(slot && old && weak.resolve(old) == slot, "weak handle resolves");
    bool returned = false;
    std::thread unload([&] { returned = shared_weak_owner::WeakHandleOwner::get().pool.give(slot); });
    unload.join();
    expect(returned && !weak.resolve(old), "stale weak handle finds nothing");
    expect(weak.take() == slot && !weak.resolve(old), "weak slot reused with a new generation");
    // Stay within the first block so the fake heap is never shared by workers.
    void* takenBy[4][16] = {};
    std::thread workers[4];
    for (int i = 0; i < 4; ++i) workers[i] = std::thread([&, i] {
        for (auto& place : takenBy[i]) place = shared_weak_owner::WeakHandleOwner::get().pool.take();
    });
    for (auto& worker : workers) worker.join();
    for (auto& batch : takenBy) for (auto place : batch)
        expect(place && weak.give(place), "workers took distinct weak slots");
    using effects::CurvePool;
    auto* pool = new CurvePool();
    // places come out as the exe's pool gives them: block 0, place 0 first, then 1, 2 ...; a second block when the first is full
    std::vector<void*> taken;
    for (u32 i = 0; i < 130; ++i) taken.push_back(pool->take());
    expect(pool->slabs.size() == 2 && taken[0] == pool->slabs[0].places && taken[1] == static_cast<char*>(taken[0]) + 16 && taken[127] == static_cast<char*>(taken[0]) + 127 * 16, "places come out in the exe's order (block 0, place 0, 1, 2 ...)");
    expect(taken[128] == pool->slabs[1].places && effects::bridge::blockNumberOf(taken[129]) == 1 && effects::bridge::blockNumberOf(taken[5]) == 0, "the 129th place is the first of block 1; every place holds the number of its block");
    expect(pool->room == 32 && pool->firstWithSpace == 1, "the room of the list of blocks starts at 32; the first block with space is the second");
    // the last place given back goes out first, from any block; the lowest block with a free place is where a take looks
    expect(pool->give(taken[3]) && pool->give(taken[7]) && pool->firstWithSpace == 0, "a give in block 0 makes block 0 the first with space");
    expect(pool->take() == taken[7] && pool->take() == taken[3], "the last place given back goes out first");
    // generations: a handle names one life of one place
    game::Handle first;
    void* place = pool->take(&first);
    expect(place == static_cast<char*>(taken[128]) + 2 * 16 && pool->resolve(first) == place && pool->handleOf(place) == first, "a handle finds its place while the place is in use");
    expect(pool->give(place), "a place in use goes back");
    expect(pool->resolve(first) == nullptr, "stale handle finds nothing");
    game::Handle second;
    void* again = pool->take(&second);
    expect(again == place && pool->resolve(first) == nullptr && pool->resolve(second) == place && !(first == second), "the place comes out again with a new generation; the old handle still finds nothing");
    // a place given back twice, an address that is no place
    expect(pool->give(again) && !pool->give(again), "a place given back twice is refused");
    expect(!pool->give(lowBlock(32)), "an address that lies in no block of the pool is refused");
    // the room of the list of blocks grows twice plus two: 32 blocks fill it, the 33rd grows it
    CurvePool grown;
    for (u32 i = 0; i < 32 * 128; ++i) grown.take();
    expect(grown.room == 32, "32 blocks fit the first room");
    grown.take();
    expect(grown.room == 66 && grown.slabs.size() == 33, "the 33rd block grows the room to twice plus two");
    // a handle of a place that was never taken, and one of a block that does not exist
    expect(pool->resolve(game::Handle{(99u << 7) | 3u, 1u}) == nullptr && pool->resolve(game::Handle{}) == nullptr && !pool->handleOf(lowBlock(16)), "a handle of no block finds nothing");
    delete pool;
}
}  // namespace

#if defined(_WIN32)
long CALLBACK onCrash(EXCEPTION_POINTERS* e) {                             // where in the program (compare with t.map) and which address it touched
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION)
        std::printf("FAIL the test crashed at +%llX, address %llX\n", static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(e->ExceptionRecord->ExceptionAddress) - base),
                    static_cast<unsigned long long>(e->ExceptionRecord->ExceptionInformation[1]));
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif
void testStringBytes() {
    String text{};
    expect(!text.bytes().hasAt("", 0), "empty text");
    for (int n : {16, 256, 513}) {
        std::string input(n, 'A');
        input[2] = char(0xe9);
        input[4] = 0;
        text.assign(input);
        auto alias = text;
        auto call = text.bytes();
        expect(call.bytes.size() == input.size(), n == 16 ? "text over 15" : "text over 255");
        call.lowercase();
        expect(alias.view()[0] == 'a', "shared text edit");
        expect(alias.view()[2] == char(0xe9), "text non ASCII");
        expect(alias.view().back() == 'a' && alias.view()[4] == 0, "text embedded edit");
        alias.characters[1] = 'Z';
        expect(text.bytes().findLastOf("Z", n) == 1, "shared text changed");
        expect(text.bytes().findFirstOf("X", 0) == 4, "text embedded zero");
        expect(text.bytes().findLast("aa", n) == n - 2, "text reverse");
        text.bytes().replace('a', 'b', n - 1);
        expect(alias.view().back() == 'b', "text replace");
        text.destroy();
    }
}
// ---- 11. a pad made by the exe ends: its request tree in the shell goes as in the exe (A95A80 frees the nodes and the head)
namespace input { void endPad(void* shell); }
void testPadEnd() {
    using Shakes = decltype(input::Pad::shakes);
    using Node = Shakes::Node;
    auto* pad = static_cast<input::Pad*>(lowBlock(sizeof(input::Pad)));
    auto* head = static_cast<Node*>(lowBlock(sizeof(Node)));
    auto* first = static_cast<Node*>(lowBlock(sizeof(Node)));
    auto* second = static_cast<Node*>(lowBlock(sizeof(Node)));
    head->isEnd = head->black = 1;
    setRef(head->parent, first); setRef(head->left, second); setRef(head->right, first);
    setRef(first->left, second); setRef(first->parent, head); setRef(first->right, head);
    setRef(second->left, head); setRef(second->parent, first); setRef(second->right, head);
    first->value.key = 2; second->value.key = 1;
    setRef(pad->shakes.head, head); pad->shakes.count = 2;
    game::released().clear();
    input::endPad(pad);
    auto& gone = game::released();
    const auto has = [&](const void* block) { return std::count(gone.begin(), gone.end(), addressOf(block)) == 1; };
    expect(gone.size() == 3 && has(head) && has(first) && has(second) && !pad->shakes.head && pad->shakes.count == 0, "a pad made by the exe gives its request tree back");
    auto* ours = static_cast<input::Pad*>(lowBlock(sizeof(input::Pad)));   // our constructor leaves no tree
    gone.clear();
    input::endPad(ours);
    expect(gone.empty(), "a pad of ours has no tree to give back");
}

int main() {
#if defined(_WIN32)
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    AddVectoredExceptionHandler(1, &onCrash);
#endif
    std::setvbuf(stdout, nullptr, _IONBF, 0);                             // a crash must not swallow what failed before it
    if (!openLow()) { std::printf("FAIL no memory below 4 GB\n"); return 2; }
    table = addressOf(lowBlock(4 * 256));
    for (u32 i = 0; i < 256; ++i) x32::m32(table + 4 * i) = kSlots + i;
    x32::m32(game::exe::var::mission::renderer) = object();               // on the page of the settings word
    testStringBytes();
    testRules();
    testSettings();
    testProjectile();
    testLeaks();
    testCrewAndWake();
    testUnitState();
    testRoleState();
    testWorld();
    testControls();
    testRoster();
    testGun();
    testDirector();
    testDirectorProgress();
    testDirectorOrders();
    testDirectorSquadron();
    testTargetSearch();
    testCrewTarget();
    testLife();
    testClouds();
    testCurvePool();
    testPadEnd();
    std::printf(bad ? "native64_test: %d failures\n" : "native64_test: all rules, projectiles, guns, directors, gun crews, sea, cloud puffs and curve pool right\n", bad);
    return bad != 0;
}
